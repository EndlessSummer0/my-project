// Campaign purchases and once-per-fight effects for awakened defenders.
#pragma once

sf::FloatRect kingRoyalButton(int ruler) {
    return {26.f + 378.f * ruler, 407.f, 370.f, 36.f};
}

const char* kingRoyalDescription(int ruler, int tier) {
    if (ruler == KR_KING)
        return tier == 0 ? "Shield the Queen at half HP" : "Mark with a heavy hit; the Queen heals on hit";
    return tier == 0 ? "At half HP, weaken the strongest invader" : "Once per battle, halve an invader's skill hit";
}

const char* kingAwakenedDescription(EnemyKind kind) {
    switch (kind) {
        case EnemyKind::SlimeKing: return "At half HP, gain a ward until your next turn.";
        case EnemyKind::Lich: return "First curse weakens the strongest invader for one turn.";
        case EnemyKind::ForgeTitan: return "First guard wards the most wounded ally.";
        case EnemyKind::BoneLord: return "Rises once at half HP; then takes half damage.";
        case EnemyKind::Matriarch: return "First hit poisons the strongest invader.";
        case EnemyKind::VampireLord: return "First attack heals him for half the damage.";
        case EnemyKind::OgreChief: return "At half HP: war cry (+ATK to allies) or calls help.";
        case EnemyKind::PitLord: return "First hit burns. Reflects 25% of damage taken.";
        default: return "";
    }
}

bool Game::kingRoyalUpgrade(int ruler) {
    if (state != State::KingRoomMenu || kingSelected != KING_THRONE || king.dailyDay ||
        king.phase != KingPhase::Planning || ruler < 0 || ruler >= KR_COUNT) return false;
    const int tier = king.royal[ruler];
    if (tier >= 2 || king.cursedPoints < KING_ROYAL_COST[tier]) return false;
    KingCampaign before = king;
    const int maxHp = kingMaxHp();
    king.cursedPoints -= KING_ROYAL_COST[tier];
    ++king.royal[ruler];
    if (king.kingHp > 0) king.kingHp += kingMaxHp() - maxHp;
    return kingCommit(std::move(before));
}

bool Game::kingCanAwakenDefender(int index) const {
    if (king.dailyDay || king.phase != KingPhase::Planning || index < 0 ||
        index >= static_cast<int>(king.roster.size())) return false;
    const auto& unit = king.roster[index];
    if (king.dp < kingAwakenCost(kingEvolution(KING_RECRUITS[unit.recruit].kind))) return false;
    if (!unit.evolved || unit.awakened || !kingAwakenable(kingEvolution(KING_RECRUITS[unit.recruit].kind))) return false;
    return unit.room < 0 || std::none_of(king.roster.begin(), king.roster.end(), [&](const KingDefender& other) {
        return other.room == unit.room && other.awakened;
    });
}

bool Game::kingAwakenDefender(int index) {
    if (!kingCanAwakenDefender(index)) return false;
    KingCampaign before = king;
    auto& unit = king.roster[index];
    const int maxHp = kingDefenderMax(unit);
    unit.awakened = true;
    king.dp -= kingAwakenCost(kingEvolution(KING_RECRUITS[unit.recruit].kind));
    if (unit.hp > 0) unit.hp += kingDefenderMax(unit) - maxHp;
    return kingCommit(std::move(before));
}

int Game::kingStrongestInvader() const {
    if (!kingInParty() || !partyScene) return 0;
    int best = -1, strength = -1;
    for (int i = 0; i < king.party; ++i) {
        if (king.trails[i].result) continue;
        const auto& invader = i == partyActor ? hero : partyFighters[i].hero;
        const int power = std::max(invader.atk, invader.mag);
        if (power > strength) { strength = power; best = i; }
    }
    return best;
}

