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

bool Game::saveKing() {
    std::ostringstream out;
    out << "version 1\ncampaign " << static_cast<int>(king.phase) << ' ' << king.dp << ' ' << king.wins << ' '
        << king.nextId << ' ' << king.serial << ' ' << king.lost << ' ' << king.party << ' '
        << king.invader << ' ' << king.room << ' ' << king.kingHp << ' ' << king.earned << "\nrooms";
    for (int i = 0; i < KING_LEGACY_ROOMS; ++i)
        out << ' ' << static_cast<int>(king.slots[i].type) << ' ' << king.slots[i].upgraded;
    out << "\nkills";
    for (int i = 0; i < KING_LEGACY_ROOMS; ++i) out << ' ' << king.kills[i];
    out << "\ninvader " << king.hp << ' ' << king.mp << ' ' << king.poison << ' ' << king.poisonDmg << ' '
        << king.burn << ' ' << king.burnDmg << ' ' << king.weak << ' ' << king.sunder << ' '
        << king.smoke << ' ' << king.barrier << ' ' << king.barrierTurns << ' ' << king.regenUsed << "\nroster";
    for (const auto& unit : king.roster)
        out << ' ' << unit.id << ' ' << unit.recruit << ' ' << unit.room << ' ' << unit.hp << ' ' << unit.recovery;
    out << "\nprogress " << king.command << ' ' << static_cast<int>(king.rule) << ' ' << king.xp << ' '
        << king.threatPenalty << ' ' << king.waveThreat << ' ' << king.waveLevel << ' ' << king.curseMask << ' '
        << king.trapDamage << ' ' << king.potions << ' ' << king.treasureBonus << ' ' << king.lostDP;
    for (int choice : king.perks) out << ' ' << choice;
    if (king.dailyDay) out << "\nkingDaily " << king.dailyDay << ' ' << king.dailyOfficial;
    if (!king.dailyDay) {
        out << "\nkingAwakening " << king.cursedPoints << ' ' << king.royal[KR_KING] << ' ' << king.royal[KR_QUEEN]
            << "\nkingAwakenedDefenders";
        for (const auto& unit : king.roster) if (unit.awakened) out << ' ' << unit.id;
        out << "\nkingAwakeningCombat " << king.awakeningUsed << ' ' << king.royalMarked
            << ' ' << king.decreeArmed << ' ' << king.decreeUsed << ' ' << king.oathMarked << ' ' << king.awakeningWeak;
        for (int ward : king.awakeningWards) out << ' ' << ward;
    }
    out << "\nkingReviveAttempts " << king.reviveAttempts;
    if (king.grouped) {
        out << "\npartyProgress";
        for (int i = 0; i < 3; ++i) {
            auto v = king.invaders[i];
            if (partyReady && i < king.party && !king.trails[i].result)
                v = kingCaptureHero(partyFighters[i].hero, v.curseMask, v.trapDamage);
            out << ' ' << v.hp << ' ' << v.mp << ' ' << v.poison << ' ' << v.poisonDmg
            << ' ' << v.burn << ' ' << v.burnDmg << ' ' << v.weak << ' ' << v.sunder << ' ' << v.smoke
            << ' ' << v.barrier << ' ' << v.barrierTurns << ' ' << v.curseMask << ' ' << v.trapDamage << ' ' << v.potions;
        }
    }
    out << "\ndefenderProgress";
    for (const auto& unit : king.roster) out << ' ' << unit.id << ' ' << unit.xp << ' ' << unit.evolved;
    out << '\n';
    if (king.defense28()) out << "kingDefense28 " << king.shortRestriction << ' ' << king.longRestriction << '\n';
    out << "kingDifficulty " << king.difficulty << "\nkingEscalation " << (king.escalation ? 1 : 0) << "\ngrid " << king.built;
    for (int i = KING_LEGACY_ROOMS; i < KING_ROOMS; ++i)
        out << ' ' << static_cast<int>(king.slots[i].type) << ' ' << king.slots[i].upgraded << ' ' << king.kills[i];
    out << "\nroute " << king.branching << ' ' << king.previous << ' ' << king.fled << ' ' << king.bounty << ' ' << king.nextMemory;
    const auto memoryOut = [&](const KingMemory& m) {
        out << ' ' << m.id << ' ' << m.cls << ' ' << m.level << ' ' << m.personality << ' ' << m.name << ' ' << m.room << ' ' << m.type;
    };
    const auto trailOut = [&](const KingTrail& t) {
        memoryOut(t.hero);
        out << ' ' << t.result << ' ' << t.worst << ' ' << t.damage << ' ' << t.visited << ' ' << t.length;
        for (int room : t.path) out << ' ' << room;
    };
    out << "\ntrails";
    for (const auto& t : king.trails) trailOut(t);
    out << "\nmemories";
    for (const auto& m : king.memory) memoryOut(m);
    out << "\nhistory";
    for (const auto& h : king.history) {
        out << ' ' << h.serial << ' ' << h.earned << ' ' << h.count << ' ' << h.worst << ' ' << h.damage;
        for (const auto& t : h.heroes) trailOut(t);
    }
    out << '\n';
    out << "kingVault";
    for (const auto& item : king.vault) out << ' ' << itemToStr(item);
    out << "\nkingLoot";
    for (const auto& item : king.loot) out << ' ' << itemToStr(item);
    out << "\nkingGear";
    for (const auto& unit : king.roster)
        if (unit.gear.valid()) out << ' ' << unit.id << ' ' << itemToStr(unit.gear);
    out << "\nkingEvents " << king.seed << ' ' << king.pendingEvent << ' ' << king.closedRoom << ' ' << king.scoutUntil
        << ' ' << king.plague << ' ' << king.festival << ' ' << king.treasureMap;
    out << "\nkingEventItem " << itemToStr(king.eventItem) << "\nkingEntered " << king.entered
        << "\nkingLootTaken " << king.lootTaken << "\nkingGroup " << king.group << '\n';
    out << "kingFinal " << king.speed << ' ' << king.previousEvent << ' ' << king.rulerStage << ' ' << king.curseExtra
        << ' ' << king.totalKilled << ' ' << king.totalFled << ' ' << king.totalItems << ' ' << king.totalDP
        << ' ' << king.finalAssault << ' ' << king.completed << ' ' << king.showVictory;
    out << "\nkingLevels";
    for (const auto& room : king.slots) out << ' ' << room.level;
    out << "\nkingRoomDamage";
    for (const int damage : king.roomDamage) out << ' ' << damage;
    out << "\nkingDefenderKills";
    for (const auto& unit : king.roster) out << ' ' << unit.id << ' ' << unit.kills;
    out << "\nkingRetiredBest " << king.retiredBestId << ' ' << king.retiredBestKills
        << ' ' << static_cast<int>(king.retiredBestKind);
    out << "\nkingRecovered";
    for (const auto& item : king.recovered) out << ' ' << itemToStr(item);
    out << '\n';
    if (kingInParty() && partyScene) writeParty(out);
    else if (kingInParty() && !partyCheckpoint.empty()) {
        out << "partyCombat";
        for (int field : partyCheckpoint) out << ' ' << field;
        out << '\n';
    }
    kingSaveFailed = !writeFile(kingFileName(), out.str());
    return !kingSaveFailed;
}

bool Game::loadKing() {
    const auto kv = readKeyValues(kingFileName());
    const auto meta = getInts(kv, "campaign");
    const auto rooms = getInts(kv, "rooms");
    const auto kills = getInts(kv, "kills");
    const auto units = getInts(kv, "roster");
    const auto status = getInts(kv, "invader");
    if (getInt(kv, "version", 0) != 1 || meta.size() != 11 || rooms.size() != 2 * KING_LEGACY_ROOMS ||
        kills.size() != KING_LEGACY_ROOMS || status.size() != 12 || units.size() % 5 || units.size() / 5 > KING_ROSTER_LIMIT) return false;
    KingCampaign saved;
    const auto daily = getInts(kv, "kingDaily");
    if (kingDailySlot && daily.size() != 2) return false;
    if (kingDailySlot) {
        saved.dailyDay = daily[0];
        saved.dailyOfficial = daily[1] != 0;
    }
    saved.reviveAttempts = getInt(kv, "kingReviveAttempts", 0) & ((1u << KING_ROSTER_LIMIT) - 1);
    saved.lootTaken = std::clamp(getInt(kv, "kingLootTaken", 0), 0, KING_LOOT_LIMIT);
    saved.group = std::clamp(getInt(kv, "kingGroup", 0), 0, KING_MAX_GROUPS - 1);
    saved.entered = static_cast<unsigned>(getInt(kv, "kingEntered", 0)) & ((1u << KING_ROOMS) - 1);
    saved.phase = static_cast<KingPhase>(std::clamp(meta[0], 0, 2));
    saved.dp = std::clamp(meta[1], 0, 100000000);
    saved.wins = std::clamp(meta[2], 0, 100000);
    saved.nextId = std::clamp(meta[3], 1, 1000000);
    saved.serial = std::clamp(meta[4], 0, 100000);
    saved.lost = meta[5] != 0;
    saved.party = std::clamp(meta[6], 1, 3);
    saved.invader = std::clamp(meta[7], 0, saved.party);
    saved.room = std::clamp(meta[8], 0, KING_ROOMS - 1);
    saved.difficulty = std::clamp(getInt(kv, "kingDifficulty", 1), 0, 2);
    saved.escalation = getInt(kv, "kingEscalation", 0) != 0 && saved.difficulty == 2;
    const auto defense = getInts(kv, "kingDefense28");
    if (defense.size() == 2 && !kingDailySlot && saved.difficulty == 2) {
        saved.shortRestriction = std::clamp(defense[0], 0, 5);
        saved.longRestriction = std::clamp(defense[1], 1, 5);
    }
    const auto progress = getInts(kv, "progress");
    if (progress.size() == 14) {
        saved.command = progress[0] != 0;
        saved.rule = static_cast<KingRule>(std::clamp(progress[1], 0, 2));
        saved.xp = std::clamp(progress[2], 0, 180);
        saved.threatPenalty = std::clamp(progress[3], 0, 100000);
        saved.waveThreat = std::clamp(progress[4], -1, 4);
        saved.waveLevel = std::clamp(progress[5], 1, 41);
        saved.curseMask = std::clamp(progress[6], 0, 3);
        saved.trapDamage = std::clamp(progress[7], 0, 9999);
        saved.potions = std::clamp(progress[8], 0, saved.potionLimit());
        saved.treasureBonus = std::clamp(progress[9], 0, 500);
        saved.lostDP = std::clamp(progress[10], 0, 100000000);
        for (int i = 0; i < 3; ++i)
            if (saved.level() >= (i + 1) * 3) saved.perks[i] = std::clamp(progress[11 + i], -1, 5);
    } else if (saved.phase == KingPhase::Invasion) {
        saved.waveLevel = 1 + std::min(saved.wins, 40);
    }
    saved.kingHp = std::clamp(meta[9], 0, 300);
    saved.earned = std::clamp(meta[10], 0, 1000);
    for (int i = 0; i < KING_LEGACY_ROOMS; ++i) {
        if (i != KING_THRONE) saved.slots[i].type = static_cast<KingRoom>(rooms[2 * i] == 3 ? 0 : std::clamp(rooms[2 * i], 0, 5));
        saved.slots[i].upgraded = saved.slots[i].type == KingRoom::Trap && rooms[2 * i + 1] != 0;
        saved.kills[i] = std::clamp(kills[i], 0, KING_MAX_ROOM_KILLS);   // several hero groups can fall in one room
    }
    saved.hp = std::clamp(status[0], -1, 9999);
    int* fields[] = {&saved.mp, &saved.poison, &saved.poisonDmg, &saved.burn, &saved.burnDmg, &saved.weak, &saved.sunder, &saved.smoke, &saved.barrier, &saved.barrierTurns};
    for (int i = 0; i < 10; ++i) *fields[i] = std::clamp(status[i + 1], 0, 9999);
    saved.regenUsed = static_cast<unsigned>(std::clamp(status[11], 0, (1 << KING_ROOMS) - 1));
    const auto partyProgress = getInts(kv, "partyProgress");
    saved.grouped = partyProgress.size() == 42;
    if (saved.grouped) for (int i = 0; i < 3; ++i) {
        const auto value = [&](int field) { return std::clamp(partyProgress[i * 14 + field], field == 0 ? -1 : 0, 9999); };
        saved.invaders[i] = {value(0),value(1),value(2),value(3),value(4),value(5),value(6),value(7),
                             value(8),value(9),value(10),value(11),value(12),std::min(value(13), saved.potionLimit())};
    }
    const auto unitProgress = getInts(kv, "defenderProgress");
    const auto awakenedIds = getInts(kv, "kingAwakenedDefenders");
    const auto awakening = getInts(kv, "kingAwakening");
    if (!saved.dailyDay && awakening.size() == 3) {
        saved.cursedPoints = std::clamp(awakening[0], 0, 1000000);
        for (int ruler = 0; ruler < KR_COUNT; ++ruler)
            saved.royal[ruler] = std::clamp(awakening[ruler + 1], 0, 2);
    }
    const auto awakeningCombat = getInts(kv, "kingAwakeningCombat");
    if (!saved.dailyDay && saved.phase == KingPhase::Invasion && awakeningCombat.size() == 9) {
        saved.awakeningUsed = static_cast<unsigned>(awakeningCombat[0]) & 0x3Fu;
        saved.royalMarked = std::clamp(awakeningCombat[1], -1, 2);
        saved.decreeArmed = awakeningCombat[2] == 1;
        saved.decreeUsed = awakeningCombat[3] == 1;
        saved.oathMarked = awakeningCombat[4] == 1;
        saved.awakeningWeak = std::clamp(awakeningCombat[5], -1, 2);
        for (int i = 0; i < 3; ++i) saved.awakeningWards[i] = std::clamp(awakeningCombat[6 + i], 0, 10000);
    }
    const auto grid = getInts(kv, "grid");
    if (grid.size() == 1 + 3 * (KING_ROOMS - KING_LEGACY_ROOMS)) {
        saved.built = static_cast<unsigned>(grid[0]) & ((1u << KING_ROOMS) - 1);
        if (!kingLayoutValid(saved.built)) return false;
        for (int i = KING_LEGACY_ROOMS; i < KING_ROOMS; ++i) {
            const int offset = 1 + 3 * (i - KING_LEGACY_ROOMS);
            const int value = std::clamp(grid[offset], 0, 5);
            saved.slots[i] = {static_cast<KingRoom>(value == 3 ? 0 : value), value == 1 && grid[offset + 1] != 0};
            saved.kills[i] = std::clamp(grid[offset + 2], 0, KING_MAX_ROOM_KILLS);
        }
    }
    if (!(saved.built & (1u << saved.room))) return false;
    const auto route = getInts(kv, "route");
    if (route.size() == 5) {
        saved.branching = route[0] != 0;
        saved.previous = std::clamp(route[1], -1, KING_ROOMS - 1);
        saved.fled = std::clamp(route[2], 0, KING_MAX_ROOM_KILLS);   // heroes who fled, over every group
        saved.bounty = std::clamp(route[3], 0, 1000);
        saved.nextMemory = std::clamp(route[4], 1, 1000000);
    }
    const auto readMemory = [](const std::vector<int>& v, int i) {
        return KingMemory{std::clamp(v[i], 0, 1000000), std::clamp(v[i+1], 0, CLASS_COUNT - 1),
            std::clamp(v[i+2], 1, 80), std::clamp(v[i+3], 0, 4), std::clamp(v[i+4], 0, 2),
            std::clamp(v[i+5], 0, KING_ROOMS - 1), std::clamp(v[i+6], 0, 5)};
    };
    const auto readTrail = [&](const std::vector<int>& v, int i) {
        KingTrail t;
        t.hero = readMemory(v, i);
        t.result = std::clamp(v[i+7], 0, 3);
        t.worst = std::clamp(v[i+8], 0, KING_ROOMS - 1);
        t.damage = std::clamp(v[i+9], 0, 10000);
        t.visited = static_cast<unsigned>(v[i+10]) & ((1u << KING_ROOMS) - 1);
        t.length = std::clamp(v[i+11], 0, KING_ROOMS);
        for (int j = 0; j < KING_ROOMS; ++j) t.path[j] = std::clamp(v[i+12+j], 0, KING_ROOMS - 1);
        return t;
    };
    constexpr int trailSize = 12 + KING_ROOMS, historySize = 5 + 3 * trailSize;
    const auto trails = getInts(kv, "trails");
    if (trails.size() == 3 * trailSize)
        for (int i = 0; i < 3; ++i) saved.trails[i] = readTrail(trails, i * trailSize);
    const auto memory = getInts(kv, "memories");
    for (int i = 0; i + 7 <= static_cast<int>(memory.size()) && saved.memory.size() < 8; i += 7)
        if (memory[i] > 0) saved.memory.push_back(readMemory(memory, i));
    const auto history = getInts(kv, "history");
    for (int i = 0; i + historySize <= static_cast<int>(history.size()) && saved.history.size() < 20; i += historySize) {
        KingHistory h;
        h.serial = history[i]; h.earned = history[i+1]; h.count = std::clamp(history[i+2], 0, 3);
        h.worst = std::clamp(history[i+3], 0, KING_ROOMS - 1); h.damage = history[i+4];
        for (int j = 0; j < 3; ++j) h.heroes[j] = readTrail(history, i + 5 + j * trailSize);
        saved.history.push_back(h);
    }
    const auto readItems = [&](const char* key, std::vector<Item>& items, std::size_t limit) {
        const auto values = getInts(kv, key);
        for (std::size_t at = 0; at < values.size() && items.size() < limit;) {
            const Item item = itemFromInts(values, at);
            if (item.valid()) items.push_back(item);
        }
    };
    readItems("kingVault", saved.vault, KING_VAULT_LIMIT);
    readItems("kingLoot", saved.loot, KING_LOOT_LIMIT);
    readItems("kingRecovered", saved.recovered, KING_STOCK_LIMIT);
    const auto final = getInts(kv, "kingFinal");
    if (final.size() == 11) {
        saved.speed = final[0] == 2 || final[0] == 4 ? final[0] : 1;
        saved.previousEvent = std::clamp(final[1], -1, static_cast<int>(KingEvent::Count) - 1);
        saved.rulerStage = std::clamp(final[2], 0, 1);
        saved.curseExtra = std::clamp(final[3], 0, 2);
        saved.totalKilled = std::clamp(final[4], 0, 300000);
        saved.totalFled = std::clamp(final[5], 0, 300000);
        saved.totalItems = std::clamp(final[6], 0, 300000);
        saved.totalDP = std::clamp(final[7], 0, 100000000);
        saved.finalAssault = final[8] != 0; saved.completed = final[9] != 0; saved.showVictory = final[10] != 0;
    } else {
        for (const auto& past : saved.history) {
            saved.totalDP += std::clamp(past.earned, 0, 1000);
            for (int i = 0; i < past.count; ++i) {
                saved.totalKilled += past.heroes[i].result == 1;
                saved.totalFled += past.heroes[i].result == 2;
            }
        }
    }
    const auto levels = getInts(kv, "kingLevels");
    const auto damage = getInts(kv, "kingRoomDamage");
    for (int i = 0; i < KING_ROOMS; ++i) {
        if (i > 0 && i < static_cast<int>(levels.size()) && (saved.built & (1u << i)))
            saved.slots[i].level = std::clamp(levels[i], 1, 3);
        if (i < static_cast<int>(damage.size())) saved.roomDamage[i] = std::clamp(damage[i], 0, 100000000);
    }
    const auto retired = getInts(kv, "kingRetiredBest");
    if (retired.size() == 3 && retired[0] > 0 && retired[0] < saved.nextId && retired[2] >= 0 && retired[2] < ENEMY_KINDS) {
        saved.retiredBestId = retired[0];
        saved.retiredBestKills = std::clamp(retired[1], 0, 300000);
        saved.retiredBestKind = static_cast<EnemyKind>(retired[2]);
    }
    const auto defenderKills = getInts(kv, "kingDefenderKills");
    const auto gear = getInts(kv, "kingGear");
    const auto event = getInts(kv, "kingEvents");
    if (event.size() == 7) {
        saved.seed = std::max(0, event[0]);
        saved.pendingEvent = std::clamp(event[1], -1, static_cast<int>(KingEvent::Count) - 1);
        const int closed = std::clamp(event[2], -1, KING_ROOMS - 1);
        if (closed > 0 && closed != KING_THRONE && kingLayoutValid(saved.built & ~(1u << closed))) saved.closedRoom = closed;
        saved.scoutUntil = std::clamp(event[3], 0, 100003);
        saved.plague = event[4] != 0;
        saved.festival = event[5] != 0;
        saved.treasureMap = event[6] != 0;
    }
    const auto eventItem = getInts(kv, "kingEventItem");
    std::size_t eventAt = 0;
    saved.eventItem = itemFromInts(eventItem, eventAt);
    int occupancy[KING_ROOMS] = {};
    for (std::size_t i = 0; i < units.size(); i += 5) {
        if (units[i] <= 0 || units[i] >= saved.nextId || units[i + 1] < 0 ||
            units[i + 1] >= static_cast<int>(std::size(KING_RECRUITS)) ||
            std::any_of(saved.roster.begin(), saved.roster.end(), [&](const KingDefender& u) { return u.id == units[i]; }))
            return false;
        KingDefender unit{units[i], units[i + 1], std::clamp(units[i + 2], -1, KING_ROOMS - 1),
                          units[i + 3], std::clamp(units[i + 4], 0, 2)};
        for (std::size_t j = 0; j + 2 < unitProgress.size(); j += 3) {
            if (unitProgress[j] != unit.id) continue;
            unit.xp = std::clamp(unitProgress[j + 1], 0, 48);
            unit.evolved = unitProgress[j + 2] != 0 && unit.level() == 5 &&
                           kingEvolution(KING_RECRUITS[unit.recruit].kind) != KING_RECRUITS[unit.recruit].kind;
            break;
        }
        for (std::size_t at = 0; at < gear.size();) {
            const int id = gear[at++];
            const Item item = itemFromInts(gear, at);
            if (id == unit.id) { unit.gear = item; break; }
        }
        for (std::size_t j = 0; j + 1 < defenderKills.size(); j += 2)
            if (defenderKills[j] == unit.id) { unit.kills = std::clamp(defenderKills[j + 1], 0, 300000); break; }
        unit.awakened = !saved.dailyDay && unit.evolved && kingAwakenable(kingEvolution(KING_RECRUITS[unit.recruit].kind)) &&
                        std::find(awakenedIds.begin(), awakenedIds.end(), unit.id) != awakenedIds.end();
        if (unit.awakened && unit.room >= 0 && std::any_of(saved.roster.begin(), saved.roster.end(),
            [&](const KingDefender& other) { return other.awakened && other.room == unit.room; })) return false;
        unit.hp = std::clamp(unit.hp, 0, kingDefenderMax(unit));
        if (unit.recovery) unit.hp = 0;
        if (!unit.hp && !unit.recovery) unit.recovery = 1;
        if (unit.room >= 0) {
            if (!(saved.built & (1u << unit.room))) return false;
            const int capacity = kingBaseRoomCapacity(saved.slots[unit.room].type);
            if (!capacity || (unit.hp > 0 && ++occupancy[unit.room] > capacity)) return false;
        }
        saved.roster.push_back(unit);
    }
    resetKingParty();
    king = std::move(saved);
    partyCheckpoint = getInts(kv, "partyCombat");
    if (partyCheckpoint.size() > 240) partyCheckpoint.clear();
    if (king.phase == KingPhase::Invasion && king.party > 1) {
        if (!king.branching) {
            for (int i = 0; i < king.party; ++i) {
                const int cls = static_cast<int>(kingClass(king.serial, i));
                king.trails[i].hero = {0, cls, king.waveLevel, (king.serial + i) % 5, 0, 0, 0};
            }
        }
        if (!king.grouped && king.invader < king.party)
            king.invaders[king.invader] = kingSoloCheckpoint(king);
        for (int i = 0; i < king.invader; ++i)
            if (!king.trails[i].result) king.trails[i].result = 1;
        king.grouped = king.branching = true;
    }
    difficulty = king.difficulty;
    kingSaveFailed = false;
    if (king.branching && king.phase == KingPhase::Results && king.bounty) awardKingMedal(6);
    if (king.completed) awardKingMedal(8);
    return true;
}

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

