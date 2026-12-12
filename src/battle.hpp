// battle.hpp - turn-based combat against a group of up to three monsters.
#pragma once
#include "world.hpp"

// ---------- Stage layout ----------
const sf::Vector2f SKELETON_STAGE_POS(327.f, 263.f);
sf::Vector2f Game::foeBase(int i) const {
    const int n = foeCount();
    if (n <= 1) return {585.f, 235.f};
    if (n == 2) return i == 0 ? sf::Vector2f(535.f, 250.f) : sf::Vector2f(690.f, 210.f);
    if (kingInParty()) {
        const sf::Vector2f partyDefenders[] = {{465.f, 253.f}, {578.f, 190.f}, {680.f, 251.f}};
        return partyDefenders[std::clamp(i, 0, 2)];
    }
    if (foes().front().kind == EnemyKind::Dragon) {
        const sf::Vector2f dragons[3] = {{468.f, 252.f}, {605.f, 180.f}, {715.f, 256.f}};
        return dragons[std::clamp(i, 0, 2)];
    }
    const sf::Vector2f p3[3] = {{500.f, 255.f}, {615.f, 190.f}, {722.f, 262.f}};
    return p3[std::clamp(i, 0, 2)];
}

float Game::foeScale(int i) const {
    const Enemy& e = foes()[i];
    const EnemyStats& st = statsOf(e);
    const float kindScale = e.kind == EnemyKind::Slime ? 1.15f : e.kind == EnemyKind::Dragon ? 1.05f
                          : e.kind == EnemyKind::Bat ? 1.1f : st.boss ? 1.25f : 1.f;
    const float groupScale = e.kind == EnemyKind::Dragon ? 1.65f : 2.1f;
    return (foeCount() <= 1 ? STAGE_SCALE : groupScale) * kindScale * (e.elite >= 0 ? 1.08f : 1.f);
}

sf::Vector2f Game::foePos(int i) const {
    sf::Vector2f p = foeBase(i);
    if (battleIntro > 0.f) p.x += 320.f * (battleIntro / BATTLE_INTRO_TIME);
    const Enemy& e = foes()[i];
    if (e.lunge > 0.f) p.x -= std::sin((1.f - e.lunge / 0.35f) * PI) * 70.f;
    p.x += e.knock;
    return p;
}

sf::Vector2f Game::heroStagePos() const {
    float x = heroEffectOrigin().x;
    if (battleIntro > 0.f) x -= 320.f * (battleIntro / BATTLE_INTRO_TIME);
    if (heroLunge > 0.f && inBattle()) {
        // dash most of the way to the target and back
        const float dist = std::max(70.f, foeBase(std::clamp(targetIdx, 0, foeCount() - 1)).x - 110.f - heroEffectOrigin().x);
        x += std::sin((1.f - heroLunge / 0.4f) * PI) * dist;
    }
    return {x, heroEffectOrigin().y};
}

// Visual "alternate form": phased wraith, hardened golem, flying dragon, enraged queen.
bool Game::altForm(const Enemy& e) const {
    switch (baseEnemy(e.kind)) {
        case EnemyKind::Wraith: return e.phaseTurns > 0;
        case EnemyKind::Golem:  return e.shieldTurns > 0;
        default:                return e.phase2;
    }
}

std::string Game::foeName(const Enemy& e) const {
    if (e.mirror) return F("{0} Reflection", T(info().name));
    const char* n = T(statsOf(e).name);
    const auto name = e.elite >= 0 ? F("Elite {0}", n) : std::string(n);
    return e.awakened ? F("Awakened {0}", name) : name;
}

int Game::firstAlive() const {
    for (int i = 0; i < foeCount(); ++i) if (foes()[i].alive) return i;
    return 0;
}

bool Game::allFoesDead() const {
    for (const Enemy& e : foes()) if (e.alive) return false;
    return true;
}

void Game::fixTarget() {
    if (!inBattle()) return;
    if (targetIdx < 0 || targetIdx >= foeCount() || !foes()[targetIdx].alive) targetIdx = firstAlive();
}

void Game::cycleTarget(int d) {
    if (kingActive) return;
    const int n = foeCount();
    for (int k = 1; k <= n; ++k) {
        const int i = ((targetIdx + d * k) % n + n) % n;
        if (foes()[i].alive) { targetIdx = i; audio.play(Sfx::Click, 50.f); return; }
    }
}

// ---------- Battle start ----------
void Game::startBattle(int mobIdx) {
    foeCallAt.fill(-99.f);
    lightTick = -1;
    battleMob = mobIdx;
    const bool isBoss = std::any_of(foes().begin(), foes().end(), [this](const Enemy& foe) { return statsOf(foe).boss; });
    const auto trial = hero.altarTrial;
    if (trial != AltarTrial::None && trial != AltarTrial::Dragons && trial != AltarTrial::Court &&
        hero.trialMob < 0 && (trial != AltarTrial::Mirror || !isBoss)) {
        hero.trialMob = mobIdx;
        prepareTrialMob(mobIdx);
        if (trial == AltarTrial::Might) addLog(F("Trial of Might: +{0}% enemy combat stats.", altarTrialBoost(hero.trialRarity)));
    }
    battleBlessing = isBoss ? hero.bossBlessing : BossBlessing::None;
    state = State::Battle;
    hasTarget = false;
    clearEffects();
    turnCount = 0;
    classCombat = {};
    if (hero.cls == ClassType::Necromancer) classCombat.bones = hasPerk(2, 0) ? 2 : 1;
    if (hero.cls == ClassType::Runesmith && hasPerk(2, 0))
        classCombat.strikeRunes = classCombat.guardRunes = 1;
    battleIntro = BATTLE_INTRO_TIME;
    flashWhite = 1.f;
    actQueue.clear();
    pendingEnemyImpact = -1;
    actTimer = -1.f;
    endTimer = -1.f;
    result = BattleResult::None;
    itemMenu = false;
    potionPick = false;
    for (bool& g : mercGuard) g = false;
    focusId = -1;
    battleXp = battleGold = 0;
    foes().reserve(3);   // monsters that join mid-fight never move the others (references stay valid)
    battleStartHp.clear();
    for (int i = 0; i < foeCount(); ++i) battleStartHp.push_back(foes()[i].alive ? std::max(0, foes()[i].hp) : 0);
    battleHurt = false;
    heroLunge = heroFlash = 0.f;
    heroPose = Pose::Idle;
    heroSkillIndex = -1;
    hero.skillCd[0] = hero.skillCd[1] = 0;
    hero.defending = false;
    hero.mp = hero.maxMp;                  // stamina / mana is refilled before every fight
    hero.smokeTurns = hero.barrier = hero.barrierTurns = 0;
    if (currentTrial(AltarTrial::Borrowed)) hero.mp /= 2;
    if (battleBlessing == BossBlessing::Ward) {
        hero.barrier = hero.maxHp * 30 / 100;
        hero.barrierTurns = 3;
    } else if (battleBlessing == BossBlessing::Renewal) {
        hero.hp = std::min(hero.maxHp, hero.hp + hero.maxHp * 4 / 10);
    }
    openerReady = awakePerk(AP_OPENER) > 0;
    if (awakePerk(AP_SHIELD) > 0 && hero.barrier < hero.maxHp * 15 / 100) {   // awakened perk
        hero.barrier = hero.maxHp * 15 / 100;
        hero.barrierTurns = std::max(hero.barrierTurns, 2);
    }
    hero.undyingUsed = hero.layUsed = hero.nextCrit = false;
    hero.firstHit = true;
    hero.critCurseTurns = 0;
    bool boss = false;
    for (int i = 0; i < foeCount(); ++i) {
        Enemy& e = foes()[i];
        if (!e.alive) { e.death = 1.f; continue; }
        const EnemyStats& st = statsOf(e);
        boss = boss || st.boss;
        e.shieldTurns = e.phaseTurns = e.poisonTurns = e.burnTurns = e.weakTurns = 0;
        e.stunned = e.frozen = e.graveMarked = e.summoned = false;
        e.shadowHits = 0;
        e.flash = e.lunge = e.knock = e.death = e.actionMotion = 0.f;
        e.hitDelay = -1.f;
        e.shownHp = e.ghostHp = static_cast<float>(e.hp);
        for (int& c : e.cd) c = st.boss ? 1 : randInt(0, 1);
        e.intent = Intent::Attack;
        if (!st.boss) chooseIntent(i);
    }
    aimFoes();
    if (kingActive) contextTip(TipCommand, "Command: choose a target and an attack. Watch: let the game direct your defenders.");
    else if (std::any_of(foes().begin(), foes().end(), [](const Enemy& e) { return e.alive && e.intent == Intent::Heavy; }))
        contextTip(TipHeavy, "Watch enemy intentions. Defend before a heavy hit.");
    // Battle poses of the monsters in this fight (the others are freed).
    unsigned poseKinds = 0;
    for (int i = 0; i < foeCount(); ++i) {
        const EnemyKind kind = foes()[i].kind;
        poseKinds |= 1u << monsterPoseSlot(kind);
        if (kind == EnemyKind::Dragon) poseKinds |= 1u << MAGMA_POSES;              // its second form
        if (kind == EnemyKind::Queen && !kingActive)                                 // the Demon King joins her
            poseKinds |= 1u << monsterPoseSlot(EnemyKind::DemonKing);
    }
    g_art.loadMonsterPoses(poseKinds);
    targetIdx = firstAlive();
    shownHeroHp = ghostHeroHp = static_cast<float>(hero.hp);
    {   // Demon King mode: invasion music in the rooms, the full throne version at the throne
        Track track = boss ? Track::Boss : Track::Battle;
        if (kingActive) track = king.slots[king.room].type == KingRoom::Throne ? Track::KingThrone : Track::KingInvasion;
        else if (std::any_of(foes().begin(), foes().end(), [](const Enemy& f) { return f.kind == EnemyKind::Queen; }))
            track = std::any_of(foes().begin(), foes().end(), [](const Enemy& f) { return f.kind == EnemyKind::Queen && f.phase2; })
                    ? Track::QueenRage : Track::Queen;
        audio.playTrack(track);
    }
    const Enemy& lead = foes()[targetIdx];
    if (lead.kind == EnemyKind::Queen) {
        addLog(T("The Demon Queen rises from her throne!"));
        audio.play(Sfx::Roar);
        addShake(10.f);
        zoom = 1.f;
    } else if (lead.kind == EnemyKind::Dragon) {
        addLog(T("The Red Dragon awakens, smoke curling from its jaws!"));
        audio.play(Sfx::Roar);
        addShake(12.f);
        zoom = 1.f;
    } else {
        int alive = 0;
        for (const Enemy& e : foes()) if (e.alive) ++alive;
        addLog(alive > 1 ? F("A group of {0} monsters attacks!", alive) : F("{0} attacks!", foeName(lead)));
        audio.play(Sfx::Encounter, 70.f);
    }
}

// ---------- Numbers ----------
int Game::heroAttackPower() const {
    float a = static_cast<float>(hero.atk) * (shrineCurse ? 0.9f : 1.f) * (battleBlessing == BossBlessing::Might ? 1.2f : 1.f);
    if (heroRaging()) a *= hasPerk(2, 1) ? 1.7f : 1.5f;
    if (hero.weakTurns > 0) a *= 0.7f;
    return static_cast<int>(a);
}

int Game::heroSpellPower() const {
    float a = static_cast<float>(hero.mag) * (battleBlessing == BossBlessing::Might ? 1.2f : 1.f);
    if (hero.weakTurns > 0) a *= 0.7f;
    return static_cast<int>(a);
}

float Game::heroCritMultiplier(bool magic) const {
    if (magic) return 1.5f;
    if (hero.cls == ClassType::Rogue) return 1.45f;
    if (hero.cls == ClassType::Samurai) return hasPerk(2, 0) ? 2.f : 1.8f;
    if (hero.cls == ClassType::Archer && hasPerk(1, 1)) return 2.f;
    return 1.6f;
}

int Game::heroDef() const { return hero.sunderTurns > 0 ? hero.def / 2 : hero.def; }
int Game::heroMr() const { return hero.mr; }
int Game::effDef(const Enemy& e) const { return std::min(e.def, std::numeric_limits<int>::max() - 8) + (e.shieldTurns > 0 ? 8 : 0); }
int Game::effMr(const Enemy& e) const { return e.mr; }

// Chance that a weapon attack misses (bats are evasive, a flying dragon is hard to reach).
int Game::enemyEvasion(const Enemy& e) const {
    return statsOf(e).dodge + e.dodgeBonus;
}

float Game::elemMul(const Enemy& e, Elem el) const {
    const EnemyStats& st = statsOf(e);
    if (st.weak & bit(el)) return 1.5f;
    if (st.resist & bit(el)) return 0.5f;
    return 1.f;
}

// Rolls one hero hit against foe fi and shows it. Returns the damage (0 = missed).
int Game::heroHit(int fi, float mult, Elem el, float delay, bool sound, bool magic, bool canCrit, int flat, int defensePierce) {
    if (fi < 0 || fi >= foeCount()) return 0;
    Enemy& e = foes()[fi];
    if (!e.alive || e.hp <= 0) return 0;
    const sf::Vector2f p = foeBase(fi) + sf::Vector2f(0.f, -16.f * foeScale(fi));
    if (!magic && chance(enemyEvasion(e))) {
        floatText(p, T("MISS"), sf::Color(200, 200, 200), 20, delay);
        if (sound) playLater(Sfx::Whiff, delay + 0.05f);
        return 0;
    }
    bool crit = false;
    if (canCrit) {
        // The Rogue's opening Stab and Shadowstep add +30% crit chance (no longer a sure crit).
        // The Vampire Lord's curse on a Rogue removes that bonus and cuts crit chance by a quarter.
        const bool rogue = hero.cls == ClassType::Rogue;
        const bool cursedRogue = rogue && hero.critCurseTurns > 0;
        const bool rogueBonus = rogue && !cursedRogue && (hero.nextCrit || (hero.firstHit && mult == 1.f));
        const int critChance = std::min(100, (cursedRogue ? hero.crit * 3 / 4 : hero.crit) + (rogueBonus ? ROGUE_OPENING_CRIT : 0));
        crit = (!rogue && hero.nextCrit) || chance(critChance);
        hero.nextCrit = false;
        hero.firstHit = false;
    }
    if (crit && e.shadowHits > 0) {   // Blade Shadow: the Vampire Lord slips every critical hit
        floatText(p, T("CRIT DODGED"), sf::Color(235, 90, 120), 20, delay);
        if (sound) playLater(Sfx::Dodge, delay + 0.05f);
        return 0;
    }
    float a = (magic ? heroSpellPower() : heroAttackPower()) * mult + flat;
    if (hero.awakened && !kingActive) a *= AWAKEN_DAMAGE;
    if (awakeActive()) {   // awakened perks (no random rolls, so normal battles stay the same)
        if (skillCasting && awakePerk(AP_SKILL) > 0) a *= 1.15f;
        if (skillCasting && awakePerk(castingSkill == 0 ? AP_SKILL1 : AP_SKILL2) > 0) a *= 1.3f;
        if (basicCasting && awakePerk(AP_BASIC) > 0) a *= 1.25f;
        if (awakePerk(AP_EXECUTE) > 0 && e.hp * 10LL < e.maxHp * 3LL) a *= 1.3f;
        if (openerReady) { a *= 1.5f; openerReady = false; }
        if (crit && awakePerk(AP_CRITDMG) > 0) a *= 1.3f;
    }
    if (crit) a *= heroCritMultiplier(magic);
    if (!magic && e.phaseTurns > 0) a *= 0.4f;     // a phased wraith barely feels weapons
    if (hero.cls == ClassType::Swordsman && hasPerk(2, 0) && e.hp * 10LL < e.maxHp * 3LL) a *= 1.5f;
    if (hero.cls == ClassType::Archer && hasPerk(2, 0) && e.poisonTurns > 0) a *= 1.25f;
    if (hero.cls == ClassType::Mage && hasPerk(2, 0) && magic) a *= 1.25f;
    const float em = elemMul(e, el);
    int defense = magic ? effMr(e) : effDef(e);
    if (!magic && hero.cls == ClassType::Lancer) defensePierce = std::max(defensePierce, hasPerk(2, 0) ? 45 : 25);
    defense = static_cast<int>(defense * (100LL - defensePierce) / 100);
    int dmg = std::max(1, static_cast<int>(dmgTo(a, defense) * em));
    dmg = kingAbsorbAwakeningWard(fi, kingActive ? kingReduceSkillDamage(dmg) : dmg);
    const int dealt = std::min(e.hp, reduceQueenDamage(e, dmg));
    e.hp -= dealt;
    kingAwakeningThreshold(e);
    kingReflect(fi, dealt);
    hero.stats.bestHit = std::max(hero.stats.bestHit, dealt);
    if (dealt >= 300) unlock(ACH_BIG_HIT);
    if (awakePerk(AP_LIFESTEAL) > 0 && dealt > 0 && hero.hp > 0) hero.hp = std::min(hero.maxHp, hero.hp + std::max(1, dealt / 10));
    sf::Color col = el == E_PHYS ? sf::Color::White : ELEM_COLORS[el];
    std::string s = std::to_string(dealt);
    if (crit) { s = F("CRIT {0}!", dealt); col = sf::Color(255, 220, 60); }
    floatText(p, s, col, crit ? 28 : 22, delay, crit);
    if (em > 1.f) floatText(p + sf::Vector2f(0.f, -26.f), T("WEAK!"), ELEM_COLORS[el], 14, delay + 0.05f);
    if (em < 1.f) floatText(p + sf::Vector2f(0.f, -26.f), T("resists"), sf::Color(170, 170, 170), 13, delay + 0.05f);
    if (sound) {   // the weapon or spell lands; a crit adds a short snap, the foe's body answers
        playLater(heroImpactSfx(hero.cls, el, magic), delay + 0.05f);
        if (crit) cueLater(Sfx::CritLayer, delay + 0.05f, 75.f);
        cueLater(heroElementLayerSfx(el, magic), delay + 0.07f, 50.f);
        cueLater(foeHurtSfx(e.kind), delay + 0.1f, 55.f);
    }
    hitFx(fi, crit ? 10.f : 4.f, delay, crit || em > 1.f);
    if (e.hp > 0 && hero.cls == ClassType::Tamer && tameableEnemy(e)) tameEnemy(fi, false);
    return dealt;
}

