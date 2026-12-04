// Included after the shared drawing, combat, and persistence implementations.
#pragma once

int kingEvolutionPrice(const KingDefender& unit) { return 30 + KING_RECRUITS[unit.recruit].price / 2; }

bool Game::saveKing() {
    std::ostringstream out;
    out << "version 1\ncampaign " << static_cast<int>(king.phase) << ' ' << king.dp << ' ' << king.wins << ' '
        << king.nextId << ' ' << king.serial << ' ' << king.lost << ' ' << king.party << ' '
        << king.invader << ' ' << king.room << ' ' << king.kingHp << ' ' << king.earned << "\nrooms";
    for (const auto& slot : king.slots) out << ' ' << static_cast<int>(slot.type) << ' ' << slot.upgraded;
    out << "\nkills";
    for (int n : king.kills) out << ' ' << n;
    out << "\ninvader " << king.hp << ' ' << king.mp << ' ' << king.poison << ' ' << king.poisonDmg << ' '
        << king.burn << ' ' << king.burnDmg << ' ' << king.weak << ' ' << king.sunder << ' '
        << king.smoke << ' ' << king.barrier << ' ' << king.barrierTurns << ' ' << king.regenUsed << "\nroster";
    for (const auto& unit : king.roster)
        out << ' ' << unit.id << ' ' << unit.recruit << ' ' << unit.room << ' ' << unit.hp << ' ' << unit.recovery;
    out << "\nprogress " << king.command << ' ' << static_cast<int>(king.rule) << ' ' << king.xp << ' '
        << king.threatPenalty << ' ' << king.waveThreat << ' ' << king.waveLevel << ' ' << king.curseMask << ' '
        << king.trapDamage << ' ' << king.potions << ' ' << king.treasureBonus << ' ' << king.lostDP;
    for (int choice : king.perks) out << ' ' << choice;
    if (king.grouped) {
        out << "\npartyProgress";
        for (const auto& v : king.invaders) out << ' ' << v.hp << ' ' << v.mp << ' ' << v.poison << ' ' << v.poisonDmg
            << ' ' << v.burn << ' ' << v.burnDmg << ' ' << v.weak << ' ' << v.sunder << ' ' << v.smoke
            << ' ' << v.barrier << ' ' << v.barrierTurns << ' ' << v.curseMask << ' ' << v.trapDamage << ' ' << v.potions;
    }
    out << "\ndefenderProgress";
    for (const auto& unit : king.roster) out << ' ' << unit.id << ' ' << unit.xp << ' ' << unit.evolved;
    out << '\n';
    kingSaveFailed = !writeFile(KING_FILE, out.str());
    return !kingSaveFailed;
}

bool Game::loadKing() {
    const auto kv = readKeyValues(KING_FILE);
    const auto meta = getInts(kv, "campaign");
    const auto rooms = getInts(kv, "rooms");
    const auto kills = getInts(kv, "kills");
    const auto units = getInts(kv, "roster");
    const auto status = getInts(kv, "invader");
    if (getInt(kv, "version", 0) != 1 || meta.size() != 11 || rooms.size() != 2 * KING_ROOMS ||
        kills.size() != KING_ROOMS || status.size() != 12 || units.size() % 5 || units.size() / 5 > KING_ROSTER_LIMIT) return false;
    KingCampaign saved;
    saved.phase = static_cast<KingPhase>(std::clamp(meta[0], 0, 2));
    saved.dp = std::clamp(meta[1], 0, 100000000);
    saved.wins = std::clamp(meta[2], 0, 100000);
    saved.nextId = std::clamp(meta[3], 1, 1000000);
    saved.serial = std::clamp(meta[4], 0, 100000);
    saved.lost = meta[5] != 0;
    saved.party = std::clamp(meta[6], 1, 3);
    saved.invader = std::clamp(meta[7], 0, saved.party);
    saved.room = std::clamp(meta[8], 0, KING_ROOMS - 1);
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
        saved.potions = std::clamp(progress[8], 0, 3);
        saved.treasureBonus = std::clamp(progress[9], 0, 500);
        saved.lostDP = std::clamp(progress[10], 0, 100000000);
        for (int i = 0; i < 3; ++i)
            if (saved.level() >= (i + 1) * 3) saved.perks[i] = std::clamp(progress[11 + i], -1, 2);
    } else if (saved.phase == KingPhase::Invasion) {
        saved.waveLevel = 1 + std::min(saved.wins, 40);
    }
    saved.kingHp = std::clamp(meta[9], 0, 300);
    saved.earned = std::clamp(meta[10], 0, 1000);
    for (int i = 0; i < KING_ROOMS; ++i) {
        if (i < KING_ROOMS - 1) saved.slots[i].type = static_cast<KingRoom>(rooms[2 * i] == 3 ? 0 : std::clamp(rooms[2 * i], 0, 5));
        saved.slots[i].upgraded = saved.slots[i].type == KingRoom::Trap && rooms[2 * i + 1] != 0;
        saved.kills[i] = std::clamp(kills[i], 0, saved.party);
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
                             value(8),value(9),value(10),value(11),value(12),value(13)};
    }
    const auto unitProgress = getInts(kv, "defenderProgress");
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
        unit.hp = std::clamp(unit.hp, 0, kingDefenderMax(unit));
        if (unit.recovery) unit.hp = 0;
        if (!unit.hp && !unit.recovery) unit.recovery = 1;
        if (unit.room >= 0) {
            const auto type = saved.slots[unit.room].type;
            const int capacity = type == KingRoom::Combat ? 3 : type == KingRoom::Throne ? 2 : 0;
            if (++occupancy[unit.room] > capacity) return false;
        }
        saved.roster.push_back(unit);
    }
    king = std::move(saved);
    kingSaveFailed = false;
    return true;
}

