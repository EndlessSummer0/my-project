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
    std::cout << (failures ? "Playthrough FAILED" : "Playthrough passed") << '\n';
    return failures ? 1 : 0;
}
