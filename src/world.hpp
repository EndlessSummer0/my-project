// world.hpp - window setup, hero stats, rooms, the dungeon map, exploration,
// merchants, campfires, treasure and the character sheet.
#pragma once
#include "game.hpp"
#include "room_decor.hpp"

// ---------- Setup ----------
Game::Game() {
    loadSettings();
    loadProfile();
    difficulty = std::clamp(profile.difficulty, 0, DIFFICULTY_COUNT - 1);
    mode = adventureMode = std::clamp(profile.mode, 0, MODE_DAILY);
    relic = std::clamp(profile.relic, 0, RELIC_COUNT - 1);
    curse = std::clamp(profile.curse, 0, profile.curseUnlocked);
    if (RELICS[relic].ach >= 0 && !(profile.ach >> RELICS[relic].ach & 1u)) relic = 0;
    createWindow(settings.fullscreen);
    g_art.load();
    createDotTextures(softDotTex, hardDotTex);
    // Supersample the procedural background without requiring a full 2x texture.
    if (bgTex.create(WIN_W * BG_SCALE, MAP_H * TILE * BG_SCALE)) {
        bgTex.setSmooth(true);
        bgTex.setView(sf::View(sf::FloatRect(0.f, 0.f, WIN_W * 1.f, STAGE_H)));
    } else {
        std::cerr << "Warning: could not create the background texture.\n";
    }
    // Broad, bilinearly filtered light gradients need a much smaller render target.
    lightingOk = lightTex.create(WIN_W / LIGHT_SCALE, MAP_H * TILE / LIGHT_SCALE);
    if (lightingOk) {
        lightTex.setSmooth(true);
        lightTex.setView(sf::View(sf::FloatRect(0.f, 0.f, WIN_W * 1.f, STAGE_H)));
    }
    if (wallTex.create(2 * TILE * BG_SCALE, 2 * TILE * BG_SCALE)) {
        wallTex.setView(sf::View(sf::FloatRect(0.f, 0.f, 2.f * TILE, 2.f * TILE)));
        wallTex.setRepeated(true);
        wallTex.setSmooth(true);
    }
    particles.reserve(MAX_PARTICLES);
    audio.init();
    applySettings();
    audio.playTrack(Track::Menu);
}

// Opens the window either fullscreen (desktop resolution) or as a large window.
void Game::createWindow(bool fs) {
    settings.fullscreen = fs;
    const sf::VideoMode desktop = sf::VideoMode::getDesktopMode();
    if (fs) {
        window.create(desktop, "Delve or Defend", sf::Style::Fullscreen);
    } else {
        // biggest size that fits comfortably on the desktop, keeping the game's shape
        const float k = std::max(1.f, std::min(desktop.width * 0.85f / WIN_W, desktop.height * 0.85f / WIN_H));
        window.create(sf::VideoMode(static_cast<unsigned>(WIN_W * k), static_cast<unsigned>(WIN_H * k)),
                      "Delve or Defend", sf::Style::Default);
    }
    // VSync gives the smoothest motion (frames line up with the screen refresh).
    // run() caps rendering at 60 FPS if synchronization is unavailable or the display refreshes faster.
    window.setFramerateLimit(window.hasFocus() ? 0 : 30);
    window.setVerticalSyncEnabled(true);
    pacing = Pacing::Probe;
    pacingFrames = 0;
    pacingTime = 0.f;
    window.setKeyRepeatEnabled(true);
    window.setJoystickThreshold(20.f);
    setWindowIcon();
    updateView();
}

// Scales the game to fill the whole window without stretching it. The 800x520 game
// area stays in the centre; extra space becomes a margin filled with wall art.
void Game::updateView() {
    const sf::Vector2u size = window.getSize();
    const float sx = static_cast<float>(size.x) / WIN_W, sy = static_cast<float>(size.y) / WIN_H;
    const float scale = std::min(sx, sy);
    const float vw = size.x / scale, vh = size.y / scale;
    viewRect = sf::FloatRect(-(vw - WIN_W) / 2.f, -(vh - WIN_H) / 2.f, vw, vh);
    gameView = sf::View(viewRect);
    g_textScale = std::clamp(scale, 1.f, 4.f);
}

// Draws the Swordsman into a small image and uses it as the window/taskbar icon.
void Game::setWindowIcon() {
    sf::RenderTexture rt;
    if (!rt.create(64, 64)) return;
    rt.clear(sf::Color::Transparent);
    RS rs;
    rs.transform.translate(30.f, 36.f).scale(1.9f, 1.9f);
    drawHeroSprite(rt, rs, ClassType::Swordsman, 0.f, false, 0.f);
    rt.display();
    const sf::Image img = rt.getTexture().copyToImage();
    window.setIcon(64, 64, img.getPixelsPtr());
}

void Game::applySettings() {
    audio.musicVolume = muted ? 0.f : settings.music / 100.f;
    audio.sfxVolume = muted ? 0.f : settings.sfx / 100.f;
    g_lang = std::clamp(settings.lang, 0, LANG_COUNT - 1);
}

// ---------- Effects ----------
void Game::burst(sf::Vector2f pos, int count, sf::Color col, float spMin, float spMax, float sizeMin, float sizeMax,
                 float life, float gravity, bool glow, float drag) {
    count = std::min(count, static_cast<int>(MAX_PARTICLES) - static_cast<int>(particles.size()));
    for (int i = 0; i < count; ++i) {
        const float a = randFloat(0.f, 2.f * PI);
        const float sp = randFloat(spMin, spMax);
        const float l = life * randFloat(0.6f, 1.2f);
        particles.push_back(Particle{pos, {std::cos(a) * sp, std::sin(a) * sp}, l, l,
                                     randFloat(sizeMin, sizeMax), gravity, drag, col, glow});
    }
}

// Damage numbers jump up and fall back with a little arc.
void Game::floatText(sf::Vector2f pos, const std::string& s, sf::Color col, unsigned size, float delay, bool big) {
    const sf::Vector2f vel(randFloat(-30.f, 30.f), big ? -120.f : -70.f);
    texts.push_back(FloatText{pos + sf::Vector2f(randFloat(-8.f, 8.f), 0.f), vel, s, col, big ? 1.3f : 1.1f, delay, size, big});
}

void Game::fx(FxKind k, sf::Vector2f pos, sf::Color col, float dur, float delay, float size, float rot) {
    fxs.push_back(Fx{k, pos, 0.f, dur, delay, rot, size, col});
}

void Game::clearEffects() {
    particles.clear();
    texts.clear();
    projectiles.clear();
    fxs.clear();
}

sf::Color Game::projColor(ProjKind k) {
    switch (k) {
        case ProjKind::Fireball: return sf::Color(255, 150, 40);
        case ProjKind::DarkOrb:  return sf::Color(200, 80, 255);
        case ProjKind::Drain:    return sf::Color(255, 60, 90);
        case ProjKind::Frost:    return sf::Color(150, 220, 255);
        case ProjKind::Arcane:   return sf::Color(170, 140, 255);
        case ProjKind::Venom:    return sf::Color(140, 255, 90);
        case ProjKind::Holy:     return sf::Color(255, 240, 160);
        case ProjKind::Bomb:     return sf::Color(255, 170, 60);
        default:                 return sf::Color(255, 240, 200);
    }
}

// ---------- Hero stats ----------
// Derives every secondary stat from the four attributes, the level, gear and perks.
void Game::deriveStats(Hero& h) {
    const ClassStats& c = CLASSES[static_cast<int>(h.cls)];
    int g[STAT_COUNT];
    for (int s = 0; s < STAT_COUNT; ++s) {
        g[s] = h.bonus[s];
        for (const Item& it : h.equip) if (it.valid()) g[s] += it.stat[s];
    }
    auto perk = [&](int tier, int choice) { return h.perk[tier] == choice; };
    switch (h.cls) {
        case ClassType::MartialArtist:
            if (perk(2, 1)) { g[ST_HP] += 15; g[ST_DEF] += 4; }
            break;
        case ClassType::Necromancer:
            if (perk(2, 1)) { g[ST_MAG] += 5; g[ST_RES] += 4; }
            break;
        case ClassType::Runesmith:
            if (perk(2, 1)) { g[ST_DEF] += 5; g[ST_RES] += 5; }
            break;
        case ClassType::Samurai:
            if (perk(1, 0)) g[ST_CRIT] += 8;
            if (perk(2, 1)) { g[ST_DEF] += 4; g[ST_RES] += 4; }
            break;
        case ClassType::Lancer:
            if (perk(2, 1)) { g[ST_HP] += 20; g[ST_DEF] += 3; }
            break;
        case ClassType::Spellblade:
            if (perk(2, 0)) { g[ST_ATK] += 5; g[ST_MAG] += 5; }
            if (perk(2, 1)) { g[ST_RES] += 6; g[ST_MP] += 12; }
            break;
        case ClassType::Swordsman: if (perk(2, 1)) { g[ST_DEF] += 4; g[ST_RES] += 4; } break;
        case ClassType::Archer:    if (perk(1, 1)) g[ST_CRIT] += 12; if (perk(2, 1)) g[ST_DODGE] += 10; break;
        case ClassType::Berserker: if (perk(0, 1)) { g[ST_HP] += 25; g[ST_DEF] += 2; } break;
        case ClassType::Rogue:     if (perk(2, 1)) g[ST_DODGE] += 10; break;
        case ClassType::Paladin:   if (perk(2, 0)) { g[ST_ATK] += 6; g[ST_MAG] += 6; } break;
        default: break;
    }
    {   // awakened perks (levels 3, 6, 9)
        auto ap = [&](AwakePerk k) { return awakePerkCount(h.awakened, static_cast<int>(h.cls), h.level, h.aperk, k); };
        g[ST_HP] += 30 * ap(AP_HP);
        g[ST_ATK] += 6 * ap(AP_POWER);
        g[ST_MAG] += 6 * ap(AP_POWER);
        g[ST_DEF] += 5 * ap(AP_GUARD);
        g[ST_RES] += 5 * ap(AP_GUARD);
        g[ST_CRIT] += 10 * ap(AP_CRIT);
        g[ST_DODGE] += 8 * ap(AP_DODGE);
    }
    const int* a = h.attr;
    h.maxHp = c.baseHp + 8 * a[CON] + 5 * (h.level - 1) + g[ST_HP];
    if (h.bloodOath) h.maxHp -= bloodOathHpCost(h.maxHp, h.bloodOathRarity);
    h.maxMp = (c.usesMana ? 10 + 5 * a[INT] : 14 + 3 * a[CON]) + g[ST_MP];
    h.atk   = c.baseAtk + (c.dexWeapon ? a[STR] + 2 * a[DEX] : 2 * a[STR] + a[DEX] / 2) + g[ST_ATK];
    h.mag   = c.baseMag + 2 * a[INT] + g[ST_MAG];
    h.def   = c.baseDef + a[CON] / 2 + g[ST_DEF];
    h.mr    = c.baseMr + a[INT] / 2 + g[ST_RES];
    h.crit  = std::min(60, c.baseCrit + a[DEX] + g[ST_CRIT]);
    h.dodge = std::min(40, c.baseDodge + a[DEX] / 2 + g[ST_DODGE]);
}

// Recomputes stats; any growth of max HP / MP is also added to the current value.
void Game::recalcStats() {
    const int oldHp = hero.maxHp, oldMp = hero.maxMp;
    deriveStats(hero);
    hero.hp = std::clamp(hero.hp + std::max(0, hero.maxHp - oldHp), 1, hero.maxHp);
    hero.mp = std::clamp(hero.mp + std::max(0, hero.maxMp - oldMp), 0, hero.maxMp);
}

bool Game::heroRaging() const {
    if (hero.cls != ClassType::Berserker) return false;
    return hero.hp * 10 < hero.maxHp * (hasPerk(2, 1) ? 6 : 4);
}

void Game::unlock(Ach a) {
    if (kingActive) return;
    if (profile.ach >> a & 1u) return;
    profile.ach |= 1ull << a;
    std::string text = T(ACHIEVEMENTS[a].name);
    for (const RelicDef& r : RELICS)
        if (r.ach == a) text += "  -  " + F("Relic unlocked: {0}", T(r.name));
    toast(T("Achievement unlocked!"), text, sf::Color(255, 215, 90));
    playLater(Sfx::Unlock, 0.2f);
    saveProfile();
}

void Game::checkGoldAchievement() { if (hero.gold >= 300) unlock(ACH_RICH); }

void Game::gainGold(int g) {
    hero.gold += g;
    if (g > 0) hero.stats.goldEarned += g;
    checkGoldAchievement();
}

// Puts an item in the bag. If the bag is full it is sold on the spot.
bool Game::addItem(const Item& it, bool announce) {
    if (it.rarity == R_LEGEND) unlock(ACH_LEGEND);
    const Item& best = hero.stats.bestItem;
    if (!best.valid() || it.rarity > best.rarity || (it.rarity == best.rarity && itemValue(it) > itemValue(best)))
        hero.stats.bestItem = it;
    if (static_cast<int>(hero.bag.size()) >= BAG_SIZE) {
        const int g = itemValue(it) * 2 / 5;
        gainGold(g);
        addLog(F("Your bag is full: {0} sold for {1} gold.", T(itemName(it)), g));
        return false;
    }
    hero.bag.push_back(it);
    if (announce) {
        toast(F("New {0} item!", T(RARITY_NAMES[it.rarity])), std::string(T(itemName(it))) + "  -  " + T("press C to equip"),
              RARITY_COLORS[it.rarity]);
        addLog(F("Found: {0} ({1})", T(itemName(it)), T(RARITY_NAMES[it.rarity])));
    }
    return true;
}