bool Game::kingDecreeAvailable() const {
    return kingActive && state == State::Battle && inBattle() && king.royal[KR_QUEEN] == 2 &&
           !king.decreeUsed && std::any_of(foes().begin(), foes().end(),
               [](const Enemy& enemy) { return enemy.demonKing && enemy.alive && enemy.hp > 0; });
}

int Game::kingReduceSkillDamage(int damage) {
    if (!skillCasting || !kingDecreeAvailable() || (king.command && !king.decreeArmed)) return damage;
    king.decreeArmed = false;
    king.decreeUsed = true;
    addLog(T("The Queen's decree halves the skill hit."));
    return std::max(1, damage / 2);
}

// Awakened abilities also work in Heroes Mode (Hard Curse and Infinite Escalation); the state lives in
// the enemy there (awakeBits), and in the king's bitmask in Demon King mode.
bool Game::awakeUsed(int fi) const {
    if (fi < 0 || fi >= foeCount()) return false;
    return kingActive ? (king.awakeningUsed & (1u << fi)) != 0 : (foes()[fi].awakeBits & 1u) != 0;
}
bool Game::awakeRisen(int fi) const {
    if (fi < 0 || fi >= foeCount()) return false;
    return kingActive ? (king.awakeningUsed & (8u << fi)) != 0 : (foes()[fi].awakeBits & 2u) != 0;
}
void Game::awakeMark(int fi, bool risen) {
    if (fi < 0 || fi >= foeCount()) return;
    if (kingActive) king.awakeningUsed |= (1u << fi) | (risen ? 8u << fi : 0u);
    else foes()[fi].awakeBits |= risen ? 3u : 1u;
}

int Game::kingAbsorbAwakeningWard(int fi, int damage) {
    if (fi < 0 || fi >= foeCount()) return damage;
    auto& foe = foes()[fi];
    if (storyAwakenedTrialActive() && foe.storyWard > 0 && damage > 0) {
        const int absorbed = std::min(foe.storyWard, damage);
        foe.storyWard -= absorbed;
        damage -= absorbed;
    }
    if (foe.kind == EnemyKind::BoneLord && foe.awakened && awakeRisen(fi))
        damage = std::max(1, damage / 2);   // risen Bone Lord: half damage
    if (!kingActive || fi >= static_cast<int>(king.awakeningWards.size())) return damage;
    auto& ward = king.awakeningWards[fi];
    const int absorbed = std::min(ward, damage);
    ward -= absorbed;
    return damage - absorbed;
}

void Game::kingAwakeningThreshold(Enemy& defender) {
    if (defender.hp <= 0 || defender.hp * 2LL > defender.maxHp) return;
    const int slot = static_cast<int>(&defender - foes().data());
    if (slot < 0 || slot >= foeCount()) return;
    if (defender.kind == EnemyKind::OgreChief && defender.awakened && !awakeUsed(slot)) {
        awakeMark(slot, false);
        kingWarCry(slot);
    }
    if (storyAwakenedTrialActive() && defender.kind == EnemyKind::SlimeKing &&
        defender.awakened && !awakeUsed(slot)) {
        awakeMark(slot, false);
        defender.storyWard = std::max(1, defender.maxHp / 5);
        defender.storyWardUntil = turnCount + 1;
        addLog(T("The Slime King raises an awakened ward until your next turn ends."));
        floatText(foeBase(slot), F("WARD +{0}", defender.storyWard), sf::Color(150, 225, 195), 18);
    }
    if (!kingActive) return;
    const unsigned bit = 1u << slot;
    if (defender.kind == EnemyKind::SlimeKing && defender.awakened && !(king.awakeningUsed & bit)) {
        king.awakeningUsed |= bit;
        king.awakeningWards[slot] = std::max(1, defender.maxHp / 5);
        addLog(T("The Slime King raises an awakened ward."));
    }
    if (!defender.demonKing) return;
    if (king.royal[KR_QUEEN] > 0 && !(king.awakeningUsed & bit)) {
        king.awakeningUsed |= bit;
        king.awakeningWeak = kingStrongestInvader();
        addLog(T("The Queen weakens the strongest invader."));
    }
    if (king.royal[KR_KING] > 0)
        for (int i = 0; i < foeCount(); ++i) {
            const auto& consort = foes()[i];
            if (consort.kind != EnemyKind::DemonKing || !consort.alive || consort.hp <= 0 ||
                (king.awakeningUsed & (1u << i))) continue;
            king.awakeningUsed |= 1u << i;
            king.awakeningWards[slot] = std::max(king.awakeningWards[slot], defender.maxHp / 5);
            addLog(T("The Demon King shields the Queen."));
            break;
        }
}

