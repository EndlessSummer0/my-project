// game.hpp - the game state and its main loop. The bigger parts of the game are
// implemented in world.hpp (rooms, map, exploration), battle.hpp (combat),
// screens.hpp (menus, shop, character sheet, drawing) and persist.hpp (saving).
#pragma once
#include "audio.hpp"
#include "sprites.hpp"
#include "king_data.hpp"
#include "merc_data.hpp"
#include "sound_map.hpp"

// ---------- Run-time structures ----------
// Numbers for the end-of-run summary screen. Saved with the run.
struct RunStats {
    float seconds = 0.f;         // time spent playing (menus and pause don't count)
    long long dealt = 0, taken = 0;
    int bestHit = 0, goldEarned = 0, potions = 0, rooms = 0;
    Item bestItem;               // rarest (then most valuable) item found
};

struct Hero {
    ClassType cls{};
    int level = 1, xp = 0, xpNext = 20, statPoints = 0, spentPoints = 0;
    int attr[ATTR_COUNT] = {};
    int perk[PERK_TIERS] = {-1, -1, -1};     // chosen option per tier, -1 = not chosen yet
    int aperk[PERK_TIERS] = {-1, -1, -1};    // awakened perk chosen per tier (awakened heroes only), -1 = not chosen yet
    int bonus[STAT_COUNT] = {};              // permanent bonuses (relic, dragon heart...)
    Item equip[SLOT_COUNT];
    std::vector<Item> bag;
    // derived (see Game::deriveStats)
    int maxHp = 1, maxMp = 1, atk = 0, mag = 0, def = 0, mr = 0, crit = 0, dodge = 0;
    int hp = 1, mp = 0, gold = 0;
    int cons[CONS_COUNT] = {};
    sf::Vector2f pos;
    float facing = 1.f, walk = 0.f, safeTimer = 0.f, stepTimer = 0.f;
    bool moving = false;
    // battle state
    int skillCd[2] = {0, 0};
    int poisonTurns = 0, poisonDmg = 0, burnTurns = 0, burnDmg = 0, weakTurns = 0, sunderTurns = 0;
    int smokeTurns = 0, barrier = 0, barrierTurns = 0;
    bool defending = false, undyingUsed = false, layUsed = false, firstHit = true, nextCrit = false;
    int critCurseTurns = 0;    // Vampire Lord's curse on a Rogue: -25% crit chance, no opening crit bonus
    bool awakened = false;     // the awakened version of the class (Hero Awakening), bought with blessing points
    int kills = 0;
    bool bloodOath = false;
    int bloodOathRarity = 1;  // rarity of the bargain, sets the HP cost and the weapon
    int trialRarity = 1;      // rarity of the Trial of Might
    AltarTrial altarTrial = AltarTrial::None;
    int trialMob = -1, trialWinsLeft = 0;
    int altarPrizeDepth = -1, oracleUntil = -1;
    int altarPrizeSlots = (1 << SLOT_COUNT) - 1;
    bool passage = false;
    BossBlessing bossBlessing = BossBlessing::None;
    Item altarReward;
    RunStats stats;           // shown on the end-of-run summary
};

// What an enemy will do on its next turn. It is shown to the player in advance.

struct Enemy {
    bool demonKing = false;
    bool awakened = false;
    EnemyKind kind{};
    int elite = ELITE_NONE;
    int hp = 1, maxHp = 1, atk = 0, def = 0, mr = 0, dodgeBonus = 0;
    int kingMagic = 0;
    bool alive = true;
    int turn = 0;
    int cd[3] = {0, 0, 0};                   // ability cooldowns
    Intent intent = Intent::Attack;
    int healTarget = 0;                      // ally a healer will heal
    int shieldTurns = 0, phaseTurns = 0;
    int poisonTurns = 0, poisonDmg = 0, burnTurns = 0, burnDmg = 0, weakTurns = 0;
    bool stunned = false, frozen = false, phase2 = false, stolen = false, follower = false, cursed = false;
    int shadowHits = 0;        // Vampire Lord's Blade Shadow: hero actions left in which crits miss it
    bool summoned = false;     // the Queen has called the Demon King
    int storyWard = 0;         // Veteran Trial Slime King's temporary absorb pool
    int storyWardUntil = 0;    // expires after the next hero action and its enemy phase
    int aim = -2;              // who its next attack goes for: -2 not chosen yet, -1 the hero, 0.. a mercenary
    int lastAim = -2;          // who it hit last (it likes to change)
    int royalPowerTurns = 0;   // shared damage bonus for three completed rounds after his arrival
    bool royalPowerFresh = false; // summoned after the Queen's phase began; skip this round's timer tick
    unsigned awakeBits = 0;    // Heroes Mode awakened abilities: 1 = first-hit/half-HP trick used, 2 = Bone Lord risen
    int rallyAtk = 0;          // Ogre Chief's war cry: extra attack until the end of the round
    // battle animation
    float animOffset = 0.f, flash = 0.f, lunge = 0.f, knock = 0.f, death = 0.f;
    float hitDelay = -1.f, hitStrength = 0.f;   // a hit whose visuals are still on the way
    bool hitHeavy = false;
    bool graveMarked = false;
    bool mirror = false, lastStand = false;
    Intent animatedIntent = Intent::Attack;
    float actionMotion = 0.f, actionDuration = 1.f;
    float shownHp = 0.f, ghostHp = 0.f;
};

// A group of monsters walking around a room. Touching it starts a battle with the whole squad.
struct Mob {
    std::vector<Enemy> squad;
    sf::Vector2f pos, dir;
    float timer = 0.f, facing = -1.f, animOffset = 0.f;
    bool aggro = false;
    bool altarEmpowered = false;
    float walkPhase = 0.f, walkWeight = 0.f;
    bool alive() const {
        return std::any_of(squad.begin(), squad.end(), [](const Enemy& e) { return e.alive; });
    }
    const Enemy& leader() const {
        for (const Enemy& e : squad) if (e.alive) return e;
        return squad.front();
    }
};

enum PropKind { PROP_MERCHANT, PROP_FIRE, PROP_CHEST, PROP_ALTAR, PROP_MYSTERY };
struct Prop {
    PropKind kind;
    sf::Vector2f pos;
    bool used = false;
};

struct MapNode {
    NodeType type = NodeType::Fight;
    int theme = 0;
};

struct Particle {
    sf::Vector2f pos, vel;
    float life, maxLife, size, gravity, drag;
    sf::Color col;
    bool glow;
};

struct FloatText {
    sf::Vector2f pos, vel;
    std::string text;
    sf::Color col;
    float life, delay;
    unsigned size;
    bool big;
};

enum class ProjKind { Arrow, Fireball, DarkOrb, Drain, Frost, Arcane, Venom, Dagger, Holy, Bomb };

