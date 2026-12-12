// Demon King campaign serialization and compatibility with older saves.
// Included in order by demonking.hpp; not a standalone header.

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
    out << "kingTamerLosses " << king.tamerDefenderLosses << '\n';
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
    saved.tamerDefenderLosses = std::clamp(getInt(kv, "kingTamerLosses", -1), -1, 1000000);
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

