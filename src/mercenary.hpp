// mercenary.hpp - mercenaries in Heroes Mode: hire one at a campfire, they fight beside you
// (they act after you, enemies sometimes hit them), they get back up when you rest.
// Winning a run with a mercenary gives affinity and opens the bar, where you talk to them.
// Included from screens.hpp. None of this uses the game's random numbers unless a mercenary
// is actually in the party, so normal runs play exactly as before.
#pragma once


bool Game::mercEnabled() const {
    return !kingActive && (mode == 0 || mode == 1) && difficulty >= 1;   // Normal, Hard (all curses), Escalation
}

int Game::mercCount() const {
    int n = 0;
    for (const Merc& m : mercs) n += m.occupied();
    return n;
}

int Game::mercsAlive() const {
    int n = 0;
    for (const Merc& m : mercs) n += m.occupied() && !m.down && m.hp > 0;
    return n;
}

void Game::resetMercs() {
    for (Merc& m : mercs) m = Merc{};
    mercHiredDepth = -1;
    stashSend = false;
}

// Which hero (if any) rests by this campfire. The same seed and depth always give the same answer.
int Game::mercOffer() const {
    if (!mercEnabled() || mercCount() >= MERC_MAX || mercHiredDepth == depth) return -1;
    {   // a message left with the bartender: that hero rests at your next campfire
        unsigned wanted = profile.mercRequest & ~(1u << static_cast<int>(hero.cls));
        for (const Merc& m : mercs) if (m.cls >= 0) wanted &= ~(1u << m.cls);
        for (int c = 0; c < ORIGINAL_CLASS_COUNT; ++c) if (wanted >> c & 1u) return c;
    }
    unsigned h = runSeed * 2654435761u ^ (static_cast<unsigned>(depth) * 40503u + 977u);
    h ^= h >> 13;
    h *= 0x5bd1e995u;
    h ^= h >> 15;
    if (static_cast<int>(h % 100u) >= MERC_OFFER_PCT) return -1;
    int pool[ORIGINAL_CLASS_COUNT], n = 0;
    for (int c = 0; c < ORIGINAL_CLASS_COUNT; ++c) {
        bool taken = c == static_cast<int>(hero.cls);
        for (const Merc& m : mercs) taken = taken || m.cls == c;
        if (!taken) pool[n++] = c;
    }
    return n ? pool[(h >> 8) % static_cast<unsigned>(n)] : -1;
}

int Game::mercPrice() const { return 50 + 10 * depth; }

// Plain class stats at the hero's level, plus what affinity gives (see merc_data.hpp).
Game::MercStats Game::mercStats(const Merc& m) const {
    if (m.isPet()) {
        const EnemyStats& e = ENEMIES[m.petKind];
        const int lv = std::max(1, hero.level);
        const int awakePct = m.petAwakened ? 10 : 0;
        const int packAtk = hero.cls == ClassType::Tamer && hasPerk(0, 1) ? 15 : 0;
        const int guard = hero.cls == ClassType::Tamer && hasPerk(1, 0) ? 3 : 0;
        return {std::max(1, e.hp + (lv - 1) * 4), std::max(1, (e.atk + (lv - 1) * 2) * (100 + awakePct + packAtk) / 100),
                e.magicBasic ? (e.atk + (lv - 1) * 2) * (100 + awakePct + packAtk) / 100 : 0,
                e.def + (lv - 1) / 3 + (m.petAwakened ? 2 : 0) + guard,
                e.mr + (lv - 1) / 3 + (m.petAwakened ? 2 : 0) + guard};
    }
    Hero t;
    t.cls = static_cast<ClassType>(std::clamp(m.cls, 0, ORIGINAL_CLASS_COUNT - 1));
    t.level = hero.level;
    for (int i = 0; i < ATTR_COUNT; ++i) t.attr[i] = CLASSES[static_cast<int>(t.cls)].attrs[i] + (hero.level - 1);
    deriveStats(t);
    const int lvl = mercLevel(profile.mercPoints[std::clamp(m.cls, 0, ORIGINAL_CLASS_COUNT - 1)]);
    const int hpPct = (lvl >= 1 ? 3 : 0) + (lvl >= 4 ? 5 : 0) + (lvl >= 5 ? 5 : 0) + (lvl >= 6 ? 3 : 0) + (lvl >= 8 ? 5 : 0) + (lvl >= 10 ? 5 : 0);
    const int atkPct = (lvl >= 2 ? 3 : 0) + (lvl >= 4 ? 5 : 0) + (lvl >= 5 ? 5 : 0) + (lvl >= 7 ? 3 : 0) + (lvl >= 9 ? 5 : 0) + (lvl >= 10 ? 5 : 0);
    const int gear = 10 * profile.mercGear[std::clamp(m.cls, 0, ORIGINAL_CLASS_COUNT - 1)];   // the armorer
    return {t.maxHp * (100 + hpPct + gear) / 100, t.atk * (100 + atkPct + gear) / 100, t.mag * (100 + atkPct + gear) / 100, t.def, t.mr};
}

std::string Game::companionName(int idx) const {
    if (idx < 0 || idx >= MERC_MAX) return T("Companion");
    const Merc& m = mercs[idx];
    if (m.isPet()) return F("Tamed {0}", T(ENEMIES[m.petKind].name));
    if (m.cls >= 0 && m.cls < ORIGINAL_CLASS_COUNT) return MERC_LORE[m.cls].name;
    return T("Companion");
}

bool Game::tameableEnemy(const Enemy& foe) const {
    const int k = static_cast<int>(foe.kind);
    return foe.alive && foe.hp > 0 && k >= 0 && k < 4 && !ENEMIES[k].boss;
}

bool Game::tameEnemy(int foe, bool activeSkill) {
    if (hero.cls != ClassType::Tamer || foe < 0 || foe >= foeCount() || mercCount() >= MERC_MAX) return false;
    Enemy& e = foes()[foe];
    if (!tameableEnemy(e) || e.hp * 100 > e.maxHp * (hasPerk(0, 0) ? 35 : 25)) return false;
    if (!activeSkill) {
        unsigned h = runSeed ^ (static_cast<unsigned>(depth + 1) * 0x9e3779b9u) ^
                     (static_cast<unsigned>(++tamerHitSerial) * 0x85ebca6bu) ^ static_cast<unsigned>(turnCount * 0xc2b2ae35u);
        h ^= h >> 16; h *= 0x7feb352du; h ^= h >> 15;
        if (h % 100u >= 25u) return false;
    }
    int slot = -1;
    for (int i = 0; i < MERC_MAX; ++i) if (!mercs[i].occupied()) { slot = i; break; }
    if (slot < 0) return false;
    Merc pet; pet.cls = -2; pet.petKind = static_cast<int>(e.kind); pet.petAwakened = hero.awakened;
    pet.hp = ENEMIES[pet.petKind].hp + (hero.level - 1) * 4;
    mercs[slot] = pet;
    fxs.push_back(Fx{FxKind::PetCall, foeBase(foe) + sf::Vector2f(0.f, -20.f), 0.f, 0.55f, 0.02f, 0.f, 32.f, sf::Color::White});
    e.alive = false;
    const std::string name = companionName(slot);
    addLog(F("{0} joins your pack!", name));
    toast(T("Monster tamed"), name, sf::Color(150, 230, 140));
    audio.cue(Sfx::HolyChime, 65.f);
    return true;
}

void Game::checkTamerUnlock() {
    if (profile.bestiary[static_cast<int>(EnemyKind::Slime)] >= 100 && !(profile.secretUnlock & 1u)) {
        profile.secretUnlock |= 1u;
        saveProfile();
        toast(T("Secret hero unlocked!"), T("The Monster Tamer is ready in Secret Heroes."), sf::Color(150, 230, 140));
    }
}

bool Game::hireMerc() {
    const int c = mercOffer();
    if (c < 0 || c == static_cast<int>(hero.cls)) return false;   // never the hero you are playing
    for (const Merc& m : mercs) if (m.cls == c) return false;
    if (hero.gold < mercPrice()) {
        addLog(T("You cannot afford a mercenary."));
        audio.play(Sfx::Error);
        return false;
    }
    for (Merc& m : mercs) {
        if (m.occupied()) continue;
        hero.gold -= mercPrice();
        m = Merc{};
        m.cls = c;
        m.hp = mercStats(m).maxHp;
        mercHiredDepth = depth;
        profile.mercMet |= 1u << c;
        if (profile.mercRequest >> c & 1u) profile.barBell |= 1u << c;   // came because you asked: the bar's bell rings for them
        profile.mercRequest &= ~(1u << c);
        audio.play(Sfx::Coin);
        addLog(F("{0} joins you.", MERC_LORE[c].name));
        toast(F("{0} joins you.", MERC_LORE[c].name), T(CLASSES[c].name), CLASSES[c].color);
        saveProfile();
        return true;
    }
    return false;
}

int Game::mercPickAlive() {
    int pool[MERC_MAX], n = 0;
    for (int i = 0; i < MERC_MAX; ++i) if (mercs[i].occupied() && !mercs[i].down && mercs[i].hp > 0) pool[n++] = i;
    return n ? pool[n == 1 ? 0 : randInt(0, n - 1)] : -1;
}

// ---------- Who an enemy goes for ----------
// No random numbers: the same fight always makes the same choice. The hero is the main target; a hurt
// mercenary, one it can finish, or a soft target for a sneaky monster is worth more. A foe likes to change
// from the one it hit last, so the blows spread. Without mercenaries this is never called.
static bool skirmisherKind(EnemyKind k) {
    switch (k) {
        case EnemyKind::Bat: case EnemyKind::Wraith: case EnemyKind::Shaman: case EnemyKind::Skeleton:
        case EnemyKind::Lizard: case EnemyKind::Lich: case EnemyKind::GoblinElder: case EnemyKind::VampireLord:
            return true;
        default: return false;
    }
}

static bool softClass(int cls) {
    const ClassType c = static_cast<ClassType>(cls);
    return c == ClassType::Archer || c == ClassType::Mage || c == ClassType::Necromancer ||
           c == ClassType::Spellblade || c == ClassType::Rogue || c == ClassType::Runesmith;
}

int Game::pickFoeAim(int fi) const {
    if (kingActive || mercsAlive() == 0) return -1;
    const Enemy& e = foes()[fi];
    const bool heavy = e.intent == Intent::Heavy;
    const int est = enemyRawDamage(e, heavy ? heavyMult(e) : 1.f, heavy ? heavyMagic(e) : statsOf(e).magicBasic);
    const bool skirmisher = skirmisherKind(e.kind);
    int best = -1;
    int bestScore = 40 + (skirmisher ? 0 : 12);   // the hero
    if (hero.hp * 100 <= hero.maxHp * 35) bestScore += 25;
    if (hero.hp <= est) bestScore += 45;
    if (hero.barrier > 0) bestScore -= 10;
    if (e.lastAim == -1) bestScore -= 9;
    for (int i = 0; i < MERC_MAX; ++i) {
        if (!mercValid(i)) continue;
        const Merc& m = mercs[i];
        const int maxHp = std::max(1, mercStats(m).maxHp);
        int score = 34 + (100 - m.hp * 100 / maxHp) * 30 / 100;
        if (m.hp <= est) score += 45;
        if (skirmisher && softClass(m.cls)) score += 18;
        if (e.lastAim == i) score -= 9;
        if (score > bestScore) { bestScore = score; best = i; }
    }
    return best;
}

