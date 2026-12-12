// Included after the shared drawing, combat, and persistence implementations.
#pragma once
#include <tuple>
#include "king_awakening.hpp"

bool kingLayoutValid(unsigned mask);
bool kingAdjacent(int a, int b);
std::array<int, KING_ROOMS> kingDistances(unsigned open, int start);
constexpr int kingBaseRoomCapacity(KingRoom type) {
    return type == KingRoom::Combat ? 3 : type == KingRoom::Throne ? 2 : 0;
}

int kingAdvanceLevels(const KingCampaign& king, int wave, int party, int index) {
    if (!king.defense28() || party != 3 || wave < 9 || wave >= KING_GOAL) return 0;
    return 1 + (wave >= 22 && index == (wave - 22) % 3);
}

int kingGuard(const KingCampaign& king, unsigned mask) {
    const auto distance = kingDistances(mask & ~(1u << KING_THRONE), 0);
    int guard = -1;
    for (int i = 0; i < KING_ROOMS; ++i)
        if (distance[i] >= 0 && kingAdjacent(i, KING_THRONE) && (mask & (1u << i)) &&
            king.slots[i].type == KingRoom::Combat && (guard < 0 || distance[i] > distance[guard]))
            guard = i;
    return guard;
}

std::array<int, 3> kingWeightSlots(const KingCampaign& king, unsigned mask, int room) {
    if (!(mask & (1u << room))) return {};
    if (room == KING_THRONE) return {0, 0, kingBaseRoomCapacity(KingRoom::Throne)};
    if (king.slots[room].type != KingRoom::Combat) return {};
    if (!king.defense28()) return {0, 0, kingBaseRoomCapacity(KingRoom::Combat)};
    const auto distance = kingDistances(mask, 0);
    if (room == kingGuard(king, mask)) return {0, 1, 2};
    const int early = __builtin_popcount(mask) > KING_LEGACY_ROOMS ? king.longRestriction : king.shortRestriction;
    if (distance[room] < early) return {2, 0, 1};
    if (distance[room] < 5) return {1, 1, 1};
    return {0, 2, 1};
}

bool kingFormationFits(const KingCampaign& king, unsigned mask, int room, const KingDefender* extra = nullptr) {
    auto slots = kingWeightSlots(king, mask, room);
    std::array<int, 3> used{};
    for (const auto& unit : king.roster) {
        if (&unit != extra && unit.room == room && unit.hp > 0 && !unit.recovery)
            ++used[static_cast<int>(KING_WEIGHTS[unit.recruit])];
    }
    if (extra && extra->awakened && std::any_of(king.roster.begin(), king.roster.end(), [&](const KingDefender& unit) {
            return &unit != extra && unit.room == room && unit.awakened;
        })) return false;
    if (extra) ++used[static_cast<int>(KING_WEIGHTS[extra->recruit])];
    return used[2] <= slots[2] && used[2] + used[1] <= slots[2] + slots[1] &&
           used[2] + used[1] + used[0] <= slots[2] + slots[1] + slots[0];
}

int kingBlockedEdit(const KingCampaign& king, unsigned mask) {
    for (int room = 0; room < KING_ROOMS; ++room) {
        if (!(mask & (1u << room)) && std::any_of(king.roster.begin(), king.roster.end(),
                [room](const KingDefender& unit) { return unit.room == room; })) return room;
        if (!kingFormationFits(king, mask, room)) return room;
    }
    return -1;
}
int kingUpgradeCost(int level);
std::string kingUpgradeEffect(KingRoom type, int level);
extern const sf::Color KING_FAMILY_COLORS[];
int kingItemCount(const KingCampaign& campaign) {
    return static_cast<int>(campaign.vault.size() + campaign.loot.size() + campaign.recovered.size() +
        std::count_if(campaign.roster.begin(), campaign.roster.end(), [](const KingDefender& u) { return u.gear.valid(); }));
}
bool kingHasCombat(const KingCampaign& king, unsigned rooms, int exceptId);
Theme kingRoomTheme(KingRoom room) {
    constexpr Theme themes[] = {Theme::Bones, Theme::Forge, Theme::Swamp, Theme::Throne, Theme::Crypt, Theme::Lair};
    return themes[static_cast<int>(room)];
}

int kingGearStat(const Item& item, Stat stat) {
    if (!item.valid()) return 0;
    const int cap = stat == ST_HP ? 8 : stat == ST_DODGE ? 4 : 3;
    return std::clamp((std::max(0, item.stat[stat]) + 3) / 4, 0, cap);
}

int kingEvolutionPrice(const KingDefender& unit) { return 30 + KING_RECRUITS[unit.recruit].price / 2; }

KingInvader kingSoloCheckpoint(const KingCampaign& k) {
    return {k.hp, k.mp, k.poison, k.poisonDmg, k.burn, k.burnDmg, k.weak, k.sunder,
            k.smoke, k.barrier, k.barrierTurns, k.curseMask, k.trapDamage, k.potions};
}

void kingRestoreSoloCheckpoint(KingCampaign& k, const KingInvader& invader) {
    k.hp = invader.hp; k.mp = invader.mp;
    k.poison = invader.poison; k.poisonDmg = invader.poisonDmg;
    k.burn = invader.burn; k.burnDmg = invader.burnDmg;
    k.weak = invader.weak; k.sunder = invader.sunder;
    k.smoke = invader.smoke; k.barrier = invader.barrier; k.barrierTurns = invader.barrierTurns;
    k.curseMask = invader.curseMask; k.trapDamage = invader.trapDamage;
    k.potions = invader.potions;
}

KingInvader kingCaptureHero(const Hero& hero, int curseMask, int trapDamage) {
    return {hero.hp, hero.mp, hero.poisonTurns, hero.poisonDmg, hero.burnTurns, hero.burnDmg,
            hero.weakTurns, hero.sunderTurns, hero.smokeTurns, hero.barrier, hero.barrierTurns,
            curseMask, trapDamage, hero.cons[C_POTION]};
}

void kingRestoreHeroAilments(Hero& hero, const KingInvader& invader) {
    hero.poisonTurns = invader.poison; hero.poisonDmg = invader.poisonDmg;
    hero.burnTurns = invader.burn; hero.burnDmg = invader.burnDmg;
    hero.weakTurns = invader.weak; hero.sunderTurns = invader.sunder;
}

void kingRestoreHeroWard(Hero& hero, const KingInvader& invader) {
    hero.smokeTurns = invader.smoke; hero.barrier = invader.barrier; hero.barrierTurns = invader.barrierTurns;
}

#include "king_save.hpp"
int Game::kingDefenderMax(const KingDefender& unit) const {
    const int base = ENEMIES[static_cast<int>(KING_RECRUITS[unit.recruit].kind)].hp;
    return base + base * (unit.level() - 1) / 20 + (unit.evolved ? std::max(4, base / 6) : 0) + kingGearStat(unit.gear, ST_HP) + (unit.awakened ? std::max(3, base / 12) : 0);
}

void Game::openKing() {
    kingDailySlot = false;
    kingActive = true;
    audio.useMusicSet(2);   // the Demon King's songs; the Heroes Mode ones are freed
    audio.playTrack(Track::KingPrep, 1.f, 1.5f);
    kingPreviousDifficulty = difficulty;
    difficulty = 1;
    kingStepDebt = 0.f;
    kingUnreadable = false;
    kingSaveFailed = false;
    kingSelected = 0;
    kingDeleteArm = -1;
    runActive = false;
    focusId = -1;
    log.clear();
    clearEffects();
    king = KingCampaign{};
    readKingSlots();
    bool any = false;
    for (const auto& slot : kingSlots) {
        any = any || slot.used;
        if (slot.readable && slot.lost && slot.wins > profile.demonKingBest) {
            profile.demonKingBest = slot.wins;
            saveProfile();
        }
    }
    if (any) state = State::KingStart;   // saved campaigns: continue one, delete one or start a new one
    else { kingReplaceFromStart = false; startKingInSlot(0, false); }
    focusId = -1;
}

// A short summary of every save slot, read without touching the open campaign.
void Game::readKingSlots() {
    for (int i = 0; i < KING_SAVE_SLOTS; ++i) {
        KingSlotInfo info;
        info.used = fileExists(KING_SLOT_FILES[i]);
        if (info.used) {
            const auto kv = readKeyValues(KING_SLOT_FILES[i]);
            const auto meta = getInts(kv, "campaign");
            const auto progress = getInts(kv, "progress");
            const auto final = getInts(kv, "kingFinal");
            info.readable = getInt(kv, "version", 0) == 1 && meta.size() == 11 && progress.size() >= 2;
            if (info.readable) {
                info.invading = meta[0] == static_cast<int>(KingPhase::Invasion);
                info.wins = std::max(0, meta[2]);
                info.serial = std::max(0, meta[4]);
                info.lost = meta[5] != 0;
                info.rule = std::clamp(progress[1], 0, 2);
                info.difficulty = std::clamp(getInt(kv, "kingDifficulty", 1), 0, 2);
                info.completed = final.size() > 9 && final[9] != 0;
            }
        }
        kingSlots[i] = info;
    }
}

int Game::kingFreeSlot() const {
    for (int i = 0; i < KING_SAVE_SLOTS; ++i) if (!kingSlots[i].used) return i;
    return -1;
}