// ---------- Daily challenge ----------
// Everyone who plays on the same date gets the same seed and hero, so scores can be compared.
unsigned dailyHash(unsigned x) {
    x = (x + 0x9E3779B9u) * 0x85EBCA6Bu;
    x ^= x >> 13;
    x *= 0xC2B2AE35u;
    x ^= x >> 16;
    return x;
}
unsigned dailySeed(int day) { return dailyHash(static_cast<unsigned>(day)) | 1u; }
int dailyClass(int day) { return static_cast<int>(dailyHash(static_cast<unsigned>(day) * 31u + 7u) % ORIGINAL_CLASS_COUNT); }
std::string dailyDateText(int day) {
    char buf[16];
    std::snprintf(buf, sizeof buf, "%04d-%02d-%02d", day / 10000, day / 100 % 100, day % 100);
    return buf;
}
int Game::today() const {
    if (dailyOverride > 0) return dailyOverride;
    const std::time_t now = std::time(nullptr);
    const std::tm* t = std::localtime(&now);
    return t ? (t->tm_year + 1900) * 10000 + (t->tm_mon + 1) * 100 + t->tm_mday : 20260101;
}

// ---------- Runs, rooms and the map ----------
Theme Game::themeForDepth(int d) const {
    if (d <= queenDepth()) return DEPTHS[storyPoolDepth(d)].theme;
    if ((d - queenDepth()) % bossSpacing() == 0) return ((d - queenDepth()) / bossSpacing()) % 2 ? Theme::Lair : Theme::Throne;
    const Theme pool[] = {Theme::Moss, Theme::Bones, Theme::Swamp, Theme::Crypt, Theme::Hall, Theme::Forge, Theme::Hell};
    return pool[(runSeed / 7 + static_cast<unsigned>(d) * 2654435761u) % 7];
}

void Game::applyRelicStats(int id, int dir) {
    switch (id) {
        case 3: hero.bonus[ST_DEF] += 3 * dir; hero.bonus[ST_RES] += 3 * dir; break;
        case 4: hero.bonus[ST_ATK] += 3 * dir; hero.bonus[ST_MAG] += 3 * dir; break;
        case 5: hero.bonus[ST_HP] += 25 * dir; break;
        case 6: hero.bonus[ST_CRIT] += 6 * dir; break;
        case 7: hero.bonus[ST_ATK] += 4 * dir; hero.bonus[ST_HP] += 10 * dir; break;
        case 9: hero.bonus[ST_RES] += 4 * dir; hero.bonus[ST_CRIT] += 4 * dir; break;
        default: break;
    }
}

void Game::newRun(ClassType c) {
    legacyHeroRoute = false;
    lastHitKind = -1;
    curseDepthBalance = storyCurseSetup();
    const ClassStats& s = CLASSES[static_cast<int>(c)];
    hero = Hero{};
    resetMercs();
    tamerHitSerial = 0;
    petCommand = false;
    fountainLoss = 0;
    shrineCurse = false;
    hero.cls = c;
    g_art.loadHeroMotion(c);
    // Upgrades bought with blessing points raise the starting attributes (not in the Daily,
    // where everyone plays the same hero). The class table stays as it is: Demon King
    // invaders use it too.
    const int ci = static_cast<int>(c);
    hero.awakened = !daily() && playAwakened && (profile.awakened >> ci & 1u);
    veteranCurseRun = curseDepthBalance && hero.awakened && curse >= 3 && veteranCursePick;
    storyAwakenedTrial = veteranCurseRun;
    for (int i = 0; i < ATTR_COUNT; ++i) {
        hero.attr[i] = s.attrs[i];
        if (daily()) continue;
        hero.attr[i] += hero.awakened ? AWAKEN_ATTR_BONUS + profile.awakeUpgrades[ci][i] : profile.upgrades[ci][i];
    }
    // Starting points at Curse 5+ are a base Story rule, independent of Veteran Trial.
    hero.statPoints = curseDepthBalance && curse >= 5 ? 2 : 4;
    Item w;                                   // a plain starting weapon
    w.slot = SLOT_WEAPON;
    w.kind = s.weapon;
    w.stat[(c == ClassType::Mage || c == ClassType::Necromancer) ? ST_MAG : ST_ATK] = 2;
    hero.equip[SLOT_WEAPON] = w;
    hero.cons[C_POTION] = diff().potions - (cursed(CU_POTION) ? 1 : 0);
    hero.cons[C_ETHER] = 1;
    hero.gold = 20;
    switch (relic) {
        case 1: hero.cons[C_POTION] += 1; hero.cons[C_ETHER] += 1; break;
        case 2: hero.gold += 60; break;
        case 8: hero.cons[C_BOMB] += 2; break;
        default: break;
    }
    applyRelicStats(relic, 1);
    deriveStats(hero);
    hero.hp = hero.maxHp;
    hero.mp = hero.maxMp;
    runSeed = daily() ? dailySeed(dailyDay) : std::random_device{}() | 1u;
    depth = 0;
    path.clear();
    options.clear();
    runActive = true;
    runEliteKills = 0;
    log.clear();
    turnCount = 0;
    addLog(hero.awakened ? F("You are an awakened {0}. Good luck.", T(s.name)) : F("You are a {0}. Good luck.", T(s.name)));
    audio.play(Sfx::Click);
    beginNode(NodeType::Fight, static_cast<int>(themeForDepth(0)));
    contextTip(TipAttributes, hero.statPoints == 2 ? "Spend your 2 starting attribute points in the character sheet."
                                                   : "Spend your 4 starting attribute points in the character sheet.");
}

void Game::beginNode(NodeType type, int themeIdx) {
    nodeType = type;
    theme = static_cast<Theme>(themeIdx);
    path.resize(depth);
    path.push_back(static_cast<int>(type));
    loadRoom();
    saveRun();                               // save the newly generated room and its entry stats
}

// Builds the current room. Its random content depends only on the run seed and the
// depth, so loading a saved game recreates exactly the same room.
void Game::loadRoom(int savedEntryKills) {
    mysteryFight = -1;
    battleBlessing = BossBlessing::None;
    roomEntryKills = savedEntryKills >= 0 ? savedEntryKills : hero.kills;
    rng.seed(runSeed * 31u + static_cast<unsigned>(depth) * 104729u + static_cast<unsigned>(nodeType));
    mobs.clear();
    props.clear();
    altarOffers.fill({-1, R_RARE});
    altarChoice = AltarChoice::None;
    staticLights.clear();
    clearEffects();
    ambient.clear();
    toasts.clear();
    hasTarget = false;
    battleMob = -1;
    state = State::Exploring;
    hero.pos = sf::Vector2f(1.5f * TILE, DOOR_Y * TILE + TILE / 2.f);
    hero.facing = 1.f;
    hero.safeTimer = 0.6f;
    const sf::Vector2f centre(MAP_W / 2.f * TILE, DOOR_Y * TILE + TILE / 2.f);
    switch (nodeType) {
        case NodeType::Fight:
        case NodeType::Elite:
        case NodeType::Boss:
        case NodeType::Cursed:
            spawnMobs();
            break;
        case NodeType::Shop:
            props.push_back(Prop{PROP_MERCHANT, centre});
            genShop();
            break;
        case NodeType::Rest:
            props.push_back(Prop{PROP_FIRE, centre});
            break;
        case NodeType::Altar:
            props.push_back(Prop{PROP_ALTAR, centre});
            rollAltarOffers();
            break;
        case NodeType::Mystery:
            mysteryEvent = static_cast<int>(rng() % std::size(MYSTERIES));
            props.push_back(Prop{PROP_MYSTERY, centre});
            break;
        case NodeType::Passage:
            break;
        case NodeType::Treasure:
            props.push_back(Prop{PROP_CHEST, centre});
            treasureOpened = false;
            treasureMimic = depth >= 3 && chance(22);
            treasureGold = randInt(25, 45) + depth * 6;
            treasureItem = genItem(randInt(0, SLOT_COUNT - 1), chance(30 + depth * 2) ? R_EPIC : R_RARE, depth, hero.cls);
            if (chance(std::min(5, 1 + depth / 4))) treasureItem = genItem(randInt(0, SLOT_COUNT - 1), R_LEGEND, depth, hero.cls);
            break;
    }
    buildBackground();
    rng.seed(std::random_device{}());
    fade = 1.f;
    const Track tr = nodeType == NodeType::Boss ? Track::Boss
                   : (nodeType == NodeType::Fight || nodeType == NodeType::Elite || nodeType == NodeType::Cursed) ? Track::Explore
                   : nodeType == NodeType::Altar ? Track::ExploreAltar   // the exploration theme with its unsettling layer
                                                 : Track::Calm;
    audio.playTrack(tr, themeDef().musicPitch);
    addLog(F("Depth {0}: {1}", depth, T(themeDef().name)));
    if (nodeType == NodeType::Boss) {
        const EnemyKind k = mobs.empty() ? EnemyKind::Queen : mobs[0].squad[0].kind;
        addLog(k == EnemyKind::Queen ? T("A cold voice echoes: \"Kneel, mortal.\"") : T("Something huge breathes in the dark..."));
    }
    if (nodeType == NodeType::Shop) addLog(T("A merchant has set up shop here."));
    if (nodeType == NodeType::Rest) addLog(T("A warm campfire crackles. Walk to it to rest."));
    if (nodeType == NodeType::Altar) addLog(T("A Cursed Altar offers a bargain. Approach it to see the terms."));
    if (nodeType == NodeType::Treasure) addLog(T("A treasure chest! Walk to it to open it."));
    if (nodeType == NodeType::Cursed) addLog(T("Cursed elites stalk this room. Defeat them all for a Legendary prize."));
}

void awakenEnemy(Enemy& enemy) {
    if (enemy.awakened) return;
    enemy.awakened = true;
    const auto scale = [](int value, int percent) {
        return static_cast<int>(std::min<long long>(std::numeric_limits<int>::max(),
                                                   (value * static_cast<long long>(percent) + 50) / 100));
    };
    const int maxHp = scale(enemy.maxHp, 115);
    if (enemy.hp > 0) enemy.hp += maxHp - enemy.maxHp;
    enemy.maxHp = maxHp;
    enemy.atk = scale(enemy.atk, 108);
    enemy.shownHp = enemy.ghostHp = static_cast<float>(enemy.hp);
}

bool Game::allEnemiesAwakened(int atDepth) const {
    if (kingActive || daily()) return false;
    if (difficulty == ESCALATION_DIFFICULTY) return atDepth >= 3 * bossSpacing();
    return !endless() && difficulty == CURSE_DIFFICULTY && curse >= 9;
}

int Game::awakenedEncounter(NodeType type, int atDepth) const {
    const bool regular = type == NodeType::Fight || type == NodeType::Elite || type == NodeType::Cursed;
    if (!regular && type != NodeType::Boss) return 0;
    if (allEnemiesAwakened(atDepth)) return 3;
    if (kingActive || daily() || endless() || difficulty != CURSE_DIFFICULTY || curse < 3) return 0;
    unsigned roll = runSeed ^ (static_cast<unsigned>(atDepth) * 0x9e3779b9u)
                            ^ (static_cast<unsigned>(type) * 0x85ebca6bu);
    roll ^= roll >> 16; roll *= 0x7feb352du; roll ^= roll >> 15;
    if (type == NodeType::Boss) {
        if (!miniBoss(bossAtDepth(atDepth))) return 0;
        return curse == 8 || (curse == 7 && roll % 100 < 50) ? 1 : 0;
    }
    static constexpr int regularChance[] = {0, 0, 10, 15, 30, 75};
    static constexpr int eliteChance[] = {15, 25, 30, 40, 60, 100};
    const int index = std::min(curse, 8) - 3;
    const int chance = type == NodeType::Fight ? regularChance[index] : eliteChance[index];
    return static_cast<int>(roll % 100) < chance ? (curse == 8 ? 2 : 1) : 0;
}

Enemy Game::makeEnemy(EnemyKind k, bool follower, int elite) {
    const EnemyStats& st = ENEMIES[static_cast<int>(k)];
    // Story depths are squeezed back onto the old 12-depth strength curve; Endless carries on from there.
    constexpr int strengthQueenDepth = STRENGTH_QUEEN_DEPTH;
    const int strength = depth <= queenDepth() ? depth * strengthQueenDepth / queenDepth()
                                              : depth - (queenDepth() - strengthQueenDepth);
    const int over = std::max(0, strength - st.nativeDepth);
    float hpMul = diff().hpMul * (1.f + 0.05f * over) * (follower ? 0.7f : 1.f);
    float atkMul = diff().atkMul * (1.f + 0.035f * over) * (follower ? 0.8f : 1.f);
    if (endless() && depth > queenDepth()) {
        hpMul *= 1.f + 0.09f * (depth - queenDepth());
        atkMul *= 1.f + 0.06f * (depth - queenDepth());
    }
    Enemy e;
    e.kind = k;
    e.elite = elite;
    e.follower = follower;
    if (elite >= 0) hpMul *= 1.6f;
    if (cursed(CU_ATK1)) atkMul *= 1.1f;
    if (cursed(CU_ATK2)) atkMul *= 1.1f;
    if (cursed(CU_HP)) hpMul *= 1.1f;
    if (cursed(CU_ELITE_HP) && elite >= 0) hpMul *= 1.2f;
    if (cursed(CU_BOSS_HP) && st.boss) hpMul *= 1.25f;
    if (curseDepthBalance && storyCurseSetup()) {
        if (veteranCurseRun && hero.awakened && curse >= 8 && depth >= dragonDepth()) {
            const float step = (curse - 7) / 3.f;
            hpMul *= 1.f + (st.boss ? .25f : .10f) * step;
            atkMul *= 1.f + (st.boss ? .15f : .10f) * step;
        }
        const float ramp = std::clamp((depth - dragonDepth()) /
            static_cast<float>(queenDepth() - dragonDepth()), 0.f, 1.f);
        const float curseSeverity = static_cast<float>(curse) / 10.f;
        const float pressure = ramp * (.35f + .65f * curseSeverity);
        hpMul *= 1.f + (st.boss ? .20f : .17f) * pressure;
        atkMul *= 1.f + (st.boss ? .11f : .13f) * pressure;
    }
    if (curseDepthBalance && veteranCurseRun && storyCurseSetup() && hero.awakened && curse >= 3 && curse <= 7) {
        const int start = bossSpacing() / 2;
        const float ramp = std::clamp((depth - start) / static_cast<float>(queenDepth() - start), 0.f, 1.f);
        const float step = static_cast<float>(curse - 3) / 4.f;
        hpMul *= 1.f + ramp * (.14f + .24f * step);
        atkMul *= 1.f + ramp * (.09f + .15f * step);
    }
    if (elite == ELITE_BERSERK) atkMul *= 1.3f;
    e.hp = e.maxHp = std::max(5, static_cast<int>(st.hp * hpMul));
    e.atk = std::max(3, static_cast<int>(std::round(st.atk * atkMul)));
    e.def = st.def + (elite == ELITE_ARMORED ? 6 : 0);
    e.mr = st.mr + (elite == ELITE_ARMORED ? 6 : 0);
    if (difficulty == ESCALATION_DIFFICULTY) {
        const double multiplier = escalationMultiplier(roomEntryKills);
        const auto scale = [multiplier](int stat) {
            return static_cast<int>(std::round(std::min(stat * multiplier, static_cast<double>(std::numeric_limits<int>::max()))));
        };
        e.hp = e.maxHp = scale(e.maxHp);
        e.atk = scale(e.atk);
        e.def = scale(e.def);
        e.mr = scale(e.mr);
    }
    e.dodgeBonus = elite == ELITE_SWIFT ? 20 : 0;
    e.animOffset = randFloat(0.f, 10.f);
    e.shownHp = e.ghostHp = static_cast<float>(e.hp);
    if (allEnemiesAwakened(depth)) awakenEnemy(e);
    return e;
}