struct Projectile {
    sf::Vector2f from, to;
    float t, dur, delay;
    ProjKind kind;
};

// Short-lived drawn effects: weapon slashes, claw marks, shock rings, light beams...
enum class FxKind { Slash, Cross, Ring, Beam, Claw, Bite, Impact, Shards, Rune, Bubble, Thrust, Picture, PetCall };
struct Fx {
    FxKind kind;
    sf::Vector2f pos;
    float t, dur, delay, rot, size;
    sf::Color col;
    int pic = -1;          // Picture: monster pose slot whose MP_FX picture is shown
    bool mirror = false;
};

struct Light {
    sf::Vector2f pos;
    float radius;
    sf::Color col;
};

struct Toast {
    std::string title, text;
    sf::Color col;
    float t;
    bool context = false;
};

struct Settings {
    int music = 60, sfx = 80;               // percent
    int speed = 1;                          // 0 slow, 1 normal, 2 fast
    bool shake = true;
    bool fullscreen = true;
    bool contextTips = true;
    int lang = LANG_EN;
};

struct ScoreEntry {
    int score = 0, depth = 0, cls = 0, diff = 1, mode = 0, level = 1, curse = 0;
    bool won = false;
};

// Kept between runs: achievements, high scores and the last menu choices.
enum ContextTip : unsigned { TipAttributes = 1, TipHeavy = 2, TipReserve = 4, TipCommand = 8,
    TipFirstBattle = 16, TipFirstShop = 32, TipFirstRest = 64, TipFirstPerk = 128, TipSkillReady = 256 };

struct Profile {
    unsigned seenTips = 0;
    std::uint64_t ach = 0;      // one bit per achievement (Ach, 60 of them)
    int eliteKills = 0;
    unsigned classWins = 0;
    int bestStoryWin = -1;
    std::vector<ScoreEntry> scores;
    int demonKingBest = 0;
    std::array<std::array<int, 3>, ENEMY_KINDS + ORIGINAL_CLASS_COUNT> kingRecords{};
    int kingDailyDay = 0, kingDailyBest = 0, kingDailyTries = 0;
    std::uint64_t kingMedals = 0;
    int difficulty = 1, mode = 0, relic = 0;
    int curseUnlocked = 0, curse = 0;           // highest curse level unlocked, last one picked
    std::array<int, ENEMY_KINDS> bestiary{};    // kills per monster kind, over all runs
    int dailyDay = 0, dailyBest = 0, dailyTries = 0;   // the last Daily played (yyyymmdd), best score and tries that day
    int curseCleared = -1;                      // highest curse level won in Story on Hard (-1: none)
    int blessing = 0, blessingEarned = 0;       // blessing points to spend, and earned in total
    unsigned awakened = 0;                      // bit per class: its awakened hero was bought
    unsigned secretUnlock = 0;                   // secret hero unlocks; old profiles start with none
    std::array<int, CLASS_COUNT> skin{};        // chosen costume per hero (0 Classic, 1 Gran Salon)
    unsigned monSkin = 0;                       // monster and boss skins switched on (bit per EnemyKind)
    // Mercenaries (Heroes Mode): affinity points per hero, talks already read (bit per talk), heroes hired once.
    std::array<int, ORIGINAL_CLASS_COUNT> mercPoints{}, mercTalks{};
    std::array<int, ORIGINAL_CLASS_COUNT> mercGear{};    // armorer level 0..3 per original hero (+10% HP and attack each)
    unsigned mercMet = 0;
    bool barUnlocked = false;                   // opened by the first run won with a mercenary
    std::array<Item, 3> stash{};                // items kept in the bar between runs (slots open with affinity)
    unsigned mercRequest = 0;                   // bit per hero: a message left with the bartender, offered at your next campfire
    unsigned barBell = 0;                       // bit per hero: came to your campfire because you asked; the bar's door bell rings once for them
    int barFund = 0, barLevel = 1;              // tavern fund (gold kept from your runs) and tavern level 1..4
    int bartender = 0;                          // who tends the bar: 0 not chosen yet, 1 man, 2 woman
    bool drink = false;                         // a drink bought at the bar: your next run starts with a spare potion
    int barVisits = 0;                          // times the bar was opened (picks the rumour)
    int lastRunCls = -1, lastRunDepth = 0, lastRunKiller = -1;   // the last finished run: the bartender talks about it
    bool lastRunWon = false, lastRunSaid = true;
    // Starting stat upgrades bought with blessing points, per class and attribute
    // (normal heroes up to UPGRADE_MAX, awakened heroes up to AWAKEN_UPGRADE_MAX).
    std::array<std::array<int, ATTR_COUNT>, CLASS_COUNT> upgrades{}, awakeUpgrades{};
    int monsterKills() const { int n = 0; for (int k : bestiary) n += k; return n; }
};

enum class State { Menu, Options, Records, Exploring, Battle, Paused, Character, PerkChoice, Map, Shop, Rest,
                   Treasure, GameOver, Victory, Altar, AltarChoice, Mystery, MysteryResult, Blacksmith, KingDungeon, KingRecruit, KingTravel, KingResults, KingSetup, KingManage, KingPerks, KingDifficulty, Medals, KingRoomMenu, KingHistory, KingVault, KingGear, KingEvent, KingScout, KingHelp, KingBestiary, KingDaily, KingStart };
enum class BattleResult { None, Won, Lost, Fled };

struct Widget {
    sf::FloatRect r;
    int id;
};

const float SPEED_MUL[3] = {1.35f, 1.f, 0.6f};
const char* const SPEED_NAMES[3] = {"Slow", "Normal", "Fast"};

// ---------- Layout ----------
constexpr int BATTLE_BUTTONS = 6;
const sf::FloatRect BATTLE_RECTS[BATTLE_BUTTONS] = {
    {14.f, 474.f, 124.f, 40.f}, {143.f, 474.f, 124.f, 40.f}, {272.f, 474.f, 124.f, 40.f},
    {401.f, 474.f, 124.f, 40.f}, {530.f, 474.f, 124.f, 40.f}, {659.f, 474.f, 127.f, 40.f}};
const sf::FloatRect CHAR_PANEL(40.f, 14.f, 720.f, 492.f);

int digitOf(sf::Keyboard::Key k) {
    if (k >= sf::Keyboard::Num1 && k <= sf::Keyboard::Num9)       return k - sf::Keyboard::Num1 + 1;
    if (k >= sf::Keyboard::Numpad1 && k <= sf::Keyboard::Numpad9) return k - sf::Keyboard::Numpad1 + 1;
    return 0;
}