// Schedules the visual part of a hit (flash, knock-back, sparks) for when it lands.
void Game::hitFx(int fi, float strength, float delay, bool heavy) {
    Enemy& e = foes()[fi];
    e.hitDelay = std::max(0.001f, delay);
    e.hitStrength = std::max(e.hitStrength, strength);
    e.hitHeavy = e.hitHeavy || heavy;
}

void Game::shoot(ProjKind k, int fi, float delay, float dur) {
    const sf::Vector2f to = foeBase(fi) + sf::Vector2f(-10.f, randFloat(-20.f, 10.f));
    projectiles.push_back(Projectile{heroEffectOrigin() + sf::Vector2f(30, -10), to, 0.f, dur, delay, k});
}

void Game::stunEnemy(int fi, bool frozen, float delay) {
    Enemy& e = foes()[fi];
    if (!e.alive) return;
    (frozen ? e.frozen : e.stunned) = true;
    floatText(foeBase(fi) + sf::Vector2f(0, -30.f * foeScale(fi)), frozen ? T("FROZEN") : T("STUNNED"),
              frozen ? sf::Color(150, 230, 255) : sf::Color(150, 200, 255), 18, delay);
    if (e.intent == Intent::Heavy) addLog(T("Its attack is interrupted!"));
}

void Game::killCheck(int fi, float delay) {
    if (fi >= 0 && fi < foeCount() && foes()[fi].alive && foes()[fi].hp <= 0) onFoeDeath(fi, delay);
}

// ---------- Hero actions ----------
void Game::basicAttack() {
    struct BasicFlag { bool& f; explicit BasicFlag(bool& b) : f(b) { f = true; } ~BasicFlag() { f = false; } } basic(basicCasting);
    const int fi = targetIdx;
    Enemy& e = foes()[fi];
    const std::string name = foeName(e);
    if (hero.cls == ClassType::MartialArtist) classCombat.crane = false;
    if (hero.cls == ClassType::Runesmith) classCombat.strikeRunes = std::min(2, classCombat.strikeRunes + 1);
    switch (hero.cls) {
        case ClassType::Necromancer: {
            setPose(Pose::Cast, 0.43f);
            shoot(ProjKind::DarkOrb, fi, 0.08f, 0.24f);
            playLater(Sfx::BoneWhisper, 0.08f);
            const int hit = heroHit(fi, 0.8f, E_DARK, 0.32f, true, true);
            if (hit > 0) e.graveMarked = true;
            addLog(F("Grave Touch deals {0} damage and marks the foe.", hit));
            break;
        }
        case ClassType::Mage: {
            setPose(Pose::Cast, 0.4f);
            shoot(ProjKind::Arcane, fi, 0.f, 0.2f);
            audio.play(Sfx::ArcaneCast, 70.f);
            const int d = heroHit(fi, 0.8f, E_ARCANE, 0.2f, true, true);
            if (hasPerk(1, 0))
                for (int j = 0; j < foeCount(); ++j)
                    if (j != fi && foes()[j].alive) {
                        shoot(ProjKind::Arcane, j, 0.12f, 0.2f);
                        heroHit(j, 0.5f, E_ARCANE, 0.32f, false, true, false);
                    }
            addLog(F("Arcane Bolt hits {0} for {1}.", name, d));
            break;
        }
        case ClassType::Archer: {
            setPose(Pose::Shoot, 0.45f);
            shoot(ProjKind::Arrow, fi, 0.12f, 0.22f);
            playLater(Sfx::BowRelease, 0.12f);
            cueLater(Sfx::ArrowWhistle, 0.15f, 45.f);
            const int d = heroHit(fi, 1.f, E_PHYS, 0.34f);
            if (d > 0) addLog(F("You hit {0} for {1}.", name, d));
            else addLog(F("{0} evades your attack!", name));
            if (d > 0 && hasPerk(1, 0) && chance(20)) stunEnemy(fi, false, 0.4f);
            break;
        }
        default: {
            heroLunge = 0.4f;
            const bool rogue = hero.cls == ClassType::Rogue;
            const bool thrust = rogue || hero.cls == ClassType::Lancer;
            setPose(thrust ? Pose::Stab : Pose::Swing, 0.4f);
            const Elem el = hero.cls == ClassType::Paladin ? E_HOLY : E_PHYS;
            const sf::Vector2f at = foeBase(fi) + sf::Vector2f(-10.f, -8.f * foeScale(fi));
            fx(thrust ? FxKind::Thrust : FxKind::Slash, at, el == E_HOLY ? sf::Color(255, 240, 160) : sf::Color(255, 255, 255),
               0.25f, 0.16f, 1.f, randFloat(-20.f, 20.f));
            const float mult = hero.cls == ClassType::Paladin ? 1.15f : 1.f;
            const int d = heroHit(fi, mult, el, 0.18f);
            if (d > 0 && hero.cls == ClassType::Spellblade)
                hero.mp = std::min(hero.maxMp, hero.mp + (hasPerk(1, 0) ? 4 : 2));
            if (d > 0) addLog(F("You hit {0} for {1}.", name, d));
            else addLog(F("{0} evades your attack!", name));
            if (rogue && d > 0 && e.alive) {
                if (chance(hasPerk(0, 1) ? 60 : 25) && e.hp > 0) {
                    e.poisonTurns = 3;
                    e.poisonDmg = 3 + hero.attr[DEX] / 2;
                    floatText(foeBase(fi) + sf::Vector2f(0, -40.f * foeScale(fi) / 2.f), T("POISONED"), sf::Color(150, 255, 90), 14, 0.35f);
                }
                if (!e.stolen && (hasPerk(1, 0) || chance(50))) {
                    e.stolen = true;
                    const int g = (3 + depth * 2) * (hasPerk(1, 0) ? 3 : 1);
                    gainGold(g);
                    floatText(heroEffectOrigin() + sf::Vector2f(0, -80), F("+{0} gold", g), sf::Color(255, 215, 80), 16, 0.3f);
                    playLater(Sfx::Coin, 0.3f);
                    if (hasPerk(1, 0) && chance(12)) {
                        ++hero.cons[C_POTION];
                        addLog(T("You lift a potion from its belt!"));
                    }
                }
            }
            audio.play(heroSwingSfx(hero.cls), 60.f);
            break;
        }
    }
}