Enemy Game::makeGuardianAdd(EnemyKind boss) {
    Enemy add = makeEnemy(baseEnemy(boss), true, ELITE_NONE);
    add.hp = add.maxHp = std::max(1, add.maxHp / 2);
    if (awakenedEncounter(NodeType::Boss, depth)) awakenEnemy(add);
    add.shownHp = add.ghostHp = static_cast<float>(add.hp);
    return add;
}

// Story has a boss every six depths in new runs and every four depths in legacy saves.
// Each run picks which mini-boss guards those depths from its seed. Queen means "no mini-boss here".
EnemyKind areaGuardian(int depth, unsigned seed, int spacing = BOSS_SPACING) {
    static const EnemyKind early[] = {EnemyKind::SlimeKing, EnemyKind::BoneLord, EnemyKind::Matriarch, EnemyKind::Lich,
                                      EnemyKind::GoblinElder};
    static const EnemyKind late[] = {EnemyKind::OgreChief, EnemyKind::ForgeTitan, EnemyKind::PitLord,
                                     EnemyKind::VampireLord, EnemyKind::MimicKing};
    const unsigned pick = (seed / 13u) ^ (seed >> 17);
    if (depth == spacing) return early[pick % std::size(early)];
    if (depth == 3 * spacing) return late[pick % std::size(late)];
    return EnemyKind::Queen;
}

EnemyKind Game::bossAtDepth(int d) const {
    if (!endless() && miniBoss(areaGuardian(d, runSeed, bossSpacing()))) return areaGuardian(d, runSeed, bossSpacing());
    if (endless() && difficulty == ESCALATION_DIFFICULTY && (d == bossSpacing() || d == 3 * bossSpacing()))
        return areaGuardian(d, runSeed, bossSpacing());
    if (!endless() || d <= queenDepth()) return d == dragonDepth() ? EnemyKind::Dragon : EnemyKind::Queen;
    return ((d - queenDepth()) / bossSpacing()) % 2 ? EnemyKind::Dragon : EnemyKind::Queen;
}

void Game::spawnMobs() {
    const float doorY = DOOR_Y * TILE + TILE / 2.f;
    const int awakened = awakenedEncounter(nodeType, depth);
    if (nodeType == NodeType::Boss) {
        const EnemyKind k = bossAtDepth(depth);
        Mob m;
        const int count = k == EnemyKind::Dragon && hero.altarTrial == AltarTrial::Dragons ? 3 : 1;
        for (int i = 0; i < count; ++i) m.squad.push_back(makeEnemy(k, false, ELITE_NONE));
        // The second mini-boss always brings the Great Goblin Shaman along.
        if (miniBoss(k) && depth == 3 * bossSpacing() && k != EnemyKind::GoblinElder)
            m.squad.push_back(makeEnemy(EnemyKind::GoblinElder, true, ELITE_NONE));
        if (k == EnemyKind::Queen && hero.altarTrial == AltarTrial::Court) {
            m.squad.push_back(makeEnemy(EnemyKind::Shaman, false, ELITE_NONE));
            m.squad.push_back(makeEnemy(EnemyKind::Golem, false, ELITE_NONE));
        }
        for (int i = 0; i < std::min(awakened, static_cast<int>(m.squad.size())); ++i)
            awakenEnemy(m.squad[i]);
        m.pos = sf::Vector2f(MAP_W / 2.f * TILE, 2.7f * TILE);
        mobs.push_back(m);
        return;
    }
    std::vector<EnemyKind> pool;
    if (depth <= queenDepth()) {
        const auto addRegularPool = [&](int index) {
            const auto& entry = DEPTHS[index];
            for (int i = 0; i < entry.poolSize; ++i)
                if (!ENEMIES[static_cast<int>(entry.pool[i])].boss) pool.push_back(entry.pool[i]);
        };
        const int index = storyPoolDepth(depth);
        // A stretched route can reuse the Dragon's table after its boss gate.
        addRegularPool(index);
        for (int next = index + 1; pool.empty() && next < STORY_DEPTHS; ++next) addRegularPool(next);
        for (int previous = index - 1; pool.empty() && previous >= 0; --previous) addRegularPool(previous);
    } else {
        std::vector<EnemyKind> all = {EK::Skeleton, EK::Lizard, EK::Shaman, EK::Wraith, EK::Ogre, EK::Golem, EK::Demon, EK::Bat};
        std::shuffle(all.begin(), all.end(), rng);
        pool.assign(all.begin(), all.begin() + 3);
    }
    const bool cursedRoom = nodeType == NodeType::Cursed;
    const bool eliteRoom = nodeType == NodeType::Elite || cursedRoom;
    const int count = eliteRoom ? 2 : (depth >= 4 ? 4 : 3);
    for (int i = 0; i < count; ++i) {
        Mob m;
        int elite = ELITE_NONE;
        if (eliteRoom || (depth >= 2 && chance(10))) elite = randInt(0, ELITE_COUNT - 1);
        m.squad.push_back(makeEnemy(pool[randInt(0, static_cast<int>(pool.size()) - 1)], false, elite));
        // bigger groups the deeper you go
        int followers = 0;
        if (depth >= 1 && depth <= 3) followers = chance(20 + depth * 10) ? 1 : 0;
        else if (depth >= 4 && depth <= 6) followers = chance(70) ? 1 : 0;
        else if (depth > 6) followers = 1 + (chance(20 + std::min(40, (depth - 6) * 8)) ? 1 : 0);
        if (eliteRoom) followers = std::min(1, followers);
        if (cursedRoom) followers = 1;
        for (int f = 0; f < followers; ++f)
            m.squad.push_back(makeEnemy(pool[randInt(0, static_cast<int>(pool.size()) - 1)], true,
                                        cursedRoom ? randInt(0, ELITE_COUNT - 1) : ELITE_NONE));
        if (cursedRoom)
            for (Enemy& e : m.squad) curseEnemy(e);
        for (int j = 0; j < std::min(awakened, static_cast<int>(m.squad.size())); ++j)
            awakenEnemy(m.squad[j]);
        for (int attempt = 0; attempt < 300; ++attempt) {
            m.pos = sf::Vector2f(randInt(4, MAP_W - 3) * TILE + TILE / 2.f, randInt(1, MAP_H - 2) * TILE + TILE / 2.f);
            if (length(m.pos - sf::Vector2f(1.5f * TILE, doorY)) >= 5.f * TILE && !overlapsMob(m.pos)) break;
        }
        m.animOffset = randFloat(0.f, 10.f);
        mobs.push_back(m);
    }
}

// Cursed Elite rooms: a flat boost on top of the elite trait.
void Game::curseEnemy(Enemy& e) {
    e.cursed = true;
    e.hp = e.maxHp = static_cast<int>(std::min(2000000000LL, e.maxHp * (100LL + CURSED_HP_BOOST) / 100));
    e.atk = static_cast<int>(std::min(2000000000LL, e.atk * (100LL + CURSED_ATK_BOOST) / 100));
    e.shownHp = e.ghostHp = static_cast<float>(e.hp);
}

// A cleared Cursed Elite room opens a Cursed Altar where the monsters stood.
void Game::openCursedAltar(bool used) {
    if (nodeType != NodeType::Cursed || !roomClear()) return;
    if (std::any_of(props.begin(), props.end(), [](const Prop& p) { return p.kind == PROP_ALTAR; })) return;
    const sf::Vector2f centre(MAP_W / 2.f * TILE, DOOR_Y * TILE + TILE / 2.f);
    Prop altar{PROP_ALTAR, centre};
    altar.used = used;
    props.push_back(altar);
    // the offers only depend on the run, so a reload shows the same ones
    rng.seed(runSeed * 53u + static_cast<unsigned>(depth) * 7907u);
    rollAltarOffers();
    rng.seed(std::random_device{}());
    // don't leave the hero standing inside the altar
    if (length(hero.pos - centre) < 1.2f * TILE) hero.pos = centre + sf::Vector2f(-1.5f * TILE, 0.f);
}

void Game::openMap() {
    if (options.empty()) genOptions();
    state = State::Map;
    focusId = -1;
    audio.play(Sfx::Door, 60.f);
    audio.playTrack(Track::Calm, 0.95f);
}

// Picks the doors offered for the next depth.
std::vector<MapNode> Game::planOptionsAt(int next) const {
    std::mt19937 layout(runSeed * 17u + static_cast<unsigned>(next) * 7919u);
    auto rollInt = [&](int min, int max) { return std::uniform_int_distribution<int>(min, max)(layout); };
    std::vector<MapNode> options;
    const int th = static_cast<int>(themeForDepth(next));
    auto add = [&](NodeType t) { options.push_back(MapNode{t, th}); };
    const bool storyPart = next <= queenDepth();
    if ((endless() && difficulty == ESCALATION_DIFFICULTY && (next == bossSpacing() || next == 3 * bossSpacing())) ||
        (!endless() && miniBoss(areaGuardian(next, runSeed, bossSpacing()))) || (storyPart && (next == dragonDepth() || next == queenDepth())) || (!storyPart && (next - queenDepth()) % bossSpacing() == 0)) {
        add(NodeType::Boss);
    } else if (next == dragonDepth() - 1) {
        add((rollInt(1, 100) <= 25) ? NodeType::Elite : NodeType::Fight);
        add(NodeType::Rest);
        add(NodeType::Altar);
    } else if (storyPart && next == queenDepth() - 1) {
        add(NodeType::Rest);
        add(NodeType::Shop);
        add(NodeType::Altar);
    } else if (!endless() && next == lateGuardianDepth() - 1) {
        add(NodeType::Fight);
        add(NodeType::Mystery);
        constexpr NodeType sideDoors[] = {NodeType::Shop, NodeType::Rest, NodeType::Altar, NodeType::Treasure, NodeType::Cursed};
        add(sideDoors[rollInt(0, static_cast<int>(std::size(sideDoors)) - 1)]);
    } else {
        const int n = next >= 2 && (rollInt(1, 100) <= 35) ? 3 : 2;
        const int weights[NODE_TYPES] = {40, next >= 2 ? 16 : 0, next >= 2 ? 14 : 0, next >= 3 ? 12 : 0, 14, 0, next >= 2 ? 10 : 0,
                                         next >= CURSED_MIN_DEPTH ? 6 : 0, 0, next >= 2 ? 12 : 0};
        while (static_cast<int>(options.size()) < n) {
            int total = 0;
            for (int w : weights) total += w;
            int roll = rollInt(1, total), t = 0;
            while (roll > weights[t]) roll -= weights[t++];
            const NodeType nt = static_cast<NodeType>(t);
            if (std::any_of(options.begin(), options.end(), [&](const MapNode& m) { return m.type == nt; })) continue;
            add(nt);
        }
        // there is always at least one fight on offer
        if (std::none_of(options.begin(), options.end(),
                         [](const MapNode& m) {
                             return m.type == NodeType::Fight || m.type == NodeType::Elite || m.type == NodeType::Cursed;
                         }))
            options[rollInt(0, n - 1)].type = NodeType::Fight;
    }
    return options;
}

void Game::genOptions() { options = planOptionsAt(depth + 1); }

void Game::chooseNode(int i) {
    if (i < 0 || i >= static_cast<int>(options.size())) return;
    MapNode n = options[i];
    if (hero.passage && (n.type == NodeType::Fight || n.type == NodeType::Elite)) {
        hero.passage = false;
        n.type = NodeType::Passage;
        addLog(T("The hidden passage bypasses this fight."));
    }
    options.clear();
    ++depth;
    if (fountainLoss && static_cast<int>(theme) != n.theme) {
        hero.bonus[ST_HP] += fountainLoss;
        fountainLoss = 0;
        recalcStats();
    }
    addLog(T("You step through the door..."));
    audio.play(Sfx::Door, 60.f);
    beginNode(n.type, n.theme);
}

int Game::runScore(bool won) const {
    const float curseMul = 1.f + CURSE_SCORE_STEP * (cursed(1) ? curse : 0);
    const float s = (depth * 100.f + hero.kills * 10.f + hero.level * 25.f + (won ? 1000.f : 0.f)) * diff().scoreMul * curseMul;
    return static_cast<int>(s);
}