// Widget ids, grouped per screen.
enum WidgetId {
    W_CLASS = 80, W_DIFF = 110, W_MODE, W_RELIC, W_CONTINUE, W_OPTIONS, W_RECORDS, W_QUIT,
    W_OPT_LANG = 200, W_OPT_MUSIC, W_OPT_SFX, W_OPT_SPEED, W_OPT_SHAKE, W_OPT_DISPLAY, W_OPT_TIPS, W_OPT_BACK,
    W_REC_BACK = 300, W_REC_PAGE,
    W_P_RESUME = 400, W_P_OPTIONS, W_P_MENU, W_P_EXIT,
    W_TAB = 500, W_MINUS = 510, W_PLUS = 520, W_CH_OK = 530, W_CH_RESET, W_CH_POTION, W_CH_STASH, W_EQUIP = 540, W_BAG = 550, W_PERKVIEW = 570,
    W_PERK = 600,
    W_NODE = 700,
    W_BUY = 800, W_SELL = 820, W_SHOP_LEAVE = 840,
    W_REST = 900, W_TRAIN, W_REST_LEAVE, W_MERC_HIRE = 905,
    W_ALTAR = 920, W_ALTAR_LEAVE = W_ALTAR + ALTAR_OFFERS,
    W_ALCHOICE = 930, W_ALCHOICE_BACK = 940,
    W_SMITH = 950, W_SMITH_BACK = 965, W_SMITH_OPEN, W_EVENT = 970, W_EVENT_CONTINUE = 974,
    W_OPEN = 1000, W_TREASURE_LEAVE,
    W_ACT = 1100, W_FOE = 1110, W_ITEM = 1120, W_ITEM_BACK = 1123,
    W_END = 1200,
};

// ---------- Game ----------
struct Game {
    sf::RenderWindow window;
    sf::View gameView;          // maps the game area onto the window, filling the whole screen
    sf::FloatRect viewRect{0.f, 0.f, WIN_W * 1.f, WIN_H * 1.f};   // everything visible, in game units
    sf::RenderTexture wallTex;  // repeating brick pattern used to fill the screen margins
    sf::RenderTexture bgTex;    // pre-rendered room floor, walls and decorations
    int lightTick = -1;
    bool lightWasBattle = false;
    sf::RenderTexture lightTex; // light map, multiplied over the scene
    sf::Clock frameClock;
    Audio audio;
    Settings settings;
    Profile profile;
    bool lightingOk = true;
    sf::Texture softDotTex, hardDotTex;

    State state = State::Menu;
    State pausedFrom = State::Exploring;
    State optionsFrom = State::Menu;

    // run
    Hero hero;
    int difficulty = 1, mode = 0, relic = 0;
    int curse = 0;                 // curse level of this run (Hard only)
    int recPage = 0;               // Records screen: 0 records, 1 bestiary, 2 area bosses, 3 hero builds
    int depth = 0;
    unsigned runSeed = 1;
    NodeType nodeType = NodeType::Fight;
    Theme theme = Theme::Moss;
    std::vector<int> path;              // node type of every depth visited
    std::vector<MapNode> options;       // choices for the next depth
    bool runActive = false;
    bool runUntouched = true;           // for the "Untouchable" achievement
    int runEliteKills = 0;
    int roomEntryKills = 0;

    // room
    std::vector<Mob> mobs;
    std::vector<Prop> props;
    std::vector<sf::Vector2f> torches;
    std::vector<Light> staticLights;
    bool hasTarget = false;
    sf::Vector2f target{};
    std::vector<Item> shopItems;
    bool shopBought[8] = {};
    int treasureGold = 0;
    Item treasureItem;
    bool treasureOpened = false;
    bool treasureMimic = false;

    // battle
    int battleMob = -1;
    int targetIdx = 0;
    std::vector<int> actQueue;          // foes still to act this round
    float actTimer = -1.f;
    int pendingEnemyImpact = -1;
    float battleIntro = 0.f;
    float endTimer = -1.f;
    BattleResult result = BattleResult::None;
    bool itemMenu = false;
    int battleXp = 0, battleGold = 0;
    BossBlessing battleBlessing = BossBlessing::None;
    AltarChoice altarChoice = AltarChoice::None;
    int collectorIndex = -1;
    std::array<Item, SLOT_COUNT> altarPrizes;
    std::vector<int> battleStartHp;     // enemy HP when the fight began, for the damage total
    bool battleHurt = false;
    float heroLunge = 0.f, heroFlash = 0.f;
    Pose heroPose = Pose::Idle;
    int heroSkillIndex = -1;
    bool heroPoseSkill = false;      // the pose belongs to a skill, not a basic attack
    float heroPoseT = 0.f, heroPoseDur = 1.f;
    float shownHeroHp = 0.f, ghostHeroHp = 0.f;
    float hitStop = 0.f;
    struct ClassCombat {
        bool crane = false, counterReady = false;
        int bones = 0, skeletonTurns = 0;
        int strikeRunes = 0, guardRunes = 0, mirrorPercent = 0;
    } classCombat;
    int turnCount = 0;                  // player turns completed in the current fight

    // character screen
    int charTab = 0;
    int pending[ATTR_COUNT] = {0, 0, 0, 0};
    bool charLevelUp = false;
    int perkTier = 0;                    // tier being chosen on the perk screen
    bool perkAwake = false;              // the perk screen shows the awakened choice for perkTier

    // effects and messages
    float time = 0.f;
    std::deque<std::string> log;
    std::string classUnlockNotice, curseUnlockNotice, blessingNotice, fundNotice;
    std::string endText;
    std::vector<Particle> particles, ambient;
    std::vector<FloatText> texts;
    std::vector<Projectile> projectiles;
    std::vector<Fx> fxs;
    std::vector<std::pair<float, Sfx>> pendingSfx;
    struct PendingCue { float delay; Sfx sfx; float volume; };
    std::vector<PendingCue> pendingCues;   // newer sounds, on the audio's own random numbers
    int throneAlarmKey = -1;               // so the throne alarm sounds once per arrival
    float crackleTimer = 0.f;              // campfire crackle
    std::array<float, 3> foeCallAt{{-99.f, -99.f, -99.f}};   // when each foe last made its own call
    void foeCall(int fi, bool warning);
    std::deque<Toast> toasts;
    int tutorialTarget = -1;
    State tutorialScene = State::Menu;
    const char* tutorialMessage = nullptr;
    float tutorialUntil = 0.f;
    void updateTutorial();
    void drawTutorial();
    float shake = 0.f, fade = 0.f, flashWhite = 0.f, endScreenTime = 0.f;
    float zoom = 0.f;                    // short camera punch-in for big moments

    // input / UI
    std::vector<Widget> widgets;
    int focusId = -1;
    bool keyboardNav = false;
    bool muted = false;
    float navHold = 0.f;
    int navDirX = 0, navDirY = 0;
    sf::Vector2i lastMouse{-1, -1};
    float navRepeat = 0.f;
    int lastPovX = 0, lastPovY = 0;
    sf::Vector2f joyDir{0.f, 0.f};