void Game::startInvasion() {
    if (king.phase != KingPhase::Planning || king.pendingEvent >= 0 || !king.loot.empty()) return;
    if (king.closedRoom >= 0 && !kingHasCombat(king, kingOpenRooms(), 0)) king.closedRoom = -1;
    if (!kingHasCombat(king, kingOpenRooms(), 0)) {
        audio.play(Sfx::Error);
        toast(T("Demon King"), T("Add a Combat room or assign a throne defender."), sf::Color(215, 150, 255));
        return;
    }
    KingCampaign before = king;
    king.finalAssault = kingFinalNext();
    king.showVictory = false;
    king.waveThreat = king.finalAssault ? 4 : kingThreat();
    king.waveLevel = kingLevelFor(king.waveThreat);
    king.phase = KingPhase::Invasion;
    king.reviveAttempts = 0;
    kingStepDebt = 0.f;
    if (king.plague)
        for (auto& unit : king.roster) unit.hp = std::min(unit.hp, kingDefenderMax(unit) * 80 / 100);
    king.group = 0;
    kingResetGroup();
    for (int i = 0; i < king.party; ++i) king.trails[i].hero = kingPreview(i);
    ++king.serial;
    if (king.defense28()) {
        king.potions = std::min(5, king.serial / 6);
        for (int i = 0; i < king.party; ++i) king.invaders[i].potions = king.potions;
    }
    king.fled = king.bounty = king.lootTaken = 0;
    king.treasureBonus = king.lostDP = king.earned = 0;
    if (king.kingHp <= 0) king.kingHp = kingMaxHp();
    std::fill(std::begin(king.kills), std::end(king.kills), 0);
    if (kingCommit(std::move(before))) {
        for (int i = 0; i < king.party; ++i) kingRecord(ENEMY_KINDS + king.trails[i].hero.cls, 0);
        saveProfile();
        audio.cue(Sfx::InvasionHorn, 90.f);
        advanceKing();
    }
}

// Clears what belongs to one hero group. Kills, rewards, the Queen's HP and the defenders' HP stay.
void Game::kingResetGroup() {
    king.party = kingParty();
    king.rulerStage = king.curseExtra = 0;
    resetKingParty();
    king.invaders = {};
    king.grouped = king.party > 1;
    king.branching = true;
    king.trails = {};
    king.previous = -1;
    king.curseMask = king.trapDamage = 0;
    king.invader = king.room = 0;
    king.hp = -1;
    king.regenUsed = king.entered = 0;
}

// The current group is beaten: the next one walks in from the entrance.
void Game::nextKingGroup() {
    if (kingInParty()) resetKingParty();
    g_art.unloadHeroMotion();
    for (int i = 0; i < king.party; ++i) {
        const auto& trail = king.trails[i];
        if (trail.result == 1 || trail.result == 2) kingRecord(ENEMY_KINDS + trail.hero.cls, trail.result);
    }
    ++king.group;
    // The defenders catch their breath: the standing ones heal, the fallen ones get back up.
    for (auto& unit : king.roster) {
        if (unit.room < 0) continue;
        const int max = kingDefenderMax(unit);
        if (unit.hp > 0) unit.hp = std::min(max, unit.hp + max * KING_GROUP_REST / 100);
        else if (unit.recovery == 2) { unit.hp = std::max(1, max * KING_GROUP_REST / 100); unit.recovery = 0; }   // fell in this invasion
    }
    kingResetGroup();
    // Later groups use other heroes (index 3, 4, 5...), and never the returning hero or the champion.
    for (int i = 0; i < king.party; ++i) {
        king.trails[i].hero = kingPreview(i + 3 * king.group, 0);
        kingRecord(ENEMY_KINDS + king.trails[i].hero.cls, 0);
    }
    if (king.defense28())
        for (int i = 0; i < king.party; ++i) king.invaders[i].potions = king.potions = std::min(5, king.serial / 6);
    saveProfile();
    toast(F("Group {0} of {1} enters the dungeon!", king.group + 1, kingGroups(king.serial)),
          T("Your defenders recover half their HP."), sf::Color(215, 150, 255));
    audio.cue(Sfx::InvasionHorn, 70.f);
    saveKing();
    advanceKing();
}

int Game::kingStartPotions(int invader) const {
    if (king.defense28()) return std::min(5, king.serial / 6);
    int potions = king.waveThreat >= 3 ? 2 : king.waveThreat >= 1 ? 1 : 0;
    const auto& memory = king.trails[invader].hero;
    if (memory.id && (memory.type == static_cast<int>(KingRoom::Curse) || memory.personality == KP_ZEALOT)) ++potions;
    if (kingChampion(invader)) ++potions;
    return std::min(potions, king.potionLimit());
}

void Game::setupInvader() {
    hero = Hero{};
    hero.cls = king.branching ? static_cast<ClassType>(king.trails[king.invader].hero.cls) : kingClass(king.serial, king.invader);
    const int cls = static_cast<int>(hero.cls);
    hero.level = king.branching ? king.trails[king.invader].hero.level : king.waveLevel;
    if (king.waveThreat >= 0) {
        const auto prior = rng;
        rng.seed(341u * static_cast<unsigned>(king.serial) + static_cast<unsigned>(king.invader) + 7919u * king.group);
        const bool champion = kingChampion(king.invader);
        const int rarity = champion ? R_EPIC : king.waveThreat >= (kingInParty() ? 4 : 2) ? R_RARE : R_COMMON;
        const int gearDepth = std::min(8, std::max(1, hero.level / (kingInParty() ? 3 : 2)));
        hero.equip[SLOT_WEAPON] = genItem(SLOT_WEAPON, rarity, gearDepth, hero.cls);
        if (king.waveThreat >= 2) hero.equip[SLOT_ARMOR] = genItem(SLOT_ARMOR, rarity, gearDepth, hero.cls);
        if (king.waveThreat >= 3) {
            const int ring = king.waveThreat >= 4 && chance(8) ? R_LEGEND : rarity;
            hero.equip[SLOT_RING] = genItem(SLOT_RING, ring, gearDepth, hero.cls);
        }

        rng = prior;
    }
    for (int i = 0; i < ATTR_COUNT; ++i) hero.attr[i] = CLASSES[cls].attrs[i] + (hero.level - 1) / 2;
    if (kingChampion(king.invader)) {
        hero.bonus[ST_HP] = 12;
        hero.bonus[ST_ATK] = hero.bonus[ST_MAG] = 2;
    }
    deriveStats(hero);
    if (const int pct = kingScalingPercent()) {   // infinite growth: more HP and attack for every invasion won
        hero.bonus[ST_HP] += hero.maxHp * pct / 100;
        hero.bonus[ST_ATK] += hero.atk * pct / 100;
        hero.bonus[ST_MAG] += hero.mag * pct / 100;
        deriveStats(hero);
    }
}

int Game::kingScalingPercent() const {
    if (king.dailyDay) return 0;
    if (king.escalation) return std::min(KING_SCALING_CAP, king.wins * KING_ESCALATION_PCT + std::max(0, king.wins - KING_GOAL + 1) * KING_ENDLESS_PCT);
    return std::min(KING_SCALING_CAP, std::max(0, king.wins - KING_GOAL + 1) * KING_ENDLESS_PCT);
}

void Game::advanceKing() {
    if (king.phase != KingPhase::Invasion) return;
    if (king.invader >= king.party) { finishInvasion(true); return; }
    if (kingInParty()) loadKingParty();
    else { setupInvader(); g_art.loadHeroMotion(hero.cls); }
    state = State::KingTravel;
    focusId = -1;
    kingTravel = 0.75f;
    if (king.slots[king.room].type != KingRoom::Throne) audio.playTrack(Track::KingInvasion, 1.f, 1.2f);
}

void Game::enterKingRoom() {
    if (kingInParty() && !partyEntering) { enterPartyRoom(); return; }
    if (partyCheckpoint.empty()) {
        king.awakeningUsed = 0;
        king.awakeningWards.fill(0);
        king.royalMarked = king.awakeningWeak = -1;
        king.oathMarked = false;
        king.decreeArmed = king.decreeUsed = false;
    }
    king.entered |= 1u << king.room;
    if (king.hp < 0) {
        king.hp = hero.maxHp;
        king.mp = hero.maxMp;
        king.poison = king.poisonDmg = king.burn = king.burnDmg = king.weak = king.sunder = 0;
        king.smoke = king.barrier = king.barrierTurns = 0;
        king.curseMask = king.trapDamage = king.curseExtra = 0;
        king.rulerStage = 0;
        if (!king.defense28()) king.potions = kingStartPotions(king.invader);
    }
    bool firstVisit = true;
    if (king.branching) {
        auto& trail = king.trails[king.invader];
        firstVisit = !(trail.visited & (1u << king.room));
        if (firstVisit) {
            trail.visited |= 1u << king.room;
            trail.path[trail.length++] = king.room;
        }
    }
    const auto roomType = king.slots[king.room].type;
    if (roomType == KingRoom::Regeneration && firstVisit && !partyEntering && king.hp > 0) {
        const int heal = std::min(hero.maxHp - king.hp, hero.maxHp * KING_REGEN_HEAL / 100);
        king.hp += heal;
        if (heal > 0) toast(T("Regeneration"), F("{0} heals {1} HP.", T(info().name), heal), sf::Color(120, 235, 140));
    }
    if (roomType == KingRoom::Trap) {
        const int damage = std::min((king.slots[king.room].upgraded ? 28 : 16) * (100 + 25 * (king.slots[king.room].level - 1)) / 100,
                                    std::max(0, hero.maxHp - 1 - king.trapDamage));
        king.trapDamage += damage;
        king.roomDamage[king.room] = std::min(100000000, king.roomDamage[king.room] + std::min(king.hp, damage));
        king.hp = std::max(0, king.hp - damage);
        if (king.branching && damage > king.trails[king.invader].damage) {
            king.trails[king.invader].damage = damage;
            king.trails[king.invader].worst = king.room;
        }
        stepKingParty(king.hp == 0);
        return;
    }
    if (roomType == KingRoom::Curse) {
        std::mt19937 curseRoll(1777u * king.serial + 31u * king.invader + king.room + 7919u * king.group);
        king.curseMask |= 1 << (curseRoll() % 2);
        king.curseExtra = std::max(king.curseExtra, king.slots[king.room].level - 1);
    }
    if (roomType == KingRoom::Regeneration || roomType == KingRoom::Curse || roomType == KingRoom::Treasure) {
        stepKingParty(false);
        return;
    }

    const auto checkpoint = kingSoloCheckpoint(king);
    hero.hp = std::min(hero.maxHp, checkpoint.hp);
    if (king.curseMask & 1) hero.atk = hero.atk * 85 / 100;
    if (king.curseMask & 2) hero.def = hero.def * 85 / 100;
    hero.cons[C_POTION] = checkpoint.potions;
    kingReleased = kingChoosingHeal = false;
    kingKiller = -1;
    kingRestoreHeroAilments(hero, checkpoint);
    if (king.curseExtra && king.previous >= 0 && king.slots[king.previous].type == KingRoom::Curse) {
        if (king.curseMask & 1) hero.weakTurns = std::max(hero.weakTurns, king.curseExtra);
        if (king.curseMask & 2) hero.sunderTurns = std::max(hero.sunderTurns, king.curseExtra);
    }
    theme = kingRoomTheme(roomType);
    nodeType = NodeType::Fight;
    depth = 0;
    rng.seed(static_cast<unsigned>(king.seed) ^ (56113u * king.serial + 11297u * king.invader + king.room + 104729u * king.group));
    mobs.clear();
    mobs.emplace_back();
    kingBattleIds.fill(0);
    auto& squad = mobs.front().squad;
    const int prior = king.branching ? king.previous : king.room - 1;
    const bool regen = prior >= 0 && king.slots[prior].type == KingRoom::Regeneration &&
                       !(king.regenUsed & (1u << king.room));
    const bool treasure = prior >= 0 && king.slots[prior].type == KingRoom::Treasure &&
                          !(king.regenUsed & (1u << king.room));
    const int dominion = roomType == KingRoom::Throne ? kingPerkStrength(2) : 0;
    const auto synergies = kingSynergies(king.room);
    for (const auto& unit : king.roster) {
        if (unit.room != king.room || unit.hp <= 0 || unit.recovery != 0 || king.rulerStage != 0) continue;
        const EnemyKind base = KING_RECRUITS[unit.recruit].kind;
        Enemy defender = makeEnemy(unit.evolved ? kingEvolution(base) : base, false, ELITE_NONE);
        const auto& stats = ENEMIES[static_cast<int>(base)];
        defender.atk = stats.atk + (unit.level() - 1) / 2 + (unit.evolved ? 3 : 0);
        defender.atk += kingGearStat(unit.gear, ST_ATK) + (unit.awakened ? 2 : 0);
        defender.awakened = unit.awakened;
        defender.def = stats.def + kingGearStat(unit.gear, ST_DEF);
        defender.mr = stats.mr + kingGearStat(unit.gear, ST_RES);
        defender.kingMagic = kingGearStat(unit.gear, ST_MAG);
        defender.dodgeBonus += kingGearStat(unit.gear, ST_DODGE);
        const int maxHp = kingDefenderMax(unit);
        defender.maxHp = maxHp * (100 + dominion + kingChaosBonus(king.room) + (regen ? 20 : 0) +
            (roomType == KingRoom::Combat ? 5 * (king.slots[king.room].level - 1) : 0)) / 100;
        const auto family = KING_RECRUITS[unit.recruit].family;
        kingApplySynergy(defender, family, synergies[static_cast<int>(family)]);
        defender.hp = std::min(defender.maxHp, unit.hp + defender.maxHp - maxHp + (treasure ? maxHp * 30 / 100 : 0) +
                               (regen ? maxHp * (king.slots[prior].level - 1) / 10 : 0));
        kingBattleIds[squad.size()] = unit.id;
        squad.push_back(defender);
    }
    if (roomType == KingRoom::Throne && squad.empty()) {
        // Ruler stages are independent encounters. Stage 0 is reserved for the
        // room's guards, so another ruler can be inserted before the Queen.
        king.rulerStage = 1;
        auto& queenSeen = profile.kingRecords[static_cast<int>(EnemyKind::Queen)][0];
        if (!queenSeen) { queenSeen = 1; saveProfile(); }
        Enemy queen = makeEnemy(EnemyKind::Queen, false, ELITE_NONE);
        queen.demonKing = true;
        queen.awakened = king.royal[KR_QUEEN] == 2;
        queen.atk = DEMON_KING_STATS.atk + (king.level() - 1) * 2 + kingPerkStrength(0);
        queen.atk += king.royal[KR_QUEEN];
        queen.def = DEMON_KING_STATS.def; queen.mr = DEMON_KING_STATS.mr;
        queen.maxHp = kingMaxHp() * (100 + kingChaosBonus(king.room) + (regen ? 20 : 0)) / 100;
        queen.hp = std::min(queen.maxHp, king.kingHp + queen.maxHp - kingMaxHp() +
                            (treasure ? kingMaxHp() * 30 / 100 : 0));
        queen.alive = queen.hp > 0;
        squad.push_back(queen);
        if (queen.alive) {
            // The Demon King stands at the Queen's side. He comes back rested for every throne fight.
            auto& kingSeen = profile.kingRecords[static_cast<int>(EnemyKind::DemonKing)][0];
            if (!kingSeen) { kingSeen = 1; saveProfile(); }
            Enemy consort = makeEnemy(EnemyKind::DemonKing, false, ELITE_NONE);
            const int queenBonusHp = 6 * king.royal[KR_QUEEN] *
                (100 + 10 * (king.slots[KING_THRONE].level - 1)) / 100 *
                (100 + kingChaosBonus(king.room) + (regen ? 20 : 0)) / 100;
            consort.hp = consort.maxHp = std::max(1, (queen.maxHp - queenBonusHp) * 60 / 100);
            consort.atk = std::max(1, (queen.atk - king.royal[KR_QUEEN]) * 85 / 100);
            consort.awakened = king.royal[KR_KING] == 2;
            consort.hp = consort.maxHp += 5 * king.royal[KR_KING];
            consort.atk += king.royal[KR_KING];
            consort.def = queen.def + 2;
            consort.mr = queen.mr;
            consort.shownHp = consort.ghostHp = static_cast<float>(consort.hp);
            squad.push_back(consort);
        }
    }
    if (squad.empty()) {
        stepKingParty(false);
        return;
    }
    // Invaders really reached the throne: sound the alarm once per hero (or party) arriving.
    if (roomType == KingRoom::Throne) {
        const int key = (king.serial * 8 + king.group) * 4 + (kingInParty() ? 3 : king.invader);
        if (key != throneAlarmKey) { throneAlarmKey = key; audio.cue(Sfx::ThroneAlarm, 95.f); }
    }
    startBattle(0);
    hero.mp = std::min(hero.maxMp, checkpoint.mp);
    kingRestoreHeroWard(hero, checkpoint);
}