// Opens the campaign saved in a slot and picks it up where it was left.
void Game::openKingSlot(int slot) {
    kingSlot = std::clamp(slot, 0, KING_SAVE_SLOTS - 1);
    kingDeleteArm = -1;
    focusId = -1;
    if (!loadKing()) {
        // Leave an unreadable file in place until the player deletes it or starts a campaign over it.
        king = KingCampaign{};
        king.phase = KingPhase::Results;
        king.lost = true;
        kingSaveFailed = kingUnreadable = true;
        state = State::KingResults;
        return;
    }
    if (king.phase != KingPhase::Invasion && king.lost && king.wins > profile.demonKingBest) {
        profile.demonKingBest = king.wins;
        saveProfile();
    }
    continueKing();
}

// Goes to the rule and difficulty screens for a new campaign that will be saved in this slot.
void Game::startKingInSlot(int slot, bool inheritFromLoaded) {
    kingNewSlot = std::clamp(slot, 0, KING_SAVE_SLOTS - 1);
    kingNewInherit = inheritFromLoaded;
    kingReplacing = kingSlots[kingNewSlot].used;
    kingNewRule = inheritFromLoaded ? king.rule : KingRule::Roguelike;
    kingDeleteArm = -1;
    state = State::KingSetup;
    focusId = -1;
}

// Picks the saved campaign up where it was left.
void Game::continueKing() {
    focusId = -1;
    if (king.phase == KingPhase::Invasion) advanceKing();
    else state = king.phase == KingPhase::Results ? State::KingResults : State::KingDungeon;
}

void Game::newKing() {
    resetKingParty();
    kingUnreadable = false;
    const bool inherit = king.lost && king.rule == KingRule::Roguelite && kingNewRule == KingRule::Roguelite;
    std::vector<Item> returned;
    if (inherit) {
        returned = std::move(king.vault);
        returned.insert(returned.end(), king.recovered.begin(), king.recovered.end());
    }
    king = KingCampaign{};
    king.tamerDefenderLosses = kingDailySlot ? -1 : 0;
    king.recovered = std::move(returned);
    kingFillVault();
    king.rule = kingNewRule;
    king.seed = static_cast<int>(std::random_device{}() & 0x7fffffffu);
    king.difficulty = difficulty = kingNewDifficulty;
    king.escalation = kingNewEscalation && kingNewDifficulty == 2 && !kingDailySlot && difficultyOpen(ESCALATION_DIFFICULTY, 0);
    if (difficulty == 2 && !kingDailySlot) {
        const char* variant = std::getenv("DQ_HARD_DEFENSE");
        if (variant && std::string_view(variant) == "28") {
            king.shortRestriction = 2;
            king.longRestriction = 3;
        }
    }
    if (king.rule == KingRule::Roguelite) king.dp += std::min(100, profile.demonKingBest / 3 * 10);
    kingSelected = 0;
    state = State::KingDungeon;
    focusId = -1;
    saveKing();
}

bool Game::kingCommit(KingCampaign before) {
    if (saveKing()) return true;
    king = std::move(before);
    return false;
}

int Game::kingRoomCount(int room) const {
    return static_cast<int>(std::count_if(king.roster.begin(), king.roster.end(), [room](const KingDefender& u) { return u.room == room && u.hp > 0 && !u.recovery; }));
}

int Game::kingRoomCapacity(int room) const {
    if (!(king.built & (1u << room))) return 0;
    return kingBaseRoomCapacity(king.slots[room].type);
}

bool Game::kingCanAssign(int room, const KingDefender& unit) const {
    return kingFormationFits(king, king.built, room, &unit);
}

bool Game::kingRoomShows(const KingDefender& unit) const {
    return kingRoomCapacity(kingSelected) > 0 && (unit.room == kingSelected || unit.room < 0);
}

void Game::kingHealDefender(KingDefender& unit) {
    if ((unit.hp <= 0 || unit.recovery) && unit.room >= 0 && !kingCanAssign(unit.room, unit))
        unit.room = -1;
    unit.hp = kingDefenderMax(unit);
    unit.recovery = 0;
}

bool Game::kingRecruit(int recruit) {
    if (king.phase != KingPhase::Planning || recruit < 0 || recruit >= static_cast<int>(std::size(KING_RECRUITS)) ||
        king.roster.size() >= KING_ROSTER_LIMIT || king.dp < KING_RECRUITS[recruit].price) return false;
    KingCampaign before = king;
    KingDefender unit{king.nextId++, recruit, -1, 0, 0};
    if (kingCanAssign(kingSelected, unit)) unit.room = kingSelected;
    unit.hp = kingDefenderMax(unit);
    king.dp -= KING_RECRUITS[recruit].price;
    king.roster.push_back(unit);
    if (!kingCommit(std::move(before))) return false;
    kingRecord(static_cast<int>(KING_RECRUITS[recruit].kind), 0);
    if (unit.room < 0) contextTip(TipReserve, "This defender is in reserve. Open a Combat room to assign it.");
    saveProfile();
    return true;
}

#include "king_invasion.hpp"
#include "king_ui.hpp"
int Game::kingThreat() const {
    const int rank = king.dailyDay ? king.serial : std::max(0, king.wins - king.threatPenalty);
    int threat = 0;
    while (threat < 4 && rank >= KING_THRESHOLDS[threat + 1]) ++threat;
    return threat;
}

int kingBasePartySize(int threat) {
    return threat >= 2 ? 3 : threat == 1 ? 2 : 1;
}

int Game::kingParty() const {
    if (kingFinalNext()) return 3;
    return std::max(1, kingBasePartySize(kingThreat()) - (king.festival ? 1 : 0));
}

int Game::kingLevelFor(int threat) const {
    const int rank = king.dailyDay ? king.serial : std::max(0, king.wins - king.threatPenalty);
    const int difficulty = std::clamp(king.difficulty, 0, 2);
    return std::clamp(1 + threat + rank * KING_LEVEL_GROWTH[difficulty] / 100 + difficulty - 1, 1, 41);
}

ClassType Game::kingClass(int serial, int invader) const {
    return static_cast<ClassType>((serial - 1 + invader * 5 + ORIGINAL_CLASS_COUNT) % ORIGINAL_CLASS_COUNT);
}

int Game::kingPathRank(int path) const {
    for (int tier = 2; tier >= 0; --tier) if (king.perks[tier] == path) return tier + 1;
    return 0;
}

bool Game::kingRevive(int fi) {
    const int rank = kingPathRank(3);
    if (!rank || fi >= static_cast<int>(kingBattleIds.size()) || !kingBattleIds[fi]) return false;
    for (std::size_t i = 0; i < king.roster.size(); ++i) {
        const auto& unit = king.roster[i];
        if (unit.id != kingBattleIds[fi]) continue;
        const unsigned bit = 1u << i;
        if (king.reviveAttempts & bit) return false;
        king.reviveAttempts |= bit;
        std::mt19937 roll(static_cast<unsigned>(king.seed) ^ (12347u * king.serial + 27211u * unit.id));
        if (roll() % 100 >= static_cast<unsigned>(10 + 10 * rank)) return false;
        auto& foe = foes()[fi];
        foe.hp = std::max(1, foe.maxHp * 30 / 100);
        addLog(F("{0} rises again!", foeName(foe)));
        return true;
    }
    return false;
}

int Game::kingChaosBonus(int room) const {
    const int rank = kingPathRank(5);
    if (!rank) return 0;
    const unsigned open = kingOpenRooms();
    std::array<int, KING_ROOMS> rooms{};
    int count = 0;
    for (int i = 0; i < KING_ROOMS; ++i)
        if ((open & (1u << i)) && kingRoomCapacity(i)) rooms[count++] = i;
    if (!count) return 0;
    const int serial = king.serial + (king.phase == KingPhase::Invasion ? 0 : 1);
    const unsigned roll = dailyHash(static_cast<unsigned>(king.seed) ^ (82471u * serial));
    const auto first = roll % count;
    if (rooms[first] == room) return rank == 1 ? 10 : 15;
    if (rank == 3 && count > 1 && rooms[(first + 1 + (roll / count) % (count - 1)) % count] == room) return 15;
    return 0;
}

int Game::kingPerkStrength(int path) const {
    int total = 0;
    for (int i = 0; i < 3; ++i) {
        if (king.perks[i] != path) continue;
        total += path == 0 ? 2 + i : path == 1 ? (i == 0 ? 0 : i + 1) : 8 + i * 2;
    }
    return total;
}

int Game::kingMaxHp() const {
    const int raw = DEMON_KING_STATS.hp + (king.level() - 1) * 6 + (king.perks[0] == 1 ? 8 : 0);
    return (raw + 6 * king.royal[KR_QUEEN]) * (100 + 10 * (king.slots[KING_THRONE].level - 1)) / 100;
}

int Game::kingPendingPerk() const {
    for (int i = 0; i < 3; ++i)
        if (king.level() >= 3 * (i + 1) && king.perks[i] < 0) return i;
    return -1;
}