// Uses one of the two class skills. Returns false if nothing happened.
bool Game::useSkill(int idx) {
    const int fi = targetIdx;
    Enemy& e = foes()[fi];
    const std::string name = foeName(e);
    const float sc = foeScale(fi);
    const sf::Vector2f at = foeBase(fi) + sf::Vector2f(-10.f, -8.f * sc);
    const bool aw = hero.awakened && !kingActive;   // awakened heroes use stronger versions (AWAKEN_SKILLS)
    struct CastFlag { bool& f; explicit CastFlag(bool& b) : f(b) { f = true; } ~CastFlag() { f = false; } } casting(skillCasting);
    castingSkill = idx;
    switch (hero.cls) {
        case ClassType::Swordsman:
            if (idx == 0) {
                heroLunge = 0.4f;
                setPose(Pose::Heavy, 0.55f, true);
                fx(FxKind::Slash, at, sf::Color(140, 200, 255), 0.35f, 0.2f, 1.6f, -30.f);
                const int d = heroHit(fi, 2.f, E_PHYS, 0.22f);
                burst(foeBase(fi), 24, sf::Color(140, 190, 255), 100.f, 300.f, 2.f, 4.f, 0.5f, 0.f, true);
                std::string msg = d > 0 ? F("POWER STRIKE! {0} damage.", d) : std::string(T("Power Strike misses!"));
                if (d > 0 && e.hp > 0 && (aw || chance(hasPerk(0, 0) ? 75 : 40))) { stunEnemy(fi, false, 0.3f); msg += " " + std::string(T("Stunned!")); }
                if (hasPerk(1, 0))
                    for (int j = 0; j < foeCount(); ++j)
                        if (j != fi && foes()[j].alive) {
                            fx(FxKind::Slash, foeBase(j) + sf::Vector2f(-10.f, -8.f * foeScale(j)), sf::Color(140, 200, 255), 0.3f, 0.3f, 1.2f, 20.f);
                            heroHit(j, 0.85f, E_PHYS, 0.3f, false, false, false);
                        }
                addLog(msg);
                audio.play(Sfx::SwordSwing);
            } else {
                const int before = hero.hp;
                hero.hp = std::min(hero.maxHp, hero.hp + hero.maxHp * ((hasPerk(0, 1) ? 40 : 25) + (aw ? 15 : 0)) / 100);
                hero.poisonTurns = hero.burnTurns = hero.weakTurns = hero.sunderTurns = 0;
                if (aw) { hero.barrier = std::max(hero.barrier, hero.maxHp * 15 / 100); hero.barrierTurns = 2; }
                // battleAction deducts the skill cost after it resolves.
                hero.mp = std::min(hero.maxMp + skillCost(1), hero.mp + 12);
                setPose(Pose::Cast, 0.6f, true);
                addLog(F("RALLY! +{0} HP, ailments cured.", hero.hp - before));
                floatText(heroEffectOrigin() + sf::Vector2f(0, -70), "+" + std::to_string(hero.hp - before), sf::Color(110, 255, 120), 22);
                fx(FxKind::Beam, heroEffectOrigin(), sf::Color(255, 230, 140), 0.7f, 0.f, 1.f);
                burst(heroEffectOrigin(), 34, sf::Color(255, 230, 140), 30.f, 120.f, 2.f, 4.f, 1.f, -80.f, true);
                audio.play(Sfx::Heal);
            }
            return true;
        case ClassType::Archer:
            if (idx == 0) {
                setPose(Pose::Shoot, 0.7f, true);
                const int arrows = (hasPerk(0, 0) ? 5 : 3) + (aw ? 2 : 0);
                int total = 0;
                std::vector<int> alive;
                for (int j = 0; j < foeCount(); ++j) if (foes()[j].alive) alive.push_back(j);
                for (int i = 0; i < arrows; ++i) {
                    const int j = i == 0 ? fi : alive[randInt(0, static_cast<int>(alive.size()) - 1)];
                    const float delay = 0.1f + 0.11f * i;
                    shoot(ProjKind::Arrow, j, delay, 0.22f);
                    total += heroHit(j, i == 0 ? 0.8f : 0.6f, E_PHYS, delay + 0.22f, true, false, i == 0);
                    playLater(Sfx::BowRelease, delay);
                    cueLater(Sfx::ArrowWhistle, delay + 0.03f, 35.f);
                }
                addLog(F("VOLLEY! {0} arrows deal {1} damage.", arrows, total));
            } else {
                setPose(Pose::Shoot, 0.45f, true);
                shoot(ProjKind::Venom, fi, 0.12f, 0.25f);
                playLater(Sfx::BowRelease, 0.12f);
                cueLater(Sfx::ArrowWhistle, 0.15f, 45.f);
                const int d = heroHit(fi, 1.f, E_PHYS, 0.37f);
                if (d > 0 && e.hp > 0) {
                    const bool deadly = hasPerk(0, 1);
                    e.poisonTurns = deadly ? 6 : 4;
                    e.poisonDmg = (3 + hero.attr[DEX]) * (deadly ? 3 : 2) / 2;
                    addLog(F("VENOM ARROW! {0} damage, {1} is poisoned.", d, name));
                    floatText(foeBase(fi) + sf::Vector2f(0, -30.f * sc), T("POISONED"), sf::Color(150, 255, 90), 16, 0.4f);
                    playLater(Sfx::Bubble, 0.4f);
                    if (aw)   // the venom spreads to every other foe
                        for (int j = 0; j < foeCount(); ++j)
                            if (j != fi && foes()[j].alive) {
                                foes()[j].poisonTurns = std::max(foes()[j].poisonTurns, e.poisonTurns);
                                foes()[j].poisonDmg = std::max(foes()[j].poisonDmg, e.poisonDmg / 2);
                                floatText(foeBase(j) + sf::Vector2f(0, -30.f * foeScale(j)), T("POISONED"), sf::Color(150, 255, 90), 14, 0.5f);
                            }
                } else {
                    addLog(T("The venom arrow misses!"));
                }
            }
            return true;
        case ClassType::Berserker:
            if (idx == 0) {
                const int cost = std::max(1, hero.maxHp * (aw ? 5 : 10) / 100);
                if (hero.hp <= cost) {
                    addLog(T("You are too weak to use Frenzy!"));
                    audio.play(Sfx::Error);
                    return false;
                }
                hero.hp -= cost;
                heroFlash = 0.15f;
                heroLunge = 0.4f;
                setPose(Pose::Heavy, 0.55f, true);
                floatText(heroEffectOrigin() + sf::Vector2f(0, -60), "-" + std::to_string(cost), sf::Color(255, 120, 100), 16);
                int total = 0;
                if (hasPerk(1, 0)) {
                    for (int j = 0; j < foeCount(); ++j)
                        if (foes()[j].alive) {
                            fx(FxKind::Slash, foeBase(j) + sf::Vector2f(-10.f, -8.f * foeScale(j)), sf::Color(255, 90, 60), 0.35f, 0.2f + 0.05f * j, 1.5f, 40.f);
                            total += heroHit(j, j == fi ? 1.9f : 1.05f, E_PHYS, 0.22f + 0.05f * j, true, false, j == fi);
                        }
                } else {
                    fx(FxKind::Slash, at, sf::Color(255, 90, 60), 0.35f, 0.2f, 1.7f, 40.f);
                    total = heroHit(fi, 2.15f, E_PHYS, 0.22f);
                }
                burst(foeBase(fi), 30, sf::Color(255, 80, 50), 100.f, 320.f, 2.f, 4.5f, 0.55f, 200.f, true);
                std::string msg = F("FRENZY! You bleed {0} and deal {1}.", cost, total);
                if ((hasPerk(0, 0) || aw) && total > 0) {
                    const int heal = std::min({total / 4, hero.maxHp / 5, hero.maxHp - hero.hp});
                    hero.hp = std::min(hero.maxHp, hero.hp + heal);
                    floatText(heroEffectOrigin() + sf::Vector2f(20, -80), "+" + std::to_string(heal), sf::Color(110, 255, 120), 18, 0.4f);
                }
                addLog(msg);
                audio.play(Sfx::Roar, 60.f);
                cueLater(Sfx::AxeSwing, 0.1f, 75.f);
            } else {
                const bool all = hasPerk(1, 1) || aw;
                for (int j = 0; j < foeCount(); ++j) {
                    if (!foes()[j].alive || (!all && j != fi)) continue;
                    foes()[j].weakTurns = (all ? 4 : 3) + (aw ? 1 : 0);
                    floatText(foeBase(j) + sf::Vector2f(0, -30.f * foeScale(j)), T("WEAKENED"), sf::Color(255, 170, 90), 18);
                }
                addLog(all ? std::string(T("WAR CRY! Every foe cowers (-30% damage).")) : F("WAR CRY! {0} cowers (-30% damage).", name));
                setPose(Pose::Block, 0.5f, true);
                for (int k = 0; k < 3; ++k) fx(FxKind::Ring, heroEffectOrigin(), sf::Color(255, 120, 60), 0.6f, k * 0.12f, 1.5f + k * 0.5f);
                burst(heroEffectOrigin(), 30, sf::Color(255, 120, 60), 60.f, 200.f, 2.f, 4.f, 0.7f, 0.f, true);
                addShake(8.f);
                audio.play(Sfx::Roar);
            }
            return true;
        case ClassType::Mage:
            fx(FxKind::Rune, heroEffectOrigin() + sf::Vector2f(0.f, 58.f), idx == 0 ? sf::Color(255, 140, 60) : sf::Color(150, 220, 255), 0.7f);
            setPose(Pose::Cast, 0.55f, true);
            if (idx == 0) {
                shoot(ProjKind::Fireball, fi, 0.15f, 0.3f);
                audio.play(Sfx::MageCharge);
                cueLater(Sfx::FireLaunch, 0.15f, 80.f);
                const int d = heroHit(fi, 1.65f, E_FIRE, 0.45f, true, true);
                if (d > 0 && e.hp > 0) {   // a crit the Vampire Lord dodges does not burn
                    e.burnTurns = 3;
                    e.burnDmg = (3 + hero.mag / 5) * (hasPerk(0, 0) ? 2 : 1);
                    floatText(foeBase(fi) + sf::Vector2f(0, -30.f * sc), T("BURNING"), sf::Color(255, 150, 60), 16, 0.5f);
                }
                for (int j = 0; j < foeCount(); ++j)
                    if (j != fi && foes()[j].alive) {
                        const int splash = heroHit(j, 0.5f, E_FIRE, 0.5f, false, true, false);
                        if (aw && splash > 0 && foes()[j].hp > 0) {   // awakened: the blast sets everyone on fire
                            foes()[j].burnTurns = 3;
                            foes()[j].burnDmg = (3 + hero.mag / 5) * (hasPerk(0, 0) ? 2 : 1);
                        }
                    }
                addShake(8.f);
                addLog(F("FIREBALL! {0} damage, {1} is burning.", d, name));
            } else {
                shoot(ProjKind::Frost, fi, 0.15f, 0.25f);
                audio.play(Sfx::MageCharge);
                cueLater(Sfx::Frost, 0.15f, 75.f);
                const int d = heroHit(fi, 1.3f, E_FROST, 0.4f, true, true);
                fx(FxKind::Shards, foeBase(fi) + sf::Vector2f(0.f, 20.f * sc), sf::Color(170, 230, 255), 0.6f, 0.4f, sc / 3.f);
                std::string msg = F("FROST LANCE! {0} damage.", d);
                if (d > 0 && e.hp > 0 && (aw || chance(hasPerk(0, 1) ? 70 : 45))) { stunEnemy(fi, true, 0.45f); msg += " " + std::string(T("Frozen solid!")); }
                addLog(msg);
            }
            return true;
        case ClassType::Rogue:
            if (idx == 0) {
                heroLunge = 0.4f;
                setPose(Pose::Stab, 0.4f, true);
                const bool weak = aw || e.stunned || e.frozen || e.poisonTurns > 0;
                const float mult = weak ? (hasPerk(0, 0) ? 3.1f : 2.5f) : 1.55f;
                fx(FxKind::Thrust, at, weak ? sf::Color(255, 90, 90) : sf::Color(255, 255, 255), 0.3f, 0.18f, 1.5f);
                const int d = heroHit(fi, mult, E_PHYS, 0.2f);
                if (hasPerk(2, 0))
                    for (int j = 0; j < foeCount(); ++j)
                        if (j != fi && foes()[j].alive) {
                            shoot(ProjKind::Dagger, j, 0.1f, 0.18f);
                            heroHit(j, 0.65f, E_PHYS, 0.28f, false, false, false);
                        }
                addLog(weak ? F("BACKSTAB! A vicious {0} damage.", d) : F("BACKSTAB! {0} damage.", d));
                audio.play(Sfx::DaggerSwish);
            } else {
                hero.smokeTurns = 2;
                if (hasPerk(1, 1)) hero.nextCrit = true;
                if (aw)   // awakened: the smoke is poisonous
                    for (int j = 0; j < foeCount(); ++j)
                        if (foes()[j].alive) {
                            foes()[j].poisonTurns = std::max(foes()[j].poisonTurns, 3);
                            foes()[j].poisonDmg = std::max(foes()[j].poisonDmg, 3 + hero.attr[DEX] / 2);
                            floatText(foeBase(j) + sf::Vector2f(0, -30.f * foeScale(j)), T("POISONED"), sf::Color(150, 255, 90), 14, 0.4f);
                        }
                if (hasPerk(1, 0) && !e.stolen) {
                    e.stolen = true;
                    const int gold = (3 + depth * 2) * 3;
                    gainGold(gold);
                    addLog(F("+{0} gold", gold));
                    playLater(Sfx::Coin, 0.3f);
                }
                setPose(Pose::Block, 0.4f, true);
                for (int k = 0; k < 40; ++k)
                    particles.push_back(Particle{heroEffectOrigin() + sf::Vector2f(randFloat(-60, 60), randFloat(-50, 50)),
                                                 {randFloat(-25, 25), randFloat(-30, 5)}, 1.6f, 1.6f, randFloat(10.f, 22.f), 0.f, 0.95f,
                                                 sf::Color(150, 150, 165, 120), false});
                addLog(T("SMOKE BOMB! You vanish into the smoke."));
                audio.play(Sfx::Smoke);
            }
            return true;
        case ClassType::Paladin:
            if (idx == 0) {
                setPose(Pose::Heavy, 0.55f, true);
                const bool all = hasPerk(0, 0) || aw;
                int total = 0;
                for (int j = 0; j < foeCount(); ++j) {
                    if (!foes()[j].alive || (!all && j != fi)) continue;
                    fx(FxKind::Beam, foeBase(j) + sf::Vector2f(0.f, 20.f * foeScale(j)), sf::Color(255, 240, 160), 0.6f, 0.15f, foeScale(j) / 3.f);
                    const float mult = j == fi ? (hero.barrier > 0 ? 1.9f : 1.65f) : 0.7f;
                    const int hybrid = (heroAttackPower() + heroSpellPower()) / 2;
                    const int bonus = static_cast<int>(hybrid * mult) - heroSpellPower();
                    const int d = heroHit(j, 1.f, E_HOLY, 0.3f, j == fi, true, j == fi, bonus);
                    total += d;
                    if (d > 0 && hasPerk(1, 1) && chance(35)) stunEnemy(j, false, 0.4f);
                }
                const int heal = std::min({total * (hasPerk(0, 1) ? 60 : 35) / 100, hero.maxHp / 4, hero.maxHp - hero.hp});
                hero.hp = std::min(hero.maxHp, hero.hp + heal);
                if (heal > 0) floatText(heroEffectOrigin() + sf::Vector2f(0, -70), "+" + std::to_string(heal), sf::Color(110, 255, 120), 20, 0.4f);
                addLog(F("HOLY SMITE! {0} damage, you heal {1}.", total, heal));
                audio.play(Sfx::Holy);
                cueLater(Sfx::MaceHit, 0.33f, 60.f);
            } else {
                hero.barrier = hero.maxHp * ((hasPerk(1, 0) ? 50 : 30) + (aw ? 15 : 0)) / 100;
                hero.barrierTurns = 2;
                hero.poisonTurns = hero.burnTurns = hero.weakTurns = hero.sunderTurns = 0;
                if (aw) {   // awakened: the shield also heals
                    const int heal = std::min(hero.maxHp * 15 / 100, hero.maxHp - hero.hp);
                    hero.hp += heal;
                    if (heal > 0) floatText(heroEffectOrigin() + sf::Vector2f(0, -70), "+" + std::to_string(heal), sf::Color(110, 255, 120), 20, 0.3f);
                }
                setPose(Pose::Cast, 0.6f, true);
                fx(FxKind::Bubble, heroEffectOrigin(), sf::Color(255, 230, 140), 0.7f, 0.f, 1.f);
                addLog(F("DIVINE SHIELD! It absorbs {0} damage.", hero.barrier));
                audio.play(Sfx::Holy);
                audio.play(Sfx::HolyChime, 60.f);
            }
            return true;
        case ClassType::Samurai:
            if (idx == 0) {
                heroLunge = 0.4f;
                setPose(Pose::Swing, 0.46f, true);
                fx(FxKind::Slash, at, info().color, 0.32f, 0.21f, 1.65f, -15.f);
                int hit = heroHit(fi, hasPerk(0, 0) ? 1.9f : 1.6f, E_PHYS, 0.22f);
                if (aw && e.alive && e.hp > 0) {   // awakened: a second, quicker cut
                    fx(FxKind::Slash, at, info().color, 0.28f, 0.42f, 1.4f, 25.f);
                    hit += heroHit(fi, 0.6f, E_PHYS, 0.42f, false, false, false);
                    cueLater(Sfx::KatanaCut, 0.47f, 65.f);
                }
                addLog(F("Iaijutsu deals {0} damage.", hit));
                playLater(Sfx::KatanaSlash, 0.18f);
            } else {
                hero.nextCrit = true;
                hero.barrier = hero.maxHp * ((hasPerk(0, 1) ? 25 : 15) + (aw ? 10 : 0)) / 100;
                hero.barrierTurns = 2;
                if (hasPerk(1, 1)) hero.poisonTurns = hero.burnTurns = hero.weakTurns = hero.sunderTurns = 0;
                setPose(Pose::Block, 0.55f, true);
                fx(FxKind::Bubble, heroEffectOrigin(), info().color, 0.65f);
                addLog(T("Still Mind: your next successful strike will crit."));
                audio.play(Sfx::Shield);
            }
            return true;
        case ClassType::Lancer: {
            const bool sweep = idx != 0;
            heroLunge = 0.4f;
            setPose(sweep ? Pose::Swing : Pose::Stab, 0.48f, true);
            int total = 0;
            for (int j = 0; j < foeCount(); ++j) {
                if (!foes()[j].alive || (!sweep && j != fi)) continue;
                const float power = sweep ? (j == fi ? 0.9f : hasPerk(0, 1) ? 0.85f : 0.65f)
                                          : (hasPerk(0, 0) ? 2.05f : 1.75f);
                const int hit = heroHit(j, power, E_PHYS, 0.24f, j == fi, false, j == fi, 0, aw && !sweep ? 50 : 0);
                total += hit;
                if (sweep && hit > 0 && (hasPerk(1, 1) || aw)) foes()[j].weakTurns = std::max(foes()[j].weakTurns, 2);
                fx(sweep ? FxKind::Slash : FxKind::Thrust,
                   foeBase(j) + sf::Vector2f(0.f, sweep ? 0.f : -8.f * foeScale(j)),
                   info().color, 0.33f, 0.21f, 1.4f, sweep ? 10.f : 0.f);
            }
            addLog(F(sweep ? "Sweeping Lance deals {0} damage." : "Skewer deals {0} damage.", total));
            playLater(sweep ? Sfx::LanceSweep : Sfx::SpearThrust, 0.18f);
            return true;
        }
        case ClassType::Spellblade:
            if (idx == 0) {
                heroLunge = 0.4f;
                setPose(Pose::Swing, 0.52f, true);
                const float power = 1.65f + (hasPerk(0, 0) ? 0.2f : 0.f) + (hero.barrier > 0 ? 0.3f : 0.f);
                const int hybrid = (heroAttackPower() + heroSpellPower()) / 2;
                const int bonus = static_cast<int>(hybrid * power) - heroSpellPower();
                fx(FxKind::Slash, at, ELEM_COLORS[E_ARCANE], 0.42f, 0.24f, 1.75f, -35.f);
                const int hit = heroHit(fi, 1.f, E_ARCANE, 0.26f, true, true, true, bonus);
                if (aw && hero.barrier <= 0) { hero.barrier = hero.maxHp * 15 / 100; hero.barrierTurns = 2; }   // awakened: the edge leaves a ward
                addLog(F("Arcane Edge deals {0} damage.", hit));
                cueLater(Sfx::SwordSwing, 0.1f, 70.f);
                playLater(Sfx::RuneHum, 0.22f);
                cueLater(Sfx::SwordHit, 0.31f, 60.f);
            } else {
                hero.barrier = hero.maxHp * ((hasPerk(0, 1) ? 35 : 25) + (aw ? 15 : 0)) / 100;
                hero.barrierTurns = 2;
                if (hasPerk(1, 1) || aw) hero.poisonTurns = hero.burnTurns = hero.weakTurns = hero.sunderTurns = 0;
                setPose(Pose::Cast, 0.55f, true);
                fx(FxKind::Rune, heroEffectOrigin(), ELEM_COLORS[E_ARCANE], 0.6f);
                fx(FxKind::Bubble, heroEffectOrigin(), ELEM_COLORS[E_ARCANE], 0.7f);
                addLog(F("Runic Ward absorbs {0} damage.", hero.barrier));
                audio.play(Sfx::Shield);
                audio.cue(Sfx::RuneHum, 60.f);
            }
            return true;
        case ClassType::MartialArtist:
            if (idx == 0) {
                const bool crane = classCombat.crane;
                heroLunge = 0.4f;
                setPose(Pose::Stab, 0.48f, true);
                const float power = crane ? 1.35f : hasPerk(0, 0) ? 2.1f : 1.85f;
                const int hit = heroHit(fi, power, E_PHYS, 0.24f);
                if ((crane || aw) && hit > 0) e.weakTurns = std::max(e.weakTurns, hasPerk(0, 1) ? 3 : 2);
                fx(FxKind::Impact, at, info().color, 0.33f, 0.24f);
                cueLater(Sfx::FistWhoosh, 0.1f, 70.f);
                addLog(F("Palm Strike deals {0} damage.", hit));
            } else {
                classCombat.counterReady = true;
                if (aw) { hero.barrier = std::max(hero.barrier, hero.maxHp * 20 / 100); hero.barrierTurns = 2; }
                setPose(Pose::Block, 0.5f, true);
                fx(FxKind::Ring, heroEffectOrigin(), info().color, 0.52f);
                addLog(T("Flowing Counter is ready."));
                audio.play(Sfx::Shield);
            }
            return true;
        case ClassType::Necromancer:
            if (idx == 0 && classCombat.skeletonTurns > 0) {
                addLog(T("You already have a skeleton."));
                audio.play(Sfx::Error);
                return false;
            }
            if (idx == 1 && classCombat.skeletonTurns > 0) {
                classCombat.skeletonTurns = 0;
                hero.barrier = hero.maxHp * ((hasPerk(1, 0) ? 45 : 35) + (aw ? 15 : 0)) / 100;
            } else {
                if (classCombat.bones == 0) {
                    addLog(T("You need a Bone charge."));
                    audio.play(Sfx::Error);
                    return false;
                }
                --classCombat.bones;
                if (idx == 0) classCombat.skeletonTurns = (hasPerk(0, 1) ? 4 : 3) + (aw ? 2 : 0);
                else hero.barrier = hero.maxHp * ((hasPerk(1, 0) ? 30 : 20) + (aw ? 15 : 0)) / 100;
            }
            setPose(idx == 0 ? Pose::Cast : Pose::Block, 0.55f, true);
            if (idx == 0) {
                fx(FxKind::Rune, SKELETON_STAGE_POS + sf::Vector2f(0.f, 28.f), info().color, 0.7f);
                addLog(T("A skeleton rises to fight for you."));
                audio.play(Sfx::BoneRise);
            } else {
                hero.barrierTurns = 2;
                fx(FxKind::Bubble, heroEffectOrigin(), info().color, 0.65f);
                addLog(F("Bone Ward absorbs {0} damage.", hero.barrier));
                audio.play(Sfx::Shield);
            }
            return true;
        case ClassType::Runesmith:
            if (idx == 0) {
                const int runes = classCombat.strikeRunes + (aw ? 1 : 0);   // awakened: one free rune
                classCombat.strikeRunes = 0;
                heroLunge = 0.4f;
                setPose(Pose::Heavy, 0.52f, true);
                const float power = 1.15f + runes * (hasPerk(0, 1) ? 0.45f : 0.30f);
                const int pierce = runes * (hasPerk(0, 0) ? 35 : 25);
                const int hit = heroHit(fi, power, E_PHYS, 0.26f, true, false, true, 0, pierce);
                fx(FxKind::Impact, at, info().color, 0.4f, 0.26f);
                cueLater(Sfx::HammerSwing, 0.08f, 70.f);
                playLater(Sfx::RuneHum, 0.26f);
                addLog(F("Rune Break deals {0} damage.", hit));
            } else {
                const int percent = 10 + 10 * classCombat.guardRunes + (hasPerk(1, 1) ? 10 : 0) + (aw ? 20 : 0);
                classCombat.guardRunes = 0;
                classCombat.mirrorPercent = hasPerk(1, 0) ? 75 : 50;
                hero.barrier = hero.maxHp * percent / 100;
                hero.barrierTurns = 2;
                setPose(Pose::Block, 0.55f, true);
                fx(FxKind::Bubble, heroEffectOrigin(), info().color, 0.65f);
                addLog(F("Mirror Sigil absorbs {0} damage.", hero.barrier));
                audio.play(Sfx::Shield);
                audio.cue(Sfx::RuneHum, 60.f);
            }
            return true;
        case ClassType::Tamer:
            if (idx == 0) {
                if (!tameEnemy(fi, true)) {
                    addLog(T("Tame only works on a weakened Slime, Bat, Skeleton or Lizard, with a free companion slot."));
                    audio.play(Sfx::Error);
                    return false;
                }
                setPose(Pose::Cast, 0.55f, true);
                fx(FxKind::Rune, at, sf::Color(130, 220, 150), 0.55f, 0.12f);
                return true;
            }
            if (mercsAlive() == 0) { addLog(T("You need a living pet for Pack Command.")); audio.play(Sfx::Error); return false; }
            petCommand = true;
            setPose(Pose::Cast, 0.5f, true);
            fx(FxKind::Rune, heroEffectOrigin(), sf::Color(130, 220, 150), 0.55f, 0.12f);
            addLog(T("Pack Command! Your pets attack together."));
            audio.cue(Sfx::Roar, 60.f);
            return true;
        case ClassType::Count:
            break;
    }
    return false;
}

int Game::bombPower(bool primary) const {
    const int power = 16 + depth * 3;
    return primary ? power : power * 3 / 5;
}

void Game::useConsumable(int c) {
    switch (c) {
        case C_POTION: {
            if (potionTarget >= 0 && potionTargetOk(potionTarget)) {   // a companion drinks it; a potion can revive a pet
                Merc& m = mercs[potionTarget];
                const int before = m.hp;
                if (m.down && m.isPet()) { m.down = false; m.hp = std::max(1, mercStats(m).maxHp / 2); }
                else m.hp = std::min(mercStats(m).maxHp, m.hp + mercPotionHeal(potionTarget));
                const sf::Vector2f at = MERC_STAGE_POS[potionTarget] + sf::Vector2f(0.f, -70.f);
                addLog(F("{0} drinks a potion (+{1} HP).", companionName(potionTarget), m.hp - before));
                floatText(at, "+" + std::to_string(m.hp - before), sf::Color(110, 255, 120), 22);
                burst(at + sf::Vector2f(0.f, 70.f), 30, sf::Color(120, 255, 140), 20.f, 80.f, 2.f, 4.f, 1.f, -90.f, true);
                audio.play(Sfx::Heal);
                break;
            }
            const int before = hero.hp;
            const bool invader = kingActive && king.phase == KingPhase::Invasion;
            const int percent = king.defense28() ? 12 : KING_POTION_HEAL;
            const int heal = invader ? std::max(1, (hero.maxHp * percent + 99) / 100) : potionHeal();
            hero.hp = std::min(hero.maxHp, hero.hp + heal);
            addLog(invader ? F("{0} drinks a potion (+{1} HP).", T(info().name), hero.hp - before)
                           : F("You drink a potion (+{0} HP).", hero.hp - before));
            floatText(heroEffectOrigin() + sf::Vector2f(0, -70), "+" + std::to_string(hero.hp - before), sf::Color(110, 255, 120), 22);
            burst(heroEffectOrigin() + sf::Vector2f(0, 30), 30, sf::Color(120, 255, 140), 20.f, 80.f, 2.f, 4.f, 1.f, -90.f, true);
            audio.play(Sfx::Heal);
            break;
        }
        case C_ETHER: {
            const int before = hero.mp;
            hero.mp = std::min(hero.maxMp, hero.mp + 30);
            addLog(F("You drink an ether (+{0} {1}).", hero.mp - before, T(resName())));
            floatText(heroEffectOrigin() + sf::Vector2f(0, -70), "+" + std::to_string(hero.mp - before), sf::Color(120, 180, 255), 22);
            burst(heroEffectOrigin() + sf::Vector2f(0, 30), 30, sf::Color(120, 170, 255), 20.f, 80.f, 2.f, 4.f, 1.f, -90.f, true);
            audio.play(Sfx::Heal);
            break;
        }
        case C_BOMB: {
            setPose(Pose::Swing, 0.4f);
            sf::Vector2f centre(0.f, 0.f);
            int n = 0;
            for (int j = 0; j < foeCount(); ++j) if (foes()[j].alive) { centre += foeBase(j); ++n; }
            if (n > 0) centre /= static_cast<float>(n);
            projectiles.push_back(Projectile{heroEffectOrigin() + sf::Vector2f(20, -20), centre, 0.f, 0.45f, 0.f, ProjKind::Bomb});
            int total = 0;
            for (int j = 0; j < foeCount(); ++j) {
                Enemy& e = foes()[j];
                if (!e.alive) continue;
                const int d = reduceQueenDamage(e, kingAbsorbAwakeningWard(j,
                    std::max(1, static_cast<int>(bombPower(j == targetIdx) * elemMul(e, E_FIRE)))));
                e.hp -= d;
                kingAwakeningThreshold(e);
                total += d;
                floatText(foeBase(j) + sf::Vector2f(0, -16.f * foeScale(j)), std::to_string(d), ELEM_COLORS[E_FIRE], 22, 0.45f);
                hitFx(j, 12.f, 0.45f, true);
            }
            playLater(Sfx::Smash, 0.45f);
            playLater(Sfx::Fire, 0.45f);
            addLog(F("BOOM! The bomb deals {0} damage.", total));
            break;
        }
        default:
            break;
    }
    --hero.cons[c];
    if (c == C_POTION) {
        ++hero.stats.potions;
        if (kingActive && king.defense28() && king.phase == KingPhase::Invasion && !kingInParty())
            king.potions = hero.cons[C_POTION];
    }
}