    sf::VertexArray particleBatch{sf::Quads};
    sf::VertexArray haloBatch{sf::Quads};

    Game();
    void createWindow(bool fs);
    void updateView();
    void setWindowIcon();
    void applySettings();

    // ----- small lookups -----
    const ThemeDef& themeDef() const { return THEMES[static_cast<int>(theme)]; }
    const EnemyStats& statsOf(const Enemy& e) const { return e.demonKing ? DEMON_KING_STATS : ENEMIES[static_cast<int>(e.kind)]; }
    const ClassStats& info() const { return CLASSES[static_cast<int>(hero.cls)]; }
    const char* resName() const { return info().usesMana ? "MP" : "SP"; }
    const Difficulty& diff() const { return DIFFICULTIES[difficulty]; }
    // true when this run's curse includes the given rule
    bool cursed(int rule) const { return !kingActive && difficulty == CURSE_DIFFICULTY && curse >= rule; }
    int levelAttributePoints(int newLevel) const {
        return curseDepthBalance && veteranCurseRun && storyCurseSetup() && curse >= 8 && newLevel >= 10 ? 3 : POINTS_PER_LEVEL;
    }
    int restHeal() const { return hero.maxHp * (cursed(CU_REST) ? 3 : 4) / 10; }
    int shopPrice(int i) const;
    int cursedPrice(int price) const { return cursed(CU_SHOP) ? (price * 6 + 4) / 5 : price; }
    bool hasPerk(int tier, int choice) const { return hero.perk[tier] == choice; }
    int awakePerk(AwakePerk k) const { return kingActive ? 0 : awakePerkCount(hero.awakened, static_cast<int>(hero.cls), hero.level, hero.aperk, k); }
    bool awakeActive() const { return hero.awakened && !kingActive; }
    bool awakePerkPending(int t) const { return awakeActive() && hero.level >= PERK_LEVELS[t] && hero.aperk[t] < 0; }
    std::string awakePerkText(int t, int c) const;   // "Name - what it does" for awakened perk option c of tier t
    int skillCost(int i) const {
        const int base = info().skills[i].cost;
        return awakePerk(AP_CHEAP) > 0 ? base * 7 / 10 : std::max(0, base - (hero.cls == ClassType::Tamer && hasPerk(1, 1) ? 4 : 0));
    }
    int skillCooldown(int i) const {
        const int cd = info().skills[i].cooldown;
        if (!awakeActive()) return cd;
        return std::max(1, cd - 1 - awakePerk(i == 0 ? AP_CD1 : AP_CD2));
    }
    bool skillCasting = false;          // true while useSkill runs (for the awakened skill perks)
    int castingSkill = -1;              // which skill useSkill is running
    bool basicCasting = false;          // true while basicAttack runs (awakened "Basic attacks" perk)
    bool openerReady = false;           // awakened "first hit" perk not used yet this battle
    float spd() const { return SPEED_MUL[settings.speed]; }
    bool curseDepthBalance = false;     // snapshotted for new Story runs
    bool veteranCurseRun = false;       // snapshotted opt-in; absent from old saves
    bool storyAwakenedTrial = false;    // V4 guardian moves, persisted per run
    bool veteranCursePick = false;      // pre-run toggle, default off
    bool storyCurseSetup() const { return !kingActive && mode == 0 && cursed(1); }
    bool veteranCurseAvailable() const {
        return storyCurseSetup() && curse >= 3 && playAwakened && menuClass >= 0 &&
            menuClass < CLASS_COUNT && (profile.awakened >> menuClass & 1u);
    }
    bool storyAwakenedTrialActive() const {
        return storyAwakenedTrial && veteranCurseRun && hero.awakened && storyCurseSetup();
    }
    bool storyLichHexReady(const Enemy& e) const {
        return storyAwakenedTrialActive() && e.kind == EnemyKind::Lich && e.awakened && (e.awakeBits & 1u) == 0;
    }
    bool legacyHeroRoute = false;
    int bossSpacing() const { return legacyHeroRoute ? LEGACY_BOSS_SPACING : BOSS_SPACING; }
    int dragonDepth() const { return bossSpacing() * 2; }
    int queenDepth() const { return bossSpacing() * 4; }
    int lateGuardianDepth() const { return bossSpacing() * 3; }
    int storyPoolDepth(int d) const { return std::clamp(d * LEGACY_BOSS_SPACING / bossSpacing(), 0, STORY_DEPTHS - 1); }
    bool endless() const { return mode == 1; }
    bool daily() const { return mode == MODE_DAILY; }
    int dailyDay = 0;                            // yyyymmdd of the Daily run being played
    int dailyOverride = 0;                       // tests set this instead of reading the clock
    int today() const;
    bool classPlayable(int cls) const;
    int monsterSkinNeed(EnemyKind k) const;                  // kills of that monster needed to open its skin (provisional rule)
    bool monsterSkinUnlocked(EnemyKind k) const { return profile.bestiary[static_cast<int>(k)] >= monsterSkinNeed(k); }
    unsigned monsterSkinMask() const;                        // skins to show now: switched on, unlocked and painted
    bool skinUnlocked(int cls, int skin) const;    // Gran Salon opens after a win with that hero (provisional rule)
    int activeSkinClass() const;                   // the class whose costume is loaded right now (-1: none)
    bool inBattle() const { return battleMob >= 0 && battleMob < static_cast<int>(mobs.size()); }
    std::vector<Enemy>& foes() { return mobs[battleMob].squad; }
    const std::vector<Enemy>& foes() const { return mobs[battleMob].squad; }
    int foeCount() const { return inBattle() ? static_cast<int>(foes().size()) : 0; }
    sf::Vector2f mouse() const { return window.mapPixelToCoords(sf::Mouse::getPosition(window), gameView); }

    void addLog(const std::string& s) {
        log.push_back(s);
        while (log.size() > 5) log.pop_front();
    }
    void contextTip(ContextTip tip, const char* message);
    void toast(const std::string& title, const std::string& text, sf::Color col, bool context = false) {
        toasts.push_back(Toast{title, text, col, 0.f, context});
    }
    bool roomClear() const {
        return std::none_of(mobs.begin(), mobs.end(), [](const Mob& m) { return m.alive(); });
    }
    int aliveMobs() const {
        return static_cast<int>(std::count_if(mobs.begin(), mobs.end(), [](const Mob& m) { return m.alive(); }));
    }

