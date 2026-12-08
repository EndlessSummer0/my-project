// Checks how the music moves through the game, with the real game code. Needs a display and a
// sound device (or OpenAL's null output): DISPLAY=:92 ./music_flow_test. Prints "Music flow passed".
//  - entering another room with the same song does not restart it;
//  - after a battle, the exploration song resumes where it was left;
//  - the altar version and the Queen's phase 2 start at the same spot as the song they replace;
//  - Demon King: buying a defender, editing a room and switching Command/Watch change nothing;
//    an invasion moves to the invasion version at the same spot, and the throne to the throne one.
#include "../src/persist.hpp"
#include <memory>

static int failures = 0;
static void check(bool ok, const std::string& what) {
    std::cout << (ok ? "  ok   " : "  FAIL ") << what << "\n";
    if (!ok) ++failures;
}
static Track playing(Game& g) { return g.audio.musicTrack[g.audio.cur]; }
static float spot(Game& g) { return g.audio.music[g.audio.cur].getPlayingOffset().asSeconds(); }
// The test machine's sound output may play faster than real time, and loading a room or a battle
// takes a while here, so "same spot" compares the new song with where the old one was at the
// switch itself (playTrack records it), not with a reading taken before the slow loading; and "not restarted" means the same player kept playing the same song.
static int voice(Game& g) { return g.audio.cur; }
// 0.5 s: under a sanitizer the rest of the room loading after the switch is slow, and the sound
// output keeps running meanwhile; a restart or a wrong spot would still be off by seconds.
static bool near(float a, float b) { return std::fabs(a - b) < 0.5f; }
// Where the song group was when the last switch left it (what playTrack carries over).
static float leftAt(Game& g, Track t) { return g.audio.groupSpot[static_cast<std::size_t>(trackGroup(t))]; }
static void run(Game& g, float seconds) {   // real time passes, so the music really plays
    sf::Clock c;
    while (c.getElapsedTime().asSeconds() < seconds) { g.update(1.f / 60.f); sf::sleep(sf::milliseconds(16)); }
}
static void waitMusic(Game& g, int set) {
    for (int i = 0; i < 2000 && (g.audio.musicSet != set || g.audio.musicThread.joinable()); ++i) { g.update(1.f / 60.f); sf::sleep(sf::milliseconds(5)); }
}

int main() {
    if (!loadFont()) return 1;
    {
        auto gp = std::make_unique<Game>();
        Game& g = *gp;
        g.audio.musicVolume = 0.5f;
        waitMusic(g, 1);
        check(g.audio.musicSet == 1, "Heroes Mode songs made");
        g.mode = 0; g.difficulty = 1;
        g.newRun(ClassType::Swordsman);
        g.runSeed = 777; g.nodeType = NodeType::Fight; g.loadRoom();
        run(g, 1.5f);
        check(playing(g) == Track::Explore, "a fight room plays Explore");
        check(g.audio.music[g.audio.cur].getStatus() == sf::Sound::Playing, "Explore is really playing");
        const int v0 = voice(g);
        g.loadRoom();   // another room with the same song
        check(playing(g) == Track::Explore && voice(g) == v0 && g.audio.music[v0].getStatus() == sf::Sound::Playing,
              "a new room with the same song does not restart it");
        g.startBattle(0);
        const float beforeBattle = leftAt(g, Track::Explore);
        check(playing(g) == Track::Battle, "a battle plays Battle");
        run(g, 0.5f);
        g.audio.playTrack(Track::Explore, g.themeDef().musicPitch);   // what finishBattle does
        check(playing(g) == Track::Explore && beforeBattle > 0.5f && near(spot(g), beforeBattle),
              "after the battle Explore resumes where it was (" + std::to_string(beforeBattle) + " -> " + std::to_string(spot(g)) + ")");
        run(g, 0.3f);
        g.nodeType = NodeType::Altar;
        g.loadRoom();
        const float s1 = leftAt(g, Track::Explore), s2 = spot(g);
        check(playing(g) == Track::ExploreAltar, "an altar room plays the altar version");
        check(near(s1, s2), "the altar version starts at the same spot (" + std::to_string(s1) + " -> " + std::to_string(s2) + ")");

        // the Demon Queen: her theme, then phase 2 at the same spot
        g.mobs.clear();
        g.mobs.emplace_back();
        g.mobs[0].squad.push_back(g.makeEnemy(EnemyKind::Queen, false, ELITE_NONE));
        g.startBattle(0);
        run(g, 1.5f);
        check(playing(g) == Track::Queen, "the Queen's battle plays her theme");
        Enemy& q = g.foes()[0];
        q.intent = Intent::Fly;
        g.enemyAct(0, false);
        const float q1 = leftAt(g, Track::Queen), q2 = spot(g);
        check(playing(g) == Track::QueenRage, "her phase 2 plays the phase 2 version");
        check(near(q1, q2), "phase 2 starts at the same spot (" + std::to_string(q1) + " -> " + std::to_string(q2) + ")");
    }
    {
        auto kp = std::make_unique<Game>();
        Game& k = *kp;
        k.audio.musicVolume = 0.5f;
        waitMusic(k, 1);
        k.mode = MODE_DEMON_KING;
        k.openKing();
        waitMusic(k, 2);
        check(k.audio.musicSet == 2, "Demon King songs made, Heroes Mode songs freed: Explore " +
              std::to_string(k.audio.trackBufs[static_cast<int>(Track::Explore)].getSampleCount()) + " samples");
        k.kingNewRule = KingRule::Persistent; k.kingNewDifficulty = 1; k.newKing();
        k.king.seed = 71517; k.king.dp = 4000;
        run(k, 1.5f);
        check(playing(k) == Track::KingPrep, "planning plays the quiet version");
        const int v1 = voice(k);
        k.kingSelected = KING_THRONE;
        k.kingRecruit(0);
        k.kingSelected = 1;
        k.kingEditRoom(true);
        k.kingRecruit(3);
        k.king.command = !k.king.command;
        k.king.command = !k.king.command;
        check(playing(k) == Track::KingPrep && voice(k) == v1 && k.audio.music[v1].getStatus() == sf::Sound::Playing,
              "buying, building and Command/Watch do not restart it");
        run(k, 0.3f);
        k.king.serial = 13; k.king.command = false; k.king.speed = 4;
        k.startInvasion();
        const float p2 = leftAt(k, Track::KingPrep), i1 = spot(k);
        check(playing(k) == Track::KingInvasion, "the invasion plays the invasion version");
        check(near(p2, i1), "at the same spot (" + std::to_string(p2) + " -> " + std::to_string(i1) + ")");
        bool throne = false;
        for (int f = 0; f < 400000 && k.king.phase == KingPhase::Invasion; ++f) {
            k.update(1.f / 60.f);
            throne = throne || playing(k) == Track::KingThrone;
        }
        check(throne, "invaders at the throne play the throne version");
        run(k, 0.2f);
        check(playing(k) == Track::KingPrep, "after the invasion it goes back to the quiet version");
        k.activate(W_KING_BACK);
        run(k, 0.1f);
        check(!k.kingActive && playing(k) == Track::Menu, "leaving goes back to the menu theme");
        waitMusic(k, 1);
        check(k.audio.musicSet == 1 && k.audio.trackBufs[static_cast<int>(Track::KingThrone)].getSampleCount() == 0,
              "back in the menu, the Demon King songs are freed");
    }
    if (failures) { std::cout << failures << " music checks failed\n"; return 1; }
    std::cout << "Music flow passed\n";
}
