// heroes_menu.hpp - the Heroes Mode menus: the hub (Start Campaign, Continue, Hero
// Awakening ...), then mode -> difficulty -> hero select, plus the Hero Awakening and
// Upgrade Heroes screens where blessing points are spent. Included from screens.hpp.
#pragma once

constexpr int W_HH_BAR = 3095, W_HH_STASH = 3096, W_CURSE_VETERAN = 3097;
constexpr int W_HH_CAMPAIGN = 3020, W_HH_AWAKEN = 3021, W_HH_BACK = 3022, W_HH_RUN = 3023, W_HH_SECRET = 3024,
              W_HH_SKINS = 3025, W_HH_AWAKE_TOGGLE = 3026, W_HH_UPGRADES = 3027, W_HH_BUY = 3028, W_HH_UP_MODE = 3029,
              W_HH_DIFF = 3030, W_HH_AW_HERO = 3050, W_HH_UP_HERO = 3070, W_HH_UP_ATTR = 3090;
// Easy, Normal, Hard, Hard with Curse 1-10, Infinite Escalation.
constexpr int DIFF_CHOICES = 3 + MAX_CURSE + 1;
static_assert(W_HH_DIFF + DIFF_CHOICES <= W_HH_AW_HERO && W_HH_AW_HERO + CLASS_COUNT <= W_HH_UP_HERO &&
              W_HH_UP_HERO + CLASS_COUNT <= W_HH_UP_ATTR);

static void diffChoice(int i, int& d, int& c) {
    if (i < 3) { d = i; c = 0; }
    else if (i < 3 + MAX_CURSE) { d = CURSE_DIFFICULTY; c = i - 2; }
    else { d = ESCALATION_DIFFICULTY; c = 0; }
}

// Skins screen (heroes' costumes, monster skins) and the Secret Heroes gallery.
constexpr int W_SK_TAB = 3160, W_SK_CARD = 3170, W_SK_COSTUME = 3190, W_SEC_CARD = 3200;
constexpr int SECRET_COUNT = 7;
constexpr int SKIN_MONSTER_CARDS = 16;
static_assert(W_SK_CARD + SKIN_MONSTER_CARDS <= W_SK_COSTUME && W_SEC_CARD + SECRET_COUNT < 3300);
sf::FloatRect skinTab(int i) { return {28.f + i * 156.f, 60.f, 150.f, 28.f}; }
sf::FloatRect skinHeroCard(int i) { return {28.f + (i % 2) * 236.f, 98.f + (i / 2) * 46.f, 228.f, 42.f}; }
sf::FloatRect skinMonsterCard(int i) { return {28.f + (i % 4) * 188.f, 98.f + (i / 4) * 76.f, 180.f, 70.f}; }
const sf::FloatRect SKIN_PANEL(508.f, 98.f, 264.f, 270.f), SKIN_COSTUME_BTN(520.f, 322.f, 240.f, 36.f);
sf::FloatRect secretCard(int i) { return {28.f + (i % 4) * 188.f, 82.f + (i / 4) * 150.f, 180.f, 142.f}; }

// The seven secret heroes (art is in; they are not playable yet). Pictures: secret_<id>_idle / _locked.
struct SecretHero { const char* id; const char* name; const char* hint; };
constexpr SecretHero SECRET_HEROES[SECRET_COUNT] = {
    {"dual", "Dual Swordsman", "Win a run with the Swordsman using only basic attacks."},
    {"tamer", "Monster Tamer", "Win a Demon King campaign without losing a defender, or defeat 100 Slimes."},
    {"shadow_duelist", "Shadow Duelist", "Win a run without taking damage in 3 fights."},
    {"alchemist", "Alchemist", "Use 50 consumables in one run."},
    {"bard", "Bard", "Finish a run without using any skill."},
    {"gambler", "Gambler", "Open 5 chests in one run."},
    {"fallen", "Fallen Hero", "Win a Demon King campaign on Hard."},
};

// A short sound that suggests each secret hero when its card is picked in the gallery (own audio RNG, never `rng`).
void Game::secretCue(int i) {
    switch (i) {
        case 0: cueLater(Sfx::SwordSwing, 0.05f, 70.f); cueLater(Sfx::SwordHit, 0.16f, 65.f); break;      // Dual Swordsman: two quick cuts
        case 1: cueLater(Sfx::Roar, 0.05f, 45.f); cueLater(Sfx::TotemKnock, 0.22f, 55.f); break;           // Monster Tamer: a call and a knock
        case 2: cueLater(Sfx::DaggerSwish, 0.05f, 70.f); cueLater(Sfx::Smoke, 0.14f, 55.f); break;         // Shadow Duelist: blade and smoke
        case 3: cueLater(Sfx::Bubble, 0.05f, 70.f); cueLater(Sfx::Bubble, 0.2f, 55.f); break;              // Alchemist: bubbling flasks
        case 4: cueLater(Sfx::HolyChime, 0.05f, 60.f); cueLater(Sfx::HolyChime, 0.3f, 45.f); break;        // Bard: two chimes
        case 5: cueLater(Sfx::Coin, 0.05f, 70.f); cueLater(Sfx::Pickup, 0.18f, 55.f); break;               // Gambler: a coin and a pick-up
        case 6: cueLater(Sfx::DarkHit, 0.05f, 65.f); cueLater(Sfx::BoneWhisper, 0.2f, 45.f); break;        // Fallen Hero: a dark blow
        default: break;
    }
}

// The monsters and bosses that have a painted skin, in card order.
std::vector<EnemyKind> skinMonsterList() {
    std::vector<EnemyKind> out;
    for (int i = 0; i < ENEMY_KINDS; ++i)
        if (Art::monsterSkinArt(static_cast<EnemyKind>(i))) out.push_back(static_cast<EnemyKind>(i));
    return out;
}

