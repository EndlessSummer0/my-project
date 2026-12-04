// persist.hpp - settings, profile (achievements, high scores) and the saved run.
// Everything is stored as simple "key value" text files next to the game.
#pragma once
#include "screens.hpp"
#include <fstream>
#include <sstream>
#include <cstdio>

namespace {
const char* const SETTINGS_FILE = "settings.cfg";
const char* const PROFILE_FILE = "profile.txt";
const char* const SAVE_FILE = "savegame.txt";
int g_saveExists = -1;        // cached: -1 unknown, 0 no, 1 yes

// Reads "key rest-of-line" pairs.
std::map<std::string, std::string> readKeyValues(const char* path) {
    std::map<std::string, std::string> kv;
    std::ifstream in(path);
    std::string line;
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        const std::size_t sp = line.find(' ');
        if (sp == std::string::npos) continue;
        kv[line.substr(0, sp)] = line.substr(sp + 1);
    }
    return kv;
}

int getInt(const std::map<std::string, std::string>& kv, const std::string& k, int def) {
    const auto it = kv.find(k);
    if (it == kv.end()) return def;
    try { return std::stoi(it->second); } catch (...) { return def; }
}

std::vector<int> getInts(const std::map<std::string, std::string>& kv, const std::string& k) {
    std::vector<int> v;
    const auto it = kv.find(k);
    if (it == kv.end()) return v;
    std::istringstream ss(it->second);
    long long x;
    while (ss >> x) v.push_back(static_cast<int>(x));
    return v;
}

std::string itemToStr(const Item& it) {
    std::string s = std::to_string(it.slot) + " " + std::to_string(it.rarity) + " " + std::to_string(it.tier) + " " +
                    std::to_string(it.kind);
    for (int v : it.stat) s += " " + std::to_string(v);
    return s;
}

Item itemFromInts(const std::vector<int>& v, std::size_t& pos) {
    Item it;
    if (pos + 4 + STAT_COUNT > v.size()) { pos = v.size(); return it; }
    it.slot = v[pos++];
    it.rarity = std::clamp(v[pos++], 0, RARITY_COUNT - 1);
    it.tier = std::clamp(v[pos++], 0, 3);
    it.kind = v[pos++];
    for (int& s : it.stat) s = std::clamp(v[pos++], -999, 9999);
    if (it.slot < -1 || it.slot >= SLOT_COUNT) it.slot = -1;
    if (it.slot == SLOT_WEAPON) it.kind = std::clamp(it.kind, 0, 5);
    else if (it.slot == SLOT_ARMOR) it.kind = std::clamp(it.kind, 0, 1);
    else it.kind = 0;
    return it;
}
}  // namespace

void Game::loadSettings() {
    const auto kv = readKeyValues(SETTINGS_FILE);
    settings.music = std::clamp(getInt(kv, "music", settings.music), 0, 100);
    settings.sfx = std::clamp(getInt(kv, "sfx", settings.sfx), 0, 100);
    settings.speed = std::clamp(getInt(kv, "speed", settings.speed), 0, 2);
    settings.shake = getInt(kv, "shake", settings.shake) != 0;
    settings.fullscreen = getInt(kv, "fullscreen", settings.fullscreen) != 0;
    settings.lang = std::clamp(getInt(kv, "lang", settings.lang), 0, LANG_COUNT - 1);
    g_lang = settings.lang;
}

void Game::saveSettings() const {
    std::ofstream out(SETTINGS_FILE);
    out << "music " << settings.music << "\nsfx " << settings.sfx << "\nspeed " << settings.speed << "\nshake "
        << settings.shake << "\nfullscreen " << settings.fullscreen << "\nlang " << settings.lang << "\n";
}

void Game::loadProfile() {
    const auto kv = readKeyValues(PROFILE_FILE);
    profile.ach = static_cast<unsigned>(getInt(kv, "ach", 0)) & ((1u << ACH_COUNT) - 1);
    profile.eliteKills = std::max(0, getInt(kv, "elites", 0));
    profile.classWins = static_cast<unsigned>(getInt(kv, "wins", 0)) & ((1u << CLASS_COUNT) - 1);
    profile.difficulty = std::clamp(getInt(kv, "difficulty", 1), 0, 2);
    profile.mode = std::clamp(getInt(kv, "mode", 0), 0, 1);
    profile.relic = std::clamp(getInt(kv, "relic", 0), 0, RELIC_COUNT - 1);
    profile.scores.clear();
    const std::vector<int> v = getInts(kv, "scores");
    for (std::size_t i = 0; i + 7 <= v.size() && profile.scores.size() < 8; i += 7) {
        ScoreEntry e;
        e.score = std::max(0, v[i]);
        e.depth = std::max(0, v[i + 1]);
        e.cls = std::clamp(v[i + 2], 0, CLASS_COUNT - 1);
        e.diff = std::clamp(v[i + 3], 0, 2);
        e.mode = std::clamp(v[i + 4], 0, 1);
        e.level = std::max(1, v[i + 5]);
        e.won = v[i + 6] != 0;
        profile.scores.push_back(e);
    }
}

void Game::saveProfile() const {
    std::ofstream out(PROFILE_FILE);
    out << "ach " << profile.ach << "\nelites " << profile.eliteKills << "\nwins " << profile.classWins << "\ndifficulty "
        << profile.difficulty << "\nmode " << profile.mode << "\nrelic " << profile.relic << "\nscores";
    for (const ScoreEntry& e : profile.scores)
        out << " " << e.score << " " << e.depth << " " << e.cls << " " << e.diff << " " << e.mode << " " << e.level << " "
            << (e.won ? 1 : 0);
    out << "\n";
}