// Records the end of a run: high score, achievements, and the save is removed.
void Game::finishRun(bool won) {
    if (won && daily()) unlock(ACH_DAILY);
    if (won && mode == 0 && difficulty == ESCALATION_DIFFICULTY) unlock(ACH_ESCALATION);
    if (!runActive) return;
    runActive = false;
    profile.lastRunCls = static_cast<int>(hero.cls);
    profile.lastRunDepth = depth;
    profile.lastRunWon = won;
    profile.lastRunKiller = won ? -1 : lastHitKind;
    profile.lastRunSaid = false;
    if (won && !daily()) mercsWin();
    fundNotice.clear();
    if (!daily() && (mode == 0 || mode == 1) && difficulty >= 1 && hero.gold > 0) {   // part of what is left goes to the tavern, the rest is lost to the road
        const int kept = std::max(1, hero.gold * BAR_FUND_PCT / 100);
        profile.barFund = std::min(9999999, profile.barFund + kept);
        fundNotice = F("Tavern fund +{0} gold ({1}% of what you had left). The rest went to travel costs and taxes.", kept, BAR_FUND_PCT);
    }
    resetMercs();
    classUnlockNotice.clear();
    curseUnlockNotice.clear();
    blessingNotice.clear();
    ScoreEntry e;
    e.score = runScore(won);
    e.depth = depth;
    e.cls = static_cast<int>(hero.cls);
    e.diff = difficulty;
    e.mode = mode;
    e.level = hero.level;
    e.won = won;
    e.curse = cursed(1) ? curse : 0;
    profile.scores.push_back(e);
    std::sort(profile.scores.begin(), profile.scores.end(), [](const ScoreEntry& a, const ScoreEntry& b) { return a.score > b.score; });
    if (profile.scores.size() > 8) profile.scores.resize(8);
    if (daily()) {
        if (profile.dailyDay != dailyDay) { profile.dailyDay = dailyDay; profile.dailyBest = 0; profile.dailyTries = 1; }
        profile.dailyBest = std::max(profile.dailyBest, e.score);
    }
    if (won) {
        if (mode == 0) {
            const int previous = profile.bestStoryWin;
            profile.bestStoryWin = std::max(previous, difficulty);
            if (previous < ESCALATION_DIFFICULTY && profile.bestStoryWin >= ESCALATION_DIFFICULTY && profile.curseCleared < LATE_CLASS_CURSE)
                classUnlockNotice = previous >= 2 ? T("Unlocked: Martial Artist, Necromancer and Runesmith")
                                                   : T("Infinite Escalation cleared! New classes unlocked.");
            else if (previous < 1 && profile.bestStoryWin >= 2)
                classUnlockNotice = T("Six new classes unlocked!");
            else if (previous < 2 && profile.bestStoryWin >= 2)
                classUnlockNotice = T("Unlocked: Samurai, Lancer and Spellblade");
            else if (previous < 1 && profile.bestStoryWin >= 1)
                classUnlockNotice = T("Unlocked: Mage, Rogue and Paladin");
        }
        profile.classWins |= 1u << static_cast<int>(hero.cls);
        int n = 0;
        for (int i = 0; i < CLASS_COUNT; ++i) if (profile.classWins & (1u << i)) ++n;
        if (n >= 3) unlock(ACH_MASTER);
        if (difficulty >= 2) unlock(ACH_HARD);
        if (mode == 0 && difficulty == CURSE_DIFFICULTY) {
            const int next = std::min(MAX_CURSE, curse + 1);
            if (next > profile.curseUnlocked) {
                profile.curseUnlocked = next;
                curseUnlockNotice = F("Curse level {0} unlocked!", next);
            }
        }
        if (difficulty >= 2 && hero.cls == ClassType::Berserker) unlock(ACH_BLOOD);
        if (n >= 6) unlock(ACH_SIX);
        if (n >= CLASS_COUNT) unlock(ACH_ALL_CLASSES);
        if (mode == 0) {
            if (difficulty == 0) unlock(ACH_WIN_EASY);
            if (difficulty == 1) unlock(ACH_WIN_NORMAL);
            if (hero.stats.potions == 0) unlock(ACH_NO_POTION);
            if (hero.stats.seconds < 30 * 60) unlock(ACH_SPEED);
            if (hero.awakened) unlock(ACH_AWAKENED_WIN);
        }
        if (mode == 0 && difficulty == CURSE_DIFFICULTY) {
            const bool lateBefore = classUnlocked(HARD_CLASS_END);
            profile.curseCleared = std::max(profile.curseCleared, curse);
            if (!lateBefore && classUnlocked(HARD_CLASS_END))
                classUnlockNotice = T("Unlocked: Martial Artist, Necromancer and Runesmith");
            const int steps[] = {1, 3, 5, 7, 10};
            const Ach achs[] = {ACH_CURSE1, ACH_CURSE3, ACH_CURSE5, ACH_CURSE7, ACH_CURSE10};
            for (int i = 0; i < 5; ++i) if (curse >= steps[i]) unlock(achs[i]);
            // Blessing points: only cursed Hard wins, more for every curse level.
            const int points = blessingReward(e.score, curse);
            if (points > 0) {
                profile.blessing += points;
                profile.blessingEarned += points;
                blessingNotice = F("+{0} blessing points!", points);
                if (profile.blessingEarned >= 1000) unlock(ACH_BLESSING);
            }
        }
    }
    deleteSave();
    saveProfile();
}

// ---------- Exploration ----------
bool Game::blocked(float x, float y) const {
    const int tx = static_cast<int>(std::floor(x / TILE));
    const int ty = static_cast<int>(std::floor(y / TILE));
    if (tx < 0 || ty < 0 || tx >= MAP_W || ty >= MAP_H) return true;
    if (tx == MAP_W - 1 && ty == DOOR_Y) return !roomClear();
    return tx == 0 || ty == 0 || tx == MAP_W - 1 || ty == MAP_H - 1;
}

bool Game::canOccupy(sf::Vector2f p, float r) const {
    return !blocked(p.x - r, p.y - r) && !blocked(p.x + r, p.y - r) &&
           !blocked(p.x - r, p.y + r) && !blocked(p.x + r, p.y + r);
}

// Moves one axis at a time so entities slide along walls.
void Game::moveWithSlide(sf::Vector2f& pos, sf::Vector2f delta, float r) const {
    const sf::Vector2f tx(pos.x + delta.x, pos.y);
    if (canOccupy(tx, r)) pos.x = tx.x;
    const sf::Vector2f ty(pos.x, pos.y + delta.y);
    if (canOccupy(ty, r)) pos.y = ty.y;
}

bool Game::overlapsMob(sf::Vector2f p) const {
    for (const Mob& m : mobs)
        if (length(p - m.pos) < 2.f * TILE) return true;
    return false;
}

void Game::usePotionExploring() {
    if (hero.cons[C_POTION] <= 0) { addLog(T("You have no potions left!")); audio.play(Sfx::Error); return; }
    const int hurt = hero.hp >= hero.maxHp && !kingActive ? mostHurtMerc() : -1;   // you are fine: the potion goes to a hurt mercenary
    if (hero.hp >= hero.maxHp && hurt < 0) { addLog(T("You are already at full health.")); audio.play(Sfx::Error); return; }
    if (hurt >= 0) {
        Merc& m = mercs[hurt];
        --hero.cons[C_POTION];
        ++hero.stats.potions;
        const int was = m.hp;
        if (m.down && m.isPet()) { m.down = false; m.hp = std::max(1, mercStats(m).maxHp / 2); }
        else m.hp = std::min(mercStats(m).maxHp, m.hp + mercPotionHeal(hurt));
        addLog(F("{0} drinks a potion (+{1} HP).", companionName(hurt), m.hp - was));
        floatText(hero.pos + sf::Vector2f(0, -25), "+" + std::to_string(m.hp - was), sf::Color(110, 255, 120));
        audio.play(Sfx::Heal);
        return;
    }
    --hero.cons[C_POTION];
    ++hero.stats.potions;
    const int before = hero.hp;
    hero.hp = std::min(hero.maxHp, hero.hp + potionHeal());
    addLog(F("You drink a potion (+{0} HP).", hero.hp - before));
    floatText(hero.pos + sf::Vector2f(0, -25), "+" + std::to_string(hero.hp - before), sf::Color(110, 255, 120));
    burst(hero.pos, 18, sf::Color(120, 255, 140), 20.f, 60.f, 1.5f, 3.f, 0.8f, -40.f, true);
    audio.play(Sfx::Heal);
}

void Game::updateExploring(float dt) {
    claimAltarReward();
    if (hero.altarPrizeDepth >= 0) {
        openAltarPrize();
        return;
    }
    if (!kingActive && perkPending()) {   // e.g. an awakened hero from an older save that has no awakened perks yet
        openPerkChoice();
        return;
    }
    using K = sf::Keyboard;
    sf::Vector2f dir(0.f, 0.f);
    if (window.hasFocus()) {
        if (K::isKeyPressed(K::A) || K::isKeyPressed(K::Q) || K::isKeyPressed(K::Left)) dir.x -= 1.f;   // Q, Z: AZERTY
        if (K::isKeyPressed(K::D) || K::isKeyPressed(K::Right)) dir.x += 1.f;
        if (K::isKeyPressed(K::W) || K::isKeyPressed(K::Z) || K::isKeyPressed(K::Up)) dir.y -= 1.f;
        if (K::isKeyPressed(K::S) || K::isKeyPressed(K::Down))  dir.y += 1.f;
        dir += joyDir;
    }
    if (length(dir) > 0.15f) {
        hasTarget = false;                 // keyboard / controller overrides click-to-move
    } else if (hasTarget) {
        dir = target - hero.pos;
        if (length(dir) < 3.f) {
            hasTarget = false;
            dir = sf::Vector2f(0.f, 0.f);
        }
    } else {
        dir = sf::Vector2f(0.f, 0.f);
    }
    const float speedK = std::min(1.f, length(dir));
    const sf::Vector2f before = hero.pos;
    moveWithSlide(hero.pos, normalized(dir) * (PLAYER_SPEED * dt * (hasTarget ? 1.f : speedK)), PLAYER_R);
    hero.moving = length(hero.pos - before) > 0.1f;
    if (hasTarget && !hero.moving) hasTarget = false;   // stuck on a wall
    if (hero.moving) {
        hero.walk += dt * 13.f;
        if (std::fabs(dir.x) > 0.1f) hero.facing = dir.x > 0.f ? 1.f : -1.f;
        hero.stepTimer -= dt;
        if (hero.stepTimer <= 0.f) {
            hero.stepTimer = 0.22f;
            particles.push_back(Particle{hero.pos + sf::Vector2f(0, 16), {randFloat(-10, 10), randFloat(-15, -5)},
                                         0.5f, 0.5f, 2.5f, 0.f, 0.95f, sf::Color(200, 190, 170, 120), false});
        }
    }
    if (hero.safeTimer > 0.f) hero.safeTimer -= dt;

    if (roomClear() && hero.pos.x > (MAP_W - 1) * TILE) {
        hero.pos.x = (MAP_W - 1) * TILE - PLAYER_R - 2.f;
        openMap();
        return;
    }

    updateMobs(dt);
    if (hero.safeTimer > 0.f) return;

    for (Prop& p : props) {
        if (length(p.pos - hero.pos) < 30.f && !(p.used && p.kind != PROP_MERCHANT)) {
            touchProp(p);
            return;
        }
    }
    for (int i = 0; i < static_cast<int>(mobs.size()); ++i) {
        const Mob& m = mobs[i];
        const float reach = statsOf(m.squad[0]).boss ? 40.f : PLAYER_R + ENEMY_R + 4.f;
        if (m.alive() && length(m.pos - hero.pos) < reach) {
            startBattle(i);
            return;
        }
    }
}

void Game::updateMobs(float dt) {
    for (Mob& m : mobs) {
        if (!m.alive() || statsOf(m.squad[0]).boss) continue;
        const sf::Vector2f toHero = hero.pos - m.pos;
        m.aggro = hero.safeTimer <= 0.f && length(toHero) < AGGRO_RANGE;
        float speed = ENEMY_SPEED;
        if (m.aggro) {
            m.dir = normalized(toHero);
            speed = ENEMY_CHASE_SPEED;
        } else {
            m.timer -= dt;
            if (m.timer <= 0.f) {
                m.timer = randFloat(0.6f, 1.6f);
                if (chance(25)) {
                    m.dir = sf::Vector2f(0.f, 0.f);
                } else {
                    const float a = randFloat(0.f, 2.f * PI);
                    m.dir = sf::Vector2f(std::cos(a), std::sin(a));
                }
            }
        }
        if (std::fabs(m.dir.x) > 0.1f) m.facing = m.dir.x > 0.f ? 1.f : -1.f;
        const sf::Vector2f before = m.pos;
        moveWithSlide(m.pos, m.dir * (speed * dt), ENEMY_R);
        const float distance = length(m.pos - before);
        if (distance > 0.f) m.walkPhase = std::fmod(m.walkPhase + distance * (2.f * PI / 22.f), 2.f * PI);
        m.walkWeight = clamp01(m.walkWeight + (distance > 0.f ? dt * 9.f : -dt * 7.f));
        if (m.pos == before && length(m.dir) > 0.f) m.timer = 0.f;
    }
}

void Game::touchProp(Prop& p) {
    hasTarget = false;
    focusId = -1;
    // step back so the prop does not trigger again right away
    hero.pos.x = std::max(1.5f * TILE, p.pos.x - 40.f);
    hero.safeTimer = 0.4f;
    switch (p.kind) {
        case PROP_MERCHANT:
            state = State::Shop;
            audio.play(Sfx::Coin);
            break;
        case PROP_FIRE:
            state = State::Rest;
            audio.play(Sfx::Fire, 40.f);
            break;
        case PROP_MYSTERY:
            state = State::Mystery;
            audio.play(Sfx::Charge);
            break;
        case PROP_ALTAR:
            state = State::Altar;
            audio.play(Sfx::AltarHum);
            break;
        case PROP_CHEST:
            state = State::Treasure;
            audio.play(Sfx::Click);
            break;
    }
}

