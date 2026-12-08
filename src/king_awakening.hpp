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
        index >= static_cast<int>(king.roster.size()) || king.dp < KING_AWAKEN_DEFENDER_COST) return false;
    const auto& unit = king.roster[index];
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
    king.dp -= KING_AWAKEN_DEFENDER_COST;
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

int Game::kingAbsorbAwakeningWard(int fi, int damage) {
    if (!kingActive || fi < 0 || fi >= static_cast<int>(king.awakeningWards.size())) return damage;
    auto& ward = king.awakeningWards[fi];
    const int absorbed = std::min(ward, damage);
    ward -= absorbed;
    return damage - absorbed;
}

void Game::kingAwakeningThreshold(Enemy& defender) {
    if (!kingActive || defender.hp <= 0 || defender.hp * 2LL > defender.maxHp) return;
    const int slot = static_cast<int>(&defender - foes().data());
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
    if (!kingActive) return;
    auto& defender = foes()[fi];
    if (!defender.alive || defender.hp <= 0) return;
    const auto opening = kingAwakenedMove(fi);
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