void Game::aimFoes() {
    if (kingActive) return;
    for (int i = 0; i < foeCount(); ++i)
        if (foes()[i].alive) foes()[i].aim = mercsAlive() > 0 ? pickFoeAim(i) : -1;
}

// "-> You" or "-> Roland" under a foe's next move, only when there is someone else to pick.
std::string Game::aimLabel(const Enemy& e) const {
    if (kingActive || mercsAlive() == 0 || e.stunned || e.frozen) return "";
    if (e.aim == -1) return std::string("-> ") + T("You");
    if (mercValid(e.aim)) return std::string("-> ") + companionName(e.aim);
    return "";
}

bool Game::mercHurt() const {
    return mostHurtMerc() >= 0;
}

int Game::mostHurtMerc() const {
    int best = -1, bestMissing = 0;
    for (int i = 0; i < MERC_MAX; ++i) {
        if (!mercValid(i) && !(mercs[i].isPet() && mercs[i].down)) continue;
        if (mercs[i].down) return i;
        const int missing = mercStats(mercs[i]).maxHp - mercs[i].hp;
        if (missing > bestMissing) { bestMissing = missing; best = i; }
    }
    return best;
}

int Game::mercPotionHeal(int idx) const {
    const int h = 25 + mercStats(mercs[idx]).maxHp / 5;
    return cursed(CU_POTION_HEAL) ? h * 3 / 4 : h;
}

bool Game::potionTargetOk(int t) const {
    if (t == -1) return hero.hp < hero.maxHp;
    if (t >= 0 && t < MERC_MAX && mercs[t].isPet() && mercs[t].down) return true;
    return mercValid(t) && mercs[t].hp < mercStats(mercs[t]).maxHp;
}

// After your action, each mercenary hits the enemy you are targeting. Every third round they use a skill.
void Game::mercsAct() {
    if (kingActive || mercsAlive() == 0) return;
    for (int i = 0; i < MERC_MAX; ++i) {
        Merc& m = mercs[i];
        if (!m.occupied() || m.down || m.hp <= 0 || allFoesDead()) continue;
        // A foe is about to hit this mercenary hard (a warned blow, or half of what is left): brace instead of attacking.
        bool threatened = false;
        for (int j = 0; j < foeCount() && !threatened; ++j) {
            const Enemy& f = foes()[j];
            if (!f.alive || f.stunned || f.frozen || f.aim != i) continue;
            const bool heavy = f.intent == Intent::Heavy;
            const int est = enemyRawDamage(f, heavy ? heavyMult(f) : 1.f, heavy ? heavyMagic(f) : statsOf(f).magicBasic);
            threatened = heavy || est * 2 >= m.hp;
        }
        if (threatened) {
            mercGuard[i] = true;
            floatText(MERC_STAGE_POS[i] + sf::Vector2f(0.f, -86.f), T("GUARD"), sf::Color(150, 200, 255), 16, 0.3f);
            addLog(F("{0} braces for the blow.", companionName(i)));
            cueLater(Sfx::BlockClank, 0.3f, 40.f);
            continue;
        }
        fixTarget();
        const int fi = targetIdx;
        if (fi < 0 || fi >= foeCount() || !foes()[fi].alive) continue;
        const MercStats st = mercStats(m);
        const bool magic = st.mag > st.atk;
        const bool skill = m.cd <= 0 && turnCount >= 2;
        const float power = skill ? 1.8f : 0.9f;
        Enemy& e = foes()[fi];
        const int lvl = m.isPet() ? hero.level / 3 : mercLevel(profile.mercPoints[m.cls]);
        const float packPower = petCommand && m.isPet() ? (hasPerk(2, 1) ? 2.43f : 1.8f) : 1.f;
        const int damage = std::max(1, static_cast<int>(dmgTo((magic ? st.mag : st.atk) * power * packPower, magic ? effMr(e) : effDef(e))));
        const int dmg = std::min(e.hp, reduceQueenDamage(e, damage));
        e.hp -= dmg;
        // Animation: each mercenary acts a moment after the hero (and after the one before), then lunges or shoots.
        const float wait = 0.5f + 0.35f * i;
        const ClassType ct = static_cast<ClassType>(std::max(0, m.cls));
        const bool ranged = m.isPet() ? m.petKind == static_cast<int>(EnemyKind::Bat) : (ct == ClassType::Archer || ct == ClassType::Mage || ct == ClassType::Necromancer);
        const sf::Vector2f from = MERC_STAGE_POS[i] + sf::Vector2f(24.f, -30.f);
        const sf::Vector2f to = foeBase(fi) + sf::Vector2f(-10.f, -8.f * foeScale(fi));
        mercWait[i] = wait;
        mercLunge[i] = 0.4f;
        const float land = wait + (ranged ? 0.3f : 0.18f);
        if (ranged) projectiles.push_back(Projectile{from, to, 0.f, 0.3f, wait + 0.05f, ct == ClassType::Archer ? ProjKind::Arrow : ct == ClassType::Mage ? ProjKind::Arcane : ProjKind::DarkOrb});
        e.hitDelay = land;
        e.hitStrength = skill ? 3.f : 1.5f;
        e.hitHeavy = skill;
        const sf::Color col = m.isPet() ? ENEMIES[m.petKind].deathColor : CLASSES[m.cls].color;
        fx(skill ? FxKind::Impact : FxKind::Slash, to, col, 0.3f, land);
        floatText(foeBase(fi) + sf::Vector2f(0.f, -16.f * foeScale(fi)), std::to_string(dmg), col, skill ? 24 : 18, land + 0.05f);
        cueLater(magic ? Sfx::Charge : Sfx::Whiff, land, 40.f);
        addLog(F(skill ? "{0} strikes {1} with a skill for {2}!" : "{0} hits {1} for {2}.", companionName(i), foeName(e), dmg));
        m.cd = skill ? std::max(1, 3 - (lvl >= 3 ? 1 : 0)) : m.cd - 1;
        killCheck(fi, land + 0.1f);
    }
    petCommand = false;
}

bool Game::damageMerc(int idx, int dmg, bool magic) {
    Merc& m = mercs[idx];
    const MercStats st = mercStats(m);
    const double ratio = (100.0 + (magic ? heroMr() : heroDef())) / (100.0 + (magic ? st.mr : st.def));
    dmg = std::max(1, static_cast<int>(dmg * ratio));
    if (mercGuard[idx]) {   // same as your own Defend
        dmg = std::max(1, dmg * 4 / 10);
        floatText(MERC_STAGE_POS[idx] + sf::Vector2f(0.f, -90.f), T("BLOCKED"), sf::Color(150, 200, 255), 14);
        audio.cue(Sfx::BlockClank, 45.f, 0.02f);
    }
    dmg = std::min(dmg, m.hp);
    m.hp -= dmg;
    mercFlash[idx] = 0.25f;
    const sf::Vector2f p = MERC_STAGE_POS[idx] + sf::Vector2f(0.f, -70.f);
    floatText(p, std::to_string(dmg), sf::Color(255, 150, 140), 18);
    audio.cue(Sfx::Whiff, 40.f, 0.02f);
    if (m.hp <= 0) {
        m.down = true;
        m.hp = 0;
        floatText(p + sf::Vector2f(0.f, -20.f), T("DOWN"), sf::Color(220, 90, 90), 20, 0.1f);
        addLog(F("{0} has fallen!", companionName(idx)));
    } else {
        addLog(F("{0} takes {1} damage.", companionName(idx), dmg));
    }
    return false;
}

// Resting at a campfire: fallen mercenaries get back up (half HP), the others heal like you.
void Game::mercsRest() {
    for (int i = 0; i < MERC_MAX; ++i) {
        Merc& m = mercs[i];
        if (!m.occupied()) continue;
        const int maxHp = mercStats(m).maxHp;
        if (m.down) { m.down = false; m.hp = std::max(1, maxHp / 2); }
        else m.hp = std::min(maxHp, m.hp + maxHp * 40 / 100);
        m.cd = 0;
        addLog(F("{0} is ready to fight again.", companionName(i)));
    }
}

// A run won with mercenaries: affinity for each, and the first time the bar opens.
void Game::mercsWin() {
    bool any = false;
    for (const Merc& m : mercs) {
        if (!m.occupied() || m.isPet()) continue;
        profile.mercPoints[m.cls] = std::min(99, profile.mercPoints[m.cls] + MERC_WIN_POINTS);
        profile.mercMet |= 1u << m.cls;
        any = true;
    }
    if (!any) return;
    if (!profile.barUnlocked) {
        profile.barUnlocked = true;
        toast(T("The Bar is open!"), T("Visit it from the Heroes Mode menu."), sf::Color(255, 210, 120));
    }
}

std::string Game::mercTalkText(int cls, int idx) const {
    const int lang = std::clamp(g_lang, 0, LANG_COUNT - 1);
    const MercLore& lore = MERC_LORE[cls];
    if (idx == 0) return lore.talk[0][lang];
    if (idx == 2) return lore.talk[1][lang];
    if (idx == 4) return lore.talk[2][lang];
    std::string s = MERC_SHARED_TALK[idx == 1 ? 0 : 1][lang];
    const std::size_t at = s.find("{0}");
    if (at != std::string::npos) s.replace(at, 3, lore.name);
    return s;
}

// ---------- Campfire: the offer ----------

void Game::drawMercStrip() {
    const int c = mercOffer();
    if (c < 0) return;
    window.draw(rect({MERC_STRIP.width, MERC_STRIP.height}, sf::Color(14, 12, 18, 235), {MERC_STRIP.left + MERC_STRIP.width / 2.f, MERC_STRIP.top + MERC_STRIP.height / 2.f}));
    drawCard(window, MERC_STRIP, false, true, CLASSES[c].color);
    if (const ArtPic* rest = g_art.lazyPic(std::string("merc_rest_") + Art::HERO_NAMES[c])) {
        sf::Sprite sp(rest->tex);
        sp.setOrigin(rest->anchor);
        sp.setScale(0.27f, 0.27f);
        sp.setPosition(MERC_STRIP.left + 42.f, MERC_STRIP.top + MERC_STRIP.height - 4.f);
        window.draw(sp);
    } else {
        RS rs;
        rs.transform.translate(MERC_STRIP.left + 40.f, MERC_STRIP.top + 36.f).scale(1.5f, 1.5f);
        drawHeroSprite(window, rs, static_cast<ClassType>(c), 0.f, false, time);
    }
    drawText(window, std::string(MERC_LORE[c].name) + " - " + T(CLASSES[c].name), MERC_STRIP.left + 84.f, MERC_STRIP.top + 8.f, 17, CLASSES[c].color);
    const int lvl = mercLevel(profile.mercPoints[c]);
    drawTextFit(window, F("Rests by the fire. Hire for this run. Affinity {0}.", lvl),
                MERC_STRIP.left + 84.f, MERC_STRIP.top + 34.f, 12, 440.f, sf::Color(205, 200, 190));
    drawButton(window, MERC_HIRE_BTN, F("Hire for {0} g", mercPrice()), focused(W_MERC_HIRE), hero.gold >= mercPrice(), "", 15);
}

