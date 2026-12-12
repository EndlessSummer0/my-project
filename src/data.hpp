// data.hpp - classes, skills, perks, monsters, items, map nodes, relics and achievements.
#pragma once
#include "lang.hpp"

// ---------- Classes ----------
enum class ClassType { Swordsman, Archer, Berserker, Mage, Rogue, Paladin, Samurai, Lancer, Spellblade, MartialArtist, Necromancer, Runesmith, Tamer, Count };
constexpr int CLASS_COUNT = static_cast<int>(ClassType::Count);
constexpr int ORIGINAL_CLASS_COUNT = static_cast<int>(ClassType::Tamer); // mercenaries and Demon King invaders stay on the original 12
constexpr int SKIN_COUNT = 2;   // costumes per hero: 0 Classic, 1 Gran Salon
constexpr const char* SKIN_NAMES[SKIN_COUNT] = {"Classic", "Grand Hall"};
constexpr int STARTER_CLASS_COUNT = static_cast<int>(ClassType::Mage);
constexpr int NORMAL_CLASS_END = static_cast<int>(ClassType::Samurai);
constexpr int HARD_CLASS_END = static_cast<int>(ClassType::MartialArtist);
constexpr int classUnlockDifficulty(int cls) {
    return cls < STARTER_CLASS_COUNT ? -1 : cls < NORMAL_CLASS_END ? 1 : cls < HARD_CLASS_END ? 2 : 3;
}

// The four primary attributes. Everything else (HP, damage, defence...) is derived from them.
enum Attr { STR, DEX, INT, CON, ATTR_COUNT };
const char* const ATTR_NAMES[ATTR_COUNT] = {"Strength", "Dexterity", "Intelligence", "Constitution"};
const char* const ATTR_SHORT[ATTR_COUNT] = {"STR", "DEX", "INT", "CON"};
constexpr int POINTS_PER_LEVEL = 4;

// Damage elements. Monsters can be weak (x1.5) or resistant (x0.5) to them.
enum Elem { E_PHYS, E_FIRE, E_FROST, E_POISON, E_ARCANE, E_HOLY, E_DARK, ELEM_COUNT };
const char* const ELEM_NAMES[ELEM_COUNT] = {"Physical", "Fire", "Frost", "Poison", "Arcane", "Holy", "Dark"};
const sf::Color ELEM_COLORS[ELEM_COUNT] = {
    {220, 220, 220}, {255, 150, 60}, {150, 220, 255}, {150, 255, 90}, {180, 150, 255}, {255, 235, 140}, {200, 90, 255}};
constexpr int bit(Elem e) { return 1 << e; }

enum WeaponKind { W_SWORD, W_BOW, W_AXE, W_STAFF, W_DAGGER, W_MACE, W_KATANA, W_LANCE, W_SPELLSWORD, W_FISTS, W_BONE_WAND, W_RUNE_HAMMER, WEAPON_COUNT };

struct SkillDef {
    const char* name;
    const char* desc;
    int cost, cooldown;
};

struct PerkDef {
    const char* name;
    const char* desc;
};

// A perk (skill upgrade) is chosen at each of these levels.
constexpr int PERK_TIERS = 3;
const int PERK_LEVELS[PERK_TIERS] = {3, 6, 9};

struct ClassStats {
    const char* name;
    const char* passive;
    const char* basicName;
    SkillDef skills[2];
    PerkDef perks[PERK_TIERS][2];
    bool usesMana;                       // Spellcasting classes use Mana, other classes use Stamina
    int regen;                           // resource regained every round
    bool dexWeapon;                      // attack scales with DEX instead of STR
    int attrs[ATTR_COUNT];               // starting attributes
    int baseHp, baseAtk, baseMag, baseDef, baseMr, baseCrit, baseDodge;
    sf::Color color;
    WeaponKind weapon;
    bool heavyArmor;
};