bool Game::kingEvolve(int index) {
    if (king.phase != KingPhase::Planning || index < 0 || index >= static_cast<int>(king.roster.size())) return false;
    auto& unit = king.roster[index];
    const EnemyKind kind = KING_RECRUITS[unit.recruit].kind;
    if (unit.level() != 5 || unit.evolved || kingEvolution(kind) == kind || king.dp < kingEvolutionPrice(unit)) return false;
    KingCampaign before = king;
    king.dp -= kingEvolutionPrice(unit);
    const int beforeHp = kingDefenderMax(unit);
    unit.evolved = true;
    if (unit.hp > 0) unit.hp += kingDefenderMax(unit) - beforeHp;
    if (!kingCommit(std::move(before))) return false;
    kingRecord(static_cast<int>(kingEvolution(kind)), 0);
    saveProfile();
    awardKingMedal(2);
    return true;
}

bool Game::kingWaiting() const {
    if (kingInParty()) return king.command && partyScene && state == State::Battle && partyDelay <= 0.f &&
        partyCursor < partyOrderSize && partyOrder[partyCursor] >= 3 &&
        foes()[partyOrder[partyCursor] - 3].alive && !foes()[partyOrder[partyCursor] - 3].stunned &&
        !foes()[partyOrder[partyCursor] - 3].frozen;
    if (!king.command || kingReleased || state != State::Battle || result != BattleResult::None ||
        actQueue.empty() || pendingEnemyImpact >= 0 || actTimer > .001f) return false;
    const auto& next = foes()[actQueue.front()];
    return next.alive && !next.stunned && !next.frozen;
}

std::pair<Intent, int> Game::kingSpecial(int fi) const {
    const auto& e = foes()[fi];
    const auto opening = kingAwakenedMove(fi);
    if (opening.second >= 0) return opening;
    if (e.demonKing) {
        if (!e.phase2 && e.hp * 2 <= e.maxHp) return {Intent::Fly, 0};
        if (e.phase2) return {Intent::Drain, 1};
        if (king.perks[0] == 1) return {Intent::Fire, 0};
        return {Intent::Heavy, 0};
    }
    if (e.kind == EnemyKind::DemonKing) return {Intent::Heavy, 0};   // Abyss Cleave
    if (e.kind == EnemyKind::VampireLord) return {Intent::Drain, 1};   // Blood Feast
    switch (baseEnemy(e.kind)) {
        case EnemyKind::Slime: return {Intent::Heal, 0};
        case EnemyKind::Bat: case EnemyKind::Wraith: case EnemyKind::Mimic: return {Intent::Drain, 1};
        case EnemyKind::Skeleton: case EnemyKind::Golem: return {Intent::Heavy, 1};
        case EnemyKind::Lizard: return {Intent::Poison, 0};
        case EnemyKind::Shaman: return {Intent::Heal, 0};
        case EnemyKind::Demon: return {Intent::Fire, 0};
        default: return {Intent::Heavy, 0};
    }
}

void Game::kingCommand(bool special, int target) {
    if (!kingWaiting()) return;
    const int fi = actQueue.front();
    auto& e = foes()[fi];
    const auto [intent, cooldown] = kingSpecial(fi);
    if (special && e.cd[cooldown] != 0) { audio.play(Sfx::Error); return; }
    if (special && intent == Intent::Heal) {
        if (target < 0) {
            const bool canHeal = std::any_of(foes().begin(), foes().end(), [&](const Enemy& ally) {
                return ally.alive && ally.hp < ally.maxHp &&
                       (baseEnemy(e.kind) != EnemyKind::Slime || &ally == &e);
            });
            if (canHeal) { kingChoosingHeal = true; focusId = -1; }
            return;
        }
        if (target >= foeCount() || !foes()[target].alive || foes()[target].hp >= foes()[target].maxHp ||
            (baseEnemy(e.kind) == EnemyKind::Slime && target != fi)) return;
        e.healTarget = target;
    }
    e.intent = special ? intent : Intent::Attack;
    kingChoosingHeal = false;
    kingReleased = true;
    focusId = -1;
}
bool kingAdjacent(int a, int b) {
    return std::abs(KING_X[a] - KING_X[b]) + std::abs(KING_Y[a] - KING_Y[b]) == 1;
}

std::array<int, KING_ROOMS> kingDistances(unsigned open, int start) {
    std::array<int, KING_ROOMS> dist;
    dist.fill(-1);
    if (!(open & (1u << start))) return dist;
    std::array<int, KING_ROOMS> queue{};
    queue[0] = start;
    dist[start] = 0;
    int size = 1;
    for (int n = 0; n < size; ++n) {
        const int current = queue[n];
        for (int i = 0; i < KING_ROOMS; ++i) {
            if (!(open & (1u << i)) || dist[i] >= 0 || !kingAdjacent(current, i)) continue;
            dist[i] = dist[current] + 1;
            queue[size++] = i;
        }
    }
    return dist;
}

bool kingLayoutValid(unsigned mask) {
    const auto dist = kingDistances(mask, 0);
    if (dist[KING_THRONE] < 0) return false;
    for (int i = 0; i < KING_ROOMS; ++i)
        if ((mask & (1u << i)) && dist[i] < 0) return false;
    return true;
}

void Game::drawKingEditPreview(unsigned mask, float y) {
    if (!kingLayoutValid(mask)) {
        drawTextFit(window, T("This edit would disconnect the dungeon."), 400.f, y, 11, 735.f, sf::Color::White, true);
        return;
    }
    const int guard = kingGuard(king, mask);
    const int blocked = kingBlockedEdit(king, mask);
    std::string changes;
    for (int i = 0; i < KING_ROOMS; ++i) {
        if (!(mask & (1u << i))) continue;
        const auto slots = kingWeightSlots(king, mask, i);
        if (slots == kingWeightSlots(king, king.built, i)) continue;
        if (!changes.empty()) changes += " | ";
        changes += F("{0}: {1}/{2}/{3}", i + 1, slots[0], slots[1], slots[2]);
    }
    if (guard >= 0) changes = F("Final guard: room {0}", guard + 1) + " | " + changes;
    if (blocked >= 0) changes = F("Move defenders out of room {0} first.", blocked + 1) + " | " + changes;
    drawTextFit(window, changes, 400.f, y, 11, 735.f, sf::Color::White, true);
}

bool Game::kingEditRoom(bool build) {
    if (king.phase != KingPhase::Planning || kingSelected == 0 || kingSelected == KING_THRONE) return false;
    const auto bit = 1u << kingSelected;
    if (static_cast<bool>(king.built & bit) == build) return false;
    const unsigned candidate = king.built ^ bit;
    const int cost = 20 + 5 * __builtin_popcount(king.built);
    if (build && king.dp < cost) { audio.play(Sfx::Error); return false; }
    if (!kingLayoutValid(candidate)) {
        toast(T("Demon King"), T("Keep every room connected to the Entrance and Throne."), sf::Color(225, 140, 150));
        audio.play(Sfx::Error);
        return false;
    }
    if (king.defense28()) {
        const int blocked = kingBlockedEdit(king, candidate);
        if (blocked >= 0) {
            toast(T("Demon King"), F("Move defenders out of room {0} first.", blocked + 1), sf::Color(225, 140, 150));
            return false;
        }
    }
    KingCampaign before = king;
    king.built = candidate;
    if (king.closedRoom > 0 && !kingLayoutValid(candidate & ~(1u << king.closedRoom))) king.closedRoom = -1;
    if (!build) king.dp += kingRoomUpgradeRefund(kingSelected);
    king.slots[kingSelected] = {};
    if (build) king.dp -= cost;
    else {
        for (auto& unit : king.roster) if (unit.room == kingSelected) unit.room = -1;
        if (king.room == kingSelected) king.room = 0;
    }
    if (!kingCommit(std::move(before))) return false;
    if (build) awardKingMedal(5);
    return true;
}

int Game::kingPickRoom(int current, unsigned visited, const KingMemory& heroMemory) const {
    const auto dist = kingDistances(kingOpenRooms() & ~visited, KING_THRONE);
    int best = -1, bestScore = std::numeric_limits<int>::min();
    for (int i = 0; i < KING_ROOMS; ++i) {
        if (dist[i] < 0 || !kingAdjacent(current, i)) continue;
        int members = 0, hp = 0;
        for (const auto& unit : king.roster)
            if (unit.room == i && unit.hp > 0 && !unit.recovery) { ++members; hp += unit.hp; }
        if (i == KING_THRONE) { ++members; hp += king.kingHp; }
        const auto type = king.slots[i].type;
        const unsigned seed = 977u * king.serial + 313u * king.invader + 109u * current + 127u * i;
        int score = static_cast<int>((seed ^ (seed >> 7)) % 7);
        switch (heroMemory.personality) {
            case KP_BRAVE: score += 50 * members; break;
            case KP_GREEDY: score += type == KingRoom::Treasure ? 100 : 0; break;
            case KP_CAUTIOUS: score -= (type == KingRoom::Trap || type == KingRoom::Curse) ? 100 : 0; break;
            case KP_HUNTER: score -= hp * 8; break;
            case KP_ZEALOT: score -= dist[i] * 80; break;
        }
        if (heroMemory.id && i == heroMemory.room && heroMemory.personality != KP_ZEALOT) score -= 200;
        if (score > bestScore) { bestScore = score; best = i; }
    }
    return best;
}