int Game::kingDefenderMax(const KingDefender& unit) const {
    const int base = ENEMIES[static_cast<int>(KING_RECRUITS[unit.recruit].kind)].hp;
    return base + base * (unit.level() - 1) / 20 + (unit.evolved ? std::max(4, base / 6) : 0);
}

void Game::openKing() {
    kingActive = true;
    kingPreviousDifficulty = difficulty;
    difficulty = 1;
    kingFast = false;
    kingUnreadable = false;
    kingSelected = 0;
    runActive = false;
    focusId = -1;
    log.clear();
    clearEffects();
    if (!loadKing()) {
        if (fileExists(KING_FILE)) {
            // Leave an unreadable file in place until the player explicitly starts a campaign.
            king = KingCampaign{};
            king.phase = KingPhase::Results;
            king.lost = true;
            kingSaveFailed = kingUnreadable = true;
            state = State::KingResults;
        } else { kingNewRule = KingRule::Roguelike; kingReplacing = false; state = State::KingSetup; }
    } else if (king.phase == KingPhase::Invasion) {
        advanceKing();
    } else {
        state = king.phase == KingPhase::Results ? State::KingResults : State::KingDungeon;
        if (king.lost && king.wins > profile.demonKingBest) {
            profile.demonKingBest = king.wins;
            saveProfile();
        }
    }
}

void Game::newKing() {
    kingUnreadable = false;
    king = KingCampaign{};
    king.rule = kingNewRule;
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
    return static_cast<int>(std::count_if(king.roster.begin(), king.roster.end(), [room](const KingDefender& u) { return u.room == room; }));
}

int Game::kingRoomCapacity(int room) const {
    const auto type = king.slots[room].type;
    return type == KingRoom::Combat ? 3 : type == KingRoom::Throne ? 2 : 0;
}

bool Game::kingRecruit(int recruit) {
    if (king.phase != KingPhase::Planning || recruit < 0 || recruit >= static_cast<int>(std::size(KING_RECRUITS)) ||
        king.roster.size() >= KING_ROSTER_LIMIT || king.dp < KING_RECRUITS[recruit].price) return false;
    KingCampaign before = king;
    const int room = kingRoomCount(kingSelected) < kingRoomCapacity(kingSelected) ? kingSelected : -1;
    KingDefender unit{king.nextId++, recruit, room, 0, 0};
    unit.hp = kingDefenderMax(unit);
    king.dp -= KING_RECRUITS[recruit].price;
    king.roster.push_back(unit);
    return kingCommit(std::move(before));
}

void Game::startInvasion() {
    if (king.phase != KingPhase::Planning) return;
    if (std::none_of(king.slots.begin(), king.slots.end(), [](const KingSlot& slot) { return slot.type == KingRoom::Combat; }) &&
        std::none_of(king.roster.begin(), king.roster.end(), [](const KingDefender& unit) {
            return unit.room == KING_ROOMS - 1 && unit.hp > 0 && unit.recovery == 0;
        })) {
        audio.play(Sfx::Error);
        toast(T("Demon King"), T("Add a Combat room or assign a throne defender."), sf::Color(215, 150, 255));
        return;
    }
    KingCampaign before = king;
    king.phase = KingPhase::Invasion;
    ++king.serial;
    king.waveThreat = kingThreat();
    king.waveLevel = kingLevelFor(king.waveThreat);
    king.party = kingParty();
    king.grouped = true;
    king.invaders = {};
    king.curseMask = king.trapDamage = king.treasureBonus = king.lostDP = 0;
    king.invader = king.room = king.earned = 0;
    king.hp = -1;
    king.kingHp = kingMaxHp();
    king.regenUsed = 0;
    std::fill(std::begin(king.kills), std::end(king.kills), 0);
    if (kingCommit(std::move(before))) advanceKing();
}

void Game::setupInvader() {
    hero = Hero{};
    hero.cls = kingClass(king.serial, king.invader);
    const int cls = static_cast<int>(hero.cls);
    hero.level = king.waveLevel;
    if (king.waveThreat >= 1) {
        const auto prior = rng;
        rng.seed(341u * static_cast<unsigned>(king.serial) + static_cast<unsigned>(king.invader));
        const int rarity = king.waveThreat >= 4 ? R_EPIC : king.waveThreat >= 2 ? R_RARE : R_COMMON;
        hero.equip[SLOT_WEAPON] = genItem(SLOT_WEAPON, rarity, hero.level, hero.cls);
        if (king.waveThreat >= 2) hero.equip[SLOT_ARMOR] = genItem(SLOT_ARMOR, rarity, hero.level, hero.cls);
        if (king.waveThreat >= 3) hero.equip[SLOT_RING] = genItem(SLOT_RING, rarity, hero.level, hero.cls);
        rng = prior;
    }
    for (int i = 0; i < ATTR_COUNT; ++i) hero.attr[i] = CLASSES[cls].attrs[i] + (hero.level - 1) / 2;
    deriveStats(hero);
}

void Game::advanceKing() {
    if (king.phase != KingPhase::Invasion) return;
    if (king.invader >= king.party) { finishInvasion(true); return; }
    setupInvader();
    g_art.loadHeroMotion(hero.cls);
    state = State::KingTravel;
    focusId = -1;
    kingTravel = 0.75f;
}