// ---------- Merchant ----------
void Game::genShop() {
    shopItems.clear();
    for (bool& b : shopBought) b = false;
    for (int i = 0; i < 3; ++i) {
        const int roll = randInt(1, 100);
        const int rarity = roll <= std::min(4, depth / 4) ? R_LEGEND : roll <= 22 + depth * 2 ? R_EPIC : roll <= 65 ? R_RARE : R_COMMON;
        shopItems.push_back(genItem(i < SLOT_COUNT ? i : randInt(0, SLOT_COUNT - 1), rarity, depth + 1, hero.cls));
    }
}

int shopItemPrice(const Item& it) { return itemValue(it) + 10; }

// Price of shop good i (0-2 consumables, 3 respec scroll, 4-6 gear), or -1.
int Game::shopPrice(int i) const {
    if (i < CONS_COUNT) return cursedPrice(CONS_PRICES[i]);
    if (i == 3) return cursedPrice(RESPEC_PRICE);
    if (i - 4 < static_cast<int>(shopItems.size())) return cursedPrice(shopItemPrice(shopItems[i - 4]));
    return -1;
}

// Goods: 0-2 consumables, 3 respec scroll, 4-6 gear.
void Game::shopBuy(int i) {
    const int price = shopPrice(i);
    if (price < 0) return;
    if (i >= 3 && shopBought[i]) { audio.play(Sfx::Error); return; }
    if (hero.gold < price) {
        addLog(T("You can't afford that."));
        audio.play(Sfx::Error);
        return;
    }
    if (i >= 4 && static_cast<int>(hero.bag.size()) >= BAG_SIZE) {
        addLog(T("Your bag is full. Sell something first."));
        audio.play(Sfx::Error);
        return;
    }
    hero.gold -= price;
    if (i < CONS_COUNT) {
        ++hero.cons[i];
        addLog(F("Bought a {0}.", T(CONS_NAMES[i])));
    } else if (i == 3) {
        shopBought[3] = true;
        respec();
        addLog(T("The scroll crumbles. Your attribute points are returned to you."));
    } else {
        shopBought[i] = true;
        addItem(shopItems[i - 4], false);
        addLog(F("Bought: {0}", T(itemName(shopItems[i - 4]))));
    }
    audio.play(Sfx::Coin);
}

void Game::shopSell(int i) {
    if (i < 0 || i >= static_cast<int>(hero.bag.size())) return;
    const int g = itemValue(hero.bag[i]) * 2 / 5;
    addLog(F("Sold {0} for {1} gold.", T(itemName(hero.bag[i])), g));
    hero.bag.erase(hero.bag.begin() + i);
    gainGold(g);
    audio.play(Sfx::Coin);
}

// ---------- Campfire ----------
Item* Game::smithItem(int row) {
    if (row < 0) return nullptr;
    if (row < SLOT_COUNT) return &hero.equip[row];
    const auto index = static_cast<std::size_t>(row - SLOT_COUNT);
    return index < hero.bag.size() ? &hero.bag[index] : nullptr;
}

int Game::smithPrice(const Item& item) const { return cursedPrice((itemValue(item) * 3 + 1) / 2); }

void improveItem(Item& item) {
    ++item.rarity;
    for (int& stat : item.stat)
        if (stat > 0) stat += std::max(1, stat / 4);
}

void Game::smithUpgrade(int row) {
    if (state != State::Blacksmith) return;
    auto fire = std::find_if(props.begin(), props.end(), [](const Prop& p) { return p.kind == PROP_FIRE && !p.used; });
    Item* item = smithItem(row);
    if (fire == props.end() || !item || !item->valid() || item->rarity >= R_EPIC || hero.gold < smithPrice(*item)) {
        audio.play(Sfx::Error);
        return;
    }
    hero.gold -= smithPrice(*item);
    improveItem(*item);
    recalcStats();
    fire->used = true;
    unlock(ACH_SMITH);
    addLog(T("The blacksmith upgraded your gear."));
    state = State::Exploring;
    focusId = -1;
    saveRun();
}

// ---------- Mystery rooms ----------
void Game::buildMysteryFight() {
    Mob mob;
    mob.pos = props.front().pos;
    mob.squad.push_back(makeEnemy(mysteryFight == 1 ? EnemyKind::Mimic : EnemyKind::Skeleton, false, ELITE_NONE));
    mobs.push_back(std::move(mob));
}

void Game::chooseMystery(int option) {
    if (state != State::Mystery || nodeType != NodeType::Mystery || props.empty() || props.front().used ||
        option < 0 || option >= 3 || !MYSTERIES[mysteryEvent].choices[option]) return;
    if (mysteryEvent == 2 && ((option == 0 && hero.gold < 30) || (option == 1 && hero.gold == 0))) {
        audio.play(Sfx::Error);
        return;
    }
    std::mt19937 eventRng(runSeed ^ (static_cast<unsigned>(depth) * 223u + 92821u));
    props.front().used = true;
    mysteryResult = T("You leave the room as you found it.");
    switch (mysteryEvent) {
        case 0:
            if (option == 0) {
                mysteryFight = 0;
                mysteryResult = T("A skeleton steps out from behind the barricade.");
            }
            break;
        case 1:
            if (option == 0 && eventRng() % 100 < 60) {
                hero.hp = std::min(hero.maxHp, hero.hp + hero.maxHp / 2);
                mysteryResult = T("The fountain restores your health.");
            } else if (option == 0) {
                const int loss = std::max(1, hero.maxHp * 15 / 100);
                fountainLoss += loss;
                hero.bonus[ST_HP] -= loss;
                recalcStats();
                mysteryResult = T("You lose 15% max HP until you leave this area.");
            }
            break;
        case 2:
            if (option < 2) {
                const int stake = option == 0 ? 30 : hero.gold;
                hero.gold -= stake;
                const int payout = eventRng() % 2 == 0
                    ? static_cast<int>(std::min<long long>(option == 0 ? 80 : 2LL * stake, std::numeric_limits<int>::max() - hero.gold))
                    : 0;
                gainGold(payout);
                mysteryResult = payout ? F("The goblin pays you {0} gold.", payout) : T("The goblin takes your wager.");
            }
            break;
        case 3:
            if (option == 0) {
                ++hero.attr[eventRng() % ATTR_COUNT];
                recalcStats();
                mysteryResult = T("The shrine grants +1 to an attribute.");
            } else if (option == 1) {
                gainGold(60);
                shrineCurse = true;
                mysteryResult = T("You find 60 gold. Your next fight starts with -10% Attack.");
            }
            break;
        case 4:
            if (option == 0) {
                auto item = std::min_element(hero.bag.begin(), hero.bag.end(), [](const Item& a, const Item& b) {
                    return itemValue(a) < itemValue(b);
                });
                if (item == hero.bag.end() || item->rarity == R_LEGEND) {
                    mysteryResult = T("The merchant finds no item to trade.");
                } else {
                    *item = genItem(item->slot, item->rarity + 1, depth, hero.cls);
                    mysteryResult = T("The merchant hands you a rarer item.");
                }
            }
            break;
        case 5: {
            const int chest = (option + eventRng() % 3) % 3;
            if (chest == 0) {
                mysteryFight = 1;
                mysteryResult = T("The chest opens its jaws.");
            } else if (chest == 1) {
                gainGold(50);
                mysteryResult = T("The chest contains 50 gold.");
            } else {
                ++hero.cons[C_POTION];
                mysteryResult = T("The chest contains a Potion.");
            }
            break;
        }
    }
    if (mysteryFight >= 0) buildMysteryFight();
    unlock(ACH_MYSTERY);
    state = State::MysteryResult;
    focusId = -1;
    saveRun();
}

void Game::restChoice(bool train) {
    for (Prop& p : props) if (p.kind == PROP_FIRE) p.used = true;
    if (train) {
        hero.statPoints += 2;
        addLog(T("You train by the fire: +2 attribute points."));
        audio.play(Sfx::LevelUp, 60.f);
        openCharacter(true);
        return;
    }
    const int heal = restHeal();
    const int before = hero.hp;
    hero.hp = std::min(hero.maxHp, hero.hp + heal);
    addLog(F("You rest by the fire (+{0} HP).", hero.hp - before));
    mercsRest();
    floatText(hero.pos + sf::Vector2f(0, -25), "+" + std::to_string(hero.hp - before), sf::Color(110, 255, 120));
    burst(hero.pos, 30, sf::Color(255, 200, 120), 20.f, 80.f, 1.5f, 3.f, 1.f, -40.f, true);
    audio.play(Sfx::Heal);
    state = State::Exploring;
}

// ---------- Cursed altar ----------
void Game::rollAltarOffers() {
    std::mt19937 draws(runSeed ^ (static_cast<unsigned>(depth) * 1664525u + 1013904223u));
    altarOffers.fill({-1, R_RARE});
    constexpr int rarityWeights[] = {54, 27, 14, 5};
    auto structurallyPossible = [&](int id) {
        if (!endless() && depth >= dragonDepth() && (id == BLOOD_OATH || id == DRAGON_COVENANT)) return false;
        if (!endless() && depth >= queenDepth() - 2)
            return id == QUEENS_COURT || (ALTAR_DEFS[id].immediate && id != BLIND_ORACLE && id != PRICE_OF_PASSAGE);
        return true;
    };
    auto pick = [&](int slot, int group) {
        std::vector<int> ids, weights;
        for (int id = 0; id < ALTAR_BARGAINS; ++id) {
            if (!structurallyPossible(id) || altarOffered(id)) continue;
            if (group != -1 && ALTAR_DEFS[id].immediate != (group == 0)) continue;
            ids.push_back(id);
            weights.push_back(rarityWeights[static_cast<int>(ALTAR_DEFS[id].rarity)]);
        }
        if (ids.empty()) return;
        const int id = ids[std::discrete_distribution<int>(weights.begin(), weights.end())(draws)];
        int tier = static_cast<int>(ALTAR_DEFS[id].rarity);
        if (id < QUEENS_COURT && id != DRAGON_COVENANT) {
            const int d = std::min(depth, 10);
            const int tierWeights[] = {45 - d * 2, 35, 15 + d, 5 + d / 2};
            tier = std::discrete_distribution<int>(std::begin(tierWeights), std::end(tierWeights))(draws);
        }
        altarOffers[slot] = {id, tier};
    };
    if (depth == dragonDepth() - 1) altarOffers[1] = {DRAGON_COVENANT, R_LEGEND};
    if (depth == queenDepth() - 1) altarOffers[1] = {QUEENS_COURT, R_LEGEND};
    pick(0, 0);
    if (altarOffers[1].bargain < 0) pick(1, 1);
    pick(2, -1);
}

const char* Game::altarBargainBlock(int choice) const {
    if (!altarOffered(choice)) return "Unavailable.";
    const AltarTrial trial = bargainTrial(choice);
    if (trial != AltarTrial::None && hero.altarTrial != AltarTrial::None) return "Trial already active.";
    if (trial != AltarTrial::None && trial != AltarTrial::Court && !endless() && depth >= queenDepth() - 2)
        return "No time to finish the trial.";
    switch (choice) {
        case BLOOD_OATH:
            if (hero.bloodOath) return "Blood Oath already active.";
            if (!endless() && depth >= dragonDepth()) return "No later boss reward in Story.";
            break;
        case CRIMSON_TRADE:
            if (hero.hp <= altarTradeHp()) return "Too little HP.";
            break;
        case ASHEN_TITHE:
            if (hero.cons[C_POTION] == 0) return "You need a Potion.";
            break;
        case DRAGON_COVENANT:
            if (hero.altarTrial != AltarTrial::None) return "Trial already active.";
            if (hero.altarReward.valid()) return "Free a bag slot to claim your reward.";
            if (!endless() && depth >= dragonDepth()) return "No Red Dragon ahead.";
            break;
        case TRIAL_OF_MIGHT:
            if (hero.altarTrial != AltarTrial::None) return "Trial already active.";
            if (!endless() && depth >= queenDepth() - 1) return "No time to spend the reward.";
            break;
        case SILVER_VOTIVE:
            if (static_cast<int>(hero.bag.size()) >= BAG_SIZE) return "Bag full.";
            if (hero.gold < altarVotiveGold()) return "Not enough gold.";
            break;
        case QUEENS_COURT:
            if (!endless() && depth >= queenDepth()) return "No Demon Queen ahead.";
            if (profile.ach >> ACH_COURT & 1u) return "You already earned the Court Sigil.";
            break;
        case LAST_STAND:
        case EMPTY_SATCHEL:
        case UNBROKEN_SEAL:
            if (hero.altarReward.valid() || hero.altarPrizeDepth >= 0) return "Claim your previous reward first.";
            break;
        case BORROWED_POWER:
        case CRYPT_DEBT:
        case SHATTERED_HOURGLASS:
            break;
        case MIRROR_DUEL:
            if (!endless() && depth >= queenDepth() - 2) return "No eligible duel ahead.";
            if (hero.altarReward.valid() || hero.altarPrizeDepth >= 0) return "Claim your previous reward first.";
            break;
        case COLLECTOR:
            if (std::none_of(hero.bag.begin(), hero.bag.end(), [](const Item& item) { return item.rarity == R_EPIC; }))
                return "You need an unequipped Epic item.";
            break;
        case BLIND_ORACLE:
            if (hero.oracleUntil > depth) return "The route is already revealed.";
            if (!endless() && depth >= queenDepth() - 2) return "The remaining doors are known.";
            if (hero.gold < altarOracleGold()) return "Not enough gold.";
            break;
        case PRICE_OF_PASSAGE:
            if (hero.passage) return "You already have a passage.";
            if (!endless() && depth >= queenDepth() - 2) return "No regular battle ahead.";
            break;
        case RELIC_BROKER:
            if (hero.bossBlessing != BossBlessing::None) return "A blessing is already active.";
            if (relic < 3 || relic == 8) return "You need a relic with an ongoing stat bonus.";
            break;
        default:
            return "Unavailable.";
    }
    return nullptr;
}