KingMemory Game::kingPreview(int index, int offset) const {
    const int serial = king.serial + offset;
    if (king.dailyDay) {
        const unsigned roll = dailyHash(static_cast<unsigned>(king.seed) + 317u * serial + 59u * index);
        const int threat = serial >= 10 ? 4 : serial >= 6 ? 2 : serial >= 3 ? 1 : 0;
        const int cls = roll % ORIGINAL_CLASS_COUNT;
        const int level = std::max(1, 1 + threat + (serial - 1) / 4 - (threat >= 2 ? 3 : threat == 1 ? 2 : 0));
        return {0, cls, level + (serial == 10 && index == 2 ? 2 : 0), static_cast<int>((roll / 19u) % 5),
                static_cast<int>((roll / 87u) % 3), 0, 0};
    }
    const int party = kingParty();
    const int extra = kingAdvanceLevels(king, serial, party, index);
    const int partyPenalty = (party - 1) * 2 + (party == 3 && king.difficulty == 2 ? 1 : 0);
    if (offset == 1 && kingFinalNext()) {
        const int cls = static_cast<int>(kingClass(serial, index));
        return {0, cls, std::max(1, kingLevelFor(4) - partyPenalty) + (index == 2 ? KING_CHAMPION_LEVELS : 0), index == 2 ? KP_ZEALOT : KP_BRAVE, 0, 0, 0};
    }
    if (!king.memory.empty() && serial % 2 == 0 && index == 0) {
        auto remembered = king.memory.front();
        remembered.level = std::min(80, remembered.level + 1 + (serial / 2) % 2);
        if (partyPenalty) remembered.level = std::min(remembered.level, std::max(1, kingLevelFor(kingThreat()) - partyPenalty + 2));
        if (offset == 1 && king.treasureMap && party == 1) remembered.personality = KP_GREEDY;
        remembered.level += extra;
        return remembered;
    }
    const int cls = static_cast<int>(kingClass(serial, index));
    const int personality = offset == 1 && king.treasureMap && index == party - 1 ? KP_GREEDY : (serial - 1 + index * 2) % 5;
    return {0, cls, std::max(1, kingLevelFor(kingThreat()) - partyPenalty) + extra, personality, (serial + cls + index) % 3, 0, 0};
}

const char* kingHeroName(const KingMemory& memory) {
    constexpr const char* names[ORIGINAL_CLASS_COUNT][3] = {
        {"Alden","Rowan","Garrick"},{"Willow","Ash","Briar"},{"Brann","Eira","Tor"},
        {"Iris","Orin","Elara"},{"Rook","Nessa","Vale"},{"Lucan","Aurelia","Cedric"},
        {"Haru","Ren","Akira"},{"Alba","Perrin","Ivo"},{"Nyra","Tarin","Selene"},
        {"Jin","Lian","Kenji"},{"Mora","Silas","Vesper"},{"Sigrid","Borin","Yrsa"}
    };
    return names[memory.cls][memory.name];
}

void Game::kingRemember(KingTrail& trail) {
    auto& invader = trail.hero;
    if (!invader.id) invader.id = king.nextMemory++;
    invader.room = trail.worst;
    invader.type = static_cast<int>(king.slots[trail.worst].type);
    king.memory.erase(std::remove_if(king.memory.begin(), king.memory.end(),
        [&](const KingMemory& m) { return m.id == invader.id; }), king.memory.end());
    KingMemory remembered = invader;
    for (int i = 0; i < king.party; ++i)
        if (&trail == &king.trails[i]) remembered.level = std::max(1, remembered.level - kingAdvanceLevels(king, king.serial, king.party, i));
    king.memory.push_back(remembered);
    if (king.memory.size() > 8) king.memory.erase(king.memory.begin());
}

void Game::kingFinishTrail(bool defeated) {
    auto& trail = king.trails[king.invader];
    const int current = king.room;
    const unsigned retreatSeed = 199u * king.serial + 97u * king.invader + 59u * current + 7919u * king.group;
    const int chance = trail.hero.personality == KP_CAUTIOUS ? 75 :
                       trail.hero.personality == KP_HUNTER || trail.hero.personality == KP_GREEDY ? 30 : 0;
    const bool retreat = !defeated && current != KING_THRONE && king.hp * 4 < hero.maxHp &&
                         (retreatSeed ^ (retreatSeed >> 5)) % 100 < static_cast<unsigned>(chance);
    if (defeated || retreat) {
        king.rulerStage = 0;
        trail.result = retreat ? 2 : 1;
        if (retreat) { ++king.fled; kingRemember(trail); }
        else {
            ++king.kills[current];
            kingDropLoot();
            if (king.treasureMap && king.invader == king.party - 1) king.bounty += 35;
            if (king.previous >= 0 && king.slots[king.previous].type == KingRoom::Treasure) king.treasureBonus += 20 + 5 * (king.slots[king.previous].level - 1);
            const auto m = std::find_if(king.memory.begin(), king.memory.end(),
                [&](const KingMemory& memory) { return memory.id == trail.hero.id; });
            if (m != king.memory.end()) { king.bounty += 35; king.memory.erase(m); }
        }
        ++king.invader;
        king.room = 0;
        king.previous = -1;
        king.hp = -1;
    } else {
        const int next = kingPickRoom(current, trail.visited, trail.hero);
        if (next < 0) { finishInvasion(false); return; }
        king.previous = current;
        king.room = next;
    }
    saveKing();
    advanceKing();
}

void Game::awardKingMedal(int i) {
    const std::uint64_t bit = 1ull << i;
    if (profile.kingMedals & bit) return;
    profile.kingMedals |= bit;
    toast(T("Medal earned!"), T(KING_MEDALS[i].name), sf::Color(200, 160, 255));
    saveProfile();
}

void Game::drawKingGrid(bool travel) {
    const sf::Color edge(175, 131, 210), normal(109, 82, 135), text(230, 207, 245);
    const auto center = [](int i) {
        const auto r = kingRoomCard(i);
        return sf::Vector2f(r.left + r.width / 2, r.top + r.height / 2);
    };
    const unsigned open = kingOpenRooms();
    if (!travel && kingPathRank(5)) {
        std::string preview;
        for (int i = 0; i < KING_ROOMS; ++i) {
            const int bonus = kingChaosBonus(i);
            if (!bonus) continue;
            if (!preview.empty()) preview += "  |  ";
            preview += F("Chaos: Room {0} +{1}% HP", i + 1, bonus);
        }
        drawTextFit(window, preview, 400.f, 89.f, 12, 720.f, text, true);
    }
    for (int i = 0; i < KING_ROOMS; ++i) for (int j = i + 1; j < KING_ROOMS; ++j)
        if ((open & (1u << i)) && (open & (1u << j)) && kingAdjacent(i,j))
            window.draw(seg(center(i), center(j), 4.f, edge));
    for (int i = 0; i < KING_ROOMS; ++i) {
        const bool built = king.built & (1u << i);
        const bool blocked = built && !(open & (1u << i));
        if (travel && (!built || blocked)) continue;
        drawCard(window, kingRoomCard(i), travel ? i == king.room : focused(W_KING_ROOM + i), built, normal);
    }
    if (travel) {   // the walking hero goes under the room names, so they stay readable
        const auto dest = center(king.room);
        const auto from = king.previous >= 0 ? center(king.previous) : dest - sf::Vector2f(55.f, 0.f);
        const float t = 1.f - std::clamp(kingTravel / .75f, 0.f, 1.f);
        RS art;
        const auto pos = from + (dest - from) * t;
        art.transform.translate(pos - sf::Vector2f(0, 15.f)).scale(dest.x < from.x ? -1.4f : 1.4f, 1.4f);
        if (kingInParty()) {
            int offset = 0;
            for (int i = 0; i < king.party; ++i) if (!king.trails[i].result) {
                RS follower;
                const float direction = dest.x < from.x ? -1.f : 1.f;
                follower.transform.translate(pos + sf::Vector2f(-direction * offset * 24.f, 23.f)).scale(direction, 1.f);
                drawHeroSprite(window, follower, static_cast<ClassType>(king.trails[i].hero.cls), time * 12.f + offset, true, time);
                ++offset;
            }
        } else drawHeroSprite(window, art, hero.cls, time * 12.f, true, time);
    }
    for (int i = 0; i < KING_ROOMS; ++i) {
        const bool built = king.built & (1u << i);
        const bool blocked = built && !(open & (1u << i));
        if (travel && (!built || blocked)) continue;
        const auto r = kingRoomCard(i);
        if (built && !travel) {
            for (int pip = 0; pip < king.slots[i].level; ++pip)
                window.draw(circ(2.f, sf::Color(240, 199, 110), {r.left + 7.f + pip * 6.f, r.top + 6.f}));
        }
        if (i == KING_THRONE && !travel) {
            drawText(window, T("Throne"), r.left + 88.f, r.top + 8.f, 12, text, true);
            const char* label = king.kingHp > 0 ? "Demon Queen" : "Recovering";
            drawTextFit(window, T(label), r.left + 89.f, r.top + 31.f, 12, 93.f, text, true);
            if (king.kingHp > 0) {
                RS ruler;
                ruler.transform.translate(r.left + 30.f, r.top + 33.f).scale(.56f, .56f);
                RS consort = ruler;   // the Demon King stands just behind her
                consort.transform.translate(-30.f, 1.f).scale(.9f, .9f);
                drawEnemySprite(window, consort, EnemyKind::DemonKing, time);
                drawEnemySprite(window, ruler, EnemyKind::Queen, time);
                const float width = 34.f * std::clamp(static_cast<float>(king.kingHp) / kingMaxHp(), 0.f, 1.f);
                window.draw(rect({34.f, 3.f}, sf::Color(53, 33, 52), {r.left + 24.f, r.top + 54.f}));
                window.draw(rect({width, 3.f}, sf::Color(230, 136, 134), {r.left + 7.f + width / 2.f, r.top + 54.f}));
            }
            continue;
        }
        const char* type = built ? KING_ROOM_NAMES[static_cast<int>(king.slots[i].type)] : "Empty plot";
        drawTextFit(window, i == 0 ? T("Entrance") : F("Room {0}", i + 1), r.left + 70.f, r.top + 6.f, 11, 130.f, text, true);
        drawTextFit(window, T(type), r.left + 70.f, r.top + 23.f, 14, 130.f, text, true);
        if (blocked) drawTextFit(window, T("Blocked next invasion"), r.left + 70.f, r.top + 44.f, 10, 130.f, text, true);
        else if (built && !travel && kingRoomCapacity(i)) {
            std::string label = F("{0}/{1} defenders", kingRoomCount(i), kingRoomCapacity(i));
            sf::Color familyColor = text;
            const auto bonuses = kingSynergies(i);
            for (int j = 0; j < 5; ++j) if (bonuses[j]) {
                label = F("{0}: +{1}% {2}", T(KING_FAMILIES[j]), bonuses[j], T(KING_FAMILY_STATS[j]));
                familyColor = KING_FAMILY_COLORS[j];
                break;
            }
            drawTextFit(window, label, r.left + 70.f, r.top + 44.f, 10, 130.f, familyColor, true);
        }
    }
}