void Game::battleAction(int choice) {
    if (kingActive && !kingAI) return;
    if (state != State::Battle || busy() || result != BattleResult::None) return;
    fixTarget();
    if (kingActive && king.awakeningWeak == (kingInParty() ? partyActor : 0)) {
        hero.weakTurns = std::max(1, hero.weakTurns);
        king.awakeningWeak = -1;
    }
    bool acted = false;
    float extraDelay = 0.f;

    if (itemMenu) {
        if (battleItemsLocked()) { itemMenu = false; potionPick = false; return; }
        if (potionPick) {   // who drinks: 1 you, 2 and 3 the mercenaries, anything else goes back
            if (choice >= 1 && choice <= 3) {
                const int t = choice - 2;
                if (!potionTargetOk(t)) { audio.play(Sfx::Error); return; }
                potionPick = false;
                itemMenu = false;
                potionTarget = t;
                useConsumable(C_POTION);
                potionTarget = -1;
                acted = true;
            } else {
                potionPick = false;
                audio.play(Sfx::Click);
                return;
            }
        } else if (choice >= 1 && choice <= CONS_COUNT) {
            const int c = choice - 1;
            if (hero.cons[c] <= 0) { audio.play(Sfx::Error); return; }
            if (c == C_POTION && !kingActive && mercHurt()) { potionPick = true; audio.play(Sfx::Click); return; }
            if (c == C_POTION && hero.hp >= hero.maxHp) { addLog(T("You are already at full health.")); audio.play(Sfx::Error); return; }
            if (c == C_ETHER && hero.mp >= hero.maxMp) { audio.play(Sfx::Error); return; }
            itemMenu = false;
            useConsumable(c);
            acted = true;
            if (c == C_BOMB) extraDelay = 0.3f;
        } else {
            itemMenu = false;
            audio.play(Sfx::Click);
            return;
        }
    } else {
        switch (choice) {
            case 1:
                basicAttack();
                acted = true;
                break;
            case 2:
            case 3: {
                if (skillsLocked()) {
                    addLog(F("Class skills unlock on turn {0}.", firstSkillTurn()));
                    audio.play(Sfx::Error);
                    return;
                }
                const int idx = choice - 2;
                const SkillDef& sk = info().skills[idx];
                if (hero.skillCd[idx] > 0) {
                    addLog(F("{0} is recharging ({1} turns).", T(sk.name), hero.skillCd[idx]));
                    audio.play(Sfx::Error);
                    return;
                }
                if (hero.mp < skillCost(idx)) {
                    addLog(F("Not enough {0} for {1}. Defend to recover.", T(resName()), T(sk.name)));
                    audio.play(Sfx::Error);
                    return;
                }
                acted = useSkill(idx);
                if (acted) {
                    heroSkillIndex = idx;
                    hero.skillCd[idx] = skillCooldown(idx);
                    hero.mp -= skillCost(idx);
                    if (hero.cls == ClassType::Archer && idx == 0) extraDelay = 0.45f;
                }
                break;
            }
            case 4: {
                hero.defending = true;
                if (hero.cls == ClassType::MartialArtist) classCombat.crane = true;
                if (hero.cls == ClassType::Runesmith) classCombat.guardRunes = std::min(2, classCombat.guardRunes + 1);
                const int gain = std::min(hero.maxMp - hero.mp, 8);
                hero.mp += gain;
                setPose(Pose::Block, 0.5f);
                addLog(gain > 0 ? F("You raise your guard and catch your breath (+{0} {1}).", gain, T(resName()))
                                : std::string(T("You raise your guard.")));
                floatText(heroEffectOrigin() + sf::Vector2f(0, -70), T("GUARD"), sf::Color(150, 200, 255), 18);
                fx(FxKind::Bubble, heroEffectOrigin(), sf::Color(150, 200, 255), 0.5f, 0.f, 0.9f);
                audio.play(Sfx::Shield);
                acted = true;
                break;
            }
            case 5: {
                if (battleItemsLocked()) {
                    addLog(T("Empty Satchel forbids items in this fight."));
                    audio.play(Sfx::Error);
                    return;
                }
                int total = 0;
                for (int c : hero.cons) total += c;
                if (total <= 0) { addLog(T("You have no items left!")); audio.play(Sfx::Error); return; }
                itemMenu = true;
                focusId = -1;
                audio.play(Sfx::Click);
                return;
            }
            case 6: {
                for (const Enemy& e : foes())
                    if (e.alive && statsOf(e).boss) {
                        addLog(F("There is no escape from {0}!", T(statsOf(e).name)));
                        audio.play(Sfx::Error);
                        return;
                    }
                if (chance(fleeChance())) {
                    addLog(T("You escaped!"));
                    audio.play(Sfx::Flee);
                    result = BattleResult::Fled;
                    endTimer = 0.45f;
                    return;
                }
                addLog(T("You failed to escape!"));
                audio.play(Sfx::Error);
                acted = true;
                break;
            }
            default:
                return;
        }
    }
    if (!acted) return;
    ++turnCount;
    for (Enemy& f : foes()) if (f.shadowHits > 0) --f.shadowHits;
    if (hero.critCurseTurns > 0) --hero.critCurseTurns;
    for (int i = 0; i < foeCount(); ++i) killCheck(i, 0.35f + extraDelay);
    if (!allFoesDead()) {
        fixTarget();
        if (classCombat.skeletonTurns > 0) skeletonStrike();
    }
    if (allFoesDead()) {
        winBattle();
        return;
    }
    fixTarget();
    mercsAct();
    for (int i = 0; i < foeCount(); ++i) killCheck(i, 0.35f);
    if (allFoesDead()) {
        winBattle();
        return;
    }
    fixTarget();
    if (!kingInParty()) beginEnemyPhase();
    if (!kingInParty()) actTimer += extraDelay;
}

void Game::skeletonStrike() {
    const int fi = targetIdx;
    const float power = hasPerk(0, 0) ? 0.85f : 0.65f;
    const int hit = heroHit(fi, power, E_DARK, 0.3f, true, true, false);
    fx(FxKind::Slash, foeBase(fi), info().color, 0.35f, 0.3f);
    addLog(F("Your skeleton strikes for {0}.", hit));
    --classCombat.skeletonTurns;
    killCheck(fi, 0.35f);
}

void Game::beginEnemyPhase() {
    actQueue.clear();
    for (int i = 0; i < foeCount(); ++i) if (foes()[i].alive) actQueue.push_back(i);
    // Resolve the Queen's call after the party's damage. The King takes his first
    // turn next round, just as when he used to arrive during the enemy phase.
    if (!kingActive) demonKingArrives();
    actTimer = ENEMY_TURN_DELAY * spd();
}

// ---------- Taking damage ----------
void Game::applyHeroDamage(int dmg) {
    if (dmg <= 0) return;
    battleHurt = true;
    if (hero.hp - dmg <= 0 && hero.cls == ClassType::Berserker && hasPerk(2, 0) && !hero.undyingUsed) {
        hero.undyingUsed = true;
        hero.hp = 1;
        floatText(heroEffectOrigin() + sf::Vector2f(0, -100), T("UNDYING!"), sf::Color(255, 80, 60), 24, 0.1f, true);
        addLog(T("You refuse to fall!"));
        audio.play(Sfx::Roar, 70.f);
        return;
    }
    hero.stats.taken += std::min(hero.hp, dmg);
    hero.hp = std::max(0, hero.hp - dmg);
    if (hero.hp == 0) cueLater(Sfx::HeroFall, 0.15f, 85.f);
    if (hero.cls == ClassType::Paladin && hasPerk(2, 1) && !hero.layUsed && hero.hp > 0 && hero.hp * 4 < hero.maxHp) {
        hero.layUsed = true;
        const int heal = hero.maxHp / 2;
        hero.hp = std::min(hero.maxHp, hero.hp + heal);
        floatText(heroEffectOrigin() + sf::Vector2f(0, -100), T("LAY ON HANDS"), sf::Color(255, 240, 150), 18, 0.3f);
        fx(FxKind::Beam, heroEffectOrigin(), sf::Color(255, 240, 160), 0.7f, 0.2f, 1.f);
        playLater(Sfx::Holy, 0.2f);
    }
}

// Returns false if the attack missed or was dodged.
bool Game::damageHero(int dmg, bool canDodge, int fromFoe, bool magic) {
    if (fromFoe >= 0 && !kingActive && mercsAlive() > 0) {   // the foe goes for the target it chose (no random numbers)
        Enemy& att = foes()[fromFoe];
        if (att.aim == -2 || (att.aim >= 0 && !mercValid(att.aim))) att.aim = pickFoeAim(fromFoe);
        att.lastAim = att.aim;
        if (att.aim >= 0) return damageMerc(att.aim, dmg, magic);
    }
    if (fromFoe >= 0) lastHitKind = static_cast<int>(foes()[fromFoe].kind);
    const sf::Vector2f p = heroEffectOrigin() + sf::Vector2f(0.f, -60.f);
    if (hero.smokeTurns > 0 && fromFoe >= 0 && chance(70)) {
        addLog(T("The attack misses you in the smoke!"));
        floatText(p, T("MISS"), sf::Color(190, 190, 200), 20);
        audio.play(Sfx::Dodge);
        return false;
    }
    if (canDodge && chance(hero.dodge)) {
        addLog(T("You dodge the attack!"));
        floatText(p, T("DODGE"), sf::Color(180, 255, 180), 20);
        audio.play(Sfx::Dodge);
        if (hero.cls == ClassType::Archer && hasPerk(2, 1)) hero.mp = std::min(hero.maxMp, hero.mp + 6);
        if (hero.cls == ClassType::Rogue && hasPerk(2, 1) && fromFoe >= 0 && foes()[fromFoe].alive) {
            fx(FxKind::Cross, foeBase(fromFoe) + sf::Vector2f(-10.f, -8.f * foeScale(fromFoe)), sf::Color::White, 0.25f, 0.1f);
            const int d = heroHit(fromFoe, 1.f, E_PHYS, 0.12f, true, false, false);
            if (d > 0) addLog(F("You counter for {0}!", d));
            killCheck(fromFoe, 0.2f);
        }
        return false;
    }
    if (classCombat.counterReady && !magic && fromFoe >= 0 && foes()[fromFoe].alive) {
        classCombat.counterReady = false;
        const bool crane = classCombat.crane;
        const float keep = crane ? (hasPerk(1, 0) ? 0.20f : 0.35f) : 0.60f;
        dmg = std::max(1, static_cast<int>(dmg * keep));
        const float power = crane ? 0.75f : hasPerk(1, 1) ? 1.45f : 1.1f;
        const int hit = heroHit(fromFoe, power, E_PHYS, 0.13f, true, false, false);
        fx(FxKind::Impact, foeBase(fromFoe), info().color, 0.3f, 0.13f);
        addLog(F("Flowing Counter deals {0} damage.", hit));
        killCheck(fromFoe, 0.2f);
    }
    if (hero.defending) {
        const float keep = hero.cls == ClassType::Swordsman ? 0.2f
                         : hero.cls == ClassType::Lancer && hasPerk(1, 0) ? 0.25f : 0.4f;
        dmg = std::max(1, static_cast<int>(dmg * keep));
        floatText(p + sf::Vector2f(0, -24), T("BLOCKED"), sf::Color(150, 200, 255), 14);
        audio.play(hero.cls == ClassType::Swordsman ? Sfx::ShieldBash : Sfx::BlockClank, 60.f);
        if (hero.cls == ClassType::Swordsman && hasPerk(1, 1) && fromFoe >= 0 && foes()[fromFoe].alive && !magic) {
            fx(FxKind::Slash, foeBase(fromFoe) + sf::Vector2f(-10.f, -8.f * foeScale(fromFoe)), sf::Color(140, 200, 255), 0.25f, 0.15f);
            const int d = heroHit(fromFoe, 0.8f, E_PHYS, 0.15f, true, false, false);
            if (d > 0) addLog(F("Riposte! You strike back for {0}.", d));
            killCheck(fromFoe, 0.25f);
        }
    }
    if (hero.barrier > 0) {
        const int absorbed = std::min(hero.barrier, dmg);
        hero.barrier -= absorbed;
        dmg -= absorbed;
        if (classCombat.mirrorPercent > 0 && fromFoe >= 0 && foes()[fromFoe].alive) {
            const int reflected = reduceQueenDamage(foes()[fromFoe], std::max(1, absorbed * classCombat.mirrorPercent / 100));
            classCombat.mirrorPercent = 0;
            foes()[fromFoe].hp -= reflected;
            fx(FxKind::Shards, foeBase(fromFoe), info().color, 0.4f, 0.1f);
            addLog(F("Mirror Sigil reflects {0} damage.", reflected));
            killCheck(fromFoe, 0.2f);
        }
        floatText(p + sf::Vector2f(0, -40), F("ABSORBED {0}", absorbed), sf::Color(255, 230, 140), 14);
        if (dmg <= 0) { audio.play(Sfx::Shield, 60.f); return true; }
    }
    if (hero.cls == ClassType::Mage && hasPerk(2, 1)) {
        const int paid = std::min(hero.mp, dmg * 3 / 10);
        hero.mp -= paid;
        dmg -= paid;
    }
    applyHeroDamage(dmg);
    if (fromFoe >= 0 && awakePerk(AP_THORNS) > 0 && foes()[fromFoe].alive) {   // awakened perk: hurt the attacker back
        Enemy& att = foes()[fromFoe];
        const int back = std::min(att.hp, reduceQueenDamage(att, std::max(1, dmg / 5)));
        att.hp -= back;
        floatText(foeBase(fromFoe) + sf::Vector2f(0.f, -16.f * foeScale(fromFoe)), std::to_string(back), sf::Color(255, 200, 120), 18, 0.1f);
        killCheck(fromFoe, 0.2f);
    }
    if (fromFoe >= 0 && foes()[fromFoe].alive && foes()[fromFoe].elite == ELITE_VAMPIRIC) healEnemy(fromFoe, std::min(dmg / 3, foes()[fromFoe].maxHp / 8), 0.2f);
    heroFlash = 0.25f;
    if (heroPose == Pose::Idle) setPose(Pose::Hurt, 0.35f);
    addShake(hero.defending ? 3.f : 7.f);
    floatText(p, "-" + std::to_string(dmg), sf::Color(255, 90, 80), 22);
    burst(heroEffectOrigin(), 14, sf::Color(220, 40, 40), 60.f, 200.f, 1.5f, 3.5f, 0.5f, 300.f);
    audio.play(heroHurtSfx(hero.cls), hero.defending ? 45.f : 85.f);
    return true;
}

// Damage an enemy attack would do before random spread, dodge and blocking.
int Game::enemyRawDamage(const Enemy& e, float mult, bool magic) const {
    const bool belowHalf = 2LL * e.hp < e.maxHp;
    const double surge = belowHalf && e.kind == EnemyKind::OgreChief ? 1.30 : belowHalf && e.lastStand ? 1.35 : 1.0;
    const double a = static_cast<double>(e.atk + e.rallyAtk + (kingActive && magic ? e.kingMagic + (e.demonKing ? kingPerkStrength(1) : 0) : 0)) * mult * surge * (e.weakTurns > 0 ? 0.7 : 1.0);
    const double royalBonus = royalFury(e) ? 1.30 : !kingActive && e.royalPowerTurns > 0 ? 1.20 : 1.0;
    const double damage = std::max(a * 0.25, a - (magic ? heroMr() : heroDef())) * royalBonus;
    return static_cast<int>(std::clamp(damage, 1.0, static_cast<double>(std::numeric_limits<int>::max() - 2)));
}

int Game::enemyDamage(const Enemy& e, float mult, bool magic) const {
    return std::max(1, enemyRawDamage(e, mult, magic) + randInt(-2, 2));
}

float Game::heavyMult(const Enemy& e) const {
    if (e.kind == EnemyKind::DemonKing) return 2.1f;
    switch (baseEnemy(e.kind)) {
        case EnemyKind::Skeleton: return 1.9f;
        case EnemyKind::Ogre:     return 2.5f;
        case EnemyKind::Golem:    return 2.3f;
        case EnemyKind::Mimic:    return e.kind == EnemyKind::MimicKing ? 2.f : 2.2f;
        case EnemyKind::Dragon:   return e.phase2 ? 2.6f : 2.3f;
        default:                  return 2.2f;
    }
}
bool Game::heavyMagic(const Enemy& e) const { return e.kind == EnemyKind::Dragon || e.kind == EnemyKind::Queen; }

const char* Game::heavyName(const Enemy& e) const {
    if (e.kind == EnemyKind::DemonKing) return T("Abyss Cleave");
    switch (baseEnemy(e.kind)) {
        case EnemyKind::Skeleton: return T("Bone Crusher");
        case EnemyKind::Ogre:     return T("Club Smash");
        case EnemyKind::Golem:    return T("Quake");
        case EnemyKind::Dragon:   return T(e.phase2 ? "Magma Breath" : "Fire Breath");
        case EnemyKind::Mimic:    return T(e.kind == EnemyKind::MimicKing ? "Chest Bite" : "Chomp");
        default:                  return T("Dark Hellfire");
    }
}

