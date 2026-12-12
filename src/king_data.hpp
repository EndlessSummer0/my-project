#pragma once

enum class KingRoom { Combat, Trap, Regeneration, Throne, Curse, Treasure };
enum class KingRule { Roguelike, Roguelite, Persistent };
constexpr const char* KING_RULES[] = {"Roguelike", "Roguelite", "Persistent"};
constexpr const char* KING_THREATS[] = {"Unknown", "Local threat", "Feared", "National threat", "World calamity"};
constexpr int KING_THRESHOLDS[] = {0, 2, 5, 9, 14};
constexpr const char* KING_PATHS[] = {"War", "Darkness", "Dominion", "Death", "Blood", "Chaos"};
constexpr const char* KING_PERKS[6][3] = {
    {"+2 King ATK and Heavy Strike", "+3 King ATK", "+4 King ATK"},
    {"+8 King HP and Hellfire", "+2 magic damage and tougher curses", "+3 magic damage and tougher curses"},
    {"+8% HP for throne defenders", "+10% HP for throne defenders", "+12% HP for throne defenders"},
    {"20% chance to revive a defender at 30% HP", "30% chance to revive a defender at 30% HP", "40% chance to revive a defender at 30% HP"},
    {"Heal 8% of direct damage dealt", "Heal 12% of direct damage dealt", "Heal 16% of direct damage dealt"},
    {"One room: +10% max HP", "One room: +15% max HP", "Two rooms: +15% max HP each"},
};
enum class KingPhase { Planning, Invasion, Results };
constexpr int KING_ROOMS = 12, KING_LEGACY_ROOMS = 5, KING_THRONE = 4, KING_ROSTER_LIMIT = 14, KING_START_DP = 150;
constexpr int KING_DAILY_LENGTH = 10;
constexpr const char* KING_DAILY_FILE = "demonking-daily.txt";
// How fast invaders level up: levels gained per 100 defenses won, for Easy, Normal and Hard.
// Tuned with an automated bench of whole campaigns so a sensible build wins about 60% on Normal
// (Easy ~90%, Hard ~45%). It was 25 on every difficulty, which let any sensible build win every campaign.
constexpr int KING_LEVEL_GROWTH[3] = {35, 38, 45};
// Extra levels for the Hero Champion who leads the Final Assault.
constexpr int KING_CHAMPION_LEVELS = 3;
constexpr const char* KING_FILE = "demonking.txt";
// Campaign save slots. Slot 1 keeps the old file name, so a campaign from an older version shows up there.
constexpr int KING_SAVE_SLOTS = 3;
constexpr const char* KING_SLOT_FILES[KING_SAVE_SLOTS] = {KING_FILE, "demonking-2.txt", "demonking-3.txt"};
inline bool isKingSaveFile(std::string_view name) {
    for (const char* f : KING_SLOT_FILES) if (name == f) return true;
    return name == "demonking-daily.txt";
}
constexpr const char* KING_ROOM_NAMES[] = {"Combat", "Trap", "Regeneration", "Throne", "Curse room", "Treasure room"};
enum class KingFamily { Beast, Undead, Brute, Arcane, Fiend };
constexpr const char* KING_FAMILIES[] = {"Beasts", "Undead", "Brutes", "Arcane", "Fiends"};
constexpr const char* KING_FAMILY_STATS[] = {"Evasion", "HP", "Defense", "Magic damage", "Attack"};
// Infinite growth: Infinite Escalation adds this % to every invader's HP and attack for each invasion won;
// a normal campaign keeps growing by the smaller one for each invasion won after the 30th.
constexpr int KING_ESCALATION_PCT = 3, KING_ENDLESS_PCT = 2, KING_SCALING_CAP = 1000;
constexpr int KING_STOCK_LIMIT = 64, KING_GOAL = 30, KING_TURN_LIMIT = 100;
constexpr float KING_STEP = 1.f / 60.f;
constexpr int KING_VAULT_LIMIT = 12, KING_LOOT_LIMIT = 3, KING_HISTORY_PAGE = 5;
constexpr int KING_SALE_DP[] = {5, 15, 40, 100};
enum class KingEvent { Merchant, Deserters, Plague, Festival, Spy, CaveIn, Ritual, TreasureMap, Count };
struct KingEventDef { const char* title; const char* description; const char* accept; int cost; };
constexpr KingEventDef KING_EVENTS[] = {
    {"Wandering merchant", "A merchant offers one piece of gear.", "Buy the offered item for 25 DP", 25},
    {"Deserters", "A lost Skeleton asks to join your dungeon.", "Recruit a Skeleton for free", 0},
    {"Plague", "A fever will cap defenders at 80% HP for the next invasion.", "Pay 18 DP to prevent the plague", 18},
    {"Village festival", "You can exploit a festival to thin the next party.", "One fewer hero (minimum one); win bonus -20 DP", 0},
    {"Spy caught", "A spy offers the plans for the next three invasions.", "Reveal three invasion previews", 0},
    {"Cave-in", "Rubble threatens to block a side room for one invasion.", "Pay 15 DP to clear the rubble", 15},
    {"Dark ritual", "Raise the King's power at a defender's expense.", "Gain 20 King XP; one defender recovers", 0},
    {"Treasure map", "A leaked map will lure a Greedy hero.", "Lure a Greedy hero next invasion; +35 DP if defeated", 0},
};
enum class KingWeight { Light, Medium, Heavy };
constexpr KingWeight KING_WEIGHTS[] = {
    KingWeight::Light, KingWeight::Light, KingWeight::Light,
    KingWeight::Medium, KingWeight::Medium, KingWeight::Medium,
    KingWeight::Heavy, KingWeight::Heavy, KingWeight::Medium,
    KingWeight::Heavy, KingWeight::Heavy
};
struct KingRecruit { EnemyKind kind; int price; KingFamily family; };
constexpr KingRecruit KING_RECRUITS[] = {
    {EnemyKind::Slime, 10, KingFamily::Arcane}, {EnemyKind::Bat, 18, KingFamily::Beast}, {EnemyKind::Skeleton, 25, KingFamily::Undead},
    {EnemyKind::Lizard, 35, KingFamily::Beast}, {EnemyKind::Shaman, 42, KingFamily::Arcane}, {EnemyKind::Wraith, 55, KingFamily::Undead},
    {EnemyKind::Ogre, 75, KingFamily::Brute}, {EnemyKind::Golem, 110, KingFamily::Brute}, {EnemyKind::Mimic, 95, KingFamily::Fiend},
    {EnemyKind::Demon, 225, KingFamily::Fiend}, {EnemyKind::Dragon, 525, KingFamily::Fiend},
};
const EnemyStats DEMON_KING_STATS = {
    "Demon Queen", 145, 23, 5, 6, 0, 0, 0, true, true, false,
    "Dark Hellfire, Curse, Soul Drain", {132, 195, 255}, bit(E_HOLY), bit(E_DARK), 0
};
inline EnemyKind kingEvolution(EnemyKind kind) {
    switch (kind) {
        case EnemyKind::Slime: return EnemyKind::SlimeKing;
        case EnemyKind::Bat: return EnemyKind::VampireLord;
        case EnemyKind::Skeleton: return EnemyKind::BoneLord;
        case EnemyKind::Lizard: return EnemyKind::Matriarch;
        case EnemyKind::Wraith: return EnemyKind::Lich;
        case EnemyKind::Ogre: return EnemyKind::OgreChief;
        case EnemyKind::Golem: return EnemyKind::ForgeTitan;
        case EnemyKind::Demon: return EnemyKind::PitLord;
        default: return kind;
    }
}
struct KingDefender {
    int id = 0, recruit = 0, room = -1, hp = 0, recovery = 0;
    int xp = 0;
    bool evolved = false;
    Item gear;
    int kills = 0;
    bool awakened = false;
    int level() const { return 1 + std::min(4, xp / 12); }
};
struct KingSlot {
    KingRoom type = KingRoom::Combat;
    bool upgraded = false;
    int level = 1;
};
struct KingInvader {
    int hp = -1, mp = 0, poison = 0, poisonDmg = 0, burn = 0, burnDmg = 0, weak = 0, sunder = 0;
    int smoke = 0, barrier = 0, barrierTurns = 0, curseMask = 0, trapDamage = 0, potions = 0;
};
enum KingPersonality { KP_BRAVE, KP_GREEDY, KP_CAUTIOUS, KP_HUNTER, KP_ZEALOT };
constexpr const char* KING_PERSONALITIES[] = {"Brave", "Greedy", "Cautious", "Hunter", "Zealot"};
constexpr int KING_X[] = {0,1,2,3,4,0,1,2,3,4,1,2};
constexpr int KING_Y[] = {1,1,1,1,1,0,0,0,0,0,2,2};
struct KingMemory {
    int id = 0, cls = 0, level = 1, personality = 0, name = 0, room = 0, type = 0;
};
struct KingTrail {
    KingMemory hero;
    int result = 0, worst = 0, damage = 0;
    unsigned visited = 0;
    std::array<int, KING_ROOMS> path{};
    int length = 0;
};
struct KingHistory {
    int serial = 0, earned = 0, count = 0, worst = 0, damage = -1;
    std::array<KingTrail, 3> heroes{};
};
// Hero groups per invasion: 2 from invasion 6, 3 from 12, 4 from 20, 5 from 28, 6 in the last one (30).
constexpr int KING_MAX_GROUPS = 6;
constexpr int KING_REGEN_HEAL = 40, KING_POTION_HEAL = 20;   // % of the hero's max HP
constexpr int KING_GROUP_REST = 50;   // % HP the defenders get back between hero groups
// One invasion sends at most 6 hero groups of up to 3 heroes: the most heroes one room can defeat.
constexpr int KING_MAX_ROOM_KILLS = 6 * 3;
inline int kingGroupsFor(int serial, int goal) {
    if (serial >= goal) return 6;
    return serial >= 28 ? 5 : serial >= 20 ? 4 : serial >= 12 ? 3 : serial >= 6 ? 2 : 1;
}
constexpr int KING_AWAKEN_DEFENDER_COST = 75;   // Slime King, Lich, Forge Titan, Bone Lord
constexpr int KING_ROYAL_COST[] = {4, 8};
enum KingRoyal { KR_KING, KR_QUEEN, KR_COUNT };
constexpr bool kingAwakenable(EnemyKind kind) {
    return kind == EnemyKind::SlimeKing || kind == EnemyKind::Lich || kind == EnemyKind::ForgeTitan ||
           kind == EnemyKind::BoneLord || kind == EnemyKind::Matriarch || kind == EnemyKind::VampireLord ||
           kind == EnemyKind::OgreChief || kind == EnemyKind::PitLord;
}
// Dungeon Points to awaken an evolved defender (kind = its evolved form).
constexpr int kingAwakenCost(EnemyKind kind) {
    switch (kind) {
        case EnemyKind::Matriarch: case EnemyKind::VampireLord: return 90;
        case EnemyKind::OgreChief: return 110;
        case EnemyKind::PitLord: return 150;
        default: return KING_AWAKEN_DEFENDER_COST;
    }
}