    // ----- effects (world.hpp) -----
    void burst(sf::Vector2f pos, int count, sf::Color col, float spMin, float spMax, float sizeMin, float sizeMax,
               float life, float gravity = 0.f, bool glow = false, float drag = 0.9f);
    void floatText(sf::Vector2f pos, const std::string& s, sf::Color col, unsigned size = 18, float delay = 0.f,
                   bool big = false);
    void fx(FxKind k, sf::Vector2f pos, sf::Color col, float dur = 0.35f, float delay = 0.f, float size = 1.f,
            float rot = 0.f);
    void playLater(Sfx s, float delay) { pendingSfx.emplace_back(delay, s); }
    void updateAmbience(float dt);
    void secretCue(int i);
    void cueLater(Sfx s, float delay, float volume = 80.f) { if (s != Sfx::Count) pendingCues.push_back({delay, s, volume}); }
    void setPose(Pose p, float dur, bool skill = false) { heroPose = p; heroPoseT = 0.f; heroPoseDur = dur; heroPoseSkill = skill; heroSkillIndex = -1; }
    void clearEffects();
    void addShake(float s) { if (settings.shake) shake = std::max(shake, s); }
    static sf::Color projColor(ProjKind k);

    // ----- hero stats (world.hpp) -----
    static void deriveStats(Hero& h);
    void recalcStats();
    bool heroRaging() const;
    int potionHeal() const { const int h = 25 + hero.maxHp / 5; return cursed(CU_POTION_HEAL) ? h * 3 / 4 : h; }
    void unlock(Ach a);
    void killAchievements(const Enemy& e);
    void checkGoldAchievement();
    void gainGold(int g);
    bool addItem(const Item& it, bool announce);

    // ----- rooms, map, exploration (world.hpp) -----
    void newRun(ClassType c);
    void beginNode(NodeType type, int themeIdx);
    void loadRoom(int savedEntryKills = -1);
    void buildBackground();
    Enemy makeEnemy(EnemyKind k, bool follower, int elite);
    void spawnMobs();
    bool allEnemiesAwakened(int atDepth) const;
    int awakenedEncounter(NodeType type, int atDepth) const;
    void kingAwakeningThreshold(Enemy& defender);
    void kingAwakeningAction(int fi, Intent intent, int damage);
    std::pair<Intent, int> kingAwakenedMove(int fi) const;
    int kingAbsorbAwakeningWard(int fi, int damage);
    int kingReduceSkillDamage(int damage);
    bool kingRoyalUpgrade(int ruler);
    bool kingCanAwakenDefender(int index) const;
    bool kingAwakenDefender(int index);
    bool kingDecreeAvailable() const;
    int kingStrongestInvader() const;
    void curseEnemy(Enemy& e);
    void openCursedAltar(bool used = false);
    void openMap();
    std::vector<MapNode> planOptionsAt(int next) const;
    void genOptions();
    void chooseNode(int i);
    Theme themeForDepth(int d) const;
    EnemyKind bossAtDepth(int d) const;
    void updateExploring(float dt);
    void updateMobs(float dt);
    void touchProp(Prop& p);
    void usePotionExploring();
    bool blocked(float x, float y) const;
    bool canOccupy(sf::Vector2f p, float r) const;
    void moveWithSlide(sf::Vector2f& pos, sf::Vector2f delta, float r) const;
    bool overlapsMob(sf::Vector2f p) const;
    void genShop();
    void shopBuy(int i);
    void shopSell(int i);
    void restChoice(bool train);
    Item* smithItem(int row);
    int smithPrice(const Item& item) const;
    void smithUpgrade(int row);
    int mysteryEvent = 0, mysteryFight = -1, fountainLoss = 0;
    bool shrineCurse = false;
    std::string mysteryResult;
    void chooseMystery(int option);
    void buildMysteryFight();
    Enemy makeGuardianAdd(EnemyKind boss);
    void guardianRound();
    void demonKingArrives();
    bool queenProtected(const Enemy& enemy) const;
    bool royalFury(const Enemy& enemy) const;
    int reduceQueenDamage(const Enemy& enemy, int damage) const;
    bool chooseBossIntent(int fi);
    int guardianPartner() const { return foeCount() > 1 && foes()[1].kind == EnemyKind::GoblinElder && foes()[0].kind != EnemyKind::GoblinElder ? 1 : 0; }
    void drawMystery();
    void drawBlacksmith();
    int altarTradeHp() const { return std::max(1, hero.maxHp * CRIMSON_TRADE_HP_PERCENT / 100); }
    std::array<AltarOffer, ALTAR_OFFERS> altarOffers{};
    int altarRarity(int bargain) const {
        for (const AltarOffer& o : altarOffers) if (o.bargain == bargain) return o.rarity;
        return 1;
    }
    bool altarOffered(int bargain) const {
        for (const AltarOffer& o : altarOffers) if (o.bargain == bargain) return true;
        return false;
    }
    void rollAltarOffers();
    int altarTradeGold() const { return (30 + depth * 5) * CRIMSON_GOLD_PERCENT_BY[altarR(altarRarity(CRIMSON_TRADE))] / 100; }
    int altarVotiveGold() const { return (60 + depth * 8) * VOTIVE_PRICE_PERCENT_BY[altarR(altarRarity(SILVER_VOTIVE))] / 100; }
    const char* altarBargainBlock(int choice) const;
    int altarOracleGold() const { return 15 + 2 * depth; }
    int altarDebtGold() const { return 50 + 5 * depth; }
    void finishAltarBargain();
    void openAltarPrize();
    void chooseAltarOption(int choice);
    void applyRelicStats(int id, int dir);
    void prepareTrialMob(int mobIdx);
    bool currentTrial(AltarTrial trial) const { return hero.altarTrial == trial && hero.trialMob == battleMob && battleMob >= 0; }
    bool battleItemsLocked() const { return currentTrial(AltarTrial::Satchel); }
    bool canTakeAltarBargain(int choice) const { return altarBargainBlock(choice) == nullptr; }
    void empowerTrialMob(Mob& mob);
    void settleAltarTrial();
    void claimAltarReward();
    void acceptAltarBargain(int choice);
    void settleBloodOath();
    void openTreasure();
    void finishRun(bool won);
    int runScore(bool won) const;

    // ----- character sheet and perks (world.hpp) -----
    void openCharacter(bool levelUp);
    int pendingTotal() const { return pending[0] + pending[1] + pending[2] + pending[3]; }
    void addPoint(int a, int d);
    void closeCharacter(bool apply);
    bool perkPending() const;
    void openPerkChoice();
    void choosePerk(int c);
    void equipFromBag(int i);
    void discardBag(int i);
    void respec();

