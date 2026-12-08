// Plays a new Story run (Normal) from the start to the first boss with a simple bot, and at
// every new room saves the run, throws the game away and continues from a fresh game that loads
// the save (like closing and reopening the exe). Checks that what the save promises comes back.
// Build like the game with this file instead of dungeon_sfml.cpp; run with a display and an
// isolated XDG_DATA_HOME. Prints "Playthrough passed" or the first difference.
#include "../src/persist.hpp"
#include <memory>

namespace {
int failures = 0;
void expect(bool ok, const std::string& what) {
    if (!ok) { std::cout << "MISMATCH: " << what << '\n'; ++failures; }
}

struct Snapshot {
    int depth, hp, maxHp, mp, gold, level, xp, kills, statPoints, potions, bag, node, theme, alive, mobHp;
    std::string equip;
    float x, y;
};

Snapshot snap(const Game& g) {
    Snapshot s{g.depth, g.hero.hp, g.hero.maxHp, g.hero.mp, g.hero.gold, g.hero.level, g.hero.xp, g.hero.kills,
               g.hero.statPoints, g.hero.cons[C_POTION], static_cast<int>(g.hero.bag.size()), static_cast<int>(g.nodeType),
               static_cast<int>(g.theme), 0, 0, "", g.hero.pos.x, g.hero.pos.y};
    for (const auto& mob : g.mobs)
        for (const auto& e : mob.squad)
            if (e.alive) { ++s.alive; s.mobHp += e.hp; }
    for (const auto& item : g.hero.equip) {
        s.equip += std::to_string(item.slot) + ':' + std::to_string(item.rarity) + ':' + std::to_string(item.kind);
        for (int v : item.stat) s.equip += ',' + std::to_string(v);
        s.equip += '|';
    }
    return s;
}

void compare(const Snapshot& a, const Snapshot& b, int room) {
    const std::string at = " (room " + std::to_string(room) + ")";
    expect(a.depth == b.depth, "depth" + at);
    expect(a.hp == b.hp && a.maxHp == b.maxHp, "hero HP" + at);
    expect(a.mp == b.mp, "mana/stamina" + at);
    expect(a.gold == b.gold, "gold" + at);
    expect(a.level == b.level && a.xp == b.xp, "level/xp" + at);
    expect(a.kills == b.kills, "kills" + at);
    expect(a.statPoints == b.statPoints, "attribute points" + at);
    expect(a.potions == b.potions && a.bag == b.bag, "potions/bag" + at);
    expect(a.equip == b.equip, "equipment" + at);
    expect(a.node == b.node && a.theme == b.theme, "room type/theme" + at);
    expect(a.alive == b.alive && a.mobHp == b.mobHp, "monsters left in the room" + at);
    expect(std::abs(a.x - b.x) < 0.5f && std::abs(a.y - b.y) < 0.5f, "hero position in the room" + at);
}
}  // namespace