const ClassStats CLASSES[CLASS_COUNT] = {
    {"Swordsman", "Defend blocks 80% of damage", "Attack",
     {{"Power Strike", "2x physical Attack, 40% chance to stun", 12, 3},
      {"Rally", "Heal 25% max HP, cure ailments and regain up to 12 Stamina", 10, 4}},
     {{{"Shield Bash", "Power Strike stuns 75% of the time"}, {"Second Wind", "Rally heals 40% instead of 25%"}},
      {{"Cleave", "Power Strike also hits other foes for 0.85x Attack, without crits"}, {"Riposte", "While defending, strike back at every attacker"}},
      {{"Executioner", "+50% damage to foes below 30% HP"}, {"Fortress", "+4 Defense and +4 Magic Res"}}},
     false, 3, false, {5, 3, 1, 6}, 72, 4, 0, 5, 2, 5, 3, sf::Color(70, 130, 220), W_SWORD, true},
    {"Archer", "Attacks scale with DEX, dodges more often", "Attack",
     {{"Volley", "3 arrows: 0.8x Attack on target, two random arrows at 0.6x without crits", 14, 3},
      {"Venom Arrow", "1x physical Attack. Poison for 3 + Dexterity per turn for 4 turns", 8, 4}},
     {{{"Multishot", "Volley fires 5 arrows"}, {"Deadly Venom", "Venom Arrow poison is 50% stronger and lasts 6 turns"}},
      {{"Pinning Shot", "Attacks have a 20% chance to stun"}, {"Eagle Eye", "+12% crit, crits deal 2x damage"}},
      {{"Hunter's Mark", "Poisoned foes take 25% more damage"}, {"Evasion", "+10% dodge, dodging restores 6 Stamina"}}},
     false, 3, true, {3, 6, 2, 4}, 64, 1, 0, 3, 3, 8, 8, sf::Color(80, 170, 90), W_BOW, false},
    {"Berserker", "Rage: +50% ATK below 40% HP", "Attack",
     {{"Frenzy", "2.15x physical Attack, costs 10% max HP", 10, 3},
      {"War Cry", "The target deals 30% less damage for 3 turns", 8, 4}},
     {{{"Bloodlust", "Frenzy heals 25% of damage dealt, up to 20% max HP per use"}, {"Thick Skin", "+25 max HP and +2 Defense"}},
      {{"Whirlwind", "Frenzy hits the target for 1.9x Attack and others for 1.05x without crits"}, {"Intimidate", "War Cry weakens every foe for 4 turns"}},
      {{"Undying", "Once per battle, survive a killing blow with 1 HP"}, {"Blood Rage", "Rage starts below 60% HP and gives +70% ATK"}}},
     false, 3, false, {7, 2, 0, 6}, 95, 2, 0, 4, 2, 6, 3, sf::Color(200, 70, 50), W_AXE, true},
    {"Mage", "Spells hit Magic Res, not DEF. +6 Mana per turn", "Arcane Bolt",
     {{"Fireball", "1.65x Magic Power (fire), 3-turn burn, 0.5x splash without crits", 14, 3},
      {"Frost Lance", "1.3x Magic Power (frost), 45% chance to freeze", 10, 4}},
     {{{"Inferno", "Fireball burns twice as hard"}, {"Deep Freeze", "Frost Lance freezes 70% of the time"}},
      {{"Chain Bolt", "Arcane Bolt also hits every other foe for 50%"}, {"Mana Flow", "+4 Mana per turn"}},
      {{"Archmage", "+25% spell damage"}, {"Mana Shield", "30% of damage taken is paid with Mana"}}},
     true, 6, false, {1, 3, 7, 4}, 52, 2, 6, 1, 6, 5, 5, sf::Color(130, 110, 235), W_STAFF, false},
    {"Rogue", "Attacks steal gold and can poison. An opening Stab gets +30% crit chance", "Stab",
     {{"Backstab", "1.55x physical Attack, 2.5x against stunned, frozen or poisoned foes", 10, 2},
      {"Smoke Bomb", "Foes miss 70% of their attacks for 2 turns", 10, 5}},
     {{{"Assassinate", "Backstab deals 3.1x Attack against stunned, frozen or poisoned foes"}, {"Toxic Blades", "Attacks poison 60% of the time"}},
      {{"Pickpocket", "Triple gold on a successful Stab or Smoke Bomb, once per enemy. Stab may steal a potion"}, {"Shadowstep", "Smoke Bomb gives your next hit +30% crit chance"}},
      {{"Fan of Knives", "Backstab hits other foes for 0.65x Attack, without crits"}, {"Ghost", "+10% dodge, counter-attack after dodging"}}},
     false, 3, true, {3, 7, 2, 4}, 60, 2, 0, 2, 3, 12, 10, sf::Color(150, 150, 170), W_DAGGER, false},
    {"Paladin", "Attacks are Holy: strong against undead and demons", "Attack",
     {{"Holy Smite", "Magic (Holy): 1.65x average of Attack and Magic Power, 1.9x with Shield. Heals 35% of damage, capped at 25% max HP", 12, 3},
      {"Divine Shield", "Shield that absorbs 30% max HP for 2 turns, cures ailments", 12, 5}},
     {{{"Consecrate", "Holy Smite also hits other foes for 0.7x hybrid power, without crits"}, {"Blessed", "Holy Smite heals 60% of damage, capped at 25% max HP"}},
      {{"Aegis", "Divine Shield absorbs 50% max HP"}, {"Judgement", "Holy Smite stuns 35% of the time"}},
      {{"Crusader", "+6 Attack and +6 Magic Power"}, {"Lay on Hands", "Once per battle, heal 50% when below 25% HP"}}},
     true, 4, false, {5, 1, 4, 6}, 74, 3, 2, 5, 4, 4, 2, sf::Color(235, 200, 90), W_MACE, true},
    {"Samurai", "Physical critical hits deal 1.8x damage", "Katana Cut",
     {{"Iaijutsu", "1.6x physical Attack. Focus can guarantee a critical hit", 10, 3},
      {"Still Mind", "Gain Focus for your next successful strike and a 15% HP barrier for 2 rounds", 8, 4}},
     {{{"Clean Draw", "Iaijutsu deals 1.9x Attack"}, {"Composure", "Still Mind barrier absorbs 25% max HP"}},
      {{"Precision", "Gain 8 percentage points of critical chance"}, {"Second Breath", "Still Mind cures poison, burn, weakness and sunder"}},
      {{"Keen Edge", "Physical critical hits deal 2x damage"}, {"Duelist", "Gain 4 Defense and 4 Magic Res"}}},
     false, 4, true, {4, 6, 2, 5}, 66, 2, 0, 4, 3, 9, 5, sf::Color(212, 100, 94), W_KATANA, true},
    {"Lancer", "Physical attacks ignore 25% of enemy Defense", "Thrust",
     {{"Skewer", "1.75x physical Attack against one foe", 10, 3},
      {"Sweeping Lance", "0.9x physical Attack against the target and 0.65x against every other foe", 12, 4}},
     {{{"Bodkin", "Skewer deals 2.05x Attack"}, {"Long Reach", "Sweeping Lance deals 0.85x to secondary targets"}},
      {{"Brace", "Defend blocks 75% damage"}, {"Hamstring", "Sweeping Lance weakens enemies it hits for 2 rounds"}},
      {{"Armor Piercer", "Physical attacks ignore 45% of enemy Defense"}, {"Veteran", "Gain 20 max HP and 3 Defense"}}},
     false, 4, false, {6, 3, 1, 6}, 74, 3, 0, 5, 2, 5, 4, sf::Color(103, 190, 177), W_LANCE, true},
    {"Spellblade", "Runic Cut restores 2 Mana on a hit", "Runic Cut",
     {{"Arcane Edge", "Arcane magic at 1.65x average Attack and Magic Power. 1.95x with a barrier", 11, 3},
      {"Runic Ward", "Gain a barrier equal to 25% max HP for 2 rounds", 9, 4}},
     {{{"Enchanted Edge", "Arcane Edge uses 1.85x hybrid power, or 2.15x with a barrier"}, {"Warding Mastery", "Runic Ward absorbs 35% max HP"}},
      {{"Conduit", "Runic Cut restores 4 Mana on a hit"}, {"Dispel", "Runic Ward cures poison, burn, weakness and sunder"}},
      {{"Runesmith", "Gain 5 Attack and 5 Magic Power"}, {"Spellguard", "Gain 6 Magic Res and 12 max Mana"}}},
     true, 4, false, {5, 2, 5, 5}, 64, 2, 4, 3, 4, 5, 4, sf::Color(131, 157, 246), W_SPELLSWORD, false},
    {"Martial Artist", "Attack enters Tiger stance. Defend enters Crane stance", "Fist Strike",
     {{"Palm Strike", "Physical. Tiger: 1.85x Attack. Crane: 1.35x and weakens for 2 rounds", 10, 3},
      {"Flowing Counter", "Block part of the next physical hit this round and strike back. Crane blocks more. Tiger hits harder", 9, 3}},
     {{{"Tiger Palm", "Tiger Palm Strike deals 2.1x Attack"}, {"Crane Nerve", "Crane Palm Strike weakens for 3 rounds"}},
      {{"Iron Form", "Crane counter blocks 80% instead of 65%"}, {"Pouncing Tiger", "Tiger counter deals 1.45x Attack instead of 1.1x"}},
      {{"Quick Breath", "Gain 2 extra Stamina each round"}, {"Temple Discipline", "Gain 15 max HP and 4 Defense"}}},
     false, 4, true, {5, 5, 1, 6}, 70, 3, 0, 4, 3, 7, 7, sf::Color(223, 159, 98), W_FISTS, false},
    {"Necromancer", "Grave Touch marks foes. Their deaths grant Bone charges. Start with 1", "Grave Touch",
     {{"Raise Skeleton", "Spend 1 Bone charge to summon a skeleton that strikes for 3 turns", 11, 4},
      {"Bone Ward", "Spend 1 Bone charge for a 20% HP barrier. Sacrifice an active skeleton for a 35% barrier instead", 8, 4}},
     {{{"Grave Legion", "Skeleton strikes deal 0.85x Magic Power instead of 0.65x"}, {"Unquiet Bones", "Skeletons last 4 turns"}},
      {{"Ivory Armor", "Bone Ward absorbs 10% more max HP"}, {"Soul Siphon", "Gain 4 Mana when a marked enemy dies"}},
      {{"Bone Keeper", "Start each battle with 2 Bone charges"}, {"Death Scholar", "Gain 5 Magic Power and 4 Magic Res"}}},
     true, 5, false, {2, 3, 6, 5}, 56, 1, 6, 2, 5, 6, 4, sf::Color(175, 150, 205), W_BONE_WAND, false},
    {"Runesmith", "Basic attacks build Strike runes. Defend builds Guard runes. Max 2 of each", "Forge Hammer",
     {{"Rune Break", "Spend Strike runes. 1.15x physical Attack plus 0.30x and 25% Defense piercing per rune", 10, 3},
      {"Mirror Sigil", "Spend Guard runes. Barrier absorbs 10% max HP plus 10% per rune. Reflect part of the first absorbed hit", 10, 4}},
     {{{"Deep Etching", "Rune Break ignores 35% Defense per rune"}, {"Tempered Edge", "Rune Break deals an extra 0.15x Attack per rune"}},
      {{"Bright Mirror", "Reflect 75% of first absorbed hit instead of 50%"}, {"Steel Seal", "Mirror Sigil adds 10% max HP to its barrier"}},
      {{"Quick Forging", "Start each battle with one Strike and one Guard rune"}, {"Forge Plate", "Gain 5 Defense and 5 Magic Res"}}},
     false, 4, false, {6, 2, 2, 6}, 76, 3, 0, 5, 3, 4, 3, sf::Color(199, 166, 102), W_RUNE_HAMMER, true},
    {"Tamer", "A companion fights beside you. Tame weakened common monsters", "Bonded Strike",
     {{"Tame", "Tame a weakened Slime, Bat, Skeleton or Lizard below 25% HP. Bosses cannot be tamed", 8, 3},
      {"Pack Command", "Your pets strike together. Cooldown 4 turns", 10, 4}},
     {{{"Gentle Hand", "Tame monsters below 35% HP"}, {"Pack Instinct", "Pets deal 15% more damage"}},
      {{"Shared Guard", "Pets gain 3 Defense and 3 Magic Res"}, {"Quick Bond", "Tame costs 4 less Stamina"}},
      {{"Loyal Pack", "Pets recover 10% max HP after a battle"}, {"Alpha's Order", "Pack Command deals 35% more damage"}}},
     false, 4, true, {3, 5, 3, 5}, 68, 2, 1, 3, 3, 7, 8, sf::Color(117, 180, 118), W_DAGGER, false},
};

