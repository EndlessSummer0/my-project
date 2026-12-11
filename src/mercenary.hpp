// mercenary.hpp - mercenaries in Heroes Mode: hire one at a campfire, they fight beside you
// (they act after you, enemies sometimes hit them), they get back up when you rest.
// Winning a run with a mercenary gives affinity and opens the bar, where you talk to them.
// Included from screens.hpp. None of this uses the game's random numbers unless a mercenary
// is actually in the party, so normal runs play exactly as before.
#pragma once

const sf::Vector2f MERC_STAGE_POS[MERC_MAX] = {{78.f, 262.f}, {136.f, 290.f}};

bool Game::mercEnabled() const {
    return !kingActive && (mode == 0 || mode == 1) && difficulty >= 1;   // Normal, Hard (all curses), Escalation
}

int Game::mercCount() const {
    int n = 0;
    for (const Merc& m : mercs) n += m.cls >= 0;
    return n;
}

int Game::mercsAlive() const {
    int n = 0;
    for (const Merc& m : mercs) n += m.cls >= 0 && !m.down && m.hp > 0;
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
        for (int c = 0; c < CLASS_COUNT; ++c) if (wanted >> c & 1u) return c;
    }
    unsigned h = runSeed * 2654435761u ^ (static_cast<unsigned>(depth) * 40503u + 977u);
    h ^= h >> 13;
    h *= 0x5bd1e995u;
    h ^= h >> 15;
    if (static_cast<int>(h % 100u) >= MERC_OFFER_PCT) return -1;
    int pool[CLASS_COUNT], n = 0;
    for (int c = 0; c < CLASS_COUNT; ++c) {
        bool taken = c == static_cast<int>(hero.cls);
        for (const Merc& m : mercs) taken = taken || m.cls == c;
        if (!taken) pool[n++] = c;
    }
    return n ? pool[(h >> 8) % static_cast<unsigned>(n)] : -1;
}

int Game::mercPrice() const { return 50 + 10 * depth; }

// Plain class stats at the hero's level, plus what affinity gives (see merc_data.hpp).
Game::MercStats Game::mercStats(const Merc& m) const {
    Hero t;
    t.cls = static_cast<ClassType>(std::clamp(m.cls, 0, CLASS_COUNT - 1));
    t.level = hero.level;
    for (int i = 0; i < ATTR_COUNT; ++i) t.attr[i] = CLASSES[static_cast<int>(t.cls)].attrs[i] + (hero.level - 1);
    deriveStats(t);
    const int lvl = mercLevel(profile.mercPoints[std::clamp(m.cls, 0, CLASS_COUNT - 1)]);
    const int hpPct = (lvl >= 1 ? 3 : 0) + (lvl >= 4 ? 5 : 0) + (lvl >= 5 ? 5 : 0);
    const int atkPct = (lvl >= 2 ? 3 : 0) + (lvl >= 4 ? 5 : 0) + (lvl >= 5 ? 5 : 0);
    return {t.maxHp * (100 + hpPct) / 100, t.atk * (100 + atkPct) / 100, t.mag * (100 + atkPct) / 100, t.def, t.mr};
}

bool Game::hireMerc() {
    const int c = mercOffer();
    if (c < 0) return false;
    if (hero.gold < mercPrice()) {
        addLog(T("You cannot afford a mercenary."));
        audio.play(Sfx::Error);
        return false;
    }
    for (Merc& m : mercs) {
        if (m.cls >= 0) continue;
        hero.gold -= mercPrice();
        m = Merc{};
        m.cls = c;
        m.hp = mercStats(m).maxHp;
        mercHiredDepth = depth;
        profile.mercMet |= 1u << c;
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
    for (int i = 0; i < MERC_MAX; ++i) if (mercs[i].cls >= 0 && !mercs[i].down && mercs[i].hp > 0) pool[n++] = i;
    return n ? pool[n == 1 ? 0 : randInt(0, n - 1)] : -1;
}

// After your action, each mercenary hits the enemy you are targeting. Every third round they use a skill.
void Game::mercsAct() {
    if (kingActive || mercsAlive() == 0) return;
    for (int i = 0; i < MERC_MAX; ++i) {
        Merc& m = mercs[i];
        if (m.cls < 0 || m.down || m.hp <= 0 || allFoesDead()) continue;
        fixTarget();
        const int fi = targetIdx;
        if (fi < 0 || fi >= foeCount() || !foes()[fi].alive) continue;
        const MercStats st = mercStats(m);
        const bool magic = st.mag > st.atk;
        const bool skill = m.cd <= 0 && turnCount >= 2;
        const float power = skill ? 1.8f : 0.9f;
        Enemy& e = foes()[fi];
        const int lvl = mercLevel(profile.mercPoints[m.cls]);
        const int dmg = std::min(e.hp, std::max(1, static_cast<int>(dmgTo((magic ? st.mag : st.atk) * power, magic ? effMr(e) : effDef(e)))));
        e.hp -= dmg;
        e.hitDelay = 0.15f;
        e.hitStrength = skill ? 3.f : 1.5f;
        e.hitHeavy = skill;
        const sf::Color col = CLASSES[m.cls].color;
        fx(skill ? FxKind::Impact : FxKind::Slash, foeBase(fi) + sf::Vector2f(-10.f, -8.f * foeScale(fi)), col, 0.3f, 0.1f);
        floatText(foeBase(fi) + sf::Vector2f(0.f, -16.f * foeScale(fi)), std::to_string(dmg), col, skill ? 24 : 18, 0.15f);
        audio.cue(magic ? Sfx::Charge : Sfx::Whiff, 40.f, 0.05f);
        addLog(F(skill ? "{0} strikes {1} with a skill for {2}!" : "{0} hits {1} for {2}.", MERC_LORE[m.cls].name, foeName(e), dmg));
        m.cd = skill ? std::max(1, 3 - (lvl >= 3 ? 1 : 0)) : m.cd - 1;
        killCheck(fi, 0.3f);
    }
}

bool Game::damageMerc(int idx, int dmg, bool magic) {
    Merc& m = mercs[idx];
    const MercStats st = mercStats(m);
    const double ratio = (100.0 + (magic ? heroMr() : heroDef())) / (100.0 + (magic ? st.mr : st.def));
    dmg = std::max(1, static_cast<int>(dmg * ratio));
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
        addLog(F("{0} has fallen!", MERC_LORE[m.cls].name));
    } else {
        addLog(F("{0} takes {1} damage.", MERC_LORE[m.cls].name, dmg));
    }
    return false;
}

