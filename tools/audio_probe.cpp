// Run with a display: DISPLAY=:92 ./audio_probe. Plays scripted battles for every class against every monster kind with the sound log on, and a
// Demon King invasion in Watch and in Command, then prints which sounds each event really started.
#include "../src/persist.hpp"
#include <memory>
// Names of the sounds, in the order of enum class Sfx (src/audio.hpp). Update when adding sounds.
static const char* SFX_N[] = {"Click","Swing","Hit","Crit","Hurt","Dodge","Heal","LevelUp","EnemyDie","Door","Bubble","Fire","Charge","Smash","Shield","Roar","Flee","Pickup","Encounter","Victory","GameOver","Error","Frost","Zap","Flap","Screech","Coin","Holy","Smoke","Chomp","Unlock","Whoosh","SwordSwing","SwordHit","ShieldBash","AxeSwing","AxeHit","BowRelease","ArrowWhistle","ArrowHit","DaggerSwish","DaggerHit","MaceSwing","MaceHit","KatanaSlash","KatanaCut","SpearThrust","SpearHit","LanceSweep","RuneHum","FistWhoosh","FistHit","HammerSwing","HammerHit","BoneWhisper","BoneRise","MageCharge","ArcaneCast","ArcaneHit","FireLaunch","FireHit","IceHit","DarkHit","HolyHit","HolyChime","CritLayer","Whiff","BlockClank","HurtArmor","HurtLight","HurtHeavy","HeroFall","WetAttack","WetHurt","WetDie","BatHurt","BatDie","BoneClack","BoneHurt","BoneDie","ClawRake","FleshHurt","BeastDie","TotemKnock","Chant","SpectralAttack","SpectralHurt","SpectralDie","ClubSwing","OgreHurt","HeavyDie","StoneSlam","StoneHurt","StoneDie","BladeCut","BossDie","DragonInhale","MagmaPulse","QueenRage","KingHorn","MimicCreak","MimicKingCreak","BloodRitual","AnvilClang","SlimeKingCall","BoneLordCall","MatriarchCall","LichCall","WarHorn","PitGrowl","TotemDrum","FireCrackle","PactSeal","AltarHum","InvasionHorn","RoomFall","ThroneAlarm"};
static_assert(std::size(SFX_N) == static_cast<std::size_t>(Sfx::Count), "update SFX_N");
#include <memory>
#include <map>
#include <set>
using Log = std::vector<std::tuple<float, Sfx, bool>>;
static std::map<std::string, std::map<std::string, int>> table;
static void take(Log& log, size_t& seen, const std::string& label) {
    for (; seen < log.size(); ++seen) table[label][SFX_N[(int)std::get<1>(log[seen])]]++;
}
int main() {
    if (!loadFont()) return 1;
    for (int c = 0; c < CLASS_COUNT; ++c)
        for (int k = 0; k < ENEMY_KINDS; ++k) {
            auto gp = std::make_unique<Game>(); Game& g = *gp;
            Log log; g.audio.log = &log; size_t seen = 0;
            g.audio.sfxVolume = 0.8f; g.mode = 0; g.difficulty = 1; g.profile.bestStoryWin = 3;
            g.newRun((ClassType)c); g.runSeed = 1000 + k; g.loadRoom();
            g.mobs.clear(); g.mobs.emplace_back();
            { Enemy e = g.makeEnemy((EnemyKind)k, false, ELITE_NONE); e.maxHp *= 6; e.hp = e.maxHp; e.shownHp = e.ghostHp = (float)e.hp; g.mobs[0].squad.push_back(e); }
            g.hero.maxHp = g.hero.hp = 999999; g.hero.maxMp = g.hero.mp = 9999;
            g.startBattle(0);
            take(log, seen, "battle start");
            const std::string cn = CLASSES[c].name, kn = std::string("foe ") + ENEMIES[k].name;
            int lastTurn = -1, tries = 0;
            for (int f = 0; f < 60 * 120 && g.result == BattleResult::None; ++f) {
                g.audio.sfxVolume = 0.8f;
                if (!g.busy() && g.state == State::Battle) {
                    tries = g.turnCount == lastTurn ? tries + 1 : 0; lastTurn = g.turnCount;
                    int a = 1; std::string what = "basic";
                    const int t = g.turnCount % 4;
                    if (tries == 0 && !g.skillsLocked() && t < 2 && g.hero.skillCd[t] == 0) { a = 2 + t; what = t ? "skill 2" : "skill 1"; }
                    else if (tries == 0 && t == 2) { a = 4; what = "defend"; }
                    if (tries > 1) { a = 1; what = "basic"; }
                    g.battleAction(a);
                    // the hero's own action: sounds in the next 0.55 s
                    for (int i = 0; i < 33; ++i) { g.update(1.f / 60.f); }
                    take(log, seen, cn + " | " + what);
                    continue;
                }
                g.update(1.f / 60.f);
                take(log, seen, kn);
            }
            for (int i = 0; i < 120; ++i) g.update(1.f / 60.f);
            take(log, seen, kn + " (end)");
        }
    for (int cmd = 0; cmd < 2; ++cmd) {
        auto kp = std::make_unique<Game>(); Game& k = *kp;
        Log log; k.audio.log = &log; size_t seen = 0;
        k.audio.sfxVolume = 0.8f;
        k.mode = MODE_DEMON_KING; k.openKing();
        k.kingNewRule = KingRule::Persistent; k.kingNewDifficulty = 1; k.newKing();
        k.king.seed = 71517; k.king.dp = 4000; k.kingSelected = KING_THRONE;
        for (int r = 0; r < 2; ++r) k.kingRecruit(r);
        k.kingSelected = 1; k.kingEditRoom(true);
        for (int r = 3; r < 5; ++r) k.kingRecruit(r);
        k.king.serial = 13; k.king.command = cmd; k.king.speed = 4;
        k.startInvasion();
        const std::string lab = cmd ? "DK Command" : "DK Watch";
        int f = 0, moves = 0;
        for (; f < 400000 && k.king.phase == KingPhase::Invasion; ++f) {
            k.audio.sfxVolume = 0.8f;
            if (cmd && k.kingWaiting()) { k.kingCommand(++moves % 3 == 0, 0); }
            k.update(1.f / 60.f);
            take(log, seen, lab);
        }
        std::cout << lab << " frames " << f << " groups " << k.king.group + 1 << " lost " << k.king.lost << " commands " << moves << "\n";
    }
    for (auto& [label, m] : table) {
        std::cout << label << ":";
        for (auto& [n, cnt] : m) std::cout << " " << n << "x" << cnt;
        std::cout << "\n";
    }
}
