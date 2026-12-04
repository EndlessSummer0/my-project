#pragma once

enum class KingRoom { Combat, Trap, Regeneration, Throne, Curse, Treasure };
enum class KingRule { Roguelike, Roguelite, Persistent };
constexpr const char* KING_RULES[] = {"Roguelike", "Roguelite", "Persistent"};
constexpr const char* KING_THREATS[] = {"Unknown", "Local threat", "Feared", "National threat", "World calamity"};
constexpr int KING_THRESHOLDS[] = {0, 2, 5, 9, 14};
constexpr const char* KING_PATHS[] = {"War", "Darkness", "Dominion"};
constexpr const char* KING_PERKS[3][3] = {
    {"+2 King ATK and Heavy Strike", "+3 King ATK", "+4 King ATK"},
    {"+8 King HP and Hellfire", "+2 magic damage and tougher curses", "+3 magic damage and tougher curses"},
    {"+8% HP for throne defenders", "+10% HP for throne defenders", "+12% HP for throne defenders"},
};
enum class KingPhase { Planning, Invasion, Results };
constexpr int KING_ROOMS = 5, KING_ROSTER_LIMIT = 14, KING_START_DP = 150;
constexpr const char* KING_FILE = "demonking.txt";
constexpr const char* KING_ROOM_NAMES[] = {"Combat", "Trap", "Regeneration", "Throne", "Curse room", "Treasure room"};
struct KingRecruit { EnemyKind kind; int price; };
constexpr KingRecruit KING_RECRUITS[] = {
    {EnemyKind::Slime, 10}, {EnemyKind::Bat, 18}, {EnemyKind::Skeleton, 25},
    {EnemyKind::Lizard, 35}, {EnemyKind::Shaman, 42}, {EnemyKind::Wraith, 55},
    {EnemyKind::Ogre, 75}, {EnemyKind::Golem, 110}, {EnemyKind::Mimic, 140},
    {EnemyKind::Demon, 350}, {EnemyKind::Dragon, 750},
};
const EnemyStats DEMON_KING_STATS = {
    "Demon King", 145, 23, 5, 6, 0, 0, 0, true, true, false,
    "Dark Hellfire, Curse, Soul Drain", {132, 195, 255}, bit(E_HOLY), bit(E_DARK), 0
};
inline EnemyKind kingEvolution(EnemyKind kind) {
    switch (kind) {
        case EnemyKind::Slime: return EnemyKind::SlimeKing;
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
    int level() const { return 1 + std::min(4, xp / 12); }
};
struct KingSlot {
    KingRoom type = KingRoom::Combat;
    bool upgraded = false;
};
struct KingInvader {
    int hp = -1, mp = 0, poison = 0, poisonDmg = 0, burn = 0, burnDmg = 0, weak = 0, sunder = 0;
    int smoke = 0, barrier = 0, barrierTurns = 0, curseMask = 0, trapDamage = 0, potions = 0;
};
struct KingCampaign {
    KingPhase phase = KingPhase::Planning;
    int dp = KING_START_DP, wins = 0, nextId = 1, serial = 0;
    bool lost = false;
    bool command = true;
    KingRule rule = KingRule::Roguelike;
    int xp = 0, threatPenalty = 0, waveThreat = -1, waveLevel = 1, curseMask = 0, trapDamage = 0;
    int potions = 0, treasureBonus = 0, lostDP = 0;
    bool grouped = false;
    std::array<KingInvader, 3> invaders{};
    int perks[3] = {-1, -1, -1};
    int level() const { return 1 + std::min(9, xp / 20); }
    int party = 1, invader = 0, room = 0, kingHp = DEMON_KING_STATS.hp, earned = 0;
    // -1 means the next invader has not yet entered. Other values are post-room checkpoints.
    int hp = -1, mp = 0, poison = 0, poisonDmg = 0, burn = 0, burnDmg = 0, weak = 0, sunder = 0;
    int smoke = 0, barrier = 0, barrierTurns = 0;
    unsigned regenUsed = 0;
    int kills[KING_ROOMS] = {};
    std::array<KingSlot, KING_ROOMS> slots{};
    std::vector<KingDefender> roster;
    KingCampaign() { slots.back().type = KingRoom::Throne; }
};
enum KingWidget {
    W_KING_ROOM = 2000, W_KING_UNIT = 2010, W_KING_RECRUIT_ITEM = 2030,
    W_KING_TRAP = 2051, W_KING_SHOP, W_KING_START, W_KING_BACK,
    W_KING_HEAL, W_KING_SPEED, W_KING_NEXT, W_KING_NEW, W_KING_BUY,
    W_KING_SET_ROOM = 2070, W_KING_CURSE_ROOM, W_KING_TREASURE_ROOM,
    W_KING_CONTROL, W_KING_ATTACK, W_KING_SPECIAL, W_KING_TARGET = 2080,
    W_KING_MANAGE = 2090, W_KING_EVOLVE, W_KING_PERKS,
    W_KING_PERK = 2100, W_KING_RULE = 2110, W_KING_CONFIRM, W_KING_CANCEL
};