std::pair<Intent, int> Game::kingAwakenedMove(int fi) const {
    const auto& defender = foes()[fi];
    if (defender.awakened && !(king.awakeningUsed & (1u << fi))) {
        if (defender.kind == EnemyKind::Lich) return {Intent::Curse, 1};
        if (defender.kind == EnemyKind::ForgeTitan) return {Intent::Shield, 0};
    }
    return {Intent::Attack, -1};
}

void Game::kingAwakeningAction(int fi, Intent intent, int damage) {
    if (fi < 0 || fi >= foeCount()) return;
    auto& defender = foes()[fi];
    if (!defender.alive || defender.hp <= 0) return;
    const auto opening = kingActive ? kingAwakenedMove(fi) : std::pair<Intent, int>{Intent::Attack, -1};
    if (opening.second >= 0 && intent == opening.first) {
        king.awakeningUsed |= 1u << fi;
        if (defender.kind == EnemyKind::Lich) {
            king.awakeningWeak = kingStrongestInvader();
            addLog(T("The awakened Lich curses the strongest invader."));
        } else {
            int target = -1;
            for (int i = 0; i < foeCount(); ++i) {
                const auto& ally = foes()[i];
                if (i == fi || !ally.alive || ally.hp <= 0 || ally.hp >= ally.maxHp) continue;
                if (target < 0 || 1LL * ally.hp * foes()[target].maxHp < 1LL * foes()[target].hp * ally.maxHp)
                    target = i;
            }
            if (target >= 0) {
                king.awakeningWards[target] = std::max(king.awakeningWards[target], std::max(1, foes()[target].maxHp / 6));
                addLog(T("The Forge Titan wards a wounded ally."));
            }
        }
    }
    if (damage <= 0) return;
    if (defender.awakened && !awakeUsed(fi)) {
        if (defender.kind == EnemyKind::VampireLord) {
            awakeMark(fi, false);
            healEnemy(fi, std::max(1, damage / 2), 0.2f);
            addLog(T("The awakened Vampire Lord drinks the wound."));
        } else if (defender.kind == EnemyKind::PitLord) {
            awakeMark(fi, false);
            hero.burnTurns = std::max(hero.burnTurns, 3);
            hero.burnDmg = std::max(hero.burnDmg, 5);
            addLog(T("The awakened Pit Lord sets you ablaze."));
        } else if (defender.kind == EnemyKind::Matriarch) {
            awakeMark(fi, false);
            const int victim = kingActive ? kingStrongestInvader() : -1;
            Hero& poisoned = kingActive && kingInParty() && victim != partyActor && victim >= 0 ? partyFighters[victim].hero : hero;
            poisoned.poisonTurns = std::max(poisoned.poisonTurns, 3);
            poisoned.poisonDmg = std::max(poisoned.poisonDmg, 6);
            addLog(T("The awakened Matriarch poisons the strongest invader."));
        }
    }
    if (!kingActive) return;
    const int target = kingInParty() ? partyActor : 0;
    if (defender.kind == EnemyKind::DemonKing && defender.awakened && intent == Intent::Heavy &&
        !king.oathMarked) {
        king.oathMarked = true;
        king.royalMarked = target;
        addLog(T("The Demon King marks the invader."));
    } else if (defender.demonKing && king.royalMarked == target) {
        king.royalMarked = -1;
        healEnemy(fi, std::max(1, defender.maxHp / 10), 0.f);
        addLog(T("The Queen consumes the mark to heal."));
    }
}

