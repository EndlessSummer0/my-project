// screens.hpp - input (keyboard, mouse, controller), the clickable widgets of every
// screen, and all drawing.
#pragma once
#include "battle.hpp"

// ---------- Screen layouts (shared by input and drawing) ----------
sf::FloatRect menuCard(int i) { return {44.f + (i % 3) * 240.f, 100.f + (i / 3) * 53.f, 232.f, 48.f}; }
const sf::FloatRect MENU_SEL[3] = {{88.f, 318.f, 200.f, 34.f}, {300.f, 318.f, 200.f, 34.f}, {512.f, 318.f, 200.f, 34.f}};
sf::FloatRect menuButton(int i) { return {88.f + i * 158.f, 362.f, 148.f, 34.f}; }
sf::FloatRect optionRow(int i) { return {170.f, 90.f + i * 42.f, 460.f, 38.f}; }
sf::FloatRect optionArrow(int i, int direction) {
    const sf::FloatRect row = optionRow(i);
    return {row.left + row.width - 115.f + 92.f * direction - 16.f, row.top + 3.f, 32.f, 32.f};
}
const sf::FloatRect OPT_BACK(300.f, 420.f, 200.f, 38.f);
const sf::FloatRect REC_BACK(410.f, 466.f, 200.f, 36.f);
const sf::FloatRect REC_PAGE(190.f, 466.f, 200.f, 36.f);
sf::FloatRect pauseButton(int i) { return {290.f, 160.f + i * 46.f, 220.f, 38.f}; }
sf::FloatRect charTabRect(int i) { return {60.f + i * 150.f, 58.f, 140.f, 28.f}; }
sf::FloatRect charMinus(int i) { return {370.f, 140.f + i * 64.f, 34.f, 34.f}; }
sf::FloatRect charPlus(int i) { return {450.f, 140.f + i * 64.f, 34.f, 34.f}; }
const sf::FloatRect CHAR_OK(440.f, 458.f, 180.f, 36.f);
const sf::FloatRect CHAR_RESET(240.f, 458.f, 180.f, 36.f);
const sf::FloatRect CHAR_CLOSE(580.f, 458.f, 160.f, 36.f);
const sf::FloatRect CHAR_POTION(380.f, 458.f, 182.f, 36.f);
const sf::FloatRect CHAR_STASH(380.f, 418.f, 182.f, 30.f);   // bag tab: send items to the bar stash
sf::FloatRect equipRect(int s) { return {60.f, 100.f + s * 86.f, 300.f, 78.f}; }
sf::FloatRect bagRect(int i) { return {380.f + (i % 2) * 190.f, 100.f + (i / 2) * 64.f, 182.f, 58.f}; }
sf::FloatRect perkViewRect(int t, int c) { return {60.f + c * 345.f, 218.f + t * 80.f, 335.f, 60.f}; }
sf::FloatRect perkCard(int c) { return {90.f + c * 320.f, 160.f, 300.f, 230.f}; }
sf::FloatRect nodeCard(int i, int n) {
    const float w = 200.f, gap = 30.f, x0 = 400.f - (n * w + (n - 1) * gap) / 2.f;
    return {x0 + i * (w + gap), 250.f, w, 160.f};
}
sf::FloatRect shopGood(int i) { return {60.f, 92.f + i * 48.f, 340.f, 44.f}; }
sf::FloatRect shopBag(int i) { return {420.f, 92.f + i * 44.f, 320.f, 40.f}; }
const sf::FloatRect SHOP_LEAVE(580.f, 458.f, 160.f, 36.f);
sf::FloatRect mysteryButton(int i) { return {230.f, 225.f + i * 52.f, 340.f, 42.f}; }
const sf::FloatRect SMITH_BACK(320.f, 440.f, 160.f, 34.f);
sf::FloatRect smithCard(int i) { return {48.f + (i % 2) * 358.f, 74.f + (i / 2) * 47.f, 346.f, 44.f}; }   // 11 items end above the HUD
sf::FloatRect restCard(int i) { return {48.f + i * 238.f, 170.f, 226.f, 180.f}; }
const sf::FloatRect REST_LEAVE(320.f, 372.f, 160.f, 34.f);
sf::FloatRect altarCard(int i) { return {54.f + i * 234.f, 104.f, 224.f, 272.f}; }
sf::FloatRect altarChoiceRect(int i) { return {80.f + (i % 2) * 326.f, 108.f + (i / 2) * 64.f, 314.f, 57.f}; }
const sf::FloatRect ALTAR_LEAVE(280.f, 393.f, 240.f, 36.f);
const sf::FloatRect TREASURE_OPEN(300.f, 330.f, 200.f, 40.f);
const sf::FloatRect TREASURE_LEAVE(300.f, 400.f, 200.f, 36.f);
const sf::FloatRect END_BUTTON(290.f, 440.f, 220.f, 38.f);

constexpr int W_HOME_HEROES = 3000, W_HOME_KING = 3001, W_HOME_MEDALS = 3002, W_HOME_BACK = 3003,
              W_MEDAL_HERO = 3004, W_MEDAL_KING = 3005, W_MEDAL_PREV = 3006, W_MEDAL_NEXT = 3007, W_HERO_STORY = 3010;
constexpr int MEDALS_PER_PAGE = 6;
const sf::FloatRect MEDAL_PREV(24.f, 466.f, 170.f, 36.f), MEDAL_BACK(315.f, 466.f, 170.f, 36.f), MEDAL_NEXT(606.f, 466.f, 170.f, 36.f);
constexpr int REC_PER_PAGE = 6;
constexpr int BESTIARY_PAGES = (ENEMY_KINDS + REC_PER_PAGE - 1) / REC_PER_PAGE;   // 4
constexpr int BUILD_PAGES = (CLASS_COUNT + REC_PER_PAGE - 1) / REC_PER_PAGE;       // 2
constexpr int AWAKE_BUILD_PAGES = BUILD_PAGES;                                        // 2
constexpr int REC_PAGES = 1 + BESTIARY_PAGES + BUILD_PAGES + AWAKE_BUILD_PAGES;    // records, bestiary, builds, awakened builds
sf::FloatRect recCard(int k) { return {40.f + (k % 2) * 365.f, 74.f + (k / 2) * 124.f, 355.f, 116.f}; }
sf::FloatRect medalCard(int i) { return {40.f + (i % 2) * 365.f, 116.f + (i / 2) * 104.f, 355.f, 96.f}; }
sf::FloatRect hubButton(int i) { return {256.f, 155.f + 58.f * i, 288.f, 46.f}; }
sf::FloatRect heroModeButton(int i) { return {96.f + 130.f * i, 317.f, 122.f, 34.f}; }
sf::FloatRect subMenuButton(int i) { return {16.f + 129.f * i, 362.f, 124.f, 34.f}; }

// ---------- Widgets ----------
void Game::layoutWidgets() {
    widgets.clear();
    if (kingActive && state != State::Medals && state != State::Options) { kingWidgets(); return; }
    switch (state) {
        case State::Menu:
            if (frontMenu) {
                const int ids[] = {W_HOME_HEROES, W_HOME_KING, W_HOME_MEDALS, W_OPTIONS, W_QUIT};
                for (int i = 0; i < 5; ++i) addWidget(hubButton(i), ids[i]);
                break;
            }
            if (mode == MODE_DEMON_KING) {
                addWidget(MENU_SEL[1], W_HOME_BACK);
                addWidget({326.f, 409.f, 148.f, 34.f}, W_KING_DAILY);
                addWidget(menuButton(0), W_KING_NEW);
                addWidget(menuButton(1), W_OPTIONS);
                addWidget(menuButton(2), W_HOME_MEDALS);
                addWidget(menuButton(3), W_QUIT);
                break;
            }
            heroesWidgets();
            break;
        case State::Medals:
            addWidget({180.f, 64.f, 210.f, 38.f}, W_MEDAL_HERO);
            addWidget({410.f, 64.f, 210.f, 38.f}, W_MEDAL_KING);
            addWidget(MEDAL_PREV, W_MEDAL_PREV);
            addWidget(MEDAL_BACK, W_HOME_BACK);
            addWidget(MEDAL_NEXT, W_MEDAL_NEXT);
            break;
        case State::Options:
            for (int i = 0; i < 7; ++i) addWidget(optionRow(i), W_OPT_LANG + i);
            addWidget(OPT_BACK, W_OPT_BACK);
            break;
        case State::Records:
            addWidget(REC_PAGE, W_REC_PAGE);
            addWidget(REC_BACK, W_REC_BACK);
            break;
        case State::Paused:
            for (int i = 0; i < 4; ++i) addWidget(pauseButton(i), W_P_RESUME + i);
            break;
        case State::Character:
            for (int i = 0; i < 3; ++i) addWidget(charTabRect(i), W_TAB + i);
            if (charTab == 0) {
                for (int i = 0; i < ATTR_COUNT; ++i) {
                    addWidget(charMinus(i), W_MINUS + i);
                    addWidget(charPlus(i), W_PLUS + i);
                }
                addWidget(CHAR_RESET, W_CH_RESET);
                addWidget(CHAR_OK, W_CH_OK);
            } else if (charTab == 1) {
                for (int s = 0; s < SLOT_COUNT; ++s) addWidget(equipRect(s), W_EQUIP + s);
                for (int i = 0; i < static_cast<int>(hero.bag.size()); ++i) addWidget(bagRect(i), W_BAG + i);
                addWidget(CHAR_POTION, W_CH_POTION);
                if (profile.barUnlocked && !kingActive) addWidget(CHAR_STASH, W_CH_STASH);
                addWidget(CHAR_CLOSE, W_CH_OK);
            } else {
                for (int t = 0; t < PERK_TIERS; ++t)
                    for (int c = 0; c < 2; ++c) addWidget(perkViewRect(t, c), W_PERKVIEW + t * 2 + c);
                addWidget(CHAR_CLOSE, W_CH_OK);
            }
            break;
        case State::PerkChoice:
            for (int c = 0; c < 2; ++c) addWidget(perkCard(c), W_PERK + c);
            break;
        case State::Map:
            for (int i = 0; i < static_cast<int>(options.size()); ++i)
                addWidget(nodeCard(i, static_cast<int>(options.size())), W_NODE + i);
            break;
        case State::Shop:
            for (int i = 0; i < 4 + static_cast<int>(shopItems.size()); ++i) addWidget(shopGood(i), W_BUY + i);
            for (int i = 0; i < static_cast<int>(hero.bag.size()); ++i) addWidget(shopBag(i), W_SELL + i);
            addWidget(SHOP_LEAVE, W_SHOP_LEAVE);
            break;
        case State::Rest:
            addWidget(restCard(0), W_REST);
            addWidget(restCard(1), W_TRAIN);
            addWidget(restCard(2), W_SMITH_OPEN);
            addWidget(REST_LEAVE, W_REST_LEAVE);
            if (mercOffer() >= 0) addWidget(MERC_HIRE_BTN, W_MERC_HIRE);
            break;
        case State::Blacksmith:
            for (int row = 0, shown = 0; row < SLOT_COUNT + static_cast<int>(hero.bag.size()); ++row)
                if (smithItem(row)->valid()) addWidget(smithCard(shown++), W_SMITH + row);   // no gaps for empty slots
            addWidget(SMITH_BACK, W_SMITH_BACK);
            break;
        case State::Mystery:
            for (int i = 0; i < 3; ++i)
                if (MYSTERIES[mysteryEvent].choices[i]) addWidget(mysteryButton(i), W_EVENT + i);
            break;
        case State::MysteryResult:
            addWidget(mysteryButton(0), W_EVENT_CONTINUE);
            break;
        case State::Altar:
            for (int i = 0; i < ALTAR_OFFERS; ++i)
                if (altarOffers[i].bargain >= 0) addWidget(altarCard(i), W_ALTAR + i);
            addWidget(ALTAR_LEAVE, W_ALTAR_LEAVE);
            break;
        case State::AltarChoice:
            if (altarChoice == AltarChoice::CollectorItem) {
                for (int i = 0; i < static_cast<int>(hero.bag.size()); ++i)
                    if (hero.bag[i].rarity == R_EPIC) addWidget(altarChoiceRect(i), W_ALCHOICE + i);
            } else {
                for (int i = 0; i < SLOT_COUNT; ++i)
                    if (altarChoice != AltarChoice::Prize || (hero.altarPrizeSlots & (1 << i)))
                        addWidget(altarChoiceRect(i), W_ALCHOICE + i);
            }
            if (altarChoice != AltarChoice::Prize) addWidget(ALTAR_LEAVE, W_ALCHOICE_BACK);
            break;
        case State::Treasure:
            if (!treasureOpened) addWidget(TREASURE_OPEN, W_OPEN);
            addWidget(TREASURE_LEAVE, W_TREASURE_LEAVE);
            break;
        case State::Battle:
            if (!inBattle() || result != BattleResult::None) break;
            if (itemMenu) {
                for (int i = 0; i < CONS_COUNT; ++i) addWidget(BATTLE_RECTS[i], W_ITEM + i);
                addWidget(BATTLE_RECTS[3], W_ITEM_BACK);
            } else {
                for (int i = 0; i < BATTLE_BUTTONS; ++i) addWidget(BATTLE_RECTS[i], W_ACT + i);
            }
            if (battleIntro <= 0.f)
                for (int i = 0; i < foeCount(); ++i) {
                    if (!foes()[i].alive) continue;
                    const sf::Vector2f c = foeBase(i);
                    const float s = foeScale(i);
                    addWidget({c.x - 16.f * s, c.y - 20.f * s, 32.f * s, 40.f * s}, W_FOE + i);
                }
            break;
        case State::GameOver:
        case State::Victory:
            if (endScreenTime > 1.f) addWidget(END_BUTTON, W_END);
            break;
        default:
            break;
    }
    // keep the focus on a widget that still exists
    if (focusId >= 0 && std::none_of(widgets.begin(), widgets.end(), [&](const Widget& w) { return w.id == focusId; }))
        focusId = keyboardNav && !widgets.empty() ? widgets.front().id : -1;
}

const Widget* Game::widgetAt(sf::Vector2f p) const {
    for (auto it = widgets.rbegin(); it != widgets.rend(); ++it)
        if (it->r.contains(p)) return &*it;
    return nullptr;
}

// Moves the focus to the nearest widget in a direction (keyboard arrows, d-pad, stick).
void Game::onNav(int dx, int dy) {
    if (kingActive && kingNav(dx, dy)) return;
    keyboardNav = true;
    if (state == State::Options && dx != 0 && focusId >= W_OPT_LANG && focusId <= W_OPT_TIPS) {
        adjust(focusId, dx);
        return;
    }
    if (widgets.empty()) return;
    const Widget* cur = nullptr;
    for (const Widget& w : widgets) if (w.id == focusId) cur = &w;
    if (!cur) {
        focusId = widgets.front().id;
        audio.play(Sfx::Click, 40.f, 0.f);
        return;
    }
    const sf::Vector2f c(cur->r.left + cur->r.width / 2.f, cur->r.top + cur->r.height / 2.f);
    float best = 1e9f;
    int bestId = -1;
    for (const Widget& w : widgets) {
        if (w.id == cur->id) continue;
        const sf::Vector2f d = sf::Vector2f(w.r.left + w.r.width / 2.f, w.r.top + w.r.height / 2.f) - c;
        const float along = d.x * dx + d.y * dy;
        if (along <= 2.f) continue;
        const float across = std::fabs(dx != 0 ? d.y : d.x);
        const float score = along + across * 2.5f;
        if (score < best) { best = score; bestId = w.id; }
    }
    if (bestId >= 0) {
        focusId = bestId;
        audio.play(Sfx::Click, 40.f, 0.f);
    }
}

void Game::onConfirm() {
    if (focusId >= 0) { activate(focusId); return; }
    keyboardNav = true;
    if (!widgets.empty()) {
        focusId = widgets.front().id;
        audio.play(Sfx::Click, 40.f, 0.f);
    }
}

void Game::pause() {
    pausedFrom = state;
    state = State::Paused;
    focusId = -1;
    audio.play(Sfx::Click);
}

void Game::openOptions(State from) {
    optionsFrom = from;
    state = State::Options;
    focusId = -1;
    audio.play(Sfx::Click);
}

bool Game::classUnlocked(int cls) const {
    if (cls < 0 || cls >= CLASS_COUNT) return false;
    // The last three also open after a Story win on Hard, Curse 5 (Escalation itself needs Curse 10).
    if (cls >= HARD_CLASS_END && profile.curseCleared >= LATE_CLASS_CURSE) return true;
    return profile.bestStoryWin >= classUnlockDifficulty(cls);
}

// In the Daily challenge only today's hero can be picked, even a locked one.
bool Game::skinUnlocked(int cls, int skin) const {
    if (skin <= 0) return true;
    if (cls < 0 || cls >= CLASS_COUNT || !Art::skinArtReady(cls)) return false;
    return (profile.classWins >> cls & 1u) != 0;
}

// Monster and boss skins: provisional unlock rule, one place to change it. Common monsters open after 25 kills,
// the Dragon, the Queen and every mini-boss or boss after 3.
int Game::monsterSkinNeed(EnemyKind k) const {
    return k == EnemyKind::Dragon || k == EnemyKind::Queen || miniBoss(k) ? 3 : 25;
}

unsigned Game::monsterSkinMask() const {
    unsigned mask = 0;
    for (int i = 0; i < ENEMY_KINDS; ++i)
        if ((profile.monSkin >> i & 1u) && Art::monsterSkinArt(static_cast<EnemyKind>(i)) && monsterSkinUnlocked(static_cast<EnemyKind>(i)))
            mask |= 1u << i;
    return mask;
}

// The hero whose costume should be loaded: the selected hero on the hero screen, the playing hero in a run.
// Awakened heroes keep their awakened art; Records, Medals and the Demon King mode show the classic look.
int Game::activeSkinClass() const {
    int cls = -1;
    if (state == State::Menu) {
        if (!frontMenu && mode != MODE_DEMON_KING && heroStep == HS_HERO) cls = menuClass;
        else if (!frontMenu && heroStep == HS_SKINS && skinsTab == 0) cls = skinsSel;
    } else if (state != State::Records && state != State::Medals && !kingActive && !hero.awakened) {
        cls = static_cast<int>(hero.cls);
    }
    if (cls < 0 || cls >= CLASS_COUNT) return -1;
    return profile.skin[cls] > 0 && skinUnlocked(cls, profile.skin[cls]) ? cls : -1;
}

bool Game::classPlayable(int cls) const {
    return daily() ? cls == dailyClass(today()) : classUnlocked(cls);
}

const char* classUnlockHint(int cls) {
    if (cls >= HARD_CLASS_END) return T("Win Story on Hard, Curse 5");
    return T(cls < NORMAL_CLASS_END ? "Win Story on Normal or higher" : "Win Story on Hard or higher");
}

void Game::startFromMenu(int cls) {
    if (mode == MODE_DEMON_KING) { openKing(); return; }
    if (!classPlayable(cls)) {
        focusId = W_CLASS + (daily() ? dailyClass(today()) : cls);
        audio.play(Sfx::Error);
        return;
    }
    profile.difficulty = difficulty;
    profile.mode = mode;
    profile.relic = relic;
    profile.curse = curse;
    if (daily()) {                          // fixed rules so everyone plays the same run
        dailyDay = today();
        if (profile.dailyDay != dailyDay) { profile.dailyDay = dailyDay; profile.dailyBest = 0; profile.dailyTries = 0; }
        ++profile.dailyTries;
        difficulty = 1;
        relic = 0;
        curse = 0;
    }
    saveProfile();
    newRun(static_cast<ClassType>(cls));
    if (mode != 2) {   // not in the Daily challenge
        takeStashPick();
        if (profile.drink) {   // the drink bought at the bar: a spare potion, paid from the starting purse
            hero.gold = std::max(0, hero.gold - BAR_DRINK_GOLD);
            ++hero.cons[C_POTION];
            profile.drink = false;
            saveProfile();
        }
    } else stashPick = -1;
}

void Game::returnToMenu() {
    const bool keep = state != State::Victory && state != State::GameOver;
    state = State::Menu;
    focusId = -1;
    heroStep = HS_HUB;
    clearEffects();
    ambient.clear();
    toasts.clear();
    if (keep) saveRun();                     // keep the exact spot
    battleMob = -1;
    relic = profile.relic;
    if (daily()) {                          // the Daily used fixed rules; bring back the player's own picks
        difficulty = profile.difficulty;
        curse = std::clamp(profile.curse, 0, profile.curseUnlocked);
    }
    audio.playTrack(Track::Menu);
}

// Left / right on an options row.
void Game::adjust(int id, int d) {
    switch (id) {
        case W_OPT_LANG:    settings.lang = (settings.lang + d + LANG_COUNT) % LANG_COUNT; break;
        case W_OPT_MUSIC:   settings.music = std::clamp(settings.music + d * 10, 0, 100); break;
        case W_OPT_SFX:     settings.sfx = std::clamp(settings.sfx + d * 10, 0, 100); break;
        case W_OPT_SPEED:   settings.speed = std::clamp(settings.speed + d, 0, 2); break;
        case W_OPT_SHAKE:   settings.shake = !settings.shake; break;
        case W_OPT_TIPS:    settings.contextTips = !settings.contextTips; break;
        case W_OPT_DISPLAY: createWindow(!settings.fullscreen); break;
        default: return;
    }
    muted = false;
    applySettings();
    saveSettings();
    audio.play(Sfx::Click);
}