// ---------- Battle: the mercenaries stand behind you ----------

void Game::drawMercsOnStage() {
    for (int i = 0; i < MERC_MAX; ++i) {
        const Merc& m = mercs[i];
        if (!m.occupied()) continue;
        const MercStats st = mercStats(m);
        const sf::Vector2f p = MERC_STAGE_POS[i];
        g_flash = mercFlash[i] > 0.f ? mercFlash[i] * 4.f : 0.f;
        g_alpha = m.down ? 0.5f : 1.f;
        RS rs;
        float lunge = 0.f;
        if (mercWait[i] <= 0.f && mercLunge[i] > 0.f) lunge = std::sin(PI * (1.f - mercLunge[i] / 0.4f)) * 70.f;
        rs.transform.translate(p + sf::Vector2f(lunge, 0.f)).scale(STAGE_SCALE, STAGE_SCALE);
        drawShadow(p + sf::Vector2f(lunge, 18.f * STAGE_SCALE), 27.f, 6.f);
        if (m.isPet()) {
            const char* kinds[] = {"slime", "bat", "skeleton", "lizard"};
            const std::string pose = m.down ? "defeated" : mercFlash[i] > 0.f ? "hurt" : "attack";
            const std::string name = std::string("pet_") + kinds[m.petKind] + (m.petAwakened ? "_awake_" : "_") + pose;
            const ArtPic* pet = (m.down || mercFlash[i] > 0.f || mercLunge[i] > 0.f) ? g_art.lazyPic(name) : nullptr;
            if (pet) {
                sf::Sprite sprite(pet->tex); sprite.setOrigin(pet->anchor);
                sprite.setScale(pet->upp * STAGE_SCALE, pet->upp * STAGE_SCALE);
                sprite.setPosition(p.x + lunge, p.y + pet->foot * STAGE_SCALE); window.draw(sprite);
            } else drawEnemySprite(window, rs, static_cast<EnemyKind>(m.petKind), time + i * 0.7f, false);
        } else drawHeroSprite(window, rs, static_cast<ClassType>(m.cls), 0.f, false, time + i * 0.7f);
        g_flash = 0.f;
        g_alpha = 1.f;
        if (mercGuard[i] && !m.down)   // a shield ring in front of a mercenary who is bracing
            window.draw(circ(30.f, sf::Color(120, 170, 255, 40), p + sf::Vector2f(26.f, 6.f), sf::Color(160, 205, 255, 210), 2.f, {0.55f, 1.f}));
        const float w = 64.f, frac = std::clamp(static_cast<float>(m.hp) / std::max(1, st.maxHp), 0.f, 1.f);
        window.draw(rect({w, 6.f}, sf::Color(20, 18, 24, 200), {p.x, p.y + 63.f}));
        window.draw(rect({w * frac, 6.f}, frac > 0.5f ? sf::Color(90, 200, 110) : frac > 0.25f ? sf::Color(230, 190, 70) : sf::Color(220, 80, 70), {p.x - w / 2.f + w * frac / 2.f, p.y + 63.f}));
        drawTextFit(window, companionName(i), p.x, p.y + 66.f, 11, 80.f, sf::Color(225, 220, 210), true);
    }
}

// ---------- The bar stash ----------
// Items kept in the bar between runs. One slot at first, a second when any mercenary reaches affinity 3,
// a third at affinity 5. The player picks one on the hero screen and it goes into the bag of the new run.
int Game::stashSlots() const {
    int best = 0;
    for (int p : profile.mercPoints) best = std::max(best, mercLevel(p));
    return 1 + (best >= 3) + (best >= 5);
}

int Game::stashCount() const {
    int n = 0;
    for (int i = 0; i < stashSlots(); ++i) n += profile.stash[i].valid();
    return n;
}

bool Game::stashSendItem(int bagIndex) {
    if (bagIndex < 0 || bagIndex >= static_cast<int>(hero.bag.size())) return false;
    for (int i = 0; i < stashSlots(); ++i) {
        if (profile.stash[i].valid()) continue;
        profile.stash[i] = hero.bag[bagIndex];
        addLog(F("Sent to the bar: {0}", T(itemName(hero.bag[bagIndex]))));
        hero.bag.erase(hero.bag.begin() + bagIndex);
        audio.play(Sfx::Coin, 60.f);
        saveProfile();
        return true;
    }
    addLog(T("The bar stash is full."));
    audio.play(Sfx::Error);
    return false;
}

void Game::takeStashPick() {
    if (stashPick < 0 || stashPick >= stashSlots() || !profile.stash[stashPick].valid()) { stashPick = -1; return; }
    if (static_cast<int>(hero.bag.size()) < BAG_SIZE) {
        hero.bag.push_back(profile.stash[stashPick]);
        profile.stash[stashPick] = Item{};
        saveProfile();
    }
    stashPick = -1;
}

// ---------- The bar ----------
const sf::FloatRect BAR_TALK_AREA(28.f, 386.f, 744.f, 74.f);
sf::FloatRect barTalkBtn(int i) { return {520.f, 212.f + 26.f * i, 240.f, 24.f}; }
constexpr int W_BAR_MERC = 3100, W_BAR_TALK = 3115, W_BAR_MODE = 3121, W_BAR_ASK = 3122, W_BAR_SLOT = 3123, W_BAR_THROW = 3126;
const sf::FloatRect BAR_MODE_BTN(560.f, 466.f, 212.f, 34.f), BAR_ASK_BTN(520.f, 178.f, 240.f, 26.f), BAR_THROW_BTN(520.f, 340.f, 240.f, 28.f);
sf::FloatRect barSlot(int i) { return {520.f, 100.f + 70.f * i, 240.f, 62.f}; }

constexpr int W_BAR_KEEP = 3140, W_BAR_SEAT = 3141, W_BAR_RUMOR = 3145, W_BAR_DRINK = 3146, W_BAR_CHAT = 3147,
              W_BAR_STASHB = 3148, W_BAR_CHANGE = 3149, W_BAR_MAN = 3150, W_BAR_WOMAN = 3151, W_BAR_TROPHY = 3152;
constexpr int BAR_SEATS = 4;
// The painted bar (1536x1024) is fitted to the 800-wide screen: game x = px * BAR_S, game y = BAR_Y0 + py * BAR_S.
constexpr float BAR_S = 800.f / 1536.f, BAR_Y0 = (520.f - 1024.f * BAR_S) / 2.f;
// Bar V3 layout (bar_layout.json): feet points of the four seats and the sprite scale in the 1536x1024 picture.
constexpr float BAR_SEAT_PX[BAR_SEATS] = {226.f, 585.f, 950.f, 1308.f}, BAR_SEAT_PY[BAR_SEATS] = {838.f, 818.f, 818.f, 838.f}, BAR_SIT_SCALE = 1.8f;
const sf::FloatRect BAR_KEEP_RECT(650.f, 132.f, 100.f, 104.f);
const sf::FloatRect BAR_TROPHY_RECT(362.f, 92.f, 122.f, 120.f);                              // the banner on the back wall: your trophies
constexpr int BAR_ICON_COUNT = 7;   // bar_icons strip: hearts 1-5, chest, mug (32 px each)                              // the bartender, behind the counter
sf::FloatRect barSeatRect(int i) { return {BAR_SEAT_PX[i] * BAR_S - 62.f, BAR_Y0 + BAR_SEAT_PY[i] * BAR_S - 150.f, 124.f, 160.f}; }
sf::FloatRect barKeepBtn(int i) { return {520.f, 100.f + 44.f * i, 240.f, 36.f}; }
const sf::FloatRect BAR_MAN_BTN(180.f, 300.f, 200.f, 44.f), BAR_WOMAN_BTN(420.f, 300.f, 200.f, 44.f);
constexpr int W_BAR_GIFT = 3158;
const sf::FloatRect BAR_GIFT_BTN(520.f, 348.f, 240.f, 24.f);
constexpr int W_BAR_DOOR = 3153, W_BAR_UPGRADE = 3154, W_BAR_DUMMY = 3155, W_BAR_DICE = 3156, W_BAR_RACK = 3157, W_BAR_GO = 3127, W_BAR_BET = 3128;
constexpr int DICE_STAKE[3] = {50, 100, 200};
constexpr int TRAIN_MAX_POINTS = 9;   // training alone gets a hero as far as affinity 4
constexpr int GEAR_MAX = 3;
constexpr int GEAR_COST[GEAR_MAX] = {200, 400, 800};
const sf::FloatRect BAR_DOOR_RECT(505.f, 112.f, 74.f, 112.f);
sf::FloatRect barBackRect(int i) {   // dummy, dice table, rack: the clickable areas above their feet
    const float x[3] = {150.f, 400.f, 650.f};
    return {x[i] - 70.f, 218.f, 140.f, 190.f};
}
sf::FloatRect barBetBtn(int i) { return {520.f, 214.f + 34.f * i, 240.f, 30.f}; }
const sf::FloatRect BAR_GO_BTN(520.f, 330.f, 240.f, 38.f);

// The mercenaries sitting in the room: the ones you know best, up to four.
std::vector<int> barSeated(const Profile& p) {
    std::vector<int> v;
    for (int i = 0; i < ORIGINAL_CLASS_COUNT; ++i) if (p.mercMet >> i & 1u) v.push_back(i);
    std::stable_sort(v.begin(), v.end(), [&](int a, int b) { return p.mercPoints[a] > p.mercPoints[b]; });
    if (static_cast<int>(v.size()) > BAR_SEATS) v.resize(BAR_SEATS);
    return v;
}

const char* const BAR_RUMORS[] = {
    "The Vampire Lord dodges every critical hit while his shadow is up. Bring something that does not rely on crits.",
    "The Red Dragon changes when he is hurt. At half health he turns to magma and hits harder.",
    "The Demon Queen is not alone. At half health the Demon King walks in beside her.",
    "Cursed elites guard a legendary item, but they hit hard. Rest before you open that door.",
    "Awakened heroes get stronger perks at levels 3, 6 and 9. The blessing points are well spent.",
    "A campfire is worth more than it looks. Rest, or let the blacksmith sharpen your gear.",
    "Mercenaries soak up some of the hits meant for you. Treat them well and they stay with you.",
    "Not every chest is a gift. They say the Mimic King waits at the end of the road."};
constexpr int BAR_RUMOR_COUNT = sizeof(BAR_RUMORS) / sizeof(BAR_RUMORS[0]);