// Bone Lord: the first time he would fall, he stands up again with half his HP and then takes half damage.
bool Game::kingBoneRise(int fi) {
    auto& e = foes()[fi];
    if (e.kind != EnemyKind::BoneLord || !e.awakened || fi >= 3 || awakeUsed(fi)) return false;
    awakeMark(fi, true);
    e.hp = std::max(1, e.maxHp / 2);
    e.poisonTurns = e.burnTurns = 0;
    addLog(T("The awakened Bone Lord rises again!"));
    floatText(foeBase(fi) + sf::Vector2f(0.f, -40.f * foeScale(fi)), T("RISES AGAIN"), sf::Color(220, 220, 200), 22, 0.f, true);
    return true;
}

// Pit Lord: a quarter of the damage the hero deals to him burns back (never kills).
void Game::kingReflect(int fi, int dealt) {
    if (fi < 0 || fi >= foeCount() || dealt <= 0) return;
    const auto& e = foes()[fi];
    if (e.kind != EnemyKind::PitLord || !e.awakened || !e.alive || hero.hp <= 1) return;
    const int back = std::min(hero.hp - 1, std::max(1, dealt / 4));
    applyHeroDamage(back);
    floatText(heroEffectOrigin() + sf::Vector2f(0.f, -60.f), "-" + std::to_string(back), sf::Color(255, 150, 60), 18, 0.15f);
    addLog(F("The Pit Lord reflects {0} damage.", back));
}

// Ogre Chief at half HP: allies hit harder this round; with no ally left he calls an Ogre guard.
void Game::kingWarCry(int fi) {
    int allies = 0;
    for (int i = 0; i < foeCount(); ++i) {
        auto& ally = foes()[i];
        if (i == fi || !ally.alive || ally.hp <= 0) continue;
        ++allies;
        ally.rallyAtk = std::max(1, ally.atk / 4);
    }
    floatText(foeBase(fi) + sf::Vector2f(0.f, -40.f * foeScale(fi)), T("WAR CRY"), sf::Color(255, 170, 70), 22, 0.f, true);
    audio.cue(Sfx::Roar, 80.f);
    if (allies > 0) {
        addLog(T("The Ogre Chief's war cry rallies his allies!"));
        return;
    }
    int slot = foeCount() < 3 ? foeCount() : -1;
    for (int i = 0; i < foeCount() && slot < 0; ++i)
        if (!foes()[i].alive && foes()[i].death >= 1.f) slot = i;
    if (slot < 0) return;
    Enemy guard = makeEnemy(EnemyKind::Ogre, false, ELITE_NONE);
    guard.follower = true;
    guard.hp = guard.maxHp = std::max(1, guard.maxHp * 6 / 10);
    if (kingActive) guard.atk = ENEMIES[static_cast<int>(EnemyKind::Ogre)].atk;
    if (slot == foeCount()) {
        foes().push_back(guard);
        battleStartHp.push_back(guard.hp);
    } else {
        battleStartHp[slot] += guard.maxHp;
        foes()[slot] = guard;
    }
    if (kingActive) {
        if (kingBattleIds.size() > static_cast<std::size_t>(slot)) kingBattleIds[slot] = 0;
        king.awakeningWards[slot] = 0;
        king.awakeningUsed &= ~((1u << slot) | (8u << slot));
    }
    chooseIntent(slot);
    addLog(T("The war cry calls an Ogre guard to the fight!"));
    burst(foeBase(slot), 30, sf::Color(255, 170, 70), 40.f, 220.f, 2.f, 4.f, 0.8f, -40.f, true);
    fixTarget();
}

void Game::kingEndRoundAwakening() {
    for (auto& e : foes()) e.rallyAtk = 0;
}