void Game::acceptAltarBargain(int choice) {
    if (state != State::Altar || !runActive || choice < 0 || !canTakeAltarBargain(choice)) {
        audio.play(Sfx::Error);
        return;
    }
    if (std::none_of(props.begin(), props.end(), [](const Prop& p) { return p.kind == PROP_ALTAR && !p.used; })) return;
    const int rarity = altarRarity(choice);
    const AltarTrial trial = bargainTrial(choice);
    if (trial != AltarTrial::None) {
        hero.altarTrial = trial;
        hero.trialRarity = rarity;
        hero.trialMob = -1;
        hero.trialWinsLeft = trial == AltarTrial::Satchel || trial == AltarTrial::Debt || trial == AltarTrial::Hourglass ? 2 : 1;
        if (trial == AltarTrial::Debt) gainGold(altarDebtGold());
        addLog(F("{0} accepted.", T(ALTAR_DEFS[choice].name)));
        finishAltarBargain();
        return;
    }
    switch (choice) {
        case BLOOD_OATH:
            hero.bloodOath = true;
            hero.bloodOathRarity = rarity;
            recalcStats();
            addLog(T("Blood Oath accepted. Defeat the next boss to restore your max HP and earn a reward weapon."));
            break;
        case CRIMSON_TRADE: {
            const int hp = altarTradeHp(), gold = altarTradeGold();
            hero.hp -= hp;
            gainGold(gold);
            addLog(F("Crimson Trade: paid {0} HP for {1} gold.", hp, gold));
            break;
        }
        case ASHEN_TITHE:
            --hero.cons[C_POTION];
            hero.statPoints += ashenPoints(rarity);
            addLog(F("Ashen Tithe: traded one potion for {0} attribute points.", ashenPoints(rarity)));
            break;
        case SILVER_VOTIVE:
            hero.gold -= altarVotiveGold();
            addItem(genItem(SLOT_RING, votiveRing(rarity), depth, hero.cls), true);
            break;
        case BLIND_ORACLE:
            hero.gold -= altarOracleGold();
            hero.oracleUntil = depth + 2;
            addLog(T("The next two depths are revealed on your map."));
            break;
        case PRICE_OF_PASSAGE:
            hero.passage = true;
            addLog(T("Choose a battle door to use your hidden passage."));
            break;
        case COLLECTOR:
        case RELIC_BROKER:
            altarChoice = choice == COLLECTOR ? AltarChoice::CollectorItem : AltarChoice::Blessing;
            state = State::AltarChoice;
            focusId = -1;
            return;
        default: return;
    }
    finishAltarBargain();
}

void Game::finishAltarBargain() {
    for (Prop& p : props) if (p.kind == PROP_ALTAR) p.used = true;
    altarChoice = AltarChoice::None;
    state = State::Exploring;
    focusId = -1;
    saveRun();
    audio.play(Sfx::PactSeal);   // a pact is sealed: its own dark chord, not the holy chime
}

void Game::openAltarPrize() {
    std::mt19937 saved = rng;
    rng.seed(runSeed ^ (static_cast<unsigned>(hero.altarPrizeDepth) * 8191u + 347u));
    for (int slot = 0; slot < SLOT_COUNT; ++slot)
        altarPrizes[slot] = genItem(slot, R_EPIC, hero.altarPrizeDepth, hero.cls);
    rng = saved;
    altarChoice = AltarChoice::Prize;
    state = State::AltarChoice;
    focusId = -1;
}

void Game::chooseAltarOption(int choice) {
    if (state != State::AltarChoice || choice < 0) return;
    if (altarChoice == AltarChoice::CollectorItem) {
        if (choice >= static_cast<int>(hero.bag.size()) || hero.bag[choice].rarity != R_EPIC) return;
        collectorIndex = choice;
        altarChoice = AltarChoice::CollectorSlot;
        focusId = -1;
        return;
    }
    if (altarChoice == AltarChoice::CollectorSlot && choice < SLOT_COUNT && collectorIndex >= 0 &&
        collectorIndex < static_cast<int>(hero.bag.size()) && hero.bag[collectorIndex].rarity == R_EPIC) {
        hero.bag.erase(hero.bag.begin() + collectorIndex);
        addItem(genItem(choice, R_EPIC, depth, hero.cls), true);
        finishAltarBargain();
    } else if (altarChoice == AltarChoice::Blessing && choice < 3 && canTakeAltarBargain(RELIC_BROKER)) {
        applyRelicStats(relic, -1);
        relic = 0;
        recalcStats();
        hero.bossBlessing = static_cast<BossBlessing>(choice + 1);
        finishAltarBargain();
    } else if (altarChoice == AltarChoice::Prize && choice < SLOT_COUNT && hero.altarPrizeDepth >= 0 &&
               (hero.altarPrizeSlots & (1 << choice))) {
        hero.altarReward = altarPrizes[choice];
        hero.altarPrizeDepth = -1;
        altarChoice = AltarChoice::None;
        state = State::Exploring;
        claimAltarReward();
        if (hero.altarReward.valid()) addLog(T("Reward held safely. Free a bag slot to claim it."));
        saveRun();
    }
}

void Game::prepareTrialMob(int mobIdx) {
    Mob& mob = mobs[mobIdx];
    if (hero.altarTrial == AltarTrial::Might) empowerTrialMob(mob);
    if (hero.altarTrial == AltarTrial::LastStand)
        for (Enemy& enemy : mob.squad) enemy.lastStand = true;
    if (hero.altarTrial == AltarTrial::Mirror && !mob.squad.empty() && !mob.squad.front().mirror) {
        mob.squad.resize(1);
        empowerTrialMob(mob);
        mob.squad.front().mirror = true;
    }
}

void Game::empowerTrialMob(Mob& mob) {
    if (mob.altarEmpowered) return;
    mob.altarEmpowered = true;
    const long long pct = altarTrialBoost(hero.trialRarity);
    auto boost = [pct](int stat) {
        return static_cast<int>(std::min((stat * (100LL + pct) + 50) / 100,
                                         static_cast<long long>(std::numeric_limits<int>::max())));
    };
    for (Enemy& enemy : mob.squad) {
        enemy.hp = boost(enemy.hp);
        enemy.maxHp = boost(enemy.maxHp);
        enemy.atk = boost(enemy.atk);
        enemy.def = boost(enemy.def);
        enemy.mr = boost(enemy.mr);
        enemy.shownHp = enemy.ghostHp = static_cast<float>(enemy.hp);
    }
}

void Game::claimAltarReward() {
    if (!hero.altarReward.valid() || static_cast<int>(hero.bag.size()) >= BAG_SIZE) return;
    const Item reward = hero.altarReward;
    hero.altarReward = {};
    addItem(reward, true);
}

void Game::settleBloodOath() {
    if (!hero.bloodOath) return;
    hero.bloodOath = false;
    deriveStats(hero);  // Restore the maximum while keeping current HP.
    addLog(T("Blood Oath fulfilled. Max HP restored."));
    addItem(genItem(SLOT_WEAPON, bloodOathWeapon(hero.bloodOathRarity), depth, hero.cls), true);
}

// ---------- Treasure ----------
void Game::openTreasure() {
    for (Prop& p : props) if (p.kind == PROP_CHEST) p.used = true;
    if (treasureMimic) {
        // it was never a chest
        Prop* chest = nullptr;
        for (Prop& p : props) if (p.kind == PROP_CHEST) chest = &p;
        Mob m;
        m.squad.push_back(makeEnemy(EnemyKind::Mimic, false, ELITE_NONE));
        m.pos = chest ? chest->pos : hero.pos;
        mobs.push_back(m);
        props.erase(std::remove_if(props.begin(), props.end(), [](const Prop& p) { return p.kind == PROP_CHEST; }), props.end());
        addLog(T("The chest grows teeth! It's a Mimic!"));
        audio.play(Sfx::Chomp);
        addShake(10.f);
        state = State::Exploring;
        startBattle(static_cast<int>(mobs.size()) - 1);
        return;
    }
    treasureOpened = true;
    gainGold(treasureGold);
    addItem(treasureItem, true);
    addLog(F("The chest holds {0} gold!", treasureGold));
    audio.play(Sfx::Coin);
    playLater(Sfx::Pickup, 0.3f);
    burst(props.empty() ? hero.pos : props[0].pos, 40, sf::Color(255, 220, 100), 40.f, 160.f, 1.5f, 3.5f, 1.f, 60.f, true);
}

// ---------- Character sheet, perks and gear ----------
void Game::openCharacter(bool levelUp) {
    charLevelUp = levelUp;
    charTab = 0;
    for (int& p : pending) p = 0;
    hasTarget = false;
    focusId = -1;
    state = State::Character;
    audio.play(levelUp ? Sfx::Pickup : Sfx::Click);
}

void Game::addPoint(int a, int d) {
    if (d > 0 && pendingTotal() >= hero.statPoints) { audio.play(Sfx::Error); return; }
    if (d < 0 && pending[a] <= 0) { audio.play(Sfx::Error); return; }
    pending[a] += d;
    audio.play(Sfx::Click, 60.f, 0.f);
}

void Game::closeCharacter(bool apply) {
    if (apply && pendingTotal() > 0) {
        for (int i = 0; i < ATTR_COUNT; ++i) hero.attr[i] += pending[i];
        hero.statPoints -= pendingTotal();
        hero.spentPoints += pendingTotal();
        recalcStats();
        addLog(T("Attributes raised. You feel stronger."));
        burst(hero.pos, 30, sf::Color(255, 220, 100), 30.f, 120.f, 1.5f, 3.f, 1.f, -40.f, true);
        audio.play(Sfx::LevelUp, 60.f);
    } else {
        audio.play(Sfx::Click);
    }
    for (int& p : pending) p = 0;
    state = State::Exploring;
    if (perkPending()) openPerkChoice();
}

bool Game::perkPending() const {
    for (int t = 0; t < PERK_TIERS; ++t)
        if ((hero.level >= PERK_LEVELS[t] && hero.perk[t] < 0) || awakePerkPending(t)) return true;
    return false;
}

// Tier by tier: first the normal perk, then (awakened heroes) that tier's awakened perk.
void Game::openPerkChoice() {
    for (int t = 0; t < PERK_TIERS; ++t) {
        if (hero.level >= PERK_LEVELS[t] && hero.perk[t] < 0) { perkTier = t; perkAwake = false; break; }
        if (awakePerkPending(t)) { perkTier = t; perkAwake = true; break; }
    }
    focusId = -1;
    state = State::PerkChoice;
    audio.play(Sfx::Unlock, 60.f);
}

std::string Game::awakePerkText(int t, int c) const {
    const AwakePerkDef& ap = AWAKE_PERKS[static_cast<int>(hero.cls)][t][c];
    const int sk = awakePerkSkill(ap.kind);
    const std::string desc = sk >= 0 ? F(AWAKE_PERK_DESCS[ap.kind], T(info().skills[sk].name)) : std::string(T(AWAKE_PERK_DESCS[ap.kind]));
    return std::string(T(ap.name)) + " - " + desc;
}

void Game::choosePerk(int c) {
    if (perkAwake) {
        hero.aperk[perkTier] = c;
        addLog(F("Awakened perk: {0}", awakePerkText(perkTier, c)));
    } else {
        hero.perk[perkTier] = c;
        addLog(F("New skill upgrade: {0}", T(info().perks[perkTier][c].name)));
    }
    perkAwake = false;
    recalcStats();
    audio.play(Sfx::LevelUp, 60.f);
    burst(hero.pos, 40, sf::Color(255, 220, 100), 30.f, 140.f, 1.5f, 3.f, 1.f, -40.f, true);
    if (perkPending()) openPerkChoice();
    else if (hero.statPoints > 0) openCharacter(true);
    else state = State::Exploring;
}

void Game::equipFromBag(int i) {
    if (i < 0 || i >= static_cast<int>(hero.bag.size())) return;
    const Item it = hero.bag[i];
    const Item old = hero.equip[it.slot];
    hero.equip[it.slot] = it;
    if (old.valid()) hero.bag[i] = old;
    else hero.bag.erase(hero.bag.begin() + i);
    recalcStats();
    addLog(F("Equipped: {0}", T(itemName(it))));
    audio.play(Sfx::Shield, 60.f);
}

void Game::discardBag(int i) {
    if (i < 0 || i >= static_cast<int>(hero.bag.size())) return;
    addLog(F("Dropped: {0}", T(itemName(hero.bag[i]))));
    hero.bag.erase(hero.bag.begin() + i);
    audio.play(Sfx::Click);
}

void Game::respec() {
    const ClassStats& c = info();
    int refund = 0;
    for (int a = 0; a < ATTR_COUNT; ++a) {
        refund += hero.attr[a] - c.attrs[a];
        hero.attr[a] = c.attrs[a];
    }
    hero.statPoints += refund;
    hero.spentPoints = 0;
    recalcStats();
}

// ---------- Per-frame update ----------
void Game::update(float dt) {
    audio.update(dt);
    if (kingActive) {
        if ((state == State::Battle && inBattle()) || state == State::KingTravel) updateKing(dt);
        else { time += dt; updateEffects(dt); }
        return;
    }
    const bool frozen = state == State::Paused ||
                        ((state == State::Options || state == State::Records) && optionsFrom == State::Paused);
    if (frozen) return;
    time += dt;
    float sdt = dt;
    if (hitStop > 0.f) {   // a few frames of slow motion on big hits
        hitStop -= dt;
        sdt = dt * 0.15f;
    }
    if (state == State::Exploring) updateExploring(sdt);
    if (state == State::Battle && inBattle()) updateBattle(sdt);
    updateAmbience(dt);
    if (state == State::GameOver || state == State::Victory) endScreenTime += dt;
    else if (runActive && state != State::Menu && state != State::Records && !(state == State::Options && optionsFrom == State::Menu))
        hero.stats.seconds += dt;
    updateEffects(sdt);
}