void Game::enterKingRoom() {
    if (king.hp < 0) {
        king.hp = hero.maxHp;
        king.mp = hero.maxMp;
        king.poison = king.poisonDmg = king.burn = king.burnDmg = king.weak = king.sunder = 0;
        king.smoke = king.barrier = king.barrierTurns = 0;
        king.curseMask = king.trapDamage = 0;
        king.potions = king.waveThreat >= 3 ? 2 : king.waveThreat >= 1 ? 1 : 0;
    }
    const auto roomType = king.slots[king.room].type;
    if (roomType == KingRoom::Trap) {
        const int damage = std::min(king.slots[king.room].upgraded ? 28 : 16,
                                    std::max(0, hero.maxHp - 1 - king.trapDamage));
        king.trapDamage += damage;
        king.hp = std::max(0, king.hp - damage);
        stepKingParty(king.hp == 0);
        return;
    }
    if (roomType == KingRoom::Curse) {
        std::mt19937 curseRoll(1777u * king.serial + 31u * king.invader + king.room);
        king.curseMask |= 1 << (curseRoll() % 2);
    }
    if (roomType == KingRoom::Regeneration || roomType == KingRoom::Curse || roomType == KingRoom::Treasure) {
        stepKingParty(false);
        return;
    }

    hero.hp = std::min(hero.maxHp, king.hp);
    if (king.curseMask & 1) hero.atk = hero.atk * 85 / 100;
    if (king.curseMask & 2) hero.def = hero.def * 85 / 100;
    hero.cons[C_POTION] = king.potions;
    kingReleased = kingChoosingHeal = false;
    kingKiller = -1;
    hero.poisonTurns = king.poison; hero.poisonDmg = king.poisonDmg;
    hero.burnTurns = king.burn; hero.burnDmg = king.burnDmg;
    hero.weakTurns = king.weak; hero.sunderTurns = king.sunder;
    theme = king.room == KING_ROOMS - 1 ? Theme::Throne : Theme::Crypt;
    nodeType = NodeType::Fight;
    depth = 0;
    rng.seed(56113u * static_cast<unsigned>(king.serial) + 11297u * static_cast<unsigned>(king.invader) + static_cast<unsigned>(king.room));
    mobs.clear();
    mobs.emplace_back();
    kingBattleIds.fill(0);
    auto& squad = mobs.front().squad;
    const bool regen = king.room > 0 && king.slots[king.room - 1].type == KingRoom::Regeneration &&
                       !(king.regenUsed & (1u << king.room));
    const bool treasure = king.room > 0 && king.slots[king.room - 1].type == KingRoom::Treasure &&
                          !(king.regenUsed & (1u << king.room));
    const int dominion = roomType == KingRoom::Throne ? kingPerkStrength(2) : 0;
    if (roomType == KingRoom::Throne) {
        Enemy monarch = makeEnemy(EnemyKind::Queen, false, ELITE_NONE);
        monarch.demonKing = true;
        monarch.atk = DEMON_KING_STATS.atk + king.level() - 1 + kingPerkStrength(0); monarch.def = DEMON_KING_STATS.def; monarch.mr = DEMON_KING_STATS.mr;
        monarch.maxHp = kingMaxHp() * (regen ? 120 : 100) / 100;
        monarch.hp = std::min(monarch.maxHp, king.kingHp + monarch.maxHp - kingMaxHp() +
                              (treasure ? kingMaxHp() * 30 / 100 : 0));
        monarch.alive = king.kingHp > 0;
        squad.push_back(monarch);
    }
    for (const auto& unit : king.roster) {
        if (unit.room != king.room || unit.hp <= 0 || unit.recovery != 0) continue;
        const EnemyKind base = KING_RECRUITS[unit.recruit].kind;
        Enemy defender = makeEnemy(unit.evolved ? kingEvolution(base) : base, false, ELITE_NONE);
        const auto& stats = ENEMIES[static_cast<int>(base)];
        defender.atk = stats.atk + (unit.level() - 1) / 2 + (unit.evolved ? 3 : 0);
        defender.def = stats.def; defender.mr = stats.mr;
        const int maxHp = kingDefenderMax(unit);
        defender.maxHp = maxHp * (100 + dominion + (regen ? 20 : 0)) / 100;
        defender.hp = std::min(defender.maxHp, unit.hp + defender.maxHp - maxHp + (treasure ? maxHp * 30 / 100 : 0));
        kingBattleIds[squad.size()] = unit.id;
        squad.push_back(defender);
    }
    if (squad.empty()) {
        stepKingParty(false);
        return;
    }
    startBattle(0);
    hero.mp = std::min(hero.maxMp, king.mp);
    hero.smokeTurns = king.smoke; hero.barrier = king.barrier; hero.barrierTurns = king.barrierTurns;
}

void Game::finishKingBattle() {
    const bool stopped = result == BattleResult::Lost;
    const auto room = king.slots[king.room].type;
    king.regenUsed |= 1u << king.room;
    for (int i = 0; i < foeCount(); ++i) {
        const Enemy& foe = foes()[i];
        if (foe.demonKing) king.kingHp = std::min(kingMaxHp(), std::max(0, foe.hp));
        else {
            auto unit = std::find_if(king.roster.begin(), king.roster.end(), [&](const KingDefender& u) { return u.id == kingBattleIds[i]; });
            if (unit == king.roster.end()) continue;
            unit->hp = std::min(kingDefenderMax(*unit), std::max(0, foe.hp));
            const int previousMax = kingDefenderMax(*unit);
            unit->xp = std::min(48, unit->xp + 3 + (stopped && i == kingKiller ? 6 : 0));
            if (!unit->hp) unit->recovery = 2;
            else unit->hp += kingDefenderMax(*unit) - previousMax;
        }
    }
    battleMob = -1;
    clearEffects();
    if (room == KingRoom::Throne && king.kingHp == 0) {
        finishInvasion(false);
        return;
    }
    if (!stopped) {
        king.hp = hero.hp; king.mp = hero.mp;
        king.poison = hero.poisonTurns; king.poisonDmg = hero.poisonDmg;
        king.burn = hero.burnTurns; king.burnDmg = hero.burnDmg;
        king.weak = hero.weakTurns; king.sunder = hero.sunderTurns;
        king.potions = hero.cons[C_POTION];
        king.smoke = hero.smokeTurns; king.barrier = hero.barrier; king.barrierTurns = hero.barrierTurns;
    }
    stepKingParty(stopped);
}