bool Game::kingNav(int dx, int dy) {
    if (state != State::KingDungeon || focusId < W_KING_ROOM || focusId >= W_KING_ROOM + KING_ROOMS) return false;
    const int from = focusId - W_KING_ROOM;
    for (int i = 0; i < KING_ROOMS; ++i) {
        if (KING_X[i] == KING_X[from] + dx && KING_Y[i] == KING_Y[from] + dy) {
            focusId = W_KING_ROOM + i;
            return true;
        }
    }
    return dy <= 0;
}

unsigned Game::kingOpenRooms() const {
    if (king.closedRoom <= 0 || king.closedRoom == KING_THRONE) return king.built;
    return king.built & ~(1u << king.closedRoom);
}

std::array<int, 5> Game::kingSynergies(int room) const {
    std::array<int, 5> counts{};
    if (room < 0 || room >= KING_ROOMS || !(kingOpenRooms() & (1u << room))) return counts;
    for (const auto& unit : king.roster) {
        if (unit.room == room && unit.hp > 0 && !unit.recovery)
            ++counts[static_cast<int>(KING_RECRUITS[unit.recruit].family)];
    }
    for (int& n : counts) n = n >= 3 ? 15 : n == 2 ? 10 : 0;
    return counts;
}

void Game::kingApplySynergy(Enemy& defender, KingFamily family, int percent) const {
    if (percent <= 0) return;
    switch (family) {
        case KingFamily::Beast: defender.dodgeBonus += percent; break;
        case KingFamily::Undead: defender.maxHp += std::max(1, defender.maxHp * percent / 100); break;
        case KingFamily::Brute: defender.def += std::max(1, defender.def * percent / 100); break;
        case KingFamily::Arcane: defender.kingMagic += std::max(1, defender.atk * percent / 100); break;
        case KingFamily::Fiend: defender.atk += std::max(1, defender.atk * percent / 100); break;
    }
}

void Game::kingFillVault() {
    const auto claim = [&](std::vector<Item>& waiting) {
        const auto count = std::min(waiting.size(), KING_VAULT_LIMIT - king.vault.size());
        const auto end = waiting.begin() + static_cast<std::ptrdiff_t>(count);
        king.vault.insert(king.vault.end(), waiting.begin(), end);
        waiting.erase(waiting.begin(), end);
    };
    claim(king.loot);
    claim(king.recovered);
}

void Game::kingDropLoot() {
    if (king.phase != KingPhase::Invasion || king.loot.size() >= KING_LOOT_LIMIT || kingItemCount(king) >= KING_STOCK_LIMIT) return;
    const unsigned seed = static_cast<unsigned>(king.seed) + 7411u * king.serial + 2731u * king.invader + 7919u * king.group;
    std::mt19937 roll(seed);
    if (std::uniform_int_distribution<int>(0, 99)(roll) >= 38 + 10 * std::max(0, king.waveThreat)) return;
    std::array<const Item*, SLOT_COUNT> gear{};
    int count = 0;
    for (const auto& item : hero.equip) if (item.valid()) gear[count++] = &item;
    if (!count) return;
    const Item& item = *gear[std::uniform_int_distribution<int>(0, count - 1)(roll)];
    king.loot.push_back(item);
    ++king.lootTaken;
    kingFillVault();
}

bool Game::kingGearChange(int itemIndex) {
    if (king.phase != KingPhase::Planning || !king.loot.empty() ||
        kingManagedUnit < 0 || kingManagedUnit >= static_cast<int>(king.roster.size())) return false;
    auto& defender = king.roster[kingManagedUnit];
    if (itemIndex < 0 && (!defender.gear.valid() || king.vault.size() >= KING_VAULT_LIMIT)) return false;
    if (itemIndex >= static_cast<int>(king.vault.size())) return false;
    KingCampaign before = king;
    const int oldMax = kingDefenderMax(defender);
    if (itemIndex < 0) {
        king.vault.push_back(defender.gear);
        defender.gear = Item{};
    } else if (defender.gear.valid()) {
        std::swap(king.vault[itemIndex], defender.gear);
    } else {
        defender.gear = king.vault[itemIndex];
        king.vault.erase(king.vault.begin() + itemIndex);
    }
    kingFillVault();
    const int newMax = kingDefenderMax(defender);
    if (defender.hp) defender.hp = std::clamp(defender.hp + newMax - oldMax, 1, newMax);
    return kingCommit(std::move(before));
}

bool Game::kingDisposeItem(int index, bool sell) {
    if (king.phase == KingPhase::Invasion || index < 0 || index >= static_cast<int>(king.vault.size())) return false;
    KingCampaign before = king;
    if (sell) king.dp += KING_SALE_DP[king.vault[index].rarity];
    king.vault.erase(king.vault.begin() + index);
    kingFillVault();
    return kingCommit(std::move(before));
}

bool kingHasCombat(const KingCampaign& king, unsigned rooms, int exceptId = 0) {
    for (int i = 0; i < KING_ROOMS; ++i)
        if ((rooms & (1u << i)) && king.slots[i].type == KingRoom::Combat) return true;
    return std::any_of(king.roster.begin(), king.roster.end(), [&](const KingDefender& unit) {
        return unit.id != exceptId && unit.room == KING_THRONE && unit.hp > 0 && !unit.recovery;
    });
}

bool Game::kingRemoveDefender() {
    if (king.phase != KingPhase::Planning || kingManagedUnit < 0 ||
        kingManagedUnit >= static_cast<int>(king.roster.size())) return false;
    const auto& unit = king.roster[kingManagedUnit];
    if ((unit.gear.valid() && king.vault.size() >= KING_VAULT_LIMIT) ||
        !kingHasCombat(king, kingOpenRooms(), unit.id)) return false;
    KingCampaign before = king;
    if (unit.kills > king.retiredBestKills) {
        const auto base = KING_RECRUITS[unit.recruit].kind;
        king.retiredBestId = unit.id;
        king.retiredBestKills = unit.kills;
        king.retiredBestKind = unit.evolved ? kingEvolution(base) : base;
    }
    if (unit.gear.valid()) king.vault.push_back(unit.gear);
    king.roster.erase(king.roster.begin() + kingManagedUnit);
    if (!kingCommit(std::move(before))) return false;
    kingManagedUnit = std::max(0, std::min(kingManagedUnit, static_cast<int>(king.roster.size()) - 1));
    return true;
}

int Game::kingCaveRoom() const {
    auto distance = kingDistances(king.built, KING_THRONE);
    bool alternate = false;
    for (int current = 0; current != KING_THRONE;) {
        int next = -1;
        for (int i = 0; i < KING_ROOMS; ++i)
            if (kingAdjacent(current, i) && distance[i] >= 0 && distance[i] == distance[current] - 1) { next = i; break; }
        if (next < 0) return -1;
        if (next != KING_THRONE && kingDistances(king.built & ~(1u << next), 0)[KING_THRONE] >= 0) alternate = true;
        current = next;
    }
    if (!alternate) return -1;
    const int start = 1 + static_cast<int>((static_cast<unsigned>(king.seed) + king.serial * 17u) % (KING_ROOMS - 1));
    for (int i = 0; i < KING_ROOMS - 1; ++i) {
        const int room = 1 + (start - 1 + i) % (KING_ROOMS - 1);
        if (room == KING_THRONE || !(king.built & (1u << room))) continue;
        const auto remaining = king.built & ~(1u << room);
        if (kingLayoutValid(remaining) && kingHasCombat(king, remaining)) return room;
    }
    return -1;
}