// Room sounds: the campfire crackles louder as the hero gets closer, and the smith's hammer clangs
// on the frame where it meets the anvil. These use the audio's own random numbers only.
void Game::updateAmbience(float dt) {
    if (state == State::Rest || state == State::Blacksmith) {
        if (g_art.smithMotion.ready) {
            const float loop = SMITHMOTION_FRAME_END_MS.back() / 1000.f;
            const float contact = SMITHMOTION_FRAME_END_MS[11] / 1000.f;   // frame 12, "contacto"
            const float now = std::fmod(time, loop), before = std::fmod(std::max(0.f, time - dt), loop);
            if (dt > 0.f && dt < 0.5f && ((before < contact && now >= contact) || (now < before && contact <= now)))
                audio.cue(Sfx::AnvilClang, state == State::Rest ? 28.f : 55.f, 0.03f);
        }
    }
    float fireVolume = state == State::Rest || state == State::Blacksmith ? 30.f : 0.f;
    if (state == State::Exploring)
        for (const Prop& p : props)
            if (p.kind == PROP_FIRE) fireVolume = std::max(fireVolume, 60.f * (1.f - length(hero.pos - p.pos) / (9.f * TILE)));
    crackleTimer -= dt;
    if (fireVolume > 4.f && crackleTimer <= 0.f) {
        audio.cue(Sfx::FireCrackle, fireVolume, 0.25f);
        crackleTimer = 0.18f + 0.35f * (0.5f + 0.5f * std::sin(time * 7.3f) * std::sin(time * 2.9f));
    }
}

void Game::updateEffects(float dt, bool animateAmbient) {
    for (Particle& p : particles) {
        p.vel.y += p.gravity * dt;
        p.vel *= std::pow(p.drag, dt * 10.f);
        p.pos += p.vel * dt;
        p.life -= dt;
    }
    particles.erase(std::remove_if(particles.begin(), particles.end(),
                                   [](const Particle& p) { return p.life <= 0.f; }), particles.end());

    for (FloatText& f : texts) {
        if (f.delay > 0.f) { f.delay -= dt; continue; }
        f.pos += f.vel * dt;
        f.vel.y += 160.f * dt;               // numbers arc up and slow down
        f.vel.x *= std::pow(0.2f, dt);
        if (f.vel.y > 10.f) f.vel.y = 10.f;
        f.life -= dt;
    }
    texts.erase(std::remove_if(texts.begin(), texts.end(), [](const FloatText& f) { return f.life <= 0.f; }), texts.end());

    for (Projectile& p : projectiles) {
        if (p.delay > 0.f) { p.delay -= dt; continue; }
        p.t += dt;
        if (p.t >= p.dur) {
            const sf::Color c = projColor(p.kind);
            const bool small = p.kind == ProjKind::Arrow || p.kind == ProjKind::Dagger;
            burst(p.to, small ? 6 : 24, c, 60.f, 220.f, 1.5f, 4.f, 0.5f, 100.f, true);
            if (p.kind == ProjKind::Bomb) {
                fx(FxKind::Ring, p.to, c, 0.5f, 0.f, 2.f);
                burst(p.to, 40, sf::Color(255, 200, 90), 80.f, 300.f, 2.f, 5.f, 0.7f, 200.f, true);
            }
        }
    }
    projectiles.erase(std::remove_if(projectiles.begin(), projectiles.end(),
                                     [](const Projectile& p) { return p.t >= p.dur; }), projectiles.end());

    for (Fx& f : fxs) {
        if (f.delay > 0.f) { f.delay -= dt; continue; }
        f.t += dt;
    }
    fxs.erase(std::remove_if(fxs.begin(), fxs.end(), [](const Fx& f) { return f.t >= f.dur; }), fxs.end());

    for (auto& ps : pendingSfx) {
        ps.first -= dt;
        if (ps.first <= 0.f) audio.play(ps.second);
    }
    pendingSfx.erase(std::remove_if(pendingSfx.begin(), pendingSfx.end(),
                                    [](const std::pair<float, Sfx>& p) { return p.first <= 0.f; }), pendingSfx.end());
    for (PendingCue& pc : pendingCues) {
        pc.delay -= dt;
        if (pc.delay <= 0.f) audio.cue(pc.sfx, pc.volume);
    }
    pendingCues.erase(std::remove_if(pendingCues.begin(), pendingCues.end(),
                                     [](const PendingCue& p) { return p.delay <= 0.f; }), pendingCues.end());

    if (heroPose != Pose::Idle) {
        heroPoseT += dt;
        if (heroPoseT >= heroPoseDur) heroPose = Pose::Idle;
    }
    if (!toasts.empty()) {
        toasts.front().t += dt;
        if (toasts.front().t > 3.6f) toasts.pop_front();
    }
    shake = std::max(0.f, shake - dt * 40.f);
    fade = std::max(0.f, fade - dt * 2.5f);
    flashWhite = std::max(0.f, flashWhite - dt * 3.f);
    zoom = std::max(0.f, zoom - dt * 1.5f);
    if (animateAmbient) updateAmbient(dt);
}

void Game::updateAmbient(float dt) {
    const bool inDungeon = state == State::Exploring || state == State::Battle || state == State::Character ||
                           state == State::Shop || state == State::Rest || state == State::Treasure || state == State::Altar || state == State::AltarChoice ||
                           state == State::PerkChoice || state == State::Map;
    const std::size_t want = 45;
    while (ambient.size() < want) {
        Particle p{};
        if (!inDungeon || theme == Theme::Hell || theme == Theme::Forge || theme == Theme::Lair) {   // rising embers
            p.pos = inDungeon ? sf::Vector2f(randFloat(0.f, WIN_W * 1.f), randFloat(TILE, STAGE_H))
                              : sf::Vector2f(randFloat(viewRect.left, viewRect.left + viewRect.width),
                                             randFloat(viewRect.top, viewRect.top + viewRect.height));
            p.vel = {randFloat(-8.f, 8.f), randFloat(-35.f, -12.f)};
            p.col = sf::Color(255, randInt(90, 170), 40);
            p.glow = true;
        } else if (theme == Theme::Swamp) {          // fireflies
            p.pos = {randFloat(TILE, WIN_W - TILE * 1.f), randFloat(TILE, STAGE_H - TILE)};
            p.vel = {randFloat(-12.f, 12.f), randFloat(-12.f, 12.f)};
            p.col = sf::Color(200, 255, 120);
            p.glow = true;
        } else if (theme == Theme::Throne || theme == Theme::Crypt) {   // dark sparks / ghost wisps
            p.pos = {randFloat(TILE, WIN_W - TILE * 1.f), randFloat(TILE, STAGE_H - TILE)};
            p.vel = {randFloat(-6.f, 6.f), randFloat(-20.f, -5.f)};
            p.col = theme == Theme::Throne ? sf::Color(190, 110, 255) : sf::Color(150, 200, 255);
            p.glow = true;
        } else {                                      // dust motes
            p.pos = {randFloat(TILE, WIN_W - TILE * 1.f), randFloat(TILE, STAGE_H - TILE)};
            p.vel = {randFloat(-6.f, 6.f), randFloat(-4.f, 4.f)};
            p.col = sf::Color(230, 220, 200, 110);
        }
        p.maxLife = p.life = randFloat(2.f, 6.f);
        p.size = randFloat(0.8f, 2.f);
        p.drag = 1.f;
        ambient.push_back(p);
    }
    for (Particle& p : ambient) {
        p.pos += p.vel * dt;
        p.life -= dt;
    }
    ambient.erase(std::remove_if(ambient.begin(), ambient.end(),
                                 [](const Particle& p) { return p.life <= 0.f; }), ambient.end());
}