void Game::barWidgets() {
    if (barPlace == 0) {
        if (profile.bartender == 0) {
            addWidget(BAR_MAN_BTN, W_BAR_MAN);
            addWidget(BAR_WOMAN_BTN, W_BAR_WOMAN);
        } else {
            addWidget(BAR_KEEP_RECT, W_BAR_KEEP);
            addWidget(BAR_TROPHY_RECT, W_BAR_TROPHY);
            if (profile.barLevel >= 2) addWidget(BAR_DOOR_RECT, W_BAR_DOOR);
            const std::vector<int> seated = barSeated(profile);
            for (std::size_t i = 0; i < seated.size(); ++i) addWidget(barSeatRect(static_cast<int>(i)), W_BAR_SEAT + static_cast<int>(i));
        }
        addWidget(HH_BACK_BOTTOM, W_HH_BACK);
        return;
    }
    if (barPlace == 3) { addWidget(HH_BACK_BOTTOM, W_HH_BACK); return; }
    if (barPlace == 4) {
        for (int i = 0; i < 3; ++i) addWidget(barBackRect(i), W_BAR_DUMMY + i);
        addWidget(HH_BACK_BOTTOM, W_HH_BACK);
        return;
    }
    if (barPlace == 5) {
        if (barAct != 1) for (int i = 0; i < ORIGINAL_CLASS_COUNT; ++i) addWidget(heroCard(i), W_BAR_MERC + i);
        if (barAct == 1) for (int i = 0; i < 4; ++i) addWidget(barBetBtn(i), W_BAR_BET + i);
        else addWidget(BAR_GO_BTN, W_BAR_GO);
        addWidget(HH_BACK_BOTTOM, W_HH_BACK);
        return;
    }
    if (barPlace == 1) {
        for (int i = 0; i < 5; ++i) addWidget(barKeepBtn(i), W_BAR_RUMOR + i);
        addWidget(barKeepBtn(5), W_BAR_UPGRADE);
        addWidget(HH_BACK_BOTTOM, W_HH_BACK);
        return;
    }
    if (barStash) {
        for (int i = 0; i < stashSlots(); ++i) addWidget(barSlot(i), W_BAR_SLOT + i);
        if (stashSel < stashSlots() && profile.stash[stashSel].valid()) addWidget(BAR_THROW_BTN, W_BAR_THROW);
    } else {
        for (int i = 0; i < ORIGINAL_CLASS_COUNT; ++i) addWidget(heroCard(i), W_BAR_MERC + i);
        for (int i = 0; i < MERC_TALKS; ++i) addWidget(barTalkBtn(i), W_BAR_TALK + i);
        if (profile.mercMet >> barMerc & 1u) { addWidget(BAR_ASK_BTN, W_BAR_ASK); addWidget(BAR_GIFT_BTN, W_BAR_GIFT); }
    }
    addWidget(BAR_MODE_BTN, W_BAR_MODE);
    addWidget(HH_BACK_BOTTOM, W_HH_BACK);
}

// What the bartender says about the last run (only after one has finished).
std::string Game::lastRunComment() const {
    if (profile.lastRunCls < 0) return "";
    const std::string hero = T(CLASSES[profile.lastRunCls].name);
    if (profile.lastRunWon) return F("You made it all the way as the {0}! The whole bar has heard.", hero);
    if (profile.lastRunKiller >= 0) {
        const std::string foe = T(ENEMIES[profile.lastRunKiller].name);
        if (profile.lastRunDepth >= 12) return F("They say the {2} got you on depth {1}. That deep, it happens to the best {0}.", hero, profile.lastRunDepth, foe);
        if (profile.lastRunDepth >= 4) return F("I heard the {2} brought you down on depth {1}. Rest, then show it who is boss.", hero, profile.lastRunDepth, foe);
        return F("Beaten by the {2} so early, depth {1}? Sit, have a drink. The {0} will do better next time.", hero, profile.lastRunDepth, foe);
    }
    return F("Back from depth {1} as the {0}? Sit down, you look like you need it.", hero, profile.lastRunDepth);
}

// A small gift for the mercenary on screen, paid from the tavern fund: a few affinity points, once per hero per visit.
bool Game::barGift() {
    const int c = barMerc;
    if (c < 0 || c >= ORIGINAL_CLASS_COUNT || !(profile.mercMet >> c & 1u)) return false;
    const std::string name = MERC_LORE[c].name;
    if (barGifted >> c & 1u) { barSay = F("{0} already got a gift this visit.", name); audio.play(Sfx::Error); return true; }
    if (profile.mercPoints[c] >= BAR_GIFT_MAX_POINTS) { barSay = F("{0} has everything they need. Talk to them instead.", name); audio.play(Sfx::Error); return true; }
    if (profile.barFund < BAR_GIFT_COST) { barSay = F("The tavern fund has less than {0} gold.", BAR_GIFT_COST); audio.play(Sfx::Error); return true; }
    profile.barFund -= BAR_GIFT_COST;
    profile.mercPoints[c] = std::min(BAR_GIFT_MAX_POINTS, profile.mercPoints[c] + BAR_GIFT_POINTS);
    barGifted |= 1u << c;
    const char* reply[3] = {"{0}: \"For me? Thank you. I will not forget this.\"", "{0}: \"You remembered. That means more than the gift.\"", "{0}: \"Ha! You know me too well.\""};
    barSay = F(reply[(c + profile.barVisits) % 3], name);
    audio.play(Sfx::Coin);
    saveProfile();
    return true;
}

bool Game::barActivate(int id) {
    if (id == W_BAR_MAN || id == W_BAR_WOMAN) {
        profile.bartender = id == W_BAR_MAN ? 1 : 2;
        barPoseKind = 1; barPoseUntil = time + 2.5f;
        barPlace = 1;
        barSay = F("Welcome. I am {0}. Ask me anything, or sit with your friends.", profile.bartender == 1 ? "Garrick" : "Marla");
        focusId = -1;
        audio.play(Sfx::Click);
        saveProfile();
        return true;
    }
    if (id == W_BAR_KEEP) {
        barPoseKind = 1; barPoseUntil = time + 2.5f; barPlace = 1; barSay = T("What can I get you?"); focusId = -1; audio.play(Sfx::Click);
        if (!profile.lastRunSaid && profile.lastRunCls >= 0) {   // the first time after a run, the bartender talks about it
            barSay = lastRunComment();
            profile.lastRunSaid = true;
            saveProfile();
        }
        return true;
    }
    if (id == W_BAR_GIFT) return barGift();
    if (id == W_BAR_TROPHY) { barPlace = 3; focusId = -1; audio.play(Sfx::Click); return true; }
    if (id == W_BAR_DOOR) { barPlace = 4; focusId = -1; audio.play(Sfx::Door); return true; }
    if (id == W_BAR_UPGRADE) { barUpgradeTavern(); return true; }
    if (id >= W_BAR_DUMMY && id <= W_BAR_RACK && barPlace == 4) {
        const int a = id - W_BAR_DUMMY;
        if (profile.barLevel < a + 2) { barSay = F("Needs tavern level {0}", a + 2); audio.play(Sfx::Error); return true; }
        barAct = a; barPlace = 5; barSay.clear(); diceOutcome = 2; focusId = -1; audio.play(Sfx::Click);
        if (!(profile.mercMet >> barMerc & 1u)) for (int c = 0; c < ORIGINAL_CLASS_COUNT; ++c) if (profile.mercMet >> c & 1u) { barMerc = c; break; }
        return true;
    }
    if (barPlace == 5 && id == W_BAR_GO) { if (barAct == 0) barTrain(); else if (barAct == 2) barArmor(); return true; }
    if (barPlace == 5 && id >= W_BAR_BET && id < W_BAR_BET + 4) { barRollDice(id - W_BAR_BET); return true; }
    if (id >= W_BAR_SEAT && id < W_BAR_SEAT + BAR_SEATS) {
        const std::vector<int> seated = barSeated(profile);
        const std::size_t at = static_cast<std::size_t>(id - W_BAR_SEAT);
        if (at >= seated.size()) return true;
        barMerc = seated[at];
        barTalk = -1;
        barStash = false;
        barPlace = 2;
        focusId = -1;
        audio.play(Sfx::Click);
        return true;
    }
    if (id == W_BAR_RUMOR) { barSay = T(BAR_RUMORS[profile.barVisits % BAR_RUMOR_COUNT]); barPoseKind = 3; barPoseUntil = time + 3.f; audio.play(Sfx::Click); return true; }
    if (id == W_BAR_DRINK) {
        if (profile.drink) { barSay = T("You already have one waiting for your next run."); audio.play(Sfx::Error); return true; }
        profile.drink = true;
        barPoseKind = 4; barPoseUntil = time + 3.f;
        barSay = F("Here you go. It will be waiting for your next run. The {0} gold comes out of your starting purse.", BAR_DRINK_GOLD);
        audio.play(Sfx::Click);
        saveProfile();
        return true;
    }
    if (id == W_BAR_CHAT) {
        std::vector<std::string> lines;
        int won = 0;
        for (int i = 0; i < ORIGINAL_CLASS_COUNT; ++i) if (profile.classWins >> i & 1u) ++won;
        int met = 0;
        for (int i = 0; i < ORIGINAL_CLASS_COUNT; ++i) if (profile.mercMet >> i & 1u) ++met;
        if (won > 0) lines.push_back(F("You have won with {0} different heroes. People talk.", won));
        if (profile.curseCleared >= 1) lines.push_back(F("Hard, Curse {0} cleared? That is how legends start.", profile.curseCleared));
        if (profile.monsterKills() > 0) lines.push_back(F("{0} monsters slain, they say. The rats keep their distance.", profile.monsterKills()));
        if (met > 0) lines.push_back(F("{0} of your friends drink here now. They speak well of you.", met));
        lines.push_back(T("Quiet night. Sit, have a drink, tell me about the road."));
        barSay = lines[static_cast<std::size_t>(profile.barVisits + barChat) % lines.size()];
        ++barChat;
        audio.play(Sfx::Click);
        return true;
    }
    if (id == W_BAR_STASHB) { barPlace = 2; barStash = true; stashThrowArm = -1; focusId = -1; audio.play(Sfx::Click); return true; }
    if (id == W_BAR_CHANGE) { profile.bartender = 0; barPlace = 0; barSay.clear(); focusId = -1; audio.play(Sfx::Click); saveProfile(); return true; }
    if (id == W_BAR_MODE) { barStash = !barStash; stashThrowArm = -1; focusId = -1; audio.play(Sfx::Click); return true; }
    if (id == W_BAR_ASK) {
        profile.mercRequest ^= 1u << barMerc;
        audio.play(Sfx::Click);
        saveProfile();
        return true;
    }
    if (id >= W_BAR_SLOT && id < W_BAR_SLOT + 3) { stashSel = id - W_BAR_SLOT; stashThrowArm = -1; audio.play(Sfx::Click); return true; }
    if (id == W_BAR_THROW) {
        if (stashThrowArm != stashSel) { stashThrowArm = stashSel; audio.play(Sfx::Click); return true; }
        profile.stash[stashSel] = Item{};
        if (stashPick == stashSel) stashPick = -1;
        stashThrowArm = -1;
        audio.play(Sfx::Click);
        saveProfile();
        return true;
    }
    if (id >= W_BAR_MERC && id < W_BAR_MERC + ORIGINAL_CLASS_COUNT) {
        barMerc = id - W_BAR_MERC;
        barTalk = -1;
        audio.play(Sfx::Click);
        return true;
    }
    if (id >= W_BAR_TALK && id < W_BAR_TALK + MERC_TALKS) {
        const int t = id - W_BAR_TALK;
        const int lvl = mercLevel(profile.mercPoints[barMerc]);
        const bool alreadyRead = profile.mercTalks[barMerc] >> t & 1;   // older profiles opened talks earlier: keep them
        if (!(profile.mercMet >> barMerc & 1u) || (lvl < MERC_TALK_LEVEL[t] && !alreadyRead)) { audio.play(Sfx::Error); return true; }
        barTalk = t;
        audio.play(Sfx::Click);
        if (!(profile.mercTalks[barMerc] >> t & 1)) {   // the first time you read a talk: a little affinity
            profile.mercTalks[barMerc] |= 1 << t;
            profile.mercPoints[barMerc] = std::min(99, profile.mercPoints[barMerc] + MERC_TALK_POINTS);
            saveProfile();
        }
        return true;
    }
    return false;
}