int Game::kingRitualTarget() const {
    if (king.roster.empty()) return -1;
    const std::size_t start = (static_cast<unsigned>(king.seed) + 103u * king.serial) % king.roster.size();
    for (std::size_t i = 0; i < king.roster.size(); ++i) {
        const auto index = (start + i) % king.roster.size();
        const auto& unit = king.roster[index];
        if (!unit.recovery && unit.hp > 0 && kingHasCombat(king, kingOpenRooms(), unit.id)) return static_cast<int>(index);
    }
    return -1;
}

void Game::kingScheduleEvent() {
    king.pendingEvent = -1;
    king.eventItem = Item{};
    if (king.lost && king.rule != KingRule::Persistent) return;
    std::mt19937 roll(static_cast<unsigned>(king.seed) ^ (39119u * king.serial));
    if (std::uniform_int_distribution<int>(0, 2)(roll) != 0) return;
    std::array<int, static_cast<int>(KingEvent::Count)> eligible{};
    int count = 0;
    const int reserve = king.rule == KingRule::Persistent && king.lost ? 30 : 0;
    bool treasure = false;
    for (int i = 0; i < KING_ROOMS; ++i)
        treasure = treasure || ((king.built & (1u << i)) && king.slots[i].type == KingRoom::Treasure);
    for (int i = 0; i < static_cast<int>(KingEvent::Count); ++i) {
        if (i == king.previousEvent) continue;
        switch (static_cast<KingEvent>(i)) {
            case KingEvent::Merchant:
                if (king.vault.size() >= KING_VAULT_LIMIT || kingItemCount(king) >= KING_STOCK_LIMIT ||
                    king.dp - reserve < KING_EVENTS[i].cost) continue;
                break;
            case KingEvent::Deserters: if (king.roster.size() >= KING_ROSTER_LIMIT) continue; break;
            case KingEvent::CaveIn: if (kingCaveRoom() < 0) continue; break;
            case KingEvent::Ritual: if (kingRitualTarget() < 0) continue; break;
            case KingEvent::Festival: if (kingFinalNext()) continue; break;
            case KingEvent::TreasureMap: if (!treasure || kingFinalNext()) continue; break;
            default: break;
        }
        eligible[count++] = i;
    }
    if (count == 0) return;
    king.pendingEvent = eligible[std::uniform_int_distribution<int>(0, count - 1)(roll)];
    if (king.pendingEvent == static_cast<int>(KingEvent::Merchant)) {
        const auto prior = rng;
        rng.seed(roll());
        const int rarity = king.waveThreat >= 3 ? R_EPIC : R_RARE;
        king.eventItem = genItem(randInt(0, SLOT_COUNT - 1), rarity, std::min(24, king.wins + 2), ClassType::Swordsman);
        rng = prior;
    }
}

bool Game::kingEventAllowed(int choice) const {
    if (king.phase != KingPhase::Results || king.pendingEvent < 0 || !king.loot.empty() || choice < 0 || choice > 2) return false;
    const auto event = static_cast<KingEvent>(king.pendingEvent);
    if (choice == 2) return event == KingEvent::Deserters || event == KingEvent::Spy;
    if (choice == 1) return true;
    const int reserve = king.rule == KingRule::Persistent && king.lost ? 30 : 0;
    const int cost = KING_EVENTS[king.pendingEvent].cost;
    if (cost && king.dp - reserve < cost) return false;
    switch (event) {
        case KingEvent::Merchant: return king.eventItem.valid() && king.vault.size() < KING_VAULT_LIMIT && kingItemCount(king) < KING_STOCK_LIMIT;
        case KingEvent::Deserters: return king.roster.size() < KING_ROSTER_LIMIT;
        case KingEvent::Ritual: return kingRitualTarget() >= 0;
        default: return true;
    }
}

bool Game::kingChooseEvent(int choice) {
    if (!kingEventAllowed(choice)) return false;
    KingCampaign before = king;
    const auto event = static_cast<KingEvent>(king.pendingEvent);
    if (choice == 0) {
        king.dp -= KING_EVENTS[king.pendingEvent].cost;
        switch (event) {
            case KingEvent::Merchant: king.vault.push_back(king.eventItem); break;
            case KingEvent::Deserters: {
                KingDefender recruit{king.nextId++, 2, -1, 0, 0};
                recruit.hp = kingDefenderMax(recruit);
                king.roster.push_back(recruit);
                break;
            }
            case KingEvent::Festival: king.festival = true; break;
            case KingEvent::Spy: king.scoutUntil = king.serial + 3; break;
            case KingEvent::Ritual: {
                auto& unit = king.roster[kingRitualTarget()];
                if (king.tamerDefenderLosses >= 0) ++king.tamerDefenderLosses;
                unit.hp = 0;
                unit.recovery = 1;
                king.xp = std::min(180, king.xp + 20);
                break;
            }
            case KingEvent::TreasureMap: king.treasureMap = true; break;
            case KingEvent::Plague: case KingEvent::CaveIn: case KingEvent::Count: break;
        }
    } else if (choice == 2) {
        king.dp += event == KingEvent::Spy ? 18 : 12;
    } else if (event == KingEvent::Plague) {
        king.plague = true;
    } else if (event == KingEvent::CaveIn) {
        king.closedRoom = kingCaveRoom();
    }
    king.previousEvent = king.pendingEvent;
    king.pendingEvent = -1;
    king.eventItem = Item{};
    king.phase = KingPhase::Planning;
    king.lost = king.showVictory = false;
    if (!kingCommit(std::move(before))) return false;
    if (event == KingEvent::Deserters && choice == 0) {
        kingRecord(static_cast<int>(EnemyKind::Skeleton), 0);
        saveProfile();
    }
    state = event == KingEvent::Spy && choice == 0 ? State::KingScout : State::KingDungeon;
    focusId = -1;
    return true;
}

void Game::drawKingInventory() {
    const bool equipping = state == State::KingGear;
    const sf::Color heading(205, 177, 248), copy(229, 215, 197);
    drawBackdrop();
    drawTitle(T(equipping ? "Defender gear" : "Vault"), 18.f, 29, heading);
    drawText(window, F("Vault: {0}/{1} / {2} DP", king.vault.size(), KING_VAULT_LIMIT, king.dp), 400.f, 58.f, 15, copy, true);
    const auto* unit = equipping ? &king.roster[kingManagedUnit] : nullptr;
    const auto* selected = kingVaultIndex >= 0 && kingVaultIndex < static_cast<int>(king.vault.size()) ? &king.vault[kingVaultIndex] : nullptr;
    if (!king.loot.empty()) {
        drawTextFit(window, F("Loot waiting: {0}. Sell or discard a Vault item to make room.", king.loot.size()),
                    400.f, 82.f, 13, 730.f, heading, true);
    } else if (unit) {
        drawText(window, F("Equipped: {0}", unit->gear.valid() ? T(itemName(unit->gear)) : T("None")),
                 400.f, 82.f, 13, heading, true);
    }
    if (king.vault.empty())
        drawText(window, T("The Vault is empty."), 400.f, 178.f, 17, copy, true);
    for (int i = 0; i < static_cast<int>(king.vault.size()); ++i) {
        drawItemCard(king.vault[i], kingVaultCard(i),
                     focused(W_KING_VAULT_ITEM + i) || kingVaultIndex == i, nullptr);
    }
    drawButton(window, kingAction(0), T("Back"), focused(W_KING_BACK));
    if (unit) {
        if (selected) {
            const Stat stats[] = {ST_HP, ST_ATK, ST_DEF, ST_RES, ST_MAG, ST_DODGE};
            std::string changes;
            for (const auto stat : stats) {
                const int delta = kingGearStat(*selected, stat) - kingGearStat(unit->gear, stat);
                if (!delta) continue;
                if (!changes.empty()) changes += "   ";
                changes += std::string(T(STAT_NAMES[stat])) + " " + (delta > 0 ? "+" : "") + std::to_string(delta);
            }
            drawTextFit(window, changes.empty() ? T("Defender stats stay the same.") : changes,
                        400.f, 389.f, 14, 720.f, heading, true);
            drawButton(window, kingAction(4), T("Confirm equip"), focused(W_KING_CONFIRM), true, "", 12);
        }
        if (unit->gear.valid())
            drawButton(window, kingAction(2), T("Unequip"), focused(W_KING_UNEQUIP), king.vault.size() < KING_VAULT_LIMIT);
    } else if (selected) {
        if (kingSellConfirm)
            drawText(window, F("Sell for {0} DP?", KING_SALE_DP[selected->rarity]), 400.f, 397.f, 15, heading, true);
        if (kingDiscardConfirm)
            drawText(window, T("Discard the selected item permanently?"), 400.f, 397.f, 15, heading, true);
        drawButton(window, kingAction(3), kingSellConfirm ? T("Confirm") : F("Sell: {0} DP", KING_SALE_DP[selected->rarity]), focused(W_KING_SELL_ITEM));
        drawButton(window, kingAction(4), T(kingDiscardConfirm ? "Confirm discard" : "Discard"),
                   focused(W_KING_DISCARD), true, "", 12);
    }
}