void Game::activate(int id) {
    if (state == State::Medals) {
        const int count = demonMedals ? static_cast<int>(std::size(KING_MEDALS)) : ACH_COUNT;
        const int pages = (count + MEDALS_PER_PAGE - 1) / MEDALS_PER_PAGE;
        if (id == W_MEDAL_HERO || id == W_MEDAL_KING) { demonMedals = id == W_MEDAL_KING; medalPage = 0; }
        else if (id == W_MEDAL_PREV) { medalPage = (medalPage + pages - 1) % pages; audio.play(Sfx::Click); }
        else if (id == W_MEDAL_NEXT) { medalPage = (medalPage + 1) % pages; audio.play(Sfx::Click); }
        else if (id == W_HOME_BACK) { state = medalsFromKing ? State::KingDungeon : State::Menu; focusId = -1; }
        return;
    }
    if (state == State::Menu) {
        if (id == W_HOME_HEROES || id == W_HOME_KING) {
            frontMenu = false;
            mode = id == W_HOME_KING ? MODE_DEMON_KING : adventureMode;
            heroStep = HS_HUB;
            focusId = -1;
            return;
        }
        if (!frontMenu && mode != MODE_DEMON_KING && heroesActivate(id)) return;
        if (id == W_HOME_MEDALS) { openMedals(!frontMenu && mode == MODE_DEMON_KING); return; }
        if (id == W_HOME_BACK) { frontMenu = true; focusId = -1; return; }
        if (id >= W_HERO_STORY && id < W_HERO_STORY + 3) { mode = adventureMode = id - W_HERO_STORY; return; }
    }
    if (kingActive && state != State::Options) { kingActivate(id); return; }
    if (state == State::Menu && mode == MODE_DEMON_KING && id == W_KING_DAILY) { openKingDaily(); return; }
    if (state == State::Menu && mode == MODE_DEMON_KING && id == W_KING_NEW) { openKing(); return; }
    if (id >= W_ALTAR && id < W_ALTAR + ALTAR_OFFERS) { acceptAltarBargain(altarOffers[id - W_ALTAR].bargain); return; }
    if (id >= W_SMITH && id < W_SMITH + SLOT_COUNT + BAG_SIZE) { smithUpgrade(id - W_SMITH); return; }
    if (id >= W_EVENT && id < W_EVENT + 3) { chooseMystery(id - W_EVENT); return; }
    if (id >= W_ALCHOICE && id < W_ALCHOICE + BAG_SIZE) { chooseAltarOption(id - W_ALCHOICE); return; }
    if (id >= W_CLASS && id < W_CLASS + CLASS_COUNT) { startFromMenu(id - W_CLASS); return; }
    if (id >= W_MINUS && id < W_MINUS + ATTR_COUNT) { addPoint(id - W_MINUS, -1); return; }
    if (id >= W_PLUS && id < W_PLUS + ATTR_COUNT) { addPoint(id - W_PLUS, 1); return; }
    if (id >= W_TAB && id < W_TAB + 3) { charTab = id - W_TAB; audio.play(Sfx::Click); return; }
    if (id >= W_EQUIP && id < W_EQUIP + SLOT_COUNT) { audio.play(Sfx::Click, 40.f); return; }
    if (id >= W_BAG && id < W_BAG + BAG_SIZE) { if (stashSend) stashSendItem(id - W_BAG); else equipFromBag(id - W_BAG); return; }
    if (id >= W_PERKVIEW && id < W_PERKVIEW + 6) return;
    if (id >= W_PERK && id < W_PERK + 2) { choosePerk(id - W_PERK); return; }
    if (id >= W_NODE && id < W_NODE + 4) { chooseNode(id - W_NODE); return; }
    if (id >= W_BUY && id < W_BUY + 8) { shopBuy(id - W_BUY); return; }
    if (id >= W_SELL && id < W_SELL + BAG_SIZE) { shopSell(id - W_SELL); return; }
    if (id >= W_ACT && id < W_ACT + BATTLE_BUTTONS) { battleAction(id - W_ACT + 1); return; }
    if (id >= W_FOE && id < W_FOE + 3) {
        if (targetIdx != id - W_FOE) { targetIdx = id - W_FOE; audio.play(Sfx::Click, 50.f); }
        else battleAction(1);           // clicking the current target attacks it
        return;
    }
    if (id >= W_ITEM && id < W_ITEM + CONS_COUNT) { battleAction(id - W_ITEM + 1); return; }
    if (id >= W_OPT_LANG && id <= W_OPT_TIPS) { adjust(id, 1); return; }
    switch (id) {
        case W_DIFF:    // Hard steps through each unlocked curse level before moving on
            if (daily()) { audio.play(Sfx::Error); break; }
            if (difficulty == CURSE_DIFFICULTY && curse < profile.curseUnlocked) ++curse;
            else { if (difficulty == CURSE_DIFFICULTY) curse = 0; difficulty = (difficulty + 1) % DIFFICULTY_COUNT; }
            audio.play(Sfx::Click); break;
        case W_MODE:    mode = (mode + 1) % MODE_COUNT; audio.play(Sfx::Click); break;
        case W_RELIC:
            if (daily()) { audio.play(Sfx::Error); break; }
            for (int k = 1; k <= RELIC_COUNT; ++k) {
                const int r = (relic + k) % RELIC_COUNT;
                if (RELICS[r].ach < 0 || (profile.ach >> RELICS[r].ach & 1u)) { relic = r; break; }
            }
            audio.play(Sfx::Click);
            break;
        case W_CONTINUE:
            if (loadRun()) audio.play(Sfx::Door, 60.f);
            else audio.play(Sfx::Error);
            break;
        case W_OPTIONS:   openOptions(State::Menu); break;
        case W_RECORDS:   state = State::Records; focusId = -1; audio.play(Sfx::Click); break;
        case W_QUIT:      window.close(); break;
        case W_OPT_BACK:  state = optionsFrom; focusId = -1; audio.play(Sfx::Click); break;
        case W_REC_BACK:  state = State::Menu; recPage = 0; focusId = -1; audio.play(Sfx::Click); break;
        case W_REC_PAGE:  recPage = (recPage + 1) % REC_PAGES; audio.play(Sfx::Click); break;
        case W_P_RESUME:  state = pausedFrom; focusId = -1; audio.play(Sfx::Click); break;
        case W_P_OPTIONS: openOptions(State::Paused); break;
        case W_P_MENU:    audio.play(Sfx::Click); returnToMenu(); break;
        case W_P_EXIT:    saveRun(); window.close(); break;
        case W_CH_OK:     closeCharacter(true); break;
        case W_CH_RESET:  for (int& q : pending) q = 0; audio.play(Sfx::Click); break;
        case W_CH_POTION: usePotionExploring(); break;
        case W_CH_STASH:  stashSend = !stashSend; audio.play(Sfx::Click); break;
        case W_SHOP_LEAVE: state = State::Exploring; audio.play(Sfx::Click); break;
        case W_SMITH_OPEN: state = State::Blacksmith; focusId = -1; break;
        case W_SMITH_BACK: state = State::Rest; focusId = -1; break;
        case W_EVENT_CONTINUE:
            if (state == State::MysteryResult && mysteryFight >= 0 && !mobs.empty() && mobs.front().alive())
                startBattle(0);
            else state = State::Exploring;
            focusId = -1;
            break;
        case W_REST:      restChoice(false); break;
        case W_TRAIN:     restChoice(true); break;
        case W_MERC_HIRE: hireMerc(); break;
        case W_REST_LEAVE: case W_ALTAR_LEAVE: state = State::Exploring; focusId = -1; audio.play(Sfx::Click); break;
        case W_ALCHOICE_BACK:
            if (state == State::AltarChoice && altarChoice != AltarChoice::Prize) {
                if (altarChoice == AltarChoice::CollectorSlot) altarChoice = AltarChoice::CollectorItem;
                else { altarChoice = AltarChoice::None; state = State::Altar; }
                focusId = -1;
            }
            break;
        case W_OPEN:      openTreasure(); break;
        case W_TREASURE_LEAVE: state = State::Exploring; audio.play(Sfx::Click); break;
        case W_ITEM_BACK: itemMenu = false; focusId = -1; audio.play(Sfx::Click); break;
        case W_END:       returnToMenu(); break;
        default: break;
    }
}

// Escape / controller B.
void Game::onBack() {
    if (state == State::Medals) { activate(W_HOME_BACK); return; }
    if (state == State::Menu && !frontMenu) {
        if (mode != MODE_DEMON_KING) heroesBack();
        else activate(W_HOME_BACK);
        return;
    }
    if (kingActive && state != State::Options) { kingActivate(W_KING_BACK); return; }
    switch (state) {
        case State::Menu: break;
        case State::Options: activate(W_OPT_BACK); break;
        case State::Records: activate(W_REC_BACK); break;
        case State::Paused: activate(W_P_RESUME); break;
        case State::Character: closeCharacter(false); break;
        case State::Shop: case State::Rest: case State::Treasure: case State::Altar:
            state = State::Exploring;
            audio.play(Sfx::Click);
            break;
        case State::Blacksmith: activate(W_SMITH_BACK); break;
        case State::Mystery: case State::MysteryResult: activate(W_EVENT_CONTINUE); break;
        case State::AltarChoice: activate(W_ALCHOICE_BACK); break;
        case State::Battle:
            if (itemMenu) activate(W_ITEM_BACK);
            else pause();
            break;
        case State::Exploring: pause(); break;
        case State::GameOver: case State::Victory:
            if (endScreenTime > 1.f) returnToMenu();
            break;
        default: break;
    }
}

void Game::onKey(sf::Keyboard::Key k) {
    using K = sf::Keyboard;
    if (k == K::F11 || (k == K::Enter && (K::isKeyPressed(K::LAlt) || K::isKeyPressed(K::RAlt)))) {
        createWindow(!settings.fullscreen);
        saveSettings();
        return;
    }
    if (k == K::M) {
        muted = !muted;
        applySettings();
        if (muted) audio.stopAllSfx();
        return;
    }
    const int digit = digitOf(k);
    const bool exploring = state == State::Exploring;
    if (!exploring) {
        if (k == K::Left || (k == K::A && state != State::Battle)) { onNav(-1, 0); return; }
        if (k == K::Right || (k == K::D && state != State::Battle)) { onNav(1, 0); return; }
        if (k == K::Up || (k == K::W && state != State::Battle)) { onNav(0, -1); return; }
        if (k == K::Down || (k == K::S && state != State::Battle)) { onNav(0, 1); return; }
        if (k == K::Enter || k == K::Space) { onConfirm(); return; }
    }
    if (k == K::Escape) { onBack(); return; }
    switch (state) {
        case State::Menu:
            if (!frontMenu && mode != MODE_DEMON_KING && heroStep == HS_HERO && digit >= 1 && digit <= CLASS_COUNT)
                startFromMenu(digit - 1);
            break;
        case State::Battle:
            if (kingActive) {
                if (kingChoosingHeal && digit >= 1 && digit <= 3) activate(W_KING_TARGET + digit - 1);
                else if (digit == 1) activate(W_KING_ATTACK);
                else if (digit == 2) activate(W_KING_SPECIAL);
                break;
            }
            if (k == K::Tab || k == K::E) cycleTarget(1);
            else if (k == K::Q) cycleTarget(-1);
            else if (digit >= 1 && digit <= 6) battleAction(digit);
            break;
        case State::Exploring:
            if (k == K::P) pause();
            else if (k == K::H) usePotionExploring();
            else if (k == K::C || k == K::I) openCharacter(false);
            break;
        case State::Character:
            if (k == K::Tab) { charTab = (charTab + 1) % 3; audio.play(Sfx::Click); }
            else if (charTab == 0 && digit >= 1 && digit <= ATTR_COUNT) addPoint(digit - 1, 1);
            else if (charTab == 0 && k == K::BackSpace) activate(W_CH_RESET);
            else if (charTab == 1 && (k == K::Delete || k == K::X) && focusId >= W_BAG && focusId < W_BAG + BAG_SIZE)
                discardBag(focusId - W_BAG);
            else if (k == K::H) usePotionExploring();
            else if (k == K::C || k == K::I) closeCharacter(true);
            break;
        case State::PerkChoice:
            if (digit == 1 || digit == 2) choosePerk(digit - 1);
            break;
        case State::Map:
            if (digit >= 1 && digit <= static_cast<int>(options.size())) chooseNode(digit - 1);
            break;
        case State::Altar:
            if (digit >= 1 && digit <= ALTAR_OFFERS) acceptAltarBargain(altarOffers[digit - 1].bargain);
            break;
        case State::AltarChoice:
            if (digit >= 1) chooseAltarOption(digit - 1);
            break;
        case State::Rest:
            if (digit == 1) restChoice(false);
            else if (digit == 2) restChoice(true);
            else if (digit == 3) activate(W_SMITH_OPEN);
            break;
        case State::Paused:
            if (k == K::P) activate(W_P_RESUME);
            break;
        default:
            break;
    }
}

void Game::handleEvent(const sf::Event& ev) {
    switch (ev.type) {
        case sf::Event::LostFocus:
            window.setFramerateLimit(30);
            if (pacing == Pacing::Probe) {
                pacingFrames = 0;
                pacingTime = 0.f;
            }
            break;
        case sf::Event::GainedFocus:
            window.setFramerateLimit(pacing == Pacing::Limited ? 60 : 0);
            break;
        case sf::Event::Closed:
            if (state != State::Menu && state != State::Victory && state != State::GameOver) saveRun();
            window.close();
            break;
        case sf::Event::KeyPressed:
            onKey(ev.key.code);
            break;
        case sf::Event::MouseMoved: {
            const sf::Vector2i m(ev.mouseMove.x, ev.mouseMove.y);
            if (std::abs(m.x - lastMouse.x) + std::abs(m.y - lastMouse.y) > 2) {
                lastMouse = m;
                keyboardNav = false;
                const Widget* w = widgetAt(window.mapPixelToCoords(m, gameView));
                focusId = w ? w->id : -1;
            }
            break;
        }
        case sf::Event::MouseButtonPressed: {
            const sf::Vector2f p = window.mapPixelToCoords({ev.mouseButton.x, ev.mouseButton.y}, gameView);
            const Widget* w = widgetAt(p);
            if (ev.mouseButton.button == sf::Mouse::Right) {
                if (state == State::Character && w && w->id >= W_BAG && w->id < W_BAG + BAG_SIZE) discardBag(w->id - W_BAG);
                break;
            }
            if (ev.mouseButton.button != sf::Mouse::Left) break;
            if (w) {
                const int id = w->id;
                if (state == State::Options && id >= W_OPT_LANG && id <= W_OPT_TIPS) {
                    keyboardNav = false;
                    focusId = id;
                    const int row = id - W_OPT_LANG;
                    if (optionArrow(row, -1).contains(p)) adjust(id, -1);
                    else if (optionArrow(row, 1).contains(p)) adjust(id, 1);
                } else {
                    activate(id);
                }
            } else if (state == State::Exploring && p.y < STAGE_H) {
                target = p;
                hasTarget = true;
            } else if (state == State::GameOver || state == State::Victory) {
                if (endScreenTime > 1.f) returnToMenu();
            }
            break;
        }
        case sf::Event::JoystickButtonPressed: {
            const unsigned b = ev.joystickButton.button;    // Xbox layout: 0 A, 1 B, 2 X, 3 Y, 4 LB, 5 RB, 6 Back, 7 Start
            keyboardNav = true;
            if (b == 0) {
                if (state != State::Exploring) onConfirm();
            } else if (b == 1) {
                onBack();
            } else if (b == 2) {
                if (state == State::Exploring) usePotionExploring();
                else if (state == State::Battle && !itemMenu) battleAction(4);
            } else if (b == 3) {
                if (state == State::Exploring) openCharacter(false);
                else if (state == State::Battle && !itemMenu) battleAction(5);
                else if (state == State::Character) closeCharacter(true);
            } else if (b == 4 || b == 5) {
                const int d = b == 4 ? -1 : 1;
                if (state == State::Battle) cycleTarget(d);
                else if (state == State::Character) { charTab = (charTab + d + 3) % 3; audio.play(Sfx::Click); }
            } else if (b == 6) {
                if (state == State::Exploring) openCharacter(false);
                else if (state == State::Character) closeCharacter(true);
            } else if (b == 7) {
                if (kingActive) onBack();
                else if (state == State::Exploring || state == State::Battle) pause();
                else onBack();
            }
            break;
        }
        case sf::Event::Resized:
            updateView();
            break;
        default:
            break;
    }
}

// Reads the left stick and d-pad: movement while exploring, menu navigation elsewhere.
void Game::pollJoystick(float dt) {
    joyDir = {0.f, 0.f};
    if (!window.hasFocus() || !sf::Joystick::isConnected(0)) return;
    using J = sf::Joystick;
    float x = J::getAxisPosition(0, J::X) / 100.f, y = J::getAxisPosition(0, J::Y) / 100.f;
    if (std::fabs(x) < 0.25f) x = 0.f;
    if (std::fabs(y) < 0.25f) y = 0.f;
    if (J::hasAxis(0, J::PovX)) {
        const float px = J::getAxisPosition(0, J::PovX) / 100.f, py = J::getAxisPosition(0, J::PovY) / 100.f;
        if (std::fabs(px) > 0.5f) x = px;
#ifdef _WIN32
        if (std::fabs(py) > 0.5f) y = -py;    // on Windows the d-pad's up is positive
#else
        if (std::fabs(py) > 0.5f) y = py;
#endif
    }
    if (state == State::Exploring) {
        joyDir = {x, y};
        navDirX = navDirY = 0;
        return;
    }
    const int dx = x > 0.5f ? 1 : x < -0.5f ? -1 : 0;
    const int dy = dx != 0 ? 0 : (y > 0.5f ? 1 : y < -0.5f ? -1 : 0);
    if (dx == 0 && dy == 0) { navDirX = navDirY = 0; return; }
    if (dx != navDirX || dy != navDirY) {
        navDirX = dx;
        navDirY = dy;
        navHold = 0.4f;
        onNav(dx, dy);
    } else {
        navHold -= dt;
        if (navHold <= 0.f) { navHold = 0.13f; onNav(dx, dy); }
    }
}

// ---------- Drawing: shared ----------
// All particles of one kind go into a single vertex array and one draw call.
void Game::drawParticles(const std::vector<Particle>& ps, bool glowPass) {
    particleBatch.clear();
    haloBatch.clear();
    for (const Particle& p : ps) {
        if (p.glow != glowPass) continue;
        const float f = clamp01(p.life / p.maxLife);
        const float a = std::min(1.f, f * 2.f) * (std::min(1.f, (p.maxLife - p.life) * 4.f) * 0.5f + 0.5f);
        sf::Color c = p.col;
        c.a = u8(c.a * a);
        const float r = p.size * (0.4f + 0.6f * f);
        pushDot(particleBatch, p.pos, r, c);
        if (glowPass) pushDot(haloBatch, p.pos, r * 3.f, alpha(c, a * 0.45f));
    }
    RS rs(glowPass ? sf::BlendAdd : sf::BlendAlpha);
    rs.texture = g_hardDot;
    window.draw(particleBatch, rs);
    if (glowPass) {
        rs.texture = g_softDot;
        window.draw(haloBatch, rs);
    }
}

void Game::drawTexts() {
    for (const FloatText& f : texts) {
        if (f.delay > 0.f) continue;
        const float maxLife = f.big ? 1.3f : 1.1f;
        const float age = maxLife - f.life;
        const float a = clamp01(f.life * 2.5f);
        // pop: grows quickly, overshoots, settles
        const float pop = age < 0.12f ? 0.4f + age / 0.12f * (f.big ? 1.1f : 0.8f) : 1.f + std::max(0.f, 0.25f - (age - 0.12f)) * (f.big ? 1.2f : 0.6f);
        sf::Text t = makeText(f.text, f.size);
        const sf::FloatRect b = t.getLocalBounds();
        t.setOrigin(b.left + b.width / 2.f, b.top + b.height / 2.f);
        t.setPosition(f.pos + (f.big && age < 0.3f ? sf::Vector2f(randFloat(-2.f, 2.f), randFloat(-2.f, 2.f)) : sf::Vector2f()));
        t.setScale(pop / g_textScale, pop / g_textScale);
        t.setFillColor(alpha(f.col, a));
        t.setOutlineColor(sf::Color(0, 0, 0, u8(255 * a)));
        t.setOutlineThickness((f.big ? 3.f : 2.f) * g_textScale);
        window.draw(t);
    }
}

// Weapon slashes, claw marks, shock rings, light beams and other short effects.
void Game::drawFx() {
    for (const Fx& f : fxs) {
        if (f.delay > 0.f) continue;
        const float p = clamp01(f.t / f.dur);
        const float a = 1.f - p;
        RS rs(sf::BlendAdd);
        rs.transform.translate(f.pos).rotate(f.rot).scale(f.size, f.size);
        switch (f.kind) {
            case FxKind::Slash: case FxKind::Cross: {
                // a crescent that sweeps across, thick in the middle
                for (int pass = 0; pass < (f.kind == FxKind::Cross ? 2 : 1); ++pass) {
                    RS r2 = rs;
                    if (f.kind == FxKind::Cross) r2.transform.rotate(pass ? 45.f : -45.f);
                    const int N = 14;
                    const float sweep = std::min(1.f, p * 3.f);
                    sf::VertexArray va(sf::TriangleStrip);
                    for (int i = 0; i <= N; ++i) {
                        const float k = static_cast<float>(i) / N * sweep;
                        const float ang = (-60.f + 120.f * k) * PI / 180.f;
                        const float w = std::sin(k / std::max(0.01f, sweep) * PI) * 7.f * (1.f - p * 0.6f);
                        const sf::Vector2f dirv(std::cos(ang), std::sin(ang));
                        const sf::Color c = alpha(f.col, a * (0.3f + 0.7f * k / std::max(0.01f, sweep)));
                        va.append(sf::Vertex(dirv * (34.f - w), c));
                        va.append(sf::Vertex(dirv * (34.f + w), c));
                    }
                    window.draw(va, r2);
                }
                break;
            }
            case FxKind::Thrust: {
                const float tip = -24.f + 36.f * std::min(1.f, p * 3.f);
                const sf::Vertex streak[] = {
                    {{tip - 34.f, 0.f}, alpha(f.col, 0.f)},
                    {{tip - 8.f, -3.f}, alpha(f.col, a)},
                    {{tip, 0.f}, alpha(sf::Color::White, a)},
                    {{tip - 8.f, 3.f}, alpha(f.col, a)},
                };
                window.draw(streak, std::size(streak), sf::TriangleFan, rs);
                break;
            }
            case FxKind::Claw:
                for (int k = -1; k <= 1; ++k) {
                    const float len = 30.f * std::min(1.f, p * 4.f);
                    window.draw(seg({k * 9.f - 10.f, -15.f}, {k * 9.f - 10.f + len * 0.6f, -15.f + len}, 3.f * a + 1.f, alpha(f.col, a)), rs);
                }
                break;
            case FxKind::Bite: {
                const float close = std::min(1.f, p * 3.f);
                for (int s = -1; s <= 1; s += 2)
                    for (int k = 0; k < 4; ++k) {
                        const float x = -15.f + k * 10.f;
                        const float y = s * (22.f - close * 16.f);
                        window.draw(poly({{x - 4.f, y}, {x + 4.f, y}, {x, y - s * 9.f}}, alpha(f.col, a)), rs);
                    }
                break;
            }
            case FxKind::Ring: {
                const float r = 10.f + p * 60.f;
                sf::CircleShape c(r, 40);
                c.setOrigin(r, r);
                c.setScale(1.f, 0.45f);
                c.setFillColor(NONE);
                c.setOutlineThickness(4.f * a + 1.f);
                c.setOutlineColor(alpha(f.col, a));
                window.draw(c, rs);
                break;
            }
            case FxKind::Impact:
                for (int k = 0; k < 8; ++k) {
                    const float ang = k * PI / 4.f + 0.2f;
                    const float r0 = 8.f + p * 20.f, r1 = r0 + 18.f * a;
                    window.draw(seg({std::cos(ang) * r0, std::sin(ang) * r0}, {std::cos(ang) * r1, std::sin(ang) * r1}, 3.f, alpha(f.col, a)), rs);
                }
                window.draw(circ(14.f * a + 2.f, alpha(sf::Color::White, a * 0.8f), {0.f, 0.f}), rs);
                break;
            case FxKind::Beam: {
                const float w = 26.f * std::sin(p * PI);
                gradientRect(window, {f.pos.x - w / 2.f * f.size, 0.f, w * f.size, f.pos.y}, alpha(f.col, 0.f), alpha(f.col, 0.75f * a));
                window.draw(circ(30.f * f.size, alpha(f.col, 0.4f * a), f.pos, NONE, 0.f, {1.f, 0.35f}), sf::BlendAdd);
                if (randInt(0, 2) == 0)
                    particles.push_back(Particle{f.pos + sf::Vector2f(randFloat(-15.f, 15.f) * f.size, randFloat(-60.f, 0.f)),
                                                 {0.f, -80.f}, 0.6f, 0.6f, 2.5f, 0.f, 1.f, f.col, true});
                break;
            }
            case FxKind::Shards:
                for (int k = -3; k <= 3; ++k) {
                    const float h = (26.f - std::abs(k) * 5.f) * std::min(1.f, p * 4.f);
                    window.draw(poly({{k * 9.f - 5.f, 0.f}, {k * 9.f + 5.f, 0.f}, {k * 9.f + 1.f, -h}}, alpha(f.col, a)), rs);
                }
                break;
            case FxKind::Rune: {
                RS r2 = rs;
                r2.transform.scale(1.f, 0.35f).rotate(time * 120.f);
                const float r = 40.f * std::min(1.f, p * 3.f);
                sf::CircleShape c(r, 6);
                c.setOrigin(r, r);
                c.setFillColor(NONE);
                c.setOutlineThickness(2.f);
                c.setOutlineColor(alpha(f.col, a));
                window.draw(c, r2);
                r2.transform.rotate(30.f);
                window.draw(c, r2);
                window.draw(circ(r * 1.15f, NONE, {0.f, 0.f}, alpha(f.col, a * 0.7f), 1.5f), r2);
                break;
            }
            case FxKind::Picture: {   // a painted attack effect: pops in, then fades
                const ArtPic* pic = g_art.posePic(f.pic, MP_FX);
                if (!pic) break;
                const sf::Vector2u ts = pic->tex.getSize();
                const float k = 1.f / static_cast<float>(std::max(ts.x, ts.y)) * (0.85f + 0.15f * std::min(1.f, p * 5.f));
                sf::Sprite sp(pic->tex);
                sp.setOrigin(pic->anchor);
                sp.setScale(f.mirror ? -k : k, k);
                sp.setColor(sf::Color(255, 255, 255, u8(255 * std::min(1.f, a * 1.6f) * g_alpha)));
                RS r2 = rs;
                r2.blendMode = sf::BlendAlpha;
                window.draw(sp, r2);
                break;
            }
            case FxKind::Bubble: {
                const float r = 70.f * (0.8f + 0.2f * std::min(1.f, p * 4.f));
                window.draw(circ(r, alpha(f.col, 0.18f * a), {0.f, 0.f}, alpha(f.col, 0.8f * a), 2.f, {0.75f, 1.f}), rs);
                if (const ArtPic* pic = g_art.fxPic(FXA_SHIELD)) {
                    sf::Sprite sp(pic->tex);
                    sp.setOrigin(pic->anchor);
                    sp.setScale(pic->upp * r * 1.6f, pic->upp * r * 2.1f);
                    sp.setColor(sf::Color(255, 255, 255, u8(150 * a)));
                    RS r2 = rs;
                    r2.blendMode = sf::BlendAdd;
                    window.draw(sp, r2);
                }
                break;
            }
        }
    }
}