struct KingCampaign {
    bool escalation = false;   // Infinite Escalation (Hard rules, invaders grow with every invasion won)
    int cursedPoints = 0;
    std::array<int, KR_COUNT> royal{};
    unsigned awakeningUsed = 0;
    std::array<int, 3> awakeningWards{};
    int royalMarked = -1, awakeningWeak = -1;
    bool oathMarked = false;
    bool decreeArmed = false, decreeUsed = false;
    int shortRestriction = 0, longRestriction = 0;
    bool defense28() const { return shortRestriction > 0 && difficulty == 2 && !dailyDay; }
    int potionLimit() const { return defense28() ? 5 : 3; }
    KingPhase phase = KingPhase::Planning;
    int dp = KING_START_DP, wins = 0, nextId = 1, serial = 0;
    bool lost = false;
    int difficulty = 1;
    bool command = true;
    KingRule rule = KingRule::Roguelike;
    int xp = 0, threatPenalty = 0, waveThreat = -1, waveLevel = 1, curseMask = 0, trapDamage = 0;
    int potions = 0, treasureBonus = 0, lostDP = 0;
    bool grouped = false;
    std::array<KingInvader, 3> invaders{};
    int dailyDay = 0;
    bool dailyOfficial = false;
    unsigned reviveAttempts = 0;
    int perks[3] = {-1, -1, -1};
    int level() const { return 1 + std::min(9, xp / 20); }
    int party = 1, invader = 0, room = 0, kingHp = DEMON_KING_STATS.hp, earned = 0;
    // -1 means the next invader has not yet entered. Other values are post-room checkpoints.
    int hp = -1, mp = 0, poison = 0, poisonDmg = 0, burn = 0, burnDmg = 0, weak = 0, sunder = 0;
    int smoke = 0, barrier = 0, barrierTurns = 0;
    unsigned regenUsed = 0, entered = 0;
    int kills[KING_ROOMS] = {};
    std::array<KingSlot, KING_ROOMS> slots{};
    std::vector<KingDefender> roster;
    unsigned built = 31;
    bool branching = false;
    int previous = -1, fled = 0, bounty = 0, nextMemory = 1;
    std::array<KingTrail, 3> trails{};
    std::vector<KingMemory> memory;
    std::vector<KingHistory> history;
    std::vector<Item> vault, loot;
    int seed = 0, pendingEvent = -1, closedRoom = -1, scoutUntil = 0, lootTaken = 0;
    bool plague = false, festival = false, treasureMap = false;
    Item eventItem;
    int speed = 1, previousEvent = -1, rulerStage = 0, curseExtra = 0;
    int totalKilled = 0, totalFled = 0, totalItems = 0, totalDP = 0;
    int tamerDefenderLosses = -1; // -1 for legacy or Daily saves with no trustworthy history
    std::array<int, KING_ROOMS> roomDamage{};
    int retiredBestId = 0, retiredBestKills = 0;
    EnemyKind retiredBestKind = EnemyKind::Slime;
    bool finalAssault = false, completed = false, showVictory = false;
    int group = 0;   // which hero group of this invasion is inside (0-based)
    std::vector<Item> recovered;
    KingCampaign() { slots[KING_THRONE].type = KingRoom::Throne; }
};
constexpr AchDef KING_MEDALS[] = {   // only append: the profile saves one bit per medal
    {"First Defense", "Win your first invasion"},
    {"Dungeon Warden", "Win five defenses in one campaign"},
    {"First Evolution", "Evolve a defender"},
    {"Royal Training", "Reach Demon King level 6"},
    {"World Threat", "Reach World calamity Threat"},
    {"Dungeon Builder", "Build a branching room"},
    {"Bounty Hunter", "Defeat a returning invader"},
    {"Still Standing", "Survive defeat in Persistent mode"},
    {"Crown Defender", "Win the Final Assault"},
    {"Gentle Reign", "Win the 30-invasion campaign on Easy"},
    {"Iron Throne", "Win the 30-invasion campaign on Normal"},
    {"Dread Sovereign", "Win the 30-invasion campaign on Hard"},
    {"Ten Defenses", "Win 10 defenses in one campaign"},
    {"Twenty Defenses", "Win 20 defenses in one campaign"},
    {"Lord of Monsters", "Reach Demon King level 10"},
    {"Hero Bane", "Defeat 50 heroes in one campaign"},
    {"Dragon's Hoard", "Keep 10 items in the Vault"},
    {"Master Builder", "Build all 12 rooms"},
    {"Army of Darkness", "Have 12 defenders at once"},
    {"Seasoned Defender", "Raise a defender to level 5"},
    {"Three Evolutions", "Have 3 evolved defenders at once"},
    {"Dark Mastery", "Choose a level 9 Demon King perk"},
    {"Daily Ruler", "Complete a Daily Demon King"},
    {"Overflowing Coffers", "Hold 1,000 Dungeon Points"},
};
enum KingWidget {
    W_KING_ROOM = 2200, W_KING_UNIT = 2010, W_KING_RECRUIT_ITEM = 2030,
    W_KING_TRAP = 2051, W_KING_SHOP, W_KING_START, W_KING_BACK,
    W_KING_HEAL, W_KING_SPEED, W_KING_NEXT, W_KING_NEW, W_KING_BUY,
    W_KING_SET_ROOM = 2070,
    W_KING_CONTROL = 2075, W_KING_ATTACK, W_KING_SPECIAL, W_KING_TARGET = 2080,
    W_KING_MANAGE = 2090, W_KING_EVOLVE, W_KING_PERKS,
    W_KING_PERK = 2100, W_KING_RULE = 2110, W_KING_CONFIRM = 2113, W_KING_CANCEL, W_KING_DIFFICULTY = 2140, W_KING_MEDALS = 2150, W_KING_EXIT, W_KING_BUILD, W_KING_REMOVE, W_KING_ROOM_EDIT, W_KING_HISTORY, W_KING_HISTORY_PREV, W_KING_HISTORY_NEXT, W_KING_OPTIONS,
    W_KING_VAULT = 2170, W_KING_GEAR, W_KING_UNEQUIP, W_KING_SELL_ITEM, W_KING_DISCARD,
    W_KING_REMOVE_UNIT, W_KING_LOOT, W_KING_SCOUT,
    W_KING_VAULT_ITEM = 2240, W_KING_EVENT_CHOICE = 2260, W_KING_SKIP = 2270, W_KING_UPGRADE, W_KING_HELP, W_KING_BOOK, W_KING_BOOK_CATEGORY, W_KING_BOOK_FAMILY,
    W_KING_BOOK_SORT, W_KING_BOOK_PREV, W_KING_BOOK_NEXT, W_KING_DAILY, W_KING_DAILY_RESUME, W_KING_DAILY_RECRUIT, W_KING_DAILY_BEGIN = 2300, W_KING_DAILY_BACKUP,
    W_KING_AWAKEN_ROYAL = 2320, W_KING_AWAKEN_UNIT = 2322, W_KING_DECREE,
    W_KING_CONTINUE = 2330, W_KING_NEW_CAMPAIGN, W_KING_SLOT = 2332, W_KING_SLOT_DELETE = 2335
};

static_assert(W_KING_RULE + 3 <= W_KING_CONFIRM && W_KING_SET_ROOM + 5 <= W_KING_CONTROL);