// ---------- Enemy turns ----------
// The newer bosses follow fixed patterns, so the player can learn them.
bool Game::chooseBossIntent(int fi) {
    Enemy& e = foes()[fi];
    switch (e.kind) {
        case EnemyKind::VampireLord:   // Crimson Thrust, and Blood Feast whenever it is ready
            e.intent = e.turn > 0 && e.cd[1] == 0 ? Intent::Drain : Intent::Attack;
            return true;
        case EnemyKind::GoblinElder: { // Totem Strike; the Evil Eye Totem when the hero is not weakened
            bool taken = false;
            for (int j = 0; j < fi; ++j) taken = taken || (foes()[j].alive && foes()[j].intent == Intent::Curse);
            e.intent = e.turn > 0 && e.cd[1] == 0 && hero.weakTurns == 0 && !taken ? Intent::Curse : Intent::Attack;
            return true;
        }
        case EnemyKind::MimicKing:     // bite, Chest Bite (warned), Golden Shell
            e.intent = e.turn % 3 == 1 ? Intent::Heavy : e.turn % 3 == 2 && e.shieldTurns == 0 ? Intent::Shield : Intent::Attack;
            if (e.intent == Intent::Heavy) addLog(T("The Mimic King throws its lid open... (Defend!)"));
            break;
        case EnemyKind::DemonKing:     // sword, Crown of Ruin, Abyss Cleave (warned)
            e.intent = e.turn % 3 == 1 ? Intent::Fire : e.turn % 3 == 2 ? Intent::Heavy : Intent::Attack;
            if (e.intent == Intent::Heavy) addLog(T("The Demon King raises his sword high... (Defend!)"));
            break;
        default:
            return false;
    }
    if (e.intent == Intent::Heavy) {
        const Sfx call = bossSignatureSfx(e.kind);
        audio.play(call == Sfx::Count ? Sfx::Charge : call, call == Sfx::Count ? 60.f : 85.f);
    }
    return true;
}

// A mini-boss's or boss's own call. A warning always sounds; an extra call on another special
// move waits at least 4 seconds after the last one, so foes that use specials every turn
// (the Lich, the Slime King) do not drown the fight.
void Game::foeCall(int fi, bool warning) {
    if (fi < 0 || fi >= std::min(foeCount(), static_cast<int>(foeCallAt.size()))) return;
    const Sfx call = bossSignatureSfx(foes()[fi].kind);
    if (call == Sfx::Count) return;
    if (!warning && audio.now - foeCallAt[fi] < 4.f) return;
    foeCallAt[fi] = audio.now;
    audio.cue(call, warning ? 85.f : 70.f);
}

// Picks what the enemy does next turn. The choice is shown to the player so they can react.
void Game::chooseIntent(int fi) {
    if (kingActive) {
        const auto [intent, cooldown] = kingAwakenedMove(fi);
        if (cooldown >= 0 && foes()[fi].cd[cooldown] == 0) {
            foes()[fi].intent = intent;
            return;
        }
    }
    Enemy& e = foes()[fi];
    if (e.mirror) {
        e.intent = Intent::Attack;
        if (e.turn >= 2) {
            if (e.turn % 2 == 0 && !e.cd[0]) e.intent = Intent::Heavy;
            else if (!e.cd[1]) e.intent = Intent::Shield;
            else if (!e.cd[0]) e.intent = Intent::Heavy;
        }
        return;
    }
    if (e.kind == EnemyKind::Lich) {
        e.intent = e.turn % 2 == 0 ? Intent::Phase : Intent::Drain;
        return;
    }
    if (e.kind == EnemyKind::Matriarch) {
        e.intent = e.turn % 3 == 2 ? Intent::Heavy : Intent::Attack;
        if (e.intent == Intent::Heavy) foeCall(fi, true);   // her warned blow had no warning sound
        return;
    }
    if (e.kind == EnemyKind::ForgeTitan) {
        e.intent = e.turn % 2 == 0 ? Intent::Shield : Intent::Heavy;
        if (e.intent == Intent::Heavy) foeCall(fi, true);
        return;
    }
    if (chooseBossIntent(fi)) return;
    const bool easy = difficulty == 0;
    const bool advanced = difficulty >= 2;
    const bool physicalHero = hero.cls != ClassType::Mage && hero.cls != ClassType::Necromancer;
    const float health = static_cast<float>(e.hp) / e.maxHp;
    const float playerPower = static_cast<float>(std::max(heroAttackPower(), heroSpellPower()));
    const float urgency = std::min(1.f, playerPower / std::max(1, e.hp));
    const float variation = easy ? 10.f : advanced ? 2.f : 5.f;
    auto damage = [&](float mult, bool magic) {
        float score = static_cast<float>(enemyRawDamage(e, mult, magic));
        if (advanced && score >= hero.hp + hero.barrier) score += e.atk * 0.65f;
        return score;
    };
    const float basic = damage(1.f, statsOf(e).magicBasic);
    float best = basic + randFloat(-variation, variation);
    Intent in = Intent::Attack;
    int healTarget = fi;
    auto consider = [&](Intent intent, int cooldown, float score, int target = -1) {
        if (e.cd[cooldown] != 0) return;
        score += randFloat(-variation, variation);
        if (score <= best) return;
        best = score;
        in = intent;
        if (target >= 0) healTarget = target;
    };
    auto reserved = [&](Intent intent, int target = -1) {
        if (easy) return false;
        // Lower indices act first and have already picked their next action.
        for (int j = 0; j < fi; ++j) {
            const Enemy& ally = foes()[j];
            if (ally.alive && ally.intent == intent && (target < 0 || ally.healTarget == target)) return true;
        }
        return false;
    };
    auto sunder = [&](float mult) {
        const float bonus = hero.sunderTurns == 0 && !reserved(Intent::Sunder)
            ? std::min(e.atk * 0.65f, heroDef() * (advanced ? 1.4f : 0.9f)) : 0.f;
        consider(Intent::Sunder, 1, damage(mult, false) + bonus);
    };
    auto curse = [&] {
        if (hero.weakTurns == 0 && !reserved(Intent::Curse))
            consider(Intent::Curse, 1, playerPower * (advanced ? 0.9f : 0.65f));
    };
    auto drain = [&](bool physical, float extra = 0.f) {
        const float hit = damage(physical ? 0.9f : 1.f, !physical);
        const float recovery = std::min(hit, static_cast<float>(e.maxHp - e.hp));
        consider(Intent::Drain, 1, hit + recovery * (0.2f + 0.6f * urgency) + extra);
    };
    auto heavy = [&](int cooldown) {
        consider(Intent::Heavy, cooldown, damage(heavyMult(e), heavyMagic(e)) * 0.87f);
    };
    auto shield = [&] {
        if (physicalHero && e.shieldTurns == 0 && health > 0.28f)
            consider(Intent::Shield, 0, e.atk * (0.35f + urgency * 0.9f));
    };
    auto heal = [&](int target, float fraction) {
        const Enemy& ally = foes()[target];
        if (!ally.alive || reserved(Intent::Heal, target)) return;
        const float missing = static_cast<float>(ally.maxHp - ally.hp);
        const float danger = std::min(1.f, playerPower / std::max(1, ally.hp));
        const float recovery = std::min(missing, ally.maxHp * fraction);
        if (recovery > 0.f) consider(Intent::Heal, 0, recovery * (0.65f + danger * 0.8f), target);
    };
    switch (baseEnemy(e.kind)) {
        case EnemyKind::Slime:
            heal(fi, 0.30f);
            sunder(0.7f);
            break;
        case EnemyKind::Bat:
            drain(true);
            consider(Intent::Flurry, 0, damage(1.5f, false) - heroDef() * 1.5f);
            break;
        case EnemyKind::Skeleton:
        case EnemyKind::Golem:
            shield();
            heavy(1);
            break;
        case EnemyKind::Lizard:
            if (hero.poisonTurns == 0 && !reserved(Intent::Poison))
                consider(Intent::Poison, 0, damage(0.8f, false) + (3 + std::min(depth, 12)) * 1.6f);
            consider(Intent::Flurry, 1, damage(1.5f, false) - heroDef() * 1.5f);
            break;
        case EnemyKind::Shaman:
            for (int j = 0; j < foeCount(); ++j) heal(j, 0.25f);
            curse();
            break;
        case EnemyKind::Wraith:
            if (physicalHero && e.phaseTurns == 0 && health > 0.25f)
                consider(Intent::Phase, 0, playerPower * (0.45f + urgency * 0.55f));
            drain(false);
            break;
        case EnemyKind::Ogre:
            heavy(0);
            break;
        case EnemyKind::Dragon:
            heavy(0);
            sunder(1.2f);
            if (!e.phase2 && health <= 0.5f) in = Intent::Fly;
            break;
        case EnemyKind::Demon:
            consider(Intent::Fire, 0, damage(1.3f, true) + (hero.burnTurns == 0 ? 7.f : 0.f));
            if (health > 0.65f) consider(Intent::Pact, 1, playerPower < e.hp / 3.f ? basic * 1.22f : 0.f);
            break;
        case EnemyKind::Queen:
            heavy(0);
            if (e.phase2) drain(false);
            else if (health <= 0.5f || e.summoned) in = Intent::Fly;
            else curse();
            break;
        case EnemyKind::Mimic:
            heavy(0);
            drain(true, hero.gold > 0 ? 5.f : 0.f);
            break;
    }
    e.healTarget = healTarget;
    e.intent = in;
    if (in == Intent::Heavy) {
        switch (baseEnemy(e.kind)) {
            case EnemyKind::Ogre:     addLog(T("The Ogre raises its club high... (Defend!)")); break;
            case EnemyKind::Golem:    addLog(T("The Golem lifts both fists... (Defend!)")); break;
            case EnemyKind::Skeleton: addLog(T("The Skeleton winds up a heavy blow...")); break;
            case EnemyKind::Dragon:   addLog(T("The Dragon draws a deep breath... (Defend!)")); break;
            case EnemyKind::Mimic:    addLog(T("The Mimic opens its jaws wide... (Defend!)")); break;
            default:                  addLog(T("The Queen gathers dark fire... (Defend!)")); break;
        }
        const Sfx call = bossSignatureSfx(e.kind);
        audio.play(call == Sfx::Count ? Sfx::Charge : call, call == Sfx::Count ? 60.f : 85.f);
    }
}

// Text describing an enemy's next move: short (under the monster) or long (on its panel).
std::string Game::intentText(const Enemy& e, sf::Color& col, bool shortForm) const {
    if (e.mirror) {
        col = e.intent == Intent::Heavy ? sf::Color(242, 152, 172) : sf::Color(212, 160, 240);
        return T(e.intent == Intent::Attack ? info().basicName : info().skills[e.intent == Intent::Heavy ? 0 : 1].name);
    }
    const bool mag = statsOf(e).magicBasic;
    col = sf::Color(255, 200, 160);
    if (e.stunned || e.frozen) {
        col = sf::Color(150, 200, 255);
        return shortForm ? T("...") : T("Can't act next turn");
    }
    auto n = [&](float mult, bool magic) { return std::to_string(enemyRawDamage(e, mult, magic)); };
    switch (e.intent) {
        case Intent::Attack:
            return shortForm ? F("ATK {0}", n(1.f, mag)) : F(mag ? "Magic attack ~{0}" : "Attack ~{0}", n(1.f, mag));
        case Intent::Heavy:
            col = sf::Color(255, 90, 70);
            return shortForm ? F("{0}!!", n(heavyMult(e), heavyMagic(e)))
                             : F("{0} ~{1}  DEFEND!", heavyName(e), n(heavyMult(e), heavyMagic(e)));
        case Intent::Heal:
            col = sf::Color(120, 255, 140);
            if (shortForm) return T("HEAL");
            if (e.kind == EnemyKind::Slime) return T("Regenerate");
            return F("Mend wounds: {0}", foeName(foes()[std::clamp(e.healTarget, 0, foeCount() - 1)]));
        case Intent::Shield:
            col = sf::Color(230, 225, 200);
            return shortForm ? T("+DEF") : (e.kind == EnemyKind::Golem ? T("Harden (+8 DEF)")
                                         : e.kind == EnemyKind::MimicKing ? T("Golden Shell (+8 DEF)") : T("Bone Shield (+8 DEF)"));
        case Intent::Poison:
            col = sf::Color(150, 255, 90);
            return shortForm ? F("{0}+PSN", n(0.8f, false)) : F("Venom Bite ~{0} +poison", n(0.8f, false));
        case Intent::Fire:
            col = sf::Color(255, 150, 60);
            return shortForm ? F("{0}+BRN", n(1.3f, true))
                             : F(e.kind == EnemyKind::DemonKing ? "Crown of Ruin ~{0} +burn" : "Hellfire ~{0} +burn", n(1.3f, true));
        case Intent::Curse:
            col = sf::Color(200, 130, 255);
            return shortForm ? T("HEX") : T(e.kind == EnemyKind::GoblinElder ? "Evil Eye Totem: weaken you" : "Hex: weaken you");
        case Intent::Drain: {
            col = sf::Color(255, 90, 120);
            const bool phys = e.kind == EnemyKind::Bat || e.kind == EnemyKind::Mimic;
            return shortForm ? F("DRAIN {0}", n(phys ? 0.9f : 1.f, !phys))
                             : F(e.kind == EnemyKind::VampireLord ? "Blood Feast ~{0}" : "Life Drain ~{0}", n(phys ? 0.9f : 1.f, !phys));
        }
        case Intent::Phase:
            col = sf::Color(150, 210, 255);
            if (storyLichHexReady(e))
                return shortForm ? T("PHASE + HEX") : T("Phase out (weapons -60%) and weaken your next action");
            return shortForm ? T("PHASE") : T("Phase out (weapons -60%)");
        case Intent::Flurry:
            return shortForm ? F("3x{0}", n(0.5f, false)) : F("Flurry 3x ~{0}", n(0.5f, false));
        case Intent::Sunder: {
            col = sf::Color(255, 180, 90);
            const bool slime = e.kind == EnemyKind::Slime;
            const std::string d = n(slime ? 0.7f : 1.2f, false);
            return shortForm ? F("{0}-DEF", d) : F(slime ? "Acid ~{0} -DEF" : e.phase2 ? "Slag Drill ~{0} -DEF" : "Tail Sweep ~{0} -DEF", d);
        }
        case Intent::Pact:
            col = sf::Color(255, 80, 80);
            return shortForm ? T("+ATK") : T("Dark Pact (+ATK)");
        case Intent::Fly:
            col = sf::Color(255, 80, 80);
            return shortForm ? T("!!!") : (e.kind == EnemyKind::Dragon ? T("Magma form!") : T("ASCEND!"));
    }
    return "";
}

// Effect drawn on the hero when a monster attacks in melee.
void meleeFx(Game& g, EnemyKind k) {
    const sf::Vector2f p = g.heroEffectOrigin() + sf::Vector2f(10.f, -10.f);
    switch (k) {
        case EnemyKind::Bat: case EnemyKind::Lizard: case EnemyKind::Demon: case EnemyKind::Dragon:
            g.fx(FxKind::Claw, p, sf::Color(255, 230, 230), 0.3f, 0.12f, 1.f, randFloat(-15.f, 15.f));
            break;
        case EnemyKind::Slime: case EnemyKind::Mimic: case EnemyKind::MimicKing:
            g.fx(FxKind::Bite, p, sf::Color(255, 255, 255), 0.3f, 0.1f, 1.f);
            break;
        case EnemyKind::VampireLord:   // Crimson Thrust: a straight line along the blade
            g.fx(FxKind::Slash, p, sf::Color(255, 80, 110), 0.3f, 0.12f, 1.2f, 180.f);
            break;
        case EnemyKind::GoblinElder:   // Totem Strike
            g.fx(FxKind::Impact, p, sf::Color(220, 255, 170), 0.3f, 0.1f, 1.1f);
            break;
        default:
            g.fx(FxKind::Slash, p, sf::Color(255, 235, 220), 0.3f, 0.12f, 1.f, 150.f);
            break;
    }
}

void Game::enemyBasicAttack(int fi, float mult) {
    Enemy& e = foes()[fi];
    const bool mag = statsOf(e).magicBasic;
    if (!mag) {
        e.lunge = 0.35f;
        meleeFx(*this, e.kind);
        audio.cue(foeAttackSfx(e.kind), 70.f);   // the monster's own swing, before the hit lands
    }
    if (damageHero(enemyDamage(e, mult, mag), !mag, fi, mag))
        addLog(mag ? F("{0} blasts you with magic!", foeName(e)) : F("{0} attacks you!", foeName(e)));
}

void Game::healEnemy(int fi, int amount, float delay) {
    Enemy& e = foes()[fi];
    if (!e.alive || amount <= 0) return;
    const int before = e.hp;
    e.hp += std::min(e.maxHp - e.hp, amount);
    if (e.hp > before)
        floatText(foeBase(fi) + sf::Vector2f(0.f, -32.f * foeScale(fi)), "+" + std::to_string(e.hp - before), sf::Color(110, 255, 120), 20, delay);
}

void Game::mirrorAct(int fi) {
    Enemy& e = foes()[fi];
    const ClassType cls = hero.cls;
    const bool caster = cls == ClassType::Mage || cls == ClassType::Necromancer;
    const bool primary = e.intent == Intent::Heavy;
    const bool secondary = e.intent == Intent::Shield;
    const auto at = heroEffectOrigin() + sf::Vector2f(10.f, -10.f);
    addLog(F("The reflection uses {0}!", T(!primary && !secondary ? info().basicName : info().skills[primary ? 0 : 1].name)));

    if (secondary) {
        e.cd[1] = info().skills[1].cooldown;
        switch (cls) {
            case ClassType::Swordsman:
                healEnemy(fi, e.maxHp / 5);
                e.weakTurns = e.poisonTurns = e.burnTurns = 0;
                fx(FxKind::Beam, foeBase(fi), info().color, 0.5f);
                return;
            case ClassType::Archer:
            case ClassType::Mage:
                if (damageHero(enemyDamage(e, 1.f, caster), true, fi, caster)) {
                    if (caster) hero.weakTurns = std::max(hero.weakTurns, 2);
                    else { hero.poisonTurns = 3; hero.poisonDmg = 4; }
                }
                fx(caster ? FxKind::Shards : FxKind::Claw, at, info().color, 0.4f);
                return;
            case ClassType::Berserker:
            case ClassType::Lancer:
                hero.weakTurns = std::max(hero.weakTurns, 2);
                if (cls == ClassType::Lancer) damageHero(enemyDamage(e, 0.9f, false), true, fi, false);
                fx(FxKind::Ring, at, info().color, 0.45f);
                return;
            case ClassType::Rogue:
            case ClassType::Samurai:
                e.phase2 = true;
                break;
            default:
                break;
        }
        e.shieldTurns = std::max(e.shieldTurns, 2);
        fx(FxKind::Bubble, foeBase(fi), info().color, 0.55f);
        return;
    }

    const bool magic = caster || (primary && (cls == ClassType::Paladin || cls == ClassType::Spellblade));
    float power = primary ? 1.6f : 1.f;
    if (primary) {
        e.cd[0] = info().skills[0].cooldown;
        if (e.phase2) { power += 0.4f; e.phase2 = false; }
        if (cls == ClassType::Berserker) { e.hp = std::max(1, e.hp - e.maxHp / 10); power += 0.35f; }
        if (cls == ClassType::Rogue && (hero.poisonTurns > 0 || hero.weakTurns > 0)) power += 0.35f;
        if (cls == ClassType::Spellblade && e.shieldTurns > 0) power += 0.25f;
    }
    if (!magic) e.lunge = 0.35f;
    fx(magic ? FxKind::Beam : FxKind::Slash, at, info().color, 0.35f);
    const int before = hero.hp;
    if (damageHero(enemyDamage(e, power, magic), true, fi, magic) && primary) {
        if (cls == ClassType::Paladin || cls == ClassType::Necromancer) healEnemy(fi, (before - hero.hp) / 3);
        if (cls == ClassType::Mage) { hero.burnTurns = 2; hero.burnDmg = 6; }
        if (cls == ClassType::Lancer || cls == ClassType::Runesmith) hero.sunderTurns = 2;
        if (cls == ClassType::MartialArtist) hero.weakTurns = std::max(hero.weakTurns, 2);
    }
}