    // ----- battle (battle.hpp) -----
    static constexpr int FIRST_SKILL_TURN = 3;
    int firstSkillTurn() const {
        return std::max(1, FIRST_SKILL_TURN + (currentTrial(AltarTrial::Hourglass) ? 1 : 0) - (awakePerk(AP_EARLY) > 0 ? 1 : 0));
    }
    bool skillsLocked() const { return turnCount < firstSkillTurn() - 1; }
    void startBattle(int mobIdx);
    bool busy() const { return battleIntro > 0.f || actTimer > 0.f || !actQueue.empty() || endTimer > 0.f; }
    sf::Vector2f foeBase(int i) const;
    sf::Vector2f foePos(int i) const;
    float foeScale(int i) const;
    sf::Vector2f heroStagePos() const;
    bool altForm(const Enemy& e) const;
    int firstAlive() const;
    void fixTarget();
    void cycleTarget(int d);
    int heroAttackPower() const;
    int heroSpellPower() const;
    float heroCritMultiplier(bool magic) const;
    int bombPower(bool primary) const;
    int heroDef() const;
    int heroMr() const;
    int effDef(const Enemy& e) const;
    int effMr(const Enemy& e) const;
    int enemyEvasion(const Enemy& e) const;
    float elemMul(const Enemy& e, Elem el) const;
    int heroHit(int fi, float mult, Elem el, float delay = 0.f, bool sound = true, bool magic = false, bool canCrit = true,
                int flat = 0, int defensePierce = 0);
    void hitFx(int fi, float strength, float delay, bool heavy);
    void shoot(ProjKind k, int fi, float delay = 0.f, float dur = 0.25f);
    void stunEnemy(int fi, bool frozen, float delay);
    void killCheck(int fi, float delay);
    void applyHeroDamage(int dmg);
    void loseBattle();
    bool allFoesDead() const;
    bool useSkill(int idx);
    void basicAttack();
    void useConsumable(int c);
    void battleAction(int choice);
    int fleeChance() const { return std::min(85, 40 + 2 * hero.attr[DEX]); }
    bool damageHero(int dmg, bool canDodge, int fromFoe, bool magic);
    int enemyRawDamage(const Enemy& e, float mult, bool magic) const;
    int enemyDamage(const Enemy& e, float mult, bool magic) const;
    float heavyMult(const Enemy& e) const;
    bool heavyMagic(const Enemy& e) const;
    const char* heavyName(const Enemy& e) const;
    void chooseIntent(int fi);
    std::string intentText(const Enemy& e, sf::Color& col, bool shortForm) const;
    void enemyBasicAttack(int fi, float mult = 1.f);
    void healEnemy(int fi, int amount, float delay = 0.3f);
    void enemyAct(int fi, bool projectileImpact = false);
    void foePictureFx(int fi);
    void foeTurn(int fi, bool projectileImpact = false);
    float launchEnemyProjectile(int fi);
    bool tickEnemyStatus(int fi);
    void endRound();
    void beginEnemyPhase();
    void skeletonStrike();
    void onFoeDeath(int fi, float delay);
    void winBattle();
    bool gainXp(int amount);
    void rollLoot(const Enemy& e);
    void finishBattle();
    void updateBattle(float dt);
    std::string foeName(const Enemy& e) const;

    // ----- input and screens (screens.hpp) -----
    void handleEvent(const sf::Event& ev);
    void onKey(sf::Keyboard::Key k);
    void onBack();
    void onNav(int dx, int dy);
    void onConfirm();
    void activate(int id);
    void adjust(int id, int d);
    void layoutWidgets();
    void addWidget(sf::FloatRect r, int id) { widgets.push_back(Widget{r, id}); }
    const Widget* widgetAt(sf::Vector2f p) const;
    bool focused(int id) const { return focusId == id; }
    void pause();
    void openOptions(State from);
    bool classUnlocked(int cls) const;
    void startFromMenu(int cls);
    bool frontMenu = true, demonMedals = false, medalsFromKing = false;
    int adventureMode = 0;
    // Heroes Mode menus (heroes_menu.hpp): hub -> mode -> difficulty -> hero, plus
    // Hero Awakening and Upgrade Heroes.
    enum HeroStep { HS_HUB, HS_MODE, HS_DIFF, HS_HERO, HS_AWAKEN, HS_UPGRADE, HS_BAR, HS_SKINS, HS_SECRET };
    int heroStep = HS_HUB, menuClass = 0, awakenClass = 0, upgradeClass = 0;
    int skinsTab = 0, skinsSel = 0, secretSel = 0;   // Skins screen: 0 heroes / 1 monsters, the selected card; Secret Heroes: the selected card
    bool playAwakened = false, upgradeAwake = false;
    int medalPage = 0;
    bool difficultyOpen(int d, int c) const;
    std::string difficultyHint(int d, int c) const;
    void heroesWidgets();
    void drawHeroesMenu();
    bool heroesActivate(int id);
    void heroesBack();
    void buyAwakening(int cls);
    void buyUpgrade(int cls, int attr, bool awake);
    void drawMedals();
    void drawKingGrid(bool travel);
    void openMedals(bool demons, bool fromKing = false);
    void awardKingMedal(int medal);
    int kingNewDifficulty = 1;
    bool kingNewEscalation = false;
    int kingScalingPercent() const;
    bool kingNav(int dx, int dy);
    int kingHistoryPage = 0;
    bool kingEditRoom(bool build);
    int kingPickRoom(int current, unsigned visited, const KingMemory& invader) const;
    KingMemory kingPreview(int index, int offset = 1) const;
    int kingVaultIndex = -1;
    bool kingLootReview = false, kingConfirmRemove = false, kingDiscardConfirm = false;
    void kingDropLoot();
    bool kingGearChange(int itemIndex);
    bool kingDisposeItem(int itemIndex, bool sell);
    bool kingRemoveDefender();
    void kingFillVault();
    void kingScheduleEvent();
    bool kingEventAllowed(int choice) const;
    bool kingChooseEvent(int choice);
    int kingCaveRoom() const;
    int kingRitualTarget() const;
    unsigned kingOpenRooms() const;
    std::array<int, 5> kingSynergies(int room) const;
    void kingApplySynergy(Enemy& defender, KingFamily family, int percent) const;
    void drawKingInventory();
    void drawKingEvent();
    void kingRemember(KingTrail& trail);
    void kingFinishTrail(bool defeated);
    KingCampaign king;
    bool kingActive = false, kingAI = false, kingSaveFailed = false, kingUnreadable = false;
    float kingTravel = 0.f;
    int kingSelected = 0, kingPreviousDifficulty = 1, kingSelectedRecruit = -1;
    void setupInvader();
    std::array<int, 3> kingBattleIds{};
    bool saveKing();
    bool loadKing();
    void openKing();
    void continueKing();
    void newKing();
    bool kingCommit(KingCampaign before);
    bool kingRecruit(int recruit);
    int kingBookCategory = 0, kingBookFamily = 0, kingBookSort = 0, kingBookPage = 0;
    struct KingBookEntry { int id, family, price, evolve; };
    static constexpr int KING_BOOK_PAGE = 6;
    std::array<KingBookEntry, ENEMY_KINDS + ORIGINAL_CLASS_COUNT> kingBookEntries{};
    int kingBookCount = 0;
    int kingBookPages() const { return std::max(1, (kingBookCount + KING_BOOK_PAGE - 1) / KING_BOOK_PAGE); }
    bool kingBookSeen(int id) const;
    const char* kingBookName(int id) const;
    void refreshKingBestiary();
    void drawKingBestiary();
    bool kingDailySlot = false;
    int kingDailyChoiceIndex = -1;
    bool backupKingDaily();
    void openKingDaily();
    void startKingDaily(int option);
    int kingDailyRecruit(int option) const;
    int kingDailyScore() const;
    int kingGoal() const { return king.dailyDay ? KING_DAILY_LENGTH : KING_GOAL; }
    int kingGroups(int serial) const { return king.dailyDay ? 1 : kingGroupsFor(serial, KING_GOAL); }
    bool kingChampion(int invader) const { return king.finalAssault && king.group == 0 && invader == 2; }
    void kingResetGroup();
    void nextKingGroup();
    int kingStartPotions(int invader) const;
    void kingRecord(int entry, int column);
    int kingRoomCount(int room) const;
    bool kingRoomShows(const KingDefender& unit) const;
    void kingHealDefender(KingDefender& unit);
    int kingRoomCapacity(int room) const;
    void drawKingEditPreview(unsigned mask, float y);
    bool kingCanAssign(int room, const KingDefender& unit) const;
    void kingActivate(int id);
    void kingWidgets();
    void drawKing();
    void startInvasion();
    void advanceKing();
    void enterKingRoom();
    void finishKingBattle();
    void finishInvasion(bool won);
    void updateKing(float dt);
    void tickKing();
    void skipKing(bool whole);
    struct PartyFighter {
        Hero hero;
        ClassCombat combat;
        int damageSource = 0; // Defender slot plus one, or zero if unset.
    };
    std::array<PartyFighter, 3> partyFighters{};

