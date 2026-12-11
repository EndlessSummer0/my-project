// Multi-hero encounters: positions, turn order, save state and fighter drawing.
// Included in order by demonking.hpp; not a standalone header.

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