void Game::drawKingEvent() {
    const sf::Color heading(205, 177, 248), copy(229, 215, 197);
    drawBackdrop();
    drawButton(window, kingAction(0), T("Back"), focused(W_KING_BACK));
    if (state == State::KingScout) {
        drawTitle(T("Spy reports"), 21.f, 29, heading);
        drawText(window, T("Projected from the current Threat."), 400.f, 62.f, 14, copy, true);
        const int reports = std::clamp(king.scoutUntil - king.serial, 0, 3);
        for (int i = 0; i < reports; ++i) {
            const sf::FloatRect r{85.f, 95.f + i * 109.f, 630.f, 101.f};
            drawCard(window, r, false, true, heading);
            drawText(window, F("Invasion {0}", king.serial + i + 1), r.left + 12.f, r.top + 8.f, 15, heading);
            // Later reports project the current threat without the one-wave festival.
            const int party = i == 0 ? kingParty() : kingBasePartySize(kingThreat());
            for (int j = 0; j < party; ++j) {
                const auto m = kingPreview(j, i + 1);
                std::string line = F("{0} | Lv {1} | {2}", T(CLASSES[m.cls].name), m.level, T(KING_PERSONALITIES[m.personality]));
                if (m.id) line = F("Returning: {0}", kingHeroName(m)) + " / " + line;
                drawTextFit(window, line, r.left + 12.f, r.top + 33.f + 19.f * j, 13, r.width - 24.f, copy);
            }
        }
        return;
    }
    if (king.pendingEvent < 0) return;
    const auto& def = KING_EVENTS[king.pendingEvent];
    const auto event = static_cast<KingEvent>(king.pendingEvent);
    drawTitle(T(def.title), 25.f, 30, heading);
    drawText(window, F("{0} DP", king.dp), 400.f, 68.f, 15, copy, true);
    drawTextFit(window, T(def.description), 400.f, 107.f, 16, 720.f, copy, true);
    if (event == KingEvent::Merchant && king.eventItem.valid())
        drawItemCard(king.eventItem, {241.f, 143.f, 318.f, 66.f}, false, nullptr);
    if (event == KingEvent::Ritual && kingRitualTarget() >= 0) {
        const auto& target = king.roster[kingRitualTarget()];
        drawText(window, F("Recovering next invasion: defender #{0}", target.id), 400.f, 160.f, 14, heading, true);
    }
    std::string pass = T("Leave without changes");
    if (event == KingEvent::Plague) pass = T("Accept the plague: next invasion starts at up to 80% HP");
    if (event == KingEvent::CaveIn && kingCaveRoom() >= 0)
        pass = F("Leave room {0} blocked for the next invasion", kingCaveRoom() + 1);
    const bool available = kingEventAllowed(0);
    drawButton(window, kingEventChoice(0), T(def.accept), focused(W_KING_EVENT_CHOICE), available, "", 14);
    drawButton(window, kingEventChoice(1), pass, focused(W_KING_EVENT_CHOICE + 1), true, "", 14);
    if (kingEventAllowed(2)) {
        const auto label = event == KingEvent::Spy ? T("Sell the information for 18 DP") : T("Take a 12 DP fee instead");
        drawButton(window, kingEventChoice(2), label, focused(W_KING_EVENT_CHOICE + 2), true, "", 14);
    }
    if (!available) drawText(window, T("This choice is unavailable."), 400.f, 421.f, 13, heading, true);
}

bool Game::kingFinalNext() const { return !king.completed && king.serial >= kingGoal() - 1; }

void Game::skipKing(bool whole) {
    const int invader = king.invader, room = king.room, stage = king.rulerStage;
    kingStepDebt = 0.f;
    // The controller and AI use these same fixed ticks at normal speed.
    // Stop at the next required input instead of issuing a command for the player.
    for (int ticks = 0; ticks < 300000 && king.phase == KingPhase::Invasion; ++ticks) {
        if (king.command && kingWaiting()) break;
        if (!whole && !king.command && (king.invader != invader || king.room != room || king.rulerStage != stage)) break;
        if (state != State::Battle && state != State::KingTravel) break;
        tickKing();
    }
}

int kingUpgradeCost(int level) { return level == 1 ? 35 : level == 2 ? 70 : 0; }
int Game::kingRoomUpgradeRefund(int room) const {
    const int level = king.slots[room].level;
    return level <= 1 ? 0 : (kingUpgradeCost(1) + (level == 3 ? kingUpgradeCost(2) : 0)) / 2;
}

bool Game::kingUpgradeRoom() {
    const int room = kingSelected;
    if (king.phase != KingPhase::Planning || room <= 0 || room >= KING_ROOMS || !(king.built & (1u << room))) return false;
    const int cost = kingUpgradeCost(king.slots[room].level);
    if (!cost || king.dp < cost) return false;
    KingCampaign before = king;
    const int oldMax = kingMaxHp();
    king.dp -= cost;
    ++king.slots[room].level;
    if (room == KING_THRONE && king.kingHp > 0) king.kingHp += kingMaxHp() - oldMax;
    return kingCommit(std::move(before));
}

void Game::kingSettleDefeatGear() {
    if (king.rule == KingRule::Persistent) return;
    if (king.rule == KingRule::Roguelite) {
        for (const auto& item : king.loot) king.recovered.push_back(item);
        for (const auto& unit : king.roster) if (unit.gear.valid()) king.recovered.push_back(unit.gear);
    } else {
        king.vault.clear();
        king.recovered.clear();
    }
    king.loot.clear();
    for (auto& unit : king.roster) {
        unit.gear = Item{};
        unit.hp = std::min(kingDefenderMax(unit), unit.hp);
    }
    kingFillVault();
}

const sf::Color KING_FAMILY_COLORS[] = {
    {139, 221, 145}, {175, 164, 248}, {247, 181, 111}, {121, 211, 229}, {243, 135, 153},
};

std::string kingUpgradeEffect(KingRoom type, int level) {
    const int rank = level - 1;
    switch (type) {
        case KingRoom::Combat: return F("Defenders: +{0}% HP", 5 * rank);
        case KingRoom::Trap: return F("Trap damage: +{0}%", 25 * rank);
        case KingRoom::Regeneration: return F("Next room: defenders heal {0}% HP", 10 * rank);
        case KingRoom::Throne: return F("Queen: +{0}% HP", 10 * rank);
        case KingRoom::Curse: return F("Next battle: curse lingers {0} extra turns", rank);
        case KingRoom::Treasure: return F("Treasure room reward: +{0}% DP", 25 * rank);
    }
    return {};
}

#include "king_party.hpp"
void Game::kingRecord(int entry, int column) {
    if (entry < 0 || entry >= static_cast<int>(profile.kingRecords.size())) return;
    int& value = profile.kingRecords[entry][column];
    value = std::min(100000000, value + 1);
}

bool Game::kingBookSeen(int id) const {
    const auto& record = profile.kingRecords[id];
    return record[0] || record[1] || record[2];
}

const char* Game::kingBookName(int id) const {
    if (!kingBookSeen(id)) return "???";
    return T(id < ENEMY_KINDS ? ENEMIES[id].name : CLASSES[id - ENEMY_KINDS].name);
}

void Game::refreshKingBestiary() {
    kingBookCount = 0;
    const auto include = [&](int id, int family, int price, int evolve) {
        if (kingBookCategory == 1 && id >= ENEMY_KINDS) return;
        if (kingBookCategory == 2 && id < ENEMY_KINDS) return;
        if (kingBookFamily && family != kingBookFamily - 1) return;
        kingBookEntries[kingBookCount++] = {id, family, price, evolve};
    };
    for (const auto& recruit : KING_RECRUITS) {
        const int base = static_cast<int>(recruit.kind);
        const int evolution = static_cast<int>(kingEvolution(recruit.kind));
        include(base, static_cast<int>(recruit.family), recruit.price, evolution == base ? -1 : evolution);
        if (evolution != base) include(evolution, static_cast<int>(recruit.family), 0, -1);
    }
    include(static_cast<int>(EnemyKind::Queen), static_cast<int>(KingFamily::Fiend), 0, -1);
    include(static_cast<int>(EnemyKind::DemonKing), static_cast<int>(KingFamily::Fiend), 0, -1);
    for (int i = 0; i < ORIGINAL_CLASS_COUNT; ++i) include(ENEMY_KINDS + i, -1, 0, -1);
    std::sort(kingBookEntries.begin(), kingBookEntries.begin() + kingBookCount, [&](const KingBookEntry& a, const KingBookEntry& b) {
        if (kingBookSeen(a.id) != kingBookSeen(b.id)) return kingBookSeen(a.id);
        if (kingBookSeen(a.id)) {
            if (kingBookSort == 1 && a.price != b.price) return a.price > b.price;
            if (kingBookSort == 2 && profile.kingRecords[a.id][1] != profile.kingRecords[b.id][1])
                return profile.kingRecords[a.id][1] > profile.kingRecords[b.id][1];
            const int byName = std::string_view(kingBookName(a.id)).compare(kingBookName(b.id));
            if (byName) return byName < 0;
        }
        return a.id < b.id;
    });
    kingBookPage = std::clamp(kingBookPage, 0, kingBookPages() - 1);
}