// Painted projectiles. They point along their flight direction (the arc's tangent).
bool Game::drawProjectileArt(const Projectile& p, sf::Vector2f pos, sf::Vector2f d) {
    int pic = -1;
    float size = 34.f, spin = 0.f;
    switch (p.kind) {
        case ProjKind::Arrow:    pic = FXA_ARROW; size = 38.f; break;
        case ProjKind::Venom:    pic = FXA_VENOM; size = 42.f; break;
        case ProjKind::Fireball: pic = FXA_FIREBALL; size = 46.f; break;
        case ProjKind::Frost:    pic = FXA_ICE; size = 40.f; break;
        case ProjKind::Arcane:
        case ProjKind::DarkOrb:  pic = FXA_ORB; size = 32.f; spin = time * 360.f; break;
        case ProjKind::Dagger:   pic = FXA_DAGGER; size = 30.f; spin = time * 1500.f; break;
        default: break;
    }
    const ArtPic* a = pic >= 0 ? g_art.fxPic(pic) : nullptr;
    if (p.kind == ProjKind::Bomb) a = g_art.iconPic(ICON_BOMB), size = 24.f, spin = time * 400.f;
    if (!a) return false;
    // direction including the arc
    const float f = p.t / p.dur, arc = p.kind == ProjKind::Bomb ? 90.f : 30.f;
    const sf::Vector2f vel = (p.to - p.from) / p.dur + sf::Vector2f(0.f, -std::cos(f * PI) * PI * arc / p.dur);
    const float ang = spin != 0.f ? spin : std::atan2(vel.y, vel.x) * 180.f / PI;
    (void)d;
    const sf::Color glow = p.kind == ProjKind::Bomb ? NONE : alpha(projColor(p.kind), 0.3f);
    if (glow.a) window.draw(circ(size * 0.45f, glow, pos), sf::BlendAdd);
    drawIcon(window, *a, pos, size, sf::Color::White, ang);
    if (p.kind == ProjKind::Fireball || p.kind == ProjKind::Bomb || randInt(0, 2) == 0)
        particles.push_back(Particle{pos, {randFloat(-25, 25), randFloat(-25, 25)}, 0.3f, 0.3f, p.kind == ProjKind::Fireball ? 4.f : 2.5f,
                                     p.kind == ProjKind::Fireball ? -50.f : 0.f, 0.9f,
                                     p.kind == ProjKind::Bomb ? sf::Color(255, 200, 80) : projColor(p.kind), true});
    return true;
}

void Game::drawProjectiles() {
    for (const Projectile& p : projectiles) {
        if (p.delay > 0.f) continue;
        const float f = p.t / p.dur;
        const float arc = p.kind == ProjKind::Bomb ? 90.f : 30.f;
        const sf::Vector2f pos = p.from + (p.to - p.from) * f + sf::Vector2f(0.f, -std::sin(f * PI) * arc);
        const sf::Vector2f d = normalized(p.to - p.from);
        if (drawProjectileArt(p, pos, d)) continue;
        switch (p.kind) {
            case ProjKind::Venom:
                window.draw(circ(10.f, sf::Color(120, 255, 80, 70), pos), sf::BlendAdd);
                [[fallthrough]];
            case ProjKind::Arrow:
                window.draw(seg(pos - d * 26.f, pos, 3.f, sf::Color(210, 190, 150)));
                window.draw(poly({pos + d * 8.f, pos + sf::Vector2f(-d.y, d.x) * 4.f, pos - sf::Vector2f(-d.y, d.x) * 4.f},
                                 sf::Color(220, 220, 230)));
                break;
            case ProjKind::Dagger: {
                RS rs;
                rs.transform.translate(pos).rotate(time * 1500.f);
                window.draw(rect({18.f, 4.f}, sf::Color(220, 225, 235), {0.f, 0.f}, 0.f, sf::Color(90, 90, 100), 1.f), rs);
                break;
            }
            case ProjKind::Bomb:
                window.draw(circ(9.f, sf::Color(40, 40, 50), pos, sf::Color(20, 20, 25), 1.5f));
                window.draw(circ(4.f, sf::Color(255, 200, 80), pos + sf::Vector2f(5.f, -9.f)), sf::BlendAdd);
                particles.push_back(Particle{pos + sf::Vector2f(5.f, -9.f), {randFloat(-30, 30), randFloat(-40, 0)}, 0.3f, 0.3f, 2.f, 0.f, 0.9f,
                                             sf::Color(255, 200, 80), true});
                break;
            case ProjKind::Fireball:
                window.draw(circ(18.f, sf::Color(255, 120, 30, 90), pos), sf::BlendAdd);
                window.draw(circ(10.f, sf::Color(255, 180, 60), pos), sf::BlendAdd);
                window.draw(circ(5.f, sf::Color(255, 250, 200), pos), sf::BlendAdd);
                particles.push_back(Particle{pos, {randFloat(-30, 30), randFloat(-30, 30)}, 0.3f, 0.3f, 4.f, -50.f, 0.9f,
                                             sf::Color(255, 140, 40), true});
                break;
            case ProjKind::Frost:
                window.draw(circ(16.f, sf::Color(120, 200, 255, 80), pos), sf::BlendAdd);
                window.draw(poly({pos + d * 16.f, pos + sf::Vector2f(-d.y, d.x) * 5.f - d * 8.f,
                                  pos - sf::Vector2f(-d.y, d.x) * 5.f - d * 8.f}, sf::Color(210, 245, 255)));
                particles.push_back(Particle{pos, {randFloat(-20, 20), randFloat(-20, 20)}, 0.4f, 0.4f, 3.f, 0.f, 0.9f,
                                             sf::Color(170, 230, 255), true});
                break;
            default: {
                const sf::Color c = projColor(p.kind);
                window.draw(circ(20.f, alpha(c, 0.35f), pos), sf::BlendAdd);
                window.draw(circ(9.f, c, pos), sf::BlendAdd);
                window.draw(circ(4.f, sf::Color(255, 230, 255), pos), sf::BlendAdd);
                particles.push_back(Particle{pos, {randFloat(-30, 30), randFloat(-30, 30)}, 0.35f, 0.35f, 4.f, 0.f, 0.9f, c, true});
                break;
            }
        }
    }
}

void Game::drawShadow(sf::Vector2f c, float rx, float ry, float a) {
    window.draw(circ(rx, sf::Color(0, 0, 0, u8(255 * a)), c, NONE, 0.f, {1.f, ry / rx}));
}

float Game::torchFlicker(int i) const {
    return 0.85f + 0.1f * std::sin(time * 13.f + i * 1.7f) + 0.05f * std::sin(time * 23.f + i * 3.1f);
}

void Game::drawFlame(sf::Vector2f p, float f, float scale) {
    const sf::Vector2f c = p + sf::Vector2f(0.f, -4.f * scale);
    window.draw(circ(9.f * scale * f, sf::Color(255, 140, 40, 50), c), sf::BlendAdd);
    window.draw(circ(4.5f * scale, sf::Color(255, 120, 30), c, NONE, 0.f, {f, 1.5f * f}), sf::BlendAdd);
    window.draw(circ(2.5f * scale, sf::Color(255, 230, 120), c + sf::Vector2f(0, 1.5f * scale), NONE, 0.f, {f, 1.4f * f}), sf::BlendAdd);
}

// Builds the light map: ambient room colour plus additive light sources.
void Game::renderLights(bool battle) {
    const ThemeDef& r = themeDef();
    if (!lightingOk) {
        gradientRect(window, {0.f, 0.f, WIN_W * 1.f, STAGE_H}, sf::Color(0, 0, 0, 60), sf::Color(0, 0, 0, 90));
        return;
    }
    const int tick = static_cast<int>(time * 30.f);
    if (tick != lightTick || battle != lightWasBattle) {
        lightTick = tick;
        lightWasBattle = battle;
        rebuildLightMap(battle);
    }
    sf::Sprite s(lightTex.getTexture());
    s.setScale(static_cast<float>(LIGHT_SCALE), static_cast<float>(LIGHT_SCALE));
    window.draw(s, sf::BlendMultiply);
}

void Game::rebuildLightMap(bool battle) {
    const ThemeDef& r = themeDef();
    lightTex.clear(battle ? shade(r.ambient, -25) : r.ambient);
    for (int i = 0; i < static_cast<int>(torches.size()); ++i) {
        const float f = torchFlicker(i);
        addLight(lightTex, torches[i], 150.f * f, lerpColor(sf::Color::Black, r.torch, 0.8f * f));
    }
    for (const Light& l : staticLights) {
        const float f = 0.85f + 0.15f * std::sin(time * 2.f + l.pos.x);
        addLight(lightTex, l.pos, l.radius * f, l.col);
    }
    if (battle) {
        if (kingInParty() && partyScene) {
            for (int i = 0; i < king.party; ++i)
                if (!king.trails[i].result)
                    addLight(lightTex, i == partyActor ? heroStagePos() : partyPosition(i), 135.f, sf::Color(165, 155, 145));
        } else addLight(lightTex, heroStagePos(), 210.f, sf::Color(200, 190, 170));
        for (int i = 0; i < foeCount(); ++i)
            if (foes()[i].death < 1.f) addLight(lightTex, foePos(i), foeCount() > 1 ? 160.f : 230.f, sf::Color(200, 180, 170));
        for (const Projectile& p : projectiles) {
            if (p.delay > 0.f || p.kind == ProjKind::Arrow || p.kind == ProjKind::Dagger) continue;
            const sf::Vector2f pos = p.from + (p.to - p.from) * (p.t / p.dur);
            addLight(lightTex, pos, 120.f, projColor(p.kind) * sf::Color(200, 200, 200));
        }
    } else {
        addLight(lightTex, hero.pos, 170.f, sf::Color(150, 140, 120));
        if (roomClear())
            addLight(lightTex, {(MAP_W - 0.5f) * TILE, DOOR_Y * TILE + TILE / 2.f}, 120.f, sf::Color(60, 200, 90));
        for (const Prop& p : props) {
            if (p.kind == PROP_FIRE) addLight(lightTex, p.pos, 220.f * torchFlicker(9), sf::Color(220, 130, 50));
            else if (p.kind == PROP_ALTAR && !p.used) addLight(lightTex, p.pos, 120.f, sf::Color(132, 62, 175));
            else if (p.kind == PROP_MERCHANT) addLight(lightTex, p.pos + sf::Vector2f(13.f, 10.f), 110.f, sf::Color(170, 130, 60));
            else addLight(lightTex, p.pos, 70.f, sf::Color(120, 100, 40));
        }
        for (const Mob& m : mobs) {
            if (!m.alive()) continue;
            const Enemy& e = m.leader();
            if (e.cursed) addLight(lightTex, m.pos, 80.f, sf::Color(120, 50, 170));
            else if (e.elite >= 0) addLight(lightTex, m.pos, 70.f, sf::Color(130, 100, 30));
            switch (e.kind) {
                case EnemyKind::Queen:  addLight(lightTex, m.pos, 130.f, sf::Color(120, 40, 160)); break;
                case EnemyKind::Dragon: addLight(lightTex, m.pos, 140.f, sf::Color(140, 60, 20)); break;
                case EnemyKind::Demon:  addLight(lightTex, m.pos, 60.f, sf::Color(100, 30, 10)); break;
                case EnemyKind::Wraith: addLight(lightTex, m.pos, 60.f, sf::Color(40, 70, 110)); break;
                case EnemyKind::Shaman: addLight(lightTex, m.pos, 50.f, sf::Color(30, 90, 40)); break;
                default: break;
            }
        }
    }
    for (const Particle& p : particles)
        if (p.glow && p.size > 3.f) addLight(lightTex, p.pos, 30.f, alpha(p.col, 1.f) * sf::Color(120, 120, 120));
    flushLights(lightTex);
    lightTex.display();
}

sf::View Game::shakenView() const {
    sf::View v = gameView;
    if (shake > 0.f) v.move(randFloat(-shake, shake) * 0.6f, randFloat(-shake, shake) * 0.6f);
    if (zoom > 0.f) {   // a short punch-in towards the stage
        const float z = 1.f - 0.07f * std::sin(clamp01(zoom) * PI * 0.5f);
        v.zoom(z);
        v.move(0.f, -40.f * (1.f - z) * 10.f);
    }
    return v;
}

// Fills the parts of the screen outside the 800-wide room with more wall, fading to dark.
void Game::drawWallMargins(float brightness) {
    const sf::FloatRect v = viewRect;
    const sf::Color tintCol(u8(255 * brightness), u8(255 * brightness), u8(255 * brightness));
    auto wallArea = [&](sf::FloatRect a) {
        if (a.width <= 0.f || a.height <= 0.f) return;
        sf::RectangleShape r({a.width, a.height});
        r.setPosition(a.left, a.top);
        r.setTexture(&wallTex.getTexture());
        r.setTextureRect(sf::IntRect(static_cast<int>(std::floor(a.left * BG_SCALE)), static_cast<int>(std::floor(a.top * BG_SCALE)),
                                     static_cast<int>(a.width * BG_SCALE), static_cast<int>(a.height * BG_SCALE)));
        r.setFillColor(tintCol);
        window.draw(r);
    };
    const float pad = 60.f;   // overdraw so screen shake and zoom never show a gap
    const float left = v.left - pad, right = v.left + v.width + pad, top = v.top - pad;
    wallArea({left, top, -left, STAGE_H - top});
    wallArea({WIN_W * 1.f, top, right - WIN_W, STAGE_H - top});
    wallArea({0.f, top, WIN_W * 1.f, -top});
    if (v.left < 0.f) {
        hGradientRect(window, {left, top, -left, STAGE_H - top}, sf::Color(0, 0, 0, 200), sf::Color(0, 0, 0, 60));
        hGradientRect(window, {WIN_W * 1.f, top, right - WIN_W, STAGE_H - top}, sf::Color(0, 0, 0, 60), sf::Color(0, 0, 0, 200));
    }
    if (v.top < 0.f)
        gradientRect(window, {left, top, right - left, -top}, sf::Color(0, 0, 0, 200), sf::Color(0, 0, 0, 60));
}

// ---------- Drawing: exploration ----------
void Game::drawDoor() {
    const float x = (MAP_W - 1) * TILE, y = DOOR_Y * TILE;
    if (roomClear()) {
        window.draw(rect({TILE * 1.f, TILE * 1.f}, sf::Color(10, 12, 10), {x + TILE / 2.f, y + TILE / 2.f}));
        for (int k = 0; k < 3; ++k) {
            const float ph = std::fmod(time * 1.5f + k / 3.f, 1.f);
            const sf::Color c(90, 255, 130, u8(255 * (1.f - ph)));
            const float cx = x + 8.f + ph * 22.f;
            window.draw(seg({cx, y + 12.f}, {cx + 7.f, y + 20.f}, 3.f, c));
            window.draw(seg({cx + 7.f, y + 20.f}, {cx, y + 28.f}, 3.f, c));
        }
    } else {
        const sf::Color wood(110, 70, 40), dark(55, 35, 20), iron(70, 70, 80);
        window.draw(rect({TILE - 6.f, TILE * 1.f}, wood, {x + TILE / 2.f, y + TILE / 2.f}, 0.f, dark, 2.f));
        for (float px : {x + 12.f, x + 20.f, x + 28.f})
            window.draw(rect({1.f, TILE - 4.f}, dark, {px, y + TILE / 2.f}));
        for (float py : {y + 9.f, y + 31.f})
            window.draw(rect({TILE - 6.f, 4.f}, iron, {x + TILE / 2.f, py}, 0.f, sf::Color(30, 30, 35), 1.f));
        window.draw(circ(2.5f, sf::Color(200, 170, 60), {x + 9.f, y + TILE / 2.f}, sf::Color(90, 70, 20), 1.f));
    }
}

// Monsters, props and the hero, sorted so lower things overlap higher ones.
void Game::drawWorld() {
    struct Item3 { float y; int kind; int idx; };
    std::vector<Item3> order;
    for (int i = 0; i < static_cast<int>(mobs.size()); ++i) if (mobs[i].alive()) order.push_back({mobs[i].pos.y, 0, i});
    for (int i = 0; i < static_cast<int>(props.size()); ++i) order.push_back({props[i].pos.y, 1, i});
    order.push_back({hero.pos.y, 2, 0});
    std::sort(order.begin(), order.end(), [](const Item3& a, const Item3& b) { return a.y < b.y; });

    for (const Item3& o : order) {
        if (o.kind == 0) {
            const Mob& m = mobs[o.idx];
            const Enemy& lead = m.leader();
            const EnemyStats& st = statsOf(lead);
            const float scale = lead.kind == EnemyKind::Dragon ? 1.35f : st.boss ? 1.25f : 1.f;
            // the rest of the squad follows behind the leader, a bit smaller
            int shown = 0;
            for (const Enemy& f : m.squad) {
                if (!f.alive || &f == &lead) continue;
                const sf::Vector2f off(-m.facing * (14.f + shown * 6.f), shown ? 9.f : -9.f);
                RS rs;
                rs.transform.translate(m.pos + off).scale(m.facing * 0.72f, 0.72f);
                drawShadow(m.pos + off + sf::Vector2f(0, 11.f), 9.f, 3.f);
                drawEnemySprite(window, rs, f.kind, time + m.animOffset + 1.3f * (shown + 1), false,
                                m.walkPhase + 1.1f * (shown + 1), m.walkWeight, sf::Color::White, MP_NONE, f.awakened);
                ++shown;
            }
            drawShadow(m.pos + sf::Vector2f(0, 15.f * scale), 13.f * scale, 4.5f * scale);
            if (lead.elite >= 0) {
                const float p = 0.5f + 0.5f * std::sin(time * 5.f);
                const sf::Color glow = lead.cursed ? sf::Color(180, 80, 255) : sf::Color(255, 200, 60);
                window.draw(circ(20.f * scale + p * 3.f, alpha(glow, (40 + 40 * p) / 255.f), m.pos), sf::BlendAdd);
            }
            RS rs;
            rs.transform.translate(m.pos).scale(m.facing * scale, scale);
            drawEnemySprite(window, rs, lead.kind, time + m.animOffset, false, m.walkPhase, m.walkWeight, sf::Color::White, MP_NONE, lead.awakened);
            if (lead.hp < lead.maxHp)
                drawBar(window, m.pos.x - 16.f, m.pos.y - 28.f * scale, 32.f, 4.f,
                        static_cast<float>(lead.hp), static_cast<float>(lead.maxHp), sf::Color(220, 70, 60));
            if (m.aggro) drawText(window, "!", m.pos.x, m.pos.y - 48.f, 18, sf::Color(255, 220, 80), true);
            if (shown > 0) drawText(window, "x" + std::to_string(shown + 1), m.pos.x + 14.f, m.pos.y - 34.f * scale, 11, sf::Color(255, 210, 170));
        } else if (o.kind == 1) {
            const Prop& p = props[o.idx];
            RS rs;
            rs.transform.translate(p.pos);
            switch (p.kind) {
                case PROP_MERCHANT:
                    drawShadow(p.pos + sf::Vector2f(0, 16), 14.f, 4.f);
                    rs.transform.scale(-1.1f, 1.1f);
                    drawMerchant(window, rs, time);
                    break;
                case PROP_FIRE:
                    if (!drawCampfire(window, rs, time) && randInt(0, 3) == 0)
                        particles.push_back(Particle{p.pos + sf::Vector2f(randFloat(-6, 6), -8.f), {randFloat(-8, 8), randFloat(-60, -30)},
                                                     1.f, 1.f, 1.5f, 0.f, 1.f, sf::Color(255, 170, 60), true});
                    break;
                case PROP_MYSTERY:
                    drawCursedAltar(window, rs, time, p.used);
                    if (!p.used) drawText(window, "?", p.pos.x, p.pos.y - 38.f, 25, sf::Color(209, 165, 255), true);
                    break;
                case PROP_ALTAR:
                    drawCursedAltar(window, rs, time, p.used, altarArtForTheme(theme));
                    break;
                case PROP_CHEST:
                    rs.transform.scale(1.1f, 1.1f);
                    drawChest(window, rs, time, treasureOpened);
                    break;
            }
            if (!(p.used && p.kind != PROP_MERCHANT) && length(hero.pos - p.pos) < 90.f) {
                const char* label = p.kind == PROP_MERCHANT ? T("Shop") : p.kind == PROP_FIRE ? T("Rest")
                                                                    : p.kind == PROP_ALTAR ? T("Bargain") : T("Open");
                drawText(window, label, p.pos.x, p.pos.y - 46.f + std::sin(time * 4.f) * 2.f, 13, sf::Color(255, 225, 140), true);
            }
        } else {
            drawShadow(hero.pos + sf::Vector2f(0, 16), 12.f, 4.f);
            if (hasTarget) {
                const float p = 0.5f + 0.5f * std::sin(time * 8.f);
                window.draw(circ(6.f + p * 2.f, NONE, target, sf::Color(255, 230, 90, 180), 1.5f, {1.f, 0.5f}));
            }
            if (!(hero.safeTimer > 0.f && std::fmod(time, 0.2f) < 0.1f)) {
                RS rs;
                rs.transform.translate(hero.pos).scale(hero.facing, 1.f);
                drawHeroSprite(window, rs, hero.cls, hero.walk, hero.moving, time, heroRaging());
            }
        }
    }
}

void Game::drawExploration() {
    window.setView(shakenView());
    drawWallMargins(0.75f);
    sf::Sprite bgSprite(bgTex.getTexture());
    bgSprite.setScale(1.f / BG_SCALE, 1.f / BG_SCALE);
    window.draw(bgSprite);
    drawDoor();
    drawParticles(particles, false);
    drawParticles(ambient, false);
    drawWorld();
    renderLights(false);
    for (int i = 0; i < static_cast<int>(torches.size()); ++i) drawFlame(torches[i], torchFlicker(i));
    drawParticles(ambient, true);
    drawParticles(particles, true);
    drawTexts();
    window.setView(gameView);
}

// ---------- Drawing: battle ----------
void Game::drawStatusIcon(float& x, float y, const std::string& label, int turns, sf::Color col) {
    const std::string s = turns > 0 ? label + " " + std::to_string(turns) : label;
    const float w = textWidth(s, 11) + 10.f;
    window.draw(rect({w, 16.f}, alpha(shade(col, -90), 0.9f), {x + w / 2.f, y + 8.f}, 0.f, col, 1.f));
    drawText(window, s, x + w / 2.f, y + 1.f, 11, col, true);
    x += w + 5.f;
}