// The bartender, drawn with simple shapes until there is painted art. (x, y) is the middle of the feet.
static void drawBartenderFigure(sf::RenderTarget& t, float x, float y, float k, bool woman, float time) {
    auto box = [&](float dx, float dy, float w, float h, sf::Color c) {
        sf::RectangleShape r({w * k, h * k});
        r.setPosition(x + dx * k, y + dy * k);
        r.setFillColor(c);
        t.draw(r);
    };
    auto dot = [&](float dx, float dy, float rad, sf::Color c) {
        sf::CircleShape cs(rad * k);
        cs.setOrigin(rad * k, rad * k);
        cs.setPosition(x + dx * k, y + dy * k);
        cs.setFillColor(c);
        t.draw(cs);
    };
    const float sway = std::sin(time * 1.6f) * 0.6f;
    const sf::Color skin(224, 182, 148), hair = woman ? sf::Color(122, 52, 40) : sf::Color(70, 52, 38);
    if (woman) box(-11.f, -40.f, 22.f, 34.f, hair);                      // long hair behind
    box(-11.f, -44.f + sway, 22.f, 30.f, woman ? sf::Color(150, 60, 70) : sf::Color(70, 90, 120));   // shirt
    box(-12.f, -26.f + sway, 24.f, 26.f, sf::Color(235, 232, 224));      // apron
    dot(0.f, -52.f + sway, 9.f, skin);                                   // head
    box(-9.f, -62.f + sway, 18.f, 6.f, hair);                            // hair on top
    if (!woman) box(-7.f, -50.f + sway, 14.f, 5.f, hair);                // beard
    dot(-3.f, -53.f + sway, 1.1f, sf::Color(40, 30, 28));
    dot(3.f, -53.f + sway, 1.1f, sf::Color(40, 30, 28));
}

void Game::drawBarRoom() {
    const ArtPic* bgp = g_art.lazyPic("bg_bar");
    auto box = [&](float x, float y, float w, float h, sf::Color c) {
        sf::RectangleShape r({w, h});
        r.setPosition(x, y);
        r.setFillColor(c);
        window.draw(r);
    };
    if (bgp) {
        sf::Sprite bg(bgp->tex);
        bg.setScale(BAR_S, BAR_S);
        bg.setPosition(0.f, BAR_Y0);
        window.draw(bg);
        drawBarAmbience();
        if (profile.bartender != 0 && profile.barLevel >= 2) {   // the door to the back room (opens at tavern level 2)
            const sf::FloatRect d = BAR_DOOR_RECT;
            if (const ArtPic* dp = g_art.lazyPic("bar_door_back")) {
                sf::Sprite sp(dp->tex);
                sp.setPosition(d.left, d.top);
                sp.setScale(d.width / dp->tex.getSize().x, d.height / dp->tex.getSize().y);
                window.draw(sp);
            } else {
                window.draw(rect({d.width, d.height}, sf::Color(58, 36, 24), {d.left + d.width / 2.f, d.top + d.height / 2.f}));
                window.draw(rect({d.width - 10.f, d.height - 8.f}, sf::Color(86, 56, 36), {d.left + d.width / 2.f, d.top + d.height / 2.f + 2.f}));
                window.draw(circ(3.f, sf::Color(220, 180, 90), {d.left + d.width - 14.f, d.top + d.height / 2.f}));
            }
            if (focused(W_BAR_DOOR)) window.draw(rect({d.width, d.height}, sf::Color(255, 230, 160, 40), {d.left + d.width / 2.f, d.top + d.height / 2.f}));
            drawTextFit(window, T("The back room"), d.left + d.width / 2.f, d.top + d.height + 2.f, 12, 90.f, sf::Color(240, 220, 170), true);
        }
        if (profile.bartender != 0) {   // the bartender stands behind the counter: draw him, then the counter again over his legs
            const char* who = profile.bartender == 1 ? "man" : "woman";
            const char* pose = (time < barPoseUntil && barPoseKind == 1) ? "wave" : (time < barPoseUntil && barPoseKind == 2) ? "pour"
                             : (time < barPoseUntil && barPoseKind == 3) ? "laugh" : (time < barPoseUntil && barPoseKind == 4) ? "offer_mug"
                             : std::fmod(time, 16.f) > 12.f ? "polish" : "idle";
            const ArtPic* bp = g_art.lazyPic(std::string("bartender_") + who + "_" + pose);
            if (bp) {
                sf::Sprite sp(bp->tex);
                sp.setOrigin(bp->anchor);
                sp.setScale(BAR_S * 1.15f, BAR_S * 1.15f);
                sp.setPosition(1350.f * BAR_S, BAR_Y0 + 545.f * BAR_S);
                window.draw(sp);
                sf::Sprite counter(bgp->tex, sf::IntRect(1170, 462, 366, 200));
                counter.setScale(BAR_S, BAR_S);
                counter.setPosition(1170.f * BAR_S, BAR_Y0 + 462.f * BAR_S);
                window.draw(counter);
            }
        }
    } else {
        box(0.f, 0.f, 800.f, 300.f, sf::Color(52, 36, 30));              // back wall
        for (int i = 0; i < 16; ++i) box(i * 50.f, 0.f, 2.f, 300.f, sf::Color(40, 28, 24));
        box(0.f, 300.f, 800.f, 220.f, sf::Color(70, 50, 36));            // floor
        for (int i = 0; i < 9; ++i) box(0.f, 300.f + i * 26.f, 800.f, 2.f, sf::Color(56, 40, 30));
        for (int s = 0; s < 2; ++s) {                                    // shelves with bottles
            const float sy = 112.f + 54.f * s;
            box(90.f, sy + 36.f, 620.f, 6.f, sf::Color(96, 66, 42));
            for (int b = 0; b < 15; ++b) {
                const sf::Color c = (b + s) % 3 == 0 ? sf::Color(70, 130, 90) : (b + s) % 3 == 1 ? sf::Color(150, 70, 60) : sf::Color(100, 110, 150);
                box(104.f + b * 40.f, sy + 10.f + (b % 2) * 4.f, 12.f, 26.f - (b % 2) * 4.f, c);
            }
        }
        box(70.f, 262.f, 660.f, 46.f, sf::Color(108, 74, 46));           // the counter
        box(70.f, 262.f, 660.f, 6.f, sf::Color(150, 106, 66));
        if (profile.bartender != 0) {
            drawBartenderFigure(window, BAR_KEEP_RECT.left + BAR_KEEP_RECT.width / 2.f, 268.f, 2.4f, profile.bartender == 2, time);
            box(70.f, 276.f, 660.f, 32.f, sf::Color(96, 66, 42));
        }
    }
    drawTitle(T("The Bar"), 18.f, 32, sf::Color(235, 190, 90));
    if (profile.bartender == 0) {
        drawCard(window, {120.f, 200.f, 560.f, 160.f}, false, true, sf::Color(150, 110, 60));
        drawText(window, T("Who tends this bar?"), 400.f, 222.f, 20, sf::Color(240, 220, 170), true);
        drawButton(window, BAR_MAN_BTN, T("A barman"), focused(W_BAR_MAN));
        drawButton(window, BAR_WOMAN_BTN, T("A barmaid"), focused(W_BAR_WOMAN));
        drawButton(window, HH_BACK_BOTTOM, T("Back"), focused(W_HH_BACK));
        return;
    }
    const std::vector<int> seated = barSeated(profile);
    for (std::size_t i = 0; i < seated.size(); ++i) {
        const int c = seated[i];
        const sf::FloatRect r = barSeatRect(static_cast<int>(i));
        const bool hot = focused(W_BAR_SEAT + static_cast<int>(i));
        const ArtPic* sit = bgp ? g_art.lazyPic(std::string("bar_sit_") + Art::HERO_NAMES[c]) : nullptr;
        if (sit) {   // painted pose with its own stool: feet on the floor line of the picture
            sf::Sprite sp(sit->tex);
            sp.setOrigin(sit->anchor);
            sp.setScale(BAR_S * BAR_SIT_SCALE, BAR_S * BAR_SIT_SCALE);
            sp.setPosition(BAR_SEAT_PX[i] * BAR_S, BAR_Y0 + BAR_SEAT_PY[i] * BAR_S);
            if (hot) sp.setColor(sf::Color(255, 245, 210));
            window.draw(sp);
        } else {
            box(r.left + 20.f, r.top + 84.f, 80.f, 8.f, sf::Color(100, 70, 44));   // a stool
            box(r.left + 56.f, r.top + 92.f, 8.f, 34.f, sf::Color(80, 56, 36));
            RS rs;
            rs.transform.translate(r.left + 60.f, r.top + 74.f).scale(2.f, 2.f);
            drawHeroSprite(window, rs, static_cast<ClassType>(c), 0.f, false, time + c);
        }
        drawText(window, MERC_LORE[c].name, r.left + 60.f, sit ? BAR_Y0 + BAR_SEAT_PY[i] * BAR_S + 3.f : r.top + 128.f, 14, hot ? sf::Color(255, 235, 160) : CLASSES[c].color, true);
        if (hot) {
            sf::RectangleShape o({r.width, r.height + 18.f});
            o.setPosition(r.left, r.top);
            o.setFillColor(sf::Color::Transparent);
            o.setOutlineColor(sf::Color(255, 220, 130));
            o.setOutlineThickness(2.f);
            window.draw(o);
        }
    }
    if (focused(W_BAR_KEEP)) {
        sf::RectangleShape o({BAR_KEEP_RECT.width, BAR_KEEP_RECT.height});
        o.setPosition(BAR_KEEP_RECT.left, BAR_KEEP_RECT.top);
        o.setFillColor(sf::Color::Transparent);
        o.setOutlineColor(sf::Color(255, 220, 130));
        o.setOutlineThickness(2.f);
        window.draw(o);
    }
    if (focused(W_BAR_TROPHY)) {
        sf::RectangleShape o({BAR_TROPHY_RECT.width, BAR_TROPHY_RECT.height});
        o.setPosition(BAR_TROPHY_RECT.left, BAR_TROPHY_RECT.top);
        o.setFillColor(sf::Color::Transparent);
        o.setOutlineColor(sf::Color(255, 220, 130));
        o.setOutlineThickness(2.f);
        window.draw(o);
        drawText(window, T("Trophies"), BAR_TROPHY_RECT.left + BAR_TROPHY_RECT.width / 2.f, BAR_TROPHY_RECT.top + BAR_TROPHY_RECT.height + 4.f, 13, sf::Color(255, 235, 160), true);
    }
    if (time < barBellUntil && !barBellMsg.empty()) {   // the door bell rang: a hero you asked for came with you
        box(0.f, 92.f, 800.f, 26.f, sf::Color(40, 24, 10, 215));
        drawTextFit(window, F("The door bell rang: {0} came because you asked.", barBellMsg), 400.f, 97.f, 14, 740.f, sf::Color(255, 225, 140), true);
    }
    box(0.f, 62.f, 800.f, 24.f, sf::Color(10, 8, 12, 150));
    drawTextFit(window, seated.empty() ? T("Click the bartender or the banner. Mercenaries you hire at a campfire will sit here.")
                                       : T("Click the bartender, the banner, or sit with a mercenary."),
                400.f, 66.f, 13, 700.f, sf::Color(220, 205, 175), true);
    drawButton(window, HH_BACK_BOTTOM, T("Back"), focused(W_HH_BACK));
}