// ---------- Monsters ----------
enum class EnemyKind { Slime, Bat, Skeleton, Lizard, Shaman, Wraith, Ogre, Golem, Dragon, Demon, Queen, Mimic, SlimeKing, BoneLord, Matriarch, Lich, OgreChief, ForgeTitan, PitLord,
                       VampireLord, GoblinElder, MimicKing, DemonKing };   // only append: saves count kills by index
constexpr int BASE_ENEMY_KINDS = 12, ENEMY_KINDS = 23;
bool miniBoss(EnemyKind k) { return static_cast<int>(k) >= BASE_ENEMY_KINDS; }
EnemyKind baseEnemy(EnemyKind k) {
    constexpr EnemyKind bases[] = {EnemyKind::Slime, EnemyKind::Skeleton, EnemyKind::Lizard, EnemyKind::Wraith,
                                   EnemyKind::Ogre, EnemyKind::Golem, EnemyKind::Demon,
                                   EnemyKind::Skeleton, EnemyKind::Shaman, EnemyKind::Mimic, EnemyKind::Demon};
    return miniBoss(k) ? bases[static_cast<int>(k) - BASE_ENEMY_KINDS] : k;
}

struct EnemyStats {
    const char* name;
    int hp, atk, def, mr, xp, gold, dodge;
    bool magicBasic;    // basic attack is magic (uses the hero's Magic Res)
    bool boss;          // fought alone, can't flee
    bool final;         // beating it wins the game
    const char* ability;
    sf::Color deathColor;
    int weak, resist;   // element bit masks
    int nativeDepth;    // deeper than this the monster gets stronger
};

const EnemyStats ENEMIES[ENEMY_KINDS] = {
    {"Slime",        34, 12,  0,  2, 10,  6,  0, false, false, false, "Regenerates, acid corrodes armor", {110, 220, 90},
     bit(E_FIRE), bit(E_POISON), 0},
    {"Cave Bat",     28, 13,  0,  1, 11,  6, 30, false, false, false, "Evasive, bite flurry, blood suck", {170, 120, 150},
     bit(E_FROST) | bit(E_ARCANE), 0, 0},
    {"Skeleton",     50, 18,  3,  1, 15,  9,  0, false, false, false, "Bone Shield, heavy blow", {230, 225, 200},
     bit(E_HOLY), bit(E_POISON) | bit(E_FROST), 1},
    {"Lizard",       64, 22,  3,  2, 20, 10,  5, false, false, false, "Venom Bite, claw flurry", {120, 200, 90},
     bit(E_FROST), bit(E_POISON), 2},
    {"Goblin Shaman",56, 22,  2,  9, 22, 14,  0, true,  false, false, "Heals allies, Hex of Weakness", {120, 200, 120},
     bit(E_FIRE) | bit(E_PHYS), 0, 2},
    {"Wraith",       75, 26,  2,  7, 26, 13, 10, true,  false, false, "Phases out (resists weapons), drains life", {150, 210, 255},
     bit(E_HOLY) | bit(E_FIRE), bit(E_FROST) | bit(E_POISON), 3},
    {"Ogre",        115, 30,  4,  2, 30, 16,  0, false, false, false, "Club Smash (telegraphed)", {255, 150, 90},
     bit(E_ARCANE) | bit(E_POISON), 0, 4},
    {"Stone Golem", 140, 31, 13,  0, 34, 18,  0, false, false, false, "Harden, Quake. Weak to magic", {190, 180, 170},
     bit(E_FROST) | bit(E_ARCANE), bit(E_POISON) | bit(E_FIRE), 5},
    {"Red Dragon",  350, 28,  8,  6, 90, 90,  0, false, true,  false, "Fire Breath, Tail Sweep, becomes the Magma Dragon at half health", {255, 110, 50},
     bit(E_FROST), bit(E_FIRE) | bit(E_POISON), 6},
    {"Demon",       140, 37,  5,  9, 42, 22,  5, false, false, false, "Hellfire Bolt, Dark Pact", {255, 120, 60},
     bit(E_HOLY) | bit(E_FROST), bit(E_FIRE) | bit(E_DARK), 8},
    {"Demon Queen", 480, 38,  8, 10,  0,  0,  0, true,  true,  true,  "Dark Hellfire, Curse, Soul Drain", {200, 90, 255},
     bit(E_HOLY), bit(E_DARK), 12},
    {"Mimic",        95, 25,  6,  4, 36, 70,  0, false, false, false, "Chomp, gnaws gold", {200, 150, 80},
     bit(E_FIRE), bit(E_POISON), 3},
    {"Slime King", 96, 17, 1, 2, 34, 34, 0, false, true, false, "Regenerates, acid corrodes armor", {230, 190, 90}, bit(E_FIRE), bit(E_POISON), 3},
    {"Bone Lord", 104, 19, 4, 2, 36, 36, 0, false, true, false, "Bone Shield, heavy blow", {200, 160, 255}, bit(E_HOLY), bit(E_POISON), 3},
    {"Swamp Matriarch", 110, 21, 5, 3, 39, 38, 5, false, true, false, "Venom Bite, claw flurry", {200, 220, 100}, bit(E_FROST), bit(E_POISON), 3},
    {"Lich", 114, 22, 3, 9, 44, 44, 8, true, true, false, "Phases out (resists weapons), drains life", {175, 115, 255}, bit(E_HOLY), bit(E_DARK), 3},
    {"Ogre Chief", 230, 32, 6, 3, 70, 66, 0, false, true, false, "Heavy blow", {255, 135, 95}, bit(E_FROST), 0, 9},
    {"Forge Titan", 232, 33, 11, 7, 70, 66, 0, false, true, false, "Quake", {255, 150, 85}, bit(E_ARCANE), bit(E_PHYS), 9},
    {"Pit Lord", 225, 35, 8, 12, 70, 66, 0, true, true, false, "Dark Hellfire", {255, 85, 145}, bit(E_HOLY), bit(E_FIRE), 9},
    {"Vampire Lord", 215, 34, 7, 10, 70, 66, 5, false, true, false, "Crimson Thrust, Blood Feast, then dodges critical hits", {200, 40, 70},
     bit(E_HOLY) | bit(E_FIRE), bit(E_DARK) | bit(E_POISON), 9},
    {"Great Goblin Shaman", 108, 20, 3, 8, 40, 40, 0, false, true, false, "Totem Strike, Evil Eye Totem (weakens you)", {150, 210, 110},
     bit(E_FIRE), bit(E_POISON), 3},
    {"Mimic King", 230, 33, 9, 5, 72, 110, 0, false, true, false, "Chest Bite (telegraphed), Golden Shell (+DEF)", {235, 185, 70},
     bit(E_FIRE), bit(E_POISON), 9},
    {"Demon King", 300, 34, 9, 8, 0, 0, 0, false, true, false, "Abyss Cleave (telegraphed), Crown of Ruin", {170, 60, 200},
     bit(E_HOLY), bit(E_DARK), 12},
};

// Elite monsters are tougher, have one extra trait and drop better loot.
enum EliteTrait { ELITE_NONE = -1, ELITE_ARMORED, ELITE_REGEN, ELITE_VAMPIRIC, ELITE_BERSERK, ELITE_SWIFT, ELITE_COUNT };
const char* const ELITE_NAMES[ELITE_COUNT] = {"Armored", "Regenerating", "Vampiric", "Berserk", "Swift"};
const char* const ELITE_DESCS[ELITE_COUNT] = {"+6 DEF and RES", "Heals 5% HP every turn", "Heals one third of damage dealt, up to one eighth of max HP",
                                              "+30% attack", "+20% evasion"};