// Painted attack effects (mon_<kind>_fx): where each one shows and how big.
// Hero = on the hero, Feet = on the floor under the hero, Breath = from the
// monster's mouth to the hero, Self = on the monster.
enum class FoeFxPlace { Hero, Feet, Breath, Self };
struct FoeFx { FoeFxPlace place; float size; bool basic; };   // basic: also on plain attacks
FoeFx foeFxInfo(int slot) {
    using P = FoeFxPlace;
    static const FoeFx T[POSED_MONSTERS] = {
        {P::Hero, 105.f, true},  {P::Hero, 115.f, true},  {P::Hero, 110.f, true},  {P::Hero, 110.f, true},   // slime bat skeleton lizard
        {P::Hero, 115.f, true},  {P::Hero, 115.f, true},  {P::Feet, 175.f, false}, {P::Feet, 185.f, false},  // shaman wraith ogre golem
        {P::Breath, 0.f, false}, {P::Hero, 135.f, false}, {P::Hero, 145.f, false}, {P::Hero, 115.f, false},  // dragon demon queen mimic
        {P::Hero, 125.f, true},  {P::Hero, 140.f, true},  {P::Hero, 130.f, true},  {P::Hero, 150.f, true},   // slime king bone lord matriarch lich
        {P::Feet, 185.f, false}, {P::Feet, 190.f, false}, {P::Feet, 195.f, false},                         // ogre chief forge titan pit lord
        {P::Hero, 175.f, false}, {P::Hero, 125.f, false}, {P::Self, 0.f, false},   {P::Feet, 200.f, false},  // vampire elder mimic king demon king
        {P::Breath, 0.f, false},                                                                            // magma dragon
    };
    return T[std::clamp(slot, 0, POSED_MONSTERS - 1)];
}

void Game::foePictureFx(int fi) {
    const Enemy& e = foes()[fi];
    const int slot = monsterPoseSlot(e.kind, e.phase2);
    const ArtPic* pic = g_art.posePic(slot, MP_FX);
    if (!pic) return;
    const FoeFx info = foeFxInfo(slot);
    const bool selfBuff = e.intent == Intent::Heal || e.intent == Intent::Shield || e.intent == Intent::Phase ||
                          e.intent == Intent::Pact || e.intent == Intent::Fly;
    if (info.place == FoeFxPlace::Self ? e.intent != Intent::Shield : selfBuff) return;
    if (e.intent == Intent::Attack && !info.basic) return;
    const sf::Vector2f hero = heroEffectOrigin();
    Fx f{FxKind::Picture, hero, 0.f, 0.5f, 0.05f, 0.f, info.size, sf::Color::White, slot, false};
    switch (info.place) {
        case FoeFxPlace::Hero: f.rot = static_cast<float>(e.turn % 3 - 1) * 8.f; break;   // no RNG: keeps battles the same
        case FoeFxPlace::Feet: f.pos = hero + sf::Vector2f(0.f, 48.f); break;
        case FoeFxPlace::Self:
            f.pos = foeBase(fi) + sf::Vector2f(0.f, -14.f * foeScale(fi));
            f.size = 46.f * foeScale(fi);
            f.dur = 0.7f;
            break;
        case FoeFxPlace::Breath: {   // the picture's +x points at the hero and the flame must widen away from the mouth
            const float s = foeScale(fi);
            // The Magma dragon is lower and longer, so its mouth sits further left and lower than the Red Dragon's.
            const sf::Vector2f mouth = foePos(fi) + (slot == MAGMA_POSES ? sf::Vector2f(-32.5f * s, -3.5f * s) : sf::Vector2f(-20.f * s, -13.f * s));
            f.pos = (mouth + hero) * 0.5f;
            const sf::Vector2f d = hero - mouth;
            f.size = std::hypot(d.x, d.y) * 1.05f;
            f.rot = std::atan2(d.y, d.x) * 180.f / PI;
            // Same window as the painted attack pose (screen_battle.hpp shows it from 12% to 90% of the action):
            // the flame starts when the mouth opens and is gone when the pose ends.
            f.delay = 0.12f * e.actionDuration;
            f.dur = 0.78f * e.actionDuration;
            f.mirror = slot != MAGMA_POSES;   // the Magma breath is painted with its tip at the mouth; the Fire breath the other way round
            break;
        }
    }
    fxs.push_back(f);
}

void Game::enemyAct(int fi, bool projectileImpact) {
    Enemy& e = foes()[fi];
    const auto attackKind = kingActive ? baseEnemy(e.kind) : e.kind;
    const std::string name = foeName(e);
    const sf::Vector2f base = foeBase(fi);
    if (!projectileImpact) {
        e.animatedIntent = e.intent;
        e.actionMotion = e.actionDuration = 0.45f * spd();
    }
    if (e.mirror) {
        mirrorAct(fi);
        return;
    }
    foePictureFx(fi);
    // A mini-boss announces each special move with its own call (warned blows, the Blood Feast and
    // the Demon King already have theirs).
    if (!projectileImpact && miniBoss(e.kind) && e.kind != EnemyKind::DemonKing && e.intent != Intent::Attack &&
        e.intent != Intent::Heavy && !(e.kind == EnemyKind::VampireLord && e.intent == Intent::Drain))
        foeCall(fi, false);
    const sf::Vector2f overEnemy = base + sf::Vector2f(0.f, -32.f * foeScale(fi));
    const sf::Vector2f overHero = heroEffectOrigin() + sf::Vector2f(0, -90);

    switch (e.intent) {
        case Intent::Attack:
            enemyBasicAttack(fi);
            break;
        case Intent::Heavy: {
            const bool mag = heavyMagic(e);
            addLog(std::string(heavyName(e)) + "!");
            if (!mag) {
                e.lunge = e.kind == EnemyKind::Golem ? 0.f : 0.35f;
                const bool bite = baseEnemy(e.kind) == EnemyKind::Mimic;
                audio.play(bite ? Sfx::Chomp : Sfx::Smash);
                fx(FxKind::Impact, heroEffectOrigin(), sf::Color(255, 220, 160), 0.35f, 0.1f, 1.3f);
                if (e.kind == EnemyKind::Golem)
                    fx(FxKind::Ring, heroEffectOrigin() + sf::Vector2f(0, 50), sf::Color(200, 170, 130), 0.55f, 0.1f, 2.4f);
                else if (bite)
                    fx(FxKind::Bite, heroEffectOrigin(), sf::Color(255, 190, 140), 0.35f, 0.1f, 1.6f);
                else
                    fx(FxKind::Slash, heroEffectOrigin(), sf::Color(255, 215, 160), 0.35f, 0.1f, 1.6f, -65.f);
                burst(heroEffectOrigin() + sf::Vector2f(0, 50), 30, sf::Color(150, 120, 90), 80.f, 250.f, 2.f, 5.f, 0.7f, 400.f);
            }
            addShake(16.f);
            hitStop = 0.06f;
            if (damageHero(enemyDamage(e, heavyMult(e), mag), e.kind != EnemyKind::Golem, fi, mag) && mag) {
                hero.burnTurns = 3;
                hero.burnDmg = e.kind == EnemyKind::Dragon ? 7 : 6;
                floatText(overHero, T("BURNING"), sf::Color(255, 150, 60), 16);
            }
            e.cd[0] = attackKind == EnemyKind::Golem || attackKind == EnemyKind::Skeleton ? 0 : (e.phase2 ? 3 : 4);
            if (attackKind == EnemyKind::Golem || attackKind == EnemyKind::Skeleton) e.cd[1] = 4;
            break;
        }
        case Intent::Heal: {
            const int t = std::clamp(e.healTarget, 0, foeCount() - 1);
            if (!foes()[t].alive || foes()[t].hp >= foes()[t].maxHp) {
                e.animatedIntent = Intent::Attack;
                enemyBasicAttack(fi);
                break;
            }
            Enemy& target = foes()[t];
            const int ti = t;
            const int heal = static_cast<int>(target.maxHp * (e.kind == EnemyKind::Slime ? 30LL : 25LL) / 100);
            healEnemy(ti, heal);
            if (e.kind == EnemyKind::Slime) addLog(F("{0} oozes and regenerates!", name));
            else if (ti == fi) addLog(F("{0} chants and mends its wounds!", name));
            else addLog(F("{0} chants and heals {1}!", name, foeName(target)));
            burst(foeBase(ti), 24, sf::Color(120, 255, 120), 20.f, 80.f, 2.f, 4.f, 0.9f, -80.f, true);
            fx(FxKind::Beam, foeBase(ti) + sf::Vector2f(0.f, 20.f * foeScale(ti)), sf::Color(120, 255, 140), 0.6f, 0.f, foeScale(ti) / 3.f);
            audio.play(Sfx::Bubble);
            e.cd[0] = 4;
            break;
        }
        case Intent::Shield:
            e.shieldTurns = 3;
            fx(FxKind::Bubble, base, sf::Color(230, 225, 200), 0.55f, 0.f, foeScale(fi) / 3.f);
            addLog(e.kind == EnemyKind::Golem ? F("{0}'s stone skin hardens! (+8 DEF)", name)
                 : e.kind == EnemyKind::MimicKing ? F("{0} shuts its Golden Shell! (+8 DEF)", name)
                 : F("{0} raises a Bone Shield! (+8 DEF)", name));
            floatText(overEnemy, e.kind == EnemyKind::Golem ? T("HARDEN") : e.kind == EnemyKind::MimicKing ? T("GOLDEN SHELL") : T("BONE SHIELD"),
                      sf::Color(230, 225, 200), 18);
            audio.play(Sfx::Shield);
            e.cd[0] = 5;
            break;
        case Intent::Poison:
            e.lunge = 0.35f;
            fx(FxKind::Bite, heroEffectOrigin() + sf::Vector2f(10.f, -10.f), sf::Color(150, 255, 90), 0.3f, 0.1f);
            addLog(T("Venom Bite!"));
            if (damageHero(enemyDamage(e, 0.8f, false), true, fi, false)) {
                hero.poisonTurns = 3;
                hero.poisonDmg = 3 + std::min(depth, 12);
                addLog(T("You are poisoned!"));
                floatText(overHero, T("POISONED"), sf::Color(150, 255, 90), 16);
                audio.play(Sfx::Bubble, 60.f);
            }
            e.cd[0] = 4;
            break;
        case Intent::Fire:
            addLog(e.kind == EnemyKind::DemonKing ? T("Crown of Ruin!") : T("Hellfire Bolt!"));
            if (damageHero(enemyDamage(e, 1.3f, true), true, fi, true)) {
                hero.burnTurns = 2;
                hero.burnDmg = 6;
                floatText(overHero, T("BURNING"), sf::Color(255, 150, 60), 16);
            }
            e.cd[0] = 4;
            break;
        case Intent::Curse:
            if (kingActive && e.kind == EnemyKind::Lich && kingAwakenedMove(fi).first == Intent::Curse) {
                e.cd[1] = 6;
                break;
            }
            hero.weakTurns = 3 + (kingActive && e.demonKing ? kingPerkStrength(1) / 2 : 0);
            addLog(e.kind == EnemyKind::Queen ? std::string(T("Curse of Weakness! Your power drops."))
                 : e.kind == EnemyKind::GoblinElder ? std::string(T("Evil Eye Totem! Your power drops."))
                 : F("{0} hexes you! Your power drops.", name));
            floatText(overHero, T("WEAKENED"), sf::Color(200, 130, 255), 16);
            fx(FxKind::Rune, heroEffectOrigin() + sf::Vector2f(0.f, 58.f), sf::Color(170, 80, 255), 0.7f);
            burst(heroEffectOrigin(), 26, sf::Color(170, 80, 255), 30.f, 120.f, 2.f, 4.f, 0.9f, -60.f, true);
            audio.play(Sfx::Bubble);
            e.cd[1] = 6;
            break;
        case Intent::Drain: {
            const bool phys = e.kind == EnemyKind::Bat || e.kind == EnemyKind::Mimic;
            addLog(e.kind == EnemyKind::Bat ? F("{0} sinks its fangs in and drinks!", name)
                 : e.kind == EnemyKind::Mimic ? F("{0} gnaws on you and your gold!", name)
                 : e.kind == EnemyKind::VampireLord ? F("Blood Feast! {0} drinks your life.", name)
                 : F("Life Drain! {0} feeds on your life.", name));
            projectiles.push_back(Projectile{heroEffectOrigin(), base, 0.f, 0.4f, 0.1f, ProjKind::Drain});
            audio.play(phys ? (e.kind == EnemyKind::Mimic ? Sfx::Chomp : Sfx::Screech)
                            : e.kind == EnemyKind::VampireLord ? Sfx::BloodRitual : Sfx::Charge,
                       e.kind == EnemyKind::VampireLord ? 85.f : 50.f);
            if (phys) {
                e.lunge = 0.35f;
                fx(FxKind::Bite, heroEffectOrigin() + sf::Vector2f(10.f, -10.f), sf::Color(255, 120, 140), 0.3f, 0.1f);
            }
            const int d = enemyDamage(e, phys ? 0.9f : 1.f, !phys);
            const int hpBefore = hero.hp;
            if (damageHero(d, phys, fi, !phys)) {
                healEnemy(fi, hpBefore - hero.hp);
                if (e.kind == EnemyKind::Mimic && hero.gold > 0) {
                    const int g = std::min(hero.gold, 10 + depth * 2);
                    hero.gold -= g;
                    floatText(overHero + sf::Vector2f(0, 20), F("-{0} gold", g), sf::Color(255, 215, 80), 16, 0.2f);
                }
            }
            e.cd[1] = e.kind == EnemyKind::Queen ? 3 : 4;
            if (e.kind == EnemyKind::VampireLord) {
                // Blade Shadow starts once the feast resolves, even if a shield took the blow.
                e.cd[1] = 5;
                e.shadowHits = 3;
                floatText(overEnemy, T("BLADE SHADOW"), sf::Color(235, 90, 120), 18, 0.3f);
                addLog(F("{0} melts into the shadows: critical hits will miss it for 3 turns.", name));
                if (hero.cls == ClassType::Rogue) {
                    hero.critCurseTurns = 3;
                    floatText(overHero + sf::Vector2f(0, 20), T("CRIT CURSED"), sf::Color(235, 90, 120), 16, 0.4f);
                    addLog(T("The blood curse dulls your blades: less crit chance and no crit bonus for 3 turns."));
                }
            }
            break;
        }
        case Intent::Phase:
            if (storyLichHexReady(e)) {
                awakeMark(fi, false);
                // End-of-round status tick consumes one count before the next hero action.
                hero.weakTurns = std::max(hero.weakTurns, 2);
                addLog(T("The awakened Lich weakens your next action."));
                floatText(overHero, T("WEAKENED"), sf::Color(200, 130, 255), 16);
            }
            e.phaseTurns = e.kind == EnemyKind::Lich ? 2 : 3;   // the Lich phases every other turn, so it must also fade back
            addLog(F("{0} fades out of this world! (weapons -60%)", name));
            floatText(overEnemy, T("PHASED"), sf::Color(150, 210, 255), 18);
            burst(base, 30, sf::Color(150, 210, 255), 30.f, 120.f, 2.f, 4.f, 0.8f, -40.f, true);
            audio.play(Sfx::Frost, 60.f);
            e.cd[0] = 5;
            break;
        case Intent::Flurry: {
            e.lunge = 0.35f;
            addLog(e.kind == EnemyKind::Bat ? F("{0} attacks in a frenzy!", name) : F("{0} claws three times!", name));
            audio.play(e.kind == EnemyKind::Bat ? Sfx::Flap : foeAttackSfx(e.kind));
            for (int i = 0; i < 3 && hero.hp > 0 && e.alive; ++i) {
                fx(FxKind::Claw, heroEffectOrigin() + sf::Vector2f(randFloat(-10, 20), randFloat(-30, 10)), sf::Color(255, 230, 230), 0.25f, 0.08f * i, 0.8f, randFloat(-30.f, 30.f));
                damageHero(enemyDamage(e, 0.5f, false), true, fi, false);
            }
            (e.kind == EnemyKind::Bat ? e.cd[0] : e.cd[1]) = 3;
            break;
        }
        case Intent::Sunder: {
            e.lunge = 0.35f;
            const bool slime = e.kind == EnemyKind::Slime;
            addLog(slime ? F("{0} spits acid on your armor!", name)
                 : std::string(T(e.phase2 ? "Slag Drill! Your armor cracks." : "Tail Sweep! Your armor cracks.")));
            audio.play(slime ? Sfx::Bubble : Sfx::Smash);
            if (!slime) fx(FxKind::Slash, heroEffectOrigin() + sf::Vector2f(0, 20), sf::Color(255, 200, 150), 0.35f, 0.1f, 1.8f, 170.f);
            if (damageHero(enemyDamage(e, slime ? 0.7f : 1.2f, false), true, fi, false)) {
                hero.sunderTurns = 3;
                floatText(overHero, T("ARMOR BROKEN"), sf::Color(255, 180, 90), 16);
            }
            e.cd[1] = 4;
            break;
        }
        case Intent::Pact: {
            const int cost = e.maxHp / 10;
            e.hp = std::max(1, e.hp - cost);
            e.atk = std::min(e.atk, std::numeric_limits<int>::max() - 4) + 4;
            addLog(F("{0} makes a Dark Pact: it bleeds, but grows stronger!", name));
            floatText(overEnemy, T("ATK UP"), sf::Color(255, 80, 80), 20);
            burst(base, 40, sf::Color(255, 40, 40), 40.f, 160.f, 2.f, 4.f, 0.9f, -60.f, true);
            audio.play(Sfx::Roar, 60.f);
            e.cd[1] = 6;
            break;
        }
        case Intent::Fly:
            e.phase2 = true;
            e.cd[0] = 1;
            if (e.kind == EnemyKind::Dragon) {
                // Magma form: heals 20% and gets 20% stronger.
                auto grow = [](int& v) { v += std::min(v / 5, std::numeric_limits<int>::max() - v); };
                grow(e.atk);
                grow(e.def);
                grow(e.mr);
                healEnemy(fi, e.maxHp / 5, 0.3f);
                addLog(T("The Dragon's scales split open: MAGMA FORM! It heals and grows stronger."));
                floatText(overEnemy, T("MAGMA FORM"), sf::Color(255, 120, 60), 26, 0.f, true);
            } else {
                e.atk += std::min(e.atk / 4, std::numeric_limits<int>::max() - e.atk);
                addLog(T("The Demon Queen ASCENDS! Her power surges!"));
                floatText(overEnemy, T("ENRAGED"), sf::Color(255, 70, 60), 26, 0.f, true);
            }
            burst(base, 70, sf::Color(255, 60, 60), 80.f, 380.f, 2.f, 5.f, 1.f, 0.f, true);
            for (int k = 0; k < 3; ++k) fx(FxKind::Ring, base, sf::Color(255, 80, 60), 0.7f, k * 0.15f, 2.f + k);
            audio.play(Sfx::Roar);
            audio.cue(e.kind == EnemyKind::Dragon ? Sfx::MagmaPulse : Sfx::QueenRage, 90.f);
            if (e.kind == EnemyKind::Queen && !kingActive) audio.playTrack(Track::QueenRage, 1.f, 0.6f);   // same spot, phase 2
            addShake(18.f);
            flashWhite = 0.6f;
            zoom = 1.f;
            break;
    }
}

