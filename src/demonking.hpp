// Included after the shared drawing, combat, and persistence implementations.
#pragma once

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
    saved.kingHp = std::clamp(meta[9], 0, DEMON_KING_STATS.hp);
    saved.earned = std::clamp(meta[10], 0, 1000);
    for (int i = 0; i < KING_ROOMS; ++i) {
        if (i < KING_ROOMS - 1) saved.slots[i].type = static_cast<KingRoom>(std::clamp(rooms[2 * i], 0, 2));
        saved.slots[i].upgraded = saved.slots[i].type == KingRoom::Trap && rooms[2 * i + 1] != 0;
        saved.kills[i] = std::clamp(kills[i], 0, saved.party);
    }
    saved.hp = std::clamp(status[0], -1, 9999);
    int* fields[] = {&saved.mp, &saved.poison, &saved.poisonDmg, &saved.burn, &saved.burnDmg, &saved.weak, &saved.sunder, &saved.smoke, &saved.barrier, &saved.barrierTurns};
    for (int i = 0; i < 10; ++i) *fields[i] = std::clamp(status[i + 1], 0, 9999);
    saved.regenUsed = static_cast<unsigned>(std::clamp(status[11], 0, (1 << KING_ROOMS) - 1));
    int occupancy[KING_ROOMS] = {};
    for (std::size_t i = 0; i < units.size(); i += 5) {
        if (units[i] <= 0 || units[i] >= saved.nextId || units[i + 1] < 0 ||
            units[i + 1] >= static_cast<int>(std::size(KING_RECRUITS)) ||
            std::any_of(saved.roster.begin(), saved.roster.end(), [&](const KingDefender& u) { return u.id == units[i]; }))
            return false;
        KingDefender unit{units[i], units[i + 1], std::clamp(units[i + 2], -1, KING_ROOMS - 1),
                          units[i + 3], std::clamp(units[i + 4], 0, 2)};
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
    return ENEMIES[static_cast<int>(KING_RECRUITS[unit.recruit].kind)].hp;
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
        } else newKing();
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
    KingCampaign before = king;
    king.phase = KingPhase::Invasion;
    ++king.serial;
    king.party = 1 + (king.wins >= 2) + (king.wins >= 5);
    king.invader = king.room = king.earned = 0;
    king.hp = -1;
    king.kingHp = DEMON_KING_STATS.hp;
    king.regenUsed = 0;
    std::fill(std::begin(king.kills), std::end(king.kills), 0);
    if (kingCommit(std::move(before))) advanceKing();
}

void Game::setupInvader() {
    hero = Hero{};
    const auto cls = (king.serial - 1 + king.invader * 5 + CLASS_COUNT) % CLASS_COUNT;
    hero.cls = static_cast<ClassType>(cls);
    hero.level = 1 + std::min(king.wins, 40);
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
    }
    const auto roomType = king.slots[king.room].type;
    if (roomType == KingRoom::Trap) {
        king.hp = std::max(0, king.hp - (king.slots[king.room].upgraded ? 28 : 16));
        if (king.hp == 0) {
            ++king.kills[king.room];
            ++king.invader;
            king.room = 0;
            king.hp = -1;
        } else ++king.room;
        saveKing();
        advanceKing();
        return;
    }
    if (roomType == KingRoom::Regeneration) {
        ++king.room;
        saveKing();
        advanceKing();
        return;
    }

    hero.hp = std::min(hero.maxHp, king.hp);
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
    if (roomType == KingRoom::Throne) {
        Enemy monarch = makeEnemy(EnemyKind::Queen, false, ELITE_NONE);
        monarch.demonKing = true;
        monarch.atk = DEMON_KING_STATS.atk; monarch.def = DEMON_KING_STATS.def; monarch.mr = DEMON_KING_STATS.mr;
        monarch.maxHp = DEMON_KING_STATS.hp * (regen ? 120 : 100) / 100;
        monarch.hp = monarch.maxHp - (DEMON_KING_STATS.hp - king.kingHp);
        monarch.alive = king.kingHp > 0;
        squad.push_back(monarch);
    }
    for (const auto& unit : king.roster) {
        if (unit.room != king.room || unit.hp <= 0 || unit.recovery != 0) continue;
        Enemy defender = makeEnemy(KING_RECRUITS[unit.recruit].kind, false, ELITE_NONE);
        const auto& stats = statsOf(defender);
        defender.atk = stats.atk; defender.def = stats.def; defender.mr = stats.mr;
        defender.maxHp = stats.hp * (regen ? 120 : 100) / 100;
        defender.hp = std::min(defender.maxHp, unit.hp + defender.maxHp - stats.hp);
        kingBattleIds[squad.size()] = unit.id;
        squad.push_back(defender);
    }
    if (squad.empty()) {
        ++king.room;
        saveKing();
        advanceKing();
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
        if (foe.demonKing) king.kingHp = std::min(DEMON_KING_STATS.hp, std::max(0, foe.hp));
        else {
            auto unit = std::find_if(king.roster.begin(), king.roster.end(), [&](const KingDefender& u) { return u.id == kingBattleIds[i]; });
            if (unit == king.roster.end()) continue;
            unit->hp = std::min(kingDefenderMax(*unit), std::max(0, foe.hp));
            if (!unit->hp) unit->recovery = 2;
        }
    }
    battleMob = -1;
    clearEffects();
    if (room == KingRoom::Throne && king.kingHp == 0) {
        finishInvasion(false);
        return;
    }
    if (stopped) {
        ++king.kills[king.room];
        ++king.invader;
        king.room = 0;
        king.hp = -1;
    } else {
        ++king.room;
        king.hp = hero.hp; king.mp = hero.mp;
        king.poison = hero.poisonTurns; king.poisonDmg = hero.poisonDmg;
        king.burn = hero.burnTurns; king.burnDmg = hero.burnDmg;
        king.weak = hero.weakTurns; king.sunder = hero.sunderTurns;
        king.smoke = hero.smokeTurns; king.barrier = hero.barrier; king.barrierTurns = hero.barrierTurns;
    }
    saveKing();
    advanceKing();
}