void Game::drawBattleStage() {
    window.setView(shakenView());
    const ArtPic* bgArt = g_art.bgPic(static_cast<int>(theme));
    if (bgArt) {
        // the painted room covers everything above the HUD, keeping its shape; the floor stays in view
        const float pad = 60.f;
        const sf::FloatRect area(viewRect.left - pad, std::min(0.f, viewRect.top) - pad, viewRect.width + 2.f * pad,
                                 STAGE_H - std::min(0.f, viewRect.top) + pad);
        const sf::Vector2u ts = bgArt->tex.getSize();
        const float sc = std::max(area.width / ts.x, area.height / ts.y);
        sf::Sprite bg(bgArt->tex);
        bg.setScale(sc, sc);
        bg.setPosition(area.left + (area.width - ts.x * sc) / 2.f, STAGE_H + 25.f - ts.y * sc);
        // big backgrounds (1536x1024) have a floor strip in their bottom third: put the
        // fighters' feet about 78% down the picture, so they stand in the middle of it
        if (ts.y >= 600) bg.setPosition(bg.getPosition().x, HERO_STAGE_POS.y + 62.f - ts.y * 0.78f * sc);
        if (bg.getPosition().y > area.top) bg.setPosition(bg.getPosition().x, area.top);
        const bool big = ts.y >= 600;   // the big paintings are already dark: dim them less
        bg.setColor(big ? sf::Color(240, 238, 235) : sf::Color(205, 200, 195));
        window.draw(bg);
        gradientRect(window, {area.left, area.top, area.width, STAGE_H - area.top}, sf::Color(0, 0, 0, big ? 70 : 130), sf::Color(0, 0, 0, big ? 0 : 10));
    } else {
        drawWallMargins(0.5f);
        sf::Sprite bg(bgTex.getTexture());
        bg.setScale(1.f / BG_SCALE, 1.f / BG_SCALE);
        bg.setColor(sf::Color(140, 140, 140));
        window.draw(bg);
        gradientRect(window, {0.f, 0.f, WIN_W * 1.f, STAGE_H}, sf::Color(0, 0, 0, 170), sf::Color(0, 0, 0, 40));
    }

    // platforms
    const ThemeDef& th = themeDef();
    auto platform = [&](sf::Vector2f p, float r) {
        if (bgArt) {   // the painting has its own floor: just a soft shadow
            window.draw(circ(r * 0.8f, sf::Color(0, 0, 0, 110), p + sf::Vector2f(0, 4), NONE, 0.f, {1.f, 0.22f}));
            return;
        }
        window.draw(circ(r + 5.f, sf::Color(0, 0, 0, 120), p + sf::Vector2f(0, 8), NONE, 0.f, {1.f, 0.24f}));
        window.draw(circ(r, shade(th.floorB, -10), p, shade(th.floorB, 40), 3.f, {1.f, 0.22f}));
        window.draw(circ(r * 0.78f, shade(th.floorB, 10), p + sf::Vector2f(0, -2), NONE, 0.f, {1.f, 0.16f}));
    };
    platform(HERO_STAGE_POS + sf::Vector2f(0, 62), 90.f);
    for (int i = 0; i < foeCount(); ++i)
        if (foes()[i].death < 1.f) platform(foeBase(i) + sf::Vector2f(0, 23.f * foeScale(i)), foeCount() > 1 ? 62.f : 90.f);
    drawParticles(ambient, false);

    if (classCombat.skeletonTurns > 0) {
        RS summon;
        summon.transform.translate(SKELETON_STAGE_POS).scale(1.75f, 1.75f);
        drawShadow(SKELETON_STAGE_POS + sf::Vector2f(0.f, 30.f), 26.f, 6.f);
        drawEnemySprite(window, summon, EnemyKind::Skeleton, time);
    }

    drawMercsOnStage();
    // hero
    {
        if (kingInParty() && partyScene) drawPartyFighters();
        else {
        const sf::Vector2f hp = heroStagePos();
        g_flash = heroFlash > 0.f ? heroFlash * 4.f : 0.f;
        g_alpha = result == BattleResult::Lost && endTimer > 0.f ? clamp01(endTimer / 1.4f) : 1.f;
        RS rs;
        rs.transform.translate(hp).scale(STAGE_SCALE, STAGE_SCALE);
        if (hero.defending) window.draw(circ(28.f, sf::Color(120, 180, 255, 50), {0.f, 0.f}, sf::Color(150, 200, 255, 160), 1.f), rs);
        if (hero.barrier > 0) {
            const float p = 0.5f + 0.5f * std::sin(time * 4.f);
            window.draw(circ(26.f, sf::Color(255, 230, 140, u8(30 + 30 * p)), {0.f, 0.f}, sf::Color(255, 230, 140, 180), 1.f, {0.8f, 1.f}), rs);
        }
        if (hero.smokeTurns > 0 && std::fmod(time, 0.12f) < 0.02f)
            particles.push_back(Particle{hp + sf::Vector2f(randFloat(-40, 40), randFloat(-20, 50)), {randFloat(-10, 10), -15.f},
                                         1.2f, 1.2f, randFloat(8.f, 16.f), 0.f, 1.f, sf::Color(150, 150, 165, 90), false});
        const float pp = heroPose != Pose::Idle ? clamp01(heroPoseT / heroPoseDur) : 0.f;
        g_heroSkillPose = heroPoseSkill;
        g_heroDefeated = result == BattleResult::Lost && hero.hp <= 0;
        drawHeroSprite(window, rs, hero.cls, 0.f, false, time, heroRaging() && !g_heroDefeated, g_heroDefeated ? Pose::Idle : heroPose, pp, heroSkillIndex);
        g_heroSkillPose = g_heroDefeated = false;
        g_flash = 0.f;
        g_alpha = 1.f;
    }

    }

    // foes, back ones first
    std::array<int, 3> partyDrawOrder{{0, 1, 2}};
    std::vector<int> adventureDrawOrder;
    if (!kingInParty())
        for (int i = 0; i < foeCount(); ++i) adventureDrawOrder.push_back(i);
    int* order = kingInParty() ? partyDrawOrder.data() : adventureDrawOrder.data();
    if (foeCount() > 1)
        std::sort(order, order + foeCount(), [&](int a, int b) { return foeBase(a).y < foeBase(b).y; });
    for (int slot = 0; slot < foeCount(); ++slot) {
        const int i = order[slot];
        const Enemy& e = foes()[i];
        if (e.death >= 1.f) continue;
        const sf::Vector2f ep = foePos(i);
        const float deathF = e.death > 0.f ? clamp01(e.death) : 0.f;
        g_flash = e.flash > 0.f ? e.flash * 4.f : deathF * 1.5f;
        g_alpha = 1.f - deathF;
        const auto paintedPose = [&](int pose) {
            return (e.awakened && g_art.enemyAwakenedPic(e.kind, altForm(e), pose)) ||
                   g_art.foePosePic(e.kind, altForm(e), pose);
        };
        const bool posedDeath = deathF > 0.f && !e.mirror && paintedPose(MP_DEFEATED);
        if (posedDeath) {   // show the defeated painting for a moment, then let it fade
            g_flash = std::max(0.f, 1.f - deathF * 4.f) * 0.8f;
            g_alpha = deathF < 0.45f ? 1.f : 1.f - (deathF - 0.45f) / 0.55f;
        }
        const float s = foeScale(i);
        // Painted battle pose: defeated while dying, hurt while knocked back, attack or
        // special in the middle of an action.
        int monPose = MP_NONE;
        if (!e.mirror) {
            const float act = e.actionMotion > 0.f ? 1.f - e.actionMotion / e.actionDuration : -1.f;
            if (deathF > 0.f) monPose = MP_DEFEATED;
            else if (e.knock > 3.f) monPose = MP_HURT;
            else if (act >= 0.12f && act <= 0.9f) monPose = monsterActionPose(e.animatedIntent, e.kind);
            if (!paintedPose(monPose)) monPose = MP_NONE;
        }
        RS rs;
        if (monPose == MP_DEFEATED)   // the painted defeated pose just sinks a little while dissolving
            rs.transform.translate(ep + sf::Vector2f(0.f, deathF * 4.f * s / 3.f)).scale(-s, s);
        else   // death: the monster tips over and sinks while dissolving
            rs.transform.translate(ep + sf::Vector2f(0.f, deathF * 10.f * s / 3.f)).rotate(deathF * 25.f).scale(-s * (1.f + deathF * 0.15f), s * (1.f - deathF * 0.35f));
        if (e.elite >= 0 && deathF <= 0.f) {
            const float p = 0.5f + 0.5f * std::sin(time * 5.f);
            const sf::Color glow = e.cursed ? sf::Color(180, 80, 255) : sf::Color(255, 200, 60);
            window.draw(circ(24.f + p * 2.f, alpha(glow, (35 + 35 * p) / 255.f), {0.f, 0.f}), RS(sf::BlendAdd).transform * rs.transform);
        }
        if (e.shieldTurns > 0)
            window.draw(circ(26.f, sf::Color(230, 225, 200, 40), {0.f, 0.f}, sf::Color(230, 225, 200, 150), 1.f), rs);
        const bool charging = e.alive && e.intent == Intent::Heavy && !e.stunned && !e.frozen && result == BattleResult::None;
        if (charging) {
            const float p = 0.5f + 0.5f * std::sin(time * 14.f);
            window.draw(circ(26.f + p * 3.f, sf::Color(255, 60, 30, u8(40 + 50 * p)), {0.f, 0.f}), rs);
        }
        if (e.frozen) g_flash = std::max(g_flash, 0.35f);
        RS body = rs;
        if (e.actionMotion > 0.f && e.alive) {
            const float p = 1.f - e.actionMotion / e.actionDuration;
            const auto motion = sampleMotion(enemySkillMotion(e.kind, e.animatedIntent), p);
            body.transform.translate(motion.x, motion.y).rotate(motion.angle, {0.f, 16.f})
                          .scale(1.f + motion.stretch, 1.f - motion.stretch * 0.65f, 0.f, 16.f);
        }
        const float lungePhase = clamp01(1.f - e.lunge / 0.35f);
        if (e.mirror) {
            window.draw(circ(21.f, sf::Color(140, 69, 186, 55), {0.f, 0.f}), body);
            const int skill = e.animatedIntent == Intent::Heavy ? 0 : e.animatedIntent == Intent::Shield ? 1 : -1;
            const Pose pose = e.actionMotion <= 0.f ? Pose::Idle :
                              skill == 1 ? Pose::Block : info().usesMana ? Pose::Cast : Pose::Swing;
            g_heroSkillPose = skill >= 0;
            drawHeroSprite(window, body, hero.cls, 0.f, false, time, false, pose,
                           1.f - e.actionMotion / e.actionDuration, skill);
            g_heroSkillPose = false;
        } else {
            drawEnemySprite(window, body, e.kind, time + e.animOffset, altForm(e),
                            lungePhase * 2.f * PI, e.lunge > 0.f && monPose == MP_NONE ? 0.7f * std::sin(lungePhase * PI) : 0.f,
                            sf::Color::White, monPose, e.awakened);
        }
        if (kingActive && king.awakeningWards[i] > 0)
            window.draw(circ(25.f, sf::Color(180, 116, 255, 34), {0.f, 0.f}, sf::Color(204, 155, 255, 150),
                             1.f, {1.f, 1.15f}), rs);
        if (e.frozen) {
            window.draw(circ(24.f, sf::Color(170, 230, 255, 70), {0.f, 0.f}, sf::Color(220, 245, 255, 160), 1.f, {1.f, 1.2f}), rs);
            for (int k = 0; k < 5; ++k) {
                const float a = k * 72.f * PI / 180.f;
                window.draw(poly({{std::cos(a) * 18.f, std::sin(a) * 22.f}, {std::cos(a + 0.2f) * 26.f, std::sin(a + 0.2f) * 30.f},
                                  {std::cos(a + 0.35f) * 18.f, std::sin(a + 0.35f) * 22.f}}, sf::Color(200, 240, 255, 180)), rs);
            }
        }
        g_flash = 0.f;
        g_alpha = 1.f;
        if (!e.alive) continue;
        if (e.poisonTurns > 0 && std::fmod(time + i * 0.1f, 0.3f) < 0.02f)
            particles.push_back(Particle{ep + sf::Vector2f(randFloat(-10, 10) * s, randFloat(-10, 7) * s), {0.f, -30.f}, 0.8f, 0.8f, 3.f, 0.f, 1.f,
                                         sf::Color(130, 240, 80), true});
        if (e.burnTurns > 0 && std::fmod(time + i * 0.1f, 0.15f) < 0.02f)
            particles.push_back(Particle{ep + sf::Vector2f(randFloat(-10, 10) * s, randFloat(-3, 10) * s), {0.f, -60.f}, 0.6f, 0.6f, 3.5f, 0.f, 1.f,
                                         sf::Color(255, 140, 40), true});
        if (e.stunned)
            for (int k = 0; k < 3; ++k) {
                const float a = time * 4.f + k * 2.1f;
                window.draw(circ(4.f, sf::Color(255, 240, 120), ep + sf::Vector2f(std::cos(a) * 9.f * s, -23.f * s + std::sin(a) * 8.f)));
            }
    }

    drawProjectiles();
    renderLights(true);
    drawFx();
    drawParticles(ambient, true);
    drawParticles(particles, true);
    drawParticles(particles, false);

    // small HP bar, intent and target marker under / over every foe
    if (battleIntro <= 0.f)
        for (int i = 0; i < foeCount(); ++i) {
            const Enemy& e = foes()[i];
            if (!e.alive) continue;
            const sf::Vector2f b = foeBase(i);
            const float s = foeScale(i);
            if (foeCount() > 1) {
                const float y = b.y + 22.f * s + 4.f;
                drawBar(window, b.x - 34.f, y, 68.f, 6.f, e.shownHp, static_cast<float>(e.maxHp), sf::Color(210, 60, 55), e.ghostHp);
                if (result == BattleResult::None) {
                    sf::Color ic;
                    const std::string it = intentText(e, ic, true);
                    drawText(window, it, b.x, y + 7.f, 12, ic, true);
                }
            }
            if (kingInParty()) {
                const char number[] = {static_cast<char>('1' + i), '\0'};
                window.draw(circ(7.f, sf::Color(138, 56, 55), {b.x, b.y - 24.f * s - 8.f}));
                drawText(window, number, b.x, b.y - 24.f * s - 15.f, 10, sf::Color::White, true);
            } else if (i == targetIdx && result == BattleResult::None && foeCount() > 1) {
                const float bob = std::sin(time * 6.f) * 3.f;
                const float ty = b.y - 24.f * s - 14.f + bob;
                window.draw(poly({{b.x - 8.f, ty}, {b.x + 8.f, ty}, {b.x, ty + 10.f}}, sf::Color(255, 220, 90), sf::Color(90, 60, 10), 1.5f));
            }
            if (focused(W_FOE + i) && keyboardNav) {
                window.draw(circ(22.f * s, NONE, b + sf::Vector2f(0.f, 20.f * s), sf::Color(255, 230, 120, 200), 2.f, {1.f, 0.25f}));
            }
        }
    drawTexts();
    window.setView(gameView);

    if (battleIntro <= 0.f) {
        fixTarget();
        drawFoePlate(foes()[std::clamp(targetIdx, 0, foeCount() - 1)]);
        if (kingInParty()) return;
        std::string banner;
        sf::Color bc(255, 230, 160);
        if (result == BattleResult::Won)       { banner = T("VICTORY"); bc = sf::Color(255, 215, 80); }
        else if (result == BattleResult::Lost) { banner = T("DEFEATED"); bc = sf::Color(255, 80, 70); }
        else if (result == BattleResult::Fled) { banner = T("ESCAPED"); }
        else if (busy())                       { banner = T("Enemy turn"); bc = sf::Color(255, 150, 130); }
        else                                   { banner = T("Your turn"); }
        drawText(window, banner, 225.f, 18.f, result == BattleResult::None ? 20 : 30, bc, true);
        if (result == BattleResult::None && !busy() && foeCount() > 1)
            drawText(window, T("Click a monster or press Tab to change target"), 225.f, 46.f, 11, sf::Color(170, 160, 150), true);
    }
}

// Panel with the targeted monster's details and its next move.
void Game::drawFoePlate(const Enemy& e) {
    const EnemyStats& st = statsOf(e);
    const sf::FloatRect plate(450.f, 8.f, 336.f, 112.f);
    drawPanel(window, plate);
    const std::string name = foeName(e);
    drawTextFit(window, name, plate.left + 12.f, plate.top + 5.f, 17, 180.f,
                st.boss ? sf::Color(230, 150, 255) : e.elite >= 0 ? sf::Color(255, 210, 90) : sf::Color(255, 210, 160));
    std::string infoS = F("DEF {0}  RES {1}", effDef(e), effMr(e));
    if (enemyEvasion(e) > 0) infoS += "  " + F("EVA {0}%", enemyEvasion(e));
    drawTextRight(window, infoS, plate.left + plate.width - 12.f, plate.top + 9.f, 11, sf::Color(190, 180, 170));
    drawBar(window, plate.left + 12.f, plate.top + 28.f, plate.width - 24.f, 13.f, e.shownHp,
            static_cast<float>(e.maxHp), sf::Color(210, 60, 55), e.ghostHp,
            std::to_string(std::max(0, e.hp)) + " / " + std::to_string(e.maxHp));
    // weaknesses and resistances
    float x = plate.left + 12.f;
    const float wy = plate.top + 46.f;
    if (st.weak) {
        drawText(window, T("Weak:"), x, wy, 11, sf::Color(170, 160, 150));
        x += textWidth(T("Weak:"), 11) + 4.f;
        for (int el = 0; el < ELEM_COUNT; ++el)
            if (st.weak & (1 << el)) {
                drawText(window, T(ELEM_NAMES[el]), x, wy, 11, ELEM_COLORS[el]);
                x += textWidth(T(ELEM_NAMES[el]), 11) + 6.f;
            }
        x += 6.f;
    }
    if (st.resist) {
        drawText(window, T("Resists:"), x, wy, 11, sf::Color(170, 160, 150));
        x += textWidth(T("Resists:"), 11) + 4.f;
        for (int el = 0; el < ELEM_COUNT; ++el)
            if (st.resist & (1 << el)) {
                drawText(window, T(ELEM_NAMES[el]), x, wy, 11, shade(ELEM_COLORS[el], -50));
                x += textWidth(T(ELEM_NAMES[el]), 11) + 6.f;
            }
    }
    float ix = plate.left + 12.f;
    const float iy = plate.top + 64.f;
    if (e.cursed) drawStatusIcon(ix, iy, T("CURSED"), 0, sf::Color(200, 130, 255));
    if (e.elite >= 0) drawStatusIcon(ix, iy, T(ELITE_NAMES[e.elite]), 0, sf::Color(255, 210, 90));
    if (e.graveMarked) drawStatusIcon(ix, iy, T("MARKED"), 0, sf::Color(175, 150, 205));
    if (e.lastStand) drawStatusIcon(ix, iy, T("LAST STAND"), 0, sf::Color(235, 125, 115));
    if (e.phase2) drawStatusIcon(ix, iy, e.kind == EnemyKind::Dragon ? T("MAGMA FORM") : T("ENRAGED"), 0, sf::Color(255, 80, 70));
    if (e.shieldTurns > 0) drawStatusIcon(ix, iy, "+DEF", e.shieldTurns, sf::Color(230, 225, 200));
    if (e.phaseTurns > 0) drawStatusIcon(ix, iy, T("PHASED"), e.phaseTurns, sf::Color(150, 210, 255));
    if (e.shadowHits > 0) drawStatusIcon(ix, iy, T("SHADOW"), e.shadowHits, sf::Color(235, 90, 120));
    if (e.poisonTurns > 0) drawStatusIcon(ix, iy, T("POISON"), e.poisonTurns, sf::Color(150, 255, 90));
    if (e.burnTurns > 0) drawStatusIcon(ix, iy, T("BURN"), e.burnTurns, sf::Color(255, 150, 60));
    if (e.weakTurns > 0) drawStatusIcon(ix, iy, T("WEAK"), e.weakTurns, sf::Color(255, 170, 90));
    if (e.stunned) drawStatusIcon(ix, iy, T("STUNNED"), 0, sf::Color(150, 200, 255));
    if (e.frozen) drawStatusIcon(ix, iy, T("FROZEN"), 0, sf::Color(150, 230, 255));
    if (result == BattleResult::None && e.alive) {
        sf::Color ic;
        const std::string it = intentText(e, ic, false);
        const bool danger = e.intent == Intent::Heavy && !e.stunned && !e.frozen;
        const float p = 0.5f + 0.5f * std::sin(time * 10.f);
        drawText(window, T("Next:"), plate.left + 12.f, plate.top + 87.f, 13, sf::Color(170, 160, 150));
        drawTextFit(window, it, plate.left + 16.f + textWidth(T("Next:"), 13), plate.top + 86.f, 14, 250.f,
                    danger ? lerpColor(ic, sf::Color(255, 230, 140), p) : ic);
    }
    // a warning for any heavy attack coming from any foe
    if (!kingInParty() && result == BattleResult::None)
        for (int i = 0; i < foeCount(); ++i) {
            const Enemy& f = foes()[i];
            if (f.alive && f.intent == Intent::Heavy && !f.stunned && !f.frozen) {
                const float p = 0.5f + 0.5f * std::sin(time * 10.f);
                drawText(window, F("!! {0} incoming - DEFEND !!", heavyName(f)), 400.f, 336.f, 16,
                         lerpColor(sf::Color(255, 80, 60), sf::Color(255, 220, 120), p), true);
                break;
            }
        }
}

// ---------- Drawing: HUD ----------
void Game::drawHeroStats(float y0) {
    drawText(window, std::string(T(info().name)) + "   " + F("Lv {0}", hero.level), 20, y0, 16, sf::Color(235, 235, 235));
    const std::string st = info().usesMana && hero.cls == ClassType::Mage
        ? F("MAG {0}  RES {1}  DEF {2}", heroSpellPower(), heroMr(), heroDef())
        : F("ATK {0}  DEF {1}  RES {2}", heroAttackPower(), heroDef(), heroMr());
    drawTextRight(window, st, 390.f, y0 + 2.f, 13,
                  hero.weakTurns > 0 || hero.sunderTurns > 0 ? sf::Color(220, 140, 255) : sf::Color(190, 190, 190));
    const float hpVal = state == State::Battle ? shownHeroHp : static_cast<float>(hero.hp);
    const float ghost = state == State::Battle ? ghostHeroHp : -1.f;
    const float frac = static_cast<float>(hero.hp) / hero.maxHp;
    const sf::Color hpCol = frac > 0.5f ? sf::Color(70, 200, 90) : frac > 0.25f ? sf::Color(220, 180, 50) : sf::Color(220, 60, 50);
    std::string hpLabel = std::string(T("HP")) + " " + std::to_string(std::max(0, hero.hp)) + " / " + std::to_string(hero.maxHp);
    if (hero.barrier > 0) hpLabel += "  (+" + std::to_string(hero.barrier) + ")";
    drawBar(window, 20, y0 + 22.f, 370, 14, hpVal, static_cast<float>(hero.maxHp), hpCol, ghost, hpLabel);
    drawBar(window, 20, y0 + 39.f, 370, 9, static_cast<float>(hero.mp), static_cast<float>(hero.maxMp),
            info().usesMana ? sf::Color(70, 110, 230) : sf::Color(200, 170, 60));
    drawText(window, std::string(T(resName())) + " " + std::to_string(hero.mp) + "/" + std::to_string(hero.maxMp),
             205.f, y0 + 35.5f, 11, sf::Color(240, 240, 240), true);
    drawBar(window, 20, y0 + 51.f, 370, 4, static_cast<float>(hero.xp), static_cast<float>(hero.xpNext), sf::Color(90, 170, 255));
}

void Game::drawLog(float y0) {
    sf::RectangleShape divider({2.f, HUD_H - 20.f});
    divider.setPosition(405.f, y0 + 6.f);
    divider.setFillColor(sf::Color(90, 70, 50));
    window.draw(divider);
    int row = 0;
    const int n = static_cast<int>(log.size());
    for (const std::string& line : log) {
        const float a = 0.45f + 0.55f * (row + 1) / std::max(1, n);
        drawTextFit(window, line, 418, y0 + 2.f + row * 19.f, 13, 372.f, alpha(sf::Color(230, 225, 215), a));
        ++row;
    }
}