// ---------- Room background (rendered once per room) ----------
void Game::buildBackground() {
    lightTick = -1;
    std::mt19937 lr(static_cast<unsigned>(runSeed + depth * 7919 + 17));
    auto R  = [&](int lo, int hi) { return std::uniform_int_distribution<int>(lo, hi)(lr); };
    auto RF = [&](float lo, float hi) { return std::uniform_real_distribution<float>(lo, hi)(lr); };
    const ThemeDef& r = themeDef();
    sf::RenderTexture& bg = bgTex;
    bg.clear(sf::Color::Black);

    // Batch solid rectangular tiles. Flush before the irregular decorations
    // so cracks that might cross a tile edge retain their original draw order.
    sf::VertexArray tiles(sf::Quads);
    const auto tileRect = [&](float x, float y, float w, float h, sf::Color color) {
        tiles.append(sf::Vertex({x, y}, color));
        tiles.append(sf::Vertex({x + w, y}, color));
        tiles.append(sf::Vertex({x + w, y + h}, color));
        tiles.append(sf::Vertex({x, y + h}, color));
    };
    const auto flushTiles = [&](sf::RenderTarget& target) {
        if (tiles.getVertexCount()) {
            target.draw(tiles);
            tiles.clear();
        }
    };
    // floor slabs
    for (int ty = 1; ty < MAP_H - 1; ++ty) {
        for (int tx = 1; tx < MAP_W - 1; ++tx) {
            const float x = static_cast<float>(tx * TILE), y = static_cast<float>(ty * TILE);
            const sf::Color base = shade((tx + ty) % 2 ? r.floorA : r.floorB, R(-6, 6));
            tileRect(x + 1.f, y + 1.f, TILE - 2.f, TILE - 2.f, base);
            tileRect(x + 1.f, y + 1.f, TILE - 2.f, 2.f, tint(shade(base, 16)));
            tileRect(x + 1.f, y + 1.f, 2.f, TILE - 2.f, tint(shade(base, 10)));
            tileRect(x + 1.f, y + TILE - 3.f, TILE - 2.f, 2.f, tint(shade(base, -22)));
            tileRect(x + TILE - 3.f, y + 1.f, 2.f, TILE - 2.f, tint(shade(base, -16)));
            if (R(1, 100) <= 22) {
                flushTiles(bg);
                sf::Vector2f a(x + RF(8, 32), y + RF(8, 32));
                for (int k = 0; k < 3; ++k) {
                    const sf::Vector2f b = a + sf::Vector2f(RF(-8, 8), RF(-8, 8));
                    bg.draw(seg(a, b, 1.f, shade(base, -30)));
                    a = b;
                }
            }
            if (R(1, 100) <= 30) {
                flushTiles(bg);
                bg.draw(circ(RF(1.f, 2.2f), shade(base, R(0, 1) ? 18 : -18), {x + RF(6, 34), y + RF(6, 34)}));
            }
        }
    }
    flushTiles(bg);
    // shadow cast by the top and left walls onto the floor
    gradientRect(bg, {TILE, TILE, (MAP_W - 2) * TILE * 1.f, 14.f}, sf::Color(0, 0, 0, 110), sf::Color(0, 0, 0, 0));
    {
        sf::VertexArray va(sf::Quads, 4);
        va[0] = sf::Vertex({TILE * 1.f, TILE * 1.f}, sf::Color(0, 0, 0, 90));
        va[1] = sf::Vertex({TILE + 10.f, TILE * 1.f}, sf::Color(0, 0, 0, 0));
        va[2] = sf::Vertex({TILE + 10.f, (MAP_H - 1) * TILE * 1.f}, sf::Color(0, 0, 0, 0));
        va[3] = sf::Vertex({TILE * 1.f, (MAP_H - 1) * TILE * 1.f}, sf::Color(0, 0, 0, 90));
        bg.draw(va);
    }

    // room decorations
    auto floorPt = [&]() {
        return sf::Vector2f(RF(1.3f * TILE, (MAP_W - 1.3f) * TILE), RF(1.3f * TILE, (MAP_H - 1.3f) * TILE));
    };
    // clutter stays off the way between the doors, the service in the centre and the boss
    auto clutterPt = [&](float r = 10.f) {
        sf::Vector2f p = floorPt();
        for (int i = 0; i < 40 && decor::keepOut(p, r, nodeType); ++i) p = floorPt();
        return p;
    };
    std::mt19937 dr(static_cast<unsigned>(runSeed * 13u + depth * 7907u + static_cast<unsigned>(nodeType) * 271u + 5u));
    decor::Painter paint{bg, dr, theme, nodeType, r, staticLights};
    paint.walkway();
    switch (theme) {
        case Theme::Moss:  // moss and mushrooms
            for (int i = 0; i < 16; ++i)
                bg.draw(circ(RF(8, 20), sf::Color(70, 130, 50, 70), floorPt(), NONE, 0.f, {1.f, RF(0.5f, 0.9f)}));
            for (int i = 0; i < 7; ++i) {
                const sf::Vector2f p = clutterPt();
                bg.draw(rect({3.f, 6.f}, sf::Color(220, 210, 180), p + sf::Vector2f(0, 3)));
                bg.draw(circ(5.f, sf::Color(190, 50, 40), p, sf::Color(90, 20, 20), 1.f, {1.f, 0.6f}));
                bg.draw(circ(1.f, sf::Color::White, p + sf::Vector2f(-2, -1)));
            }
            break;
        case Theme::Bones:  // bones, skulls, cobwebs
            for (int i = 0; i < 12; ++i) {
                const sf::Vector2f p = clutterPt();
                const float a = RF(0, 180);
                const sf::Vector2f d(std::cos(a * PI / 180.f) * 6.f, std::sin(a * PI / 180.f) * 6.f);
                const sf::Color b(205, 200, 180);
                bg.draw(rect({12.f, 2.5f}, b, p, a));
                for (float s : {-1.f, 1.f}) bg.draw(circ(2.f, b, p + d * s));
            }
            for (int i = 0; i < 4; ++i) {
                const sf::Vector2f p = clutterPt();
                bg.draw(circ(5.f, sf::Color(215, 210, 190), p, sf::Color(90, 85, 75), 1.f));
                bg.draw(circ(1.4f, sf::Color(30, 25, 25), p + sf::Vector2f(-2, -0.5f)));
                bg.draw(circ(1.4f, sf::Color(30, 25, 25), p + sf::Vector2f(2, -0.5f)));
            }
            for (sf::Vector2f c : {sf::Vector2f(TILE, TILE), {(MAP_W - 1) * TILE * 1.f, TILE * 1.f}}) {
                const float dir = c.x < WIN_W / 2 ? 1.f : -1.f;
                for (int k = 0; k < 5; ++k) {
                    const float a = k * 22.f * PI / 180.f;
                    bg.draw(seg(c, c + sf::Vector2f(dir * std::cos(a) * 30.f, std::sin(a) * 30.f), 1.f, sf::Color(220, 220, 220, 90)));
                }
                for (float rr : {10.f, 18.f, 26.f})
                    for (int k = 0; k < 4; ++k) {
                        const float a0 = k * 22.f * PI / 180.f, a1 = (k + 1) * 22.f * PI / 180.f;
                        bg.draw(seg(c + sf::Vector2f(dir * std::cos(a0) * rr, std::sin(a0) * rr),
                                    c + sf::Vector2f(dir * std::cos(a1) * rr, std::sin(a1) * rr), 1.f, sf::Color(220, 220, 220, 70)));
                    }
            }
            break;
        case Theme::Swamp:  // puddles and reeds
            for (int i = 0; i < 9; ++i) {
                const sf::Vector2f p = clutterPt(16.f);
                const float rr = RF(10, 22);
                bg.draw(circ(rr, sf::Color(35, 75, 85, 200), p, sf::Color(25, 50, 50, 200), 2.f, {1.f, 0.55f}));
                bg.draw(circ(rr * 0.4f, sf::Color(120, 170, 180, 90), p + sf::Vector2f(-rr * 0.3f, -2), NONE, 0.f, {1.f, 0.4f}));
            }
            for (int i = 0; i < 10; ++i) {
                const sf::Vector2f p = clutterPt();
                for (int k = -1; k <= 1; ++k)
                    bg.draw(seg(p, p + sf::Vector2f(k * 4.f, -RF(10, 16)), 1.5f, sf::Color(90, 130, 60)));
            }
            break;
        case Theme::Hall: {  // rug, hay and barrels
            const sf::Vector2f c(WIN_W / 2.f, DOOR_Y * TILE + TILE / 2.f);
            bg.draw(rect({300.f, 130.f}, sf::Color(120, 35, 35), c, 0.f, sf::Color(200, 160, 70), 3.f));
            bg.draw(rect({280.f, 110.f}, NONE, c, 0.f, sf::Color(170, 120, 50), 1.5f));
            for (int k = -3; k <= 3; ++k)
                bg.draw(poly({c + sf::Vector2f(k * 36.f, -12), c + sf::Vector2f(k * 36.f + 12, 0),
                              c + sf::Vector2f(k * 36.f, 12), c + sf::Vector2f(k * 36.f - 12, 0)}, sf::Color(170, 120, 50)));
            for (int i = 0; i < 5; ++i) {
                const sf::Vector2f p = floorPt();
                bg.draw(circ(12.f, sf::Color(200, 170, 80), p, sf::Color(150, 120, 50), 1.f, {1.3f, 0.6f}));
                for (int k = 0; k < 6; ++k)
                    bg.draw(seg(p, p + sf::Vector2f(RF(-16, 16), RF(-6, 6)), 1.f, sf::Color(230, 200, 110)));
            }
            for (sf::Vector2f p : {sf::Vector2f(1.6f * TILE, 1.6f * TILE), {(MAP_W - 1.6f) * TILE, (MAP_H - 1.6f) * TILE}}) {
                bg.draw(circ(13.f, sf::Color(120, 80, 40), p, sf::Color(60, 40, 20), 2.f));
                bg.draw(circ(9.f, NONE, p, sf::Color(90, 90, 100), 1.5f));
            }
            break;
        }
        case Theme::Hell:  // lava cracks
            for (int i = 0; i < 7; ++i) {
                sf::Vector2f a = clutterPt(24.f);
                staticLights.push_back(Light{a, 70.f, sf::Color(120, 45, 10)});
                for (int k = 0; k < 5; ++k) {
                    const sf::Vector2f b = a + sf::Vector2f(RF(-22, 22), RF(-14, 14));
                    bg.draw(seg(a, b, 5.f, sf::Color(120, 30, 10)));
                    bg.draw(seg(a, b, 2.5f, sf::Color(255, 140, 30)));
                    bg.draw(seg(a, b, 1.f, sf::Color(255, 230, 120)));
                    a = b;
                }
            }
            break;
        case Theme::Throne: {  // carpet and throne
            const float cx = MAP_W / 2.f * TILE;
            bg.draw(rect({60.f, (MAP_H - 2) * TILE * 1.f}, sf::Color(110, 20, 45), {cx, MAP_H * TILE / 2.f}, 0.f, sf::Color(220, 170, 60), 2.f));
            for (int k = 0; k < 7; ++k)
                bg.draw(poly({{cx, TILE * 1.4f + k * 42.f}, {cx + 9, TILE * 1.4f + k * 42.f + 9},
                              {cx, TILE * 1.4f + k * 42.f + 18}, {cx - 9, TILE * 1.4f + k * 42.f + 9}}, sf::Color(220, 170, 60)));
            bg.draw(rect({54.f, 30.f}, sf::Color(70, 30, 60), {cx, TILE + 14.f}, 0.f, sf::Color(220, 170, 60), 2.f));
            bg.draw(rect({70.f, 10.f}, sf::Color(90, 40, 80), {cx, TILE + 4.f}, 0.f, sf::Color(220, 170, 60), 2.f));
            for (float px : {cx - 120.f, cx + 120.f, cx - 260.f, cx + 260.f}) {
                bg.draw(circ(14.f, sf::Color(90, 80, 100), {px, TILE * 2.2f}, sf::Color(40, 35, 50), 2.f));
                bg.draw(circ(14.f, sf::Color(90, 80, 100), {px, (MAP_H - 2.2f) * TILE}, sf::Color(40, 35, 50), 2.f));
            }
            for (float px : {cx - 120.f, cx + 120.f})
                staticLights.push_back(Light{{px, TILE * 2.2f}, 90.f, sf::Color(110, 40, 140)});
            break;
        }
        case Theme::Crypt: {  // tombs, candles, ghostly mist
            for (int i = 0; i < 5; ++i) {
                const sf::Vector2f p(RF(2.5f * TILE, (MAP_W - 2.5f) * TILE), (i % 2 ? 2.f : MAP_H - 2.f) * TILE);
                bg.draw(rect({34.f, 18.f}, sf::Color(95, 98, 110), p, 0.f, sf::Color(40, 42, 50), 2.f));
                bg.draw(rect({28.f, 4.f}, sf::Color(120, 124, 138), p + sf::Vector2f(0, -5)));
                bg.draw(rect({3.f, 10.f}, sf::Color(70, 72, 82), p + sf::Vector2f(0, 2)));
                bg.draw(rect({9.f, 3.f}, sf::Color(70, 72, 82), p + sf::Vector2f(0, 0)));
            }
            for (int i = 0; i < 8; ++i) {
                const sf::Vector2f p = clutterPt();
                bg.draw(rect({4.f, 8.f}, sf::Color(230, 225, 200), p));
                bg.draw(circ(2.f, sf::Color(255, 220, 140), p + sf::Vector2f(0, -6)));
                staticLights.push_back(Light{p, 45.f, sf::Color(90, 110, 140)});
            }
            for (int i = 0; i < 14; ++i)
                bg.draw(circ(RF(14, 30), sf::Color(150, 170, 220, 18), floorPt(), NONE, 0.f, {1.6f, 0.5f}));
            break;
        }
        case Theme::Forge: {  // anvils, molten channels, scrap
            const float y = DOOR_Y * TILE + TILE / 2.f;
            for (float yy : {y - 2.f * TILE, y + 2.f * TILE}) {
                bg.draw(rect({(MAP_W - 6) * TILE * 1.f, 12.f}, sf::Color(60, 30, 20), {WIN_W / 2.f, yy}, 0.f, sf::Color(40, 35, 35), 3.f));
                bg.draw(rect({(MAP_W - 6) * TILE * 1.f - 4.f, 6.f}, sf::Color(255, 140, 40), {WIN_W / 2.f, yy}));
                bg.draw(rect({(MAP_W - 6) * TILE * 1.f - 4.f, 2.f}, sf::Color(255, 230, 140), {WIN_W / 2.f, yy}));
                for (float x = 4.f * TILE; x < (MAP_W - 3) * TILE; x += 110.f)
                    staticLights.push_back(Light{{x, yy}, 80.f, sf::Color(130, 60, 15)});
            }
            for (int i = 0; i < 3; ++i) {
                const sf::Vector2f p = clutterPt(16.f);
                bg.draw(rect({30.f, 8.f}, sf::Color(60, 60, 70), p, 0.f, sf::Color(25, 25, 30), 1.5f));
                bg.draw(rect({14.f, 10.f}, sf::Color(50, 50, 58), p + sf::Vector2f(0, 9)));
                bg.draw(poly({p + sf::Vector2f(15, -4), p + sf::Vector2f(24, 0), p + sf::Vector2f(15, 4)}, sf::Color(60, 60, 70)));
            }
            for (int i = 0; i < 18; ++i)
                bg.draw(rect({RF(4, 10), RF(2, 4)}, sf::Color(R(80, 120), R(70, 90), R(60, 80)), clutterPt(), RF(0, 180)));
            break;
        }
        case Theme::Lair: {  // gold hoard, scorch marks, big bones
            for (int i = 0; i < 6; ++i)
                bg.draw(circ(RF(18, 34), sf::Color(20, 12, 8, 90), floorPt(), NONE, 0.f, {1.f, 0.6f}));
            for (sf::Vector2f c : {sf::Vector2f(3.f * TILE, 2.2f * TILE), {(MAP_W - 3.f) * TILE, (MAP_H - 2.2f) * TILE},
                                   {(MAP_W - 4.f) * TILE, 2.f * TILE}}) {
                bg.draw(circ(34.f, sf::Color(170, 130, 40), c, sf::Color(110, 80, 20), 2.f, {1.f, 0.55f}));
                for (int k = 0; k < 26; ++k)
                    bg.draw(circ(3.f, sf::Color(240, R(190, 220), 70), c + sf::Vector2f(RF(-28, 28), RF(-14, 12)), sf::Color(150, 110, 30), 0.8f));
                bg.draw(poly({c + sf::Vector2f(-6, -12), c + sf::Vector2f(-2, -20), c + sf::Vector2f(2, -12)}, sf::Color(220, 60, 80)));
                staticLights.push_back(Light{c, 70.f, sf::Color(120, 90, 20)});
            }
            for (int i = 0; i < 3; ++i) {  // giant ribs
                const sf::Vector2f p = clutterPt(20.f);
                for (int k = 0; k < 4; ++k)
                    bg.draw(seg(p + sf::Vector2f(k * 9.f, 0), p + sf::Vector2f(k * 9.f + 6.f, -14.f), 3.f, sf::Color(215, 205, 180)));
                bg.draw(seg(p + sf::Vector2f(-4, 0), p + sf::Vector2f(34, 0), 3.f, sf::Color(200, 190, 165)));
            }
            break;
        }
    }
    paint.zoneFloor();
    paint.roomFloor();

    // Use the same ordered quad buffer for the solid bricks and highlights.
    for (int ty = 0; ty < MAP_H; ++ty) {
        for (int tx = 0; tx < MAP_W; ++tx) {
            if (!(tx == 0 || ty == 0 || tx == MAP_W - 1 || ty == MAP_H - 1)) continue;
            const float x = static_cast<float>(tx * TILE), y = static_cast<float>(ty * TILE);
            tileRect(x, y, TILE, TILE, shade(r.wall, -30));
            for (int row = 0; row < 4; ++row) {
                const float off = (row + ty) % 2 ? 0.f : 10.f;
                for (float bx = -off; bx < TILE; bx += 20.f) {
                    const float l = std::max(bx, 0.f), rgt = std::min(bx + 19.f, TILE - 1.f);
                    if (rgt <= l) continue;
                    const sf::Color bc = shade(r.wall, R(-8, 10));
                    tileRect(x + l, y + row * 10.f, rgt - l, 9.f, bc);
                    tileRect(x + l, y + row * 10.f, rgt - l, 1.f, shade(bc, 22));
                }
            }
        }
    }
    flushTiles(bg);

    // repeating brick tile (2x2 wall tiles) for the screen margins
    wallTex.clear(shade(r.wall, -30));
    for (int row = 0; row < 8; ++row) {
        const float off = row % 2 ? 0.f : 10.f;
        for (float bx = -off; bx < 2.f * TILE; bx += 20.f) {
            const float l = std::max(bx, 0.f), rgt = std::min(bx + 19.f, 2.f * TILE);
            if (rgt <= l) continue;
            const sf::Color bc = shade(r.wall, R(-8, 10));
            tileRect(l, row * 10.f, rgt - l, 9.f, bc);
            tileRect(l, row * 10.f, rgt - l, 1.f, shade(bc, 22));
        }
    }
    flushTiles(wallTex);
    wallTex.display();

    // darker inner edge of the wall ring gives a bit of depth
    sf::RectangleShape edge({(MAP_W - 2) * TILE * 1.f, (MAP_H - 2) * TILE * 1.f});
    edge.setPosition(TILE, TILE);
    edge.setFillColor(NONE);
    edge.setOutlineThickness(3.f);
    edge.setOutlineColor(sf::Color(0, 0, 0, 120));
    bg.draw(edge);

    paint.zoneWalls();
    paint.roomWalls();

    // torch brackets
    torches.clear();
    for (int x : {3, 8, 13, 17}) torches.push_back({x * TILE + TILE / 2.f, TILE * 0.55f});
    // (no torches on the bottom wall: they looked odd and sat on the Escalation line)
    for (sf::Vector2f p : torches) {
        bg.draw(rect({6.f, 12.f}, sf::Color(60, 45, 35), p + sf::Vector2f(0, 8), 0.f, sf::Color(25, 20, 15), 1.f));
        bg.draw(rect({10.f, 4.f}, sf::Color(90, 70, 50), p + sf::Vector2f(0, 2), 0.f, sf::Color(25, 20, 15), 1.f));
    }
    bg.display();
}