bool Game::hasSave() const {
    if (g_saveExists < 0) g_saveExists = std::ifstream(SAVE_FILE).good() ? 1 : 0;
    return g_saveExists == 1;
}

void Game::deleteSave() const {
    std::remove(SAVE_FILE);
    g_saveExists = 0;
}

// Saved at the start of every room, so the room itself is rebuilt from the seed.
void Game::saveRun() const {
    if (!runActive) return;
    std::ofstream out(SAVE_FILE);
    if (!out) return;
    const Hero& h = hero;
    out << "version 1\n";
    out << "run " << static_cast<int>(h.cls) << " " << difficulty << " " << mode << " " << relic << " " << depth << " "
        << runSeed << " " << static_cast<int>(nodeType) << " " << static_cast<int>(theme) << " " << runEliteKills << "\n";
    out << "path";
    for (int p : path) out << " " << p;
    out << "\nhero " << h.level << " " << h.xp << " " << h.xpNext << " " << h.statPoints << " " << h.spentPoints << " " << h.hp
        << " " << h.mp << " " << h.gold << " " << h.kills << "\n";
    out << "attr";
    for (int a : h.attr) out << " " << a;
    out << "\nperk";
    for (int p : h.perk) out << " " << p;
    out << "\nbonus";
    for (int b : h.bonus) out << " " << b;
    out << "\ncons";
    for (int c : h.cons) out << " " << c;
    out << "\nequip";
    for (const Item& it : h.equip) out << " " << itemToStr(it);
    out << "\nbag";
    for (const Item& it : h.bag) out << " " << itemToStr(it);
    out << "\n";
    g_saveExists = out.good() ? 1 : 0;
}

bool Game::loadRun() {
    const auto kv = readKeyValues(SAVE_FILE);
    if (getInt(kv, "version", 0) != 1) return false;
    const std::vector<int> run = getInts(kv, "run");
    const std::vector<int> hv = getInts(kv, "hero");
    const std::vector<int> attr = getInts(kv, "attr");
    if (run.size() < 9 || hv.size() < 9 || attr.size() < ATTR_COUNT) return false;
    // the seed is unsigned and may not fit an int
    unsigned seed = 1;
    {
        std::istringstream ss(kv.at("run"));
        long long tmp;
        for (int i = 0; i < 5; ++i) ss >> tmp;
        unsigned long long s = 1;
        ss >> s;
        seed = static_cast<unsigned>(s);
    }
    Hero h;
    h.cls = static_cast<ClassType>(std::clamp(run[0], 0, CLASS_COUNT - 1));
    difficulty = std::clamp(run[1], 0, 2);
    mode = std::clamp(run[2], 0, 1);
    relic = std::clamp(run[3], 0, RELIC_COUNT - 1);
    depth = std::clamp(run[4], 0, 999);
    runSeed = seed | 1u;
    nodeType = static_cast<NodeType>(std::clamp(run[6], 0, NODE_TYPES - 1));
    theme = static_cast<Theme>(std::clamp(run[7], 0, THEME_COUNT - 1));
    runEliteKills = std::max(0, run[8]);
    path.clear();
    for (int p : getInts(kv, "path")) path.push_back(std::clamp(p, 0, NODE_TYPES - 1));
    h.level = std::clamp(hv[0], 1, 99);
    h.xp = std::max(0, hv[1]);
    h.xpNext = std::max(1, hv[2]);
    h.statPoints = std::clamp(hv[3], 0, 999);
    h.spentPoints = std::clamp(hv[4], 0, 999);
    h.gold = std::clamp(hv[7], 0, 999999);
    h.kills = std::max(0, hv[8]);
    for (int i = 0; i < ATTR_COUNT; ++i) h.attr[i] = std::clamp(attr[i], 0, 999);
    const std::vector<int> perk = getInts(kv, "perk");
    for (int t = 0; t < PERK_TIERS && t < static_cast<int>(perk.size()); ++t) h.perk[t] = std::clamp(perk[t], -1, 1);
    const std::vector<int> bonus = getInts(kv, "bonus");
    for (int s = 0; s < STAT_COUNT && s < static_cast<int>(bonus.size()); ++s) h.bonus[s] = std::clamp(bonus[s], -999, 999);
    const std::vector<int> cons = getInts(kv, "cons");
    for (int c = 0; c < CONS_COUNT && c < static_cast<int>(cons.size()); ++c) h.cons[c] = std::clamp(cons[c], 0, 99);
    const std::vector<int> eq = getInts(kv, "equip");
    std::size_t pos = 0;
    for (int s = 0; s < SLOT_COUNT; ++s) {
        Item it = itemFromInts(eq, pos);
        h.equip[s] = it.slot == s ? it : Item{};
    }
    const std::vector<int> bag = getInts(kv, "bag");
    pos = 0;
    while (pos < bag.size() && static_cast<int>(h.bag.size()) < BAG_SIZE) {
        const Item it = itemFromInts(bag, pos);
        if (it.valid()) h.bag.push_back(it);
    }
    hero = h;
    deriveStats(hero);
    hero.hp = std::clamp(hv[5], 1, hero.maxHp);
    hero.mp = std::clamp(hv[6], 0, hero.maxMp);
    if (static_cast<int>(path.size()) != depth + 1) {
        path.resize(depth + 1, static_cast<int>(NodeType::Fight));
        path[depth] = static_cast<int>(nodeType);
    }
    options.clear();
    runActive = true;
    runUntouched = true;
    log.clear();
    turnCount = 0;
    addLog(T("Welcome back."));
    loadRoom();
    return true;
}