void Game::drawBattleButtons(float y0) {
    const bool canAct = !busy() && result == BattleResult::None;
    // tooltip for the focused button, otherwise a tip
    std::string tip = F("Watch the enemies' next moves. Defend blocks and restores {0}.", T(resName()));
    for (int i = 0; i < 2; ++i)
        if (focused(W_ACT + i + 1)) {
            const SkillDef& sk = info().skills[i];
            tip = std::string(T(sk.name)) + ": " + T(sk.desc) + "  " + F("({0} {1}, cooldown {2})", skillCost(i), T(resName()), skillCooldown(i));
        }
    if (skillsLocked()) tip = F("Class skills unlock on turn {0}.", firstSkillTurn());
    if (itemMenu) tip = T("Using an item takes your turn. Esc: back");
    if (focused(W_ITEM + C_POTION)) tip = F("Potion: heal {0} HP.", potionHeal());
    if (focused(W_ITEM + C_ETHER)) tip = F("Ether: restore 30 {0}.", T(resName()));
    if (focused(W_ITEM + C_BOMB)) tip = F("Bomb: {0} fire to the target, {1} to other foes.", bombPower(true), bombPower(false));
    drawWrapped(window, tip, 20.f, y0 + 83.f, 12, 375.f, 14.f, sf::Color(175, 165, 150), 2);

    if (itemMenu) {
        const std::string sub[CONS_COUNT] = {"x" + std::to_string(hero.cons[C_POTION]), "x" + std::to_string(hero.cons[C_ETHER]),
                                             "x" + std::to_string(hero.cons[C_BOMB])};
        for (int i = 0; i < CONS_COUNT; ++i)
        {
            drawButton(window, BATTLE_RECTS[i], std::to_string(i + 1) + " " + T(CONS_NAMES[i]), canAct && focused(W_ITEM + i),
                       canAct && hero.cons[i] > 0, sub[i], 14);
            if (const ArtPic* ic = g_art.iconPic(ICON_POTION + i))
                drawIcon(window, *ic, {BATTLE_RECTS[i].left + 16.f, BATTLE_RECTS[i].top + BATTLE_RECTS[i].height / 2.f},
                         std::min(24.f, BATTLE_RECTS[i].height - 6.f), hero.cons[i] > 0 ? sf::Color::White : sf::Color(120, 120, 120, 150));
        }
        drawButton(window, BATTLE_RECTS[3], std::string("4 ") + T("Back"), focused(W_ITEM_BACK), true, "", 14);
        return;
    }
    bool boss = false;
    for (const Enemy& e : foes()) boss = boss || (e.alive && statsOf(e).boss);
    auto extraSkillCostMet = [&](int i) {
        if (hero.cls != ClassType::Necromancer) return true;
        if (i == 0 && classCombat.skeletonTurns > 0) return false;
        return classCombat.bones > 0 || (i == 1 && classCombat.skeletonTurns > 0);
    };
    auto skillSub = [&](int i) {
        if (skillsLocked()) return F("wait {0}", firstSkillTurn() - 1 - turnCount);
        if (hero.skillCd[i] > 0) return F("wait {0}", hero.skillCd[i]);
        if (!extraSkillCostMet(i)) return std::string(T(classCombat.skeletonTurns > 0 ? "Skeleton active" : "Need Bone"));
        return std::to_string(skillCost(i)) + " " + T(resName());
    };
    auto skillOk = [&](int i) { return !skillsLocked() && hero.skillCd[i] == 0 && hero.mp >= skillCost(i) && extraSkillCostMet(i); };
    int items = 0;
    for (int c : hero.cons) items += c;
    const std::string labels[BATTLE_BUTTONS] = {
        std::string("1 ") + T(info().basicName), std::string("2 ") + T(info().skills[0].name),
        std::string("3 ") + T(info().skills[1].name), std::string("4 ") + T("Defend"), std::string("5 ") + T("Items"),
        std::string("6 ") + T("Flee")};
    const std::string subs[BATTLE_BUTTONS] = {
        "", skillSub(0), skillSub(1), "+8 " + std::string(T(resName())), battleItemsLocked() ? std::string(T("Forbidden")) : "x" + std::to_string(items),
        boss ? std::string(T("no escape")) : std::to_string(fleeChance()) + "%"};
    const bool enabled[BATTLE_BUTTONS] = {true, skillOk(0), skillOk(1), true, items > 0 && !battleItemsLocked(), !boss};
    for (int i = 0; i < BATTLE_BUTTONS; ++i)
        drawButton(window, BATTLE_RECTS[i], labels[i], canAct && focused(W_ACT + i), enabled[i] && canAct, subs[i], 14);
}

void Game::drawHUD() {
    const float y0 = STAGE_H;
    const float hl = viewRect.left, hw = viewRect.width;
    const float hudBottom = std::max(WIN_H * 1.f, viewRect.top + viewRect.height);
    gradientRect(window, {hl, y0, hw, HUD_H * 1.f}, sf::Color(40, 30, 32), sf::Color(20, 15, 17));
    if (hudBottom > WIN_H) {
        sf::RectangleShape below({hw, hudBottom - WIN_H + 2.f});
        below.setPosition(hl, WIN_H - 1.f);
        below.setFillColor(sf::Color(20, 15, 17));
        window.draw(below);
    }
    sf::RectangleShape trim({hw, 3.f});
    trim.setPosition(hl, y0);
    trim.setFillColor(sf::Color(150, 115, 65));
    window.draw(trim);

    if (difficulty == ESCALATION_DIFFICULTY) {
        std::ostringstream mult;
        mult << escalationMultiplier(hero.kills);
        // on a dark plate so it stays readable over the torches and the wall
        const std::string line = F("{0} kills  +{1}%  {2}x next room", hero.kills, std::to_string(5LL * hero.kills), mult.str());
        const float x = std::max(20.f, hl + 20.f);
        const float w = std::min(345.f, textWidth(line, 13));
        sf::RectangleShape plate({w + 16.f, 20.f});
        plate.setPosition(x - 8.f, y0 - 23.f);
        plate.setFillColor(sf::Color(12, 9, 10, 170));
        window.draw(plate);
        drawTextFit(window, line, x, y0 - 21.f, 13, 345.f, sf::Color(255, 215, 120));
    }

    float altarStatusY = y0 - 21.f;
    auto altarStatus = [&](const std::string& text, sf::Color color) {
        drawTextRight(window, text, 785.f, altarStatusY, 13, color);
        altarStatusY -= 18.f;
    };
    if (hero.bloodOath) altarStatus(F("Blood Oath: -{0}% max HP", bloodOathPercent(hero.bloodOathRarity)), sf::Color(235, 169, 228));
    if (hero.altarTrial != AltarTrial::None) {
        for (int id = 0; id < ALTAR_BARGAINS; ++id) {
            if (bargainTrial(id) != hero.altarTrial) continue;
            altarStatus(F("{0} active", T(ALTAR_DEFS[id].name)), sf::Color(235, 169, 228));
            break;
        }
    }
    if (hero.altarReward.valid())
        altarStatus(T("Reward waiting: free a bag slot"), sf::Color(255, 205, 108));

    const bool battle = state == State::Battle || (state == State::Paused && pausedFrom == State::Battle) ||
                        ((state == State::Options) && optionsFrom == State::Paused && pausedFrom == State::Battle);
    if (battle && inBattle()) {
        drawHeroStats(y0 + 6.f);
        float ix = 20.f;
        const float iy = y0 + 64.f;
        if (hero.defending)       drawStatusIcon(ix, iy, T("GUARD"), 0, sf::Color(150, 200, 255));
        if (hero.barrier > 0)     drawStatusIcon(ix, iy, T("SHIELD"), hero.barrierTurns, sf::Color(255, 230, 140));
        if (hero.smokeTurns > 0)  drawStatusIcon(ix, iy, T("SMOKE"), hero.smokeTurns, sf::Color(180, 180, 195));
        if (hero.poisonTurns > 0) drawStatusIcon(ix, iy, T("POISON"), hero.poisonTurns, sf::Color(150, 255, 90));
        if (hero.burnTurns > 0)   drawStatusIcon(ix, iy, T("BURN"), hero.burnTurns, sf::Color(255, 150, 60));
        if (hero.weakTurns > 0)   drawStatusIcon(ix, iy, T("WEAK"), hero.weakTurns, sf::Color(200, 130, 255));
        if (hero.critCurseTurns > 0) drawStatusIcon(ix, iy, T("CRIT CURSED"), hero.critCurseTurns, sf::Color(235, 90, 120));
        if (hero.sunderTurns > 0) drawStatusIcon(ix, iy, T("ARMOR -50%"), hero.sunderTurns, sf::Color(255, 180, 90));
        if (hero.cls == ClassType::MartialArtist)
            drawStatusIcon(ix, iy, T(classCombat.crane ? "CRANE" : "TIGER"), 0, info().color);
        if (hero.cls == ClassType::Necromancer) {
            drawStatusIcon(ix, iy, F("BONES {0}", classCombat.bones), 0, info().color);
            if (classCombat.skeletonTurns > 0) drawStatusIcon(ix, iy, T("SKELETON"), classCombat.skeletonTurns, info().color);
        }
        if (hero.cls == ClassType::Runesmith) {
            drawStatusIcon(ix, iy, F("STRIKE {0}", classCombat.strikeRunes), 0, info().color);
            drawStatusIcon(ix, iy, F("GUARD {0}", classCombat.guardRunes), 0, info().color);
        }
        if (heroRaging())         drawStatusIcon(ix, iy, T("RAGE"), 0, sf::Color(255, 80, 60));
        drawLog(y0 + 6.f);
        drawBattleButtons(y0);
    } else {
        // Long area names (Spanish, French) shrink so they never run into the gold.
        const std::string goldText = F("{0} gold", hero.gold);
        const float areaW = 390.f - 20.f - textWidth(goldText, 14) - 12.f;
        drawTextFit(window, F("Depth {0}: {1}", depth, T(themeDef().name)), 20, y0 + 8.f, 17, areaW, sf::Color(230, 190, 90));
        drawTextRight(window, goldText, 390.f, y0 + 10.f, 14, sf::Color(255, 215, 80));
        drawHeroStats(y0 + 32.f);
        std::string line = F("Potions {0} (H)   Ethers {1}   Bombs {2}", hero.cons[C_POTION], hero.cons[C_ETHER], hero.cons[C_BOMB]);
        drawTextFit(window, line, 20, y0 + 94.f, 13, 370.f, sf::Color(220, 220, 220));
        const bool clear = roomClear();
        if (hero.statPoints > 0) {
            const float p = 0.6f + 0.4f * std::sin(time * 5.f);
            drawTextFit(window, F("{0} attribute points to spend - press C", hero.statPoints), 20, y0 + 113.f, 13, 370.f,
                        alpha(sf::Color(255, 215, 90), p));
        } else {
            drawTextFit(window, clear ? std::string(T("The door is open - go right to continue"))
                                      : F("Monsters left: {0}", aliveMobs()),
                        20, y0 + 113.f, 13, 370.f, clear ? sf::Color(140, 255, 160) : sf::Color(200, 190, 180));
        }
        drawTextFit(window, T("WASD/click: move  H: potion  C: character  Esc: pause"), 20, y0 + 136.f, 11, 370.f,
                    sf::Color(150, 145, 140));
        drawLog(y0 + 6.f);
    }
}

// ---------- Drawing: menus and screens ----------
void Game::dimScreen(sf::Uint8 a) {
    sf::RectangleShape dim({viewRect.width + 2.f, viewRect.height + 2.f});
    dim.setPosition(viewRect.left - 1.f, viewRect.top - 1.f);
    dim.setFillColor(sf::Color(0, 0, 0, a));
    window.draw(dim);
}

void Game::drawBackdrop() {
    gradientRect(window, viewRect, sf::Color(30, 16, 24), sf::Color(8, 6, 10));
    constexpr int N = 30;
    sf::VertexArray va(sf::TriangleFan, N + 2);
    const sf::Vector2f c(WIN_W / 2.f, WIN_H + 60.f);
    va[0] = sf::Vertex(c, sf::Color(120, 40, 20, 160));
    for (int i = 0; i <= N; ++i) {
        const float a = static_cast<float>(i) / N * 2.f * PI;
        va[i + 1] = sf::Vertex(c + sf::Vector2f(std::cos(a) * 520.f, std::sin(a) * 300.f), sf::Color(0, 0, 0, 0));
    }
    window.draw(va, sf::BlendAdd);
    drawParticles(ambient, true);
}

void Game::drawTitle(const std::string& s, float y, unsigned size, sf::Color col) {
    const unsigned fs = fitSize(s, size, 740.f);
    const float p = 0.5f + 0.5f * std::sin(time * 2.f);
    drawText(window, s, WIN_W / 2.f, y + 3.f, fs, sf::Color(0, 0, 0, 150), true);
    sf::Text glow = makeText(s, fs);
    const sf::FloatRect b = glow.getLocalBounds();
    glow.setOrigin(b.left + b.width / 2.f, 0.f);
    glow.setPosition(WIN_W / 2.f, y);
    glow.setFillColor(NONE);
    // The thickness must stay fixed: SFML keeps a copy of every letter for every outline
    // thickness, so animating it filled the font texture (memory leak, letters turned to blocks).
    glow.setOutlineThickness(std::round(6.f * g_textScale));
    glow.setOutlineColor(alpha(col, 0.12f + 0.1f * p));
    window.draw(glow, sf::BlendAdd);
    drawText(window, s, WIN_W / 2.f, y, fs, col, true);
}

// A framed card that lights up when focused.
static void drawCard(sf::RenderTarget& t, sf::FloatRect r, bool focus, bool enabled = true,
                     sf::Color border = sf::Color(150, 115, 65)) {
    gradientRect(t, r, focus ? sf::Color(95, 70, 45, 240) : sf::Color(55, 40, 32, 230),
                 focus ? sf::Color(55, 38, 25, 240) : sf::Color(30, 22, 20, 230));
    sf::RectangleShape box({r.width, r.height});
    box.setPosition(r.left, r.top);
    box.setFillColor(enabled ? NONE : sf::Color(0, 0, 0, 110));
    box.setOutlineThickness(2.f);
    box.setOutlineColor(focus ? sf::Color(255, 215, 120) : border);
    t.draw(box);
}

// "Hard" or "Hard, Curse 3".
static std::string diffLabel(int d, int curse) {
    std::string s = T(DIFFICULTIES[d].name);
    if (d == CURSE_DIFFICULTY && curse > 0) s += ", " + F("Curse {0}", curse);
    return s;
}

void Game::drawMenu() {
    if (frontMenu) {
        drawBackdrop();
        drawTitle(T("DELVE  OR  DEFEND"), 67.f, 40, sf::Color(235, 190, 90));
        const char* labels[] = {"Heroes Mode", "Demon King Mode", "Achievements", "Options", "Exit"};
        const int ids[] = {W_HOME_HEROES, W_HOME_KING, W_HOME_MEDALS, W_OPTIONS, W_QUIT};
        for (int i = 0; i < 5; ++i) drawButton(window, hubButton(i), T(labels[i]), focused(ids[i]));
        return;
    }
    if (mode == MODE_DEMON_KING) {
        drawBackdrop();
        drawTitle(T("Demon King"), 84.f, 41, sf::Color(190, 164, 245));
        RS regent;
        regent.transform.translate(400.f, 236.f).scale(2.f, 2.f);
        drawEnemySprite(window, regent, EnemyKind::Queen, time);
        drawText(window, F("Best defense streak: {0}", profile.demonKingBest), 400.f, 270.f, 15, sf::Color::White, true);
        drawButton(window, MENU_SEL[1], T("Main Menu"), focused(W_HOME_BACK));
        drawButton(window, {326.f, 409.f, 148.f, 34.f}, T("Daily Demon King"), focused(W_KING_DAILY), true, "", 13);
        const char* buttons[] = {"Open campaign", "Options", "Achievements", "Exit"};
        const int ids[] = {W_KING_NEW, W_OPTIONS, W_HOME_MEDALS, W_QUIT};
        for (int i = 0; i < 4; ++i) drawButton(window, menuButton(i), T(buttons[i]), focused(ids[i]));
        return;
    }
    drawHeroesMenu();
}

void Game::drawOptions() {
    if (optionsFrom == State::Paused) { drawScene(pausedFrom); dimScreen(190); }
    else drawBackdrop();
    drawPanel(window, {150.f, 40.f, 500.f, 446.f});
    drawTitle(T("OPTIONS"), 52.f, 30, sf::Color(235, 190, 90));
    const char* labels[7] = {"Language", "Music volume", "Sound volume", "Battle speed", "Screen shake", "Display", "Context tips"};
    const std::string values[7] = {
        LANG_NAMES[settings.lang],
        std::to_string(settings.music) + "%",
        std::to_string(settings.sfx) + "%",
        T(SPEED_NAMES[settings.speed]),
        settings.shake ? T("On") : T("Off"),
        settings.fullscreen ? T("Fullscreen") : T("Window"),
        settings.contextTips ? T("On") : T("Off")};
    const auto pointer = window.mapPixelToCoords(sf::Mouse::getPosition(window), gameView);
    for (int i = 0; i < 7; ++i) {
        const sf::FloatRect r = optionRow(i);
        const bool foc = focused(W_OPT_LANG + i);
        drawCard(window, r, foc);
        drawTextFit(window, T(labels[i]), r.left + 14.f, r.top + 9.f, 16, 200.f, sf::Color(235, 225, 210));
        const float cx = r.left + r.width - 115.f;
        for (int direction : {-1, 1}) {
            sf::FloatRect arrow = optionArrow(i, direction);
            const bool hovered = !keyboardNav && arrow.contains(pointer);
            if (hovered && sf::Mouse::isButtonPressed(sf::Mouse::Left)) arrow.top += 2.f;
            drawButton(window, arrow, direction < 0 ? "<" : ">", hovered || (keyboardNav && foc));
        }
        if (i == 1 || i == 2) {
            const int v = i == 1 ? settings.music : settings.sfx;
            drawBar(window, cx - 70.f, r.top + 22.f, 140.f, 6.f, static_cast<float>(v), 100.f, sf::Color(220, 170, 70));
            drawText(window, values[i], cx, r.top + 2.f, 14, sf::Color::White, true);
        } else {
            drawTextFit(window, values[i], cx, r.top + 9.f, 16, 160.f, sf::Color::White, true);
        }
    }
    drawButton(window, OPT_BACK, T("Back"), focused(W_OPT_BACK));
    drawText(window, T("Left / right or click to change. Settings are saved automatically."), WIN_W / 2.f, 385.f, 11,
             sf::Color(160, 155, 150), true);
    drawTextFit(window, F("Save folder: {0}", saveFolder()), WIN_W / 2.f, 400.f, 10, 480.f, sf::Color(130, 125, 120), true);
    if (muted) drawText(window, T("Sound is muted (M)"), WIN_W / 2.f, 464.f, 12, sf::Color(255, 150, 120), true);
}

// Bestiary: every monster kind with its picture, kills, weak spots and a note.
// Monsters never defeated stay hidden.
void Game::drawBestiary() {
    int known = 0;
    for (int k : profile.bestiary) if (k > 0) ++known;
    drawTitle(T("BESTIARY"), 22.f, 28, sf::Color(235, 190, 90));
    drawText(window, F("Monsters discovered: {0} / {1}", known, ENEMY_KINDS), WIN_W / 2.f, 58.f, 13, sf::Color(200, 190, 170), true);
    const auto elems = [](int mask) {
        std::string out;
        for (int e = 0; e < ELEM_COUNT; ++e)
            if (mask & bit(static_cast<Elem>(e))) out += (out.empty() ? "" : ", ") + std::string(T(ELEM_NAMES[e]));
        return out.empty() ? std::string("-") : out;
    };
    for (int k = 0; k < REC_PER_PAGE; ++k) {
        const int i = (recPage - 1) * REC_PER_PAGE + k;
        if (i >= ENEMY_KINDS) break;
        const EnemyStats& st = ENEMIES[i];
        const int kills = profile.bestiary[i];
        const sf::FloatRect r = recCard(k);
        drawCard(window, r, false, kills > 0, kills > 0 ? st.deathColor : sf::Color(80, 70, 60));
        if (kills == 0) {
            drawText(window, "?", r.left + 44.f, r.top + 30.f, 40, sf::Color(110, 100, 90), true);
            drawText(window, "???", r.left + 96.f, r.top + 10.f, 17, sf::Color(140, 130, 120));
            drawWrapped(window, T("Defeat this monster to learn about it."), r.left + 96.f, r.top + 38.f, 12, r.width - 106.f, 14.f,
                        sf::Color(120, 115, 108), 3);
            continue;
        }
        RS rs;
        const float sc = st.boss ? 1.1f : 1.45f;
        rs.transform.translate(r.left + 46.f, r.top + 56.f - (st.boss ? 6.f : 0.f)).scale(sc, sc);
        drawEnemySprite(window, rs, static_cast<EnemyKind>(i), time + i * 0.7f);
        drawTextFit(window, F("Defeated: {0}", kills), r.left + 46.f, r.top + r.height - 18.f, 11, 84.f, sf::Color(230, 220, 200), true);
        const float tx = r.left + 96.f, tw = r.width - 104.f;
        drawTextFit(window, T(st.name), tx, r.top + 4.f, 16, tw, st.deathColor);
        drawTextFit(window, T(BESTIARY_NOTES[i]), tx, r.top + 24.f, 11, tw, sf::Color(170, 160, 150));
        drawTextFit(window, F("Weak: {0}", elems(st.weak)) + "   " + F("Resists: {0}", elems(st.resist)), tx, r.top + 40.f, 11, tw,
                    sf::Color(150, 215, 160));
        drawWrappedFit(window, T(BESTIARY_TACTICS[i]), tx, r.top + 56.f, 12, tw, r.height - 58.f, sf::Color(225, 212, 190));
    }
}

// Hero builds: for every class, the attributes to raise and a short tip on its skills and perks.
struct BuildTip { Attr first, second, third; const char* tip; };
const BuildTip BUILD_TIPS[CLASS_COUNT] = {
    {STR, CON, ATTR_COUNT, "Shield Bash makes Power Strike stun. Defend before heavy hits."},
    {DEX, CON, ATTR_COUNT, "Venom Arrow first, then Volley. Hunter's Mark hurts poisoned foes more."},
    {STR, CON, ATTR_COUNT, "Low HP gives Rage. Bloodlust heals with Frenzy; Undying saves you once."},
    {INT, CON, ATTR_COUNT, "Fireball for groups. Frost Lance freezes big hitters."},
    {DEX, CON, ATTR_COUNT, "Poison or stun first: Backstab hits them for 2.5x. Smoke Bomb saves you."},
    {INT, STR, CON, "Divine Shield first: Holy Smite then hits 1.9x and heals you."},
    {DEX, CON, ATTR_COUNT, "Still Mind, then Iaijutsu, for a sure critical. Precision adds crit."},
    {STR, CON, ATTR_COUNT, "Pierces armor: great on tough foes. Sweeping Lance clears groups."},
    {STR, INT, CON, "Runic Ward first: Arcane Edge hits 1.95x with a barrier."},
    {DEX, CON, ATTR_COUNT, "Attack for Tiger, Defend for Crane. Flowing Counter punishes big hits."},
    {INT, CON, ATTR_COUNT, "Grave Touch marks foes for Bones. Skeletons grow with Magic Power."},
    {STR, CON, ATTR_COUNT, "Attack builds Strike runes, Defend builds Guard runes. Spend them in pairs."},
};
// A longer guide for each class (Hero builds pages).
const char* const BUILD_GUIDES[CLASS_COUNT] = {
    "A safe start. Power Strike can stun, so use it on the strongest foe. Defend on warned heavy hits (blocks 80%). Rally heals and cures poison or burn.",
    "Starts with Venom Arrow, then Volley for groups. Dexterity raises damage and crit. Hunter's Mark makes poisoned foes take more damage.",
    "Gets stronger at low HP (Rage). Frenzy costs HP but hits very hard. War Cry weakens the biggest hitter. Undying saves you once.",
    "Fireball for groups, Frost Lance to freeze a big hitter. Low HP: raise Constitution early and kill healers first.",
    "Poison, stun or freeze a foe first: Backstab then hits it for 2.5x. Smoke Bomb makes foes miss most attacks for 2 turns.",
    "Use Divine Shield first: Holy Smite then hits 1.9x and heals you. Very strong against undead and demons.",
    "Use Still Mind, then Iaijutsu, for a sure critical hit. Precision perks add more crit. Good against single bosses.",
    "Skewer pierces armor: great on Golems and Titans. Sweeping Lance hits every foe in a group.",
    "Runic Ward gives a barrier; Arcane Edge then hits 1.95x. Mixes Strength and Intelligence.",
    "Attack to enter Tiger stance (more damage), Defend for Crane (more defense). Flowing Counter punishes warned big hits.",
    "Grave Touch marks foes; marked kills give Bone charges. Spend them on skeletons or Bone Ward. Skeletons grow with Magic Power.",
    "Attacks build Strike runes, Defend builds Guard runes. Rune Break spends Strike runes, Mirror Sigil spends Guard runes.",
};