int Game::kingReward() const {
    int kills = 0;
    for (int n : king.kills) kills += n;
    return kills * 30 + (king.lost ? 0 : 55 + king.party * 15);
}

void Game::finishInvasion(bool won) {
    if (king.phase != KingPhase::Invasion) return;
    king.phase = KingPhase::Results;
    king.lost = !won;
    if (won) ++king.wins;
    king.earned = kingReward();
    king.dp += king.earned;
    for (auto& unit : king.roster) {
        if (unit.recovery == 1) unit.hp = kingDefenderMax(unit);
        if (unit.recovery > 0) --unit.recovery;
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
    int choice = 1;
    if (!skillsLocked()) {
        for (int slot : {1, 0}) {
            if (hero.skillCd[slot] || hero.mp < info().skills[slot].cost) continue;
            if (slot == 1 && turnCount % 3 != 0) continue;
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
sf::FloatRect kingTypeCard(int i) { return {24.f + 172.f * i, 181.f, 165.f, 28.f}; }
sf::FloatRect kingShopCard(int i) { return {25.f + 252.f * (i % 3), 92.f + 76.f * (i / 3), 244.f, 69.f}; }
sf::FloatRect kingAction(int i) { return {24.f + 152.f * i, 465.f, 144.f, 34.f}; }
constexpr int KING_TRAP_COST = 25, KING_REGEN_COST = 35, KING_TRAP_UPGRADE = 30, KING_HEAL_COST = 8;

int kingRoomPrice(KingRoom room) {
    if (room == KingRoom::Trap) return KING_TRAP_COST;
    if (room == KingRoom::Regeneration) return KING_REGEN_COST;
    return 0;
}

void Game::kingWidgets() {
    switch (state) {
        case State::KingTravel:
        case State::Battle:
            addWidget(kingAction(4), W_KING_SPEED);
            addWidget(kingAction(0), W_KING_BACK);
            break;
        case State::KingDungeon:
            for (int i = 0; i < KING_ROOMS; ++i) addWidget(kingRoomCard(i), W_KING_ROOM + i);
            for (int i = 0; i < static_cast<int>(king.roster.size()); ++i) addWidget(kingUnitCard(i), W_KING_UNIT + i);
            if (kingSelected != KING_ROOMS - 1) {
                for (int i = 0; i < 3; ++i) addWidget(kingTypeCard(i), W_KING_SET_ROOM + i);
            }
            if (king.slots[kingSelected].type == KingRoom::Trap && !king.slots[kingSelected].upgraded)
                addWidget(kingAction(2), W_KING_TRAP);
            addWidget(kingAction(0), W_KING_BACK);
            addWidget(kingAction(3), W_KING_SHOP);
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
            addWidget(kingAction(4), king.lost ? W_KING_NEW : W_KING_NEXT);
            break;
        default: break;
    }
}

void Game::kingActivate(int id) {
    if (id == W_KING_BACK) {
        if (state == State::KingRecruit) state = State::KingDungeon;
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
        return;
    }
    if (state == State::KingResults) {
        if (id == W_KING_NEW && king.lost) newKing();
        else if (id == W_KING_NEXT && !king.lost) {
            KingCampaign before = king;
            king.phase = KingPhase::Planning;
            if (kingCommit(std::move(before))) { state = State::KingDungeon; focusId = -1; }
        }
        return;
    }
    if (king.phase != KingPhase::Planning) return;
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
    if (id == W_KING_START) { startInvasion(); return; }

    KingCampaign before = king;
    auto& room = king.slots[kingSelected];
    if (id >= W_KING_SET_ROOM && id < W_KING_SET_ROOM + 3 && kingSelected < KING_ROOMS - 1) {
        const auto next = static_cast<KingRoom>(id - W_KING_SET_ROOM);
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
        drawButton(window, kingAction(4), T(kingFast ? "Speed x3" : "Speed x1"), focused(W_KING_SPEED));
        return;
    }
    if (state == State::Battle && inBattle()) {
        drawBattleStage();
        drawPanel(window, {18.f, 379.f, 764.f, 127.f});
        drawText(window, F("Room {0} of 5 | Invader {1} of {2}", king.room + 1, king.invader + 1, king.party),
                 400.f, 391.f, 20, heading, true);
        drawText(window, F("{0} | Level {1} | HP {2}/{3}", T(info().name), hero.level, hero.hp, hero.maxHp),
                 400.f, 426.f, 15, copy, true);
        drawButton(window, kingAction(0), T("Menu"), focused(W_KING_BACK));
        drawButton(window, kingAction(4), T(kingFast ? "Speed x3" : "Speed x1"), focused(W_KING_SPEED));
        return;
    }
    drawBackdrop();
    drawTitle(T(state == State::KingRecruit ? "Recruit defenders" : state == State::KingResults ? "Invasion results" : "Demon King"),
              18.f, 29, heading);
    drawText(window, F("{0} DP | Defenses won: {1}", king.dp, king.wins), 400.f, 57.f, 15, copy, true);
    drawButton(window, kingAction(0), T(state == State::KingRecruit ? "Back" : "Menu"), focused(W_KING_BACK));
    if (kingSaveFailed) drawText(window, T("Campaign save unavailable."), 400.f, 443.f, 13, sf::Color(255, 140, 140), true);

    if (state == State::KingResults) {
        drawText(window, T(king.lost ? "The throne has fallen" : "Dungeon defended"), 400.f, 105.f, 26, heading, true);
        int count = 0;
        for (int room = 0; room < KING_ROOMS; ++room) {
            count += king.kills[room];
            drawText(window, F("Room {0}: {1} defeated", room + 1, king.kills[room]), 275.f, 154.f + 31.f * room, 15, copy);
        }
        drawTextFit(window, F("{0} kills x 30 DP + {1} defense bonus = {2} DP", count,
                    king.lost ? 0 : 55 + king.party * 15, king.earned), 400.f, 340.f, 16, 720.f, heading, true);
        drawButton(window, kingAction(4), T(king.lost ? "New campaign" : "Continue"), focused(king.lost ? W_KING_NEW : W_KING_NEXT));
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
        else sub = F("{0}/{1} defenders", kingRoomCount(i), kingRoomCapacity(i));
        drawTextFit(window, sub, r.left + 72.f, r.top + 55.f, 11, 132.f, copy, true);
    }
    drawTextFit(window, T("Select a room, then select a defender to move it. Moving costs 0 DP."),
                400.f, 216.f, 13, 742.f, copy, true);
    for (int i = 0; i < static_cast<int>(king.roster.size()); ++i) {
        const auto& unit = king.roster[i];
        const auto r = kingUnitCard(i);
        drawCard(window, r, focused(W_KING_UNIT + i), true, unit.room == kingSelected ? heading : sf::Color(110, 88, 132));
        const char* name = ENEMIES[static_cast<int>(KING_RECRUITS[unit.recruit].kind)].name;
        drawTextFit(window, F("#{0} {1}", unit.id, T(name)), r.left + 7.f, r.top + 3.f, 13, 226.f, copy);
        std::string status = unit.room < 0 ? T("Reserve") : F("Room {0}", unit.room + 1);
        status += " | " + (unit.recovery ? std::string(T("Recovering")) : F("HP {0}/{1}", unit.hp, kingDefenderMax(unit)));
        drawTextFit(window, status, r.left + 7.f, r.top + 21.f, 11, 226.f, heading);
    }
    if (kingSelected < KING_ROOMS - 1) {
        for (int i = 0; i < 3; ++i) {
            const auto type = static_cast<KingRoom>(i);
            const int cost = type == king.slots[kingSelected].type ? 0 : kingRoomPrice(type);
            drawButton(window, kingTypeCard(i), F("{0}: {1} DP", T(KING_ROOM_NAMES[i]), cost),
                       focused(W_KING_SET_ROOM + i), king.dp >= cost, "", 12);
        }
    }
    if (king.slots[kingSelected].type == KingRoom::Trap && !king.slots[kingSelected].upgraded)
        drawButton(window, kingAction(2), F("Upgrade trap: {0} DP", KING_TRAP_UPGRADE), focused(W_KING_TRAP),
                   king.dp >= KING_TRAP_UPGRADE, "", 12);
    drawButton(window, kingAction(3), T("Recruit"), focused(W_KING_SHOP));
    drawButton(window, kingAction(4), T("Start invasion"), focused(W_KING_START));
}