bool g_hubTight = false;   // nine rows (the bar is open) are packed a little closer
sf::FloatRect hubRow(int i) {
    if (i == 0) return {230.f, 98.f, 340.f, 47.f};
    const bool secondary = i >= (g_hubTight ? 5 : 4);
    return {secondary ? 285.f : 270.f, 153.f + (g_hubTight ? 39.f : 43.f) * (i - 1),
            secondary ? 230.f : 260.f, secondary ? 31.f : 35.f};
}
sf::FloatRect modeRow(int i) { return {230.f, 140.f + 76.f * i, 340.f, 62.f}; }
sf::FloatRect diffRow(int i) { return {100.f + (i / 7) * 310.f, 96.f + (i % 7) * 42.f, 290.f, 34.f}; }
sf::FloatRect heroCard(int i) { return {28.f + (i % 2) * 236.f, 70.f + (i / 2) * 52.f, 228.f, 48.f}; }
const sf::FloatRect HERO_PANEL(508.f, 70.f, 264.f, 308.f);
const sf::FloatRect HH_AWAKE_TOGGLE(520.f, 256.f, 150.f, 30.f), HH_CURSE_VETERAN(675.f, 256.f, 85.f, 30.f), HH_RELIC(520.f, 292.f, 240.f, 34.f), HH_RUN(520.f, 332.f, 240.f, 40.f);
sf::FloatRect hhBottom(int i) { return {28.f + 162.f * i, 390.f, 152.f, 34.f}; }
const sf::FloatRect HH_BACK_BOTTOM = UI_BACK, HH_RIGHT_BOTTOM(596.f, 466.f, 180.f, 34.f);
sf::FloatRect awakenCard(int i) { return {22.f + (i % 5) * 151.f, 90.f + (i / 5) * 88.f, 144.f, 82.f}; }
const sf::FloatRect HH_BUY(574.f, 386.f, 202.f, 34.f);
sf::FloatRect upgradeHero(int i) { return {24.f + (i % 2) * 172.f, 84.f + (i / 2) * 50.f, 166.f, 46.f}; }
const sf::FloatRect HH_UP_MODE(384.f, 84.f, 392.f, 32.f);
sf::FloatRect upgradePlus(int a) { return {706.f, 136.f + a * 62.f, 70.f, 48.f}; }

bool Game::difficultyOpen(int d, int c) const {
    if (d == 0) return true;
    if (d == 1) return profile.bestStoryWin >= 0;
    if (d == CURSE_DIFFICULTY) return c == 0 ? profile.bestStoryWin >= 1 : profile.curseUnlocked >= c;
    // Infinite Escalation comes last: after winning Hard, Curse 10. Players who already
    // won it keep it.
    return profile.curseCleared >= MAX_CURSE || profile.bestStoryWin >= ESCALATION_DIFFICULTY ||
           (profile.ach >> ACH_ESCALATION & 1u);
}

std::string Game::difficultyHint(int d, int c) const {
    if (d == 1) return T("Win Story on Easy to unlock.");
    if (d == CURSE_DIFFICULTY && c == 0) return T("Win Story on Normal to unlock.");
    if (d == CURSE_DIFFICULTY && c == 1) return T("Win Story on Hard to unlock.");
    if (d == CURSE_DIFFICULTY) return F("Win Story on Hard, Curse {0} to unlock.", c - 1);
    return F("Win Story on Hard, Curse {0} to unlock.", MAX_CURSE);
}

void Game::heroesWidgets() {
    switch (heroStep) {
        case HS_HUB: {
            g_hubTight = profile.barUnlocked;
            std::vector<int> ids = {W_HH_CAMPAIGN, W_CONTINUE, W_HH_AWAKEN, W_HOME_MEDALS, W_OPTIONS, W_RECORDS, W_HOME_BACK, W_QUIT};
            if (profile.barUnlocked) ids.insert(ids.begin() + 3, W_HH_BAR);
            for (std::size_t i = 0; i < ids.size(); ++i)
                if (ids[i] != W_CONTINUE || hasSave()) addWidget(hubRow(static_cast<int>(i)), ids[i]);
            break;
        }
        case HS_BAR: {
            barWidgets();
            break;
        }
        case HS_MODE:
            for (int i = 0; i < 3; ++i) addWidget(modeRow(i), W_HERO_STORY + i);
            addWidget(HH_BACK_BOTTOM, W_HH_BACK);
            break;
        case HS_DIFF:
            for (int i = 0; i < DIFF_CHOICES; ++i) addWidget(diffRow(i), W_HH_DIFF + i);
            addWidget(HH_BACK_BOTTOM, W_HH_BACK);
            break;
        case HS_HERO:
            for (int i = 0; i < ORIGINAL_CLASS_COUNT; ++i) addWidget(heroCard(i), W_CLASS + i);
            if (!daily() && (profile.awakened >> menuClass & 1u)) addWidget(HH_AWAKE_TOGGLE, W_HH_AWAKE_TOGGLE);
            if (veteranCurseAvailable()) addWidget(HH_CURSE_VETERAN, W_CURSE_VETERAN);
            addWidget(HH_RELIC, W_RELIC);
            addWidget(HH_RUN, W_HH_RUN);
            addWidget(HH_BACK_BOTTOM, W_HH_BACK);
            addWidget(hhBottom(1), W_HH_SECRET);
            addWidget(hhBottom(2), W_HH_SKINS);
            if (profile.barUnlocked && !daily() && stashCount() > 0) addWidget(hhBottom(3), W_HH_STASH);
            break;
        case HS_AWAKEN:
            for (int i = 0; i < CLASS_COUNT; ++i) addWidget(awakenCard(i), W_HH_AW_HERO + i);
            addWidget(HH_BUY, W_HH_BUY);
            addWidget(HH_BACK_BOTTOM, W_HH_BACK);
            addWidget(HH_RIGHT_BOTTOM, W_HH_UPGRADES);
            break;
        case HS_SKINS:
            for (int t = 0; t < 2; ++t) addWidget(skinTab(t), W_SK_TAB + t);
            if (skinsTab == 0) {
                for (int i = 0; i < ORIGINAL_CLASS_COUNT; ++i) addWidget(skinHeroCard(i), W_SK_CARD + i);
                addWidget(SKIN_COSTUME_BTN, W_SK_COSTUME);
            } else {
                for (int i = 0; i < static_cast<int>(skinMonsterList().size()); ++i) addWidget(skinMonsterCard(i), W_SK_CARD + i);
            }
            addWidget(HH_BACK_BOTTOM, W_HH_BACK);
            break;
        case HS_SECRET:
            for (int i = 0; i < SECRET_COUNT; ++i) addWidget(secretCard(i), W_SEC_CARD + i);
            addWidget(HH_BACK_BOTTOM, W_HH_BACK);
            break;
        case HS_UPGRADE:
            for (int i = 0; i < CLASS_COUNT; ++i) addWidget(upgradeHero(i), W_HH_UP_HERO + i);
            addWidget(HH_UP_MODE, W_HH_UP_MODE);
            for (int a = 0; a < ATTR_COUNT; ++a) addWidget(upgradePlus(a), W_HH_UP_ATTR + a);
            addWidget(HH_BACK_BOTTOM, W_HH_BACK);
            break;
    }
}

void Game::heroesBack() {
    focusId = -1;
    audio.play(Sfx::Click);
    switch (heroStep) {
        case HS_HUB: frontMenu = true; break;
        case HS_MODE: heroStep = HS_HUB; break;
        case HS_DIFF: heroStep = HS_MODE; break;
        case HS_HERO: heroStep = daily() ? HS_MODE : HS_DIFF; break;
        case HS_AWAKEN: heroStep = HS_HUB; break;
        case HS_BAR:
            if (barPlace == 5) barPlace = 4;
            else if (barPlace != 0) { barPlace = 0; barStash = false; barSay.clear(); }
            else { heroStep = HS_HUB; g_art.freeLazy(); }
            break;
        case HS_UPGRADE: heroStep = HS_AWAKEN; break;
        case HS_SKINS: heroStep = HS_HERO; break;
        case HS_SECRET: heroStep = HS_HERO; g_art.freeLazy(); break;
    }
}