void Game::stepKingParty(bool defeated) {
    if (defeated) {
        ++king.kills[king.room];
        if (king.room > 0 && king.slots[king.room - 1].type == KingRoom::Treasure) king.treasureBonus += 20;
    }
    if (!king.grouped) {
        if (defeated) { ++king.invader; king.room = 0; king.hp = -1; }
        else ++king.room;
    } else {
        king.invaders[king.invader] = {defeated ? 0 : king.hp, king.mp, king.poison, king.poisonDmg,
                                      king.burn, king.burnDmg, king.weak, king.sunder, king.smoke,
                                      king.barrier, king.barrierTurns, king.curseMask, king.trapDamage, king.potions};
        int next = king.invader + 1;
        while (next < king.party && king.invaders[next].hp == 0) ++next;
        if (next == king.party) {
            next = 0;
            while (next < king.party && king.invaders[next].hp == 0) ++next;
            if (next < king.party) ++king.room;
        }
        king.invader = next;
        if (next < king.party) {
            const auto& v = king.invaders[next];
            king.hp = v.hp; king.mp = v.mp;
            king.poison = v.poison; king.poisonDmg = v.poisonDmg; king.burn = v.burn; king.burnDmg = v.burnDmg;
            king.weak = v.weak; king.sunder = v.sunder; king.smoke = v.smoke; king.barrier = v.barrier;
            king.barrierTurns = v.barrierTurns; king.curseMask = v.curseMask; king.trapDamage = v.trapDamage;
            king.potions = v.potions;
        }
    }
    saveKing();
    advanceKing();
}

int Game::kingReward() const {
    int kills = 0;
    for (int n : king.kills) kills += n;
    const int threat = std::max(0, king.waveThreat);
    return kills * 30 + king.treasureBonus + (king.lost ? 0 : 55 + king.party * 15 + threat * 18);
}

void Game::finishInvasion(bool won) {
    if (king.phase != KingPhase::Invasion) return;
    king.phase = KingPhase::Results;
    king.lost = !won;
    if (won) { ++king.wins; king.xp = std::min(180, king.xp + 15 + std::max(0, king.waveThreat) * 3); }
    king.earned = kingReward();
    king.dp += king.earned;
    for (auto& unit : king.roster) {
        if (unit.recovery == 1) unit.hp = kingDefenderMax(unit);
        if (unit.recovery > 0) --unit.recovery;
    }
    if (!won && king.rule == KingRule::Persistent) {
        king.lostDP = king.dp * 3 / 10;
        king.dp -= king.lostDP;
        if (king.dp < 30) king.dp = 30;
        const int threat = kingThreat();
        if (threat > 0) king.threatPenalty = std::max(king.threatPenalty, king.wins - KING_THRESHOLDS[threat] + 1);
        for (auto& unit : king.roster) { unit.hp = 0; unit.recovery = 1; }
    }
    const bool saved = saveKing();
    if (saved && king.lost && king.wins > profile.demonKingBest) {
        profile.demonKingBest = king.wins;
        saveProfile();
    }
    state = State::KingResults;
    battleMob = -1;
    focusId = -1;
    audio.playTrack(Track::Calm);
}