// ---------- Difficulty and modes ----------
struct Difficulty {
    const char* name;
    float hpMul, atkMul, xpMul;
    int potions;
    float scoreMul;
};

constexpr int ESCALATION_DIFFICULTY = 3;
constexpr int DIFFICULTY_COUNT = 4;
constexpr double escalationMultiplier(int kills) { return 1.0 + kills / 20.0; }

const Difficulty DIFFICULTIES[DIFFICULTY_COUNT] = {
    {"Easy",   0.8f,  0.8f, 1.25f, 4, 0.6f},
    {"Normal", 1.0f,  1.0f, 1.0f,  3, 1.0f},
    {"Hard",   1.2f,  1.15f, 1.0f, 3, 1.6f},
    {"Infinite Escalation", 1.2f, 1.15f, 1.0f, 3, 2.0f},
};

const int MODE_COUNT = 4, MODE_DAILY = 2, MODE_DEMON_KING = 3;          // Daily: Story rules, same seed and hero for everyone that day
const char* const MODE_NAMES[MODE_COUNT] = {"Story", "Endless", "Daily", "Demon King"};

// Curse levels: unlocked one by one by winning Story on Hard. Each level adds
// its own rule on top of every lower level, and raises the score.
constexpr int CURSE_DIFFICULTY = 2;      // only Hard runs can be cursed
constexpr int MAX_CURSE = 10;

// ---------- Blessing points, upgrades and awakened heroes ----------
// Winning Story on Hard with a curse gives blessing points: score / 100, plus 25% per
// curse level above the first (so every curse level gives more than the one before).
// What each skill gains when the hero is awakened (see useSkill, `aw`).
const char* const AWAKEN_SKILLS[CLASS_COUNT][2] = {
    {"Always stuns", "Heals 15% more and adds a small shield"},
    {"Fires 2 more arrows", "The poison spreads to every foe"},
    {"Costs half the HP and always heals you", "Weakens every foe for 1 more turn"},
    {"Sets every foe on fire", "Always freezes"},
    {"Always hits as if the foe were helpless", "The smoke poisons every foe"},
    {"Hits every foe", "Stronger shield that also heals 15%"},
    {"Cuts a second time", "Bigger shield"},
    {"Ignores half the armor", "Weakens every foe it hits"},
    {"Leaves a small shield", "Bigger shield and cures ailments"},
    {"Weakens the foe in any stance", "Also gives a shield"},
    {"The skeleton stays 2 more turns", "Bigger shield"},
    {"Counts one extra rune", "Bigger shield"},
    {"Tames below 35% HP", "Pets strike harder and brace together"},
};
// Awakened heroes also pick one awakened perk at each perk level (3, 6, 9), after the normal choice:
// option 0 is a stat perk, option 1 changes how the hero fights. Kinds marked {0} name one of the class skills.
enum AwakePerk { AP_HP, AP_POWER, AP_GUARD, AP_CRIT, AP_DODGE, AP_REGEN, AP_SHIELD, AP_LIFESTEAL, AP_SKILL,
                 AP_SKILL1, AP_SKILL2, AP_CD1, AP_CD2, AP_CHEAP, AP_EXECUTE, AP_OPENER, AP_BASIC, AP_THORNS, AP_KILLHEAL,
                 AP_CRITDMG, AP_EARLY, AP_COUNT };
const char* const AWAKE_PERK_DESCS[AP_COUNT] = {
    "+30 max HP", "+6 attack and +6 magic power", "+5 defense and +5 magic resist", "+10% crit chance", "+8% dodge",
    "+3 stamina or mana every round", "Start every battle with a shield of 15% max HP",
    "Heal 10% of the damage you deal", "Skills deal 15% more damage",
    "{0} deals 30% more damage", "{0} deals 30% more damage", "{0} recharges 1 turn faster", "{0} recharges 1 turn faster",
    "Skills cost 30% less", "Deal 30% more damage to foes under 30% HP", "Your first hit in every battle deals 50% more",
    "Basic attacks deal 25% more damage", "Foes that hurt you take 20% of that damage back",
    "Heal 8% max HP whenever a foe falls", "Critical hits deal 30% more damage", "Class skills unlock one turn sooner"};
// Which class skill a kind names in its text ({0}), or -1.
inline int awakePerkSkill(AwakePerk k) { return k == AP_SKILL1 || k == AP_CD1 ? 0 : k == AP_SKILL2 || k == AP_CD2 ? 1 : -1; }
struct AwakePerkDef { const char* name; AwakePerk kind; };
const AwakePerkDef AWAKE_PERKS[CLASS_COUNT][3][2] = {
    {{{"Knight's Resolve", AP_GUARD}, {"Crushing Blow", AP_SKILL1}}, {{"Blessed Blade", AP_SKILL}, {"Battle Breath", AP_CD2}},
     {{"Steel Heart", AP_SHIELD}, {"Headsman", AP_EXECUTE}}},
    {{{"Hawk's Gaze", AP_CRIT}, {"Quick Draw", AP_EARLY}}, {{"Wind Step", AP_DODGE}, {"Barbed Volley", AP_SKILL1}},
     {{"Hail of Light", AP_SKILL}, {"Deadeye", AP_CRITDMG}}},
    {{{"Thick Blood", AP_HP}, {"Carnage", AP_KILLHEAL}}, {{"Blood Hunger", AP_LIFESTEAL}, {"Endless Rage", AP_CD1}},
     {{"Titan Strength", AP_POWER}, {"Thorned Hide", AP_THORNS}}},
    {{{"Mana Spring", AP_REGEN}, {"Fire Mastery", AP_SKILL1}}, {{"Arcane Mind", AP_POWER}, {"Ice Mastery", AP_SKILL2}},
     {{"Mana Shell", AP_SHIELD}, {"Clear Mind", AP_CHEAP}}},
    {{{"Shadow Dance", AP_DODGE}, {"Ambush", AP_OPENER}}, {{"Killer Instinct", AP_CRIT}, {"Cutthroat", AP_EXECUTE}},
     {{"Poisoned Edge", AP_SKILL}, {"Smoke Master", AP_CD2}}},
    {{{"Holy Armor", AP_GUARD}, {"Retribution", AP_THORNS}}, {{"Light's Mercy", AP_LIFESTEAL}, {"Holy Fervor", AP_SKILL1}},
     {{"Aegis of Dawn", AP_SHIELD}, {"Swift Prayer", AP_CD2}}},
    {{{"Focused Breath", AP_REGEN}, {"Swift Draw", AP_EARLY}}, {{"Way of the Blade", AP_CRIT}, {"Bushido", AP_CRITDMG}},
     {{"Perfect Cut", AP_SKILL}, {"Final Cut", AP_EXECUTE}}},
    {{{"Iron Wall", AP_GUARD}, {"Charge", AP_OPENER}}, {{"Piercing Will", AP_POWER}, {"Wide Arc", AP_SKILL2}},
     {{"Dragoon's Heart", AP_HP}, {"Impaler", AP_SKILL1}}},
    {{{"Arcane Flow", AP_REGEN}, {"Mana Blade", AP_BASIC}}, {{"Runic Skin", AP_SHIELD}, {"Arcane Surge", AP_SKILL1}},
     {{"Spell Fury", AP_SKILL}, {"Ward Weaver", AP_CD2}}},
    {{{"Inner Peace", AP_REGEN}, {"Iron Fist", AP_BASIC}}, {{"Iron Body", AP_HP}, {"Dragon Palm", AP_SKILL1}},
     {{"Hundred Fists", AP_LIFESTEAL}, {"Mirror Stance", AP_THORNS}}},
    {{{"Grave Pact", AP_LIFESTEAL}, {"Soul Harvest", AP_KILLHEAL}}, {{"Dark Lore", AP_POWER}, {"Bone Rush", AP_CD1}},
     {{"Bone Armor", AP_SHIELD}, {"Death Mark", AP_EXECUTE}}},
    {{{"Stone Skin", AP_GUARD}, {"Rune Hammer", AP_BASIC}}, {{"Rune Mastery", AP_SKILL}, {"Rune Overload", AP_SKILL1}},
     {{"Forge Heart", AP_HP}, {"Quick Etching", AP_CHEAP}}},
    {{{"Beast Bond", AP_HP}, {"Pack Power", AP_POWER}}, {{"Kindred Guard", AP_GUARD}, {"Swift Command", AP_EARLY}},
     {{"Pack's Fury", AP_SKILL}, {"Tamer's Instinct", AP_LIFESTEAL}}},
};
// How many awakened perks of this kind the hero has picked (awakened, past the perk level, option chosen).
inline int awakePerkCount(bool awakened, int cls, int level, const int* choice, AwakePerk kind) {
    if (!awakened || cls < 0 || cls >= CLASS_COUNT) return 0;
    int n = 0;
    for (int t = 0; t < 3; ++t)
        if (level >= PERK_LEVELS[t] && choice[t] >= 0 && choice[t] < 2 && AWAKE_PERKS[cls][t][choice[t]].kind == kind) ++n;
    return n;
}
constexpr int LATE_CLASS_CURSE = 5;       // a Story win on Hard at this curse unlocks the last three classes
constexpr int ROGUE_OPENING_CRIT = 30;     // opening Stab and Shadowstep: extra crit chance, in %
constexpr int UPGRADE_MAX = 5;            // starting stat upgrades per attribute, normal heroes
constexpr int AWAKEN_UPGRADE_MAX = 10;    // the same for awakened heroes
constexpr int AWAKEN_COST = 300;          // blessing points to awaken a hero
constexpr int AWAKEN_ATTR_BONUS = 3;      // awakened heroes start with +3 in every attribute
constexpr float AWAKEN_DAMAGE = 1.2f;     // and hit 20% harder; their skills cool down 1 turn faster
inline int blessingReward(int score, int curse) { return curse < 1 ? 0 : score * (4 + curse - 1) / 400; }
inline int upgradeCost(int level, bool awakened) { return (awakened ? 30 : 20) + level * 10; }   // price of the next point
constexpr float CURSE_SCORE_STEP = 0.15f;
enum CurseRule { CU_ATK1 = 1, CU_SHOP, CU_POTION, CU_ELITE_HP, CU_HP, CU_REST, CU_GOLD, CU_BOSS_HP, CU_ATK2, CU_POTION_HEAL };
const char* const CURSE_DESCS[MAX_CURSE + 1] = {
    "No curse",
    "Monsters deal 10% more damage",
    "Shop prices are 20% higher",
    "You start with one fewer Potion",
    "Elite monsters have 20% more HP",
    "Monsters have 10% more HP",
    "Resting heals 30% instead of 40%",
    "Battles give 25% less gold",
    "Bosses have 25% more HP",
    "Monsters deal another 10% more damage",
    "Potions heal 25% less",
};