void Game::buyAwakening(int cls) {
    if (cls < 0 || cls >= CLASS_COUNT || (profile.awakened >> cls & 1u)) return;
    if (!classUnlocked(cls) || profile.blessing < AWAKEN_COST) {
        audio.play(Sfx::Error);
        toast(T("Hero Awakening"), classUnlocked(cls) ? T("Not enough blessing points.") : T("Unlock this hero first."),
              sf::Color(230, 120, 100));
        return;
    }
    profile.blessing -= AWAKEN_COST;
    profile.awakened |= 1u << cls;
    const int n = __builtin_popcount(profile.awakened);
    unlock(ACH_AWAKEN1);
    if (n >= 6) unlock(ACH_AWAKEN6);
    if (n >= CLASS_COUNT) unlock(ACH_AWAKEN12);
    toast(T("Hero Awakening"), F("The {0} has awakened!", T(CLASSES[cls].name)), sf::Color(255, 215, 110));
    audio.play(Sfx::Unlock);
    saveProfile();
}

void Game::buyUpgrade(int cls, int attr, bool awake) {
    if (cls < 0 || cls >= CLASS_COUNT || attr < 0 || attr >= ATTR_COUNT) return;
    if (awake && !(profile.awakened >> cls & 1u)) { audio.play(Sfx::Error); return; }
    auto& table = awake ? profile.awakeUpgrades : profile.upgrades;
    const int cap = awake ? AWAKEN_UPGRADE_MAX : UPGRADE_MAX;
    int& level = table[cls][attr];
    if (level >= cap) { audio.play(Sfx::Error); return; }
    const int cost = upgradeCost(level, awake);
    if (profile.blessing < cost) {
        audio.play(Sfx::Error);
        toast(T("Upgrade Heroes"), T("Not enough blessing points."), sf::Color(230, 120, 100));
        return;
    }
    profile.blessing -= cost;
    ++level;
    if (level >= cap) unlock(ACH_STAT_MAX);
    if (std::all_of(table[cls].begin(), table[cls].end(), [cap](int v) { return v >= cap; })) unlock(ACH_FULL_POTENTIAL);
    audio.play(Sfx::Click);
    saveProfile();
}

// Returns true when the click belonged to these menus.
bool Game::heroesActivate(int id) {
    if (id == W_HH_BACK) { heroesBack(); return true; }
    switch (heroStep) {
        case HS_BAR: return barActivate(id);
        case HS_HUB:
            if (id == W_HH_CAMPAIGN) { heroStep = HS_MODE; focusId = -1; audio.play(Sfx::Click); return true; }
            if (id == W_HH_BAR) { heroStep = HS_BAR; focusId = -1; barTalk = -1; barStash = false; stashThrowArm = -1; barPlace = 0; barChat = 0; barSay.clear(); barTrained = false; barGifted = 0; diceLeft = 3; diceBlessUsed = false; diceOutcome = 2;
                profile.barVisits = std::min(profile.barVisits + 1, 1000000);
                barBellMsg.clear();
                if (profile.barBell) {   // the door bell: someone you asked for came with you last run
                    for (int c = 0; c < CLASS_COUNT; ++c)
                        if (profile.barBell >> c & 1u) barBellMsg += (barBellMsg.empty() ? "" : ", ") + std::string(MERC_LORE[c].name);
                    barBellUntil = time + 9.f;
                    profile.barBell = 0;
                    audio.cue(Sfx::HolyChime, 55.f);
                }
                saveProfile(); audio.play(Sfx::Click); return true; }
            if (id == W_HH_AWAKEN) { heroStep = HS_AWAKEN; focusId = -1; audio.play(Sfx::Click); return true; }
            if (id == W_HOME_BACK) { frontMenu = true; focusId = -1; return true; }
            return false;
        case HS_MODE:
            if (id >= W_HERO_STORY && id < W_HERO_STORY + 3) {
                mode = adventureMode = id - W_HERO_STORY;
                focusId = -1;
                audio.play(Sfx::Click);
                if (daily()) { menuClass = dailyClass(today()); heroStep = HS_HERO; }
                else heroStep = HS_DIFF;
                return true;
            }
            return false;
        case HS_DIFF:
            if (id >= W_HH_DIFF && id < W_HH_DIFF + DIFF_CHOICES) {
                int d, c;
                diffChoice(id - W_HH_DIFF, d, c);
                if (!difficultyOpen(d, c)) { audio.play(Sfx::Error); toast(T("Locked"), difficultyHint(d, c), sf::Color(230, 120, 100)); return true; }
                difficulty = d;
                curse = c;
                veteranCursePick = false;
                if (!classPlayable(menuClass)) menuClass = 0;
                heroStep = HS_HERO;
                focusId = -1;
                audio.play(Sfx::Click);
                return true;
            }
            return false;
        case HS_HERO:
            if (id >= W_CLASS && id < W_CLASS + ORIGINAL_CLASS_COUNT) {
                const int cls = id - W_CLASS;
                if (!classPlayable(cls)) { startFromMenu(cls); return true; }   // plays the error and keeps focus
                if (cls == menuClass) { startFromMenu(cls); return true; }      // a second click starts
                menuClass = cls;
                veteranCursePick = false;
                playAwakened = playAwakened && (profile.awakened >> cls & 1u);
                audio.play(Sfx::Click);
                return true;
            }
            if (id == W_HH_RUN) { startFromMenu(menuClass); return true; }
            if (id == W_HH_STASH) {   // cycle through the items kept in the bar: none, first, second, ...
                int next = stashPick;
                do { ++next; } while (next < stashSlots() && !profile.stash[next].valid());
                stashPick = next >= stashSlots() ? -1 : next;
                audio.play(Sfx::Click);
                return true;
            }
            if (id == W_HH_AWAKE_TOGGLE) { playAwakened = !playAwakened; if (!playAwakened) veteranCursePick = false; audio.play(Sfx::Click); return true; }
            if (id == W_CURSE_VETERAN && veteranCurseAvailable()) { veteranCursePick = !veteranCursePick; audio.play(Sfx::Click); return true; }
            if (id == W_HH_SKINS) {
                heroStep = HS_SKINS; skinsTab = 0; skinsSel = std::clamp(menuClass, 0, ORIGINAL_CLASS_COUNT - 1); focusId = -1;
                audio.play(Sfx::Click);
                return true;
            }
            if (id == W_HH_SECRET) { heroStep = HS_SECRET; secretSel = 0; focusId = -1; audio.play(Sfx::Click); return true; }
            return false;   // W_RELIC goes to the normal handler
        case HS_SKINS:
            if (id >= W_SK_TAB && id < W_SK_TAB + 2) { skinsTab = id - W_SK_TAB; focusId = -1; audio.play(Sfx::Click); return true; }
            if (skinsTab == 0 && id >= W_SK_CARD && id < W_SK_CARD + ORIGINAL_CLASS_COUNT) { skinsSel = id - W_SK_CARD; audio.play(Sfx::Click); return true; }
            if (skinsTab == 0 && id == W_SK_COSTUME) {
                const int sel = std::clamp(skinsSel, 0, ORIGINAL_CLASS_COUNT - 1);
                const int next = (profile.skin[sel] + 1) % SKIN_COUNT;
                if (skinUnlocked(sel, next)) { profile.skin[sel] = next; saveProfile(); audio.play(Sfx::Click); }
                else {
                    audio.play(Sfx::Error);
                    toast(T(SKIN_NAMES[next]), F("Win a run with the {0} to unlock this skin.", T(CLASSES[sel].name)), sf::Color(200, 180, 255));
                }
                return true;
            }
            if (skinsTab == 1 && id >= W_SK_CARD && id < W_SK_CARD + SKIN_MONSTER_CARDS) {
                const auto list = skinMonsterList();
                const int i = id - W_SK_CARD;
                if (i >= static_cast<int>(list.size())) return false;
                const EnemyKind k = list[i];
                skinsSel = i;
                if (!monsterSkinUnlocked(k)) {
                    audio.play(Sfx::Error);
                    toast(T(ENEMIES[static_cast<int>(k)].name), F("Defeat it {0} more times ({1}/{2}).",
                          monsterSkinNeed(k) - profile.bestiary[static_cast<int>(k)], profile.bestiary[static_cast<int>(k)], monsterSkinNeed(k)),
                          sf::Color(200, 180, 255));
                    return true;
                }
                profile.monSkin ^= 1u << static_cast<int>(k);
                saveProfile();
                audio.play(Sfx::Click);
                return true;
            }
            return false;
        case HS_SECRET:
            if (id >= W_SEC_CARD && id < W_SEC_CARD + SECRET_COUNT) {
                secretSel = id - W_SEC_CARD; audio.play(Sfx::Click); secretCue(secretSel);
                if (secretSel == 1 && classUnlocked(static_cast<int>(ClassType::Tamer))) {
                    menuClass = static_cast<int>(ClassType::Tamer); playAwakened = profile.awakened >> menuClass & 1u;
                    heroStep = HS_HERO; g_art.loadHeroMotion(ClassType::Tamer); focusId = -1;
                }
                return true;
            }
            return false;
        case HS_AWAKEN:
            if (id >= W_HH_AW_HERO && id < W_HH_AW_HERO + CLASS_COUNT) {
                if (awakenClass == id - W_HH_AW_HERO) buyAwakening(awakenClass);
                awakenClass = id - W_HH_AW_HERO;
                audio.play(Sfx::Click);
                return true;
            }
            if (id == W_HH_BUY) { buyAwakening(awakenClass); return true; }
            if (id == W_HH_UPGRADES) { heroStep = HS_UPGRADE; upgradeClass = awakenClass; focusId = -1; audio.play(Sfx::Click); return true; }
            return false;
        case HS_UPGRADE:
            if (id >= W_HH_UP_HERO && id < W_HH_UP_HERO + CLASS_COUNT) {
                upgradeClass = id - W_HH_UP_HERO;
                upgradeAwake = upgradeAwake && (profile.awakened >> upgradeClass & 1u);
                audio.play(Sfx::Click);
                return true;
            }
            if (id == W_HH_UP_MODE) {
                if (profile.awakened >> upgradeClass & 1u) { upgradeAwake = !upgradeAwake; audio.play(Sfx::Click); }
                else { audio.play(Sfx::Error); toast(T("Upgrade Heroes"), T("Awaken this hero first."), sf::Color(230, 120, 100)); }
                return true;
            }
            if (id >= W_HH_UP_ATTR && id < W_HH_UP_ATTR + ATTR_COUNT) { buyUpgrade(upgradeClass, id - W_HH_UP_ATTR, upgradeAwake); return true; }
            return false;
    }
    return false;
}