// Awakened builds (Records): the awakened perk to take at levels 3, 6 and 9, and how to play.
struct AwakeBuild { int pick[3]; const char* guide; };
const AwakeBuild AWAKE_BUILDS[CLASS_COUNT] = {
    {{1, 0, 1}, "Power Strike always stuns: open with it on the biggest hitter. Crushing Blow makes it hit hard too, and Headsman finishes weak foes."},
    {{1, 1, 1}, "Volley fires 2 more arrows and the Venom Arrow poison spreads to every foe. Quick Draw readies skills a turn sooner; Deadeye adds crit damage."},
    {{1, 0, 1}, "Frenzy costs half the HP and always heals you, so use it often. Blood Hunger and Carnage keep you alive at low HP, where Rage hits hardest."},
    {{1, 0, 1}, "Fireball burns every foe and Frost Lance always freezes. Clear Mind cuts mana costs so you can cast nearly every turn."},
    {{1, 1, 1}, "Backstab always hits as if the foe were helpless. Ambush makes the first hit huge, and the poison smoke softens the rest of the group."},
    {{1, 1, 0}, "Holy Smite hits every foe and Divine Shield also heals. Aegis of Dawn starts each fight shielded; Retribution punishes big hitters."},
    {{1, 1, 1}, "Iaijutsu cuts twice. Swift Draw readies it a turn sooner, and Bushido crits plus Final Cut finish bosses fast."},
    {{1, 1, 1}, "Skewer ignores half the armor and Sweeping Lance weakens every foe it hits. Charge opens each fight with a big blow."},
    {{1, 1, 1}, "Arcane Edge leaves a small shield and Runic Ward cures ailments. Mana Blade powers your basic attacks between casts."},
    {{1, 1, 1}, "Palm Strike weakens the foe in any stance and Flowing Counter adds a shield. Iron Fist boosts basic attacks; Mirror Stance returns damage."},
    {{1, 1, 0}, "Raised skeletons stay 2 more turns. Bone Rush readies Raise Skeleton sooner, Soul Harvest heals on each kill and Bone Armor shields you."},
    {{1, 1, 1}, "Rune Break counts one extra rune. Rune Hammer boosts the attacks that build runes, and Quick Etching makes skills cheaper."},
};

void Game::drawAwakeBuilds() {
    drawTitle(T("AWAKENED BUILDS"), 22.f, 28, sf::Color(255, 210, 110));
    drawTextFit(window, F("Awakened heroes get +{0} to every attribute and pick an awakened perk at levels 3, 6 and 9.", AWAKEN_ATTR_BONUS),
                WIN_W / 2.f, 58.f, 13, 680.f, sf::Color(200, 190, 170), true);
    const bool wasAwakened = g_heroAwakened;
    for (int k = 0; k < REC_PER_PAGE; ++k) {
        const int i = (recPage - 1 - BESTIARY_PAGES - BUILD_PAGES) * REC_PER_PAGE + k;
        if (i >= CLASS_COUNT) break;
        const ClassStats& c = CLASSES[i];
        const BuildTip& b = BUILD_TIPS[i];
        const AwakeBuild& a = AWAKE_BUILDS[i];
        const bool awake = profile.awakened >> i & 1u;
        const sf::FloatRect r = recCard(k);
        drawCard(window, r, false, true, awake ? sf::Color(235, 190, 90) : sf::Color(120, 100, 70));
        RS rs;
        rs.transform.translate(r.left + 42.f, r.top + 58.f).scale(1.5f, 1.5f);
        g_heroAwakened = awake;
        drawHeroSprite(window, rs, static_cast<ClassType>(i), 0.f, false, time + i);
        g_heroAwakened = wasAwakened;
        const float tx = r.left + 86.f, tw = r.width - 94.f;
        drawTextFit(window, awake ? std::string(T(c.name)) : F("{0} (not awakened)", T(c.name)), tx, r.top + 4.f, 15, tw,
                    awake ? sf::Color(255, 215, 120) : sf::Color(190, 170, 140));
        std::string stats = std::string(T(ATTR_SHORT[b.first])) + " > " + T(ATTR_SHORT[b.second]);
        if (b.third != ATTR_COUNT) stats += std::string(" > ") + T(ATTR_SHORT[b.third]);
        drawTextFit(window, F("Raise: {0}", stats), tx, r.top + 23.f, 12, tw, sf::Color(140, 220, 150));
        std::string perks;
        for (int t = 0; t < 3; ++t) {
            if (t) perks += " > ";
            perks += T(AWAKE_PERKS[i][t][a.pick[t]].name);
        }
        const std::string perkLine = F("Perks: {0}", perks);
        float guideY = 56.f;
        if (textWidth(perkLine, 10) <= tw) drawTextFit(window, perkLine, tx, r.top + 39.f, 12, tw, sf::Color(255, 205, 120));
        else {   // long names (some languages): two lines
            drawWrapped(window, perkLine, tx, r.top + 38.f, 11, tw, 12.f, sf::Color(255, 205, 120), 2);
            guideY = 64.f;
        }
        drawWrappedFit(window, T(a.guide), tx, r.top + guideY, 12, tw, r.height - guideY - 2.f, sf::Color(205, 195, 180));
    }
}

void Game::drawBuildTips() {
    drawTitle(T("HERO BUILDS"), 22.f, 28, sf::Color(235, 190, 90));
    drawTextFit(window, F("{0} attribute points per level. Skill upgrades at levels 3, 6 and 9.", POINTS_PER_LEVEL), WIN_W / 2.f, 58.f, 13, 680.f,
                sf::Color(200, 190, 170), true);
    for (int k = 0; k < REC_PER_PAGE; ++k) {
        const int i = (recPage - 1 - BESTIARY_PAGES) * REC_PER_PAGE + k;
        if (i >= CLASS_COUNT) break;
        const ClassStats& c = CLASSES[i];
        const BuildTip& b = BUILD_TIPS[i];
        const bool open = classUnlocked(i);
        const sf::FloatRect r = recCard(k);
        drawCard(window, r, false, open, open ? c.color : sf::Color(80, 70, 60));
        RS rs;
        rs.transform.translate(r.left + 42.f, r.top + 58.f).scale(1.5f, 1.5f);
        if (!open) g_alpha = 0.45f;
        drawHeroSprite(window, rs, static_cast<ClassType>(i), 0.f, false, time + i);
        g_alpha = 1.f;
        const float tx = r.left + 86.f, tw = r.width - 94.f;
        drawTextFit(window, T(c.name), tx, r.top + 4.f, 16, tw, open ? c.color : sf::Color(150, 140, 130));
        std::string stats = std::string(T(ATTR_SHORT[b.first])) + " > " + T(ATTR_SHORT[b.second]);
        if (b.third != ATTR_COUNT) stats += std::string(" > ") + T(ATTR_SHORT[b.third]);
        drawTextFit(window, F("Raise: {0}", stats), tx, r.top + 25.f, 12, tw, sf::Color(140, 220, 150));
        drawWrappedFit(window, T(BUILD_GUIDES[i]), tx, r.top + 43.f, 12, tw, r.height - 45.f, sf::Color(205, 195, 180));
    }
}

void Game::drawRecords() {
    drawBackdrop();
    drawPanel(window, {30.f, 14.f, 740.f, 498.f});
    const int next = (recPage + 1) % REC_PAGES;
    drawButton(window, REC_PAGE, next == 0 ? T("Records") : next == 1 ? T("Bestiary") : next == 1 + BESTIARY_PAGES ? T("Hero builds")
               : next == 1 + BESTIARY_PAGES + BUILD_PAGES ? T("Awakened builds") : T("Next page"), focused(W_REC_PAGE));
    if (recPage > 0) {
        const bool awakePage = recPage > BESTIARY_PAGES + BUILD_PAGES;
        if (awakePage) drawAwakeBuilds();
        else if (recPage > BESTIARY_PAGES) drawBuildTips();
        else drawBestiary();
        drawText(window, F("Page {0} / {1}", awakePage ? recPage - BESTIARY_PAGES - BUILD_PAGES : recPage > BESTIARY_PAGES ? recPage - BESTIARY_PAGES : recPage,
                           awakePage ? AWAKE_BUILD_PAGES : recPage > BESTIARY_PAGES ? BUILD_PAGES : BESTIARY_PAGES), WIN_W / 2.f, 444.f, 12, sf::Color(190, 175, 150), true);
        drawButton(window, REC_BACK, T("Back"), focused(W_REC_BACK));
        return;
    }
    drawTitle(T("RECORDS"), 22.f, 28, sf::Color(235, 190, 90));
    // achievements, two columns
    drawText(window, T("Achievements"), 50.f, 64.f, 16, sf::Color(230, 190, 90));
    for (int i = 0; i < ACH_DAILY; ++i) {
        const bool got = profile.ach >> i & 1u;
        const float x = 50.f + (i % 2) * 175.f, y = 88.f + (i / 2) * 58.f;
        const sf::FloatRect r(x, y, 168.f, 52.f);
        drawCard(window, r, false, true, got ? sf::Color(220, 180, 80) : sf::Color(80, 70, 60));
        drawTextFit(window, T(ACHIEVEMENTS[i].name), x + 8.f, y + 4.f, 13, 152.f,
                    got ? sf::Color(255, 215, 100) : sf::Color(130, 125, 120));
        drawWrapped(window, T(ACHIEVEMENTS[i].desc), x + 8.f, y + 22.f, 10, 152.f, 12.f,
                    got ? sf::Color(210, 200, 185) : sf::Color(110, 105, 100), 2);
    }
    // high scores
    drawText(window, T("High scores"), 420.f, 64.f, 16, sf::Color(230, 190, 90));
    if (profile.scores.empty())
        drawText(window, T("No runs yet."), 420.f, 92.f, 13, sf::Color(150, 145, 140));
    for (int i = 0; i < static_cast<int>(profile.scores.size()); ++i) {
        const ScoreEntry& s = profile.scores[i];
        const float y = 90.f + i * 40.f;
        drawText(window, std::to_string(i + 1) + ".", 420.f, y, 15, sf::Color(200, 190, 170));
        drawText(window, std::to_string(s.score), 446.f, y, 15, s.won ? sf::Color(255, 215, 90) : sf::Color::White);
        const std::string line = std::string(T(CLASSES[s.cls].name)) + "  " + F("Lv {0}", s.level) + "  " +
                                 F("Depth {0}", s.depth) + "  " + diffLabel(s.diff, s.curse) + "  " + T(MODE_NAMES[s.mode]) +
                                 (s.won ? std::string("  ") + T("WON") : "");
        drawTextFit(window, line, 446.f, y + 18.f, 11, 300.f, sf::Color(170, 165, 155));
    }
    drawText(window, F("Elite monsters defeated: {0}", profile.eliteKills), 420.f, 420.f, 12, sf::Color(170, 165, 155));
    if (profile.curseUnlocked > 0)
        drawText(window, F("Highest curse unlocked: {0} / {1}", profile.curseUnlocked, MAX_CURSE), 420.f, 438.f, 12,
                 sf::Color(200, 140, 255));
    drawButton(window, REC_BACK, T("Back"), focused(W_REC_BACK));
}

// Short "+3 Attack, +5% Crit" summary of an item.
static std::string itemStats(const Item& it) {
    std::string s;
    for (int k = 0; k < STAT_COUNT; ++k) {
        if (!it.stat[k]) continue;
        if (!s.empty()) s += ", ";
        s += "+" + std::to_string(it.stat[k]) + (k == ST_CRIT || k == ST_DODGE ? "% " : " ") + T(STAT_NAMES[k]);
    }
    return s;
}

void Game::drawItemCard(const Item& it, sf::FloatRect r, bool focus, const Item* compare) {
    drawCard(window, r, focus, true, it.valid() ? shade(RARITY_COLORS[it.rarity], -60) : sf::Color(80, 70, 60));
    if (!it.valid()) {
        drawText(window, T("(empty)"), r.left + r.width / 2.f, r.top + r.height / 2.f - 9.f, 13, sf::Color(120, 115, 110), true);
        return;
    }
    const sf::Color rc = RARITY_COLORS[it.rarity];
    const ArtPic* ic = g_art.iconPic(itemIcon(it));
    if (ic) drawIcon(window, *ic, {r.left + r.width - 15.f, r.top + 13.f}, 22.f);
    drawTextFit(window, T(itemName(it)), r.left + 8.f, r.top + 4.f, 14, r.width - (ic ? 36.f : 16.f), rc);
    int line = 0;
    for (int k = 0; k < STAT_COUNT && line < 4; ++k) {
        if (!it.stat[k]) continue;
        const int diffv = compare && compare->valid() ? it.stat[k] - compare->stat[k] : 0;
        std::string s = "+" + std::to_string(it.stat[k]) + (k == ST_CRIT || k == ST_DODGE ? "% " : " ") + T(STAT_NAMES[k]);
        const float y = r.top + 22.f + (line / 2) * 15.f;
        const float x = r.left + 8.f + (line % 2) * (r.width / 2.f - 4.f);
        drawTextFit(window, s, x, y, 11, r.width / 2.f - 10.f,
                    compare && compare->valid() ? (diffv > 0 ? sf::Color(130, 255, 140) : diffv < 0 ? sf::Color(255, 140, 120)
                                                                                                    : sf::Color(220, 215, 205))
                                                : sf::Color(220, 215, 205));
        ++line;
    }
    (void)compare;
}

// Floating panel next to an item: full stats and how it compares with what is equipped.
void Game::drawItemTooltip(const Item& it, float x, float y, const Item* compare) {
    if (!it.valid()) return;
    const float w = 250.f, h = 140.f;
    x = std::clamp(x, 10.f, WIN_W - w - 10.f);
    y = std::clamp(y, 10.f, WIN_H - h - 10.f);
    drawPanel(window, {x, y, w, h}, sf::Color(20, 16, 20, 245), RARITY_COLORS[it.rarity]);
    drawTextFit(window, T(itemName(it)), x + 10.f, y + 8.f, 15, w - 20.f, RARITY_COLORS[it.rarity]);
    drawText(window, F("{0} {1}", T(RARITY_NAMES[it.rarity]), T(SLOT_NAMES[it.slot])), x + 10.f, y + 28.f, 11,
             sf::Color(170, 165, 155));
    float ly = y + 46.f;
    for (int k = 0; k < STAT_COUNT; ++k) {
        const int cur = compare && compare->valid() ? compare->stat[k] : 0;
        if (!it.stat[k] && !cur) continue;
        drawText(window, T(STAT_NAMES[k]), x + 10.f, ly, 12, sf::Color(210, 205, 195));
        drawText(window, std::to_string(it.stat[k]), x + 150.f, ly, 12, sf::Color::White);
        const int d = it.stat[k] - cur;
        if (compare && d != 0)
            drawText(window, (d > 0 ? "+" : "") + std::to_string(d), x + 190.f, ly, 12,
                     d > 0 ? sf::Color(130, 255, 140) : sf::Color(255, 130, 110));
        ly += 15.f;
        if (ly > y + h - 22.f) break;
    }
    drawText(window, F("Value: {0} gold", itemValue(it)), x + 10.f, y + h - 20.f, 11, sf::Color(255, 215, 80));
}

void Game::drawCharacter() {
    drawExploration();
    drawHUD();
    dimScreen(150);
    const sf::FloatRect P = CHAR_PANEL;
    drawPanel(window, P, sf::Color(26, 20, 24, 245));
    drawTitle(charLevelUp ? T("LEVEL UP!") : T("CHARACTER"), P.top + 8.f, 26, sf::Color(255, 210, 90));
    const char* tabs[3] = {"Attributes", "Equipment", "Skills"};
    for (int i = 0; i < 3; ++i) {
        const sf::FloatRect r = charTabRect(i);
        const bool sel = charTab == i;
        drawButton(window, r, T(tabs[i]), focused(W_TAB + i) || sel, true, "", 14);
        if (sel) window.draw(rect({r.width - 10.f, 3.f}, sf::Color(255, 215, 120), {r.left + r.width / 2.f, r.top + r.height + 3.f}));
    }
    drawTextRight(window, std::string(T(info().name)) + "  " + F("Lv {0}", hero.level), P.left + P.width - 24.f, P.top + 62.f,
                  15, info().color);
    const bool mage = info().usesMana;

    if (charTab == 0) {
        const int left = hero.statPoints - pendingTotal();
        drawText(window, F("Points to spend: {0}", left), P.left + 24.f, P.top + 86.f, 15,
                 left > 0 ? sf::Color(255, 215, 90) : sf::Color(170, 165, 160));
        const bool dexW = info().dexWeapon;
        const std::string effects[ATTR_COUNT] = {
            dexW ? T("+1 Attack") : T("+2 Attack"),
            dexW ? T("+2 Attack, +1% crit, +0.5% dodge") : T("+0.5 Attack, +1% crit, +0.5% dodge"),
            mage ? T("+2 Magic, +5 Mana, +0.5 Magic Res") : T("+2 Magic, +0.5 Magic Res"),
            mage ? T("+8 HP, +0.5 Defense") : T("+8 HP, +3 Stamina, +0.5 Defense")};
        for (int i = 0; i < ATTR_COUNT; ++i) {
            const float y = charMinus(i).top;
            drawText(window, T(ATTR_NAMES[i]), P.left + 24.f, y - 2.f, 17, sf::Color(235, 225, 210));
            drawTextFit(window, effects[i], P.left + 24.f, y + 20.f, 11, 300.f, sf::Color(165, 160, 150));
            drawButton(window, charMinus(i), "-", focused(W_MINUS + i), pending[i] > 0, "", 22);
            const int v = hero.attr[i] + pending[i];
            drawText(window, std::to_string(v), charMinus(i).left + 57.f, y + 5.f, 20,
                     pending[i] > 0 ? sf::Color(120, 255, 140) : sf::Color::White, true);
            drawButton(window, charPlus(i), "+", focused(W_PLUS + i), left > 0, "", 22);
        }
        Hero preview = hero;
        for (int i = 0; i < ATTR_COUNT; ++i) preview.attr[i] += pending[i];
        deriveStats(preview);
        const float cx = 520.f;
        drawText(window, T("Stats"), cx, P.top + 86.f, 15, sf::Color(230, 190, 90));
        struct Row { const char* name; int now, next; const char* suffix; };
        const Row rows[] = {
            {"Health", hero.maxHp, preview.maxHp, ""},
            {mage ? "Mana" : "Stamina", hero.maxMp, preview.maxMp, ""},
            {"Attack Power", hero.atk, preview.atk, ""},
            {"Magic Power", hero.mag, preview.mag, ""},
            {"Defense", hero.def, preview.def, ""},
            {"Magic Res", hero.mr, preview.mr, ""},
            {"Crit", hero.crit, preview.crit, "%"},
            {"Dodge", hero.dodge, preview.dodge, "%"},
        };
        float ry = P.top + 112.f;
        for (const Row& r : rows) {
            drawTextFit(window, T(r.name), cx, ry, 13, 115.f, sf::Color(190, 185, 175));
            drawText(window, std::to_string(r.next) + r.suffix, cx + 122.f, ry, 13,
                     r.next > r.now ? sf::Color(120, 255, 140) : sf::Color::White);
            if (r.next > r.now) drawText(window, "+" + std::to_string(r.next - r.now), cx + 162.f, ry, 12, sf::Color(120, 255, 140));
            ry += 24.f;
        }
        drawText(window, F("Gold: {0}", hero.gold), cx, ry + 8.f, 13, sf::Color(255, 215, 80));
        drawButton(window, CHAR_RESET, T("Undo"), focused(W_CH_RESET), pendingTotal() > 0, "", 14);
        drawButton(window, CHAR_OK, pendingTotal() > 0 ? T("Confirm") : T("Close"), focused(W_CH_OK), true, "", 14);
    } else if (charTab == 1) {
        for (int s = 0; s < SLOT_COUNT; ++s) {
            const sf::FloatRect r = equipRect(s);
            drawText(window, T(SLOT_NAMES[s]), r.left, r.top - 14.f, 11, sf::Color(200, 170, 110));
            drawItemCard(hero.equip[s], {r.left, r.top, r.width, r.height - 8.f}, focused(W_EQUIP + s), nullptr);
        }
        drawText(window, F("Bag ({0}/{1})", static_cast<int>(hero.bag.size()), BAG_SIZE), 380.f, 82.f, 13, sf::Color(200, 170, 110));
        for (int i = 0; i < BAG_SIZE; ++i) {
            const sf::FloatRect r = bagRect(i);
            if (i < static_cast<int>(hero.bag.size()))
                drawItemCard(hero.bag[i], r, focused(W_BAG + i), &hero.equip[hero.bag[i].slot]);
            else
                drawCard(window, r, false, true, sf::Color(60, 52, 45));
        }
        const bool tip = (focusId >= W_BAG && focusId < W_BAG + static_cast<int>(hero.bag.size())) ||
                         (focusId >= W_EQUIP && focusId < W_EQUIP + SLOT_COUNT && hero.equip[focusId - W_EQUIP].valid());
        if (!tip) {
            drawWrapped(window, T("Click or Enter: equip.  Right-click or Delete: drop.  Green stats are better than what you wear."),
                        60.f, 370.f, 11, 300.f, 14.f, sf::Color(160, 155, 150), 3);
            drawText(window, F("Potions {0}   Ethers {1}   Bombs {2}", hero.cons[C_POTION], hero.cons[C_ETHER], hero.cons[C_BOMB]),
                     60.f, 420.f, 12, sf::Color(220, 215, 205));
        }
        // drink a potion without leaving the screen; HP is shown on the button's left
        const bool canDrink = hero.cons[C_POTION] > 0 && hero.hp < hero.maxHp;
        drawButton(window, CHAR_POTION, F("Drink Potion ({0})", hero.cons[C_POTION]), focused(W_CH_POTION), canDrink, "", 14);
        drawTextRight(window, F("HP {0}/{1}", hero.hp, hero.maxHp), CHAR_POTION.left - 10.f, CHAR_POTION.top + 9.f, 15,
                      hero.hp < hero.maxHp ? sf::Color(255, 140, 120) : sf::Color(120, 255, 140));
        if (profile.barUnlocked && !kingActive)
            drawButton(window, CHAR_STASH, stashSend ? F("Send to bar: ON ({0}/{1})", stashCount(), stashSlots())
                                                     : F("Send to bar: off ({0}/{1})", stashCount(), stashSlots()),
                       focused(W_CH_STASH) || stashSend, true, "", 12);
        drawButton(window, CHAR_CLOSE, T("Close"), focused(W_CH_OK), true, "", 14);
        if (focusId >= W_BAG && focusId < W_BAG + static_cast<int>(hero.bag.size())) {
            const Item& it = hero.bag[focusId - W_BAG];
            drawItemTooltip(it, 60.f, 362.f, &hero.equip[it.slot]);
        } else if (focusId >= W_EQUIP && focusId < W_EQUIP + SLOT_COUNT) {
            drawItemTooltip(hero.equip[focusId - W_EQUIP], 60.f, 362.f, nullptr);
        }
    } else {
        const float physCrit = heroCritMultiplier(false);
        const int hybridPower = (heroAttackPower() + heroSpellPower()) / 2;
        const std::string power = hero.cls == ClassType::Paladin || hero.cls == ClassType::Spellblade
            ? F("Attack {0}  /  Magic {1}  /  Hybrid {2}", heroAttackPower(), heroSpellPower(), hybridPower)
            : F("Attack {0}  /  Magic {1}", heroAttackPower(), heroSpellPower());
        const std::string crit = F("{0}% crit chance  /  {1}% physical, 150% magic crit damage",
                                   hero.crit, static_cast<int>(std::round(physCrit * 100.f)));
        drawTextFit(window, power + "    " + crit, 60.f, 186.f, 11, 680.f, sf::Color(180, 174, 163));   // above the "Level 3" label
        for (int i = 0; i < 2; ++i) {
            const SkillDef& sk = info().skills[i];
            const float y = 89.f + i * 48.f;
            drawText(window, T(sk.name), 60.f, y, 15, sf::Color(255, 215, 140));
            drawText(window, F("({0} {1}, cooldown {2})", skillCost(i), T(resName()), skillCooldown(i)), 62.f + textWidth(T(sk.name), 15) + 8.f,
                     y + 2.f, 11, sf::Color(170, 165, 155));
            drawWrapped(window, T(sk.desc), 60.f, y + 20.f, 12, 680.f, 13.f, sf::Color(215, 210, 200), 2);
        }
        for (int t = 0; t < PERK_TIERS; ++t) {
            const std::string lvl = F("Level {0}", PERK_LEVELS[t]);
            drawText(window, lvl, 60.f, perkViewRect(t, 0).top - 14.f, 11, sf::Color(200, 170, 110));
            if (awakeActive()) {   // this tier's awakened perk (or the two options), next to the level label
                const float ax = 60.f + textWidth(lvl, 11) + 14.f;
                const int ch = hero.aperk[t];
                const std::string line = ch >= 0 ? F("Awakened perk: {0}", awakePerkText(t, ch))
                                                 : F("Awakened perk: {0} or {1}", T(AWAKE_PERKS[static_cast<int>(hero.cls)][t][0].name),
                                                     T(AWAKE_PERKS[static_cast<int>(hero.cls)][t][1].name));
                drawTextFit(window, line, ax, perkViewRect(t, 0).top - 14.f, 11, 740.f - ax,
                            ch >= 0 ? sf::Color(255, 215, 110) : sf::Color(150, 130, 90));
            }
            for (int c = 0; c < 2; ++c) {
                const sf::FloatRect r = perkViewRect(t, c);
                const bool chosen = hero.perk[t] == c;
                const bool locked = hero.perk[t] < 0;
                drawCard(window, r, focused(W_PERKVIEW + t * 2 + c), true,
                         chosen ? sf::Color(255, 210, 90) : sf::Color(80, 70, 60));
                const PerkDef& p = info().perks[t][c];
                drawTextFit(window, T(p.name), r.left + 10.f, r.top + 6.f, 14, r.width - 20.f,
                            chosen ? sf::Color(255, 215, 100) : locked ? sf::Color(200, 190, 175) : sf::Color(120, 115, 110));
                drawWrapped(window, T(p.desc), r.left + 10.f, r.top + 26.f, 11, r.width - 20.f, 13.f,
                            chosen || locked ? sf::Color(200, 195, 185) : sf::Color(110, 105, 100), 3);
            }
        }
        drawWrapped(window, std::string(T("Passive")) + ": " + T(info().passive), 60.f, 456.f, 11, CHAR_CLOSE.left - 72.f, 13.f,
                    sf::Color(170, 165, 155), 3);   // long passives wrap instead of running under Close
        drawButton(window, CHAR_CLOSE, T("Close"), focused(W_CH_OK), true, "", 14);
    }
}