// One icon from the bar_icons strip (hearts 1-5, chest, mug).
void Game::drawBarIcon(int idx, float x, float y, float size) {
    const ArtPic* p = g_art.lazyPic("bar_icons");
    if (!p || idx < 0 || idx >= BAR_ICON_COUNT) return;
    sf::Sprite sp(p->tex, sf::IntRect(idx * 32, 0, 32, 32));
    sp.setPosition(x, y);
    sp.setScale(size / 32.f, size / 32.f);
    window.draw(sp);
}

// Light of the bar: the lamps glow, and the room darkens with the local time (cosmetic only: no game rule reads it).
void Game::drawBarAmbience() {
    int hour = 12;
    if (const char* h = std::getenv("DQ_BAR_HOUR")) hour = std::clamp(std::atoi(h), 0, 23);
    else { const std::time_t now = std::time(nullptr); if (const std::tm* lt = std::localtime(&now)) hour = lt->tm_hour; }
    const int phase = (hour >= 21 || hour < 6) ? 2 : (hour >= 18 || hour < 8) ? 1 : 0;   // 0 day, 1 dusk or dawn, 2 night
    if (phase > 0) {
        sf::RectangleShape sh({800.f, 520.f});
        sh.setFillColor(phase == 2 ? sf::Color(12, 18, 58, 125) : sf::Color(70, 30, 10, 38));
        window.draw(sh);
    }
    const float lamps[2][2] = {{245.f, BAR_Y0 + 240.f * BAR_S}, {630.f, BAR_Y0 + 230.f * BAR_S}};
    for (int l = 0; l < 2; ++l) {
        const float flick = 0.88f + 0.12f * std::sin(time * (3.1f + l * 0.7f) + l * 2.f);
        for (int ring = 0; ring < 5; ++ring) {
            const float rad = (46.f - ring * 8.f) * flick;
            sf::CircleShape c(rad);
            c.setOrigin(rad, rad);
            c.setPosition(lamps[l][0], lamps[l][1]);
            c.setFillColor(sf::Color(255, 180, 70, static_cast<sf::Uint8>((phase == 2 ? 15 : phase == 1 ? 10 : 6) * (1 + ring * 0.35f))));
            window.draw(c, sf::BlendAdd);
        }
    }
}

// The banner on the back wall: every boss and mini-boss, with how often you have beaten it.
void Game::drawTrophies() {
    std::vector<int> kinds;
    for (int i = 0; i < ENEMY_KINDS; ++i) if (ENEMIES[i].boss || miniBoss(static_cast<EnemyKind>(i))) kinds.push_back(i);
    int won = 0;
    for (int i : kinds) if (profile.bestiary[i] > 0) ++won;
    drawTitle(T("Trophies"), 18.f, 32, sf::Color(235, 190, 90));
    drawText(window, F("Bosses defeated: {0} / {1}", won, static_cast<int>(kinds.size())), 400.f, 60.f, 14, sf::Color(220, 205, 175), true);
    const int n = static_cast<int>(kinds.size());
    const int cols = std::min(7, std::max(1, n)), rows = (n + cols - 1) / cols;
    const float cw = 744.f / cols, ch = std::min(160.f, 360.f / rows);
    for (int k = 0; k < n; ++k) {
        const int i = kinds[static_cast<std::size_t>(k)];
        const EnemyStats& st = ENEMIES[i];
        const int kills = profile.bestiary[i];
        const sf::FloatRect r(28.f + (k % cols) * cw + 3.f, 88.f + (k / cols) * (ch + 6.f), cw - 6.f, ch);
        drawCard(window, r, false, kills > 0, kills > 0 ? st.deathColor : sf::Color(80, 70, 60));
        if (kills == 0) {
            drawText(window, "?", r.left + r.width / 2.f, r.top + r.height * 0.25f, 34, sf::Color(110, 100, 90), true);
            drawText(window, "???", r.left + r.width / 2.f, r.top + r.height - 22.f, 13, sf::Color(140, 130, 120), true);
            continue;
        }
        // painted wooden plaque (one atlas, 3 x 5 plaques of 128 px) when the boss has one; the live sprite otherwise
        static const int PLAQUE[ENEMY_KINDS] = {-1, -1, -1, -1, -1, -1, -1, -1, 0, -1, 1, -1, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 2};
        const ArtPic* atlas = PLAQUE[i] >= 0 ? g_art.lazyPic("bar_trophies") : nullptr;
        if (atlas) {
            const int pi = PLAQUE[i];
            const float sc = std::min(r.width - 4.f, r.height - 44.f) / 128.f;
            sf::Sprite ps(atlas->tex, sf::IntRect((pi % 3) * 128, (pi / 3) * 128, 128, 128));
            ps.setScale(sc, sc);
            ps.setPosition(r.left + (r.width - 128.f * sc) / 2.f, r.top + 22.f + (r.height - 44.f - 128.f * sc) / 2.f);
            window.draw(ps);
            drawTextFit(window, T(st.name), r.left + r.width / 2.f, r.top + 4.f, 12, r.width - 8.f, st.deathColor, true);
        } else {
            RS rs;
            rs.transform.translate(r.left + r.width / 2.f, r.top + r.height * 0.62f).scale(1.0f, 1.0f);
            drawEnemySprite(window, rs, static_cast<EnemyKind>(i), time + i * 0.7f);
            drawTextFit(window, T(st.name), r.left + r.width / 2.f, r.top + 4.f, 12, r.width - 8.f, st.deathColor, true);
        }
        drawText(window, F("Defeated: {0}", kills), r.left + r.width / 2.f, r.top + r.height - 18.f, 11, sf::Color(230, 220, 200), true);
    }
    drawButton(window, HH_BACK_BOTTOM, T("Back"), focused(W_HH_BACK));
}

void Game::drawBarKeep() {
    drawTitle(profile.bartender == 1 ? "Garrick" : "Marla", 18.f, 32, sf::Color(235, 190, 90));
    drawCard(window, {28.f, 70.f, 440.f, 140.f}, false, true, sf::Color(150, 110, 60));
    drawWrappedFit(window, barSay.empty() ? T("What can I get you?") : barSay, 44.f, 84.f, 15, 408.f, 114.f, sf::Color(240, 228, 200));
    const char* keepPose = time >= barPoseUntil ? nullptr : barPoseKind == 3 ? "laugh" : barPoseKind == 4 ? "offer_mug" : nullptr;
    const ArtPic* kp = keepPose ? g_art.lazyPic(std::string("bartender_") + (profile.bartender == 2 ? "woman_" : "man_") + keepPose) : nullptr;
    if (kp) {   // laughing at his own rumour, or holding out the mug you just paid for (same 256 px frame as the portrait, feet at its bottom)
        sf::Sprite sp(kp->tex);
        sp.setPosition(120.f, 218.f);
        window.draw(sp);
    } else if (const ArtPic* pp = g_art.lazyPic(profile.bartender == 2 ? "bartender_woman_portrait" : "bartender_man_portrait")) {
        sf::Sprite sp(pp->tex);
        sp.setPosition(120.f, 218.f);
        window.draw(sp);
    } else drawBartenderFigure(window, 250.f, 480.f, 3.5f, profile.bartender == 2, time);
    const std::string labels[5] = {T("Hear a rumor"),
                                   profile.drink ? T("Drink ready") : F("Buy a drink ({0} gold)", BAR_DRINK_GOLD),
                                   T("Chat"), F("Stash ({0}/{1})", stashCount(), stashSlots()), T("Change bartender")};
    for (int i = 0; i < 5; ++i) {
        const auto r = barKeepBtn(i);
        const bool withIcon = i == 1 || i == 3;
        const bool enabled = !(i == 1 && profile.drink);
        drawButton(window, r, withIcon ? "" : labels[i], focused(W_BAR_RUMOR + i), enabled, "", 14);
        if (withIcon)
            drawTextFit(window, labels[i], r.left + (r.width + 35.f) / 2.f, r.top + r.height / 2.f - 10.f, 14,
                        r.width - 43.f, enabled ? sf::Color::White : sf::Color(140, 135, 130), true);
    }
    drawButton(window, barKeepBtn(5), profile.barLevel >= BAR_LEVELS ? F("Tavern level {0} (top)", profile.barLevel) : F("Upgrade tavern to level {0} ({1} gold)", profile.barLevel + 1, BAR_LEVEL_COST[profile.barLevel]),
               focused(W_BAR_UPGRADE), profile.barLevel < BAR_LEVELS && profile.barFund >= BAR_LEVEL_COST[std::min(profile.barLevel, BAR_LEVELS - 1)], "", 13);
    drawText(window, F("Tavern fund: {0} gold", groupDigits(profile.barFund)), 520.f, barKeepBtn(5).top + 42.f, 13, sf::Color(255, 220, 130));
    drawBarIcon(6, barKeepBtn(1).left + 8.f, barKeepBtn(1).top + 3.f, 30.f);   // mug
    drawBarIcon(5, barKeepBtn(3).left + 8.f, barKeepBtn(3).top + 3.f, 30.f);   // chest
    drawButton(window, HH_BACK_BOTTOM, T("Back"), focused(W_HH_BACK));
}