int main() {
    if (!loadFont()) return 1;
    auto game = std::make_unique<Game>();
    game->mode = 0;          // Story
    game->difficulty = 1;    // Normal
    game->newRun(ClassType::Swordsman);
    game->runSeed = 424242;
    game->loadRoom();
    const int bossDepth = game->bossSpacing();
    int reloads = 0, battles = 0, lastDepth = -1, step = 0;
    bool bossBeaten = false;
    for (; step < 400000 && !bossBeaten; ++step) {
        Game& g = *game;
        switch (g.state) {
            case State::Exploring: {
                g.update(1.f / 30.f);
                if (g.state != State::Exploring) break;
                if (g.depth != lastDepth) {   // a new room: save, "close" and reopen
                    lastDepth = g.depth;
                    const Snapshot before = snap(g);
                    g.saveRun();
                    auto reopened = std::make_unique<Game>();
                    expect(reopened->loadRun(), "loadRun");
                    if (reopened->state != State::Exploring) reopened->state = State::Exploring;
                    compare(before, snap(*reopened), g.depth);
                    game = std::move(reopened);
                    ++reloads;
                    break;
                }
                if (g.hero.statPoints > 0) { g.state = State::Character; break; }
                int target = -1;
                for (int i = 0; i < static_cast<int>(g.mobs.size()) && target < 0; ++i)
                    for (const auto& e : g.mobs[i].squad) if (e.alive) { target = i; break; }
                if (target >= 0) {
                    // Mid-room save after a fight: half the room is cleared.
                    if (battles % 3 == 2) {
                        const Snapshot before = snap(g);
                        g.saveRun();
                        auto reopened = std::make_unique<Game>();
                        expect(reopened->loadRun(), "loadRun mid-room");
                        reopened->state = State::Exploring;
                        compare(before, snap(*reopened), g.depth);
                        game = std::move(reopened);
                        ++reloads;
                    }
                    game->startBattle(target);
                    ++battles;
                } else if (g.nodeType == NodeType::Boss && g.depth >= bossDepth) {
                    bossBeaten = true;
                } else g.openMap();
                break;
            }
            case State::Battle:
                g.update(1.f / 30.f);
                if (!g.busy() && g.result == BattleResult::None) {
                    // A refused action leaves the turn open: fall back to a basic attack next time.
                    static int lastTurn = -1, tries = 0;
                    tries = g.turnCount == lastTurn ? tries + 1 : 0;
                    lastTurn = g.turnCount;
                    if (tries == 0 && g.hero.hp * 3 < g.hero.maxHp && g.hero.cons[C_POTION] > 0) g.battleAction(5);
                    else if (tries <= 1 && !g.skillsLocked() && g.hero.skillCd[0] == 0 && g.hero.mp >= g.skillCost(0)) g.battleAction(2);
                    else g.battleAction(1);
                }
                if (g.result != BattleResult::None) for (int i = 0; i < 400 && g.state == State::Battle; ++i) g.update(1.f / 30.f);
                break;
            case State::PerkChoice: g.choosePerk(0); break;
            case State::Map: {
                int pick = 0;
                for (int i = 0; i < static_cast<int>(g.options.size()); ++i) {
                    const auto t = g.options[i].type;
                    if (t == NodeType::Boss || (t == NodeType::Rest && g.hero.hp * 2 < g.hero.maxHp)) { pick = i; break; }
                    if (t == NodeType::Fight) pick = i;
                }
                g.chooseNode(pick);
                break;
            }
            case State::Character:   // spend points like a player: Strength and Constitution in turn
                for (int i = 0; g.pendingTotal() < g.hero.statPoints; ++i) g.addPoint(i % 2 ? 3 : 0, 1);
                g.closeCharacter(true);
                g.state = State::Exploring;
                break;
            case State::Shop: case State::Treasure: case State::Altar: case State::AltarChoice:
            case State::Blacksmith:
                g.state = State::Exploring;
                break;
            case State::Rest:
                if (g.hero.statPoints == 0) g.activate(W_REST);
                g.state = State::Exploring;
                break;
            case State::Mystery: case State::MysteryResult:
                g.layoutWidgets();
                if (!g.widgets.empty()) g.activate(g.widgets.front().id);
                if (g.state == State::Mystery || g.state == State::MysteryResult) g.state = State::Exploring;
                break;
            case State::GameOver: case State::Victory:
                std::cout << "Run ended at depth " << g.depth << " (" << (g.state == State::Victory ? "won" : "lost") << ")\n";
                step = 400000;
                break;
            default:
                g.update(1.f / 30.f);
                break;
        }
    }
    if (!bossBeaten)
        std::cout << "Stopped: state " << static_cast<int>(game->state) << ", room type " << static_cast<int>(game->nodeType)
                  << ", hero HP " << game->hero.hp << ", step " << step << ", busy " << game->busy() << ", result "
                  << static_cast<int>(game->result) << ", turn " << game->turnCount << ", intro " << game->battleIntro << '\n';
    if (game->state == State::Battle && game->inBattle())
        for (const auto& e : game->foes()) std::cout << "  foe " << static_cast<int>(e.kind) << " hp " << e.hp << " alive " << e.alive << '\n';
    std::cout << "Depth " << game->depth << ", battles " << battles << ", save and reopen " << reloads << " times, boss "
              << (bossBeaten ? "beaten" : "not reached") << '\n';
    if (!bossBeaten) ++failures;

    // Demon King: a long invasion (three hero groups) in Watch. At every new room or group the
    // campaign is saved, the game is thrown away, and a fresh game reopens it and picks Continue.
    {
        auto king = std::make_unique<Game>();
        king->mode = MODE_DEMON_KING;
        king->openKing();
        king->kingNewRule = KingRule::Persistent;
        king->kingNewDifficulty = 1;
        king->newKing();
        king->king.seed = 71517;
        king->king.dp = 2000;
        king->kingSelected = KING_THRONE;
        for (int r = 0; r < 3; ++r) king->kingRecruit(r);
        king->kingSelected = 1;
        king->kingEditRoom(true);
        for (int r = 3; r < 6; ++r) king->kingRecruit(r);
        king->king.serial = 21;   // four hero groups
        king->king.command = false;
        king->king.speed = 4;
        king->startInvasion();
        const int groups = king->kingGroups(king->king.serial);
        int lastRoom = -1, lastGroup = -1, kingReloads = 0, frames = 0;
        const auto state = [](const Game& g) {
            std::vector<int> v{g.king.group, g.king.room, g.king.invader, g.king.serial, g.king.dp, g.king.kingHp,
                               static_cast<int>(g.king.roster.size())};
            for (const auto& unit : g.king.roster) { v.push_back(unit.hp); v.push_back(unit.room); v.push_back(unit.xp); }
            for (int k : g.king.kills) v.push_back(k);
            return v;
        };
        for (; frames < 200000 && king->king.phase == KingPhase::Invasion; ++frames) {
            king->update(1.f / 60.f);
            if (king->king.phase != KingPhase::Invasion) break;
            if (king->king.group == lastGroup && king->king.room == lastRoom) continue;
            lastGroup = king->king.group;
            lastRoom = king->king.room;
            const auto before = state(*king);
            expect(king->saveKing(), "saveKing");
            king = std::make_unique<Game>();
            king->mode = MODE_DEMON_KING;
            king->openKing();
            expect(king->state == State::KingStart && king->kingSlots[0].invading, "Demon King reopens on the saved campaigns screen");
            king->kingActivate(W_KING_SLOT + 0);
            expect(king->king.phase == KingPhase::Invasion, "invasion still running after Continue");
            const auto after = state(*king);
            if (before != after) {
                std::cout << "  group " << before[0] << " room " << before[1] << ":";
                for (std::size_t i = 0; i < before.size() && i < after.size(); ++i)
                    if (before[i] != after[i]) std::cout << " [" << i << "] " << before[i] << "->" << after[i];
                std::cout << '\n';
            }
            expect(before == after, "Demon King state after reopening (group " + std::to_string(before[0]) + ", room " +
                                    std::to_string(before[1] + 1) + ")");
            ++kingReloads;
        }
        std::cout << "Demon King: " << groups << " hero groups, " << frames << " frames, save and reopen " << kingReloads
                  << " times, ended " << (king->king.phase == KingPhase::Results ? (king->king.lost ? "lost" : "won") : "unfinished") << '\n';
        if (king->king.phase != KingPhase::Results || lastGroup + 1 < groups) {
            std::cout << "MISMATCH: the invasion did not reach its last group and results\n";
            ++failures;
        }
    }
    std::cout << (failures ? "Playthrough FAILED" : "Playthrough passed") << '\n';
    return failures ? 1 : 0;
}