void Game::drawPerkChoice() {
    drawExploration();
    drawHUD();
    dimScreen(170);
    if (perkAwake) {   // the awakened perk for this tier, picked after the normal one
        drawTitle(T("AWAKENED PERK"), 60.f, 32, sf::Color(255, 225, 120));
        drawText(window, F("Level {0}: your awakened power grows. Choose one perk.", PERK_LEVELS[perkTier]), WIN_W / 2.f, 110.f, 15,
                 sf::Color(230, 215, 170), true);
    } else {
        drawTitle(T("SKILL UPGRADE"), 60.f, 32, sf::Color(255, 210, 90));
        drawText(window, F("Level {0}: choose one upgrade. The choice is permanent.", PERK_LEVELS[perkTier]), WIN_W / 2.f, 110.f, 15,
                 sf::Color(210, 200, 185), true);
    }
    for (int c = 0; c < 2; ++c) {
        const sf::FloatRect r = perkCard(c);
        const bool foc = focused(W_PERK + c);
        drawCard(window, r, foc, true, perkAwake ? sf::Color(255, 215, 110) : sf::Color(200, 160, 80));
        std::string name, desc;
        if (perkAwake) {
            const std::string full = awakePerkText(perkTier, c);
            const std::size_t cut = full.find(" - ");
            name = full.substr(0, cut);
            desc = cut == std::string::npos ? std::string() : full.substr(cut + 3);
        } else {
            name = T(info().perks[perkTier][c].name);
            desc = T(info().perks[perkTier][c].desc);
        }
        RS rs;
        rs.transform.translate(r.left + r.width / 2.f, r.top + 60.f).scale(1.6f, 1.6f);
        g_heroSkillPose = c == 1;
        drawHeroSprite(window, rs, hero.cls, 0.f, false, time + c, false, c == 0 ? Pose::Swing : Pose::Cast,
                       foc ? std::fmod(time, 1.f) : 0.f);
        drawTextFit(window, std::to_string(c + 1) + ") " + name, r.left + r.width / 2.f, r.top + 110.f, 20, r.width - 20.f,
                    foc ? sf::Color(255, 220, 120) : sf::Color(240, 220, 180), true);
        g_heroSkillPose = false;
        drawWrapped(window, desc, r.left + 18.f, r.top + 145.f, 14, r.width - 36.f, 18.f, sf::Color(215, 210, 200), 4);
    }
    if (!perkAwake && awakePerkPending(perkTier)) {   // tell awakened heroes a second pick follows
        sf::RectangleShape plate({720.f, 28.f});
        plate.setPosition(WIN_W / 2.f - 360.f, 397.f);
        plate.setFillColor(sf::Color(20, 14, 10, 230));
        plate.setOutlineThickness(1.f);
        plate.setOutlineColor(sf::Color(200, 160, 80));
        window.draw(plate);
        drawTextFit(window, T("Next: choose your awakened perk."), WIN_W / 2.f, 402.f, 16, 700.f, sf::Color(255, 215, 110), true);
    }
}

// Little symbols for the map's room types.
void Game::drawNodeIcon(NodeType t, sf::Vector2f c, float s, bool lit) {
    RS rs;
    rs.transform.translate(c).scale(s, s);
    const sf::Color glow = lit ? sf::Color(255, 210, 120, 60) : sf::Color(255, 210, 120, 20);
    window.draw(circ(22.f, glow, {0.f, 0.f}), RS(sf::BlendAdd).transform * rs.transform);
    if (t == NodeType::Cursed) {
        // the elite icon, bathed in purple curse light
        window.draw(circ(26.f, sf::Color(170, 70, 255, lit ? 90 : 40), {0.f, 0.f}), RS(sf::BlendAdd).transform * rs.transform);
        if (const ArtPic* p = g_art.nodePic(NodeType::Elite)) {
            drawIcon(window, *p, c, 46.f * s, lit ? sf::Color(225, 160, 255) : sf::Color(175, 130, 205));
            return;
        }
    }
    if (const ArtPic* p = g_art.nodePic(t)) {
        drawIcon(window, *p, c, 46.f * s, lit ? sf::Color::White : sf::Color(200, 195, 190));
        return;
    }
    switch (t) {
        case NodeType::Fight:
            window.draw(seg({-12.f, 12.f}, {12.f, -12.f}, 3.f, sf::Color(220, 220, 230)), rs);
            window.draw(seg({12.f, 12.f}, {-12.f, -12.f}, 3.f, sf::Color(220, 220, 230)), rs);
            window.draw(seg({-14.f, 6.f}, {-6.f, 14.f}, 3.f, sf::Color(150, 100, 50)), rs);
            window.draw(seg({14.f, 6.f}, {6.f, 14.f}, 3.f, sf::Color(150, 100, 50)), rs);
            break;
        case NodeType::Elite:
        case NodeType::Cursed: {
            RS r2 = rs;
            r2.transform.scale(0.8f, 0.8f);
            drawEnemySprite(window, r2, EnemyKind::Skeleton, time, false);
            window.draw(poly({{-10.f, -22.f}, {-6.f, -30.f}, {0.f, -24.f}, {6.f, -30.f}, {10.f, -22.f}}, sf::Color(255, 200, 60)), rs);
            break;
        }
        case NodeType::Shop: {
            RS r2 = rs;
            r2.transform.scale(-0.8f, 0.8f);
            drawMerchant(window, r2, time);
            break;
        }
        case NodeType::Rest: {
            RS r2 = rs;
            r2.transform.translate(0.f, 6.f);
            drawCampfire(window, r2, time, false);
            break;
        }
        case NodeType::Treasure: {
            drawChest(window, rs, time, false);
            break;
        }
        case NodeType::Altar:
            drawCursedAltar(window, rs, time, false);
            break;
        case NodeType::Mystery:
            drawText(window, "?", c.x, c.y - 18.f * s, static_cast<unsigned>(29.f * s), sf::Color(209, 165, 255), true);
            break;
        case NodeType::Passage:
            window.draw(poly({{-13.f, 14.f}, {-13.f, -4.f}, {-6.f, -15.f}, {6.f, -15.f}, {13.f, -4.f}, {13.f, 14.f}},
                             sf::Color(71, 45, 87), sf::Color(179, 130, 207), 2.f), rs);
            break;
        case NodeType::Boss: {
            RS r2 = rs;
            r2.transform.scale(0.7f, 0.7f);
            drawEnemySprite(window, r2, bossAtDepth(depth + 1), time, false);
            break;
        }
    }
}

void Game::drawMap() {
    drawBackdrop();
    drawTitle(F("Depth {0}", depth + 1), 26.f, 32, sf::Color(235, 190, 90));
    drawText(window, T("Choose your path"), WIN_W / 2.f, 72.f, 16, sf::Color(200, 195, 190), true);
    // the path so far, as a line of small icons
    const int shown = std::min(static_cast<int>(path.size()), 12);
    const int first = static_cast<int>(path.size()) - shown;
    const float spacing = 52.f, x0 = WIN_W / 2.f - (shown - 1) * spacing / 2.f;
    for (int i = 0; i < shown; ++i) {
        const sf::Vector2f c(x0 + i * spacing, 140.f);
        if (i > 0) window.draw(seg(c - sf::Vector2f(spacing - 14.f, 0.f), c - sf::Vector2f(14.f, 0.f), 2.f, sf::Color(120, 95, 60)));
        window.draw(circ(14.f, sf::Color(40, 30, 28), c, sf::Color(150, 115, 65), 1.5f));
        drawNodeIcon(static_cast<NodeType>(path[first + i]), c, 0.5f, false);
    }
    if (shown > 0) {
        const sf::Vector2f last(x0 + (shown - 1) * spacing, 160.f);
        window.draw(poly({last, last + sf::Vector2f(-6.f, 10.f), last + sf::Vector2f(6.f, 10.f)}, sf::Color(255, 215, 120)));
    }
    const int n = static_cast<int>(options.size());
    for (int i = 0; i < n; ++i) {
        const sf::FloatRect r = nodeCard(i, n);
        const bool foc = focused(W_NODE + i);
        const sf::Vector2f top(r.left + r.width / 2.f, r.top);
        window.draw(seg({WIN_W / 2.f, 178.f}, top, foc ? 3.f : 2.f, foc ? sf::Color(255, 215, 120) : sf::Color(110, 85, 55)));
        const NodeType original = options[i].type;
        const NodeType t = hero.passage && (original == NodeType::Fight || original == NodeType::Elite)
                           ? NodeType::Passage : original;
        drawCard(window, r, foc, true, t == NodeType::Boss     ? sf::Color(200, 70, 60)
                                       : t == NodeType::Elite  ? sf::Color(220, 170, 60)
                                       : t == NodeType::Cursed ? sf::Color(175, 90, 235)
                                                               : sf::Color(150, 115, 65));
        drawNodeIcon(t, {r.left + r.width / 2.f, r.top + 48.f}, foc ? 1.25f + 0.05f * std::sin(time * 6.f) : 1.1f, foc);
        const bool dragonTrial = t == NodeType::Boss && hero.altarTrial == AltarTrial::Dragons &&
                                 bossAtDepth(depth + 1) == EnemyKind::Dragon;
        const char* name = dragonTrial ? "Three Red Dragons" : NODE_NAMES[static_cast<int>(t)];
        drawTextFit(window, std::to_string(i + 1) + ") " + T(name), r.left + r.width / 2.f, r.top + 86.f,
                    17, r.width - 16.f, sf::Color(255, 220, 160), true);
        drawTextFit(window, T(THEMES[options[i].theme].name), r.left + r.width / 2.f, r.top + 108.f, 11, r.width - 16.f,
                    sf::Color(170, 160, 150), true);
        const bool awakened = awakenedEncounter(t, depth + 1) > 0;
        if (awakened)
            drawTextFit(window, T("Awakened encounter"), r.left + r.width / 2.f, r.top + 9.f, 11,
                        r.width - 16.f, sf::Color(220, 156, 249), true);
        const char* desc = dragonTrial ? "Guaranteed Legendary gear if you win." : NODE_DESCS[static_cast<int>(t)];
        drawWrapped(window, T(desc), r.left + 10.f, r.top + 124.f, 10, r.width - 20.f, 12.f,
                    sf::Color(200, 195, 185), 3);
    }
    for (int next = depth + 1; next <= hero.oracleUntil; ++next) {
        std::string doors;
        for (const MapNode& door : planOptionsAt(next)) {
            if (!doors.empty()) doors += " / ";
            doors += T(NODE_NAMES[static_cast<int>(door.type)]);
        }
        drawTextFit(window, F("Depth {0}: {1}", next, doors), WIN_W / 2.f, 189.f + 20.f * (next - depth - 1), 13,
                    690.f, sf::Color(220, 168, 238), true);
    }
    drawText(window, F("HP {0}/{1}   {2} gold   Potions {3}", hero.hp, hero.maxHp, hero.gold, hero.cons[C_POTION]), WIN_W / 2.f,
             440.f, 14, sf::Color(220, 215, 205), true);
    if (!endless())
        drawText(window, F("The Demon Queen waits at depth {0}.", queenDepth()), WIN_W / 2.f, 464.f, 12, sf::Color(170, 140, 200), true);
    else
        drawText(window, F("Score so far: {0}", runScore(false)), WIN_W / 2.f, 464.f, 12, sf::Color(200, 170, 90), true);
}

void Game::drawShop() {
    drawExploration();
    drawHUD();
    dimScreen(170);
    drawPanel(window, {40.f, 14.f, 720.f, 492.f});
    drawTitle(T("MERCHANT"), 22.f, 28, sf::Color(235, 190, 90));
    drawText(window, F("{0} gold", hero.gold), 60.f, 64.f, 16, sf::Color(255, 215, 80));
    for (int i = 0; i < 4 + static_cast<int>(shopItems.size()); ++i) {
        const sf::FloatRect r = shopGood(i);
        const bool foc = focused(W_BUY + i);
        std::string name, desc;
        const int price = shopPrice(i);
        sf::Color nc(240, 230, 210);
        bool sold = false;
        if (i < CONS_COUNT) {
            name = T(CONS_NAMES[i]);
            desc = i == C_POTION ? F("Heals {0} HP", potionHeal()) : i == C_ETHER ? F("Restores 30 {0}", T(resName()))
                                                                                  : F("{0} fire damage to all foes", 22 + depth * 4);
            desc += "  " + F("(you have {0})", hero.cons[i]);
        } else if (i == 3) {
            name = T("Scroll of Forgetting");
            desc = T("Get back every attribute point you spent");
            sold = shopBought[3];
        } else {
            const Item& it = shopItems[i - 4];
            name = T(itemName(it));
            desc = itemStats(it);
            nc = RARITY_COLORS[it.rarity];
            sold = shopBought[i];
        }
        const bool afford = hero.gold >= price && !sold;
        drawCard(window, r, foc, afford);
        const ArtPic* ic = g_art.iconPic(i < CONS_COUNT ? ICON_POTION + i : i == 3 ? ICON_SCROLL : itemIcon(shopItems[i - 4]));
        const float tx = ic ? 40.f : 10.f;
        if (ic) drawIcon(window, *ic, {r.left + 21.f, r.top + r.height / 2.f}, std::min(30.f, r.height - 6.f),
                         sold ? sf::Color(110, 110, 110, 160) : sf::Color::White);
        drawTextFit(window, name, r.left + tx, r.top + 4.f, 14, r.width - 80.f - tx, sold ? sf::Color(120, 115, 110) : nc);
        drawTextFit(window, desc, r.left + tx, r.top + 24.f, 11, r.width - 80.f - tx, sf::Color(190, 185, 175));
        drawTextRight(window, sold ? std::string(T("SOLD")) : F("{0} g", price), r.left + r.width - 10.f, r.top + 12.f, 15,
                      sold ? sf::Color(150, 145, 140) : afford ? sf::Color(255, 215, 80) : sf::Color(200, 100, 90));
    }
    drawText(window, F("Sell (your bag {0}/{1})", static_cast<int>(hero.bag.size()), BAG_SIZE), 420.f, 70.f, 13,
             sf::Color(200, 170, 110));
    if (hero.bag.empty()) drawText(window, T("Nothing to sell."), 420.f, 96.f, 12, sf::Color(140, 135, 130));
    for (int i = 0; i < static_cast<int>(hero.bag.size()); ++i) {
        const sf::FloatRect r = shopBag(i);
        const Item& it = hero.bag[i];
        drawCard(window, r, focused(W_SELL + i));
        drawTextFit(window, T(itemName(it)), r.left + 10.f, r.top + 3.f, 13, r.width - 80.f, RARITY_COLORS[it.rarity]);
        drawTextFit(window, itemStats(it), r.left + 10.f, r.top + 21.f, 10, r.width - 80.f, sf::Color(180, 175, 165));
        drawTextRight(window, "+" + F("{0} g", itemValue(it) * 2 / 5), r.left + r.width - 10.f, r.top + 11.f, 14,
                      sf::Color(255, 215, 80));
    }
    drawButton(window, SHOP_LEAVE, T("Leave"), focused(W_SHOP_LEAVE));
    if (focusId >= W_BUY + 4 && focusId < W_BUY + 4 + static_cast<int>(shopItems.size())) {
        const Item& it = shopItems[focusId - W_BUY - 4];
        drawItemTooltip(it, 410.f, shopGood(focusId - W_BUY).top - 20.f, &hero.equip[it.slot]);
    }
    drawText(window, T("Items you buy go to your bag. Equip them from the character screen (C)."), 60.f, 470.f, 11,
             sf::Color(160, 155, 150));
}

void Game::drawRest() {
    drawExploration();
    drawHUD();
    dimScreen(160);
    drawTitle(T("CAMPFIRE"), 90.f, 32, sf::Color(255, 190, 100));
    drawText(window, T("The fire is warm. You can only do one thing here."), WIN_W / 2.f, 136.f, 15, sf::Color(210, 200, 185), true);
    const std::string titles[2] = {T("Rest"), T("Train")};
    const std::string descs[2] = {F("Heal {0} HP ({1}%)", restHeal(), cursed(CU_REST) ? 30 : 40), T("Gain 2 attribute points")};
    for (int i = 0; i < 2; ++i) {
        const sf::FloatRect r = restCard(i);
        const bool foc = focused(W_REST + i);
        drawCard(window, r, foc, true, sf::Color(200, 140, 70));
        RS rs;
        rs.transform.translate(r.left + r.width / 2.f, r.top + 64.f).scale(1.8f, 1.8f);
        if (i == 0) drawCampfire(window, rs, time);
        else drawHeroSprite(window, rs, hero.cls, 0.f, false, time, false, Pose::Swing, std::fmod(time * 0.8f, 1.f));
        drawText(window, std::to_string(i + 1) + ") " + titles[i], r.left + r.width / 2.f, r.top + 110.f, 20,
                 foc ? sf::Color(255, 220, 120) : sf::Color(240, 220, 180), true);
        drawTextFit(window, descs[i], r.left + r.width / 2.f, r.top + 142.f, 13, r.width - 20.f, sf::Color(210, 205, 195), true);
    }
    {
        const sf::FloatRect r = restCard(2);
        const bool foc = focused(W_SMITH_OPEN);
        drawCard(window, r, foc, true, sf::Color(200, 140, 70));
        RS rs;
        rs.transform.translate(r.left + r.width / 2.f, r.top + 64.f).scale(1.6f, 1.6f);
        drawBlacksmithArt(window, rs, time);
        drawText(window, std::string("3) ") + T("Blacksmith"), r.left + r.width / 2.f, r.top + 110.f, 20,
                 foc ? sf::Color(255, 220, 120) : sf::Color(240, 220, 180), true);
        drawTextFit(window, T("Upgrade one item"), r.left + r.width / 2.f, r.top + 142.f, 13, r.width - 20.f, sf::Color(210, 205, 195), true);
    }
    drawButton(window, REST_LEAVE, T("Leave"), focused(W_REST_LEAVE), true, "", 14);
    drawMercStrip();
}

void Game::drawBlacksmith() {
    drawExploration();
    drawHUD();
    dimScreen(180);
    drawTitle(T("Blacksmith"), 20.f, 28, sf::Color(240, 192, 112));
    drawText(window, T("Upgrade one item at this campfire."), WIN_W / 2.f, 53.f, 13, sf::Color(225, 205, 180), true);
    {
        RS rs;
        rs.transform.translate(680.f, 72.f - 18.f * 1.5f).scale(1.5f, 1.5f);
        drawBlacksmithArt(window, rs, time);
    }
    for (int row = 0, shown = 0; row < SLOT_COUNT + static_cast<int>(hero.bag.size()); ++row) {
        const Item& item = *smithItem(row);
        if (!item.valid()) continue;
        const auto r = smithCard(shown++);
        const bool upgradeable = item.rarity < R_EPIC;
        const std::string price = upgradeable ? F("{0} g", smithPrice(item)) : T("Maximum rarity");
        drawCard(window, r, focused(W_SMITH + row), upgradeable && hero.gold >= smithPrice(item), RARITY_COLORS[item.rarity]);
        drawTextFit(window, T(itemName(item)), r.left + 9.f, r.top + 4.f, 14, r.width - 100.f, RARITY_COLORS[item.rarity]);
        drawTextRight(window, price, r.left + r.width - 9.f, r.top + 4.f, 12, sf::Color(230, 191, 115));
        drawText(window, T(row < SLOT_COUNT ? "Equipped" : "Bag"), r.left + 9.f, r.top + 24.f, 12, sf::Color(215, 200, 180));
        drawTextRight(window, T(RARITY_NAMES[upgradeable ? item.rarity + 1 : item.rarity]),
                      r.left + r.width - 9.f, r.top + 24.f, 12, RARITY_COLORS[upgradeable ? item.rarity + 1 : item.rarity]);
    }
    drawButton(window, SMITH_BACK, T("Back"), focused(W_SMITH_BACK));
}

void Game::drawMystery() {
    drawExploration();
    drawHUD();
    dimScreen(180);
    const auto& event = MYSTERIES[mysteryEvent];
    drawTitle(T(event.title), 50.f, 28, sf::Color(210, 172, 248));
    drawPanel(window, {155.f, 113.f, 490.f, 92.f});
    const bool resolved = state == State::MysteryResult;
    drawWrapped(window, resolved ? mysteryResult : T(event.story), 174.f, 139.f, 17, 452.f, 21.f, sf::Color(230, 215, 202));
    if (resolved) {
        drawButton(window, mysteryButton(0), T("Continue"), focused(W_EVENT_CONTINUE));
    } else {
        for (int i = 0; i < 3; ++i)
            if (event.choices[i]) drawButton(window, mysteryButton(i), T(event.choices[i]), focused(W_EVENT + i));
    }
}