// ---------- Tavern level, the back room (dummy, dice, armorer) ----------
// Tavern level 1 is the bar as it was; 2 opens the back room with the training dummy, 3 the dice table, 4 the armorer.
// Fund gold comes from the end of your runs (see finishRun). Dice use their own generator, never the game's `rng`.

bool Game::barUpgradeTavern() {
    if (profile.barLevel >= BAR_LEVELS) { barSay = T("The tavern is already at its top level."); audio.play(Sfx::Error); return false; }
    const int cost = BAR_LEVEL_COST[profile.barLevel];
    if (profile.barFund < cost) { barSay = F("Not enough in the tavern fund ({0} gold needed).", cost); audio.play(Sfx::Error); return false; }
    profile.barFund -= cost;
    ++profile.barLevel;
    const char* unlock = profile.barLevel == 2 ? "The back room is open now. A training dummy waits there." :
                         profile.barLevel == 3 ? "The dice table is ready in the back room." : "The armorer has set up his rack in the back room.";
    barSay = F("The tavern is now level {0}. {1}", profile.barLevel, T(unlock));
    audio.play(Sfx::Coin);
    saveProfile();
    return true;
}

bool Game::barTrain() {
    const int c = barMerc;
    if (c < 0 || c >= ORIGINAL_CLASS_COUNT || !(profile.mercMet >> c & 1u)) { barSay = T("Pick a mercenary you have met."); audio.play(Sfx::Error); return false; }
    if (barTrained) { barSay = T("You already trained this visit. Come back next time."); audio.play(Sfx::Error); return false; }
    if (profile.mercPoints[c] >= TRAIN_MAX_POINTS) { barSay = F("{0} cannot get closer through training alone (affinity 4 is the limit).", MERC_LORE[c].name); audio.play(Sfx::Error); return false; }
    ++profile.mercPoints[c];
    barTrained = true;
    barSay = F("{0} trains with you. +1 affinity point.", MERC_LORE[c].name);
    audio.play(Sfx::Whiff);
    saveProfile();
    return true;
}

bool Game::barArmor() {
    const int c = barMerc;
    if (c < 0 || c >= ORIGINAL_CLASS_COUNT || !(profile.mercMet >> c & 1u)) { barSay = T("Pick a mercenary you have met."); audio.play(Sfx::Error); return false; }
    const int g = profile.mercGear[c];
    if (g >= GEAR_MAX) { barSay = T("Their gear is at the top level."); audio.play(Sfx::Error); return false; }
    if (profile.barFund < GEAR_COST[g]) { barSay = F("Not enough in the tavern fund ({0} gold needed).", GEAR_COST[g]); audio.play(Sfx::Error); return false; }
    profile.barFund -= GEAR_COST[g];
    profile.mercGear[c] = g + 1;
    barSay = F("{0}'s gear is now level {1}: +{2}% HP and attack.", MERC_LORE[c].name, g + 1, 10 * (g + 1));
    audio.play(Sfx::Coin);
    saveProfile();
    return true;
}

// Settles one game of dice: a win pays the stake once more, a tie gives it back, a loss keeps it.
int Game::barDice(int bet, int mine, int theirs) {
    const bool blessing = bet == 3;
    const int stake = blessing ? 1 : DICE_STAKE[std::clamp(bet, 0, 2)];
    if (diceLeft <= 0) { barSay = T("No more games this visit."); audio.play(Sfx::Error); return 2; }
    if (blessing ? (diceBlessUsed || profile.blessing < 1) : profile.barFund < stake) {
        barSay = blessing ? T("You have no blessing point to bet, or you already bet one this visit.") : T("Not enough in the tavern fund for that bet.");
        audio.play(Sfx::Error);
        return 2;
    }
    --diceLeft;
    if (blessing) diceBlessUsed = true;
    const int outcome = mine > theirs ? 1 : mine < theirs ? -1 : 0;
    int& purse = blessing ? profile.blessing : profile.barFund;
    purse += outcome * stake;
    if (blessing && outcome > 0) profile.blessingEarned += stake;
    diceOutcome = outcome;
    const std::string what = blessing ? T("blessing point") : T("gold");
    barSay = outcome > 0 ? F("You win! +{0} {1}", stake, what) : outcome < 0 ? F("You lose. -{0} {1}", stake, what) : T("A tie. Your bet comes back.");
    audio.play(outcome > 0 ? Sfx::Coin : outcome < 0 ? Sfx::Error : Sfx::Click);
    saveProfile();
    return outcome;
}

int Game::barRollDice(int bet) {
    static std::mt19937 gen{std::random_device{}()};   // own generator: the game's `rng` stays untouched
    std::uniform_int_distribution<int> d6(1, 6);
    const int m0 = d6(gen), m1 = d6(gen), t0 = d6(gen), t1 = d6(gen);
    const int before = diceLeft;
    const int r = barDice(bet, m0 + m1, t0 + t1);
    if (diceLeft != before) { diceMine[0] = m0; diceMine[1] = m1; diceTheirs[0] = t0; diceTheirs[1] = t1; }
    return r;
}

static void drawDie(sf::RenderTarget& t, float x, float y, float s, int v) {
    sf::RectangleShape r({s, s});
    r.setPosition(x, y);
    r.setFillColor(sf::Color(236, 228, 208));
    r.setOutlineColor(sf::Color(70, 50, 40));
    r.setOutlineThickness(2.f);
    t.draw(r);
    static const float P[7][6][2] = {{}, {{.5f, .5f}}, {{.25f, .25f}, {.75f, .75f}}, {{.25f, .25f}, {.5f, .5f}, {.75f, .75f}},
        {{.25f, .25f}, {.75f, .25f}, {.25f, .75f}, {.75f, .75f}}, {{.25f, .25f}, {.75f, .25f}, {.5f, .5f}, {.25f, .75f}, {.75f, .75f}},
        {{.25f, .25f}, {.75f, .25f}, {.25f, .5f}, {.75f, .5f}, {.25f, .75f}, {.75f, .75f}}};
    const int n = v < 1 || v > 6 ? 0 : (v == 1 ? 1 : v);
    for (int i = 0; i < n; ++i) {
        sf::CircleShape c(s * 0.09f);
        c.setOrigin(s * 0.09f, s * 0.09f);
        c.setPosition(x + P[v][i][0] * s, y + P[v][i][1] * s);
        c.setFillColor(sf::Color(40, 30, 28));
        t.draw(c);
    }
}

// The back room: a door back to the bar, and the three activities. Locked ones show the tavern level they need.
void Game::drawBackRoom() {
    const ArtPic* own = g_art.lazyPic("bar_back_bg");   // the painted room, once it exists
    const ArtPic* bgp = own ? own : g_art.lazyPic("bg_bar");   // until then: the bar, dimmed and bluer
    if (bgp) {
        sf::Sprite bg(bgp->tex);
        bg.setScale(BAR_S, BAR_S);
        bg.setPosition(0.f, BAR_Y0);
        if (!own) bg.setColor(sf::Color(120, 130, 190));
        window.draw(bg);
    } else window.draw(rect({800.f, 520.f}, sf::Color(40, 34, 46), {400.f, 260.f}));
    drawTitle(T("The back room"), 18.f, 32, sf::Color(235, 190, 90));
    const char* names[3] = {"Training dummy", "Dice table", "Armorer's rack"};
    const char* pics[3] = {"bar_prop_dummy", "bar_prop_dice", "bar_prop_rack"};
    const int need[3] = {2, 3, 4};
    for (int i = 0; i < 3; ++i) {
        const sf::FloatRect r = barBackRect(i);
        const bool open = profile.barLevel >= need[i];
        const float footX = r.left + r.width / 2.f, footY = r.top + r.height + 14.f;
        if (const ArtPic* p = g_art.lazyPic(pics[i])) {
            sf::Sprite sp(p->tex);
            sp.setOrigin(p->anchor);
            sp.setScale(0.72f, 0.72f);
            sp.setPosition(footX, footY);
            sp.setColor(open ? (focused(W_BAR_DUMMY + i) ? sf::Color(255, 245, 210) : sf::Color::White) : sf::Color(70, 70, 90, 200));
            window.draw(sp);
        }
        drawTextFit(window, T(names[i]), footX, footY + 6.f, 14, 160.f, open ? sf::Color(240, 225, 190) : sf::Color(150, 150, 165), true);
        if (!open) drawTextFit(window, F("Needs tavern level {0}", need[i]), footX, footY + 24.f, 12, 160.f, sf::Color(200, 150, 120), true);
    }
    drawText(window, F("Tavern level {0}   Fund: {1} gold", profile.barLevel, groupDigits(profile.barFund)), 400.f, 62.f, 14, sf::Color(255, 220, 130), true);
    drawButton(window, HH_BACK_BOTTOM, T("Back"), focused(W_HH_BACK));
}