// Resting at a campfire: fallen mercenaries get back up (half HP), the others heal like you.
void Game::mercsRest() {
    for (Merc& m : mercs) {
        if (m.cls < 0) continue;
        const int maxHp = mercStats(m).maxHp;
        if (m.down) { m.down = false; m.hp = std::max(1, maxHp / 2); }
        else m.hp = std::min(maxHp, m.hp + maxHp * 40 / 100);
        m.cd = 0;
        addLog(F("{0} is ready to fight again.", MERC_LORE[m.cls].name));
    }
}

// A run won with mercenaries: affinity for each, and the first time the bar opens.
void Game::mercsWin() {
    bool any = false;
    for (const Merc& m : mercs) {
        if (m.cls < 0) continue;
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
    RS rs;
    rs.transform.translate(MERC_STRIP.left + 40.f, MERC_STRIP.top + 36.f).scale(1.5f, 1.5f);
    drawHeroSprite(window, rs, static_cast<ClassType>(c), 0.f, false, time);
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
        if (m.cls < 0) continue;
        const MercStats st = mercStats(m);
        const sf::Vector2f p = MERC_STAGE_POS[i];
        g_flash = mercFlash[i] > 0.f ? mercFlash[i] * 4.f : 0.f;
        g_alpha = m.down ? 0.5f : 1.f;
        RS rs;
        rs.transform.translate(p).scale(2.3f, 2.3f);
        drawShadow(p + sf::Vector2f(0.f, 40.f), 22.f, 5.f);
        drawHeroSprite(window, rs, static_cast<ClassType>(m.cls), 0.f, false, time + i * 0.7f);
        g_flash = 0.f;
        g_alpha = 1.f;
        const float w = 64.f, frac = std::clamp(static_cast<float>(m.hp) / std::max(1, st.maxHp), 0.f, 1.f);
        window.draw(rect({w, 6.f}, sf::Color(20, 18, 24, 200), {p.x, p.y + 53.f}));
        window.draw(rect({w * frac, 6.f}, frac > 0.5f ? sf::Color(90, 200, 110) : frac > 0.25f ? sf::Color(230, 190, 70) : sf::Color(220, 80, 70), {p.x - w / 2.f + w * frac / 2.f, p.y + 53.f}));
        drawText(window, MERC_LORE[m.cls].name, p.x, p.y + 56.f, 11, sf::Color(225, 220, 210), true);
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
sf::FloatRect barTalkBtn(int i) { return {520.f, 214.f + 30.f * i, 240.f, 26.f}; }
constexpr int W_BAR_MERC = 3100, W_BAR_TALK = 3115, W_BAR_MODE = 3121, W_BAR_ASK = 3122, W_BAR_SLOT = 3123, W_BAR_THROW = 3126;
const sf::FloatRect BAR_MODE_BTN(560.f, 466.f, 212.f, 34.f), BAR_ASK_BTN(520.f, 178.f, 240.f, 26.f), BAR_THROW_BTN(520.f, 340.f, 240.f, 28.f);
sf::FloatRect barSlot(int i) { return {520.f, 100.f + 70.f * i, 240.f, 62.f}; }

void Game::barWidgets() {
    if (barStash) {
        for (int i = 0; i < stashSlots(); ++i) addWidget(barSlot(i), W_BAR_SLOT + i);
        if (stashSel < stashSlots() && profile.stash[stashSel].valid()) addWidget(BAR_THROW_BTN, W_BAR_THROW);
    } else {
        for (int i = 0; i < CLASS_COUNT; ++i) addWidget(heroCard(i), W_BAR_MERC + i);
        for (int i = 0; i < MERC_LEVELS; ++i) addWidget(barTalkBtn(i), W_BAR_TALK + i);
        if (profile.mercMet >> barMerc & 1u) addWidget(BAR_ASK_BTN, W_BAR_ASK);
    }
    addWidget(BAR_MODE_BTN, W_BAR_MODE);
    addWidget({320.f, 466.f, 160.f, 34.f}, W_HH_BACK);
}

bool Game::barActivate(int id) {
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
    if (id >= W_BAR_MERC && id < W_BAR_MERC + CLASS_COUNT) {
        barMerc = id - W_BAR_MERC;
        barTalk = -1;
        audio.play(Sfx::Click);
        return true;
    }
    if (id >= W_BAR_TALK && id < W_BAR_TALK + MERC_LEVELS) {
        const int t = id - W_BAR_TALK;
        const int lvl = mercLevel(profile.mercPoints[barMerc]);
        if (!(profile.mercMet >> barMerc & 1u) || lvl < t + 1) { audio.play(Sfx::Error); return true; }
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

void Game::drawTavern() {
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
        drawButton(window, {320.f, 466.f, 160.f, 34.f}, T("Back"), focused(W_HH_BACK));
        return;
    }
    for (int i = 0; i < CLASS_COUNT; ++i) {
        const sf::FloatRect r = heroCard(i);
        const bool met = profile.mercMet >> i & 1u;
        drawCard(window, r, focused(W_BAR_MERC + i) || barMerc == i, met, CLASSES[i].color);
        if (met) {
            RS rs;
            rs.transform.translate(r.left + 24.f, r.top + 30.f).scale(1.1f, 1.1f);
            drawHeroSprite(window, rs, static_cast<ClassType>(i), 0.f, false, time + i);
            drawText(window, MERC_LORE[i].name, r.left + 52.f, r.top + 4.f, 15, CLASSES[i].color);
            drawText(window, T(CLASSES[i].name), r.left + 52.f, r.top + 26.f, 11, sf::Color(200, 195, 185));
            drawTextRight(window, std::string("* ") + std::to_string(mercLevel(profile.mercPoints[i])) + "/" + std::to_string(MERC_LEVELS),
                          r.left + r.width - 8.f, r.top + 14.f, 13, sf::Color(255, 215, 110));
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
        drawText(window, F("Points {0} / {1}", pts, next), HERO_PANEL.left + 100.f, HERO_PANEL.top + 92.f, 12, sf::Color(200, 190, 160));
        const bool asked = profile.mercRequest >> barMerc & 1u;
        drawButton(window, BAR_ASK_BTN, asked ? T("Message left (cancel)") : T("Ask the bartender to call them"), focused(W_BAR_ASK) || asked, true, "", 12);
    } else {
        drawWrapped(window, T("Hire this hero at a campfire to meet them."), HERO_PANEL.left + 14.f, HERO_PANEL.top + 40.f, 14, 236.f, 18.f, sf::Color(190, 185, 175), 3);
    }
    for (int i = 0; i < MERC_LEVELS; ++i) {
        const bool open = met && lvl >= i + 1;
        drawButton(window, barTalkBtn(i), open ? F("Talk {0}", i + 1) : F("Talk {0} (affinity {1})", i + 1, i + 1),
                   focused(W_BAR_TALK + i) || barTalk == i, open, "", 13);
    }
    if (met && barTalk >= 0) {
        drawWrapped(window, MERC_LORE[barMerc].name + std::string(": \"") + mercTalkText(barMerc, barTalk) + "\"",
                    BAR_TALK_AREA.left, BAR_TALK_AREA.top, 14, BAR_TALK_AREA.width, 18.f, sf::Color(235, 225, 205), 4);
    } else {
        const char* lines[MERC_LEVELS] = {"Affinity 1: +3% HP", "Affinity 2: +3% attack", "Affinity 3: skill ready 1 round sooner",
                                          "Affinity 4: +5% HP and attack", "Affinity 5: +5% HP and attack (gear upgrade and awakening: coming)"};
        for (int i = 0; i < MERC_LEVELS; ++i)
            drawText(window, T(lines[i]), BAR_TALK_AREA.left + 6.f, BAR_TALK_AREA.top + 14.f * i, 12,
                     lvl >= i + 1 ? sf::Color(255, 220, 130) : sf::Color(150, 145, 140));
    }
    drawButton(window, {320.f, 466.f, 160.f, 34.f}, T("Back"), focused(W_HH_BACK));
}