    // ----- Mercenaries (Heroes Mode, see mercenary.hpp) -----
    Merc mercs[MERC_MAX];
    int mercHiredDepth = -1;       // the campfire depth where the last mercenary was hired (one offer per fire)
    float mercFlash[MERC_MAX] = {};
    bool mercGuard[MERC_MAX] = {};     // braced against the coming blow (this round only)
    bool potionPick = false;           // item menu: choosing who drinks the potion
    int potionTarget = -1;             // -1 the hero, 0.. a mercenary (set while the potion is used)
    bool petCommand = false;           // Tamer's Pack Command applies to the companions' next action
    int tamerHitSerial = 0;            // deterministic tame checks; never consumes the game RNG
    float mercWait[MERC_MAX] = {}, mercLunge[MERC_MAX] = {};   // attack animation: wait, then a lunge (or a shot)
    int barMerc = 0, barTalk = -1; // bar screen: the hero shown, the talk being read
    int barPlace = 0;              // bar screen: 0 the room, 1 talking to the bartender, 2 a mercenary or the stash
    int barChat = 0;               // chats had this visit (rotates the bartender's lines)
    int barPoseKind = 0;           // bartender pose: 0 idle, 1 wave, 2 pour (polish comes by itself)
    float barPoseUntil = 0.f;      // when the wave or pour ends
    std::string barSay;            // what the bartender just said
    std::string barBellMsg;        // the door-bell note shown on the bar room (not saved)
    float barBellUntil = 0.f;
    bool barStash = false;         // bar screen shows the stash instead of the mercenaries
    int stashSel = 0;              // stash slot selected in the bar
    int stashThrowArm = -1;        // slot that is asked to be thrown away (press twice)
    int stashPick = -1;            // stash slot that goes into the bag of the next run
    bool stashSend = false;        // character screen: clicking a bag item sends it to the bar
    int stashSlots() const;
    int stashCount() const;
    bool stashSendItem(int bagIndex);
    void takeStashPick();
    struct MercStats { int maxHp, atk, mag, def, mr; };
    bool mercEnabled() const;
    int mercCount() const;
    int mercsAlive() const;
    int mercOffer() const;
    int mercPrice() const;
    bool hireMerc();
    MercStats mercStats(const Merc& m) const;
    std::string companionName(int idx) const;
    int mercPickAlive();
    bool mercValid(int idx) const { return idx >= 0 && idx < MERC_MAX && mercs[idx].occupied() && !mercs[idx].down && mercs[idx].hp > 0; }
    int pickFoeAim(int fi) const;
    void aimFoes();
    std::string aimLabel(const Enemy& e) const;
    bool mercHurt() const;
    int mostHurtMerc() const;
    int mercPotionHeal(int idx) const;
    bool tameableEnemy(const Enemy& foe) const;
    bool tameEnemy(int foe, bool activeSkill);
    void checkTamerUnlock();
    bool potionTargetOk(int t) const;
    void mercsAct();
    bool damageMerc(int idx, int dmg, bool magic);
    void mercsRest();
    void mercsWin();
    void resetMercs();
    void drawMercStrip();
    void drawMercsOnStage();
    void drawTavern();
    void barWidgets();
    void drawBarRoom();
    void drawBarKeep();
    void drawBackRoom();
    void drawBarActivity();
    bool barTrain();                       // the training dummy: +1 affinity, once per visit
    bool barArmor();                       // the armorer: one more gear level for barMerc
    bool barUpgradeTavern();               // spend fund gold on the next tavern level
    int barDice(int bet, int mine, int theirs);   // settle a game (bet 0-2 = 50/100/200 fund gold, 3 = 1 blessing point); returns -1 lose, 0 tie, 1 win
    int barRollDice(int bet);              // roll two dice each and settle
    int barAct = 0;                        // activity screen: 0 dummy, 1 dice, 2 armorer
    bool barTrained = false;               // trained this visit
    unsigned barGifted = 0;                // heroes given a gift this visit (bit per hero)
    int lastHitKind = -1;                  // the kind of foe that last hurt the hero (the bar remembers who beat you)
    std::string lastRunComment() const;
    bool barGift();
    int diceLeft = 3; bool diceBlessUsed = false;   // games left this visit, the one blessing bet used
    int diceMine[2] = {1, 1}, diceTheirs[2] = {1, 1}, diceOutcome = 2;   // last roll (2 = none yet)
    void drawTrophies();
    void drawBarIcon(int idx, float x, float y, float size);
    void drawBarAmbience();
    bool barActivate(int id);
    std::string mercTalkText(int cls, int idx) const;
    std::array<int, 6> partyOrder{};
    std::array<int, 3> partyTargets{};
    int partyOrderSize = 0, partyCursor = 0, partyRound = 0, partyAction = 0;
    int partyActor = 0, partyCommandTarget = -1;
    float partyDelay = 0;
    bool partyReady = false, partyScene = false, partyEntering = false;
    std::vector<int> partyCheckpoint;
    bool kingInParty() const { return kingActive && king.grouped; }
    sf::Vector2f heroEffectOrigin() const;
    sf::Vector2f partyPosition(int slot) const;
    void resetKingParty();
    void loadKingParty();
    void enterPartyRoom();
    void tickPartyBattle(float dt);
    void finishPartyRoom();
    void nextPartyRoom();
    void checkPartyRetreats();
    void preparePartyRound();
    int partyHeroTarget(int member) const;
    int partyDefenderTarget() const;
    void playPartyTurn(int move = -1);
    void settlePartyHero(int member, int result, int killer = -1);
    void writeParty(std::ostream& out) const;
    void restorePartyBattle();
    void drawPartyFighters();
    void tickHeroStatus();
    void advanceKingRuler();
    bool kingFinalNext() const;
    bool kingUpgradeRoom();
    int kingRoomUpgradeRefund(int room) const;
    void kingSettleDefeatGear();
    bool kingSellConfirm = false;
    float kingStepDebt = 0.f;
    std::mt19937 kingRng{1u};
    int kingDefenderMax(const KingDefender& unit) const;
    int kingReward() const;
    bool kingWaiting() const;
    bool kingReleased = false;
    bool kingChoosingHeal = false, kingConfirmEvolution = false, kingReplacing = false;
    bool kingReplaceFromStart = false;   // the replace-campaign screens were opened from the Continue / New campaign choice
    // Campaign save slots: which one is open, a short summary of each for the lobby, and the slot whose
    // Delete was pressed once (a second press deletes it).
    struct KingSlotInfo { bool used = false, readable = false, lost = false, completed = false, invading = false;
                          int wins = 0, serial = 0, difficulty = 1, rule = 0; };
    std::array<KingSlotInfo, KING_SAVE_SLOTS> kingSlots{};
    int kingSlot = 0, kingDeleteArm = -1, kingNewSlot = 0;
    bool kingNewInherit = false;   // a Roguelite that fell passes its Vault on to the new campaign
    const char* kingFileName() const { return kingDailySlot ? KING_DAILY_FILE : KING_SLOT_FILES[kingSlot]; }
    void readKingSlots();
    int kingFreeSlot() const;
    void openKingSlot(int slot);
    void startKingInSlot(int slot, bool inheritFromLoaded);
    int kingManagedUnit = 0, kingKiller = -1;
    KingRule kingNewRule = KingRule::Roguelike;
    std::pair<Intent, int> kingSpecial(int fi) const;
    void kingCommand(bool special, int target = -1);
    void stepKingParty(bool defeated);
    int kingThreat() const;
    int kingParty() const;
    int kingLevelFor(int threat) const;
    ClassType kingClass(int serial, int invader) const;
    int kingMaxHp() const;
    int kingPathRank(int path) const;
    int kingChaosBonus(int room) const;
    bool kingRevive(int foe);
    bool awakeUsed(int foe) const;
    bool awakeRisen(int foe) const;
    void awakeMark(int foe, bool risen);
    bool kingBoneRise(int foe);
    void kingReflect(int foe, int dealt);
    void kingWarCry(int foe);
    void kingEndRoundAwakening();
    int kingPerkStrength(int path) const;
    int kingPendingPerk() const;
    bool kingEvolve(int index);
    void returnToMenu();
    void pollJoystick(float dt);

