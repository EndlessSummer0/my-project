#pragma once

enum class KingRoom { Combat, Trap, Regeneration, Throne };
enum class KingPhase { Planning, Invasion, Results };
constexpr int KING_ROOMS = 5, KING_ROSTER_LIMIT = 14, KING_START_DP = 150;
constexpr const char* KING_FILE = "demonking.txt";
constexpr const char* KING_ROOM_NAMES[] = {"Combat", "Trap", "Regeneration", "Throne"};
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
struct KingDefender {
    int id = 0, recruit = 0, room = -1, hp = 0, recovery = 0;
};
struct KingSlot {
    KingRoom type = KingRoom::Combat;
    bool upgraded = false;
};
struct KingCampaign {
    KingPhase phase = KingPhase::Planning;
    int dp = KING_START_DP, wins = 0, nextId = 1, serial = 0;
    bool lost = false;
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
    W_KING_SET_ROOM = 2070
};
