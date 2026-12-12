// Invasion setup, travel, wave progression and the fixed-step AI update.
// Included in order by demonking.hpp; not a standalone header.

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
            const bool newlyLost = unit->hp > 0 && !unit->recovery && foe.hp <= 0;
            unit->hp = std::min(kingDefenderMax(*unit), std::max(0, foe.hp));
            const int previousMax = kingDefenderMax(*unit);
            unit->xp = std::min(48, unit->xp + 3 + (stopped && i == kingKiller ? 6 : 0));
            if (stopped && i == kingKiller) { ++unit->kills; kingRecord(static_cast<int>(foe.kind), 1); }
            if (!unit->hp) kingRecord(static_cast<int>(foe.kind), 2);
            if (!unit->hp) {
                unit->recovery = 2;
                if (newlyLost && king.tamerDefenderLosses >= 0) ++king.tamerDefenderLosses;
            }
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
    if (king.showVictory && !king.dailyDay && king.tamerDefenderLosses == 0 && !(profile.secretUnlock & 1u)) {
        profile.secretUnlock |= 1u;
        saveProfile();
        toast(T("Secret hero unlocked!"), T("The Monster Tamer is ready in Secret Heroes."), sf::Color(150, 230, 140));
    }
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