// Bestiary: a short funny note for every monster (same order as EnemyKind).
const char* const BESTIARY_NOTES[ENEMY_KINDS] = {
    "Mostly water. The rest is regret.",
    "Hangs upside down to save on chairs.",
    "Has a bone to pick with everyone.",
    "Cold-blooded. Also cold-hearted.",
    "Its healing spells come with a 3-day warranty.",
    "Very good at hide and seek. Bad at walls.",
    "Thinks a club is a hug from far away.",
    "Rock solid opinions. Very hard to change.",
    "Sleeps on gold. Snores fire. Bad roommate.",
    "Reads the small print on every contract.",
    "Rules the dungeon. Never says please.",
    "Not a chest. Please stop opening it.",
    "The crown is probably edible.", "Never misses a skeleton crew meeting.",
    "Treats venom as a family recipe.", "Dead for centuries. Still paying rent.",
    "Settles disputes with a club.", "Forged to last. Hates warranties.", "Runs a very warm office.",
    "Only drinks on special occasions. Every fight is one.", "Reads your future. It is short.",
    "The richest chest in the dungeon. Also the hungriest.", "Came back for the Queen. Brought a bigger sword.",
};

// How to beat each monster (Bestiary, under its note).
const char* const BESTIARY_TACTICS[ENEMY_KINDS] = {
    "Burn it: fire stops the regrowth. Kill it fast before its acid wears your armor down.",
    "Hard to hit. Use skills that never miss or hit everyone, and frost or arcane magic.",
    "Holy damage breaks it. When it raises Bone Shield, defend or hit something else.",
    "Its Venom Bite poisons you. Freeze it or kill it before the poison stacks.",
    "Kill it first: it heals its friends and weakens you. Fire and weapons both work.",
    "When it phases out, weapons barely hurt. Use fire or holy magic, or wait it out.",
    "Its Club Smash is shown a turn early: defend that turn, then hit back hard.",
    "Very tough armor. Use magic, frost or arcane. Defend when it warns of a Quake.",
    "Fire Breath hurts a lot: defend when warned. At half health it turns into the Magma Dragon and heals.",
    "Its Dark Pact makes it stronger. Holy and frost hurt it; fire does almost nothing.",
    "The final boss. Holy damage works best. At half health the Demon King joins her and heals her.",
    "Hits hard and steals gold. Fire works. Kill it quickly to keep your coins.",
    "A bigger Slime: burn it so it can't regrow, and watch your armor.",
    "Uses Bone Shield and heavy blows. Holy damage and defending at the right time win.",
    "Poisons you over and over. Bring potions, freeze it, and keep the fight short.",
    "Phases out like a Wraith and drains life. Holy magic is the answer.",
    "Huge heavy blows, shown in advance. Defend on the warning turn, frost slows it.",
    "Thick armor and Quake. Arcane magic goes through it; weapons do little.",
    "Dark Hellfire hurts. Holy damage is strong against it; fire does nothing.",
    "After Blood Feast, it dodges every critical hit for 3 actions. Use plain hits then; holy and fire hurt.",
    "Its Evil Eye weakens you, so strike hard before it lands. Fire hurts it. At depth 18 it fights beside another boss.",
    "Chest Bite is warned: defend it. Golden Shell raises its armor; use magic then.",
    "Abyss Cleave is warned a turn early: defend. Crown of Ruin is dark magic, so Magic Res helps.",
};


// ---------- Rooms ----------
enum class Theme { Moss, Bones, Swamp, Crypt, Hall, Forge, Lair, Hell, Throne };
constexpr int THEME_COUNT = 9;

struct ThemeDef {
    const char* name;
    sf::Color floorA, floorB, wall, ambient, torch;
    float musicPitch;
};

const ThemeDef THEMES[THEME_COUNT] = {
    {"Mossy Cellar",    {52, 70, 48}, {58, 78, 54}, {58, 66, 52}, {75, 90, 80}, {255, 170, 90}, 1.f},
    {"Bone Catacombs",  {78, 74, 70}, {86, 82, 78}, {80, 76, 72}, {75, 75, 95}, {255, 165, 95}, 0.98f},
    {"Swamp Den",       {45, 60, 55}, {50, 68, 62}, {48, 62, 58}, {60, 85, 85}, {220, 200, 110}, 0.96f},
    {"Haunted Crypt",   {58, 62, 74}, {64, 68, 80}, {62, 66, 78}, {60, 70, 105}, {150, 200, 255}, 0.94f},
    {"Ogre Hall",       {90, 72, 50}, {98, 80, 57}, {92, 70, 48}, {95, 80, 65}, {255, 160, 80}, 0.93f},
    {"Golem Forge",     {66, 62, 60}, {72, 68, 66}, {70, 64, 60}, {90, 75, 70}, {255, 150, 70}, 0.91f},
    {"Dragon's Lair",   {84, 62, 46}, {92, 68, 50}, {88, 60, 46}, {105, 70, 55}, {255, 140, 60}, 0.88f},
    {"Hellgate",        {70, 35, 30}, {78, 40, 34}, {74, 34, 30}, {105, 55, 50}, {255, 110, 60}, 0.9f},
    {"Throne of Ash",   {50, 40, 55}, {58, 46, 63}, {56, 42, 62}, {70, 55, 90}, {210, 120, 255}, 0.84f},
};