bool Game::queenProtected(const Enemy& enemy) const {
    if (kingActive) return false;
    if (enemy.kind == EnemyKind::DemonKing) return std::any_of(foes().begin(), foes().end(), [](const Enemy& foe) {
        return foe.kind == EnemyKind::Queen && foe.summoned && foe.alive && foe.hp > 0;
    });
    if (enemy.kind != EnemyKind::Queen || !enemy.summoned) return false;
    return std::any_of(foes().begin(), foes().end(), [](const Enemy& foe) {
        return foe.kind == EnemyKind::DemonKing && foe.alive && foe.hp > 0;
    });
}

bool Game::royalFury(const Enemy& enemy) const {
    if (kingActive || !enemy.alive || (enemy.kind != EnemyKind::Queen && enemy.kind != EnemyKind::DemonKing)) return false;
    const bool called = enemy.kind == EnemyKind::Queen ? enemy.summoned :
        std::any_of(foes().begin(), foes().end(), [](const Enemy& foe) { return foe.kind == EnemyKind::Queen && foe.summoned; });
    if (!called) return false;
    const EnemyKind partner = enemy.kind == EnemyKind::Queen ? EnemyKind::DemonKing : EnemyKind::Queen;
    return std::any_of(foes().begin(), foes().end(), [partner](const Enemy& foe) {
        return foe.kind == partner && !foe.alive;
    });
}

int Game::reduceQueenDamage(const Enemy& enemy, int damage) const {
    // Round odd hits up and preserve zero damage from absorption.
    return queenProtected(enemy) ? damage / 2 + damage % 2 : damage;
}

// The Demon Queen at half health calls the Demon King. He heals her and fights at
// her side. If three monsters already stand there, he waits for a free place.
void Game::demonKingArrives() {
    if (kingActive || foes().empty()) return;
    int qi = -1;
    for (int i = 0; i < foeCount(); ++i) {
        const Enemy& queen = foes()[i];
        if (queen.kind == EnemyKind::Queen && queen.alive && queen.hp > 0 &&
            queen.hp <= queen.maxHp / 2 && !queen.summoned) {
            qi = i;
            break;
        }
    }
    if (qi < 0) return;
    int slot = foeCount() < 3 ? foeCount() : -1;
    for (int i = 0; i < foeCount() && slot < 0; ++i)
        if (!foes()[i].alive && foes()[i].death >= 1.f) slot = i;
    if (slot < 0) return;
    foes()[qi].summoned = true;
    Enemy king = makeEnemy(EnemyKind::DemonKing, false, ELITE_NONE);
    king.cd[0] = king.cd[1] = 1;
    king.royalPowerTurns = 3;
    king.royalPowerFresh = true;
    foes()[qi].royalPowerTurns = 3;
    if (slot == foeCount()) {
        foes().push_back(king);
        battleStartHp.push_back(king.hp);
    } else {
        battleStartHp[slot] += king.maxHp;
        foes()[slot] = king;
    }
    chooseBossIntent(slot);
    const sf::Vector2f at = foeBase(slot);
    healEnemy(qi, foes()[qi].maxHp - foes()[qi].hp, 0.4f);
    addLog(T("The King fully heals and shields the Queen!"));
    floatText(at + sf::Vector2f(0.f, -40.f * foeScale(slot)), T("DEMON KING"), sf::Color(200, 110, 255), 24, 0.f, true);
    burst(at, 60, sf::Color(190, 80, 255), 60.f, 300.f, 2.f, 5.f, 1.f, -40.f, true);
    fx(FxKind::Ring, at, sf::Color(200, 90, 255), 0.7f, 0.f, 2.5f);
    fx(FxKind::Beam, foeBase(qi) + sf::Vector2f(0.f, 20.f * foeScale(qi)), sf::Color(200, 120, 255), 0.6f, 0.2f, foeScale(qi) / 3.f);
    audio.play(Sfx::KingHorn, 90.f);
    addShake(14.f);
    fixTarget();
}

// Travel and turn timing use the same scaled duration. Damage and status
// effects resolve when the projectile reaches the hero.
float Game::launchEnemyProjectile(int fi) {
    Enemy& e = foes()[fi];
    if (!e.alive || e.stunned || e.frozen || e.mirror) return 0.f;
    ProjKind projectile;
    float travel;
    switch (e.intent) {
        case Intent::Attack:
            if (!statsOf(e).magicBasic) return 0.f;
            projectile = e.kind == EnemyKind::Wraith ? ProjKind::Frost : ProjKind::DarkOrb;
            travel = 0.25f;
            break;
        case Intent::Heavy:
            if (!heavyMagic(e)) return 0.f;
            projectile = e.kind == EnemyKind::Dragon ? ProjKind::Fireball : ProjKind::DarkOrb;
            travel = 0.3f;
            break;
        case Intent::Fire:
            projectile = e.kind == EnemyKind::DemonKing ? ProjKind::DarkOrb : ProjKind::Fireball;
            travel = 0.3f;
            break;
        default:
            return 0.f;
    }
    travel *= spd();
    const float scale = foeScale(fi);
    auto origin = foePos(fi) + sf::Vector2f(-8.f * scale, -13.f * scale);
    if (e.kind == EnemyKind::Dragon) origin += sf::Vector2f(-12.f * scale, 0.f);
    projectiles.push_back(Projectile{origin, heroEffectOrigin(), 0.f, travel, 0.f, projectile});
    if (e.kind == EnemyKind::Dragon && e.intent == Intent::Heavy) {
        const auto velocity = (heroEffectOrigin() - origin) / travel;
        for (int k = 0; k < 24; ++k) {
            const float life = travel * randFloat(0.55f, 1.f);
            particles.push_back(Particle{origin, velocity * randFloat(0.7f, 1.f) + sf::Vector2f(0.f, randFloat(-95.f, 95.f)),
                                         life, life, randFloat(4.f, 8.f), 0.f, 0.97f,
                                         sf::Color(255, randInt(90, 200), 40), true});
        }
    }
    e.animatedIntent = e.intent;
    e.actionMotion = e.actionDuration = travel / 0.6f;
    audio.play(projectile == ProjKind::Fireball ? Sfx::Fire : Sfx::Zap, 70.f);
    return travel;
}

void Game::foeTurn(int fi, bool projectileImpact) {
    Enemy& e = foes()[fi];
    ++e.turn;
    if (kingActive) king.awakeningWards[fi] = 0;
    if (e.stunned || e.frozen) {
        addLog(e.frozen ? F("{0} is frozen and can't act!", foeName(e)) : F("{0} is stunned and can't act!", foeName(e)));
        floatText(foeBase(fi) + sf::Vector2f(0, -32.f * foeScale(fi)), "...", sf::Color(150, 200, 255), 22);
        e.stunned = e.frozen = false;
        return;
    }
    const EnemyKind kind = e.kind;
    const Intent intent = e.intent;
    const int oldHp = hero.hp;
    enemyAct(fi, projectileImpact);
    kingAwakeningAction(fi, intent, oldHp - hero.hp);
    if (kingActive && e.alive && hero.hp < oldHp) {
        const int rank = kingPathRank(4);
        if (rank) e.hp = std::min(e.maxHp, e.hp + (oldHp - std::max(0, hero.hp)) * (4 + 4 * rank) / 100);
    }
    if (kind == EnemyKind::Matriarch && hero.hp < oldHp) {
        hero.poisonTurns = std::max(hero.poisonTurns, 2);
        hero.poisonDmg = std::max(hero.poisonDmg, 4);
    }
    if (kind == EnemyKind::Lich && intent == Intent::Drain) hero.mp = std::max(0, hero.mp - 5);
    if (kind == EnemyKind::ForgeTitan && intent == Intent::Heavy) e.shieldTurns = 0;
}

// Damage over time and timers on one enemy. Returns true if it died.
bool Game::tickEnemyStatus(int fi) {
    Enemy& e = foes()[fi];
    const sf::Vector2f base = foeBase(fi);
    const sf::Vector2f p = base + sf::Vector2f(-30.f, -12.f * foeScale(fi));
    if (e.poisonTurns > 0) {
        const int d = reduceQueenDamage(e, kingAbsorbAwakeningWard(fi,
            std::max(1, static_cast<int>(e.poisonDmg * elemMul(e, E_POISON)))));
        e.hp -= d;
        kingAwakeningThreshold(e);
        --e.poisonTurns;
        floatText(p, "-" + std::to_string(d), sf::Color(150, 255, 90), 18, 0.35f);
        burst(base, 10, sf::Color(130, 230, 80), 20.f, 60.f, 2.f, 3.f, 0.8f, -60.f);
    }
    if (e.burnTurns > 0) {
        const int d = reduceQueenDamage(e, kingAbsorbAwakeningWard(fi,
            std::max(1, static_cast<int>(e.burnDmg * elemMul(e, E_FIRE)))));
        e.hp -= d;
        kingAwakeningThreshold(e);
        --e.burnTurns;
        floatText(p + sf::Vector2f(0, 20), "-" + std::to_string(d), sf::Color(255, 150, 60), 18, 0.5f);
        burst(base, 12, sf::Color(255, 140, 40), 20.f, 70.f, 2.f, 3.5f, 0.7f, -120.f, true);
    }
    if (e.elite == ELITE_REGEN && e.hp > 0) healEnemy(fi, std::max(1, e.maxHp / 20), 0.6f);
    if (e.weakTurns > 0) --e.weakTurns;
    if (e.shieldTurns > 0) --e.shieldTurns;
    if (e.phaseTurns > 0) --e.phaseTurns;
    return e.hp <= 0;
}

void Game::guardianRound() {
    if (!miniBoss(foes().front().kind) || !foes().front().alive) return;
    const Enemy& boss = foes().front();
    const EnemyKind kind = boss.kind;
    if (kind == EnemyKind::BoneLord && boss.turn > 0 && boss.turn % 3 == 0) {
        if (foeCount() == 1) {
            foes().push_back(makeGuardianAdd(kind));
            battleStartHp.push_back(foes().back().hp);
        } else if (!foes()[1].alive) {
            battleStartHp[1] += foes()[1].maxHp;
            foes()[1] = makeGuardianAdd(kind);
        } else return;
        addLog(T("The Bone Lord raises a skeleton."));
    } else if ((kind == EnemyKind::SlimeKing || kind == EnemyKind::PitLord) &&
               foeCount() == 1 + guardianPartner() && boss.hp * 2 <= boss.maxHp) {
        const int count = kind == EnemyKind::SlimeKing ? 2 : 1;
        for (int i = 0; i < count; ++i) {
            foes().push_back(makeGuardianAdd(kind));
            battleStartHp.push_back(foes().back().hp);
        }
        addLog(T(kind == EnemyKind::SlimeKing ? "The Slime King splits off two slimes." : "The Pit Lord summons a demon."));
    }
}

// End of a full round: damage over time, timers, resource regeneration, new intents.
void Game::endRound() {
    for (bool& g : mercGuard) g = false;   // the blow has landed: they stand up again
    if (storyAwakenedTrialActive())
        for (auto& foe : foes())
            if (foe.storyWard > 0 && turnCount >= foe.storyWardUntil) foe.storyWard = 0;
    kingEndRoundAwakening();
    for (int i = 0; i < foeCount(); ++i) {
        Enemy& e = foes()[i];
        if (!e.alive) continue;
        if (tickEnemyStatus(i)) {
            addLog(F("{0} succumbs to its wounds!", foeName(e)));
            onFoeDeath(i, 0.5f);
        }
    }
    if (allFoesDead() && hero.hp > 0) {
        winBattle();
        return;
    }
    tickHeroStatus();
    if (hero.hp <= 0) {
        loseBattle();
        return;
    }
    for (Enemy& e : foes()) {
        if (!e.alive) continue;
        for (int& c : e.cd) if (c > 0) --c;
        // The Queen can still attack in the round she summons the King; that
        // counts as her first empowered turn. The King starts next round.
        if (e.royalPowerFresh) e.royalPowerFresh = false;
        else if (e.royalPowerTurns > 0) --e.royalPowerTurns;
    }
    if (!kingActive) {
        guardianRound();
        demonKingArrives();   // waits for a free place if the Queen's court is full
    }
    for (int i = 0; i < foeCount(); ++i)
        if (foes()[i].alive) chooseIntent(i);
    aimFoes();
    if (!kingActive && !(profile.seenTips & TipHeavy) && std::any_of(foes().begin(), foes().end(),
            [](const Enemy& e) { return e.alive && e.intent == Intent::Heavy; }))
        contextTip(TipHeavy, "Watch enemy intentions. Defend before a heavy hit.");
    fixTarget();
}

void Game::tickHeroStatus() {
    const sf::Vector2f p = heroEffectOrigin() + sf::Vector2f(30.f, -40.f);
    if (hero.poisonTurns > 0 && hero.hp > 0) {
        applyHeroDamage(hero.poisonDmg);
        --hero.poisonTurns;
        floatText(p, "-" + std::to_string(hero.poisonDmg), sf::Color(150, 255, 90), 18, 0.35f);
        burst(heroEffectOrigin(), 10, sf::Color(130, 230, 80), 20.f, 60.f, 2.f, 3.f, 0.8f, -60.f);
        addLog(F("Poison deals {0} damage.", hero.poisonDmg));
    }
    if (hero.burnTurns > 0 && hero.hp > 0) {
        applyHeroDamage(hero.burnDmg);
        --hero.burnTurns;
        floatText(p + sf::Vector2f(0, 20), "-" + std::to_string(hero.burnDmg), sf::Color(255, 150, 60), 18, 0.5f);
        burst(heroEffectOrigin(), 12, sf::Color(255, 140, 40), 20.f, 70.f, 2.f, 3.5f, 0.7f, -120.f, true);
        addLog(F("You burn for {0} damage.", hero.burnDmg));
    }
    if (hero.weakTurns > 0) --hero.weakTurns;
    if (hero.sunderTurns > 0) --hero.sunderTurns;
    if (hero.smokeTurns > 0) --hero.smokeTurns;
    if (hero.barrierTurns > 0 && --hero.barrierTurns == 0) {
        hero.barrier = 0;
        classCombat.mirrorPercent = 0;
    }
    classCombat.counterReady = false;
    for (int& c : hero.skillCd) if (c > 0) --c;
    const int regen = info().regen + (hero.cls == ClassType::Mage && hasPerk(1, 1) ? 4 : 0)
                    + (hero.cls == ClassType::MartialArtist && hasPerk(2, 0) ? 2 : 0) + 3 * awakePerk(AP_REGEN);
    hero.mp = std::min(hero.maxMp, hero.mp + regen);
    hero.defending = false;
}

void Game::loseBattle() {
    hero.hp = 0;
    result = BattleResult::Lost;
    endTimer = 1.4f;
    actQueue.clear();
    addLog(T("You collapse..."));
    burst(heroEffectOrigin(), 40, sf::Color(200, 30, 30), 40.f, 200.f, 2.f, 4.f, 1.f, 200.f);
}

// A foe has died: XP and gold are collected now, its death animation starts after delay.
void Game::onFoeDeath(int fi, float delay) {
    Enemy& e = foes()[fi];
    if (!e.alive || (kingBoneRise(fi) || (kingActive && kingRevive(fi)))) return;
    const EnemyStats& st = statsOf(e);
    e.alive = false;
    e.hp = 0;
    e.death = -delay;
    if (kingActive) return;
    if (awakePerk(AP_KILLHEAL) > 0 && hero.hp > 0) hero.hp = std::min(hero.maxHp, hero.hp + std::max(1, hero.maxHp * 8 / 100));
    battleXp += static_cast<int>(st.xp * diff().xpMul * (e.elite >= 0 ? 2.f : 1.f) * (e.follower ? 0.7f : 1.f));
    battleGold += static_cast<int>(st.gold * (e.elite >= 0 ? 3.f : 1.f) * (e.follower ? 0.6f : 1.f) * randFloat(0.8f, 1.2f) *
                                   (cursed(CU_GOLD) ? 0.75f : 1.f));
    ++hero.kills;
    ++profile.bestiary[static_cast<int>(e.kind)];
    checkTamerUnlock();
    if (hero.cls == ClassType::Necromancer && e.graveMarked) {
        classCombat.bones = std::min(3, classCombat.bones + 1);
        if (hasPerk(1, 1)) hero.mp = std::min(hero.maxMp, hero.mp + 4);
        addLog(T("A marked foe grants a Bone charge."));
    }
    if (e.elite >= 0) {
        ++profile.eliteKills;
        ++runEliteKills;
        if (profile.eliteKills >= 10) unlock(ACH_ELITE);
    }
    if (e.kind == EnemyKind::Mimic) unlock(ACH_MIMIC);
    if (e.kind == EnemyKind::Dragon) unlock(ACH_DRAGON);
    if (e.kind == EnemyKind::Queen) unlock(ACH_QUEEN);
    killAchievements(e);
    addLog(F("You defeated {0}!", foeName(e)));
    playLater(foeDieSfx(e.kind), delay + 0.1f);
    if (fi == targetIdx) fixTarget();
}