void Game::finishKingBattle() {
    const bool stopped = result == BattleResult::Lost;
    const bool queenFight = std::any_of(foes().begin(), foes().end(), [](const Enemy& foe) { return foe.demonKing; });
    const auto room = king.slots[king.room].type;
    king.regenUsed |= 1u << king.room;
    for (int i = 0; i < foeCount(); ++i) {
        const Enemy& foe = foes()[i];
        if (foe.demonKing) {
            king.kingHp = std::min(kingMaxHp(), std::max(0, foe.hp));
            if (!king.kingHp) kingRecord(static_cast<int>(EnemyKind::Queen), 2);
            if (stopped && i == kingKiller) kingRecord(static_cast<int>(EnemyKind::Queen), 1);
        }
        else if (foe.kind == EnemyKind::DemonKing) {   // the Queen's consort: not a recruit
            if (foe.hp <= 0) kingRecord(static_cast<int>(EnemyKind::DemonKing), 2);
            if (stopped && i == kingKiller) kingRecord(static_cast<int>(EnemyKind::DemonKing), 1);
        }
        else {
            auto unit = std::find_if(king.roster.begin(), king.roster.end(), [&](const KingDefender& u) { return u.id == kingBattleIds[i]; });
            if (unit == king.roster.end()) continue;
            unit->hp = std::min(kingDefenderMax(*unit), std::max(0, foe.hp));
            const int previousMax = kingDefenderMax(*unit);
            unit->xp = std::min(48, unit->xp + 3 + (stopped && i == kingKiller ? 6 : 0));
            if (stopped && i == kingKiller) { ++unit->kills; kingRecord(static_cast<int>(foe.kind), 1); }
            if (!unit->hp) kingRecord(static_cast<int>(foe.kind), 2);
            if (!unit->hp) unit->recovery = 2;
            else unit->hp += kingDefenderMax(*unit) - previousMax;
        }
    }
    saveProfile();
    battleMob = -1;
    clearEffects();
    const int damage = static_cast<int>(std::min<long long>(10000, hero.stats.taken));
    king.roomDamage[king.room] = std::min(100000000, king.roomDamage[king.room] + damage);
    if (king.branching) {
        auto& trail = king.trails[king.invader];
        if (damage > trail.damage) { trail.worst = king.room; trail.damage = damage; }
    }
    if (!stopped) audio.cue(Sfx::RoomFall, 85.f);   // the room's defenders are beaten (or the Queen falls)
    if (queenFight && king.kingHp == 0) {
        if (king.branching) {
            auto& trail = king.trails[king.invader];
            trail.result = 3;
            kingRemember(trail);
        }
        finishInvasion(false);
        return;
    }
    if (!stopped)
        kingRestoreSoloCheckpoint(king, kingCaptureHero(hero, king.curseMask, king.trapDamage));
    if (room == KingRoom::Throne && !queenFight && !stopped) {
        advanceKingRuler();
        return;
    }
    stepKingParty(stopped);
}

void Game::advanceKingRuler() {
    king.rulerStage = 1;
    saveKing();
    advanceKing();
}

void Game::stepKingParty(bool defeated) {
    if (kingInParty()) { nextPartyRoom(); return; }
    if (king.branching) { kingFinishTrail(defeated); return; }
    if (defeated) {
        ++king.kills[king.room];
        kingDropLoot();
        if (king.room > 0 && king.slots[king.room - 1].type == KingRoom::Treasure) king.treasureBonus += 20 + 5 * (king.slots[king.room - 1].level - 1);
    }
    if (!king.grouped) {
        if (defeated) { ++king.invader; king.room = 0; king.hp = -1; king.rulerStage = 0; }
        else ++king.room;
    } else {
        auto& invader = king.invaders[king.invader];
        invader = kingSoloCheckpoint(king);
        if (defeated) invader.hp = 0;
        int next = king.invader + 1;
        while (next < king.party && king.invaders[next].hp == 0) ++next;
        if (next == king.party) {
            next = 0;
            while (next < king.party && king.invaders[next].hp == 0) ++next;
            if (next < king.party) ++king.room;
        }
        king.invader = next;
        if (next < king.party) kingRestoreSoloCheckpoint(king, king.invaders[next]);
    }
    saveKing();
    advanceKing();
}

int Game::kingReward() const {
    int kills = 0;
    for (int n : king.kills) kills += n;
    const int threat = std::max(0, king.waveThreat);
    return kills * 30 + king.fled * 10 + king.bounty + king.treasureBonus + (king.lost ? 0 : 55 + king.party * 15 + threat * 18 - (king.festival ? 20 : 0));
}

void Game::finishInvasion(bool won) {
    if (king.phase != KingPhase::Invasion) return;
    if (won && king.group + 1 < kingGroups(king.serial)) { nextKingGroup(); return; }
    king.phase = KingPhase::Results;
    if (kingInParty()) resetKingParty();
    g_art.unloadHeroMotion();
    king.lost = !won;
    if (king.branching) {
        for (int i = 0; i < king.party; ++i) {
            const auto& trail = king.trails[i];
            if (trail.result == 1 || trail.result == 2) kingRecord(ENEMY_KINDS + trail.hero.cls, trail.result);
        }
    }
    saveProfile();
    const int oldMax = kingMaxHp();
    if (won && !king.dailyDay) king.cursedPoints = std::min(1000000, king.cursedPoints + 1);
    if (won) { ++king.wins; king.xp = std::min(180, king.xp + 15 + std::max(0, king.waveThreat) * 3); }
    if (won) king.kingHp = std::min(kingMaxHp(), king.kingHp + (kingMaxHp() - oldMax) + 18 + 2 * king.level());
    king.showVictory = won && king.finalAssault && !king.completed;
    if (king.showVictory) king.completed = true;
    king.earned = kingReward();
    king.dp += king.earned;
    king.totalDP = std::min(100000000, king.totalDP + king.earned);
    king.totalItems += king.lootTaken;
    king.totalFled += king.fled;
    for (int kills : king.kills) king.totalKilled += kills;
    if (!won) kingSettleDefeatGear();
    if (king.branching) {
        KingHistory h;
        h.earned = king.earned; h.serial = king.serial; h.count = king.party; h.heroes = king.trails;
        for (const auto& t : king.trails)
            if (t.damage > h.damage) { h.damage = t.damage; h.worst = t.worst; }
        king.history.insert(king.history.begin(), h);
        if (king.history.size() > 20) king.history.pop_back();
    }
    for (auto& unit : king.roster) {
        if (unit.recovery == 1) kingHealDefender(unit);
        else if (unit.recovery > 1) --unit.recovery;
    }
    if (!won && king.rule == KingRule::Persistent) {
        king.lostDP = king.dp * 3 / 10;
        king.dp -= king.lostDP;
        if (king.dp < 30) king.dp = 30;
        const int threat = kingThreat();
        if (threat > 0) king.threatPenalty = std::max(king.threatPenalty, king.wins - KING_THRESHOLDS[threat] + 1);
        for (auto& unit : king.roster) { unit.hp = 0; unit.recovery = 1; }
    }
    king.plague = king.festival = king.treasureMap = false;
    king.closedRoom = -1;
    if (!king.dailyDay) kingScheduleEvent();
    const bool saved = saveKing();
    if (saved) {
        if (won) awardKingMedal(0);
        if (king.wins >= 5) awardKingMedal(1);
        if (king.level() >= 6) awardKingMedal(3);
        if (kingThreat() == 4) awardKingMedal(4);
        if (king.bounty) awardKingMedal(6);
        if (!won && king.rule == KingRule::Persistent) awardKingMedal(7);
        if (king.showVictory) awardKingMedal(8);
        if (king.completed && !king.dailyDay && king.difficulty >= 0 && king.difficulty <= 2) awardKingMedal(9 + king.difficulty);
        if (king.wins >= 10) awardKingMedal(12);
        if (king.wins >= 20) awardKingMedal(13);
        if (king.level() >= 10) awardKingMedal(14);
        if (king.totalKilled >= 50) awardKingMedal(15);
        if (king.vault.size() >= 10) awardKingMedal(16);
        if (__builtin_popcount(king.built) >= KING_ROOMS) awardKingMedal(17);
        if (king.roster.size() >= 12) awardKingMedal(18);
        int evolved = 0;
        for (const auto& unit : king.roster) {
            if (unit.level() >= 5) awardKingMedal(19);
            evolved += unit.evolved;
        }
        if (evolved >= 3) awardKingMedal(20);
        if (king.perks[2] >= 0) awardKingMedal(21);
        if (king.dailyDay && king.completed) awardKingMedal(22);
        if (king.dp >= 1000) awardKingMedal(23);
    }
    if (saved && king.dailyOfficial && king.dailyDay == profile.kingDailyDay && (king.lost || king.completed)) {
        profile.kingDailyBest = std::max(profile.kingDailyBest, kingDailyScore());
        saveProfile();
    }
    if (saved && !king.dailyDay && king.lost && king.wins > profile.demonKingBest) {
        profile.demonKingBest = king.wins;
        saveProfile();
    }
    state = State::KingResults;
    battleMob = -1;
    focusId = -1;
    audio.playTrack(Track::KingPrep, 1.f, 2.5f);   // a slow fade back to the quiet version
}

void Game::updateKing(float dt) {
    updateAmbient(dt);
    kingStepDebt += dt * king.speed;
    while (kingStepDebt >= KING_STEP && (state == State::Battle || state == State::KingTravel)) {
        kingStepDebt -= KING_STEP;
        tickKing();
        if (king.command && kingWaiting()) { kingStepDebt = 0.f; break; }
    }
    if (state != State::Battle && state != State::KingTravel) kingStepDebt = 0.f;
}

void Game::tickKing() {
    struct RandomScope {
        std::mt19937& saved;
        explicit RandomScope(std::mt19937& generator) : saved(generator) { std::swap(rng, saved); }
        ~RandomScope() { std::swap(rng, saved); }
    } useKingRandom(kingRng);
    const float dt = KING_STEP;
    time += dt;
    // Ambient particles are visual and must not consume combat rolls.
    updateEffects(dt, false);
    if (state == State::KingTravel) {
        kingTravel -= dt;
        if (kingTravel <= 0.f) enterKingRoom();
        return;
    }
    if (kingInParty()) { tickPartyBattle(dt); return; }
    updateBattle(dt);
    if (state != State::Battle || result != BattleResult::None) return;
    if (busy()) return;
    if (turnCount >= KING_TURN_LIMIT) {
        addLog(T("The invader runs out of time."));
        loseBattle();
        return;
    }
    if (king.defense28() && hero.cons[C_POTION] > 0 && hero.hp * 2 < hero.maxHp) {
        useConsumable(C_POTION);
        saveKing();
    }
    if (!king.defense28() && hero.cons[C_POTION] > 0 && hero.hp * (king.branching && king.trails[king.invader].hero.personality == KP_CAUTIOUS ? 3 : 2) < hero.maxHp) {
        kingAI = true;
        battleAction(5);
        battleAction(1);
        kingAI = false;
        return;
    }
    int choice = 1;
    if (!skillsLocked()) {
        for (int slot : {1, 0}) {
            if (hero.skillCd[slot] || hero.mp < skillCost(slot)) continue;
            if (slot == 1 && (king.waveThreat <= 1 ? turnCount % 3 != 0 : hero.hp * 3 > hero.maxHp * 2 && foeCount() == 1)) continue;
            choice = 2 + slot;
            break;
        }
    }
    kingAI = true;
    battleAction(choice);
    if (!busy() && result == BattleResult::None && choice != 1) battleAction(1);
    kingAI = false;
}

bool kingAdjacent(int a, int b);
const char* kingHeroName(const KingMemory& memory);
sf::FloatRect kingRoomCard(int i) { return {32.f + 148.f * KING_X[i], 112.f + 72.f * KING_Y[i], 140.f, 62.f}; }
sf::FloatRect kingVaultCard(int i) { return {23.f + (i % 3) * 252.f, 112.f + (i / 3) * 64.f, 246.f, 59.f}; }
sf::FloatRect kingEventChoice(int i) { return {92.f, 242.f + i * 56.f, 616.f, 44.f}; }
sf::FloatRect kingExtra(int i) { return {24.f + 152.f * i, 417.f, 144.f, 32.f}; }
sf::FloatRect kingBookButton() { return {627.f, 61.f, 144.f, 32.f}; }

sf::FloatRect kingManageCard(int i) { return {249.f + (i % 2) * 260.f, 120.f + (i / 2) * 46.f, 248.f, 42.f}; }
sf::FloatRect kingPerkCard(int i) {
    return {42.f + 365.f * (i % 2), 155.f + 82.f * (i / 2), 351.f, 72.f};
}

sf::FloatRect kingUnitCard(int i) { return {25.f + 252.f * (i % 3), 242.f + 40.f * (i / 3), 244.f, 37.f}; }
constexpr KingRoom KING_EDIT_TYPES[] = {KingRoom::Combat, KingRoom::Trap, KingRoom::Regeneration, KingRoom::Curse, KingRoom::Treasure};
sf::FloatRect kingTypeCard(int i) { return {24.f + 152.f * i, 181.f, 144.f, 28.f}; }
const sf::FloatRect KING_DAILY_BEGIN_BUTTON{448.f, 465.f, 176.f, 34.f};
sf::FloatRect kingDailyChoice(int i) { return {92.f, 174.f + i * 70.f, 616.f, 55.f}; }
sf::FloatRect kingPanelChoice(int i) { return {92.f, 126.f + 82.f * i, 616.f, 55.f}; }
sf::FloatRect kingDiffChoice(int i) { return {92.f, 112.f + 66.f * i, 616.f, 52.f}; }
sf::FloatRect kingSlotCard(int i) { return {40.f, 124.f + 84.f * i, 600.f, 70.f}; }
sf::FloatRect kingSlotDelete(int i) { return {650.f, 139.f + 84.f * i, 110.f, 40.f}; }
sf::FloatRect kingBattleChoice(int i) { return {110.f + 199.f * i, 428.f, 188.f, 32.f}; }
sf::FloatRect partyTargetButton(int i) { return {28.f + 158.f * i, 414.f, 148.f, 34.f}; }
const sf::FloatRect KING_CONTROL_BUTTON{177.f, 465.f, 144.f, 34.f};
sf::FloatRect kingShopCard(int i) { return {25.f + 252.f * (i % 3), 92.f + 76.f * (i / 3), 244.f, 69.f}; }
sf::FloatRect kingAction(int i) { return {24.f + 152.f * i, 465.f, 144.f, 34.f}; }
constexpr int KING_TRAP_COST = 25, KING_REGEN_COST = 35, KING_TRAP_UPGRADE = 30, KING_HEAL_COST = 8;

int kingRoomPrice(KingRoom room) {
    if (room == KingRoom::Trap) return KING_TRAP_COST;
    if (room == KingRoom::Regeneration) return KING_REGEN_COST;
    if (room == KingRoom::Curse) return 35;
    if (room == KingRoom::Treasure) return 50;
    return 0;
}

