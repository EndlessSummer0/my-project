// Shared layouts, widget navigation and input dispatch.
// Included in order by screens.hpp; not a standalone header.

// ---------- Screen layouts (shared by input and drawing) ----------
sf::FloatRect menuCard(int i) { return {44.f + (i % 3) * 240.f, 100.f + (i / 3) * 53.f, 232.f, 48.f}; }
const sf::FloatRect MENU_SEL[3] = {{88.f, 318.f, 200.f, 34.f}, {300.f, 318.f, 200.f, 34.f}, {512.f, 318.f, 200.f, 34.f}};
sf::FloatRect menuButton(int i) { return {88.f + i * 158.f, 362.f, 148.f, 34.f}; }
sf::FloatRect optionRow(int i) { return {170.f, 90.f + i * 42.f, 460.f, 38.f}; }
sf::FloatRect optionArrow(int i, int direction) {
    const sf::FloatRect row = optionRow(i);
    return {row.left + row.width - 115.f + 92.f * direction - 16.f, row.top + 3.f, 32.f, 32.f};
}
const sf::FloatRect UI_BACK(24.f, 466.f, 180.f, 34.f);
const sf::FloatRect OPT_BACK(170.f, UI_BACK.top - 18.f, UI_BACK.width, UI_BACK.height);
const sf::FloatRect REC_BACK(40.f, UI_BACK.top, UI_BACK.width, UI_BACK.height);
const sf::FloatRect REC_PAGE(560.f, 466.f, 200.f, 36.f);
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
const sf::FloatRect MEDAL_PREV(315.f, 466.f, 170.f, 36.f), MEDAL_BACK = UI_BACK, MEDAL_NEXT(606.f, 466.f, 170.f, 36.f);
constexpr int REC_PER_PAGE = 6;
constexpr int BESTIARY_PAGES = (ENEMY_KINDS + REC_PER_PAGE - 1) / REC_PER_PAGE;   // 4
constexpr int BUILD_PAGES = (CLASS_COUNT + REC_PER_PAGE - 1) / REC_PER_PAGE;       // 2
constexpr int AWAKE_BUILD_PAGES = BUILD_PAGES;                                        // 2
constexpr int REC_PAGES = 1 + BESTIARY_PAGES + BUILD_PAGES + AWAKE_BUILD_PAGES;    // records, bestiary, builds, awakened builds
sf::FloatRect recCard(int k) { return {40.f + (k % 2) * 365.f, 74.f + (k / 2) * 124.f, 355.f, 116.f}; }
sf::FloatRect medalCard(int i) { return {40.f + (i % 2) * 365.f, 116.f + (i / 2) * 104.f, 355.f, 96.f}; }
sf::FloatRect hubButton(int i) {
    if (i == 0) return {222.f, 148.f, 356.f, 58.f};
    if (i >= 3) return {280.f, 340.f + 49.f * (i - 3), 240.f, 37.f};
    return {256.f, 220.f + 58.f * (i - 1), 288.f, 46.f};
}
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
    updateTutorial();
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
    if (cls == static_cast<int>(ClassType::Tamer))
        return (profile.secretUnlock & 1u) != 0 || profile.bestiary[static_cast<int>(EnemyKind::Slime)] >= 100;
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
    if (cls == static_cast<int>(ClassType::Tamer)) return T("Defeat 100 Slimes or win a Demon King campaign without losing a defender");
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
    if (id == tutorialTarget && state == tutorialScene) tutorialTarget = -1;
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
    if (id >= W_CLASS && id < W_CLASS + ORIGINAL_CLASS_COUNT) { startFromMenu(id - W_CLASS); return; }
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
        case W_ITEM_BACK:
            if (potionPick) potionPick = false; else itemMenu = false;
            focusId = -1; audio.play(Sfx::Click); break;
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
            if (!frontMenu && mode != MODE_DEMON_KING && heroStep == HS_HERO && digit >= 1 && digit <= ORIGINAL_CLASS_COUNT)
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
                const auto point = window.mapPixelToCoords(m, gameView);
                const Widget* w = widgetAt(point);
                // The skill description is part of the same hover area, but never activates a move.
                const bool overSkillHelp = !kingActive && state == State::Battle && !itemMenu &&
                    (focusId == W_ACT + 1 || focusId == W_ACT + 2) &&
                    sf::FloatRect(14.f, STAGE_H + 80.f, 384.f, 34.f).contains(point);
                if (!overSkillHelp || w) focusId = w ? w->id : -1;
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