// ---------- Map ----------
enum class NodeType { Fight, Elite, Shop, Rest, Treasure, Boss, Altar, Cursed, Passage, Mystery };
constexpr int NODE_TYPES = 10;
const char* const NODE_NAMES[NODE_TYPES] = {"Battle", "Elite Battle", "Merchant", "Campfire", "Treasure", "Boss", "Cursed Altar", "Cursed Elites", "Hidden Passage", "Mystery"};
const char* const NODE_DESCS[NODE_TYPES] = {
    "Monsters guard this room.", "Elite monsters: dangerous, but they drop rare gear.",
    "Buy potions, bombs and gear. Sell what you don't need.", "Rest to heal, or train to gain attribute points.",
    "A treasure chest... hopefully just a chest.", "A powerful foe awaits.",
    "Make one bargain or walk away.",
    "Very dangerous. Win for a Legendary item and a Cursed Altar.",
    "Bypass this battle without combat rewards.", "Something strange awaits."};
struct MysteryDef { const char* title; const char* story; const char* choices[3]; };
constexpr MysteryDef MYSTERIES[] = {
    {"Trapped Adventurer", "Someone calls for help from behind a barricade.", {"Help", "Leave"}},
    {"Strange Fountain", "Water shimmers in an ancient stone basin.", {"Drink", "Leave"}},
    {"Gambling Goblin", "A goblin rolls worn dice and offers you a wager.", {"Bet 30 gold", "Bet everything", "Leave"}},
    {"Old Shrine", "An old shrine hums as you approach.", {"Pray", "Smash it", "Leave"}},
    {"Lost Merchant", "A lost merchant offers to improve the cheapest item in your bag.", {"Trade", "Leave"}},
    {"Mimic Nest", "Three identical chests sit in the dark. One is breathing.", {"Left chest", "Middle chest", "Right chest"}},
};
// Cursed Elite rooms: every monster is elite and this much stronger (percent).
constexpr int CURSED_HP_BOOST = 30, CURSED_ATK_BOOST = 15;
constexpr int CURSED_MIN_DEPTH = 4;

enum AltarBargain {
    BLOOD_OATH, CRIMSON_TRADE, ASHEN_TITHE, DRAGON_COVENANT, TRIAL_OF_MIGHT, SILVER_VOTIVE,
    QUEENS_COURT, EMPTY_SATCHEL, BORROWED_POWER, COLLECTOR, CRYPT_DEBT, LAST_STAND,
    BLIND_ORACLE, SHATTERED_HOURGLASS, MIRROR_DUEL, UNBROKEN_SEAL, PRICE_OF_PASSAGE, RELIC_BROKER, ALTAR_BARGAINS
};
enum class AltarTrial { None, Dragons, Might, Court, Satchel, Borrowed, Debt, LastStand, Hourglass, Mirror, Seal };
enum class BargainRarity { Normal, Rare, Epic, Legendary };
enum class AltarChoice { None, CollectorItem, CollectorSlot, Blessing, Prize };
enum class BossBlessing { None, Ward, Might, Renewal };
struct BargainDef { const char* name; BargainRarity rarity; bool immediate; };
constexpr BargainDef ALTAR_DEFS[ALTAR_BARGAINS] = {
    {"Blood Oath", BargainRarity::Rare, false},
    {"Crimson Trade", BargainRarity::Normal, true},
    {"Ashen Tithe", BargainRarity::Normal, true},
    {"Dragon Covenant", BargainRarity::Legendary, false},
    {"Trial of Might", BargainRarity::Epic, false},
    {"Silver Votive", BargainRarity::Rare, true},
    {"The Queen's Court", BargainRarity::Legendary, false},
    {"Empty Satchel", BargainRarity::Rare, false},
    {"Borrowed Power", BargainRarity::Normal, false},
    {"The Collector", BargainRarity::Rare, true},
    {"Debt to the Crypt", BargainRarity::Normal, true},
    {"The Last Stand", BargainRarity::Epic, false},
    {"The Blind Oracle", BargainRarity::Rare, true},
    {"Shattered Hourglass", BargainRarity::Epic, false},
    {"Mirror Duel", BargainRarity::Legendary, false},
    {"The Unbroken Seal", BargainRarity::Rare, false},
    {"The Price of Passage", BargainRarity::Rare, true},
    {"The Relic Broker", BargainRarity::Epic, true},
};
constexpr const char* ALTAR_RARITY_NAMES[] = {"Normal", "Rare", "Epic", "Legendary"};
constexpr AltarTrial bargainTrial(int bargain) {
    switch (bargain) {
        case DRAGON_COVENANT: return AltarTrial::Dragons;
        case TRIAL_OF_MIGHT: return AltarTrial::Might;
        case QUEENS_COURT: return AltarTrial::Court;
        case EMPTY_SATCHEL: return AltarTrial::Satchel;
        case BORROWED_POWER: return AltarTrial::Borrowed;
        case CRYPT_DEBT: return AltarTrial::Debt;
        case LAST_STAND: return AltarTrial::LastStand;
        case SHATTERED_HOURGLASS: return AltarTrial::Hourglass;
        case MIRROR_DUEL: return AltarTrial::Mirror;
        case UNBROKEN_SEAL: return AltarTrial::Seal;
        default: return AltarTrial::None;
    }
}
// Each altar offers ALTAR_OFFERS random bargains, each with its own rarity.
// Rare is the plain version; Common is weaker, Epic and Legendary are stronger.
constexpr int ALTAR_OFFERS = 3;
struct AltarOffer { int bargain = BLOOD_OATH; int rarity = 1; };
constexpr int altarR(int r) { return r < 0 ? 0 : r > 3 ? 3 : r; }
constexpr int ALTAR_TRIAL_BOOST_BY[4] = {20, 25, 35, 50};
constexpr int ALTAR_TRIAL_POINTS_BY[4] = {4, 6, 8, 11};
constexpr int altarTrialBoost(int r) { return ALTAR_TRIAL_BOOST_BY[altarR(r)]; }
constexpr int altarTrialPoints(int r) { return ALTAR_TRIAL_POINTS_BY[altarR(r)]; }
constexpr int ALTAR_TRIAL_BOOST = ALTAR_TRIAL_BOOST_BY[1];
constexpr int ALTAR_TRIAL_POINTS = ALTAR_TRIAL_POINTS_BY[1];
constexpr int bloodOathPercent(int r) { return altarR(r) == 2 ? 10 : 15; }
constexpr int bloodOathHpCost(int maxHp, int r = 1) { return maxHp * bloodOathPercent(r) / 100; }
constexpr int BLOOD_OATH_HP_PERCENT = 15;
constexpr int BLOOD_OATH_WEAPON_BY[4] = {1, 2, 2, 3};   // Rare, Epic, Epic, Legendary
constexpr int bloodOathWeapon(int r) { return BLOOD_OATH_WEAPON_BY[altarR(r)]; }
constexpr int CRIMSON_TRADE_HP_PERCENT = 20;
constexpr int CRIMSON_GOLD_PERCENT_BY[4] = {70, 100, 150, 250};
constexpr int ASHEN_TITHE_POINTS_BY[4] = {1, 2, 3, 4};
constexpr int ashenPoints(int r) { return ASHEN_TITHE_POINTS_BY[altarR(r)]; }
constexpr int ASHEN_TITHE_POINTS = ASHEN_TITHE_POINTS_BY[1];
constexpr int VOTIVE_RING_BY[4] = {1, 2, 2, 3};
constexpr int VOTIVE_PRICE_PERCENT_BY[4] = {60, 100, 75, 150};
constexpr int votiveRing(int r) { return VOTIVE_RING_BY[altarR(r)]; }

constexpr int BOSS_SPACING = 6;
constexpr int DRAGON_DEPTH = 2 * BOSS_SPACING;
constexpr int QUEEN_DEPTH = 4 * BOSS_SPACING;
constexpr int MINI_BOSS_EARLY_DEPTH = BOSS_SPACING, MINI_BOSS_LATE_DEPTH = 3 * BOSS_SPACING;
constexpr int LEGACY_BOSS_SPACING = 4;
constexpr int STORY_DEPTHS = 17;          // Number of entries in the original enemy and theme table.
// Monster strength grows as it did when Story was 12 depths long, so the longer run is not harder.
constexpr int STRENGTH_QUEEN_DEPTH = 12;