// A golden glow behind an awakened hero.
void drawAwakenGlow(sf::RenderTarget& t, sf::Vector2f c, float scale, float time) {
    const float p = 0.5f + 0.5f * std::sin(time * 3.f);
    RS rs(sf::BlendAdd);
    rs.transform.translate(c).scale(scale, scale);
    t.draw(circ(26.f + 3.f * p, sf::Color(255, 200, 80, u8(40 + 25 * p)), {0.f, 0.f}, NONE, 0.f, {0.8f, 1.1f}), rs);
    t.draw(circ(17.f, sf::Color(255, 235, 150, u8(45 + 20 * p)), {0.f, 0.f}, NONE, 0.f, {0.8f, 1.1f}), rs);
}

static void drawBlessing(sf::RenderTarget& t, int points, float y) {
    drawTextRight(t, F("Blessing points: {0}", groupDigits(points)), 776.f, y, 15, sf::Color(255, 220, 120));
}

void Game::drawHeroesMenu() {
    drawBackdrop();
    auto heroFigure = [&](int cls, sf::Vector2f at, float scale, bool awake, bool moving, bool dim) {
        if (awake) drawAwakenGlow(window, at, scale, time);
        RS rs;
        rs.transform.translate(at).scale(scale, scale);
        g_alpha = dim ? 0.45f : 1.f;
        drawHeroSprite(window, rs, static_cast<ClassType>(cls), time * 10.f, moving, time + cls);
        g_alpha = 1.f;
    };
    std::string tip;
    switch (heroStep) {
        case HS_HUB: {
            drawTitle(T("Heroes Mode"), 26.f, 38, sf::Color(235, 190, 90));
            drawBlessing(window, profile.blessing, 76.f);
            g_hubTight = profile.barUnlocked;
            std::vector<const char*> labels = {"Start Campaign", "Continue", "Hero Awakening", "Achievements", "Options", "Records", "Main Menu", "Exit"};
            std::vector<int> ids = {W_HH_CAMPAIGN, W_CONTINUE, W_HH_AWAKEN, W_HOME_MEDALS, W_OPTIONS, W_RECORDS, W_HOME_BACK, W_QUIT};
            if (profile.barUnlocked) { labels.insert(labels.begin() + 3, "The Bar"); ids.insert(ids.begin() + 3, W_HH_BAR); }
            for (std::size_t i = 0; i < ids.size(); ++i)
                drawButton(window, hubRow(static_cast<int>(i)), T(labels[i]), focused(ids[i]), ids[i] != W_CONTINUE || hasSave(), "", i == 0 ? 22 : 15, i == 0);
            const float achievementY = profile.barUnlocked ? 467.f : 462.f;
            const std::string progress = F("Achievements: {0} / {1}", __builtin_popcountll(profile.ach), ACH_COUNT);
            const float progressX = (WIN_W - textWidth(progress, UI_HELP_SIZE)) / 2.f;
            const float starX = progressX - 12.f, starY = achievementY + 8.f;
            sf::ConvexShape star(10);
            for (unsigned i = 0; i < 10; ++i) {
                const float a = (i / 5.f - .5f) * PI, radius = i % 2 ? 3.f : 7.f;
                star.setPoint(i, {starX + std::cos(a) * radius, starY + std::sin(a) * radius});
            }
            star.setFillColor(sf::Color(245, 204, 112));
            window.draw(star);
            drawText(window, progress, progressX, achievementY, UI_HELP_SIZE, UI_HELP_COLOR);
            if (focusId == W_HH_AWAKEN) tip = T("Spend blessing points on awakened heroes and on better starting stats.");
            else if (focusId == W_CONTINUE) tip = hasSave() ? T("Continue your saved run.") : T("No saved run.");
            else tip = T("Win Story on Hard with a curse to earn blessing points. Higher curses give more.");
            if (focusId == W_HH_BAR) tip = T("Talk to the mercenaries you have hired. Each one has a story.");
            drawWrappedFit(window, tip, 80.f, profile.barUnlocked ? 487.f : 483.f, UI_HELP_SIZE, 640.f, 32.f, UI_HELP_COLOR);
            return;
        }
        case HS_BAR: drawTavern(); return;
        case HS_MODE: {
            drawTitle(T("Heroes Mode"), 26.f, 38, sf::Color(235, 190, 90));
            drawText(window, T("Choose a mode"), WIN_W / 2.f, 96.f, 18, sf::Color(220, 210, 195), true);
            const char* subs[] = {"Bosses every 6 depths, the Red Dragon and the Demon Queen.", "How deep can you go?",
                                  "The same dungeon and hero for everyone today."};
            const char* names[] = {"Story", "Infinite", "Daily"};
            for (int i = 0; i < 3; ++i)
                drawButton(window, modeRow(i), T(names[i]), focused(W_HERO_STORY + i), true, T(subs[i]), 20);
            drawButton(window, HH_BACK_BOTTOM, T("Back"), focused(W_HH_BACK));
            return;
        }
        case HS_DIFF: {
            drawTitle(T("Choose Difficulty"), 22.f, 34, sf::Color(235, 190, 90));
            drawText(window, std::string(T(mode == 1 ? "Infinite" : "Story")), WIN_W / 2.f, 66.f, 15, sf::Color(210, 200, 185), true);
            int fd = -1, fc = 0;
            for (int i = 0; i < DIFF_CHOICES; ++i) {
                int d, c;
                diffChoice(i, d, c);
                const bool open = difficultyOpen(d, c);
                const bool chosen = d == difficulty && c == (d == CURSE_DIFFICULTY ? curse : 0);
                const char* summary = d == 0 ? "Weaker enemies, extra potion and XP"
                                    : d == 1 ? "Recommended for new players"
                                    : d == ESCALATION_DIFFICULTY ? "Enemies grow stronger with each kill"
                                    : c == 0 ? "Stronger enemies, higher score"
                                    : CURSE_DESCS[c];
                drawButton(window, diffRow(i), diffLabel(d, c), focused(W_HH_DIFF + i) || chosen, open,
                           open ? T(summary) : difficultyHint(d, c), 14);
                if (!open) drawLock(window, {diffRow(i).left + 11.f, diffRow(i).top + 9.f});
                if (d == ESCALATION_DIFFICULTY && open)
                    if (const ArtPic* badge = g_art.badgeEscalation.ok ? &g_art.badgeEscalation : nullptr)
                        drawIcon(window, *badge, {diffRow(i).left + 12.f, diffRow(i).top + 9.f}, 17.f);
                if (focused(W_HH_DIFF + i)) { fd = d; fc = c; }
            }
            if (fd < 0) tip = T("Win Story on a difficulty to unlock the next one.");
            else if (!difficultyOpen(fd, fc)) tip = difficultyHint(fd, fc);
            else if (fd == CURSE_DIFFICULTY && fc > 0)
                tip = F("Curse {0}: {1}, plus every lower curse. Score +{2}%.", fc, T(CURSE_DESCS[fc]),
                        static_cast<int>(std::lround(fc * CURSE_SCORE_STEP * 100.f))) + "  " +
                      F("A win gives about {0}% more blessing points than Curse 1.", (fc - 1) * 25) +
                      (mode == 0 ? std::string(" ") + T("Enemies grow stronger after the Dragon.") : std::string()) +
                      (mode == 0 && fc >= 5 ? std::string(" ") + T("Start with 2 attribute points instead of 4.") : std::string());
            else if (fd == ESCALATION_DIFFICULTY) tip = T("Enemies grow stronger with every monster you defeat.");
            else tip = T("Changes enemy strength, starting potions and the score multiplier.");
            drawWrappedFit(window, tip, 80.f, 396.f, UI_HELP_SIZE, 640.f, 61.f, UI_HELP_COLOR);
            drawButton(window, HH_BACK_BOTTOM, T("Back"), focused(W_HH_BACK));
            return;
        }
        case HS_HERO: {
            drawTitle(T("Choose your hero"), 18.f, 32, sf::Color(235, 190, 90));
            for (int i = 0; i < ORIGINAL_CLASS_COUNT; ++i) {
                const ClassStats& c = CLASSES[i];
                const sf::FloatRect r = heroCard(i);
                const bool foc = focused(W_CLASS + i) || i == menuClass;
                const bool unlocked = classPlayable(i);
                drawCard(window, r, foc, unlocked, i == menuClass ? sf::Color(255, 215, 120) : sf::Color(150, 115, 65));
                heroFigure(i, {r.left + 27.f, r.top + r.height / 2.f + 4.f}, 0.9f, false, focused(W_CLASS + i) && unlocked, !unlocked);
                if (!unlocked) drawLock(window, {r.left + 49.f, r.top + 33.f});
                const bool won = profile.classWins & (1u << i);
                drawTextFit(window, std::string(T(c.name)) + (won ? " *" : ""), r.left + 60.f, r.top + 4.f, 15, r.width - 66.f,
                            unlocked ? c.color : sf::Color(165, 160, 158));
                if (!unlocked)
                    drawTextFit(window, daily() ? T("Not today's hero") : classUnlockHint(i), r.left + 60.f, r.top + 24.f, 11,
                                r.width - 66.f, sf::Color(194, 175, 145));
                else
                    drawTextFit(window, std::string(T(c.skills[0].name)) + " / " + T(c.skills[1].name), r.left + 60.f,
                                r.top + 24.f, 11, r.width - 66.f, sf::Color(225, 215, 200));
            }
            // the chosen hero, relic and start
            drawPanel(window, HERO_PANEL);
            const int sel = std::clamp(menuClass, 0, CLASS_COUNT - 1);
            const bool owned = !daily() && (profile.awakened >> sel & 1u);
            const bool awake = owned && playAwakened;
            if (const ArtPic* face = g_art.portraitPic(sel, awake)) {   // painted bust; the animated figure is the fallback
                const sf::Vector2f mid(HERO_PANEL.left + HERO_PANEL.width / 2.f, 126.f);
                if (awake) drawAwakenGlow(window, mid, 1.6f, time);
                g_alpha = classPlayable(sel) ? 1.f : 0.45f;
                drawIcon(window, *face, mid, 112.f);
                g_alpha = 1.f;
            } else heroFigure(sel, {HERO_PANEL.left + HERO_PANEL.width / 2.f, 140.f}, 2.1f, awake, false, !classPlayable(sel));
            const std::string name = awake ? F("Awakened {0}", T(CLASSES[sel].name)) : std::string(T(CLASSES[sel].name));
            drawTextFit(window, name, HERO_PANEL.left + HERO_PANEL.width / 2.f, 190.f, 17, HERO_PANEL.width - 16.f,
                        awake ? sf::Color(255, 215, 110) : CLASSES[sel].color, true);
            std::string attrs;
            for (int k = 0; k < ATTR_COUNT; ++k) {
                int v = CLASSES[sel].attrs[k];
                if (!daily()) v += awake ? AWAKEN_ATTR_BONUS + profile.awakeUpgrades[sel][k] : profile.upgrades[sel][k];
                attrs += std::string(T(ATTR_SHORT[k])) + " " + std::to_string(v) + "  ";
            }
            drawTextFit(window, attrs, HERO_PANEL.left + HERO_PANEL.width / 2.f, 212.f, 12, HERO_PANEL.width - 16.f,
                        sf::Color(200, 195, 185), true);
            drawTextFit(window, daily() ? F("Daily {0}", dailyDateText(today())) : std::string(T(mode == 1 ? "Infinite" : "Story")) + " - " + diffLabel(difficulty, curse),
                        HERO_PANEL.left + HERO_PANEL.width / 2.f, 232.f, 12, HERO_PANEL.width - 16.f, sf::Color(170, 160, 150), true);
            if (owned)
                drawButton(window, HH_AWAKE_TOGGLE, awake ? T("Awakened: On") : T("Awakened: Off"), focused(W_HH_AWAKE_TOGGLE), true, "", 13);
            if (veteranCurseAvailable())
                drawButton(window, HH_CURSE_VETERAN, T(veteranCursePick ? "Trial: On" : "Trial: Off"), focused(W_CURSE_VETERAN) || veteranCursePick, true, "", 11);
            drawButton(window, HH_RELIC, "", focused(W_RELIC), !daily());
            const int shownRelic = daily() ? 0 : relic;
            if (const auto* icon = g_art.iconPic(relicIcon(shownRelic))) drawIcon(window, *icon, {HH_RELIC.left + 18.f, HH_RELIC.top + 17.f}, 22.f);
            drawTextFit(window, T(RELICS[shownRelic].name), HH_RELIC.left + 36.f, HH_RELIC.top + 8.f, 13, HH_RELIC.width - 44.f,
                        daily() ? sf::Color(140, 130, 129) : sf::Color(241, 222, 186));
            drawButton(window, HH_RUN, T("Start Run"), focused(W_HH_RUN), classPlayable(sel), "", 18);
            drawButton(window, HH_BACK_BOTTOM, T("Back"), focused(W_HH_BACK));
            const char* bottoms[] = {"", "Secret Heroes", "Skins"};
            const int bids[] = {0, W_HH_SECRET, W_HH_SKINS};
            for (int i = 1; i < 3; ++i) {
                std::string label = T(bottoms[i]);
                drawButton(window, hhBottom(i), label, focused(bids[i]), true, "", 14);
            }
            if (profile.barUnlocked && !daily() && stashCount() > 0) {
                const bool has = stashPick >= 0 && stashPick < stashSlots() && profile.stash[stashPick].valid();
                drawButton(window, hhBottom(3), has ? std::string(T("Take: ")) + T(itemName(profile.stash[stashPick])) : std::string(T("Take from the bar: none")),
                           focused(W_HH_STASH) || has, true, "", 12);
            }
            const int fc = focusId >= W_CLASS && focusId < W_CLASS + ORIGINAL_CLASS_COUNT ? focusId - W_CLASS : sel;
            const ClassStats& c = CLASSES[fc];
            if (focusId == W_RELIC) tip = daily() ? T("The Daily challenge always uses Normal and no relic.")
                                                  : std::string(T(RELICS[relic].desc)) + "  -  " + T("Unlock more relics with achievements.");
            else if (focusId == W_HH_SKINS) tip = T("Change the costumes of your heroes and the look of monsters and bosses.");
            else if (focusId == W_HH_SECRET) tip = T("See the secret heroes that are coming.");
            else if (focusId == W_HH_STASH) tip = T("Click to choose an item from the bar stash to start this run with.");
            else if (focusId == W_HH_AWAKE_TOGGLE) tip = T("Awakened heroes: +3 to every attribute, 20% more damage, skills ready 1 turn sooner.");
            else if (focusId == W_CURSE_VETERAN)
                tip = T(curse < 8 ? "Veteran trial: stronger enemies as you descend."
                                  : "Veteran trial: stronger enemies from the Dragon; 3 points per level from level 10.");
            else if (daily() && !classPlayable(fc)) tip = F("Today's hero is the {0}.", T(CLASSES[dailyClass(today())].name));
            else if (!classPlayable(fc)) tip = classUnlockHint(fc);
            else if (fc == sel && awake)
                tip = std::string(T(c.skills[0].name)) + ": " + T(c.skills[0].desc) + " " + F("(Awakened: {0})", T(AWAKEN_SKILLS[fc][0])) + ".  " +
                      T(c.skills[1].name) + ": " + T(c.skills[1].desc) + " " + F("(Awakened: {0})", T(AWAKEN_SKILLS[fc][1])) + ".";
            else tip = std::string(T(c.skills[0].name)) + ": " + T(c.skills[0].desc) + ".  " + T(c.skills[1].name) + ": " + T(c.skills[1].desc) + ".";
            drawWrappedFit(window, tip, 216.f, 429.f, 13, 556.f, 67.f, sf::Color(200, 190, 175));
            return;
        }
        case HS_SKINS: {
            drawTitle(T("Skins"), 18.f, 32, sf::Color(235, 190, 90));
            for (int t = 0; t < 2; ++t)
                drawButton(window, skinTab(t), T(t == 0 ? "Heroes" : "Monsters"), focused(W_SK_TAB + t) || t == skinsTab, true, "", 14);
            if (skinsTab == 0) {
                const int sel = std::clamp(skinsSel, 0, CLASS_COUNT - 1);
                for (int i = 0; i < ORIGINAL_CLASS_COUNT; ++i) {
                    const sf::FloatRect r = skinHeroCard(i);
                    drawCard(window, r, focused(W_SK_CARD + i) || i == sel, true, i == sel ? sf::Color(255, 215, 120) : sf::Color(150, 115, 65));
                    heroFigure(i, {r.left + 22.f, r.top + r.height / 2.f + 3.f}, 0.75f, false, false, false);
                    drawTextFit(window, T(CLASSES[i].name), r.left + 48.f, r.top + 4.f, 14, r.width - 54.f, CLASSES[i].color);
                    const bool open = skinUnlocked(i, 1);
                    if (!open) drawLock(window, {r.left + 10.f, r.top + 11.f});
                    drawTextFit(window, profile.skin[i] > 0 ? std::string(T(SKIN_NAMES[profile.skin[i]])) : std::string(T(SKIN_NAMES[0])),
                                r.left + 48.f, r.top + 23.f, 11, r.width - 54.f, open ? sf::Color(225, 215, 200) : sf::Color(170, 150, 130));
                }
                drawPanel(window, SKIN_PANEL);
                heroFigure(sel, {SKIN_PANEL.left + SKIN_PANEL.width / 2.f, 190.f}, 2.6f, false, false, false);
                drawTextFit(window, T(CLASSES[sel].name), SKIN_PANEL.left + SKIN_PANEL.width / 2.f, 244.f, 17, SKIN_PANEL.width - 16.f,
                            CLASSES[sel].color, true);
                drawTextFit(window, F("Costume: {0}", T(SKIN_NAMES[profile.skin[sel]])), SKIN_PANEL.left + SKIN_PANEL.width / 2.f, 270.f, 13,
                            SKIN_PANEL.width - 16.f, sf::Color(230, 220, 200), true);
                const int next = (profile.skin[sel] + 1) % SKIN_COUNT;
                const bool can = skinUnlocked(sel, next);
                drawButton(window, SKIN_COSTUME_BTN, T("Change costume"), focused(W_SK_COSTUME), can, "", 15);
                tip = can ? F("Click to change the costume. Next: {0}.", T(SKIN_NAMES[next]))
                          : F("Win a run with the {0} to unlock the {1} costume.", T(CLASSES[sel].name), T(SKIN_NAMES[next]));
            } else {
                const auto list = skinMonsterList();
                for (int i = 0; i < static_cast<int>(list.size()); ++i) {
                    const EnemyKind k = list[i];
                    const int ki = static_cast<int>(k);
                    const sf::FloatRect r = skinMonsterCard(i);
                    const bool open = monsterSkinUnlocked(k), on = (profile.monSkin >> ki & 1u) != 0;
                    drawCard(window, r, focused(W_SK_CARD + i), open, on && open ? sf::Color(255, 215, 120) : sf::Color(150, 115, 65));
                    RS rs;
                    const float sc = ENEMIES[ki].boss || miniBoss(k) ? 0.72f : 0.95f;
                    rs.transform.translate(r.left + 40.f, r.top + 56.f).scale(sc, sc);
                    g_alpha = open ? 1.f : 0.4f;
                    drawEnemySprite(window, rs, k, time + i * 0.7f);
                    g_alpha = 1.f;
                    drawTextFit(window, T(ENEMIES[ki].name), r.left + 78.f, r.top + 6.f, 14, r.width - 84.f, ENEMIES[ki].deathColor);
                    if (!open) drawLock(window, {r.left + 10.f, r.top + 11.f});
                    if (open)
                        drawTextFit(window, on ? T("Skin on") : T("Skin off"), r.left + 78.f, r.top + 28.f, 12, r.width - 84.f,
                                    on ? sf::Color(150, 230, 150) : sf::Color(200, 190, 175));
                    else
                        drawTextFit(window, F("{0} / {1} defeated", profile.bestiary[ki], monsterSkinNeed(k)), r.left + 78.f, r.top + 28.f, 11,
                                    r.width - 84.f, sf::Color(194, 150, 130));
                }
                const int hot = focusId >= W_SK_CARD && focusId < W_SK_CARD + static_cast<int>(list.size()) ? focusId - W_SK_CARD : -1;
                if (hot >= 0) {
                    const EnemyKind k = list[hot];
                    tip = monsterSkinUnlocked(k) ? std::string(T("Click to switch between the classic look and the new skin."))
                                                 : F("Defeat it {0} more times ({1}/{2}).", monsterSkinNeed(k) - profile.bestiary[static_cast<int>(k)],
                                                     profile.bestiary[static_cast<int>(k)], monsterSkinNeed(k));
                } else tip = T("Monster skins are only a new look. Awakened monsters keep their awakened picture.");
            }
            drawWrappedFit(window, tip, 28.f, 420.f, 13, 744.f, 40.f, sf::Color(200, 190, 175));
            drawButton(window, HH_BACK_BOTTOM, T("Back"), focused(W_HH_BACK));
            return;
        }
        case HS_SECRET: {
            drawTitle(T("Secret Heroes"), 18.f, 32, sf::Color(235, 190, 90));
            for (int i = 0; i < SECRET_COUNT; ++i) {
                const sf::FloatRect r = secretCard(i);
                const bool sel = i == secretSel;
                const bool open = i == 1 && classUnlocked(static_cast<int>(ClassType::Tamer));
                drawCard(window, r, focused(W_SEC_CARD + i) || sel, true, sel ? sf::Color(200, 170, 255) : sf::Color(110, 90, 150));
                if (const ArtPic* p = g_art.lazyPic(open ? "hero_tamer_idle" : std::string("secret_") + SECRET_HEROES[i].id + "_locked")) {
                    RS rs;
                    rs.transform.translate(r.left + r.width / 2.f, r.top + 92.f).scale(1.7f, 1.7f);
                    drawPic(window, *p, rs, {0.f, 0.f}, -1.f, 1.f, sf::Color::White);
                } else drawText(window, "?", r.left + r.width / 2.f, r.top + 40.f, 44, sf::Color(150, 130, 190), true);
                drawTextFit(window, T(SECRET_HEROES[i].name), r.left + r.width / 2.f, r.top + 100.f, 14, r.width - 12.f, sf::Color(220, 205, 245), true);
                if (!open) drawLock(window, {r.left + 13.f, r.top + 13.f});
                drawTextFit(window, open ? T("Unlocked") : T("Locked"), r.left + r.width / 2.f, r.top + 120.f, 11, r.width - 12.f,
                            open ? sf::Color(150, 230, 150) : sf::Color(170, 150, 195), true);
            }
            const int hot = focusId >= W_SEC_CARD && focusId < W_SEC_CARD + SECRET_COUNT ? focusId - W_SEC_CARD : secretSel;
            const SecretHero& sh = SECRET_HEROES[std::clamp(hot, 0, SECRET_COUNT - 1)];
            const bool tamerOpen = hot == 1 && classUnlocked(static_cast<int>(ClassType::Tamer));
            drawWrappedFit(window, std::string(T(sh.name)) + ": " + (tamerOpen ? std::string(T("Unlocked")) : F("Planned unlock: {0}", T(sh.hint))), 28.f, 392.f, 14, 744.f, 38.f,
                           sf::Color(225, 212, 245));
            drawWrappedFit(window, T("The Monster Tamer is playable. The other secret heroes are planned for later updates."), 28.f, 432.f, 12, 744.f, 28.f,
                           sf::Color(170, 160, 150));
            drawButton(window, HH_BACK_BOTTOM, T("Back"), focused(W_HH_BACK));
            return;
        }
        case HS_AWAKEN: {
            drawTitle(T("Hero Awakening"), 18.f, 34, sf::Color(255, 215, 110));
            drawBlessing(window, profile.blessing, 62.f);
                for (int i = 0; i < ORIGINAL_CLASS_COUNT; ++i) {
                const sf::FloatRect r = awakenCard(i);
                const bool owned = profile.awakened >> i & 1u;
                const bool open = classUnlocked(i);
                drawCard(window, r, focused(W_HH_AW_HERO + i) || i == awakenClass, open,
                         owned ? sf::Color(255, 210, 100) : i == awakenClass ? sf::Color(255, 215, 120) : sf::Color(150, 115, 65));
                heroFigure(i, {r.left + 34.f, r.top + 50.f}, 1.25f, owned || i == awakenClass, false, !open);
                drawTextFit(window, std::string(T(CLASSES[i].name)), r.left + 66.f, r.top + 8.f, 15, r.width - 72.f,
                            owned ? sf::Color(255, 215, 110) : open ? sf::Color(230, 220, 205) : sf::Color(150, 145, 140));
                const std::string status = owned ? std::string(T("Awakened")) : open ? F("{0} points", AWAKEN_COST) : std::string(T("Locked"));
                drawTextFit(window, status, r.left + 66.f, r.top + 30.f, 12, r.width - 72.f,
                            owned ? sf::Color(150, 230, 150) : open ? sf::Color(255, 220, 120) : sf::Color(190, 120, 110));
            }
            const int a = std::clamp(awakenClass, 0, CLASS_COUNT - 1);
            const bool owned = profile.awakened >> a & 1u;
            drawWrappedFit(window, F("Awakened {0}: +{1} to every attribute, 20% more damage, skills ready 1 turn sooner, and starting stats can be upgraded up to +{2}.",
                                     T(CLASSES[a].name), AWAKEN_ATTR_BONUS, AWAKEN_UPGRADE_MAX) + "  " +
                               T(CLASSES[a].skills[0].name) + ": " + T(AWAKEN_SKILLS[a][0]) + ".  " +
                               T(CLASSES[a].skills[1].name) + ": " + T(AWAKEN_SKILLS[a][1]) + ".",
                           28.f, 384.f, 13, 530.f, 76.f, sf::Color(220, 205, 180));
            drawButton(window, HH_BUY, owned ? T("Awakened") : F("Awaken ({0})", AWAKEN_COST), focused(W_HH_BUY),
                       !owned && classUnlocked(a) && profile.blessing >= AWAKEN_COST, "", 15);
            drawButton(window, HH_BACK_BOTTOM, T("Main Menu"), focused(W_HH_BACK));
            drawButton(window, HH_RIGHT_BOTTOM, T("Upgrade Heroes"), focused(W_HH_UPGRADES));
            return;
        }
        case HS_UPGRADE: {
            drawTitle(T("Upgrade Heroes"), 18.f, 34, sf::Color(235, 190, 90));
            drawBlessing(window, profile.blessing, 58.f);
            for (int i = 0; i < CLASS_COUNT; ++i) {
                const sf::FloatRect r = upgradeHero(i);
                const bool owned = profile.awakened >> i & 1u;
                drawCard(window, r, focused(W_HH_UP_HERO + i) || i == upgradeClass, true,
                         i == upgradeClass ? sf::Color(255, 215, 120) : sf::Color(150, 115, 65));
                heroFigure(i, {r.left + 22.f, r.top + 25.f}, 0.75f, owned && upgradeAwake && i == upgradeClass, false, false);
                drawTextFit(window, T(CLASSES[i].name), r.left + 46.f, r.top + 13.f, 13, r.width - 50.f,
                            owned ? sf::Color(255, 215, 110) : sf::Color(230, 220, 205));
            }
            const int u = std::clamp(upgradeClass, 0, CLASS_COUNT - 1);
            const bool owned = profile.awakened >> u & 1u;
            const bool awake = owned && upgradeAwake;
            drawButton(window, HH_UP_MODE, awake ? F("Awakened {0}", T(CLASSES[u].name)) : F("{0} (normal)", T(CLASSES[u].name)),
                       focused(W_HH_UP_MODE), true, "", 14);
            const auto& table = awake ? profile.awakeUpgrades : profile.upgrades;
            const int cap = awake ? AWAKEN_UPGRADE_MAX : UPGRADE_MAX;
            for (int k = 0; k < ATTR_COUNT; ++k) {
                const sf::FloatRect plus = upgradePlus(k);
                const sf::FloatRect row(384.f, plus.top, 316.f, plus.height);
                drawCard(window, row, false);
                const int level = table[u][k];
                const int base = CLASSES[u].attrs[k] + (awake ? AWAKEN_ATTR_BONUS : 0);
                drawTextFit(window, T(ATTR_NAMES[k]), row.left + 10.f, row.top + 4.f, 15, 150.f, sf::Color(235, 225, 210));
                drawText(window, F("{0} -> {1}", base, base + level), row.left + 10.f, row.top + 24.f, 13, sf::Color(200, 190, 175));
                for (int d = 0; d < cap; ++d) {   // one pip per point bought
                    sf::RectangleShape pip({awake ? 10.f : 20.f, 10.f});
                    pip.setPosition(row.left + 140.f + d * (awake ? 16.f : 32.f), row.top + 28.f);
                    pip.setFillColor(d < level ? sf::Color(255, 210, 90) : sf::Color(70, 58, 50));
                    window.draw(pip);
                }
                drawButton(window, plus, level >= cap ? T("Max") : "+", focused(W_HH_UP_ATTR + k),
                           level < cap && profile.blessing >= upgradeCost(level, awake), level >= cap ? "" : std::to_string(upgradeCost(level, awake)), 18);
            }
            drawWrapped(window, awake ? F("Awakened heroes can raise each starting stat by up to {0} points.", AWAKEN_UPGRADE_MAX)
                                      : F("Each starting stat can be raised by up to {0} points. It applies to every run (not the Daily).", UPGRADE_MAX),
                        384.f, 392.f, 12, 392.f, 15.f, sf::Color(185, 175, 160), 3);
            drawButton(window, HH_BACK_BOTTOM, T("Back"), focused(W_HH_BACK));
            return;
        }
    }
}