    // drawing
    void draw();
    void drawScene(State s);
    void drawParticles(const std::vector<Particle>& ps, bool glowPass);
    void drawTexts();
    void drawFx();
    void drawProjectiles();
    bool drawProjectileArt(const Projectile& p, sf::Vector2f pos, sf::Vector2f d);
    void drawShadow(sf::Vector2f c, float rx, float ry, float a = 0.35f);
    float torchFlicker(int i) const;
    void drawFlame(sf::Vector2f p, float f, float scale = 1.f);
    void renderLights(bool battle);
    void rebuildLightMap(bool battle);
    sf::View shakenView() const;
    void drawWallMargins(float brightness);
    void drawDoor();
    void drawWorld();
    void drawExploration();
    void drawStatusIcon(float& x, float y, const std::string& label, int turns, sf::Color col);
    void drawBattleStage();
    void drawFoePlate(const Enemy& e);
    void drawHeroStats(float y0);
    void drawLog(float y0);
    void drawHUD();
    void drawBattleButtons(float y0);
    void drawBackdrop();
    void drawTitle(const std::string& s, float y, unsigned size, sf::Color col);
    void drawMenu();
    void drawOptions();
    void drawRecords();
    void drawBestiary();
    void drawBuildTips();
    void drawAwakeBuilds();
    void drawCharacter();
    void drawItemCard(const Item& it, sf::FloatRect r, bool focus, const Item* compare);
    void drawItemTooltip(const Item& it, float x, float y, const Item* compare);
    void drawPerkChoice();
    void drawMap();
    void drawShop();
    void drawRest();
    void drawAltarMenu();
    void drawAltarChoice();
    void mirrorAct(int fi);
    void drawTreasure();
    void drawPause();
    void drawEnd();
    void drawToasts(float dt);
    void drawOverlays();
    void dimScreen(sf::Uint8 a);
    void drawNodeIcon(NodeType t, sf::Vector2f c, float s, bool lit);

    // ----- saving (persist.hpp) -----
    void loadSettings();
    void saveSettings() const;
    void loadProfile();
    void saveProfile() const;
    bool hasSave() const;
    void saveRun();
    bool loadRun();
    void restoreRoom(const std::vector<int>& r);
    void deleteSave() const;
    std::string saveFolder() const;

    // ----- main loop -----
    void update(float dt);
    void updateEffects(float dt, bool animateAmbient = true);
    void updateAmbient(float dt);
    enum class Pacing { Probe, VSync, Limited };
    Pacing pacing = Pacing::Probe;
    int pacingFrames = 0;
    float pacingTime = 0.f;
    void run() {
        while (window.isOpen()) {
            sf::Event ev;
            while (window.pollEvent(ev)) handleEvent(ev);
            const float raw = frameClock.restart().asSeconds();
            if (pacing == Pacing::Probe && window.hasFocus() && ++pacingFrames > 10) {
                // if VSync is ignored the game would run at hundreds of FPS and waste CPU
                pacingTime += raw;
                if (pacingFrames >= 70) {
                    const bool vsyncWorks = pacingTime / 60.f > 1.f / 85.f;
                    if (!vsyncWorks) {
                        window.setVerticalSyncEnabled(false);
                        window.setFramerateLimit(window.hasFocus() ? 60 : 30);
                    }
                    pacing = vsyncWorks ? Pacing::VSync : Pacing::Limited;
                }
            }
            const float dt = std::min(raw, 0.05f);
            pollJoystick(dt);
            update(dt);
            layoutWidgets();
            draw();
        }
    }
};