using EK = EnemyKind;
struct DepthDef {
    Theme theme;
    std::array<EnemyKind, 4> pool;
    int poolSize;
};

// Which room and monsters each depth of the story uses (endless depths pick at random).
const DepthDef DEPTHS[STORY_DEPTHS] = {
    {Theme::Moss,   {EK::Slime, EK::Bat}, 2},
    {Theme::Bones,  {EK::Skeleton, EK::Bat, EK::Slime}, 3},
    {Theme::Swamp,  {EK::Lizard, EK::Shaman, EK::Slime}, 3},
    {Theme::Crypt,  {EK::Wraith, EK::Skeleton, EK::Bat}, 3},
    {Theme::Crypt,  {EK::Wraith, EK::Skeleton, EK::Shaman}, 3},          // mini-boss
    {Theme::Hall,   {EK::Ogre, EK::Shaman, EK::Lizard}, 3},
    {Theme::Forge,  {EK::Golem, EK::Lizard, EK::Wraith}, 3},
    {Theme::Forge,  {EK::Golem, EK::Ogre, EK::Lizard}, 3},
    {Theme::Lair,   {EK::Dragon}, 1},
    {Theme::Crypt,  {EK::Wraith, EK::Golem, EK::Shaman, EK::Skeleton}, 4},
    {Theme::Swamp,  {EK::Lizard, EK::Wraith, EK::Ogre, EK::Shaman}, 4},
    {Theme::Forge,  {EK::Golem, EK::Ogre, EK::Demon}, 3},
    {Theme::Hell,   {EK::Demon, EK::Wraith, EK::Shaman}, 3},             // mini-boss
    {Theme::Hell,   {EK::Demon, EK::Wraith, EK::Shaman}, 3},
    {Theme::Hell,   {EK::Demon, EK::Ogre, EK::Golem, EK::Shaman}, 4},
    {Theme::Hall,   {EK::Ogre, EK::Demon}, 2},
    {Theme::Throne, {EK::Queen}, 1},
};

// ---------- Items ----------
enum Slot { SLOT_WEAPON, SLOT_ARMOR, SLOT_RING, SLOT_COUNT };
const char* const SLOT_NAMES[SLOT_COUNT] = {"Weapon", "Armor", "Ring"};

enum Stat { ST_ATK, ST_MAG, ST_DEF, ST_RES, ST_HP, ST_MP, ST_CRIT, ST_DODGE, STAT_COUNT };
const char* const STAT_NAMES[STAT_COUNT] = {"Attack", "Magic", "Defense", "Magic Res", "Max HP", "Max SP/MP", "Crit", "Dodge"};
const float STAT_COST[STAT_COUNT] = {1.f, 1.f, 1.5f, 1.2f, 0.25f, 0.4f, 1.f, 1.3f};   // budget per point

enum Rarity { R_COMMON, R_RARE, R_EPIC, R_LEGEND, RARITY_COUNT };
const char* const RARITY_NAMES[RARITY_COUNT] = {"Common", "Rare", "Epic", "Legendary"};
const sf::Color RARITY_COLORS[RARITY_COUNT] = {{225, 225, 225}, {110, 170, 255}, {200, 120, 255}, {255, 165, 50}};

const char* const WEAPON_ITEM_NAMES[WEAPON_COUNT][4] = {
    {"Shortsword", "Longsword", "Knight's Blade", "Runeblade"},
    {"Hunting Bow", "Longbow", "Elven Bow", "Dragonbone Bow"},
    {"Hatchet", "Battle Axe", "War Axe", "Doom Axe"},
    {"Oak Staff", "Crystal Staff", "Arcane Staff", "Archmage Staff"},
    {"Knife", "Dirk", "Shadow Fang", "Kingslayer"},
    {"Club", "Mace", "Holy Mace", "Sunhammer"},
    {"Iron Katana", "Steel Katana", "Moon Katana", "Storm Katana"},
    {"Iron Lance", "War Lance", "Silver Pike", "Dragonlance"},
    {"Rune Sword", "Glyph Blade", "Spellsteel", "Starforged Blade"},
    {"Training Wraps", "Reinforced Wraps", "Temple Gauntlets", "Dragon Fists"},
    {"Bone Wand", "Grave Rod", "Ivory Scepter", "Ossuary Scepter"},
    {"Smith's Hammer", "Runic Hammer", "Glyph Maul", "Worldforge Maul"},
};
const char* const ARMOR_ITEM_NAMES[2][4] = {
    {"Cloth Robe", "Studded Vest", "Silk Cloak", "Starweave Robe"},
    {"Leather Armor", "Chainmail", "Plate Armor", "Dragonscale Armor"},
};
const char* const RING_ITEM_NAMES[4] = {"Copper Ring", "Silver Ring", "Gold Ring", "Demon Amulet"};

struct Item {
    int slot = -1;          // -1 = empty
    int rarity = 0;
    int tier = 0;
    int kind = 0;           // weapon kind / armor weight
    int stat[STAT_COUNT] = {};
    bool valid() const { return slot >= 0; }
};

const char* itemName(const Item& it) {
    if (!it.valid()) return "";
    switch (it.slot) {
        case SLOT_WEAPON: return WEAPON_ITEM_NAMES[it.kind][it.tier];
        case SLOT_ARMOR:  return ARMOR_ITEM_NAMES[it.kind][it.tier];
        default:          return RING_ITEM_NAMES[it.tier];
    }
}

int itemValue(const Item& it) {
    if (!it.valid()) return 0;
    float v = 0.f;
    for (int s = 0; s < STAT_COUNT; ++s) v += it.stat[s] * STAT_COST[s];
    return std::max(5, static_cast<int>(v * 4.f * (1.f + 0.4f * it.rarity)));
}

// Creates a random item. depth sets its power and name tier.
Item genItem(int slot, int rarity, int depth, ClassType cls) {
    const ClassStats& c = CLASSES[static_cast<int>(cls)];
    Item it;
    it.slot = slot;
    it.rarity = rarity;
    it.tier = std::clamp(depth / 3 + (rarity >= R_EPIC ? 1 : 0) - (rarity == R_COMMON && depth > 2 ? 1 : 0), 0, 3);
    it.kind = slot == SLOT_WEAPON ? c.weapon : slot == SLOT_ARMOR ? (c.heavyArmor ? 1 : 0) : 0;
    const float rarityMul[RARITY_COUNT] = {1.f, 1.5f, 2.1f, 2.9f};
    float budget = (4.f + depth * 1.4f) * rarityMul[rarity];

    int primary;
    std::vector<int> secondary;
    switch (slot) {
        case SLOT_WEAPON:
            primary = (cls == ClassType::Mage || cls == ClassType::Necromancer) ? ST_MAG : ST_ATK;
            secondary = {ST_CRIT, (cls == ClassType::Paladin || cls == ClassType::Spellblade) ? ST_MAG : ST_HP, ST_MP, ST_DODGE, ST_RES};
            break;
        case SLOT_ARMOR:
            primary = ST_DEF;
            secondary = {ST_HP, ST_RES, ST_MP, ST_DODGE};
            break;
        default: {
            const int pick[] = {ST_RES, ST_CRIT, ST_HP, ST_MP, ST_DODGE};
            primary = pick[randInt(0, 4)];
            secondary = {(cls == ClassType::Mage || cls == ClassType::Necromancer) ? ST_MAG : ST_ATK, ST_DEF, ST_RES, ST_HP, ST_CRIT, ST_DODGE, ST_MP};
            break;
        }
    }
    secondary.erase(std::remove(secondary.begin(), secondary.end(), primary), secondary.end());
    std::shuffle(secondary.begin(), secondary.end(), rng);
    const int lines = std::min(1 + rarity, 1 + static_cast<int>(secondary.size()));
    // the first line gets the biggest share of the budget
    for (int l = 0; l < lines; ++l) {
        const int s = l == 0 ? primary : secondary[l - 1];
        const float share = l == 0 ? (lines == 1 ? 1.f : 0.55f) : 0.45f / (lines - 1);
        int v = std::max(1, static_cast<int>(std::round(budget * share / STAT_COST[s])));
        if (s == ST_CRIT || s == ST_DODGE) v = std::min(v, 4 + 3 * rarity);
        it.stat[s] += v;
    }
    return it;
}