void Game::kingWidgets() {
    switch (state) {
        case State::KingTravel:
        case State::Battle:
            addWidget(kingAction(4), W_KING_SPEED);
            addWidget(kingAction(3), W_KING_SKIP);
            addWidget(kingAction(0), W_KING_BACK);
            addWidget(KING_CONTROL_BUTTON, W_KING_CONTROL);
            if (king.command && kingDecreeAvailable() && !king.decreeArmed)
                addWidget(kingAction(2), W_KING_DECREE);
            if (kingWaiting() && kingInParty()) {
                for (int i = 0; i < king.party; ++i)
                    if (!king.trails[i].result) addWidget(partyTargetButton(i), W_KING_TARGET + i);
                if (partyCommandTarget >= 0) {
                    addWidget({514.f, 414.f, 116.f, 34.f}, W_KING_ATTACK);
                    const int fi = partyOrder[partyCursor] - 3;
                    if (!foes()[fi].cd[kingSpecial(fi).second]) addWidget({638.f, 414.f, 136.f, 34.f}, W_KING_SPECIAL);
                }
            } else if (kingWaiting()) {
                if (kingChoosingHeal) {
                    const int acting = actQueue.front();
                    for (int i = 0; i < foeCount(); ++i)
                        if (foes()[i].alive && foes()[i].hp < foes()[i].maxHp &&
                            (baseEnemy(foes()[acting].kind) != EnemyKind::Slime || acting == i))
                            addWidget(kingBattleChoice(i), W_KING_TARGET + i);
                } else {
                    addWidget(kingBattleChoice(0), W_KING_ATTACK);
                    addWidget(kingBattleChoice(1), W_KING_SPECIAL);
                }
            }
            break;
        case State::KingStart:
            for (int i = 0; i < KING_SAVE_SLOTS; ++i) {
                addWidget(kingSlotCard(i), W_KING_SLOT + i);
                if (kingSlots[i].used) addWidget(kingSlotDelete(i), W_KING_SLOT_DELETE + i);
            }
            if (kingFreeSlot() >= 0) addWidget(kingAction(4), W_KING_NEW_CAMPAIGN);
            addWidget(kingAction(0), W_KING_BACK);
            break;
        case State::KingSetup:
            for (int i = 0; i < 3; ++i) addWidget(kingPanelChoice(i), W_KING_RULE + i);
            addWidget(kingAction(0), W_KING_CANCEL);
            addWidget(kingAction(4), W_KING_CONFIRM);
            break;
        case State::KingDifficulty:
            for (int i = 0; i < (difficultyOpen(ESCALATION_DIFFICULTY, 0) ? 4 : 3); ++i) addWidget(kingDiffChoice(i), W_KING_DIFFICULTY + i);
            addWidget(kingAction(0), W_KING_CANCEL);
            addWidget(kingAction(4), W_KING_CONFIRM);
            break;
        case State::KingHistory:
            addWidget(kingAction(0), W_KING_BACK);
            if (kingHistoryPage > 0) addWidget(kingAction(1), W_KING_HISTORY_PREV);
            if ((kingHistoryPage + 1) * KING_HISTORY_PAGE < static_cast<int>(king.history.size())) addWidget(kingAction(4), W_KING_HISTORY_NEXT);
            break;
        case State::KingVault:
        case State::KingGear:
            for (int i = 0; i < static_cast<int>(king.vault.size()); ++i) addWidget(kingVaultCard(i), W_KING_VAULT_ITEM + i);
            addWidget(kingAction(0), W_KING_BACK);
            if (state == State::KingGear) {
                if (kingVaultIndex >= 0) addWidget(kingAction(4), W_KING_CONFIRM);
                if (king.roster[kingManagedUnit].gear.valid()) addWidget(kingAction(2), W_KING_UNEQUIP);
            } else if (kingVaultIndex >= 0) {
                addWidget(kingAction(3), W_KING_SELL_ITEM);
                addWidget(kingAction(4), W_KING_DISCARD);
            }
            break;
        case State::KingEvent:
            for (int i = 0; i < 3; ++i)
                if (i < 2 || kingEventAllowed(i)) addWidget(kingEventChoice(i), W_KING_EVENT_CHOICE + i);
            addWidget(kingAction(0), W_KING_BACK);
            break;
        case State::KingHelp:
        case State::KingScout:
            addWidget(kingAction(0), W_KING_BACK);
            break;
        case State::KingManage:
            if (!kingConfirmEvolution && !kingConfirmRemove) {
                for (int i = 0; i < static_cast<int>(king.roster.size()); ++i) addWidget(kingManageCard(i), W_KING_UNIT + i);
                if (!king.roster.empty()) {
                    const auto& unit = king.roster[kingManagedUnit];
                    if (!king.dailyDay && unit.evolved &&
                        kingAwakenable(kingEvolution(KING_RECRUITS[unit.recruit].kind)) && !unit.awakened) {
                        if (kingCanAwakenDefender(kingManagedUnit)) addWidget(kingAction(4), W_KING_AWAKEN_UNIT);
                    } else addWidget(kingAction(4), W_KING_EVOLVE);
                    addWidget(kingAction(2), W_KING_GEAR);
                    addWidget(kingAction(3), W_KING_REMOVE_UNIT);
                }
            } else addWidget(kingAction(4), W_KING_CONFIRM);
            addWidget(kingAction(0), W_KING_BACK);
            break;
        case State::KingPerks:
            if (kingPendingPerk() >= 0)
                for (int i = 0; i < 6; ++i) addWidget(kingPerkCard(i), W_KING_PERK + i);
            addWidget(kingAction(0), W_KING_BACK);
            break;
        case State::KingDaily:
            addWidget(kingAction(0), W_KING_BACK);
            if (kingUnreadable) {
                addWidget(kingAction(4), W_KING_DAILY_BACKUP);
                break;
            }
            if (kingDailyChoiceIndex >= 0) addWidget(KING_DAILY_BEGIN_BUTTON, W_KING_DAILY_BEGIN);
            if (king.dailyDay == today()) addWidget(kingAction(4), W_KING_DAILY_RESUME);
            if (king.dailyDay != today() || (king.phase == KingPhase::Results && (king.lost || king.completed)))
                for (int i = 0; i < 3; ++i) addWidget(kingDailyChoice(i), W_KING_DAILY_RECRUIT + i);
            break;
        case State::KingBestiary:
            addWidget(kingAction(0), W_KING_BACK);
            if (kingBookPage > 0) addWidget(kingAction(1), W_KING_BOOK_PREV);
            if (kingBookPage + 1 < kingBookPages()) addWidget(kingAction(4), W_KING_BOOK_NEXT);
            addWidget(kingExtra(1), W_KING_BOOK_CATEGORY);
            addWidget(kingExtra(2), W_KING_BOOK_FAMILY);
            addWidget(kingExtra(3), W_KING_BOOK_SORT);
            break;
        case State::KingDungeon: {
            addWidget(kingBookButton(), W_KING_BOOK);
            addWidget({727.f, 27.f, 41.f, 31.f}, W_KING_HELP);
            for (int i = 0; i < KING_ROOMS; ++i) addWidget(kingRoomCard(i), W_KING_ROOM + i);
            const int ids[] = {W_KING_BACK, W_KING_MANAGE, W_KING_PERKS, W_KING_SHOP, W_KING_START};
            for (int i = 0; i < 5; ++i) addWidget(kingAction(i), ids[i]);
            const int extras[] = {W_KING_HISTORY, W_KING_MEDALS, W_KING_OPTIONS, W_KING_EXIT, king.scoutUntil > king.serial ? W_KING_SCOUT : W_KING_VAULT};
            for (int i = 0; i < 5; ++i) addWidget(kingExtra(i), extras[i]);
            if (king.scoutUntil > king.serial) addWidget({647.f, 322.f, 127.f, 30.f}, W_KING_VAULT);
            break;
        }
        case State::KingRoomMenu:
            addWidget(kingAction(0), W_KING_BACK);
            if (!(king.built & (1u << kingSelected))) {
                addWidget(kingAction(4), W_KING_BUILD);
                break;
            }
            if (kingSelected == KING_THRONE && !king.dailyDay)
                for (int ruler = 0; ruler < KR_COUNT; ++ruler)
                    if (king.royal[ruler] < 2 && king.cursedPoints >= KING_ROYAL_COST[king.royal[ruler]])
                        addWidget(kingRoyalButton(ruler), W_KING_AWAKEN_ROYAL + ruler);
            if (kingSelected > 0 && king.slots[kingSelected].level < 3)
                addWidget(kingAction(3), W_KING_UPGRADE);
            if (kingSelected != KING_THRONE) {
                for (int i = 0; i < 5; ++i) addWidget(kingTypeCard(i), W_KING_SET_ROOM + i);
                if (kingSelected != 0) addWidget(kingAction(4), W_KING_REMOVE);
            }
            if (king.slots[kingSelected].type == KingRoom::Trap && !king.slots[kingSelected].upgraded)
                addWidget(kingAction(2), W_KING_TRAP);
            {
                int visible = 0;
                for (int i = 0; i < static_cast<int>(king.roster.size()); ++i) {
                    const auto& unit = king.roster[i];
                    if (!kingRoomShows(unit)) continue;
                    const auto card = kingUnitCard(visible++);
                    if (unit.room == kingSelected || (unit.hp > 0 && !unit.recovery &&
                        kingCanAssign(kingSelected, unit)))
                        addWidget(card, W_KING_UNIT + i);
                }
            }
            break;
        case State::KingRecruit:
            for (int i = 0; i < static_cast<int>(std::size(KING_RECRUITS)); ++i)
                addWidget(kingShopCard(i), W_KING_RECRUIT_ITEM + i);
            addWidget(kingAction(0), W_KING_BACK);
            addWidget(kingAction(4), W_KING_HEAL);
            if (kingSelectedRecruit >= 0) addWidget(kingAction(2), W_KING_BUY);
            break;
        case State::KingResults:
            if (king.dailyDay && (king.lost || king.completed)) {
                addWidget(kingAction(0), W_KING_BACK);
                addWidget(kingAction(4), king.loot.empty() ? W_KING_NEXT : W_KING_LOOT);
                break;
            }
            addWidget(kingAction(0), W_KING_BACK);
            addWidget(kingAction(4), !king.loot.empty() ? W_KING_LOOT :
                      king.lost && king.rule != KingRule::Persistent ? W_KING_NEW : W_KING_NEXT);
            if (king.loot.empty() && king.showVictory) addWidget(kingAction(3), W_KING_NEW);   // the 30 invasions are won
            break;
        default: break;
    }
}

void Game::kingActivate(int id) {
    if (state == State::KingDaily && id != W_KING_BACK) {
        if (kingUnreadable) {
            if (id == W_KING_DAILY_BACKUP) backupKingDaily();
            return;
        }
        if (id == W_KING_DAILY_BEGIN) {
            startKingDaily(kingDailyChoiceIndex);
            return;
        }
        if (id == W_KING_DAILY_RESUME && king.dailyDay == today()) {
            if (king.phase == KingPhase::Invasion) advanceKing();
            else state = king.phase == KingPhase::Results ? State::KingResults : State::KingDungeon;
            focusId = -1;
        } else if (id >= W_KING_DAILY_RECRUIT && id < W_KING_DAILY_RECRUIT + 3) {
            kingDailyChoiceIndex = id - W_KING_DAILY_RECRUIT;
            focusId = W_KING_DAILY_BEGIN;
        }
        return;
    }
    if (state == State::KingBestiary) {
        switch (id) {
            case W_KING_BACK: state = State::KingDungeon; focusId = W_KING_BOOK; return;
            case W_KING_BOOK_CATEGORY: kingBookCategory = (kingBookCategory + 1) % 3; kingBookFamily = kingBookPage = 0; break;
            case W_KING_BOOK_FAMILY:
                kingBookFamily = (kingBookFamily + 1) % 6;
                if (kingBookFamily) kingBookCategory = 1;
                kingBookPage = 0;
                break;
            case W_KING_BOOK_SORT: kingBookSort = (kingBookSort + 1) % 3; kingBookPage = 0; break;
            case W_KING_BOOK_PREV: kingBookPage = std::max(0, kingBookPage - 1); return;
            case W_KING_BOOK_NEXT: kingBookPage = std::min(kingBookPages() - 1, kingBookPage + 1); return;
            default: return;
        }
        refreshKingBestiary();
        return;
    }
    if (id == W_KING_BACK) {
        if (state == State::KingSetup || state == State::KingDifficulty) { kingActivate(W_KING_CANCEL); return; }
        if (state == State::Battle && kingChoosingHeal) { kingChoosingHeal = false; return; }
        if (state == State::KingManage && (kingConfirmEvolution || kingConfirmRemove)) {
            kingConfirmEvolution = kingConfirmRemove = false; return;
        }
        if (state == State::KingVault || state == State::KingGear || state == State::KingEvent || state == State::KingScout || state == State::KingHelp) {
            state = state == State::KingGear ? State::KingManage :
                    state == State::KingEvent || kingLootReview ? State::KingResults : State::KingDungeon;
            kingLootReview = false;
            focusId = -1;
            return;
        }
        if (state == State::KingRecruit || state == State::KingManage || state == State::KingPerks || state == State::KingHistory || state == State::KingRoomMenu) state = State::KingDungeon;
        else {
            if (kingSaveFailed && !kingUnreadable && !saveKing()) return;
            if (kingInParty()) resetKingParty();
            g_art.unloadHeroMotion();
            kingActive = false;
            difficulty = kingPreviousDifficulty;
            state = State::Menu;
            battleMob = -1;
            clearEffects();
            audio.playTrack(Track::Menu);
            audio.useMusicSet(1);
        }
        focusId = -1;
        return;
    }
    if (state == State::Battle || state == State::KingTravel) {
        if (id == W_KING_DECREE && king.command && kingDecreeAvailable() && !king.decreeArmed) {
            KingCampaign before = king;
            king.decreeArmed = true;
            kingCommit(std::move(before));
            return;
        }
        if (id == W_KING_SPEED) {
            KingCampaign before = king;
            king.speed = king.speed == 4 ? 1 : king.speed * 2;
            kingCommit(std::move(before));
        }
        if (id == W_KING_SKIP) skipKing(state == State::KingTravel);
        if (id == W_KING_CONTROL) {
            KingCampaign before = king;
            king.command = !king.command;
            kingChoosingHeal = false;
            kingCommit(std::move(before));
        }
        if (kingInParty()) {
            if (kingWaiting()) {
                if (id >= W_KING_TARGET && id < W_KING_TARGET + king.party && !king.trails[id - W_KING_TARGET].result) {
                    partyCommandTarget = id - W_KING_TARGET;
                    saveKing();
                }
                const int fi = partyOrder[partyCursor] - 3;
                const bool special = id == W_KING_SPECIAL && !foes()[fi].cd[kingSpecial(fi).second];
                if (partyCommandTarget >= 0 && (id == W_KING_ATTACK || special)) {
                    const auto previousRng = rng;
                    playPartyTurn(id == W_KING_ATTACK ? 0 : 1);
                    rng = previousRng;
                }
            }
            return;
        }
        if (id == W_KING_ATTACK) kingCommand(false);
        if (id == W_KING_SPECIAL) kingCommand(true);
        if (id >= W_KING_TARGET && id < W_KING_TARGET + 3 && kingChoosingHeal)
            kingCommand(true, id - W_KING_TARGET);
        return;
    }
    if (state == State::KingStart) {
        const int armed = kingDeleteArm;
        kingDeleteArm = -1;
        if (id >= W_KING_SLOT && id < W_KING_SLOT + KING_SAVE_SLOTS) {
            const int slot = id - W_KING_SLOT;
            kingReplaceFromStart = true;
            if (kingSlots[slot].used) openKingSlot(slot);
            else startKingInSlot(slot, false);
        } else if (id >= W_KING_SLOT_DELETE && id < W_KING_SLOT_DELETE + KING_SAVE_SLOTS) {
            const int slot = id - W_KING_SLOT_DELETE;
            if (armed != slot) { kingDeleteArm = slot; audio.play(Sfx::Error, 50.f); return; }   // press again to delete
            std::error_code ec;
            fs::remove(dataFile(KING_SLOT_FILES[slot]), ec);
            fs::remove(exeDir() / KING_SLOT_FILES[slot], ec);   // an old copy next to the exe would come back otherwise
            readKingSlots();
            kingSaveFailed = kingSlots[slot].used;
            if (!kingSaveFailed) addLog(F("Campaign {0} deleted.", slot + 1));
            audio.play(Sfx::Smash, 60.f);
            focusId = -1;
        } else if (id == W_KING_NEW_CAMPAIGN && kingFreeSlot() >= 0) {
            kingReplaceFromStart = true;
            startKingInSlot(kingFreeSlot(), false);
        }
        return;
    }
    if (state == State::KingSetup) {
        if (id >= W_KING_RULE && id < W_KING_RULE + 3) kingNewRule = static_cast<KingRule>(id - W_KING_RULE);
        if (id == W_KING_CONFIRM) { state = State::KingDifficulty; kingNewDifficulty = 1; kingNewEscalation = false; focusId = -1; }
        if (id == W_KING_CANCEL) {
            if (kingReplaceFromStart) { readKingSlots(); state = State::KingStart; }
            else if (kingReplacing || king.phase == KingPhase::Results) state = State::KingResults;
            else { state = State::Menu; kingActive = false; difficulty = kingPreviousDifficulty; audio.playTrack(Track::Menu); audio.useMusicSet(1); }
            focusId = -1;
        }
        return;
    }
    if (state == State::KingDifficulty) {
        if (id >= W_KING_DIFFICULTY && id < W_KING_DIFFICULTY + 4 && (id - W_KING_DIFFICULTY < 3 || difficultyOpen(ESCALATION_DIFFICULTY, 0))) {
            kingNewEscalation = id - W_KING_DIFFICULTY == 3;
            kingNewDifficulty = kingNewEscalation ? 2 : id - W_KING_DIFFICULTY;
        }
        if (id == W_KING_CONFIRM) {
            kingReplaceFromStart = false;
            const bool inherit = kingNewInherit && king.lost && king.rule == KingRule::Roguelite && kingNewRule == KingRule::Roguelite;
            if (!inherit) king = KingCampaign{};
            else if (kingNewSlot != kingSlot && !kingDailySlot) {
                // The fallen campaign stays saved in its own slot, but its items move on: empty its Vault
                // there so they can't be passed on twice.
                KingCampaign fallen = king;
                king.vault.clear();
                king.recovered.clear();
                saveKing();
                king = std::move(fallen);
            }
            if (!kingDailySlot) kingSlot = kingNewSlot;
            newKing();
        }
        if (id == W_KING_CANCEL) { state = State::KingSetup; focusId = -1; }
        return;
    }
    if (state == State::KingHistory) {
        if (id == W_KING_HISTORY_PREV && kingHistoryPage > 0) --kingHistoryPage;
        if (id == W_KING_HISTORY_NEXT && (kingHistoryPage + 1) * KING_HISTORY_PAGE < static_cast<int>(king.history.size())) ++kingHistoryPage;
        return;
    }
    if (state == State::KingVault || state == State::KingGear) {
        if (id >= W_KING_VAULT_ITEM && id < W_KING_VAULT_ITEM + static_cast<int>(king.vault.size())) {
            kingVaultIndex = id - W_KING_VAULT_ITEM;
            kingDiscardConfirm = kingSellConfirm = false;
        } else if (state == State::KingGear && (id == W_KING_UNEQUIP || (id == W_KING_CONFIRM && kingVaultIndex >= 0))) {
            if (kingGearChange(id == W_KING_UNEQUIP ? -1 : kingVaultIndex)) kingVaultIndex = -1;
            else audio.play(Sfx::Error);
        } else if (state == State::KingVault && kingVaultIndex >= 0 && (id == W_KING_SELL_ITEM || id == W_KING_DISCARD)) {
            if (id == W_KING_DISCARD && !kingDiscardConfirm) { kingDiscardConfirm = true; kingSellConfirm = false; return; }
            if (id == W_KING_SELL_ITEM && king.vault[kingVaultIndex].rarity >= R_RARE && !kingSellConfirm) {
                kingSellConfirm = true;
                kingDiscardConfirm = false;
                return;
            }
            if (kingDisposeItem(kingVaultIndex, id == W_KING_SELL_ITEM)) {
                kingVaultIndex = -1;
                kingDiscardConfirm = kingSellConfirm = false;
                focusId = -1;
            }
        }
        return;
    }
    if (state == State::KingEvent) {
        if (id >= W_KING_EVENT_CHOICE && id < W_KING_EVENT_CHOICE + 3 && !kingChooseEvent(id - W_KING_EVENT_CHOICE))
            audio.play(Sfx::Error);
        return;
    }
    if (state == State::KingResults) {
        if (id == W_KING_LOOT && !king.loot.empty()) {
            kingLootReview = true;
            kingVaultIndex = -1;
            kingDiscardConfirm = kingSellConfirm = false;
            state = State::KingVault;
            focusId = -1;
            return;
        }
        if (!king.loot.empty()) return;
        if (king.dailyDay && (king.lost || king.completed)) {
            if (id == W_KING_NEW || id == W_KING_NEXT) { kingDailyChoiceIndex = -1; state = State::KingDaily; focusId = -1; }
            return;
        }
        if (id == W_KING_NEW && (king.lost || king.showVictory)) {
            // A new campaign goes to a free slot, so this one stays saved; only with every slot in use
            // does it replace this one (the setup screen says so).
            readKingSlots();
            const int free = kingFreeSlot();
            kingReplaceFromStart = false;
            startKingInSlot(free >= 0 ? free : kingSlot, true);
        } else if (id == W_KING_NEXT && (!king.lost || king.rule == KingRule::Persistent)) {
            if (king.pendingEvent >= 0) { state = State::KingEvent; focusId = -1; return; }
            KingCampaign before = king;
            king.phase = KingPhase::Planning;
            king.lost = king.showVictory = false;
            if (kingCommit(std::move(before))) { state = State::KingDungeon; focusId = -1; }
        }
        return;
    }
    if (king.phase != KingPhase::Planning) return;
    if (state == State::KingManage) {
        if (!kingConfirmEvolution && !kingConfirmRemove && id >= W_KING_UNIT && id < W_KING_UNIT + static_cast<int>(king.roster.size()))
            kingManagedUnit = id - W_KING_UNIT;
        if (!kingConfirmEvolution && !kingConfirmRemove && id == W_KING_GEAR && !king.roster.empty()) {
            state = State::KingGear;
            kingVaultIndex = -1;
            focusId = -1;
            return;
        }
        if (!kingConfirmEvolution && id == W_KING_REMOVE_UNIT && !king.roster.empty()) kingConfirmRemove = true;
        if (id == W_KING_CONFIRM && kingConfirmRemove) {
            if (kingRemoveDefender()) { kingConfirmRemove = false; focusId = -1; }
            else audio.play(Sfx::Error);
            return;
        }
        if (id == W_KING_AWAKEN_UNIT && !kingConfirmEvolution && !kingConfirmRemove) {
            if (!kingAwakenDefender(kingManagedUnit)) audio.play(Sfx::Error);
            return;
        }
        if (id == W_KING_EVOLVE && !king.roster.empty()) {
            const auto& unit = king.roster[kingManagedUnit];
            const auto base = KING_RECRUITS[unit.recruit].kind;
            if (!unit.evolved && base != kingEvolution(base)) kingConfirmEvolution = true;
        }
        if (id == W_KING_CONFIRM && kingConfirmEvolution) {
            if (kingEvolve(kingManagedUnit)) kingConfirmEvolution = false;
            else audio.play(Sfx::Error);
        }
        return;
    }
    if (state == State::KingPerks) {
        const int tier = kingPendingPerk();
        if (tier >= 0 && id >= W_KING_PERK && id < W_KING_PERK + 6) {
            KingCampaign before = king;
            king.perks[tier] = id - W_KING_PERK;
            kingCommit(std::move(before));
        }
        return;
    }
    if (state == State::KingRecruit) {
        if (id >= W_KING_RECRUIT_ITEM && id < W_KING_RECRUIT_ITEM + static_cast<int>(std::size(KING_RECRUITS))) {
            kingSelectedRecruit = id - W_KING_RECRUIT_ITEM;
        } else if (id == W_KING_BUY && kingSelectedRecruit >= 0) {
            if (kingRecruit(kingSelectedRecruit)) {
                focusId = W_KING_RECRUIT_ITEM + kingSelectedRecruit;
                kingSelectedRecruit = -1;
                audio.play(Sfx::Coin);
            } else audio.play(Sfx::Error);
        } else if (id == W_KING_HEAL) {
            const auto damaged = std::find_if(king.roster.begin(), king.roster.end(),
                [this](const KingDefender& unit) { return unit.hp < kingDefenderMax(unit); });
            if (damaged == king.roster.end() || king.dp < KING_HEAL_COST) { audio.play(Sfx::Error); return; }
            KingCampaign before = king;
            king.dp -= KING_HEAL_COST;
            kingHealDefender(*damaged);
            kingCommit(std::move(before));
        }
        return;
    }
    if (state != State::KingDungeon && state != State::KingRoomMenu) return;
    if (id == W_KING_BOOK && state == State::KingDungeon) {
        state = State::KingBestiary;
        kingBookCategory = kingBookFamily = kingBookSort = kingBookPage = 0;
        refreshKingBestiary();
        focusId = W_KING_BOOK_CATEGORY;
        return;
    }
    if (id == W_KING_HELP) { state = State::KingHelp; focusId = -1; return; }
    if (id == W_KING_HISTORY) { state = State::KingHistory; kingHistoryPage = 0; focusId = -1; return; }
    if (id == W_KING_VAULT || id == W_KING_SCOUT) {
        state = id == W_KING_VAULT ? State::KingVault : State::KingScout;
        kingVaultIndex = -1;
        kingDiscardConfirm = kingLootReview = false;
        focusId = -1;
        return;
    }
    if (id == W_KING_MEDALS) { openMedals(true, true); return; }
    if (id == W_KING_OPTIONS) { openOptions(State::KingDungeon); return; }
    if (id == W_KING_EXIT) { window.close(); return; }
    if (id >= W_KING_ROOM && id < W_KING_ROOM + KING_ROOMS) {
        kingSelected = id - W_KING_ROOM;
        state = State::KingRoomMenu;
        focusId = -1;
        return;
    }
    if (id >= W_KING_AWAKEN_ROYAL && id < W_KING_AWAKEN_ROYAL + KR_COUNT) {
        if (!kingRoyalUpgrade(id - W_KING_AWAKEN_ROYAL)) audio.play(Sfx::Error);
        return;
    }
    if (id == W_KING_UPGRADE) { if (!kingUpgradeRoom()) audio.play(Sfx::Error); return; }
    if (id == W_KING_BUILD || id == W_KING_REMOVE) { kingEditRoom(id == W_KING_BUILD); return; }
    if (id == W_KING_SHOP) { state = State::KingRecruit; kingSelectedRecruit = -1; focusId = -1; return; }
    if (id == W_KING_MANAGE) { state = State::KingManage; kingManagedUnit = 0; kingConfirmEvolution = kingConfirmRemove = false; focusId = -1; return; }
    if (id == W_KING_PERKS) { state = State::KingPerks; focusId = -1; return; }
    if (id == W_KING_START) { startInvasion(); return; }

    KingCampaign before = king;
    auto& room = king.slots[kingSelected];
    if (id >= W_KING_SET_ROOM && id < W_KING_SET_ROOM + 5 && kingSelected != KING_THRONE) {
        const auto next = KING_EDIT_TYPES[id - W_KING_SET_ROOM];
        if (next == room.type) return;
        if (king.defense28()) {
            room.type = next;
            const int blocked = kingBlockedEdit(king, king.built);
            room.type = before.slots[kingSelected].type;
            if (blocked >= 0 || (next != KingRoom::Combat &&
                std::any_of(king.roster.begin(), king.roster.end(), [this](const KingDefender& u) { return u.room == kingSelected; }))) {
                toast(T("Demon King"), F("Move defenders out of room {0} first.", (blocked >= 0 ? blocked : kingSelected) + 1), sf::Color(225, 140, 150));
                return;
            }
        }
        const int cost = kingRoomPrice(next);
        if (king.dp + kingRoomUpgradeRefund(kingSelected) < cost) { audio.play(Sfx::Error); return; }
        king.dp += kingRoomUpgradeRefund(kingSelected) - cost;
        room = {next, false};
        for (auto& unit : king.roster) if (unit.room == kingSelected) unit.room = -1;
    } else if (id == W_KING_TRAP && room.type == KingRoom::Trap && !room.upgraded && king.dp >= KING_TRAP_UPGRADE) {
        king.dp -= KING_TRAP_UPGRADE;
        room.upgraded = true;
    } else if (id >= W_KING_UNIT && id < W_KING_UNIT + static_cast<int>(king.roster.size())) {
        auto& unit = king.roster[id - W_KING_UNIT];
        if (!kingRoomShows(unit)) return;
        if (unit.room == kingSelected) unit.room = -1;
        else if (unit.hp > 0 && !unit.recovery && kingCanAssign(kingSelected, unit)) unit.room = kingSelected;
        else { audio.play(Sfx::Error); return; }
    } else { audio.play(Sfx::Error); return; }
    kingCommit(std::move(before));
}