void Game::updateKing(float dt) {
    dt *= kingFast ? 3.f : 1.f;
    if (state == State::KingTravel) {
        kingTravel -= dt;
        if (kingTravel <= 0.f) enterKingRoom();
        return;
    }
    updateBattle(dt);
    if (state != State::Battle || result != BattleResult::None) return;
    if (king.room == KING_ROOMS - 1 && !foes().front().alive) {
        finishKingBattle();
        return;
    }
    if (busy()) return;
    if (turnCount >= 100) {
        addLog(T("The invader runs out of time."));
        loseBattle();
        return;
    }
    if (king.waveThreat >= 1 && hero.cons[C_POTION] > 0 && hero.hp * 2 < hero.maxHp) {
        kingAI = true;
        battleAction(5);
        battleAction(1);
        kingAI = false;
        return;
    }
    int choice = 1;
    if (!skillsLocked()) {
        for (int slot : {1, 0}) {
            if (hero.skillCd[slot] || hero.mp < info().skills[slot].cost) continue;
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

sf::FloatRect kingRoomCard(int i) { return {24.f + 152.f * i, 89.f, 144.f, 83.f}; }
sf::FloatRect kingUnitCard(int i) { return {25.f + 252.f * (i % 3), 242.f + 40.f * (i / 3), 244.f, 37.f}; }
constexpr KingRoom KING_EDIT_TYPES[] = {KingRoom::Combat, KingRoom::Trap, KingRoom::Regeneration, KingRoom::Curse, KingRoom::Treasure};
sf::FloatRect kingTypeCard(int i) { return {24.f + 152.f * i, 181.f, 144.f, 28.f}; }
sf::FloatRect kingPanelChoice(int i) { return {92.f, 126.f + 82.f * i, 616.f, 55.f}; }
sf::FloatRect kingBattleChoice(int i) { return {110.f + 199.f * i, 428.f, 188.f, 32.f}; }
const sf::FloatRect KING_CONTROL_BUTTON{177.f, 465.f, 144.f, 34.f};
const sf::FloatRect KING_MANAGE_BUTTON{174.f, 465.f, 144.f, 34.f};
const sf::FloatRect KING_PERKS_BUTTON{328.f, 465.f, 144.f, 34.f};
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
            addWidget(kingAction(0), W_KING_BACK);
            addWidget(KING_CONTROL_BUTTON, W_KING_CONTROL);
            if (kingWaiting()) {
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
        case State::KingSetup:
            for (int i = 0; i < 3; ++i) addWidget(kingPanelChoice(i), W_KING_RULE + i);
            addWidget(kingAction(0), W_KING_CANCEL);
            addWidget(kingAction(4), W_KING_CONFIRM);
            break;
        case State::KingManage:
            if (!kingConfirmEvolution) {
                for (int i = 0; i < static_cast<int>(king.roster.size()); ++i) addWidget(kingUnitCard(i), W_KING_UNIT + i);
                addWidget(kingAction(4), W_KING_EVOLVE);
            } else addWidget(kingAction(4), W_KING_CONFIRM);
            addWidget(kingAction(0), W_KING_BACK);
            break;
        case State::KingPerks:
            if (kingPendingPerk() >= 0)
                for (int i = 0; i < 3; ++i) addWidget(kingPanelChoice(i), W_KING_PERK + i);
            addWidget(kingAction(0), W_KING_BACK);
            break;
        case State::KingDungeon:
            for (int i = 0; i < KING_ROOMS; ++i) addWidget(kingRoomCard(i), W_KING_ROOM + i);
            for (int i = 0; i < static_cast<int>(king.roster.size()); ++i) addWidget(kingUnitCard(i), W_KING_UNIT + i);
            if (kingSelected != KING_ROOMS - 1) {
                for (int i = 0; i < 5; ++i) addWidget(kingTypeCard(i), W_KING_SET_ROOM + i);
            }
            if (king.slots[kingSelected].type == KingRoom::Trap && !king.slots[kingSelected].upgraded)
                addWidget(kingAction(2), W_KING_TRAP);
            addWidget(kingAction(0), W_KING_BACK);
            addWidget(kingAction(3), W_KING_SHOP);
            addWidget(KING_MANAGE_BUTTON, W_KING_MANAGE);
            if (king.slots[kingSelected].type != KingRoom::Trap || king.slots[kingSelected].upgraded)
                addWidget(KING_PERKS_BUTTON, W_KING_PERKS);
            addWidget(kingAction(4), W_KING_START);
            break;
        case State::KingRecruit:
            for (int i = 0; i < static_cast<int>(std::size(KING_RECRUITS)); ++i)
                addWidget(kingShopCard(i), W_KING_RECRUIT_ITEM + i);
            addWidget(kingAction(0), W_KING_BACK);
            addWidget(kingAction(4), W_KING_HEAL);
            if (kingSelectedRecruit >= 0) addWidget(kingAction(2), W_KING_BUY);
            break;
        case State::KingResults:
            addWidget(kingAction(0), W_KING_BACK);
            addWidget(kingAction(4), king.lost && king.rule != KingRule::Persistent ? W_KING_NEW : W_KING_NEXT);
            break;
        default: break;
    }
}

void Game::kingActivate(int id) {
    if (id == W_KING_BACK) {
        if (state == State::KingSetup) { kingActivate(W_KING_CANCEL); return; }
        if (state == State::Battle && kingChoosingHeal) { kingChoosingHeal = false; return; }
        if (state == State::KingManage && kingConfirmEvolution) { kingConfirmEvolution = false; return; }
        if (state == State::KingRecruit || state == State::KingManage || state == State::KingPerks) state = State::KingDungeon;
        else {
            if (kingSaveFailed && !kingUnreadable && !saveKing()) return;
            kingActive = false;
            difficulty = kingPreviousDifficulty;
            state = State::Menu;
            battleMob = -1;
            clearEffects();
            audio.playTrack(Track::Menu);
        }
        focusId = -1;
        return;
    }
    if (state == State::Battle || state == State::KingTravel) {
        if (id == W_KING_SPEED) kingFast = !kingFast;
        if (id == W_KING_CONTROL) {
            KingCampaign before = king;
            king.command = !king.command;
            kingChoosingHeal = false;
            kingCommit(std::move(before));
        }
        if (id == W_KING_ATTACK) kingCommand(false);
        if (id == W_KING_SPECIAL) kingCommand(true);
        if (id >= W_KING_TARGET && id < W_KING_TARGET + 3 && kingChoosingHeal)
            kingCommand(true, id - W_KING_TARGET);
        return;
    }
    if (state == State::KingSetup) {
        if (id >= W_KING_RULE && id < W_KING_RULE + 3) kingNewRule = static_cast<KingRule>(id - W_KING_RULE);
        if (id == W_KING_CONFIRM) newKing();
        if (id == W_KING_CANCEL) {
            if (kingReplacing) state = State::KingResults;
            else { state = State::Menu; kingActive = false; difficulty = kingPreviousDifficulty; }
            focusId = -1;
        }
        return;
    }
    if (state == State::KingResults) {
        if (id == W_KING_NEW && king.lost) {
            kingNewRule = king.rule;
            kingReplacing = true;
            state = State::KingSetup;
            focusId = -1;
        } else if (id == W_KING_NEXT && (!king.lost || king.rule == KingRule::Persistent)) {
            KingCampaign before = king;
            king.phase = KingPhase::Planning;
            king.lost = false;
            if (kingCommit(std::move(before))) { state = State::KingDungeon; focusId = -1; }
        }
        return;
    }
    if (king.phase != KingPhase::Planning) return;
    if (state == State::KingManage) {
        if (!kingConfirmEvolution && id >= W_KING_UNIT && id < W_KING_UNIT + static_cast<int>(king.roster.size()))
            kingManagedUnit = id - W_KING_UNIT;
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
        if (tier >= 0 && id >= W_KING_PERK && id < W_KING_PERK + 3) {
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
            damaged->hp = kingDefenderMax(*damaged);
            damaged->recovery = 0;
            kingCommit(std::move(before));
        }
        return;
    }
    if (state != State::KingDungeon) return;
    if (id >= W_KING_ROOM && id < W_KING_ROOM + KING_ROOMS) { kingSelected = id - W_KING_ROOM; return; }
    if (id == W_KING_SHOP) { state = State::KingRecruit; kingSelectedRecruit = -1; focusId = -1; return; }
    if (id == W_KING_MANAGE) { state = State::KingManage; kingManagedUnit = 0; kingConfirmEvolution = false; focusId = -1; return; }
    if (id == W_KING_PERKS) { state = State::KingPerks; focusId = -1; return; }
    if (id == W_KING_START) { startInvasion(); return; }

    KingCampaign before = king;
    auto& room = king.slots[kingSelected];
    if (id >= W_KING_SET_ROOM && id < W_KING_SET_ROOM + 5 && kingSelected < KING_ROOMS - 1) {
        const auto next = KING_EDIT_TYPES[id - W_KING_SET_ROOM];
        if (next == room.type) return;
        const int cost = kingRoomPrice(next);
        if (king.dp < cost) { audio.play(Sfx::Error); return; }
        king.dp -= cost;
        room = {next, false};
        for (auto& unit : king.roster) if (unit.room == kingSelected) unit.room = -1;
    } else if (id == W_KING_TRAP && room.type == KingRoom::Trap && !room.upgraded && king.dp >= KING_TRAP_UPGRADE) {
        king.dp -= KING_TRAP_UPGRADE;
        room.upgraded = true;
    } else if (id >= W_KING_UNIT && id < W_KING_UNIT + static_cast<int>(king.roster.size())) {
        auto& unit = king.roster[id - W_KING_UNIT];
        if (unit.room == kingSelected) unit.room = -1;
        else if (kingRoomCount(kingSelected) < kingRoomCapacity(kingSelected)) unit.room = kingSelected;
        else { audio.play(Sfx::Error); return; }
    } else { audio.play(Sfx::Error); return; }
    kingCommit(std::move(before));
}

void Game::drawKing() {
    const sf::Color heading(205, 177, 248);
    const sf::Color copy(229, 215, 197);
    if (state == State::KingTravel) {
        drawBackdrop();
        drawTitle(F("Invader {0} of {1}", king.invader + 1, king.party), 68.f, 27, heading);
        window.draw(seg({48.f, 268.f}, {752.f, 268.f}, 4.f, sf::Color(117, 83, 153)));
        for (int i = 0; i < KING_ROOMS; ++i) {
            const float x = 80.f + 160.f * i;
            window.draw(circ(19.f, i == king.room ? heading : sf::Color(90, 65, 112), {x, 268.f}));
            drawText(window, std::to_string(i + 1), x, 256.f, 15, sf::Color(27, 20, 36), true);
            drawTextFit(window, T(KING_ROOM_NAMES[static_cast<int>(king.slots[i].type)]), x, 301.f, 14, 150.f, copy, true);
        }
        RS art;
        art.transform.translate(80.f + 160.f * king.room - std::max(0.f, kingTravel) * 105.f, 220.f).scale(1.7f, 1.7f);
        drawHeroSprite(window, art, hero.cls, time * 12.f, true, time, false, Pose::Idle, 0.f);
        drawButton(window, kingAction(0), T("Menu"), focused(W_KING_BACK));
        drawButton(window, KING_CONTROL_BUTTON, T(king.command ? "Command" : "Watch"), focused(W_KING_CONTROL));
        drawButton(window, kingAction(4), T(kingFast ? "Speed x3" : "Speed x1"), focused(W_KING_SPEED));
        return;
    }
    if (state == State::Battle && inBattle()) {
        drawBattleStage();
        drawPanel(window, {18.f, 379.f, 764.f, 127.f});
        drawText(window, F("Room {0} of 5 | Invader {1} of {2}", king.room + 1, king.invader + 1, king.party),
                 400.f, 385.f, 17, heading, true);
        if (kingWaiting()) {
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
        } else {
            drawText(window, F("{0} | Level {1} | HP {2}/{3}", T(info().name), hero.level, hero.hp, hero.maxHp),
                     400.f, 426.f, 15, copy, true);
        }
        drawButton(window, kingAction(0), T(kingChoosingHeal ? "Back" : "Menu"), focused(W_KING_BACK));
        drawButton(window, KING_CONTROL_BUTTON, T(king.command ? "Command" : "Watch"), focused(W_KING_CONTROL));
        drawButton(window, kingAction(4), T(kingFast ? "Speed x3" : "Speed x1"), focused(W_KING_SPEED));
        return;
    }
    drawBackdrop();
    drawTitle(T(state == State::KingRecruit ? "Recruit defenders" : state == State::KingResults ? "Invasion results" : "Demon King"),
              18.f, 29, heading);
    drawText(window, F("{0} DP | Defenses won: {1}", king.dp, king.wins), 400.f, 57.f, 15, copy, true);
    if (state != State::KingSetup)
        drawButton(window, kingAction(0), T(state == State::KingRecruit || state == State::KingManage || state == State::KingPerks ? "Back" : "Menu"),
                   focused(W_KING_BACK));
    if (!toasts.empty()) drawTextFit(window, toasts.front().text, 400.f, 443.f, 13, 750.f, copy, true);
    if (kingSaveFailed) drawText(window, T("Campaign save unavailable."), 400.f, 443.f, 13, sf::Color(255, 140, 140), true);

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
        drawButton(window, kingAction(4), T(kingReplacing ? "Replace campaign" : "Start campaign"), focused(W_KING_CONFIRM));
        return;
    }
    if (state == State::KingPerks) {
        drawTitle(F("Demon King level {0} / XP {1}/180", king.level(), king.xp), 85.f, 23, heading);
        const int tier = kingPendingPerk();
        for (int i = 0; i < 3; ++i) {
            const auto r = kingPanelChoice(i);
            if (tier >= 0) {
                drawCard(window, r, focused(W_KING_PERK + i), true, heading);
                drawText(window, T(KING_PATHS[i]), r.left + 10.f, r.top + 6.f, 16, heading);
                drawTextFit(window, T(KING_PERKS[i][tier]), r.left + 10.f, r.top + 30.f, 14, r.width - 20.f, copy);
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
        for (int i = 0; !kingConfirmEvolution && i < static_cast<int>(king.roster.size()); ++i) {
            const auto& unit = king.roster[i];
            const auto base = KING_RECRUITS[unit.recruit].kind;
            const auto r = kingUnitCard(i);
            drawCard(window, r, focused(W_KING_UNIT + i) || i == kingManagedUnit, true, heading);
            drawTextFit(window, F("#{0} {1} / Lv {2} / XP {3}", unit.id,
                                  T(ENEMIES[static_cast<int>(unit.evolved ? kingEvolution(base) : base)].name), unit.level(), unit.xp),
                        r.left + 8.f, r.top + 9.f, 13, r.width - 16.f, copy);
        }
        if (!king.roster.empty()) {
            const auto& unit = king.roster[kingManagedUnit];
            const auto base = KING_RECRUITS[unit.recruit].kind;
            const auto evo = kingEvolution(base);
            const bool ready = unit.level() == 5 && !unit.evolved && base != evo && king.dp >= kingEvolutionPrice(unit);
            if (kingConfirmEvolution && base != evo && !unit.evolved) {
                auto evolved = unit;
                evolved.evolved = true;
                drawText(window, T(ENEMIES[static_cast<int>(evo)].name), 400.f, 175.f, 24, heading, true);
                drawText(window, F("HP {0} → {1} / ATK +3 / Cost: {2} DP", kingDefenderMax(unit),
                                  kingDefenderMax(evolved), kingEvolutionPrice(unit)), 400.f, 225.f, 17, copy, true);
                drawText(window, T("Evolution requires level 5."), 400.f, 265.f, 15, copy, true);
                drawButton(window, kingAction(4), T("Confirm evolution"), focused(W_KING_CONFIRM), ready, "", 12);
            } else if (!kingConfirmEvolution) drawButton(window, kingAction(4), T("Evolution"), focused(W_KING_EVOLVE),
                                                          base != evo && !unit.evolved);
        }
        return;
    }
    if (state == State::KingResults) {
        drawText(window, T(king.lost ? "The throne has fallen" : "Dungeon defended"), 400.f, 105.f, 26, heading, true);
        int count = 0;
        for (int room = 0; room < KING_ROOMS; ++room) {
            count += king.kills[room];
            drawText(window, F("Room {0}: {1} defeated", room + 1, king.kills[room]), 275.f, 154.f + 31.f * room, 15, copy);
        }
        drawTextFit(window, F("Kills: {0} DP / Rooms: {1} DP / Defense: {2} DP / Total: {3} DP",
                    count * 30, king.treasureBonus, king.earned - count * 30 - king.treasureBonus, king.earned),
                    400.f, 340.f, 16, 720.f, heading, true);
        const bool ended = king.lost && king.rule != KingRule::Persistent;
        if (king.lost && !ended) drawText(window, F("Defeat cost: {0} DP. Defenders are recovering.", king.lostDP),
                                           400.f, 379.f, 15, copy, true);
        drawButton(window, kingAction(4), T(ended ? "New campaign" : "Continue"), focused(ended ? W_KING_NEW : W_KING_NEXT));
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
            drawText(window, F("{0} DP", recruit.price), r.left + 78.f, r.top + 39.f, 13, heading);
        }
        if (kingSelectedRecruit >= 0) {
            const int price = KING_RECRUITS[kingSelectedRecruit].price;
            drawButton(window, kingAction(2), F("Buy: {0} DP", price), focused(W_KING_BUY),
                       king.dp >= price && king.roster.size() < KING_ROSTER_LIMIT, "", 13);
        }
        const auto damaged = std::find_if(king.roster.begin(), king.roster.end(),
            [this](const KingDefender& unit) { return unit.hp < kingDefenderMax(unit); });
        drawButton(window, kingAction(4), F("Heal one: {0} DP", KING_HEAL_COST), focused(W_KING_HEAL),
                   damaged != king.roster.end() && king.dp >= KING_HEAL_COST, "", 13);
        if (damaged != king.roster.end())
            drawTextRight(window, F("Next to heal: #{0}", damaged->id), 775.f, 420.f, 13, copy);
        return;
    }
    for (int i = 0; i < KING_ROOMS; ++i) {
        const auto r = kingRoomCard(i);
        drawCard(window, r, focused(W_KING_ROOM + i) || kingSelected == i, true, sf::Color(145, 108, 186));
        drawText(window, i == 0 ? T("Entrance") : F("Room {0}", i + 1), r.left + 72.f, r.top + 8.f, 12, heading, true);
        const auto type = king.slots[i].type;
        drawTextFit(window, T(KING_ROOM_NAMES[static_cast<int>(type)]), r.left + 72.f, r.top + 29.f, 16, 133.f, copy, true);
        std::string sub;
        if (type == KingRoom::Trap) sub = F("{0} trap damage", king.slots[i].upgraded ? 28 : 16);
        else if (type == KingRoom::Regeneration) sub = T("Next room: +20% HP");
        else if (type == KingRoom::Curse) sub = T("-15% invader ATK or DEF");
        else if (type == KingRoom::Treasure) sub = T("Next room: heal 30%, +20 DP");
        else sub = F("{0}/{1} defenders", kingRoomCount(i), kingRoomCapacity(i));
        drawTextFit(window, sub, r.left + 72.f, r.top + 55.f, 11, 132.f, copy, true);
    }
    std::string preview = F("Threat: {0} / Next invasion: {1} at level {2}", T(KING_THREATS[kingThreat()]),
                            kingParty(), kingLevelFor(kingThreat()));
    for (int i = 0; i < kingParty(); ++i) {
        preview += i == 0 ? " — " : ", ";
        preview += T(CLASSES[static_cast<int>(kingClass(king.serial + 1, i))].name);
    }
    drawTextFit(window, preview, 400.f, 216.f, 13, 742.f, copy, true);
    for (int i = 0; i < static_cast<int>(king.roster.size()); ++i) {
        const auto& unit = king.roster[i];
        const auto r = kingUnitCard(i);
        drawCard(window, r, focused(W_KING_UNIT + i), true, unit.room == kingSelected ? heading : sf::Color(110, 88, 132));
        const auto base = KING_RECRUITS[unit.recruit].kind;
        const char* name = ENEMIES[static_cast<int>(unit.evolved ? kingEvolution(base) : base)].name;
        drawTextFit(window, F("#{0} {1} / Lv {2}", unit.id, T(name), unit.level()), r.left + 7.f, r.top + 3.f, 13, 226.f, copy);
        std::string status = unit.room < 0 ? T("Reserve") : F("Room {0}", unit.room + 1);
        status += " | " + (unit.recovery ? std::string(T("Recovering")) : F("HP {0}/{1}", unit.hp, kingDefenderMax(unit)));
        drawTextFit(window, status, r.left + 7.f, r.top + 21.f, 11, 226.f, heading);
    }
    if (kingSelected < KING_ROOMS - 1) {
        for (int i = 0; i < 5; ++i) {
            const auto type = KING_EDIT_TYPES[i];
            const int cost = type == king.slots[kingSelected].type ? 0 : kingRoomPrice(type);
            drawButton(window, kingTypeCard(i), F("{0}: {1} DP", T(KING_ROOM_NAMES[static_cast<int>(type)]), cost),
                       focused(W_KING_SET_ROOM + i), king.dp >= cost, "", 12);
        }
    }
    if (king.slots[kingSelected].type == KingRoom::Trap && !king.slots[kingSelected].upgraded)
        drawButton(window, kingAction(2), F("Upgrade trap: {0} DP", KING_TRAP_UPGRADE), focused(W_KING_TRAP),
                   king.dp >= KING_TRAP_UPGRADE, "", 12);
    drawButton(window, KING_MANAGE_BUTTON, T("Defenders"), focused(W_KING_MANAGE));
    if (king.slots[kingSelected].type != KingRoom::Trap || king.slots[kingSelected].upgraded)
        drawButton(window, KING_PERKS_BUTTON, T("King perks"), focused(W_KING_PERKS));
    drawButton(window, kingAction(3), T("Recruit"), focused(W_KING_SHOP));
    drawButton(window, kingAction(4), T("Start invasion"), focused(W_KING_START));
}

int Game::kingThreat() const {
    const int rank = std::max(0, king.wins - king.threatPenalty);
    int threat = 0;
    while (threat < 4 && rank >= KING_THRESHOLDS[threat + 1]) ++threat;
    return threat;
}

int Game::kingParty() const {
    const int threat = kingThreat();
    return threat >= 2 ? 3 : threat == 1 ? 2 : 1;
}

int Game::kingLevelFor(int threat) const {
    return 1 + std::min(40, threat * 2 + std::max(0, king.wins - king.threatPenalty) / 4);
}

ClassType Game::kingClass(int serial, int invader) const {
    return static_cast<ClassType>((serial - 1 + invader * 5 + CLASS_COUNT) % CLASS_COUNT);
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
    return DEMON_KING_STATS.hp + (king.level() - 1) * 6 + (king.perks[0] == 1 ? 8 : 0);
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
    return kingCommit(std::move(before));
}

bool Game::kingWaiting() const {
    if (!king.command || kingReleased || state != State::Battle || result != BattleResult::None ||
        actQueue.empty() || pendingEnemyImpact >= 0 || actTimer > .001f) return false;
    const auto& next = foes()[actQueue.front()];
    return next.alive && !next.stunned && !next.frozen;
}

std::pair<Intent, int> Game::kingSpecial(int fi) const {
    const auto& e = foes()[fi];
    if (e.demonKing) {
        if (king.perks[0] == 1) return {Intent::Fire, 0};
        if (kingPerkStrength(0)) return {Intent::Heavy, 0};
        return {Intent::Curse, 1};
    }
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