// ---------- Consumables and shop ----------
enum Consumable { C_POTION, C_ETHER, C_BOMB, CONS_COUNT };
const char* const CONS_NAMES[CONS_COUNT] = {"Potion", "Ether", "Bomb"};
const int CONS_PRICES[CONS_COUNT] = {30, 25, 35};
constexpr int RESPEC_PRICE = 80;
constexpr int BAG_SIZE = 8;

// ---------- Achievements and relics ----------
enum Ach { ACH_FIRST, ACH_DRAGON, ACH_QUEEN, ACH_HARD, ACH_ELITE, ACH_RICH, ACH_LEGEND, ACH_MIMIC,
           ACH_ABYSS, ACH_UNTOUCH, ACH_MASTER, ACH_BLOOD, ACH_COURT, ACH_DAILY, ACH_SMITH, ACH_MYSTERY, ACH_ENDLESS, ACH_ESCALATION,
           // one boss per class (ACH_CLASS_BOSS + class index, see CLASS_BOSS_ACH)
           ACH_CLASS_BOSS, ACH_CLASS_BOSS_END = ACH_CLASS_BOSS + 12,
           // Story wins on each difficulty and curse
           ACH_WIN_EASY = ACH_CLASS_BOSS_END, ACH_WIN_NORMAL, ACH_CURSE1, ACH_CURSE3, ACH_CURSE5, ACH_CURSE7, ACH_CURSE10,
           // the new bosses
           ACH_VAMPIRE, ACH_ELDER, ACH_MIMIC_KING, ACH_MAGMA, ACH_DEMON_KING, ACH_GUARDIANS,
           // awakening and blessing points
           ACH_AWAKEN1, ACH_AWAKEN6, ACH_AWAKEN12, ACH_STAT_MAX, ACH_BLESSING, ACH_AWAKENED_WIN,
           // everything else
           ACH_SCHOLAR, ACH_SLAYER, ACH_SIX, ACH_ALL_CLASSES, ACH_NO_POTION, ACH_SPEED, ACH_BIG_HIT, ACH_LEGEND_DEEP,
           ACH_CURSED_ROOM, ACH_ESCALATION_100, ACH_FULL_POTENTIAL,
           ACH_COUNT };
static_assert(ACH_COUNT == 60 && ACH_COUNT <= 64, "achievements are saved as 64 bits, shown 6 per page on 10 pages");

struct AchDef {
    const char* name;
    const char* desc;
};

const AchDef ACHIEVEMENTS[ACH_COUNT] = {
    {"First Blood", "Win your first battle"},
    {"Dragon Slayer", "Defeat the Red Dragon"},
    {"Queen Slayer", "Defeat the Demon Queen"},
    {"Hardened", "Beat the game on Hard"},
    {"Elite Hunter", "Defeat 10 elite monsters"},
    {"Treasure Hoarder", "Carry 300 gold at once"},
    {"Legendary", "Find a Legendary item"},
    {"Not a Chest", "Defeat a Mimic"},
    {"Into the Abyss", "Go 8 depths past the Demon Queen in Endless"},
    {"Untouchable", "Beat a group of 3 without losing HP"},
    {"Master of Arms", "Win with 3 different classes"},
    {"Bloodbath", "Beat the game on Hard with the Berserker"},
    {"Courtbreaker", "Win the Queen's Court altar challenge"},
    {"Daily Champion", "Clear a Daily challenge"},
    {"Forged Anew", "Upgrade gear at a campfire"},
    {"Curious Traveler", "Resolve a mystery room"},
    {"Into the Deep", "Go 16 depths past the Demon Queen in Endless"},
    {"Final Challenge", "Clear Story on Infinite Escalation"},
    {"Blade of the Queen's End", "Defeat the Demon Queen as the Swordsman"},
    {"Dragon Archer", "Defeat the Red Dragon as the Archer"},
    {"Shaman Breaker", "Defeat the Great Goblin Shaman as the Berserker"},
    {"Fire Against Fire", "Defeat the Red Dragon in its Magma form as the Mage"},
    {"Shadow Against Shadow", "Defeat the Vampire Lord as the Rogue"},
    {"Light Over Death", "Defeat the Lich as the Paladin"},
    {"Kingslayer's Edge", "Defeat the Demon King as the Samurai"},
    {"Titan Piercer", "Defeat the Forge Titan as the Lancer"},
    {"Spell and Scale", "Defeat the Red Dragon as the Spellblade"},
    {"Bare-Handed Chief", "Defeat the Ogre Chief as the Martial Artist"},
    {"Master of Bones", "Defeat the Bone Lord as the Necromancer"},
    {"Rune Lock", "Defeat the Mimic King as the Runesmith"},
    {"First Steps", "Beat the game on Easy"},
    {"True Adventurer", "Beat the game on Normal"},
    {"Cursed Path", "Beat the game on Hard, Curse 1"},
    {"Deeper Curse", "Beat the game on Hard, Curse 3"},
    {"Half Damned", "Beat the game on Hard, Curse 5"},
    {"Curse Walker", "Beat the game on Hard, Curse 7"},
    {"Unbreakable", "Beat the game on Hard, Curse 10"},
    {"Dawn Breaker", "Defeat the Vampire Lord"},
    {"Totem Toppler", "Defeat the Great Goblin Shaman"},
    {"Royal Treasure", "Defeat the Mimic King"},
    {"Molten Victory", "Defeat the Red Dragon in its Magma form"},
    {"Fallen Crown", "Defeat the Demon King in Heroes Mode"},
    {"Guardian Hunter", "Defeat every mini-boss at least once"},
    {"Awakening", "Awaken your first hero"},
    {"Rising Legends", "Awaken 6 heroes"},
    {"Hall of Legends", "Awaken all 12 heroes"},
    {"Honed", "Upgrade one starting stat of a hero to its limit"},
    {"Blessed", "Earn 1,000 blessing points in total"},
    {"Awakened Victory", "Beat the game with an awakened hero"},
    {"Monster Scholar", "Defeat every kind of monster at least once"},
    {"Slayer of Hundreds", "Defeat 500 monsters in total"},
    {"Champion of Six", "Win with 6 different classes"},
    {"Master of All", "Win with all 12 classes"},
    {"Iron Will", "Beat the game without drinking a potion"},
    {"Swift Victory", "Beat the game in under 30 minutes"},
    {"Heavy Hitter", "Deal 300 damage in one hit"},
    {"Endless Legend", "Go 24 depths past the Demon Queen in Endless"},
    {"Curse Breaker", "Clear a Cursed Elites room"},
    {"Unstoppable", "Defeat 100 monsters in one Infinite Escalation run"},
    {"Full Potential", "Upgrade every starting stat of one hero to its limit"},
};

struct RelicDef {
    const char* name;
    const char* desc;
    int ach;            // achievement that unlocks it (-1 = always)
};

constexpr int RELIC_COUNT = 10;
const RelicDef RELICS[RELIC_COUNT] = {
    {"No relic", "Start without a relic", -1},
    {"Healer's Satchel", "+1 Potion and +1 Ether", ACH_FIRST},
    {"Lucky Coin", "+60 gold", ACH_RICH},
    {"Dragon Scale", "+3 Defense, +3 Magic Res", ACH_DRAGON},
    {"Crown of Ash", "+3 Attack, +3 Magic", ACH_QUEEN},
    {"Demon Heart", "+25 max HP", ACH_HARD},
    {"Hunter's Charm", "+6% crit chance", ACH_ELITE},
    {"War Paint", "+4 Attack, +10 max HP", ACH_BLOOD},
    {"Mimic Tooth", "+2 Bombs", ACH_MIMIC},
    {"Court Sigil", "+4 Magic Res and +4% crit chance", ACH_COURT},
};