void Game::drawKing() {
    if (state == State::KingBestiary) { drawKingBestiary(); return; }
    if (state == State::KingDaily) {
        drawBackdrop();
        const sf::Color title(205, 177, 248), copy(229, 215, 197);
        drawTitle(T("Daily Demon King"), 65.f, 32, title);
        if (kingUnreadable) {
            drawTextFit(window, T("The daily save cannot be read. Its contents are preserved."), 400.f, 154.f, 16, 730.f, copy, true);
            drawTextFit(window, T("Create a backup before starting again."), 400.f, 194.f, 14, 730.f, copy, true);
            drawButton(window, kingAction(0), T("Back"), focused(W_KING_BACK));
            drawButton(window, kingAction(4), T("Back up save"), focused(W_KING_DAILY_BACKUP), true, "", 12);
            return;
        }
        const int day = today();
        const int tries = day == profile.kingDailyDay ? profile.kingDailyTries : 0;
        const int best = day == profile.kingDailyDay ? profile.kingDailyBest : 0;
        drawText(window, F("{0} | Best score {1} | Attempts {2}", day, best, tries), 400.f, 111.f, 15, copy, true);
        drawTextFit(window, T("Survive 10 invasions. Your first attempt is official."),
                    400.f, 140.f, 14, 720.f, copy, true);
        if (king.dailyDay != day || (king.phase == KingPhase::Results && (king.lost || king.completed))) {
            for (int i = 0; i < 3; ++i) {
                const auto r = kingDailyChoice(i);
                const auto& recruit = KING_RECRUITS[kingDailyRecruit(i)];
                const auto& stats = ENEMIES[static_cast<int>(recruit.kind)];
                drawCard(window, r, focused(W_KING_DAILY_RECRUIT + i) || i == kingDailyChoiceIndex, true, title);
                drawText(window, T(stats.name), r.left + 13.f, r.top + 9.f, 17, title);
                drawTextFit(window, T(stats.ability), r.left + 13.f, r.top + 34.f, 13, r.width - 26.f, copy);
            }
        }
        drawButton(window, kingAction(0), T("Back"), focused(W_KING_BACK));
        if (king.dailyDay == day)
            drawButton(window, kingAction(4), T(king.phase == KingPhase::Results ? "Results" : "Continue"), focused(W_KING_DAILY_RESUME));
        if (kingDailyChoiceIndex >= 0)
            drawButton(window, KING_DAILY_BEGIN_BUTTON, T(tries ? "Start practice attempt" : "Start official attempt"),
                       focused(W_KING_DAILY_BEGIN), true, "", 11);
        return;
    }
    if (state == State::KingResults && king.dailyDay && (king.lost || king.completed)) {
        drawBackdrop();
        const sf::Color title(205, 177, 248), copy(229, 215, 197);
        drawTitle(T("Daily Demon King"), 108.f, 30, title);
        drawText(window, F("Daily score: {0}", kingDailyScore()), 400.f, 178.f, 25, title, true);
        drawText(window, T(king.dailyOfficial ? "Official attempt" : "Practice attempt"), 400.f, 219.f, 16, copy, true);
        drawTextFit(window, F("{0} | Best score {1} | Attempts {2}", king.dailyDay, profile.kingDailyBest, profile.kingDailyTries),
                    400.f, 255.f, 14, 720.f, copy, true);
        drawTextFit(window, F("{0}/{1} invasions survived | {2} heroes defeated", king.wins, KING_DAILY_LENGTH, king.totalKilled),
                    400.f, 287.f, 14, 720.f, copy, true);
        drawButton(window, kingAction(0), T("Menu"), focused(W_KING_BACK));
        drawButton(window, kingAction(4), T(king.loot.empty() ? "Continue" : "Review loot"), focused(king.loot.empty() ? W_KING_NEXT : W_KING_LOOT));
        return;
    }
    if (state == State::KingVault || state == State::KingGear) { drawKingInventory(); return; }
    if (state == State::KingEvent || state == State::KingScout) { drawKingEvent(); return; }
    const sf::Color heading(205, 177, 248);
    const sf::Color copy(229, 215, 197);
    if (state == State::KingTravel) {
        const bool champion = kingChampion(king.invader);
        drawBackdrop();
        if (const auto* background = g_art.bgPic(static_cast<int>(kingRoomTheme(king.slots[king.room].type)))) {
            sf::Sprite scene(background->tex);
            const auto size = background->tex.getSize();
            const float scale = std::max(WIN_W / static_cast<float>(size.x), WIN_H / static_cast<float>(size.y));
            scene.setScale(scale, scale);
            scene.setPosition((WIN_W - size.x * scale) / 2.f, (WIN_H - size.y * scale) / 2.f);
            scene.setColor(sf::Color(100, 88, 112));
            window.draw(scene);
        }
        const auto standing = std::count_if(king.trails.begin(), king.trails.begin() + king.party,
                                            [](const KingTrail& member) { return member.result == 0; });
        const auto group = kingInParty() ? F("Invading party · {0} heroes", standing)
                                        : F("Invader {0} of {1}", king.invader + 1, king.party);
        drawTitle(champion ? F("Hero Champion: {0}", T(info().name)) : group,
                  68.f, 27, champion ? sf::Color(255, 214, 115) : heading);
        if (kingGroups(king.serial) > 1)
            drawText(window, F("Group {0} of {1}", king.group + 1, kingGroups(king.serial)), 400.f, 104.f, 14, copy, true);
        drawKingGrid(true);
        drawButton(window, kingAction(0), T("Menu"), focused(W_KING_BACK));
        drawButton(window, KING_CONTROL_BUTTON, T(king.command ? "Command" : "Watch"), focused(W_KING_CONTROL));
        drawButton(window, kingAction(3), T("Skip"), focused(W_KING_SKIP));
        drawButton(window, kingAction(4), F("Speed: {0}x", king.speed), focused(W_KING_SPEED));
        return;
    }
    if (state == State::Battle && inBattle()) {
        drawBattleStage();
        drawPanel(window, {18.f, 379.f, 764.f, 127.f});
        const bool champion = kingChampion(king.invader);
        const bool awaitingCommand = kingWaiting();
        const auto battleLabel = champion && awaitingCommand ? F("Hero Champion: {0}", T(info().name))
            : F("Room {0} | Invader {1} of {2}", king.room + 1, king.invader + 1, king.party) +
              (kingGroups(king.serial) > 1 ? " | " + F("Group {0} of {1}", king.group + 1, kingGroups(king.serial)) : std::string());
        if (!awaitingCommand || !kingInParty())
            drawTextFit(window, battleLabel, 400.f, 385.f, 17, 720.f, champion && awaitingCommand ? sf::Color(255, 214, 115) : heading, true);
        if (kingDecreeAvailable() && (king.command || king.decreeArmed))
            drawButton(window, kingAction(2), T(king.decreeArmed ? "Decree ready" : "Arm royal decree"),
                       focused(W_KING_DECREE), !king.decreeArmed, "", 12);
        if (awaitingCommand && kingInParty()) {
            const int fi = partyOrder[partyCursor] - 3;
            drawTextFit(window, F("Command {0} · Choose a hero", foeName(foes()[fi])), 400.f, 386.f, 15, 720.f, heading, true);
            for (int i = 0; i < king.party; ++i) {
                if (king.trails[i].result) continue;
                drawButton(window, partyTargetButton(i), T(CLASSES[king.trails[i].hero.cls].name),
                           focused(W_KING_TARGET + i) || partyCommandTarget == i, true, "", 12);
            }
            if (partyCommandTarget >= 0) {
                const auto [intent, cd] = kingSpecial(fi);
                Enemy preview = foes()[fi]; preview.intent = intent;
                sf::Color color;
                drawButton(window, {514.f, 414.f, 116.f, 34.f}, T("Attack"), focused(W_KING_ATTACK));
                drawButton(window, {638.f, 414.f, 136.f, 34.f}, intent == Intent::Heavy ? T(heavyName(preview)) :
                           intentText(preview, color, true), focused(W_KING_SPECIAL), preview.cd[cd] == 0, "", 12);
            }
        } else if (awaitingCommand) {
            const int fi = actQueue.front();
            drawTextFit(window, F("Command {0}", foeName(foes()[fi])), 400.f, 406.f, 14, 700.f, copy, true);
            if (kingChoosingHeal) {
                for (int i = 0; i < foeCount(); ++i) {
                    if (!foes()[i].alive || foes()[i].hp >= foes()[i].maxHp ||
                        (baseEnemy(foes()[fi].kind) == EnemyKind::Slime && i != fi)) continue;
                    drawButton(window, kingBattleChoice(i), foeName(foes()[i]), focused(W_KING_TARGET + i));
                }
            } else {
                Enemy move = foes()[fi];
                const auto [intent, cooldown] = kingSpecial(fi);
                move.intent = intent;
                sf::Color color;
                bool enabled = move.cd[cooldown] == 0;
                if (intent == Intent::Heal) {
                    enabled = enabled && std::any_of(foes().begin(), foes().end(), [&](const Enemy& target) {
                        return target.alive && target.hp < target.maxHp &&
                               (baseEnemy(move.kind) != EnemyKind::Slime || &target == &foes()[fi]);
                    });
                }
                drawButton(window, kingBattleChoice(0), T("Attack"), focused(W_KING_ATTACK));
                const auto label = intent == Intent::Heavy ? std::string(heavyName(move)) : intentText(move, color, true);
                drawButton(window, kingBattleChoice(1), label, focused(W_KING_SPECIAL), enabled);
            }
        } else if (kingInParty()) {
            drawTextFit(window, F("Round {0}", partyRound + 1), 400.f, 420.f, 16, 710.f, copy, true);
        } else {
            const auto name = champion ? F("Hero Champion: {0}", T(info().name)) : std::string(T(info().name));
            drawTextFit(window, F("{0} | Level {1} | HP {2}/{3}", name, hero.level, hero.hp, hero.maxHp),
                        400.f, 426.f, 15, 720.f, champion ? sf::Color(255, 214, 115) : copy, true);
        }
        drawButton(window, kingAction(0), T(kingChoosingHeal ? "Back" : "Menu"), focused(W_KING_BACK));
        drawButton(window, KING_CONTROL_BUTTON, T(king.command ? "Command" : "Watch"), focused(W_KING_CONTROL));
        drawButton(window, kingAction(3), T("Skip"), focused(W_KING_SKIP));
        drawButton(window, kingAction(4), F("Speed: {0}x", king.speed), focused(W_KING_SPEED));
        return;
    }
    drawBackdrop();
    drawTitle(T(state == State::KingRecruit ? "Recruit defenders" : state == State::KingResults ? "Invasion results" : "Demon King"),
              18.f, 29, heading);
    if (state != State::KingStart)
        drawText(window, F("{0} DP | Defenses won: {1}", king.dp, king.wins), 400.f, 57.f, 15, copy, true);
    if (state != State::KingSetup && state != State::KingDifficulty)
        drawButton(window, kingAction(0), T(state == State::KingResults && king.showVictory ? "Main menu" : state == State::KingRecruit || state == State::KingManage || state == State::KingPerks || state == State::KingRoomMenu || state == State::KingHistory || state == State::KingHelp ? "Back" : "Menu"),
                   focused(W_KING_BACK));
    const float noticeY = state == State::KingRoomMenu ? 77.f : state == State::KingDungeon ? 402.f : 443.f;
    if (kingSaveFailed)
        drawTextFit(window, T("Campaign save unavailable."), 400.f, noticeY, 11, 750.f, sf::Color(255, 140, 140), true);
    else if (!toasts.empty() && toasts.front().title != T("Tip"))   // tips already show in their own box
        drawTextFit(window, toasts.front().text, 400.f, noticeY, 11, 750.f, copy, true);

    if (state == State::KingDifficulty) {
        drawTitle(T("Choose campaign difficulty"), 86.f, 23, heading);
        const int choices = difficultyOpen(ESCALATION_DIFFICULTY, 0) ? 4 : 3;
        for (int i = 0; i < choices; ++i)
            drawButton(window, kingDiffChoice(i), T(i == 3 ? "Infinite Escalation" : DIFFICULTIES[i].name),
                       focused(W_KING_DIFFICULTY + i) || (i == 3 ? kingNewEscalation : (kingNewDifficulty == i && !kingNewEscalation)));
        drawTextFit(window, T(kingNewEscalation ? "Hard rules. Invaders grow stronger with every invasion you win, and it never stops."
                                                : "After invasion 30 you can keep playing: invaders keep growing with every win."),
                    400.f, 392.f, 13, 720.f, copy, true);
        drawButton(window, kingAction(0), T("Back"), focused(W_KING_CANCEL));
        drawButton(window, kingAction(4), T(kingReplacing ? "Replace campaign" : "Start campaign"), focused(W_KING_CONFIRM));
        return;
    }
    if (state == State::KingStart) {
        drawTitle(T("Saved campaigns"), 86.f, 23, heading);
        for (int i = 0; i < KING_SAVE_SLOTS; ++i) {
            const auto& slot = kingSlots[i];
            const auto card = kingSlotCard(i);
            drawCard(window, card, focused(W_KING_SLOT + i), true, slot.used ? heading : sf::Color(110, 88, 132));
            std::string title, line;
            if (!slot.used) {
                title = F("Slot {0}: empty", i + 1);
                line = T("Start a new campaign here.");
            } else if (!slot.readable) {
                title = F("Slot {0}: unreadable save", i + 1);
                line = T("The file is kept as it is. Delete it to free the slot.");
            } else {
                const bool over = slot.lost && slot.rule != static_cast<int>(KingRule::Persistent);
                title = F("Slot {0}: {1}", i + 1, T(over ? "See the results" : "Continue campaign"));
                const std::string where = over ? F("Fell after {0} wins", slot.wins)
                    : slot.invading ? std::string(T("An invasion is under way."))
                    : slot.completed ? F("Won: {0} of {1} invasions. The defense goes on.", std::max(slot.wins, kingGoal()), kingGoal())
                    : F("Next: invasion {0} of {1}", std::min(slot.serial + 1, kingGoal()), kingGoal());
                line = F("{0} · {1} · {2}", T(DIFFICULTIES[slot.difficulty].name), T(KING_RULES[slot.rule]), where);
            }
            drawText(window, title, card.left + 12.f, card.top + 8.f, 16, heading);
            drawTextFit(window, line, card.left + 12.f, card.top + 38.f, 14, card.width - 24.f, copy);
            if (slot.used)
                drawButton(window, kingSlotDelete(i), T(kingDeleteArm == i ? "Sure? Delete" : "Delete"),
                           focused(W_KING_SLOT_DELETE + i), true, "", kingDeleteArm == i ? 11 : 14);
        }
        const int free = kingFreeSlot();
        drawTextFit(window, kingDeleteArm >= 0 ? F("Press Delete again to erase slot {0} for good.", kingDeleteArm + 1)
                            : free >= 0 ? std::string(T("A new campaign never replaces a saved one."))
                                        : std::string(T("All slots are in use. Delete a campaign to start a new one.")),
                    400.f, 384.f, 14, 720.f, kingDeleteArm >= 0 ? sf::Color(255, 160, 130) : copy, true);
        if (free >= 0) drawButton(window, kingAction(4), T("New campaign"), focused(W_KING_NEW_CAMPAIGN));
        return;
    }
    if (state == State::KingHelp) {
        drawTitle(T("Dungeon guide"), 88.f, 25, heading);
        const char* topics[] = {
            "Spend DP to build connected rooms and recruit defenders.",
            "Invaders follow connected rooms from the Entrance to the Throne.",
            "Defenders earn XP and can evolve. Matching families grant room bonuses.",
            "The Vault holds found gear. Each defender can equip one item.",
            "Events offer choices between invasions. Your defeat rule controls losses.",
            "Survive 30 invasions, then face the Final Assault.",
        };
        for (int i = 0; i < 6; ++i)
            drawWrapped(window, T(topics[i]), 88.f, 140.f + i * 47.f, 14, 624.f, 17.f, copy, 2);
        return;
    }
    if (state == State::KingHistory) {
        drawTitle(T("Invasion History"), 89.f, 24, heading);
        if (king.history.empty()) drawText(window, T("No invasions recorded."), 400.f, 170.f, 17, copy, true);
        else {
            const int start = kingHistoryPage * KING_HISTORY_PAGE;
            const int end = std::min(start + KING_HISTORY_PAGE, static_cast<int>(king.history.size()));
            for (int n = start; n < end; ++n) {
                const auto& entry = king.history[n];
                const sf::FloatRect r(49.f, 121.f + (n - start) * 64.f, 702.f, 61.f);
                drawCard(window, r, false);
                drawTextFit(window, F("Invasion {0} | {1} DP | Most damage: room {2}",
                                      entry.serial, entry.earned, entry.worst + 1),
                            r.left + 9.f, r.top + 3.f, 13, r.width - 18.f, heading);
                for (int i = 0; i < entry.count; ++i) {
                    const auto& trail = entry.heroes[i];
                    const auto& m = trail.hero;
                    const char* outcomes[] = {"Not reached", "Defeated", "Fled", "Won"};
                    std::string label = F("{0} | Lv {1} | {2} | {3}", T(CLASSES[m.cls].name), m.level,
                                          T(KING_PERSONALITIES[m.personality]), T(outcomes[trail.result]));
                    if (m.id) label = std::string(kingHeroName(m)) + " / " + label;
                    std::string path;
                    for (int j = 0; j < trail.length; ++j) {
                        if (j) path += "→";
                        path += std::to_string(trail.path[j] + 1);
                    }
                    drawTextFit(window, label, r.left + 9.f, r.top + 19.f + i * 13.f, 11, 418.f, copy);
                    drawTextFit(window, F("Path: {0}", path), r.left + 433.f, r.top + 19.f + i * 13.f, 11, 260.f, heading);
                }
            }
            if (kingHistoryPage > 0) drawButton(window, kingAction(1), T("Newer"), focused(W_KING_HISTORY_PREV));
            if (end < static_cast<int>(king.history.size())) drawButton(window, kingAction(4), T("Older"), focused(W_KING_HISTORY_NEXT));
        }
        return;
    }
    if (state == State::KingSetup) {
        drawTitle(T(kingReplacing ? "Replace saved campaign?" : "Choose a defeat rule"), 86.f, 23, heading);
        const std::string details[] = {
            T("A defeat ends the campaign."),
            F("A defeat ends the campaign. Current starting bonus: +{0} DP.", std::min(100, profile.demonKingBest / 3 * 10)),
            T("Keep the dungeon after defeat. Lose 30% DP and recover defenders."),
        };
        for (int i = 0; i < 3; ++i) {
            const auto r = kingPanelChoice(i);
            drawCard(window, r, focused(W_KING_RULE + i) || i == static_cast<int>(kingNewRule), true, heading);
            drawText(window, T(KING_RULES[i]), r.left + 10.f, r.top + 6.f, 15, heading);
            drawTextFit(window, details[i], r.left + 10.f, r.top + 30.f, 14, r.width - 20.f, copy);
        }
        drawButton(window, kingAction(0), T("Cancel"), focused(W_KING_CANCEL));
        drawButton(window, kingAction(4), T("Next"), focused(W_KING_CONFIRM));
        return;
    }
    if (state == State::KingPerks) {
        drawTitle(F("Demon King level {0} / XP {1}/180", king.level(), std::min(king.xp, 180)), 85.f, 23, heading);
        const int tier = kingPendingPerk();
        if (tier >= 0)
            drawTextFit(window, T("Death attempts one revival per defender per invasion."), 400.f, 411.f, 11, 720.f, copy, true);
        if (tier >= 0)
            drawTextFit(window, T("Death, Blood and Chaos use their highest chosen tier."),
                        400.f, 121.f, 13, 720.f, copy, true);
        for (int i = 0; i < (tier >= 0 ? 6 : 3); ++i) {
            const auto r = tier >= 0 ? kingPerkCard(i) : kingPanelChoice(i);
            if (tier >= 0) {
                drawCard(window, r, focused(W_KING_PERK + i), true, heading);
                drawText(window, T(KING_PATHS[i]), r.left + 10.f, r.top + 6.f, 16, heading);
                drawWrapped(window, T(KING_PERKS[i][tier]), r.left + 10.f, r.top + 30.f, 13, r.width - 20.f, 16.f, copy, 2);
            } else {
                const int choice = king.perks[i];
                drawText(window, F("Level {0}: {1}", 3 * (i + 1), T(choice >= 0 ? KING_PATHS[choice] : "Locked")),
                         r.left, r.top + 12.f, 17, copy);
            }
        }
        return;
    }
    if (state == State::KingManage) {
        drawTitle(T("Defenders"), 89.f, 23, heading);
        if (kingConfirmRemove) {
            drawText(window, T("Remove this defender? Their gear returns to the Vault."), 400.f, 183.f, 18, copy, true);
            const auto& unit = king.roster[kingManagedUnit];
            bool allowed = (!unit.gear.valid() || king.vault.size() < KING_VAULT_LIMIT) &&
                            kingHasCombat(king, kingOpenRooms(), unit.id);
            if (!allowed) drawText(window, T("Make room in the Vault or keep a throne defender."), 400.f, 232.f, 14, heading, true);
            drawButton(window, kingAction(4), T("Confirm"), focused(W_KING_CONFIRM), allowed);
            return;
        }
        for (int i = 0; !kingConfirmEvolution && i < static_cast<int>(king.roster.size()); ++i) {
            const auto& unit = king.roster[i];
            const auto base = KING_RECRUITS[unit.recruit].kind;
            const auto r = kingManageCard(i);
            drawCard(window, r, focused(W_KING_UNIT + i) || i == kingManagedUnit, true, heading);
            window.draw(circ(4.f, KING_FAMILY_COLORS[static_cast<int>(KING_RECRUITS[unit.recruit].family)],
                             {r.left + 10.f, r.top + 17.f}));
            drawTextFit(window, F("#{0} {1} / Lv {2} / XP {3}", unit.id,
                                  T(ENEMIES[static_cast<int>(unit.evolved ? kingEvolution(base) : base)].name), unit.level(), unit.xp),
                        r.left + 21.f, r.top + 9.f, 13, r.width - 29.f, copy);
        }
        if (!king.roster.empty()) {
            const auto& unit = king.roster[kingManagedUnit];
            const auto base = KING_RECRUITS[unit.recruit].kind;
            const auto evo = kingEvolution(base);
            if (!kingConfirmEvolution) {
                drawPanel(window, {24.f, 120.f, 211.f, 314.f});
                RS art;
                art.transform.translate(129.f, 235.f).scale(1.9f, 1.9f);
                drawEnemySprite(window, art, unit.evolved ? evo : base, time, false, 0.f, 0.f, sf::Color::White, MP_NONE, unit.awakened);
                drawTextFit(window, T(ENEMIES[static_cast<int>(unit.evolved ? evo : base)].name),
                            129.f, 254.f, 17, 190.f, heading, true);
                const int attack = ENEMIES[static_cast<int>(base)].atk + (unit.level() - 1) / 2 + (unit.evolved ? 3 : 0) + (unit.awakened ? 2 : 0) + kingGearStat(unit.gear, ST_ATK);
                drawText(window, F("Level {0} | ATK {1}", unit.level(), attack), 38.f, 292.f, 13, copy);
                drawText(window, F("HP {0}/{1}", unit.hp, kingDefenderMax(unit)), 38.f, 318.f, 13, copy);
                drawText(window, unit.level() == 5 ? T("Max level") : F("XP to next level: {0}", 12 - unit.xp % 12),
                         38.f, 343.f, 13, copy);
                drawText(window, unit.room < 0 ? T("Reserve") : F("Room {0}", unit.room + 1), 38.f, 369.f, 13, copy);
                drawTextFit(window, unit.gear.valid() ? T(itemName(unit.gear)) : T("No gear equipped"),
                            38.f, 397.f, 13, 184.f, heading);
                drawButton(window, kingAction(2), T("Gear"), focused(W_KING_GEAR));
                drawButton(window, kingAction(3), T("Remove defender"), focused(W_KING_REMOVE_UNIT), true, "", 12);
            }
            const bool ready = unit.level() == 5 && !unit.evolved && base != evo && king.dp >= kingEvolutionPrice(unit);
            if (kingConfirmEvolution && base != evo && !unit.evolved) {
                auto evolved = unit;
                evolved.evolved = true;
                drawText(window, T(ENEMIES[static_cast<int>(evo)].name), 400.f, 175.f, 24, heading, true);
                drawText(window, F("HP {0} → {1} / ATK +3 / Cost: {2} DP", kingDefenderMax(unit),
                                  kingDefenderMax(evolved), kingEvolutionPrice(unit)), 400.f, 225.f, 17, copy, true);
                drawText(window, T("Evolution requires level 5."), 400.f, 265.f, 15, copy, true);
                drawButton(window, kingAction(4), T("Confirm evolution"), focused(W_KING_CONFIRM), ready, "", 12);
            } else if (!kingConfirmEvolution && !king.dailyDay && unit.evolved && kingAwakenable(evo)) {
                drawTextFit(window, T(kingAwakenedDescription(evo)), 247.f, 416.f, 12, 520.f, heading);
                if (!unit.awakened) {
                    KingDefender awake = unit;
                    awake.awakened = true;
                    drawTextFit(window, F("If awakened: HP {0} > {1} · ATK +2 · 1 per room", kingDefenderMax(unit), kingDefenderMax(awake)),
                                247.f, 398.f, 12, 520.f, copy);
                }
                drawButton(window, kingAction(4), unit.awakened ? T("Awakened") : F("Awaken: {0} DP", kingAwakenCost(kingEvolution(KING_RECRUITS[unit.recruit].kind))),
                           focused(W_KING_AWAKEN_UNIT), kingCanAwakenDefender(kingManagedUnit), "", 12);
            } else if (!kingConfirmEvolution) drawButton(window, kingAction(4), T("Evolution"), focused(W_KING_EVOLVE),
                                                          base != evo && !unit.evolved);
        }
        return;
    }
    const auto drawPartyResults = [&](float y) {
        if (king.grouped) for (int i = 0; i < king.party; ++i) {
            const auto& trail = king.trails[i];
            const char* outcome = trail.result == 1 ? "Defeated" : trail.result == 2 ? "Fled" : "Reached the throne";
            drawTextFit(window, F("{0} · {1}", T(CLASSES[trail.hero.cls].name), T(outcome)),
                        146.f + 254.f * i, y, 14, 230.f, copy, true);
        }
    };
    if (state == State::KingResults && king.showVictory) {
        drawTitle(T("Final Assault defeated"), 106.f, 29, sf::Color(255, 215, 117));
        const auto best = std::max_element(king.roster.begin(), king.roster.end(),
            [](const KingDefender& a, const KingDefender& b) { return a.kills < b.kills; });
        int bestId = king.retiredBestId, bestKills = king.retiredBestKills;
        EnemyKind bestKind = king.retiredBestKind;
        if (best != king.roster.end() && best->kills > bestKills) {
            bestId = best->id;
            bestKills = best->kills;
            const auto base = KING_RECRUITS[best->recruit].kind;
            bestKind = best->evolved ? kingEvolution(base) : base;
        }
        const auto room = std::max_element(king.roomDamage.begin(), king.roomDamage.end());
        const std::string lines[] = {
            F("Invasions won: {0}", king.wins), F("Heroes defeated: {0}", king.totalKilled),
            F("Heroes who fled: {0}", king.totalFled), F("DP earned: {0}", king.totalDP),
            bestKills ? F("Best defender: #{0} {1} ({2} kills)", bestId, T(ENEMIES[static_cast<int>(bestKind)].name), bestKills)
                      : T("Best defender: none"),
            F("Best room: {0} ({1} damage)", room - king.roomDamage.begin() + 1, *room),
            F("Items found: {0}", king.totalItems), F("King level: {0}", king.level()),
        };
        for (int i = 0; i < 8; ++i)
            drawTextFit(window, lines[i], 96.f + (i % 2) * 351.f, 185.f + (i / 2) * 48.f, 16, 334.f, copy);
        drawPartyResults(390.f);
        drawTextFit(window, T("You won the campaign! Keep playing, or go back to the main menu. It stays saved."),
                    400.f, 148.f, 14, 720.f, sf::Color(255, 215, 117), true);
        drawButton(window, kingAction(4), T(!king.loot.empty() ? "Review loot" : "Keep playing"),
                   focused(!king.loot.empty() ? W_KING_LOOT : W_KING_NEXT));
        if (king.loot.empty()) drawButton(window, kingAction(3), T("New campaign"), focused(W_KING_NEW));
        return;
    }
    if (state == State::KingResults) {
        drawPartyResults(293.f);
        drawText(window, T(king.lost ? "The throne has fallen" : "Dungeon defended"), 400.f, 105.f, 26, heading, true);
        int count = 0, shown = 0;
        unsigned visited = king.entered;
        for (const auto& trail : king.trails) visited |= trail.visited;
        for (int room = 0; room < KING_ROOMS; ++room) {
            count += king.kills[room];
            if (!(visited & (1u << room)) && king.kills[room] == 0) continue;
            drawText(window, F("Room {0}: {1} defeated", room + 1, king.kills[room]),
                     48.f + 240.f * (shown % 3), 154.f + 33.f * (shown / 3), 15, copy);
            ++shown;
        }
        drawTextFit(window, F("Kills: {0} DP / Rooms: {1} DP / Defense: {2} DP / Total: {3} DP",
                    count * 30, king.treasureBonus, king.earned - count * 30 - king.treasureBonus - king.bounty - 10 * king.fled, king.earned),
                    400.f, 340.f, 16, 720.f, heading, true);
        drawText(window, F("Retreats: {0} DP | Bounties: {1} DP", 10 * king.fled, king.bounty), 400.f, 366.f, 13, copy, true);
        if (!king.lost && !king.dailyDay)
            drawTextFit(window, F("+1 cursed point · Total: {0}", king.cursedPoints), 400.f, 392.f,
                        14, 720.f, heading, true);
        const bool ended = king.lost && king.rule != KingRule::Persistent;
        if (king.lost && !ended) drawText(window, F("Defeat cost: {0} DP. Defenders are recovering.", king.lostDP),
                                           400.f, 393.f, 15, copy, true);
        if (king.lost) {
            constexpr const char* losses[] = {"Vault and defender gear lost.", "Gear returned to the Vault for your next Roguelite campaign.",
                                               "Vault and defender gear kept."};
            drawTextFit(window, T(losses[static_cast<int>(king.rule)]), 400.f, 416.f, 13, 720.f, copy, true);
        } else if (king.lootTaken) drawText(window, F("Gear captured: {0}", king.lootTaken), 400.f, 416.f, 13, copy, true);
        if (!king.loot.empty())
            drawButton(window, kingAction(4), T("Review loot"), focused(W_KING_LOOT));
        else drawButton(window, kingAction(4), T(ended ? "New campaign" : "Continue"), focused(ended ? W_KING_NEW : W_KING_NEXT));
        return;
    }
    if (state == State::KingRecruit) {
        for (int i = 0; i < static_cast<int>(std::size(KING_RECRUITS)); ++i) {
            const auto& recruit = KING_RECRUITS[i];
            const auto r = kingShopCard(i);
            drawCard(window, r, focused(W_KING_RECRUIT_ITEM + i) || kingSelectedRecruit == i, king.dp >= recruit.price &&
                     king.roster.size() < KING_ROSTER_LIMIT, sf::Color(144, 104, 186));
            RS art;
            art.transform.translate(r.left + 39.f, r.top + 36.f).scale(.9f, .9f);
            drawEnemySprite(window, art, recruit.kind, time);
            drawTextFit(window, T(ENEMIES[static_cast<int>(recruit.kind)].name), r.left + 78.f, r.top + 13.f, 16, 156.f, copy);
            window.draw(circ(4.f, KING_FAMILY_COLORS[static_cast<int>(recruit.family)], {r.left + 81.f, r.top + 49.f}));
            drawTextFit(window, F("{0} / {1} DP", T(KING_FAMILIES[static_cast<int>(recruit.family)]), recruit.price),
                        r.left + 93.f, r.top + 39.f, 12, r.width - 100.f, heading);
        }
        if (kingSelectedRecruit >= 0) {
            const auto& recruit = KING_RECRUITS[kingSelectedRecruit];
            const auto& stats = ENEMIES[static_cast<int>(recruit.kind)];
            drawTextFit(window, T(stats.ability), 400.f, 393.f, 13, 735.f, copy, true);
            std::string weak;
            for (int e = 0; e < ELEM_COUNT; ++e) if (stats.weak & bit(static_cast<Elem>(e))) {
                if (!weak.empty()) weak += ", ";
                weak += T(ELEM_NAMES[e]);
            }
            if (!weak.empty())
                drawTextFit(window, F("Takes more damage from {0}", weak), 400.f, 413.f, 12, 735.f, heading, true);
            const int price = recruit.price;
            KingDefender preview{0, kingSelectedRecruit, -1, 0, 0};
            const bool here = kingCanAssign(kingSelected, preview);
            if (king.roster.size() >= KING_ROSTER_LIMIT)
                drawTextFit(window, F("Roster full: {0}/{1} defenders", static_cast<int>(king.roster.size()), static_cast<int>(KING_ROSTER_LIMIT)),
                            30.f, 433.f, 12, 470.f, copy);
            else if (king.dp < price)
                drawTextFit(window, F("Needs {0} more DP", price - king.dp), 30.f, 433.f, 12, 470.f, copy);
            else
                drawTextFit(window, F("After buying: {0} DP left · {1} · Defenders {2}/{3}", king.dp - price,
                                      here ? F("Goes to room {0}", kingSelected + 1) : std::string(T("Goes to reserve")),
                                      static_cast<int>(king.roster.size()) + 1, static_cast<int>(KING_ROSTER_LIMIT)),
                            30.f, 433.f, 12, 470.f, copy);
            drawButton(window, kingAction(2), F("Buy: {0} DP", price), focused(W_KING_BUY),
                       king.dp >= price && king.roster.size() < KING_ROSTER_LIMIT, "", 13);
        }
        const auto damaged = std::find_if(king.roster.begin(), king.roster.end(),
            [this](const KingDefender& unit) { return unit.hp < kingDefenderMax(unit); });
        drawButton(window, kingAction(4), F("Heal one: {0} DP", KING_HEAL_COST), focused(W_KING_HEAL),
                   damaged != king.roster.end() && king.dp >= KING_HEAL_COST, "", 13);
        if (damaged != king.roster.end())
            drawTextRight(window, F("Next to heal: #{0}, HP {1} > {2}", damaged->id, std::max(0, damaged->hp), kingDefenderMax(*damaged)),
                          775.f, 441.f, 13, copy);
        return;
    }
    if (state == State::KingDungeon) {
        drawKingGrid(false);
        drawButton(window, kingBookButton(), T("Bestiary"), focused(W_KING_BOOK), true, "", 12);
        const bool final = kingFinalNext();
        drawButton(window, {727.f, 27.f, 41.f, 31.f}, T("?"), focused(W_KING_HELP));
        if (king.defense28()) {
            const int guard = kingGuard(king, king.built);
            if (guard >= 0)
                drawTextFit(window, F("Final guard: room {0}", guard + 1), 32.f, 83.f, 11, 237.f, heading);
        }
        drawTextFit(window, king.completed ? F("Invasion {0}", king.serial + 1) :
                    F("Invasion {0} / {1}", std::min(king.serial + 1, kingGoal()), kingGoal()),
                    32.f, 61.f, 14, 238.f, heading);
        const int groups = kingGroups(king.serial + 1);
        drawTextFit(window, (final ? T("Final Assault ahead · World calamity") : F("Threat: {0}", T(KING_THREATS[kingThreat()]))) +
                    (groups > 1 ? " · " + F("{0} hero groups", groups) : std::string()) +
                    (kingScalingPercent() > 0 ? " · " + F("Invaders +{0}%", kingScalingPercent()) : std::string()), 400.f, 327.f, 15, 738.f, heading, true);
        for (int i = 0; i < kingParty(); ++i) {
            const auto m = kingPreview(i);
            std::string label = F("{0} | Lv {1} | {2}", T(CLASSES[m.cls].name), m.level, T(KING_PERSONALITIES[m.personality]));
            if (m.id) label = F("Returning: {0}", kingHeroName(m)) + " / " + label;
            const bool champion = final && i == 2;
            if (champion) label = F("Hero Champion: {0}", label);
            if (i == 0 && kingParty() > 1) {
                label = F("Leader: {0}", label);
            }
            drawTextFit(window, label, 400.f, 348.f + 19.f * i, 13, 738.f,
                        champion ? sf::Color(255, 214, 115) : copy, true);
        }
        const char* actions[] = {"Menu", "Defenders", "King perks", "Recruit", "Start invasion"};
        const int ids[] = {W_KING_BACK, W_KING_MANAGE, W_KING_PERKS, W_KING_SHOP, W_KING_START};
        for (int i = 0; i < 5; ++i) drawButton(window, kingAction(i), T(actions[i]), focused(ids[i]), true, "", 12);
        const bool scouting = king.scoutUntil > king.serial;
        const char* extras[] = {"Invasion History", "Achievements", "Options", "Exit", scouting ? "Spy reports" : "Vault"};
        const int extraIds[] = {W_KING_HISTORY, W_KING_MEDALS, W_KING_OPTIONS, W_KING_EXIT, scouting ? W_KING_SCOUT : W_KING_VAULT};
        if (scouting) drawButton(window, {647.f, 322.f, 127.f, 30.f}, T("Vault"), focused(W_KING_VAULT), true, "", 12);
        for (int i = 0; i < 5; ++i) drawButton(window, kingExtra(i), T(extras[i]), focused(extraIds[i]), true, "", 12);
        return;
    }
    if (state != State::KingRoomMenu) return;
    const bool built = king.built & (1u << kingSelected);
    drawTitle(F("Room {0}", kingSelected + 1), 105.f, 27, heading);
    if (!built) {
        const int cost = 20 + 5 * __builtin_popcount(king.built);
        std::string neighbors;
        for (int i = 0; i < KING_ROOMS; ++i) if ((king.built & (1u << i)) && kingAdjacent(kingSelected, i)) {
            if (!neighbors.empty()) neighbors += ", ";
            neighbors += F("Room {0}", i + 1);
        }
        drawPanel(window, {112.f, 171.f, 576.f, 140.f});
        drawText(window, F("Build a Combat room for {0} DP", cost), 400.f, 195.f, 18, heading, true);
        if (king.defense28()) drawKingEditPreview(king.built | (1u << kingSelected), 282.f);
        drawTextFit(window, neighbors.empty() ? T("Build next to an existing room.") : F("Connects to: {0}", neighbors),
                    400.f, 240.f, 13, 545.f, copy, true);
        drawButton(window, kingAction(4), F("Build: {0} DP", cost), focused(W_KING_BUILD), !neighbors.empty() && king.dp >= cost);
        return;
    }
    const auto bonuses = kingSynergies(kingSelected);
    for (int i = 0; i < 5; ++i) if (bonuses[i]) {
        drawTextFit(window, F("{0}: +{1}% {2}", T(KING_FAMILIES[i]), bonuses[i], T(KING_FAMILY_STATS[i])),
                    400.f, 145.f, 13, 720.f, KING_FAMILY_COLORS[i], true);
        break;
    }
    if (kingSelected == KING_THRONE && !king.dailyDay) {
        drawTextFit(window, F("Cursed points: {0}", king.cursedPoints), 400.f, 170.f, 13, 400.f, heading, true);
        for (int ruler = 0; ruler < KR_COUNT; ++ruler) {
            const auto card = kingRoyalButton(ruler);
            const int tier = king.royal[ruler];
            const auto name = T(ruler == KR_KING ? "Demon King" : "Demon Queen");
            const auto status = tier == 2 ? T("Awakened") : F(tier == 0 ? "Evolve: {0} cursed points" : "Awaken: {0} cursed points", KING_ROYAL_COST[tier]);
            drawTextFit(window, F("{0} · {1}", name, status), card.left + card.width / 2.f,
                        card.top - 19.f, 15, card.width, heading, true);
            drawButton(window, card, T(kingRoyalDescription(ruler, tier)), focused(W_KING_AWAKEN_ROYAL + ruler),
                       tier < 2 && king.cursedPoints >= KING_ROYAL_COST[tier], "", 11);
        }
    }
    if (kingSelected != 0 && kingSelected != KING_THRONE)
        drawButton(window, kingAction(4), F("Remove: +{0} DP", kingRoomUpgradeRefund(kingSelected)), focused(W_KING_REMOVE), true, "", 12);
    if (kingSelected != 0) {
        const auto& slot = king.slots[kingSelected];
        const int cost = kingUpgradeCost(slot.level);
        const auto effect = kingUpgradeEffect(slot.type, cost ? slot.level + 1 : slot.level);
        const auto level = cost ? F("Level {0} to {1} · {2}", slot.level, slot.level + 1, effect)
                                : F("Room level {0} · {1}", slot.level, effect);
        drawTextFit(window, level, 400.f, kingSelected == KING_THRONE && !king.dailyDay ? 151.f : 162.f, 13, 730.f, heading, true);
        if (cost)
            drawButton(window, kingAction(3), F("Upgrade: {0} DP", cost), focused(W_KING_UPGRADE), king.dp >= cost, "", 12);
    }
    if (king.defense28() && kingRoomCapacity(kingSelected) && kingSelected != KING_THRONE) {
        const auto slots = kingWeightSlots(king, king.built, kingSelected);
        drawTextFit(window, F("{0} light / {1} medium / {2} heavy", slots[0], slots[1], slots[2]),
                    400.f, 231.f, 11, 735.f, heading, true);
    }
    if (kingRoomCapacity(kingSelected) > 0) {
        const int used = kingRoomCount(kingSelected), cap = kingRoomCapacity(kingSelected);
        std::string rules = F("Places: {0}/{1} used, {2} free", used, cap, std::max(0, cap - used));
        if (std::any_of(king.roster.begin(), king.roster.end(), [](const KingDefender& unit) { return unit.awakened; }))
            rules += " · " + std::string(T("1 awakened defender per room"));
        rules += " · " + std::string(T("Select to assign or move to reserve"));
        drawTextFit(window, rules, 400.f, 215.f, 13, 740.f, copy, true);
    }
    int visible = 0;
    for (int i = 0; i < static_cast<int>(king.roster.size()); ++i) {
        const auto& unit = king.roster[i];
        if (!kingRoomShows(unit)) continue;
        const auto r = kingUnitCard(visible++);
        const bool ready = unit.hp > 0 && !unit.recovery;
        const bool assigned = unit.room == kingSelected;
        const bool available = ready && kingCanAssign(kingSelected, unit);
        drawCard(window, r, focused(W_KING_UNIT + i), assigned || available, assigned ? heading : sf::Color(110, 88, 132));
        const auto base = KING_RECRUITS[unit.recruit].kind;
        const char* name = ENEMIES[static_cast<int>(unit.evolved ? kingEvolution(base) : base)].name;
        drawTextFit(window, F("#{0} {1} / Lv {2}", unit.id, T(name), unit.level()), r.left + 7.f, r.top + 3.f, 13, 226.f, copy);
        std::string status = unit.room < 0 ? T("Reserve") : F("Room {0}", unit.room + 1);
        status += " | " + (!ready ? std::string(T("Needs healing")) : F("HP {0}/{1}", unit.hp, kingDefenderMax(unit)));
        if (ready && !assigned && !available) {   // say why, not only with a darker card
            const bool awakeClash = unit.awakened && std::any_of(king.roster.begin(), king.roster.end(),
                [&](const KingDefender& other) { return &other != &unit && other.room == kingSelected && other.awakened; });
            status += " | " + std::string(T(awakeClash ? "Room has an awakened one"
                                           : kingRoomCount(kingSelected) >= kingRoomCapacity(kingSelected) ? "Room full"
                                           : "No place for its size"));
        }
        drawTextFit(window, status, r.left + 7.f, r.top + 21.f, 11, 226.f, heading);
    }
    if (!visible && kingRoomCapacity(kingSelected))
        drawTextFit(window, T("This room is empty. Recruit defenders or move one here from reserve."),
                    400.f, 279.f, 14, 735.f, copy, true);
    if (kingSelected != KING_THRONE) {
        for (int i = 0; i < 5; ++i) {
            const auto type = KING_EDIT_TYPES[i];
            const int cost = type == king.slots[kingSelected].type ? 0 : kingRoomPrice(type);
            drawButton(window, kingTypeCard(i), F("{0}: {1} DP", T(KING_ROOM_NAMES[static_cast<int>(type)]), type == king.slots[kingSelected].type ? cost : cost - kingRoomUpgradeRefund(kingSelected)),
                       focused(W_KING_SET_ROOM + i), king.dp + kingRoomUpgradeRefund(kingSelected) >= cost, "", 12);
        }
    }
    if (king.defense28() && kingSelected != 0 && kingSelected != KING_THRONE)
        drawKingEditPreview(king.built & ~(1u << kingSelected), 447.f);
    if (king.slots[kingSelected].type == KingRoom::Trap) {   // the exact change, before paying for it
        const int scale = 100 + 25 * (king.slots[kingSelected].level - 1);
        drawTextFit(window, king.slots[kingSelected].upgraded ? F("Trap hits each hero for {0} damage", 28 * scale / 100)
                                                              : F("Trap upgrade: damage per hero {0} > {1}", 16 * scale / 100, 28 * scale / 100),
                    400.f, 250.f, 14, 735.f, copy, true);
    }
    if (king.slots[kingSelected].type == KingRoom::Trap && !king.slots[kingSelected].upgraded)
        drawButton(window, kingAction(2), F("Upgrade trap: {0} DP", KING_TRAP_UPGRADE), focused(W_KING_TRAP),
                   king.dp >= KING_TRAP_UPGRADE, "", 12);

}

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
    return static_cast<ClassType>((serial - 1 + invader * 5 + CLASS_COUNT) % CLASS_COUNT);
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
        const int cls = roll % CLASS_COUNT;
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
    constexpr const char* names[CLASS_COUNT][3] = {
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

sf::Vector2f Game::partyPosition(int slot) const {
    return {106.f + 99.f * slot, 223.f + 33.f * (slot % 2)};
}

sf::Vector2f Game::heroEffectOrigin() const {
    return kingInParty() && partyScene ? partyPosition(partyActor) : HERO_STAGE_POS;
}

void Game::resetKingParty() {
    partyReady = partyScene = partyEntering = false;
    partyRound = partyCursor = partyOrderSize = partyAction = 0;
    partyDelay = 0.f;
    partyTargets.fill(-1);
    partyCommandTarget = -1;
    partyCheckpoint.clear();
}

void Game::loadKingParty() {
    if (!partyReady) {
        const int leader = king.invader;
        std::array<ClassType, 3> classes{};
        int count = 0;
        for (int i = 0; i < king.party; ++i) {
            auto& member = partyFighters[i];
            member = {};
            if (i < leader || king.trails[i].result) continue;
            king.invader = i;
            setupInvader();
            auto& v = king.invaders[i];
            if (v.hp < 0) {
                v.hp = hero.maxHp; v.mp = hero.maxMp;
                if (!king.defense28()) v.potions = kingStartPotions(i);
            }
            hero.hp = std::clamp(v.hp, 0, hero.maxHp);
            hero.mp = std::clamp(v.mp, 0, hero.maxMp);
            kingRestoreHeroAilments(hero, v);
            kingRestoreHeroWard(hero, v);
            hero.cons[C_POTION] = std::clamp(v.potions, 0, king.potionLimit());
            member.hero = hero;
            classes[count++] = hero.cls;
        }
        king.invader = leader;
        g_art.loadPartyMotion(classes, count);
        partyReady = true;
    }
    partyActor = std::min(king.invader, king.party - 1);
    hero = partyFighters[partyActor].hero;
}

void Game::enterPartyRoom() {
    if (!partyReady) loadKingParty();
    const auto type = king.slots[king.room].type;
    const unsigned bit = 1u << king.room;
    king.entered |= bit;
    int healed = 0;
    for (int i = 0; i < king.party; ++i) {
        auto& trail = king.trails[i];
        auto& h = partyFighters[i].hero;
        auto& v = king.invaders[i];
        if (trail.result) continue;
        const bool firstVisit = !(trail.visited & bit);
        if (!firstVisit) continue;
        trail.visited |= bit;
        if (trail.length < KING_ROOMS) trail.path[trail.length++] = king.room;
        if (type == KingRoom::Trap) {
            const auto& slot = king.slots[king.room];
            const int damage = std::min(h.hp, std::min((slot.upgraded ? 28 : 16) * (100 + 25 * (slot.level - 1)) / 100,
                                                       std::max(0, h.maxHp - 1 - v.trapDamage)));
            h.hp -= damage;
            v.trapDamage += damage;
            king.roomDamage[king.room] = std::min(100000000, king.roomDamage[king.room] + damage);
            if (damage > trail.damage) { trail.damage = damage; trail.worst = king.room; }
            if (h.hp == 0) settlePartyHero(i, 1);
        } else if (type == KingRoom::Regeneration && h.hp > 0) {
            const int heal = std::min(h.maxHp - h.hp, h.maxHp * KING_REGEN_HEAL / 100);
            h.hp += heal;
            healed += heal;
        } else if (type == KingRoom::Curse) {
            std::mt19937 roll(1777u * king.serial + 31u * i + king.room + 7919u * king.group);
            v.curseMask |= 1 << (roll() % 2);
            const int extra = king.slots[king.room].level - 1;
            if (v.curseMask & 1) h.weakTurns = std::max(h.weakTurns, extra);
            if (v.curseMask & 2) h.sunderTurns = std::max(h.sunderTurns, extra);
        }
    }
    if (healed > 0) toast(T("Regeneration"), F("The heroes heal {0} HP.", healed), sf::Color(120, 235, 140));
    if (type != KingRoom::Combat && type != KingRoom::Throne) { nextPartyRoom(); return; }
    if (partyDefenderTarget() < 0) { finishInvasion(true); return; }

    // Reuse the room's defender construction and throne staging.
    king.hp = partyFighters[king.invader].hero.hp;
    king.curseMask = king.curseExtra = 0;
    hero = partyFighters[king.invader].hero;
    partyEntering = true;
    enterKingRoom();
    partyEntering = false;
    if (state != State::Battle) return;
    king.hp = -1;
    for (int i = 0; i < king.party; ++i) {
        if (king.trails[i].result) continue;
        auto& fighter = partyFighters[i];
        fighter.combat = {};
        fighter.damageSource = 0;
        if (fighter.hero.cls == ClassType::Necromancer) fighter.combat.bones = 1;
        fighter.hero.skillCd[0] = fighter.hero.skillCd[1] = 0;
        fighter.hero.firstHit = true;
        fighter.hero.undyingUsed = fighter.hero.layUsed = fighter.hero.nextCrit = false;
        fighter.hero.stats.taken = 0;
    }
    partyScene = true;
    partyRound = partyAction = 0;
    preparePartyRound();
    restorePartyBattle();
    partyDelay = BATTLE_INTRO_TIME;
    saveKing();
}

int Game::partyHeroTarget(int member) const {
    const int personality = king.trails[member].hero.personality;
    int best = -1;
    int bestWeight = std::numeric_limits<int>::min();
    for (int i = 0; i < foeCount(); ++i) {
        const auto& foe = foes()[i];
        if (!foe.alive) continue;
        const int weight = personality == KP_HUNTER ? -foe.hp :
                           personality == KP_BRAVE ? foe.maxHp + 2 * foe.atk :
                           personality == KP_ZEALOT && foe.demonKing ? 1000000 :
                           4 * foe.atk + foe.def + foe.mr + foe.hp / 4;
        if (weight > bestWeight) { bestWeight = weight; best = i; }
    }
    return best;
}

int Game::partyDefenderTarget() const {
    int best = -1;
    for (int i = 0; i < king.party; ++i) {
        if (king.trails[i].result || partyFighters[i].hero.hp <= 0) continue;
        if (best < 0 || partyFighters[i].hero.hp < partyFighters[best].hero.hp) best = i;
    }
    return best;
}

void Game::preparePartyRound() {
    partyOrderSize = partyCursor = 0;
    partyTargets.fill(-1);
    // Heroes and defenders alternate where possible. Slot order breaks ties.
    for (int i = 0; i < 3; ++i) {
        if (i < king.party && !king.trails[i].result) partyOrder[partyOrderSize++] = i;
        if (i < foeCount() && foes()[i].alive) {
            partyOrder[partyOrderSize++] = i + 3;
            partyTargets[i] = partyDefenderTarget();
            if (partyTargets[i] >= 0) {
                auto& fighter = partyFighters[partyTargets[i]];
                std::swap(hero, fighter.hero);
                std::swap(classCombat, fighter.combat);
                chooseIntent(i);
                std::swap(classCombat, fighter.combat);
                std::swap(hero, fighter.hero);
            }
        }
    }
}

void Game::settlePartyHero(int member, int outcome, int killer) {
    auto& trail = king.trails[member];
    if (trail.result) return;
    trail.result = outcome;
    if (outcome == 2) {
        ++king.fled;
        kingRemember(trail);
    } else {
        ++king.kills[king.room];
        const int leader = king.invader;
        king.invader = member;
        hero = partyFighters[member].hero;
        kingDropLoot();
        king.invader = leader;
        if (king.treasureMap && member == king.party - 1) king.bounty += 35;
        if (king.previous >= 0 && king.slots[king.previous].type == KingRoom::Treasure)
            king.treasureBonus += 20 + 5 * (king.slots[king.previous].level - 1);
        const auto memory = std::find_if(king.memory.begin(), king.memory.end(),
                                        [&](const KingMemory& m) { return m.id == trail.hero.id; });
        if (memory != king.memory.end()) { king.bounty += 35; king.memory.erase(memory); }
        if (killer >= 0) kingRecord(static_cast<int>(foes()[killer].kind), 1);
        if (killer >= 0) for (auto& defender : king.roster) if (defender.id == kingBattleIds[killer]) {
            ++defender.kills;
            defender.xp = std::min(48, defender.xp + 6);
            break;
        }
    }
    while (king.invader < king.party && king.trails[king.invader].result) ++king.invader;
}

void Game::checkPartyRetreats() {
    const int current = king.room;
    for (int i = 0; i < king.party; ++i) {
        auto& trail = king.trails[i];
        auto& h = partyFighters[i].hero;
        if (trail.result) continue;
        const unsigned roll = 199u * king.serial + 97u * i + 59u * current + 7919u * king.group;
        const int chance = trail.hero.personality == KP_CAUTIOUS ? 75 :
                           trail.hero.personality == KP_HUNTER || trail.hero.personality == KP_GREEDY ? 30 : 0;
        if (current != KING_THRONE && h.hp * 4 < h.maxHp && (roll ^ (roll >> 5)) % 100 < static_cast<unsigned>(chance))
            settlePartyHero(i, 2);
    }
}

void Game::nextPartyRoom() {
    const int current = king.room;
    checkPartyRetreats();
    if (king.invader >= king.party) { finishInvasion(true); return; }
    const auto& leader = king.trails[king.invader];
    const int next = kingPickRoom(current, leader.visited, leader.hero);
    if (next < 0) { finishInvasion(false); return; }
    king.previous = current;
    king.room = next;
    partyScene = false;
    saveKing();
    advanceKing();
}

void Game::finishPartyRoom() {
    const bool queen = std::any_of(foes().begin(), foes().end(), [](const Enemy& foe) { return foe.demonKing; });
    king.regenUsed |= 1u << king.room;
    for (int i = 0; i < foeCount(); ++i) {
        const auto& foe = foes()[i];
        if (!foe.hp || !foe.alive) kingRecord(static_cast<int>(foe.kind), 2);
        if (foe.demonKing) {
            king.kingHp = std::clamp(foe.hp, 0, kingMaxHp());
            continue;
        }
        for (auto& unit : king.roster) if (unit.id == kingBattleIds[i]) {
            const int oldMax = kingDefenderMax(unit);
            unit.xp = std::min(48, unit.xp + 3);
            const int max = kingDefenderMax(unit);
            unit.hp = std::clamp(foe.hp, 0, oldMax);
            if (unit.hp) unit.hp += max - oldMax;
            if (!unit.hp) unit.recovery = 2;
            break;
        }
    }
    for (int i = 0; i < king.party; ++i) {
        auto& trail = king.trails[i];
        const int damage = static_cast<int>(std::min<long long>(10000, partyFighters[i].hero.stats.taken));
        king.roomDamage[king.room] = std::min(100000000, king.roomDamage[king.room] + damage);
        if (damage > trail.damage) { trail.damage = damage; trail.worst = king.room; }
    }
    saveProfile();
    partyScene = false;
    battleMob = -1;
    clearEffects();
    if (king.invader >= king.party) { finishInvasion(true); return; }
    audio.cue(Sfx::RoomFall, 85.f);
    if (queen) {
        for (int i = 0; i < king.party; ++i) if (!king.trails[i].result) {
            auto& trail = king.trails[i]; trail.result = 3; kingRemember(trail);
        }
        finishInvasion(false);
    } else if (king.room == KING_THRONE) {
        king.rulerStage = 1;
        saveKing();
        advanceKing();
    } else nextPartyRoom();
}

void Game::playPartyTurn(int move) {
    if (!partyScene || partyCursor >= partyOrderSize) return;
    const int turn = partyOrder[partyCursor++];
    rng.seed(static_cast<unsigned>(king.seed) ^ (king.serial * 198491317u + king.room * 7919u +
                                                king.rulerStage * 1093u + 31u * ++partyAction + 104729u * king.group));
    if (turn < 3) {
        if (king.trails[turn].result) return;
        const int target = partyHeroTarget(turn);
        if (target < 0) return;
        partyActor = turn;
        auto& fighter = partyFighters[turn];
        std::swap(hero, fighter.hero);
        std::swap(classCombat, fighter.combat);
        const int rawAtk = hero.atk, rawDef = hero.def;
        if (king.invaders[turn].curseMask & 1) hero.atk = hero.atk * 85 / 100;
        if (king.invaders[turn].curseMask & 2) hero.def = hero.def * 85 / 100;
        targetIdx = target;
        turnCount = partyRound;
        kingAI = true;
        const int worried = king.trails[turn].hero.personality == KP_CAUTIOUS ? 3 : 2;
        if (hero.cons[C_POTION] > 0 && hero.hp * worried < hero.maxHp) {
            useConsumable(C_POTION);   // drinking takes the hero's turn
        } else {
            int choice = 1;
            if (!skillsLocked()) for (int slot : {1, 0}) {
                if (!hero.skillCd[slot] && hero.mp >= skillCost(slot)) { choice = 2 + slot; break; }
            }
            battleAction(choice);
            if (turnCount == partyRound && choice != 1) battleAction(1);
        }
        kingAI = false;
        hero.atk = rawAtk; hero.def = rawDef;
        std::swap(hero, fighter.hero);
        std::swap(classCombat, fighter.combat);
        if (fighter.hero.hp <= 0) settlePartyHero(turn, 1);
    } else {
        const int fi = turn - 3;
        auto& foe = foes()[fi];
        if (!foe.alive) return;
        const int pick = move >= 0 ? partyCommandTarget : partyTargets[fi];
        const int target = pick >= 0 && !king.trails[pick].result ? pick : partyDefenderTarget();
        if (target < 0) return;
        partyActor = target;
        auto& fighter = partyFighters[target];
        std::swap(hero, fighter.hero);
        std::swap(classCombat, fighter.combat);
        const int rawDef = hero.def;
        if (king.invaders[target].curseMask & 2) hero.def = hero.def * 85 / 100;
        if (move == 0) foe.intent = Intent::Attack;
        else if (move > 0) {
            auto [special, cooldown] = kingSpecial(fi);
            foe.intent = foe.cd[cooldown] == 0 ? special : Intent::Attack;
            if (foe.intent == Intent::Heal) {
                foe.healTarget = fi;
                if (baseEnemy(foe.kind) != EnemyKind::Slime)
                    for (int i = 0; i < foeCount(); ++i)
                        if (foes()[i].alive && foes()[i].maxHp - foes()[i].hp > foes()[foe.healTarget].maxHp - foes()[foe.healTarget].hp)
                            foe.healTarget = i;
            }
        }
        const int beforeHp = hero.hp;
        const bool launched = launchEnemyProjectile(fi) > 0.f;
        foeTurn(fi, launched);
        if (hero.hp < beforeHp) fighter.damageSource = fi + 1;
        hero.def = rawDef;
        std::swap(hero, fighter.hero);
        std::swap(classCombat, fighter.combat);
        if (fighter.hero.hp <= 0) settlePartyHero(target, 1, fi);
    }
    checkPartyRetreats();
    partyCommandTarget = -1;
    for (int& target : partyTargets)
        if (target >= 0 && king.trails[target].result) target = partyDefenderTarget();
    result = BattleResult::None;
    partyDelay = .65f;
    saveKing();
}

void Game::tickPartyBattle(float dt) {
    if (!partyScene) return;
    hero = partyFighters[partyActor].hero;
    updateBattle(dt); // animation timers only; the party supplies its own turn queue
    partyDelay = std::max(0.f, partyDelay - dt);
    if (partyDelay > 0.f) return;
    if (allFoesDead() || king.invader >= king.party) { finishPartyRoom(); return; }
    if (partyCursor >= partyOrderSize) {
        rng.seed(static_cast<unsigned>(king.seed) ^ (king.serial * 198491317u + king.room * 7919u + 31u * ++partyAction));
        for (int i = 0; i < foeCount(); ++i) if (foes()[i].alive) {
            if (tickEnemyStatus(i)) onFoeDeath(i, 0.f);
            for (int& cd : foes()[i].cd) if (cd > 0) --cd;
        }
        for (int i = 0; i < king.party; ++i) {
            if (king.trails[i].result) continue;
            partyActor = i;
            auto& fighter = partyFighters[i];
            std::swap(hero, fighter.hero);
            std::swap(classCombat, fighter.combat);
            tickHeroStatus();
            std::swap(hero, fighter.hero);
            std::swap(classCombat, fighter.combat);
            if (fighter.hero.hp <= 0 || partyRound >= KING_TURN_LIMIT)
                settlePartyHero(i, 1, fighter.damageSource ? std::clamp(fighter.damageSource - 1, 0, foeCount() - 1) : -1);
        }
        if (allFoesDead() || king.invader >= king.party) { finishPartyRoom(); return; }
        checkPartyRetreats();
        if (king.invader >= king.party) { finishPartyRoom(); return; }
        ++partyRound;
        preparePartyRound();
        saveKing();
    }
    if (!kingWaiting()) playPartyTurn();
}

template <class Fighter>
auto partyHeroFields(Fighter& fighter) {
    auto& h = fighter.hero;
    auto& c = fighter.combat;
    return std::tie(h.skillCd[0], h.skillCd[1], h.defending, h.undyingUsed, h.layUsed, h.firstHit, h.nextCrit,
                    h.stats.taken, c.crane, c.counterReady, c.bones, c.skeletonTurns, c.strikeRunes, c.guardRunes, c.mirrorPercent, fighter.damageSource);
}

template <class E>
auto partyFoeFields(E& e) {
    return std::tie(e.hp, e.maxHp, e.atk, e.def, e.mr, e.alive, e.turn, e.cd[0], e.cd[1], e.cd[2],
                    e.healTarget, e.shieldTurns, e.phaseTurns, e.poisonTurns, e.poisonDmg, e.burnTurns, e.burnDmg,
                    e.weakTurns, e.stunned, e.frozen, e.phase2, e.stolen, e.graveMarked, e.lastStand, e.follower, e.intent);
}

void Game::writeParty(std::ostream& out) const {
    out << "partyCombat " << king.room << ' ' << king.rulerStage << ' ' << partyRound << ' ' << partyAction
        << ' ' << partyCursor << ' ' << partyOrderSize << ' ' << foeCount() << ' ' << partyCommandTarget;
    for (int n : partyOrder) out << ' ' << n;
    for (int n : partyTargets) out << ' ' << n;
    const auto fields = [&](const auto& values) {
        std::apply([&](const auto&... value) { ((out << ' ' << static_cast<long long>(value)), ...); }, values);
    };
    for (const auto& member : partyFighters) fields(partyHeroFields(member));
    for (const auto& e : foes()) fields(partyFoeFields(e));
    out << '\n';
}

void Game::restorePartyBattle() {
    auto saved = std::move(partyCheckpoint);
    partyCheckpoint.clear();
    const int foeFields = std::tuple_size_v<decltype(partyFoeFields(std::declval<Enemy&>()))>;
    const int heroFields = std::tuple_size_v<decltype(partyHeroFields(std::declval<PartyFighter&>()))>;
    if (saved.size() != 17u + 3 * heroFields + foeCount() * foeFields ||
        saved[0] != king.room || saved[1] != king.rulerStage || saved[6] != foeCount()) return;
    partyRound = std::clamp(saved[2], 0, KING_TURN_LIMIT);
    partyAction = std::clamp(saved[3], 0, 10000);
    partyOrderSize = std::clamp(saved[5], 0, 6);
    partyCursor = std::clamp(saved[4], 0, partyOrderSize);
    partyCommandTarget = std::clamp(saved[7], -1, king.party - 1);
    for (int i = 0; i < partyOrderSize; ++i) {
        if (saved[8 + i] < 0 || (saved[8 + i] < 3 ? saved[8 + i] >= king.party : saved[8 + i] >= 3 + foeCount())) {
            preparePartyRound();
            return;
        }
        partyOrder[i] = saved[8 + i];
    }
    for (int i = 0; i < 3; ++i) partyTargets[i] = std::clamp(saved[14 + i], -1, king.party - 1);
    std::size_t at = 17;
    const auto fields = [&](auto values) {
        const auto read = [&](auto& value) {
            using Field = std::decay_t<decltype(value)>;
            const int max = std::is_same_v<Field, Intent> ? static_cast<int>(Intent::Fly) : 100000;
            value = static_cast<Field>(std::clamp(saved[at++], 0, max));
        };
        std::apply([&](auto&... value) { (read(value), ...); }, values);
    };
    for (auto& member : partyFighters) {
        fields(partyHeroFields(member));
        member.hero.cons[C_POTION] = std::min(member.hero.cons[C_POTION], king.potionLimit());
    }
    for (auto& e : foes()) {
        fields(partyFoeFields(e));
        e.maxHp = std::max(1, e.maxHp);
        e.hp = std::clamp(e.hp, 0, e.maxHp);
        e.healTarget = std::clamp(e.healTarget, 0, foeCount() - 1);
        if (!e.alive) e.death = 1.f;
    }
}

void Game::drawPartyFighters() {
    for (int i = 0; i < king.party; ++i) {
        if (king.trails[i].result) continue;
        const auto& fighter = partyFighters[i].hero;
        const auto base = partyPosition(i);
        const auto pos = i == partyActor ? heroStagePos() : base;
        RS model;
        model.transform.translate(pos).scale(1.9f, 1.9f);
        const bool active = i == partyActor;
        g_heroSkillPose = active && heroPoseSkill;
        drawHeroSprite(window, model, fighter.cls, 0.f, false, time, false, active ? heroPose : Pose::Idle,
                       active ? clamp01(heroPoseT / heroPoseDur) : 0.f, active ? heroSkillIndex : -1);
        g_heroSkillPose = false;
        window.draw(rect({76.f, 5.f}, sf::Color(52, 27, 37), base + sf::Vector2f(0.f, 38.f)));
        const float hp = 76.f * std::clamp(static_cast<float>(fighter.hp) / fighter.maxHp, 0.f, 1.f);
        window.draw(rect({hp, 5.f}, sf::Color(188, 68, 77), base + sf::Vector2f((hp - 76.f) / 2.f, 38.f)));
        drawTextFit(window, T(CLASSES[static_cast<int>(fighter.cls)].name), base.x, base.y + 44.f, 11, 92.f,
                    kingChampion(i) ? sf::Color(255, 215, 117) : sf::Color::White, true);
        int marks = 0;
        for (int fi = 0; fi < foeCount(); ++fi) {
            const bool choosing = kingWaiting() && partyOrder[partyCursor] == fi + 3 && partyCommandTarget >= 0;
            if (!foes()[fi].alive || (choosing ? partyCommandTarget : partyTargets[fi]) != i) continue;
            const float x = base.x - 17.f + 17.f * marks++;
            window.draw(circ(7.f, sf::Color(138, 56, 55), {x, base.y - 58.f}));
            const char labels[] = {static_cast<char>('1' + fi), '\0'};
            drawText(window, labels, x, base.y - 65.f, 10, sf::Color::White, true);
        }
    }
    for (int i = 0; i < partyOrderSize; ++i) {
        const int n = partyOrder[i];
        if (n < 3 ? king.trails[n].result != 0 : !foes()[n - 3].alive) continue;
        const float x = 166.f + i * 41.f;
        const sf::Color color = i == partyCursor ? sf::Color(250, 210, 115) : sf::Color(178, 155, 211);
        window.draw(rect({38.f, 35.f}, sf::Color(24, 15, 31), {x, 35.f}, 0.f, color, 1.f));
        RS icon;
        icon.transform.translate(x, 31.f).scale(.62f, .62f);
        if (n < 3) drawHeroSprite(window, icon, partyFighters[n].hero.cls, 0.f, false, time);
        else {
            icon.transform.scale(-1.f, 1.f);
            drawEnemySprite(window, icon, foes()[n - 3].kind, time);
        }
    }
}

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
    for (int i = 0; i < CLASS_COUNT; ++i) include(ENEMY_KINDS + i, -1, 0, -1);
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