void Game::drawKingBestiary() {
    drawBackdrop();
    const int pages = kingBookPages();
    const sf::Color heading(205, 177, 248), copy(229, 215, 197);
    drawTitle(T("Bestiary"), 50.f, 27, heading);
    for (int n = kingBookPage * KING_BOOK_PAGE; n < std::min(kingBookCount, (kingBookPage + 1) * KING_BOOK_PAGE); ++n) {
        const auto& entry = kingBookEntries[n];
        const int i = n % KING_BOOK_PAGE;
        const sf::FloatRect r(26.f + 379.f * (i % 2), 92.f + 104.f * (i / 2), 368.f, 98.f);
        const auto color = entry.family < 0 ? heading : KING_FAMILY_COLORS[entry.family];
        drawCard(window, r, false, true, color);
        RS art;
        art.transform.translate(r.left + 44.f, r.top + 60.f).scale(.87f, .87f);
        if (!kingBookSeen(entry.id)) {
            const ArtPic* pic = entry.id < ENEMY_KINDS ? g_art.monsterPic(static_cast<EnemyKind>(entry.id)) :
                g_art.heroPic(static_cast<ClassType>(entry.id - ENEMY_KINDS), HF_IDLE);
            if (pic) {
                sf::Sprite silhouette(pic->tex);
                const auto size = pic->tex.getSize();
                silhouette.setOrigin(size.x * .5f, size.y * .7f);
                const float scale = 54.f / std::max(size.x, size.y);
                silhouette.setScale(scale, scale);
                silhouette.setColor(sf::Color(26, 15, 31));
                window.draw(silhouette, art);
            }
            else window.draw(circ(19.f, sf::Color(23, 15, 29), {r.left + 44.f, r.top + 48.f}));
        } else if (entry.id < ENEMY_KINDS) drawEnemySprite(window, art, static_cast<EnemyKind>(entry.id), time);
        else drawHeroSprite(window, art, static_cast<ClassType>(entry.id - ENEMY_KINDS), 0.f, false, time);
        drawTextFit(window, kingBookName(entry.id), r.left + 86.f, r.top + 8.f, 15, 273.f, color);
        if (!kingBookSeen(entry.id)) continue;
        const auto& record = profile.kingRecords[entry.id];
        if (entry.id < ENEMY_KINDS) {
            const auto& stats = entry.id == static_cast<int>(EnemyKind::Queen) ? DEMON_KING_STATS : ENEMIES[entry.id];
            const auto cost = entry.price ? F("{0} DP", entry.price) : "—";
            drawTextFit(window, F("{0} | {1}", T(KING_FAMILIES[entry.family]), cost),
                        r.left + 86.f, r.top + 27.f, 11, 273.f, color);
            drawTextFit(window, F("HP {0} | ATK {1} | DEF {2} | RES {3}", stats.hp, stats.atk, stats.def, stats.mr),
                        r.left + 86.f, r.top + 43.f, 11, 273.f, copy);
            if (entry.evolve >= 0)
                drawTextFit(window, F("Evolves into {0}", T(ENEMIES[entry.evolve].name)),
                            r.left + 86.f, r.top + 59.f, 11, 273.f, copy);
            const auto tally = entry.id == static_cast<int>(EnemyKind::Queen) || entry.id == static_cast<int>(EnemyKind::DemonKing)
                ? F("Kills {0} | Deaths {1}", record[1], record[2])
                : F("Recruited {0} | Kills {1} | Deaths {2}", record[0], record[1], record[2]);
            drawTextFit(window, tally,
                        r.left + 86.f, r.top + 76.f, 11, 273.f, copy);
        } else {
            // Show a level 1 hero's real stats (class base plus starting attributes), not the bare class base.
            Hero sample;
            sample.cls = static_cast<ClassType>(entry.id - ENEMY_KINDS);
            for (int a = 0; a < ATTR_COUNT; ++a) sample.attr[a] = CLASSES[entry.id - ENEMY_KINDS].attrs[a];
            deriveStats(sample);
            drawTextFit(window, F("HP {0} | ATK {1} | DEF {2} | RES {3}", sample.maxHp, sample.atk,
                                  sample.def, sample.mr), r.left + 86.f, r.top + 27.f, 11, 273.f, copy);
            drawTextFit(window, F("Met {0} | Defeated {1} | Fled {2}", record[0], record[1], record[2]),
                        r.left + 86.f, r.top + 43.f, 11, 273.f, copy);
        }
    }
    const char* categories[] = {"All", "Monsters", "Heroes"};
    const char* sorts[] = {"Name", "Price", "Kills"};
    drawButton(window, kingExtra(1), T(categories[kingBookCategory]), focused(W_KING_BOOK_CATEGORY));
    drawButton(window, kingExtra(2), T(kingBookFamily ? KING_FAMILIES[kingBookFamily - 1] : "All families"), focused(W_KING_BOOK_FAMILY));
    drawButton(window, kingExtra(3), F("Sort: {0}", T(sorts[kingBookSort])), focused(W_KING_BOOK_SORT), true, "", 12);
    drawText(window, F("{0}/{1}", kingBookPage + 1, pages), 400.f, 469.f, 13, copy, true);
    drawButton(window, kingAction(0), T("Back"), focused(W_KING_BACK));
    drawButton(window, kingAction(1), T("Previous"), focused(W_KING_BOOK_PREV), kingBookPage > 0);
    drawButton(window, kingAction(4), T("Next"), focused(W_KING_BOOK_NEXT), kingBookPage + 1 < pages);
}

int Game::kingDailyRecruit(int option) const {
    constexpr int choices[][3] = {{2, 3, 4}, {1, 5, 6}, {3, 6, 7}};
    return choices[dailySeed(today()) % std::size(choices)][option];
}

int Game::kingDailyScore() const {
    return king.wins * 1000 + king.totalKilled * 100 + king.dp + king.level() * 50;
}

void Game::openKingDaily() {
    kingDailySlot = true;
    kingActive = true;
    audio.useMusicSet(2);
    audio.playTrack(Track::KingPrep, 1.f, 1.5f);
    kingPreviousDifficulty = difficulty;
    kingUnreadable = kingSaveFailed = false;
    kingDailyChoiceIndex = -1;
    resetKingParty();
    king = KingCampaign{};
    if (!loadKing()) kingUnreadable = fileExists(KING_DAILY_FILE);
    else if (king.dailyDay != today()) king = KingCampaign{};
    if (king.dailyDay == today() && king.dailyOfficial) {
        bool changed = profile.kingDailyDay != king.dailyDay || !profile.kingDailyTries;
        if (changed) {
            profile.kingDailyDay = king.dailyDay;
            profile.kingDailyBest = 0;
            profile.kingDailyTries = 1;
        }
        if (king.phase == KingPhase::Results && (king.lost || king.completed) && kingDailyScore() > profile.kingDailyBest) {
            profile.kingDailyBest = kingDailyScore();
            changed = true;
        }
        if (changed) saveProfile();
    }
    state = State::KingDaily;
    focusId = -1;
}

bool Game::backupKingDaily() {
    if (!kingDailySlot || !kingUnreadable) return false;
    std::error_code ec;
    auto original = dataFile(KING_DAILY_FILE);
    if (!fs::exists(original, ec) && !ec) original = exeDir() / KING_DAILY_FILE;
    auto backup = dataFile(KING_DAILY_FILE);
    backup += ".unreadable.bak";
    for (int suffix = 1; fs::exists(backup, ec) && !ec && suffix <= 100; ++suffix) {
        backup = dataFile(KING_DAILY_FILE);
        backup += ".unreadable.bak." + std::to_string(suffix);
    }
    if (ec || !fs::copy_file(original, backup, fs::copy_options::none, ec)) {
        toast(T("Daily Demon King"), T("Could not back up the daily save."), sf::Color(225, 140, 150));
        return false;
    }
    kingUnreadable = false;
    focusId = W_KING_DAILY_RECRUIT;
    toast(T("Daily Demon King"), T("Backup saved. Choose a defender to start again."), sf::Color(205, 177, 248));
    return true;
}

void Game::startKingDaily(int option) {
    if (kingUnreadable || option < 0 || option >= 3 || (king.dailyDay == today() && !(king.lost || king.completed))) return;
    const int day = today();
    KingCampaign before = king;
    king = KingCampaign{};
    king.dailyDay = day;
    const int tries = profile.kingDailyDay == day ? profile.kingDailyTries : 0;
    king.dailyOfficial = tries == 0;
    king.seed = dailySeed(day) & 0x7fffffffu;
    king.dp = 175;
    king.slots[2].type = (king.seed & 2) ? KingRoom::Trap : KingRoom::Regeneration;
    const int recruit = kingDailyRecruit(option);
    KingDefender unit{king.nextId++, recruit, 0, 0, 0};
    unit.hp = kingDefenderMax(unit);
    king.roster.push_back(unit);
    if (!kingCommit(std::move(before))) return;
    if (profile.kingDailyDay != day) profile.kingDailyBest = 0;
    profile.kingDailyDay = day;
    profile.kingDailyTries = std::min(100000000, tries + 1);
    kingRecord(static_cast<int>(KING_RECRUITS[recruit].kind), 0);
    saveProfile();
    difficulty = king.difficulty;
    kingDailyChoiceIndex = -1;
    kingSelected = 0;
    state = State::KingDungeon;
    focusId = -1;
}