void Game::drawAltarMenu() {
    drawExploration();
    drawHUD();
    dimScreen(175);
    drawTitle(T("CURSED ALTAR"), 21.f, 32, sf::Color(222, 153, 243));
    drawText(window, T("Choose one bargain or leave."), WIN_W / 2.f, 69.f, 14, sf::Color(228, 213, 226), true);

    const std::string costs[ALTAR_BARGAINS] = {
        F("Lose {0} max HP ({1}%).", bloodOathHpCost(hero.maxHp, altarRarity(BLOOD_OATH)), bloodOathPercent(altarRarity(BLOOD_OATH))),
        F("Pay {0} current HP.", altarTradeHp()),
        T("Give up 1 Potion."),
        T("Fight 3 Red Dragons at the next Dragon encounter."),
        F("Next enemy squad: +{0}% HP, Attack, Defense and Magic Res.", altarTrialBoost(altarRarity(TRIAL_OF_MIGHT))),
        F("Pay {0} gold.", altarVotiveGold()),
        T("The next Demon Queen brings a Shaman and Golem."),
        T("Items are forbidden for your next two victories."),
        T("Start your next fight with half Mana or Stamina."),
        T("Offer an unequipped Epic item."),
        T("Forfeit gold from your next two combat victories."),
        T("Next squad deals 35% more damage below half HP."),
        F("Pay {0} gold.", altarOracleGold()),
        T("Skills unlock on turn 4 for your next two victories."),
        T("Fight an elite reflection of your class in place of the next regular squad."),
        T("Finish the next fight with at least half your HP."),
        T("Skip a battle door and give up its XP, loot and gold."),
        T("Give up your relic's ongoing stat bonus.")};
    const int oathWeapon = bloodOathWeapon(altarRarity(BLOOD_OATH));
    const int ringRarity = votiveRing(altarRarity(SILVER_VOTIVE));
    const std::string rewards[ALTAR_BARGAINS] = {
        T(oathWeapon == R_RARE ? "Defeat the next boss to restore max HP and gain a Rare weapon."
          : oathWeapon == R_LEGEND ? "Defeat the next boss to restore max HP and gain a Legendary weapon."
          : "Defeat the next boss to restore max HP and gain an Epic weapon."),
        F("Receive {0} gold immediately.", altarTradeGold()),
        F("Gain {0} attribute points immediately.", ashenPoints(altarRarity(ASHEN_TITHE))),
        T("Defeat all 3 for guaranteed Legendary gear."),
        F("Win the fight for {0} attribute points.", altarTrialPoints(altarRarity(TRIAL_OF_MIGHT))),
        T(ringRarity == R_RARE ? "Receive a Rare ring immediately."
          : ringRarity == R_LEGEND ? "Receive a Legendary ring immediately." : "Receive an Epic ring immediately."),
        T("Defeat the court to unlock the Court Sigil relic for future runs."),
        T("Earn Epic armor after the second victory."),
        T("Earn 3 attribute points after victory."),
        T("Choose a slot for your replacement Epic item."),
        F("Receive {0} gold immediately.", altarDebtGold()),
        T("Win and choose one of three Epic items."),
        T("Reveal the next two depths on your map."),
        T("Earn 4 attribute points after the second victory."),
        T("Win and choose an Epic weapon or armor."),
        T("Earn an Epic ring if you meet the condition."),
        T("Reach the next depth safely without adding enemy kills."),
        T("Choose one of three blessings for your next boss.")};
    // How long each bargain lasts (from the real rules in acceptAltarBargain and settleAltarTrial).
    const char* const lasts[ALTAR_BARGAINS] = {
        "Until you defeat the next boss.", "Paid now, once.", "Paid now, once.", "Your next Dragon fight.",
        "Your next fight.", "Paid now, once.", "Your next Demon Queen fight.", "Your next 2 victories.",
        "Your next fight.", "Paid now, once.", "Gold now; the cost lasts your next 2 victories.", "Your next fight.",
        "Paid now. The map shows the next 2 depths.", "Your next 2 victories.", "Your next regular fight.", "Your next fight.",
        "One battle door of your choice.", "The relic is lost for this run. The blessing lasts one boss fight."};

    for (int slot = 0; slot < ALTAR_OFFERS; ++slot) {
        const int i = altarOffers[slot].bargain;
        if (i < 0 || i >= ALTAR_BARGAINS) continue;
        const sf::FloatRect r = altarCard(slot);
        const char* locked = altarBargainBlock(i);
        const int rarity = altarOffers[slot].rarity;
        const auto color = RARITY_COLORS[rarity];
        drawCard(window, r, focused(W_ALTAR + slot), !locked, color);
        drawTextFit(window, std::to_string(slot + 1) + ") " + T(ALTAR_DEFS[i].name), r.left + 11.f, r.top + 12.f,
                    16, r.width - 22.f, sf::Color(231, 182, 241));
        drawText(window, T(ALTAR_RARITY_NAMES[rarity]), r.left + 11.f, r.top + 37.f, 12, color);
        drawText(window, T("You lose"), r.left + 11.f, r.top + 54.f, 11, sf::Color(245, 163, 160));
        drawWrappedFit(window, costs[i], r.left + 11.f, r.top + 68.f, 13, r.width - 22.f, 45.f, sf::Color(245, 210, 204));
        drawText(window, T("You gain"), r.left + 11.f, r.top + 115.f, 11, sf::Color(241, 197, 122));
        drawWrappedFit(window, rewards[i], r.left + 11.f, r.top + 129.f, 13, r.width - 22.f, 45.f, sf::Color(229, 221, 204));
        drawText(window, T("Lasts"), r.left + 11.f, r.top + 176.f, 11, sf::Color(170, 200, 245));
        drawWrappedFit(window, T(lasts[i]), r.left + 11.f, r.top + 190.f, 12, r.width - 22.f, locked ? 44.f : 70.f, sf::Color(210, 222, 240));
        if (locked)
            drawWrappedFit(window, T(locked), r.left + 11.f, r.top + 238.f, 11, r.width - 22.f, 30.f,
                           sf::Color(205, 180, 204));
    }
    drawButton(window, ALTAR_LEAVE, T("Leave without a bargain"), focused(W_ALTAR_LEAVE), true, "", 14);
}

void Game::drawAltarChoice() {
    drawExploration();
    drawHUD();
    dimScreen(175);
    const bool takingItem = altarChoice == AltarChoice::CollectorItem;
    const bool choosingPrize = altarChoice == AltarChoice::Prize;
    const bool blessing = altarChoice == AltarChoice::Blessing;
    const char* heading = takingItem ? "Choose an Epic item to sacrifice"
                         : choosingPrize ? "Choose your Epic reward"
                         : blessing ? "Choose a blessing for the next boss"
                         : "Choose the replacement item slot";
    drawTitle(T(heading), 43.f, 25, sf::Color(222, 153, 243));
    const char* slots[] = {"Weapon", "Armor", "Ring"};
    const char* blessings[] = {"Ward: 30% max HP barrier", "Might: +20% Attack and Magic", "Renewal: heal 40% max HP"};
    const int count = takingItem ? static_cast<int>(hero.bag.size()) : 3;
    for (int i = 0; i < count; ++i) {
        const auto r = altarChoiceRect(i);
        const bool focus = focused(W_ALCHOICE + i);
        if (takingItem) {
            if (hero.bag[i].rarity == R_EPIC)
                drawItemCard(hero.bag[i], r, focus, &hero.equip[hero.bag[i].slot]);
        } else if (choosingPrize) {
            if (hero.altarPrizeSlots & (1 << i))
                drawItemCard(altarPrizes[i], r, focus, &hero.equip[altarPrizes[i].slot]);
        } else {
            drawButton(window, r, T(blessing ? blessings[i] : slots[i]), focus, true, "", 13);
        }
    }
    if (!choosingPrize) drawButton(window, ALTAR_LEAVE, T("Back"), focused(W_ALCHOICE_BACK), true, "", 14);
}

void Game::drawTreasure() {
    drawExploration();
    drawHUD();
    dimScreen(160);
    drawTitle(T("TREASURE"), 80.f, 32, sf::Color(255, 215, 90));
    RS rs;
    rs.transform.translate(WIN_W / 2.f, 230.f).scale(3.f, 3.f);
    drawChest(window, rs, time, treasureOpened);
    if (!treasureOpened) {
        drawText(window, T("An old chest. Something glints inside... or was that a tooth?"), WIN_W / 2.f, 286.f, 14,
                 sf::Color(210, 200, 185), true);
        drawButton(window, TREASURE_OPEN, T("Open it"), focused(W_OPEN));
    } else {
        drawText(window, F("You found {0} gold.", treasureGold), WIN_W / 2.f, 286.f, 16, sf::Color(255, 215, 80), true);
        if (treasureItem.valid())
            drawItemCard(treasureItem, {275.f, 316.f, 250.f, 60.f}, false, &hero.equip[treasureItem.slot]);
    }
    drawButton(window, TREASURE_LEAVE, T("Leave"), focused(W_TREASURE_LEAVE));
}

void Game::drawPause() {
    dimScreen(160);
    drawPanel(window, {260.f, 90.f, 280.f, 380.f});
    drawTitle(T("PAUSED"), 104.f, 30, sf::Color(235, 190, 90));
    const std::string labels[4] = {T("Resume"), T("Options"), T("Quit to menu"), T("Exit game")};
    for (int i = 0; i < 4; ++i) drawButton(window, pauseButton(i), labels[i], focused(W_P_RESUME + i), true, "", 15);
    drawText(window, T("Your progress is saved when you leave."), WIN_W / 2.f, 352.f, 11, sf::Color(170, 165, 160), true);
    drawText(window, T("Battle: 1-6 actions, Tab: change target"), WIN_W / 2.f, 372.f, 11, sf::Color(170, 165, 160), true);
    drawText(window, T("C: character   H: potion   M: mute"), WIN_W / 2.f, 390.f, 11, sf::Color(170, 165, 160), true);
    drawText(window, T("Controller: A confirm, B back, Y character"), WIN_W / 2.f, 408.f, 11, sf::Color(170, 165, 160), true);
}

// Big numbers with thousands separators: 12,345 in English, 12.345 in the other languages.
static std::string groupDigits(long long v) {
    std::string d = std::to_string(v < 0 ? -v : v), out;
    const char sep = g_lang == 0 ? ',' : '.';
    for (std::size_t i = 0; i < d.size(); ++i) {
        if (i > 0 && (d.size() - i) % 3 == 0) out += sep;
        out += d[i];
    }
    return v < 0 ? "-" + out : out;
}

static std::string playTime(float seconds) {
    const long long s = static_cast<long long>(seconds);
    char buf[32];
    if (s >= 3600) std::snprintf(buf, sizeof buf, "%lldh %02lldm", s / 3600, s / 60 % 60);
    else std::snprintf(buf, sizeof buf, "%lldm %02llds", s / 60, s % 60);
    return buf;
}

// End of a run: the hero on the left, a summary of the whole run on the right.
void Game::drawEnd() {
    drawBackdrop();
    const bool won = state == State::Victory;
    if (won && std::fmod(time, 0.25f) < 0.02f)
        burst({randFloat(100.f, 700.f), randFloat(80.f, 260.f)}, 30, sf::Color(255, randInt(150, 230), randInt(40, 120)), 40.f, 200.f,
              1.5f, 3.f, 1.2f, 80.f, true);
    drawParticles(particles, true);
    drawTitle(won ? T("VICTORY!") : T("GAME OVER"), 46.f, 48, won ? sf::Color(255, 210, 90) : sf::Color(230, 70, 60));
    drawTextFit(window, endText, WIN_W / 2.f, 106.f, 16, 740.f, sf::Color::White, true);

    // the hero
    RS rs;
    rs.transform.translate(150.f, 250.f).scale(2.f, 2.f);
    // a lost run shows the painted defeated picture; without one the idle picture lies on its side
    const bool downPic = !won && g_art.heroPic(hero.cls, HF_DEFEATED);
    if (!won && !downPic) rs.transform.rotate(90.f);
    g_alpha = won || downPic ? 1.f : 0.6f;
    g_heroSkillPose = won;
    g_heroDefeated = downPic;
    drawHeroSprite(window, rs, hero.cls, 0.f, false, time, false, won ? Pose::Cast : Pose::Idle, won ? std::fmod(time, 1.f) : 0.f);
    g_heroSkillPose = g_heroDefeated = false;
    g_alpha = 1.f;
    drawTextFit(window, std::string(T(info().name)) + "  " + F("Lv {0}", hero.level), 150.f, 312.f, 17, 230.f,
                sf::Color(235, 220, 190), true);
    drawTextFit(window, daily() ? F("Daily {0}", dailyDateText(dailyDay)) : diffLabel(difficulty, cursed(1) ? curse : 0), 150.f, 336.f,
                13, 230.f, daily() ? sf::Color(120, 200, 255) : sf::Color(190, 175, 150), true);

    // the summary
    const sf::FloatRect panel(280.f, 140.f, 490.f, 206.f);
    drawPanel(window, panel, sf::Color(28, 22, 26, 225), sf::Color(150, 115, 65));
    drawText(window, T("Run summary"), panel.left + panel.width / 2.f, panel.top + 8.f, 15, sf::Color(235, 190, 90), true);
    const RunStats& st = hero.stats;
    const std::pair<std::string, std::string> rows[10] = {
        {T("Time played"), playTime(st.seconds)},
        {T("Depth reached"), std::to_string(depth)},
        {T("Rooms cleared"), groupDigits(st.rooms)},
        {T("Monsters slain"), groupDigits(hero.kills)},
        {T("Elites slain"), groupDigits(runEliteKills)},
        {T("Damage dealt"), groupDigits(st.dealt)},
        {T("Damage taken"), groupDigits(st.taken)},
        {T("Biggest hit"), groupDigits(st.bestHit)},
        {T("Gold earned"), groupDigits(st.goldEarned)},
        {T("Potions drunk"), groupDigits(st.potions)},
    };
    const float colW = (panel.width - 28.f - 30.f) / 2.f;
    for (int i = 0; i < 10; ++i) {
        const float x = panel.left + 14.f + (i / 5) * (colW + 30.f);
        const float y = panel.top + 34.f + (i % 5) * 24.f;
        const float valW = textWidth(rows[i].second, 14);
        drawTextFit(window, rows[i].first, x, y + 1.f, 13, colW - valW - 10.f, sf::Color(190, 180, 165));
        drawTextRight(window, rows[i].second, x + colW, y, 14, sf::Color(245, 235, 215));
    }
    const float bestY = panel.top + 34.f + 5 * 24.f + 8.f;
    window.draw(seg({panel.left + 14.f, bestY - 4.f}, {panel.left + panel.width - 14.f, bestY - 4.f}, 1.f, sf::Color(110, 85, 55)));
    if (st.bestItem.valid()) {
        const Item& it = st.bestItem;
        const sf::Vector2f ic(panel.left + 30.f, bestY + 19.f);
        if (const ArtPic* p = g_art.iconPic(itemIcon(it))) drawIcon(window, *p, ic, 30.f);
        drawText(window, T("Best item found"), panel.left + 52.f, bestY + 3.f, 11, sf::Color(190, 180, 165));
        drawTextFit(window, std::string(T(itemName(it))) + "  (" + T(RARITY_NAMES[it.rarity]) + ")", panel.left + 52.f, bestY + 17.f,
                    15, panel.width - 66.f, RARITY_COLORS[it.rarity]);
    } else {
        drawText(window, T("Best item found"), panel.left + 14.f, bestY + 3.f, 11, sf::Color(190, 180, 165));
        drawText(window, T("None"), panel.left + 14.f, bestY + 17.f, 15, sf::Color(170, 165, 160));
    }

    drawText(window, F("Score {0}", groupDigits(runScore(won))), WIN_W / 2.f, 362.f, 20, sf::Color(255, 215, 90), true);
    // up to three notices under the score: new classes, a new curse level, blessing points
    std::vector<std::pair<std::string, sf::Color>> notes;
    if (won && !classUnlockNotice.empty()) notes.push_back({classUnlockNotice, sf::Color(142, 235, 165)});
    if (won && !curseUnlockNotice.empty()) notes.push_back({curseUnlockNotice, sf::Color(200, 140, 255)});
    if (won && !blessingNotice.empty()) notes.push_back({blessingNotice, sf::Color(255, 215, 110)});
    if (notes.empty() && daily())
        notes.push_back({F("Today's best: {0} (tries: {1})", groupDigits(profile.dailyBest), profile.dailyTries), sf::Color(120, 200, 255)});
    if (notes.empty() && !profile.scores.empty() && profile.scores.front().score == runScore(won))
        notes.push_back({T("New high score!"), alpha(sf::Color(255, 230, 120), 0.6f + 0.4f * std::sin(time * 5.f))});
    const float noteStep = notes.size() > 2 ? 17.f : 22.f;
    for (std::size_t i = 0; i < notes.size(); ++i)
        drawTextFit(window, notes[i].first, WIN_W / 2.f, 386.f + i * noteStep, notes.size() > 1 ? 14 : 15, 700.f, notes[i].second, true);
    if (endScreenTime > 1.f) drawButton(window, END_BUTTON, T("Back to menu"), focused(W_END));
}

// Achievement pop-ups slide in at the top right.
void Game::drawToasts(float) {
    if (toasts.empty()) return;
    const Toast& t = toasts.front();
    const float in = std::min(1.f, t.t * 4.f), out = std::min(1.f, (3.6f - t.t) * 4.f);
    const float k = std::min(in, out);
    // Grow for long translations (up to 440 wide) so the text never gets squeezed or cut off.
    const float need = std::max(textWidth(t.title, 15), textWidth(t.text, 12)) + 24.f;
    const bool battle = state == State::Battle;
    const float w = std::min(std::max(280.f, need), std::min(battle ? 430.f : 440.f, viewRect.width - 20.f));
    const bool wrap = textWidth(t.text, 12) > w - 24.f;   // long translations wrap onto two lines
    const float h = wrap ? 68.f : 54.f;
    // In battle the enemy info box fills the top right and the monsters stand below it, so the
    // toast slides in at the top left, under the turn banner and above the hero.
    const float x = battle ? std::max(0.f, viewRect.left) + 10.f - (w + 10.f) * (1.f - k)
                           : viewRect.left + viewRect.width - (w + 10.f) * k;
    const float y = battle ? 62.f : std::max(10.f, viewRect.top + 10.f);
    drawPanel(window, {x, y, w, h}, sf::Color(30, 24, 20, 240), t.col);
    drawTextFit(window, t.title, x + 12.f, y + 6.f, 15, w - 24.f, t.col);
    if (wrap) drawWrapped(window, t.text, x + 12.f, y + 27.f, 12, w - 24.f, 15.f, sf::Color(225, 220, 210), 2);
    else drawTextFit(window, t.text, x + 12.f, y + 28.f, 12, w - 24.f, sf::Color(225, 220, 210));
}

void Game::drawOverlays() {
    if (fade > 0.f) dimScreen(u8(255 * clamp01(fade)));
    if (flashWhite > 0.f) {
        sf::RectangleShape r({viewRect.width, viewRect.height});
        r.setPosition(viewRect.left, viewRect.top);
        r.setFillColor(sf::Color(255, 255, 255, u8(200 * clamp01(flashWhite))));
        window.draw(r);
    }
    drawToasts(0.f);
}

void Game::drawScene(State s) {
    if (s == State::Medals) { drawMedals(); return; }
    if (kingActive && s != State::Options) { drawKing(); return; }
    switch (s) {
        case State::Menu:       drawMenu(); break;
        case State::Options:    drawOptions(); break;
        case State::Records:    drawRecords(); break;
        case State::Exploring:  drawExploration(); drawHUD(); break;
        case State::Battle:
            if (!inBattle()) break;
            drawBattleStage();
            drawHUD();
            break;
        case State::Paused:     drawScene(pausedFrom); drawPause(); break;
        case State::Character:  drawCharacter(); break;
        case State::PerkChoice: drawPerkChoice(); break;
        case State::Map:        drawMap(); break;
        case State::Shop:       drawShop(); break;
        case State::Rest:       drawRest(); break;
        case State::Blacksmith: drawBlacksmith(); break;
        case State::Mystery: case State::MysteryResult: drawMystery(); break;
        case State::Altar:      drawAltarMenu(); break;
        case State::AltarChoice: drawAltarChoice(); break;
        case State::Treasure:   drawTreasure(); break;
        case State::GameOver: case State::Victory: drawEnd(); break;
    }
}

void Game::draw() {
    // Records and Medals show every class, so the last run's awakened glow must not leak onto them.
    g_heroAwakened = state != State::Menu && state != State::Records && state != State::Medals && !kingActive && hero.awakened;
    g_art.loadAwakened(g_heroAwakened ? static_cast<int>(hero.cls) : -1);
    g_art.loadSkin(activeSkinClass());
    g_art.setMonsterSkins(monsterSkinMask());
    const State scene = state == State::Paused ? pausedFrom : state;
    unsigned awakenedMask = 0;
    const auto collectAwakened = [&](const Mob& mob) {
        for (const auto& enemy : mob.squad)
            if (enemy.awakened && (enemy.alive || enemy.death < 1.f)) {
                awakenedMask |= 1u << monsterPoseSlot(enemy.kind, altForm(enemy));
                if (enemy.kind == EnemyKind::Dragon && scene == State::Battle)
                    awakenedMask |= (1u << MAGMA_POSES) | (1u << monsterPoseSlot(enemy.kind));
            }
    };
    if (scene == State::Battle && inBattle()) collectAwakened(mobs[battleMob]);
    else if (!kingActive && (scene == State::Exploring || scene == State::Character || scene == State::PerkChoice ||
             scene == State::Shop || scene == State::Rest || scene == State::Blacksmith || scene == State::Treasure ||
             scene == State::Mystery || scene == State::MysteryResult || scene == State::Altar || scene == State::AltarChoice))
        for (const auto& mob : mobs) collectAwakened(mob);
    if (kingActive && state == State::KingManage && kingManagedUnit >= 0 &&
        kingManagedUnit < static_cast<int>(king.roster.size()) && king.roster[kingManagedUnit].awakened)
        awakenedMask |= 1u << monsterPoseSlot(kingEvolution(KING_RECRUITS[king.roster[kingManagedUnit].recruit].kind));
    g_art.loadAwakenedEnemies(awakenedMask, scene == State::Battle ? awakenedMask : 0);
    const int focusedClass = focusId >= W_CLASS && focusId < W_CLASS + CLASS_COUNT ? focusId - W_CLASS : menuClass;
    const bool heroSelection = state == State::Menu && !frontMenu && mode != MODE_DEMON_KING && heroStep == HS_HERO;
    g_art.previewHeroWalk(heroSelection && focusedClass >= 0 && focusedClass < CLASS_COUNT &&
                          classPlayable(focusedClass) ? focusedClass : -1);
    if (scene != State::Rest && scene != State::Blacksmith) {
        g_art.unloadSmith();
        g_art.unloadServiceMotion(g_art.smithMotion);
    }
    if (kingActive || nodeType != NodeType::Rest ||
        (scene != State::Rest && scene != State::Blacksmith && scene != State::Exploring && scene != State::Character))
        g_art.unloadServiceMotion(g_art.fireMotion);
    if (state == State::Menu) {
        g_art.unloadBackground();
        g_art.unloadHeroMotion();
        g_art.loadMonsterPoses(0);
    }
    window.clear(sf::Color(18, 14, 16));
    window.setView(gameView);
    drawScene(state);
    drawOverlays();
    window.display();
}

void Game::openMedals(bool demons, bool fromKing) {
    demonMedals = demons;
    medalsFromKing = fromKing;
    medalPage = 0;
    state = State::Medals;
    focusId = -1;
}

void Game::drawMedals() {
    drawBackdrop();
    drawTitle(T("Achievements"), 18.f, 30, sf::Color(235, 190, 90));
    drawButton(window, {180.f, 64.f, 210.f, 38.f}, T("Heroes Mode"), focused(W_MEDAL_HERO) || !demonMedals);
    drawButton(window, {410.f, 64.f, 210.f, 38.f}, T("Demon King Mode"), focused(W_MEDAL_KING) || demonMedals);
    const std::uint64_t bits = demonMedals ? profile.kingMedals : profile.ach;
    const int size = demonMedals ? static_cast<int>(std::size(KING_MEDALS)) : ACH_COUNT;
    const AchDef* medals = demonMedals ? KING_MEDALS : ACHIEVEMENTS;
    const int pages = (size + MEDALS_PER_PAGE - 1) / MEDALS_PER_PAGE;
    medalPage = std::clamp(medalPage, 0, pages - 1);
    for (int k = 0; k < MEDALS_PER_PAGE; ++k) {
        const int i = medalPage * MEDALS_PER_PAGE + k;
        if (i >= size) break;
        const bool got = bits >> i & 1u;
        const sf::FloatRect r = medalCard(k);
        drawCard(window, r, false, true, got ? sf::Color(226, 191, 104) : sf::Color(100, 84, 120));
        if (got) window.draw(circ(9.f, sf::Color(226, 191, 104), {r.left + r.width - 18.f, r.top + 16.f}));
        drawTextFit(window, T(medals[i].name), r.left + 12, r.top + 8, 17, r.width - 44,
                    got ? sf::Color(250, 222, 150) : sf::Color(171, 155, 178));
        drawWrapped(window, T(medals[i].desc), r.left + 12, r.top + 36, 13, r.width - 24, 16, sf::Color(205, 193, 207), 3);
    }
    int earned = 0;
    for (int i = 0; i < size; ++i) earned += static_cast<int>(bits >> i & 1u);
    drawText(window, F("Page {0} / {1}", medalPage + 1, pages) + "   -   " + F("{0} / {1} earned", earned, size), WIN_W / 2.f, 434.f, 14,
             sf::Color(220, 200, 160), true);
    drawButton(window, MEDAL_PREV, T("Previous"), focused(W_MEDAL_PREV));
    drawButton(window, MEDAL_NEXT, T("Next"), focused(W_MEDAL_NEXT));
    drawButton(window, MEDAL_BACK, T("Back"), focused(W_HOME_BACK));
}

#include "heroes_menu.hpp"
#include "mercenary.hpp"