// Achievements for defeating a monster (outside the Demon King mode).
void Game::killAchievements(const Enemy& e) {
    using K = EnemyKind;
    static const K CLASS_BOSS[ORIGINAL_CLASS_COUNT] = {K::Queen, K::Dragon, K::GoblinElder, K::Dragon, K::VampireLord, K::Lich,
                                              K::DemonKing, K::ForgeTitan, K::Dragon, K::OgreChief, K::BoneLord, K::MimicKing};
    const int c = static_cast<int>(hero.cls);
    const bool magma = e.kind == K::Dragon && e.phase2;
    if (c < ORIGINAL_CLASS_COUNT && e.kind == CLASS_BOSS[c] && (hero.cls != ClassType::Mage || magma)) unlock(static_cast<Ach>(ACH_CLASS_BOSS + c));
    if (e.kind == K::VampireLord) unlock(ACH_VAMPIRE);
    if (e.kind == K::GoblinElder) unlock(ACH_ELDER);
    if (e.kind == K::MimicKing) unlock(ACH_MIMIC_KING);
    if (e.kind == K::DemonKing) unlock(ACH_DEMON_KING);
    if (magma) unlock(ACH_MAGMA);
    bool guardians = true, all = true;
    for (int k = 0; k < ENEMY_KINDS; ++k) {
        if (profile.bestiary[k] > 0) continue;
        all = false;
        if (k >= BASE_ENEMY_KINDS && k != static_cast<int>(K::DemonKing)) guardians = false;
    }
    if (guardians) unlock(ACH_GUARDIANS);
    if (all) unlock(ACH_SCHOLAR);
    if (profile.monsterKills() >= 500) unlock(ACH_SLAYER);
    if (difficulty == ESCALATION_DIFFICULTY && hero.kills >= 100) unlock(ACH_ESCALATION_100);
}

void Game::settleAltarTrial() {
    if (!allFoesDead() || hero.altarTrial == AltarTrial::None) return;
    const auto trial = hero.altarTrial;
    auto reward = [&](int slot, int rarity) {
        hero.altarReward = genItem(slot, rarity, depth, hero.cls);
        claimAltarReward();
        if (hero.altarReward.valid()) addLog(T("Reward held safely. Free a bag slot to claim it."));
    };
    if (trial == AltarTrial::Dragons) {
        if (foeCount() != 3 || !std::all_of(foes().begin(), foes().end(),
                                         [](const Enemy& e) { return e.kind == EnemyKind::Dragon; })) return;
        addLog(T("Dragon Covenant fulfilled. Legendary equipment earned."));
        reward(randInt(0, SLOT_COUNT - 1), R_LEGEND);
    } else if (trial == AltarTrial::Court) {
        if (!std::any_of(foes().begin(), foes().end(), [](const Enemy& e) { return e.kind == EnemyKind::Queen; })) return;
        unlock(ACH_COURT);
        addLog(T("Court Sigil unlocked for future runs."));
    } else {
        if (hero.trialMob != battleMob) return;
        if (trial == AltarTrial::Debt) battleGold = 0;
        hero.trialMob = -1;
        if (hero.trialWinsLeft > 1) {
            --hero.trialWinsLeft;
            addLog(F("{0} trial victory left.", hero.trialWinsLeft));
            return;
        }
        switch (trial) {
            case AltarTrial::Might: {
                const int pts = altarTrialPoints(hero.trialRarity);
                hero.statPoints += pts;
                toast(T("Trial completed"), F("+{0} attribute points", pts), sf::Color(204, 152, 237));
                break;
            }
            case AltarTrial::Borrowed: hero.statPoints += 3; break;
            case AltarTrial::Hourglass: hero.statPoints += 4; break;
            case AltarTrial::Satchel: reward(SLOT_ARMOR, R_EPIC); break;
            case AltarTrial::LastStand:
                hero.altarPrizeDepth = depth;
                hero.altarPrizeSlots = (1 << SLOT_COUNT) - 1;
                break;
            case AltarTrial::Mirror:
                hero.altarPrizeDepth = depth;
                hero.altarPrizeSlots = (1 << SLOT_WEAPON) | (1 << SLOT_ARMOR);
                break;
            case AltarTrial::Seal:
                if (hero.hp * 2LL >= hero.maxHp) reward(SLOT_RING, R_EPIC);
                else addLog(T("The Unbroken Seal failed. You finished below half HP."));
                break;
            default: break;
        }
        addLog(T("The altar trial has ended."));
    }
    hero.altarTrial = AltarTrial::None;
    hero.trialMob = -1;
    hero.trialWinsLeft = 0;
}

void Game::winBattle() {
    if (kingInParty()) { result = BattleResult::Won; return; }
    if (hero.cls == ClassType::Tamer && hasPerk(2, 0))
        for (Merc& m : mercs) if (m.isPet() && !m.down) m.hp = std::min(mercStats(m).maxHp, m.hp + std::max(1, mercStats(m).maxHp / 10));
    bool boss = false;
    int count = 0;
    for (const Enemy& e : foes()) { boss = boss || statsOf(e).boss; ++count; }
    result = BattleResult::Won;
    settleAltarTrial();
    endTimer = boss ? 2.2f : 1.3f;
    actQueue.clear();
    pendingEnemyImpact = -1;
    actTimer = -1.f;
    unlock(ACH_FIRST);
    if (count >= 3 && !battleHurt) unlock(ACH_UNTOUCH);
    if (boss && !kingActive) {
        hero.bossBlessing = BossBlessing::None;
        settleBloodOath();
        addShake(20.f);
        flashWhite = 0.7f;
    }
}

// Returns true if the hero gained at least one level.
bool Game::gainXp(int amount) {
    hero.xp += amount;
    bool leveled = false;
    while (hero.xp >= hero.xpNext) {
        hero.xp -= hero.xpNext;
        ++hero.level;
        hero.xpNext = 20 + 15 * (hero.level - 1);
        const int points = levelAttributePoints(hero.level);
        hero.statPoints += points;
        recalcStats();
        hero.hp = std::min(hero.maxHp, hero.hp + hero.maxHp * 3 / 10);
        addLog(F("LEVEL UP! Lv {0}  (+{1} attribute points)", hero.level, points));
        floatText(hero.pos + sf::Vector2f(0, -45), T("LEVEL UP!"), sf::Color(255, 215, 80), 24, 0.3f, true);
        burst(hero.pos, 50, sf::Color(255, 220, 100), 40.f, 180.f, 1.5f, 3.5f, 1.2f, -40.f, true);
        playLater(Sfx::LevelUp, 0.3f);
        leveled = true;
    }
    return leveled;
}

int rollRarity(int depth, int bonus) {
    const int roll = randInt(1, 100);
    if (roll > 100 - std::min(5, 1 + depth / 6 + (bonus > 0 ? 2 : 0))) return R_LEGEND;
    const int r = roll + bonus;
    if (r > 88 - depth) return R_EPIC;
    if (r > 55 - depth) return R_RARE;
    return R_COMMON;
}

void Game::rollLoot(const Enemy& e) {
    if (e.elite >= 0) {   // elites always drop good gear
        addItem(genItem(randInt(0, SLOT_COUNT - 1), std::max<int>(R_RARE, rollRarity(depth, 25)), depth, hero.cls), true);
        return;
    }
    const int roll = randInt(1, 100);
    if (roll <= 10) {
        ++hero.cons[C_POTION];
        addLog(T("It dropped a Potion!"));
        floatText(hero.pos + sf::Vector2f(0, -30), T("+Potion"), sf::Color(255, 110, 130), 16, 0.9f);
        playLater(Sfx::Pickup, 0.9f);
    } else if (roll <= 14) {
        ++hero.cons[C_ETHER];
        addLog(T("It dropped an Ether!"));
        playLater(Sfx::Pickup, 0.9f);
    } else if (roll <= 18) {
        ++hero.cons[C_BOMB];
        addLog(T("It dropped a Bomb!"));
        playLater(Sfx::Pickup, 0.9f);
    } else if (roll <= 34) {
        addItem(genItem(randInt(0, SLOT_COUNT - 1), rollRarity(depth, 0), depth, hero.cls), true);
        playLater(Sfx::Pickup, 0.9f);
    }
}

void Game::finishBattle() {
    if (kingActive) { finishKingBattle(); return; }
    battleBlessing = BossBlessing::None;
    shrineCurse = false;
    Mob& mob = mobs[battleMob];
    // damage total for the run summary: HP the enemies lost during this fight
    for (std::size_t i = 0; i < battleStartHp.size() && i < mob.squad.size(); ++i)
        hero.stats.dealt += std::max(0, battleStartHp[i] - std::max(0, mob.squad[i].hp));
    battleStartHp.clear();
    hero.poisonTurns = hero.burnTurns = hero.weakTurns = hero.sunderTurns = 0;
    hero.defending = false;
    hero.smokeTurns = hero.barrier = hero.barrierTurns = 0;
    clearEffects();
    heroPose = Pose::Idle;
    bool leveled = false;
    const BattleResult res = result;
    battleMob = -1;
    result = BattleResult::None;
    itemMenu = false;

    switch (res) {
        case BattleResult::Won: {
            bool finalBoss = false, dragon = false;
            for (const Enemy& e : mob.squad) {
                finalBoss = finalBoss || statsOf(e).final;
                dragon = dragon || e.kind == EnemyKind::Dragon;
            }
            if (finalBoss && !endless()) {
                endText = T("The Demon Queen has fallen. The dungeon is silent once more.");
                finishRun(true);
                state = State::Victory;
                endScreenTime = 0.f;
                audio.play(Sfx::Victory);
                audio.playTrack(Track::Calm, 1.1f);
                return;
            }
            state = State::Exploring;
            const int xp = battleXp;
            addLog(F("+{0} XP, +{1} gold", xp, battleGold));
            floatText(mob.pos + sf::Vector2f(0, -20), F("+{0} XP", xp), sf::Color(140, 220, 255), 16);
            floatText(mob.pos + sf::Vector2f(0, -2), F("+{0} gold", battleGold), sf::Color(255, 215, 80), 14, 0.3f);
            burst(mob.pos, 30, sf::Color(255, 200, 120), 40.f, 150.f, 1.5f, 3.5f, 0.8f, 0.f, true);
            gainGold(battleGold);
            leveled = gainXp(xp);
            if (dragon) {
                hero.cons[C_POTION] += 2;
                hero.statPoints += 3;
                leveled = true;
                addLog(T("Dragon's hoard: 2 Potions and a Dragon Heart (+3 attribute points)!"));
                addItem(genItem(SLOT_WEAPON, R_EPIC, depth, hero.cls), true);
                playLater(Sfx::Pickup, 0.9f);
            } else if (nodeType == NodeType::Mystery && mysteryFight == 0) {
                addItem(genItem(randInt(0, SLOT_COUNT - 1), R_RARE, depth, hero.cls), true);
            } else if (miniBoss(mob.squad.front().kind)) {
                ++hero.statPoints;
                addItem(genItem(randInt(0, SLOT_COUNT - 1), R_EPIC, depth, hero.cls), true);
            } else if (finalBoss) {
                addLog(T("The Queen falls... but the Abyss goes deeper."));
                hero.cons[C_POTION] += 2;
                addItem(genItem(randInt(0, SLOT_COUNT - 1), chance(20) ? R_LEGEND : R_EPIC, depth, hero.cls), true);
            } else {
                for (const Enemy& e : mob.squad) rollLoot(e);
            }
            if (roomClear()) {
                ++hero.stats.rooms;
                if (nodeType == NodeType::Cursed) {
                    addLog(T("The curse breaks! A Legendary prize, and a Cursed Altar rises from the floor."));
                    addItem(genItem(randInt(0, SLOT_COUNT - 1), R_LEGEND, depth, hero.cls), true);
                    playLater(Sfx::Pickup, 0.9f);
                    openCursedAltar();
                    unlock(ACH_CURSED_ROOM);
                }
                const int heal = hero.maxHp / 10;
                hero.hp = std::min(hero.maxHp, hero.hp + heal);
                addLog(F("Room cleared! +{0} HP. The door is open.", heal));
                playLater(Sfx::Door, 0.5f);
                burst({(MAP_W - 0.5f) * TILE, DOOR_Y * TILE + TILE / 2.f}, 40,
                      sf::Color(120, 255, 150), 30.f, 140.f, 1.5f, 3.5f, 1.2f, 0.f, true);
                audio.playTrack(nodeType == NodeType::Cursed ? Track::ExploreAltar : Track::Calm, themeDef().musicPitch);
            } else {
                audio.playTrack(Track::Explore, themeDef().musicPitch);
            }
            hero.safeTimer = 0.8f;
            break;
        }
        case BattleResult::Lost:
            endText = F("You fell at depth {0} ({1}).", depth, T(themeDef().name));
            finishRun(false);
            state = State::GameOver;
            endScreenTime = 0.f;
            audio.play(Sfx::GameOver);
            audio.playTrack(Track::Menu, 0.8f);
            return;
        case BattleResult::Fled: {
            state = State::Exploring;
            const sf::Vector2f away = normalized(hero.pos - mob.pos);
            moveWithSlide(hero.pos, (length(away) > 0.f ? away : sf::Vector2f(-1.f, 0.f)) * 50.f, PLAYER_R);
            hero.safeTimer = 2.f;
            audio.playTrack(Track::Explore, themeDef().musicPitch);
            break;
        }
        case BattleResult::None:
            break;
    }
    if (endless() && depth >= queenDepth() + 8) unlock(ACH_ABYSS);    // 8 depths past the Queen
    if (endless() && depth >= queenDepth() + 16) unlock(ACH_ENDLESS); // 16 depths past the Queen
    if (endless() && depth >= queenDepth() + 24) unlock(ACH_LEGEND_DEEP);
    if (leveled && perkPending()) openPerkChoice();
    else if (leveled && hero.statPoints > 0) openCharacter(true);
}

void Game::updateBattle(float dt) {
    if (battleIntro > 0.f) battleIntro = std::max(0.f, battleIntro - dt);
    for (float& f : mercFlash) f = std::max(0.f, f - dt);
    for (int i = 0; i < MERC_MAX; ++i) {
        if (mercWait[i] > 0.f) mercWait[i] = std::max(0.f, mercWait[i] - dt);
        else mercLunge[i] = std::max(0.f, mercLunge[i] - dt);
    }
    heroLunge = std::max(0.f, heroLunge - dt);
    heroFlash = std::max(0.f, heroFlash - dt);
    auto approach = [&](float& shown, float& ghost, float target) {
        shown += (target - shown) * std::min(1.f, dt * 12.f);
        if (ghost < shown) ghost = shown;
        ghost = std::max(shown, ghost - dt * 40.f);
    };
    approach(shownHeroHp, ghostHeroHp, static_cast<float>(std::max(0, hero.hp)));
    for (int i = 0; i < foeCount(); ++i) {
        Enemy& e = foes()[i];
        e.flash = std::max(0.f, e.flash - dt);
        e.lunge = std::max(0.f, e.lunge - dt);
        e.actionMotion = std::max(0.f, e.actionMotion - dt);
        e.knock = std::max(0.f, e.knock - dt * 90.f);
        if (e.death != 0.f && e.death < 1.f) e.death = std::min(1.f, e.death + dt / 0.9f);
        if (e.death > 0.f && e.death - dt / 0.9f <= 0.f) {   // the death animation just started
            burst(foeBase(i), statsOf(e).boss ? 120 : 50, statsOf(e).deathColor, 60.f, 320.f, 2.f, 5.f, 1.1f, 150.f, true);
            fx(FxKind::Ring, foeBase(i), statsOf(e).deathColor, 0.6f, 0.f, 1.5f);
        }
        approach(e.shownHp, e.ghostHp, static_cast<float>(std::max(0, e.hp)));
        if (e.hitDelay > 0.f) {
            e.hitDelay -= dt;
            if (e.hitDelay <= 0.f) {
                e.flash = 0.22f;
                e.knock = e.hitHeavy ? 28.f : 14.f;
                addShake(e.hitStrength);
                burst(foeBase(i), e.hitHeavy ? 26 : 14, sf::Color(255, 240, 200), 80.f, 240.f, 1.5f, 3.5f, 0.45f, 300.f, true);
                if (e.hitHeavy) {
                    hitStop = 0.07f;
                    fx(FxKind::Impact, foeBase(i) + sf::Vector2f(-10.f, -8.f * foeScale(i)), sf::Color(255, 240, 200), 0.3f, 0.f, 1.2f);
                }
                e.hitStrength = 0.f;
                e.hitHeavy = false;
                e.hitDelay = -1.f;
            }
        }
    }

    if (actTimer > 0.f && result == BattleResult::None) {
        actTimer -= dt;
        if (actTimer <= 0.f) {
            actTimer = -1.f;
            if (pendingEnemyImpact >= 0 || !actQueue.empty()) {
                int fi = pendingEnemyImpact;
                const bool projectileImpact = fi >= 0;
                pendingEnemyImpact = -1;
                if (fi < 0) {
                    fi = actQueue.front();
                    if (kingActive && king.command && !kingReleased && foes()[fi].alive &&
                        !foes()[fi].stunned && !foes()[fi].frozen) {
                        actTimer = 0.001f;
                        return;
                    }
                    if (kingActive) kingReleased = false;
                    actQueue.erase(actQueue.begin());
                    actTimer = launchEnemyProjectile(fi);
                    if (actTimer > 0.f) {
                        pendingEnemyImpact = fi;
                        return;
                    }
                }
                if (foes()[fi].alive) foeTurn(fi, projectileImpact);
                if (hero.hp <= 0) {
                    if (kingActive) kingKiller = fi;
                    loseBattle();
                } else if (allFoesDead()) {
                    winBattle();
                } else if (!actQueue.empty()) {
                    actTimer = 0.55f * spd();
                } else {
                    endRound();
                    if (result == BattleResult::None) actTimer = 0.3f * spd();
                }
            }
        }
    }
    if (endTimer > 0.f) {
        endTimer -= dt;
        if (endTimer <= 0.f) {
            endTimer = -1.f;
            finishBattle();
        }
    }
}