// One screen for the three activities: barAct 0 dummy, 1 dice, 2 armorer.
void Game::drawBarActivity() {
    static const char* titles[3] = {"Training dummy", "Dice table", "Armorer's rack"};
    drawTitle(T(titles[barAct]), 18.f, 32, sf::Color(235, 190, 90));
    drawText(window, F("Fund: {0} gold", groupDigits(profile.barFund)) + (barAct == 1 ? "    " + F("Blessing points: {0}", profile.blessing) : std::string()),
             28.f, 54.f, 14, sf::Color(255, 220, 130));
    if (barAct != 1) {
        for (int i = 0; i < ORIGINAL_CLASS_COUNT; ++i) {
            const sf::FloatRect r = heroCard(i);
            const bool met = profile.mercMet >> i & 1u;
            drawCard(window, r, focused(W_BAR_MERC + i) || barMerc == i, met, CLASSES[i].color);
            if (met) {
                RS rs;
                rs.transform.translate(r.left + 24.f, r.top + 30.f).scale(1.1f, 1.1f);
                drawHeroSprite(window, rs, static_cast<ClassType>(i), 0.f, false, time + i);
                drawText(window, MERC_LORE[i].name, r.left + 52.f, r.top + 4.f, 15, CLASSES[i].color);
                const std::string sub = barAct == 0 ? F("Affinity {0} / {1}", mercLevel(profile.mercPoints[i]), MERC_LEVELS)
                                                    : F("Gear level {0} / {1}", profile.mercGear[i], GEAR_MAX);
                drawText(window, sub, r.left + 52.f, r.top + 26.f, 11, sf::Color(205, 200, 190));
            } else {
                drawText(window, "???", r.left + 16.f, r.top + 12.f, 16, sf::Color(130, 125, 120));
            }
        }
    }
    drawCard(window, {508.f, 70.f, 264.f, 308.f}, false, true, sf::Color(150, 110, 60));
    if (barAct == 0) {
        const int c = barMerc;
        const bool ok = c >= 0 && (profile.mercMet >> c & 1u) && !barTrained && profile.mercPoints[c] < TRAIN_MAX_POINTS;
        drawWrapped(window, T("Train with the dummy: one mercenary gains 1 affinity point, once per visit, up to affinity 4."), 520.f, 82.f, 13, 240.f, 17.f, sf::Color(215, 205, 185), 5);
        drawButton(window, BAR_GO_BTN, barTrained ? T("Trained today") : T("Train"), focused(W_BAR_GO), ok, "", 15);
    } else if (barAct == 2) {
        const int c = barMerc;
        const int g = c >= 0 ? profile.mercGear[c] : 0;
        drawWrapped(window, T("The armorer improves a mercenary's gear for good: +10% HP and attack per level, 3 levels."), 520.f, 82.f, 13, 240.f, 17.f, sf::Color(215, 205, 185), 5);
        const bool ok = c >= 0 && (profile.mercMet >> c & 1u) && g < GEAR_MAX && profile.barFund >= GEAR_COST[std::min(g, GEAR_MAX - 1)];
        drawButton(window, BAR_GO_BTN, g >= GEAR_MAX ? T("Top level") : F("Upgrade gear ({0} gold)", GEAR_COST[g]), focused(W_BAR_GO), ok, "", 15);
    } else {
        drawWrapped(window, F("Roll two dice against {0}. Win and you gain the stake, lose and it is gone, tie and it comes back. Games left this visit: {1}", profile.bartender == 1 ? "Garrick" : "Marla", diceLeft),
                    520.f, 82.f, 13, 240.f, 17.f, sf::Color(215, 205, 185), 6);
        for (int i = 0; i < 4; ++i) {
            const bool ok = diceLeft > 0 && (i == 3 ? (!diceBlessUsed && profile.blessing >= 1) : profile.barFund >= DICE_STAKE[i]);
            drawButton(window, barBetBtn(i), i == 3 ? T("Bet 1 blessing point") : F("Bet {0} gold", DICE_STAKE[i]), focused(W_BAR_BET + i), ok, "", 14);
        }
        if (diceOutcome != 2) {
            drawText(window, T("You"), 120.f, 150.f, 14, sf::Color(235, 220, 190), true);
            drawText(window, profile.bartender == 1 ? "Garrick" : "Marla", 330.f, 150.f, 14, sf::Color(235, 220, 190), true);
            for (int k = 0; k < 2; ++k) { drawDie(window, 80.f + 44.f * k, 180.f, 36.f, diceMine[k]); drawDie(window, 290.f + 44.f * k, 180.f, 36.f, diceTheirs[k]); }
            drawText(window, std::to_string(diceMine[0] + diceMine[1]), 120.f, 232.f, 22, sf::Color(255, 235, 170), true);
            drawText(window, std::to_string(diceTheirs[0] + diceTheirs[1]), 330.f, 232.f, 22, sf::Color(255, 235, 170), true);
        } else if (const ArtPic* p = g_art.lazyPic("bar_prop_dice")) {
            sf::Sprite sp(p->tex);
            sp.setOrigin(p->anchor);
            sp.setScale(0.9f, 0.9f);
            sp.setPosition(230.f, 330.f);
            window.draw(sp);
        }
    }
    drawWrappedFit(window, barSay, 28.f, 396.f, 14, 450.f, 60.f, sf::Color(240, 228, 200));
    drawButton(window, HH_BACK_BOTTOM, T("Back"), focused(W_HH_BACK));
}

void Game::drawTavern() {
    if (barPlace == 0) { drawBarRoom(); return; }
    if (barPlace == 1) { drawBarKeep(); return; }
    if (barPlace == 3) { drawTrophies(); return; }
    if (barPlace == 4) { drawBackRoom(); return; }
    if (barPlace == 5) { drawBarActivity(); return; }
    drawTitle(T("The Bar"), 18.f, 32, sf::Color(235, 190, 90));
    drawButton(window, BAR_MODE_BTN, barStash ? T("Mercenaries") : F("Stash ({0}/{1})", stashCount(), stashSlots()), focused(W_BAR_MODE), true, "", 14);
    if (barStash) {
        drawWrapped(window, T("Keep an item here between runs. On the hero screen you pick one to take with you. More slots open as your mercenaries grow closer."),
                    28.f, 90.f, 14, 440.f, 18.f, sf::Color(215, 205, 185), 5);
        for (int i = 0; i < 3; ++i) {
            const sf::FloatRect r = barSlot(i);
            if (i >= stashSlots()) {
                drawCard(window, r, false, false, sf::Color(70, 62, 55));
                drawTextFit(window, F("Opens at affinity {0}", i == 1 ? 3 : 5), r.left + 10.f, r.top + 22.f, 13, r.width - 20.f, sf::Color(140, 135, 130));
            } else if (profile.stash[i].valid()) {
                drawItemCard(profile.stash[i], r, focused(W_BAR_SLOT + i) || stashSel == i, nullptr);
            } else {
                drawCard(window, r, focused(W_BAR_SLOT + i) || stashSel == i, true, sf::Color(110, 95, 70));
                drawText(window, T("Empty"), r.left + 10.f, r.top + 22.f, 14, sf::Color(170, 160, 145));
            }
        }
        if (stashSel < stashSlots() && profile.stash[stashSel].valid())
            drawButton(window, BAR_THROW_BTN, stashThrowArm == stashSel ? T("Press again to throw away") : T("Throw away"),
                       focused(W_BAR_THROW), true, "", 13);
        drawButton(window, HH_BACK_BOTTOM, T("Back"), focused(W_HH_BACK));
        return;
    }
    for (int i = 0; i < ORIGINAL_CLASS_COUNT; ++i) {
        const sf::FloatRect r = heroCard(i);
        const bool met = profile.mercMet >> i & 1u;
        drawCard(window, r, focused(W_BAR_MERC + i) || barMerc == i, met, CLASSES[i].color);
        if (met) {
            RS rs;
            rs.transform.translate(r.left + 24.f, r.top + 30.f).scale(1.1f, 1.1f);
            drawHeroSprite(window, rs, static_cast<ClassType>(i), 0.f, false, time + i);
            drawText(window, MERC_LORE[i].name, r.left + 52.f, r.top + 4.f, 15, CLASSES[i].color);
            drawText(window, T(CLASSES[i].name), r.left + 52.f, r.top + 26.f, 11, sf::Color(200, 195, 185));
            const int ml = mercLevel(profile.mercPoints[i]);
            drawTextRight(window, std::to_string(ml) + "/" + std::to_string(MERC_LEVELS), r.left + r.width - 8.f, r.top + 14.f, 13, sf::Color(255, 215, 110));
            if (ml >= 1) drawBarIcon((ml - 1) / 2, r.left + r.width - 50.f, r.top + 9.f, 22.f);
        } else {
            drawText(window, "???", r.left + 16.f, r.top + 12.f, 16, sf::Color(130, 125, 120));
            drawText(window, T("Not met yet"), r.left + 70.f, r.top + 16.f, 12, sf::Color(130, 125, 120));
        }
    }
    drawCard(window, HERO_PANEL, false, true, CLASSES[barMerc].color);
    const bool met = profile.mercMet >> barMerc & 1u;
    const int pts = profile.mercPoints[barMerc], lvl = mercLevel(pts);
    if (met) {
        RS rs;
        rs.transform.translate(HERO_PANEL.left + 50.f, HERO_PANEL.top + 70.f).scale(1.8f, 1.8f);
        drawHeroSprite(window, rs, static_cast<ClassType>(barMerc), 0.f, false, time);
        drawText(window, MERC_LORE[barMerc].name, HERO_PANEL.left + 100.f, HERO_PANEL.top + 18.f, 22, CLASSES[barMerc].color);
        drawText(window, T(CLASSES[barMerc].name), HERO_PANEL.left + 100.f, HERO_PANEL.top + 48.f, 13, sf::Color(205, 200, 190));
        const int next = lvl < MERC_LEVELS ? MERC_LEVEL_POINTS[lvl] : pts;
        drawText(window, F("Affinity {0} / {1}", lvl, MERC_LEVELS), HERO_PANEL.left + 100.f, HERO_PANEL.top + 72.f, 13, sf::Color(255, 215, 110));
        if (lvl >= 1) drawBarIcon((lvl - 1) / 2, HERO_PANEL.left + 214.f, HERO_PANEL.top + 66.f, 24.f);
        drawText(window, F("Points {0} / {1}", pts, next), HERO_PANEL.left + 100.f, HERO_PANEL.top + 92.f, 12, sf::Color(200, 190, 160));
        const bool asked = profile.mercRequest >> barMerc & 1u;
        drawButton(window, BAR_ASK_BTN, asked ? T("Message left (cancel)") : T("Ask the bartender to call them"), focused(W_BAR_ASK) || asked, true, "", 12);
        const bool canGift = !(barGifted >> barMerc & 1u) && profile.mercPoints[barMerc] < BAR_GIFT_MAX_POINTS && profile.barFund >= BAR_GIFT_COST;
        drawButton(window, BAR_GIFT_BTN, F("Give {0} ({1} gold from the fund)", T(BAR_GIFTS[barMerc % 4]), BAR_GIFT_COST), focused(W_BAR_GIFT), canGift, "", 12);
    } else {
        drawWrapped(window, T("Hire this hero at a campfire to meet them."), HERO_PANEL.left + 14.f, HERO_PANEL.top + 40.f, 14, 236.f, 18.f, sf::Color(190, 185, 175), 3);
    }
    for (int i = 0; i < MERC_TALKS; ++i) {
        const bool open = met && (lvl >= MERC_TALK_LEVEL[i] || (profile.mercTalks[barMerc] >> i & 1));
        drawButton(window, barTalkBtn(i), open ? F("Talk {0}", i + 1) : F("Talk {0} (affinity {1})", i + 1, MERC_TALK_LEVEL[i]),
                   focused(W_BAR_TALK + i) || barTalk == i, open, "", 13);
    }
    if (met && barTalk >= 0) {
        drawWrappedFit(window, MERC_LORE[barMerc].name + std::string(": \"") + mercTalkText(barMerc, barTalk) + "\"",
                       BAR_TALK_AREA.left, BAR_TALK_AREA.top, 14, BAR_TALK_AREA.width, BAR_TALK_AREA.height, sf::Color(235, 225, 205));
    } else {
        const char* lines[MERC_LEVELS] = {"Affinity 1: +3% HP", "Affinity 2: +3% attack", "Affinity 3: skill ready 1 round sooner",
                                          "Affinity 4: +5% HP and attack", "Affinity 5: +5% HP and attack", "Affinity 6: +3% HP",
                                          "Affinity 7: +3% attack", "Affinity 8: +5% HP", "Affinity 9: +5% attack", "Affinity 10: +5% HP and attack"};
        for (int i = 0; i < MERC_LEVELS; ++i)
            drawTextFit(window, T(lines[i]), BAR_TALK_AREA.left + 6.f + (i / 5) * 366.f, BAR_TALK_AREA.top + 14.f * (i % 5), 13, 350.f,
                        lvl >= i + 1 ? sf::Color(255, 220, 130) : sf::Color(190, 181, 171));
    }
    drawButton(window, HH_BACK_BOTTOM, T("Back"), focused(W_HH_BACK));
}
