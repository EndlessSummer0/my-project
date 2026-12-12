// persist.hpp - settings, profile (achievements, high scores) and the saved run.
// Everything is stored as simple "key value" text files next to the game.
#pragma once
#include "screens.hpp"
#include <fstream>
#include <sstream>
#include <cstdio>

#include <filesystem>

namespace fs = std::filesystem;

#ifdef _WIN32
extern "C" __declspec(dllimport) unsigned long __stdcall GetModuleFileNameW(void* module, wchar_t* name, unsigned long size);
extern "C" __declspec(dllimport) int __stdcall MoveFileExW(const wchar_t*, const wchar_t*, unsigned long);
#endif

namespace {
const char* const SETTINGS_FILE = "settings.cfg";
const char* const PROFILE_FILE = "profile.txt";
const char* const SAVE_FILE = "savegame.txt";
int g_saveExists = -1;        // cached: -1 unknown, 0 no, 1 yes

// The folder next to the exe (older versions kept their files there).
fs::path exeDir() {
#ifdef _WIN32
    wchar_t buf[1024];
    const unsigned long n = GetModuleFileNameW(nullptr, buf, 1024);
    if (n > 0 && n < 1024) return fs::path(std::wstring(buf, n)).parent_path();
#endif
    return fs::path(".");
}

// Where settings, achievements and the saved run live. On Windows this is
// %APPDATA%\DungeonOfTheDemonQueen: always writable, even when the game sits in a
// protected folder (Desktop / Documents with ransomware protection, Program Files, a zip).
const fs::path& dataDir() {
    static const fs::path dir = [] {
        fs::path d;
#ifdef _WIN32
        if (const wchar_t* a = _wgetenv(L"APPDATA"); a && *a) d = fs::path(a) / L"DungeonOfTheDemonQueen";
#else
        if (const char* x = std::getenv("XDG_DATA_HOME"); x && *x) d = fs::path(x) / "DungeonOfTheDemonQueen";
        else if (const char* h = std::getenv("HOME"); h && *h) d = fs::path(h) / ".local" / "share" / "DungeonOfTheDemonQueen";
#endif
        std::error_code ec;
        if (!d.empty()) fs::create_directories(d, ec);
        if (d.empty() || !fs::is_directory(d, ec)) d = exeDir();
        return d;
    }();
    return dir;
}

fs::path dataFile(const char* name) { return dataDir() / name; }

// Reads "key rest-of-line" pairs. Falls back to the copy next to the exe, so the
// progress of older versions is picked up.
std::map<std::string, std::string> readKeyValues(const char* name) {
    std::map<std::string, std::string> kv;
    std::ifstream in(dataFile(name));
    if (!in) in.open(exeDir() / name);
    std::string line;
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        const std::size_t sp = line.find(' ');
        if (sp == std::string::npos) continue;
        kv[line.substr(0, sp)] = line.substr(sp + 1);
    }
    return kv;
}

// Writes a whole file safely: first to a temporary file, then swapped in, so a crash
// or a full disk never leaves half a save behind. Returns false if it failed.
bool writeFile(const char* name, const std::string& text) {
    const fs::path target = dataFile(name);
    fs::path tmp = target;
    tmp += ".tmp";
    {
        std::ofstream out(tmp, std::ios::binary | std::ios::trunc);
        if (!out) return false;
        out << text;
        out.flush();
        if (!out) return false;
    }
    std::error_code ec;
    if (isKingSaveFile(name)) {
#ifdef _WIN32
        constexpr unsigned long replaceAndFlush = 0x1 | 0x8;
        return MoveFileExW(tmp.c_str(), target.c_str(), replaceAndFlush) != 0;
#else
        fs::rename(tmp, target, ec);
        return !ec;
#endif
    }
    fs::rename(tmp, target, ec);
    if (ec) {                                 // some systems refuse to rename over a file
        fs::remove(target, ec);
        fs::rename(tmp, target, ec);
    }
    return !ec;
}

bool fileExists(const char* name) {
    std::error_code ec;
    return fs::exists(dataFile(name), ec) || fs::exists(exeDir() / name, ec);
}

int getInt(const std::map<std::string, std::string>& kv, const std::string& k, int def) {
    const auto it = kv.find(k);
    if (it == kv.end()) return def;
    try { return std::stoi(it->second); } catch (...) { return def; }
}

std::uint64_t getU64(const std::map<std::string, std::string>& kv, const std::string& k) {
    const auto it = kv.find(k);
    if (it == kv.end()) return 0;
    try { return std::stoull(it->second); } catch (...) { return 0; }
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
    if (it.slot == SLOT_WEAPON) it.kind = std::clamp(it.kind, 0, static_cast<int>(WEAPON_COUNT) - 1);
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
    settings.contextTips = getInt(kv, "contextTips", 1) != 0;
    g_lang = settings.lang;
}

void Game::saveSettings() const {
    std::ostringstream out;
    out << "music " << settings.music << "\nsfx " << settings.sfx << "\nspeed " << settings.speed << "\nshake "
        << settings.shake << "\nfullscreen " << settings.fullscreen << "\nlang " << settings.lang << "\n";
    out << "contextTips " << settings.contextTips << '\n';
    writeFile(SETTINGS_FILE, out.str());
}

void Game::contextTip(ContextTip tip, const char* message) {
    if (!settings.contextTips || (profile.seenTips & tip)) return;
    profile.seenTips |= tip;
    toast(T("Tip"), T(message), sf::Color(225, 198, 136), true);
    saveProfile();
}

void Game::loadProfile() {
    const auto kv = readKeyValues(PROFILE_FILE);
    profile.seenTips = static_cast<unsigned>(getInt(kv, "seenTips", 0)) & (TipSkillReady * 2 - 1);
    profile.ach = getU64(kv, "ach") & ((1ull << ACH_COUNT) - 1);
    profile.eliteKills = std::max(0, getInt(kv, "elites", 0));
    profile.classWins = static_cast<unsigned>(getInt(kv, "wins", 0)) & ((1u << CLASS_COUNT) - 1);
    profile.difficulty = std::clamp(getInt(kv, "difficulty", 1), 0, DIFFICULTY_COUNT - 1);
    profile.mode = std::clamp(getInt(kv, "mode", 0), 0, MODE_COUNT - 1);
    profile.relic = std::clamp(getInt(kv, "relic", 0), 0, RELIC_COUNT - 1);
    profile.bestStoryWin = std::clamp(getInt(kv, "storyWin", -1), -1, DIFFICULTY_COUNT - 1);
    // Migrate older profiles using any retained Story wins and the Hard achievement.
    if (profile.ach >> ACH_HARD & 1u) profile.bestStoryWin = std::max(profile.bestStoryWin, 2);
    const auto records = getInts(kv, "kingRecords");
    // Monsters come first, then the hero classes. Profiles saved with fewer monster
    // kinds (19 before the Vampire Lord and friends) keep their hero rows.
    const int savedKinds = static_cast<int>(records.size()) / 3 - ORIGINAL_CLASS_COUNT;
    const int monsterRows = savedKinds > 0 && savedKinds < ENEMY_KINDS ? savedKinds : ENEMY_KINDS;
    for (int row = 0; row < static_cast<int>(profile.kingRecords.size()); ++row) {
        const int from = row < ENEMY_KINDS ? (row < monsterRows ? row : -1) : row - ENEMY_KINDS + monsterRows;
        for (int c = 0; c < 3; ++c) {
            const std::size_t at = static_cast<std::size_t>(from) * 3 + c;
            profile.kingRecords[row][c] = from >= 0 && at < records.size() ? std::clamp(records[at], 0, 100000000) : 0;
        }
    }
    const auto kingDaily = getInts(kv, "kingDaily");
    profile.kingDailyDay = kingDaily.size() == 3 ? kingDaily[0] : 0;
    profile.kingDailyBest = kingDaily.size() == 3 ? std::max(0, kingDaily[1]) : 0;
    profile.kingDailyTries = kingDaily.size() == 3 ? std::max(0, kingDaily[2]) : 0;
    profile.kingMedals = getU64(kv, "kingMedals") & ((1ull << std::size(KING_MEDALS)) - 1);
    profile.demonKingBest = std::max(0, getInt(kv, "demonKingBest", 0));
    profile.scores.clear();
    const std::vector<int> v = getInts(kv, "scores");
    for (std::size_t i = 0; i + 7 <= v.size() && profile.scores.size() < 8; i += 7) {
        ScoreEntry e;
        e.score = std::max(0, v[i]);
        e.depth = std::max(0, v[i + 1]);
        e.cls = std::clamp(v[i + 2], 0, CLASS_COUNT - 1);
        e.diff = std::clamp(v[i + 3], 0, DIFFICULTY_COUNT - 1);
        e.mode = std::clamp(v[i + 4], 0, MODE_COUNT - 1);
        e.level = std::max(1, v[i + 5]);
        e.won = v[i + 6] != 0;
        if (e.won && e.mode == 0) profile.bestStoryWin = std::max(profile.bestStoryWin, e.diff);
        profile.scores.push_back(e);
    }
    const std::vector<int> sc = getInts(kv, "scoreCurse");
    for (std::size_t i = 0; i < sc.size() && i < profile.scores.size(); ++i) profile.scores[i].curse = std::clamp(sc[i], 0, MAX_CURSE);
    const std::vector<int> cu = getInts(kv, "curse");
    profile.curseUnlocked = cu.size() > 0 ? std::clamp(cu[0], 0, MAX_CURSE) : 0;
    profile.curse = cu.size() > 1 ? std::clamp(cu[1], 0, profile.curseUnlocked) : 0;
    profile.bestiary.fill(0);
    const std::vector<int> be = getInts(kv, "bestiary");
    for (std::size_t i = 0; i < be.size() && i < profile.bestiary.size(); ++i) profile.bestiary[i] = std::max(0, be[i]);
    const std::vector<int> da = getInts(kv, "daily");
    profile.dailyDay = da.size() > 0 ? std::max(0, da[0]) : 0;
    profile.dailyBest = da.size() > 1 ? std::max(0, da[1]) : 0;
    profile.dailyTries = da.size() > 2 ? std::max(0, da[2]) : 0;
    // Older profiles: winning Hard at curse N unlocked N+1, so N-1 is the best known win.
    profile.curseCleared = std::clamp(getInt(kv, "curseCleared", profile.curseUnlocked - 1), -1, MAX_CURSE);
    const std::vector<int> bl = getInts(kv, "blessing");
    profile.blessing = bl.size() > 0 ? std::clamp(bl[0], 0, 100000000) : 0;
    profile.blessingEarned = bl.size() > 1 ? std::clamp(bl[1], 0, 100000000) : profile.blessing;
    profile.awakened = static_cast<unsigned>(getInt(kv, "awakened", 0)) & ((1u << CLASS_COUNT) - 1);
    profile.secretUnlock = static_cast<unsigned>(getInt(kv, "secretUnlock", 0));
    {
        const std::vector<int> sk = getInts(kv, "skins");
        for (int i = 0; i < CLASS_COUNT; ++i)
            profile.skin[i] = i < static_cast<int>(sk.size()) ? std::clamp(sk[i], 0, SKIN_COUNT - 1) : 0;
    }
    profile.monSkin = static_cast<unsigned>(getInt(kv, "monSkins", 0)) & Art::skinArtMask();
    {
        const std::vector<int> mp = getInts(kv, "mercPoints"), mt = getInts(kv, "mercTalks");
        for (int i = 0; i < ORIGINAL_CLASS_COUNT; ++i) {
            profile.mercPoints[i] = i < static_cast<int>(mp.size()) ? std::clamp(mp[i], 0, 99) : 0;
            profile.mercTalks[i] = i < static_cast<int>(mt.size()) ? std::clamp(mt[i], 0, (1 << MERC_TALKS) - 1) : 0;
        }
        profile.mercMet = static_cast<unsigned>(getInt(kv, "mercMet", 0)) & ((1u << ORIGINAL_CLASS_COUNT) - 1);
        profile.barUnlocked = getInt(kv, "bar", 0) != 0;
        profile.mercRequest = static_cast<unsigned>(getInt(kv, "mercReq", 0)) & ((1u << ORIGINAL_CLASS_COUNT) - 1);
        profile.barBell = static_cast<unsigned>(getInt(kv, "barBell", 0)) & ((1u << ORIGINAL_CLASS_COUNT) - 1);
        profile.bartender = std::clamp(getInt(kv, "bartender", 0), 0, 2);
        {
            const std::vector<int> mg = getInts(kv, "mercGear");
            for (int i = 0; i < ORIGINAL_CLASS_COUNT; ++i) profile.mercGear[i] = i < static_cast<int>(mg.size()) ? std::clamp(mg[i], 0, 3) : 0;
        }
        profile.barFund = std::clamp(getInt(kv, "barFund", 0), 0, 9999999);
        profile.barLevel = std::clamp(getInt(kv, "barLevel", 1), 1, BAR_LEVELS);
        profile.drink = getInt(kv, "drink", 0) != 0;
        profile.barVisits = std::clamp(getInt(kv, "barVisits", 0), 0, 1000000);
        {
            const std::vector<int> lr = getInts(kv, "lastRun");   // class, depth, won, killer, said
            if (lr.size() >= 5 && lr[0] >= 0 && lr[0] < CLASS_COUNT) {
                profile.lastRunCls = lr[0];
                profile.lastRunDepth = std::clamp(lr[1], 0, 9999);
                profile.lastRunWon = lr[2] != 0;
                profile.lastRunKiller = lr[3] >= 0 && lr[3] < ENEMY_KINDS ? lr[3] : -1;
                profile.lastRunSaid = lr[4] != 0;
            }
        }
        {
            const std::vector<int> st = getInts(kv, "stash");
            std::size_t at = 0;
            for (Item& slot : profile.stash) slot = at < st.size() ? itemFromInts(st, at) : Item{};
        }
    }
    for (const char* key : {"upgrades", "awakeUpgrades"}) {
        const bool awake = key[0] == 'a';
        auto& table = awake ? profile.awakeUpgrades : profile.upgrades;
        const std::vector<int> u = getInts(kv, key);
        for (int c = 0; c < CLASS_COUNT; ++c)
            for (int a = 0; a < ATTR_COUNT; ++a) {
                const std::size_t at = static_cast<std::size_t>(c * ATTR_COUNT + a);
                table[c][a] = at < u.size() ? std::clamp(u[at], 0, awake ? AWAKEN_UPGRADE_MAX : UPGRADE_MAX) : 0;
            }
    }
}

void Game::saveProfile() const {
    std::ostringstream out;
    out << "ach " << profile.ach << "\nelites " << profile.eliteKills << "\nwins " << profile.classWins << "\nstoryWin " << profile.bestStoryWin << "\ndifficulty "
        << profile.difficulty << "\nmode " << profile.mode << "\nrelic " << profile.relic << "\nscores";
    for (const ScoreEntry& e : profile.scores)
        out << " " << e.score << " " << e.depth << " " << e.cls << " " << e.diff << " " << e.mode << " " << e.level << " "
            << (e.won ? 1 : 0);
    out << "\nscoreCurse";
    for (const ScoreEntry& e : profile.scores) out << " " << e.curse;
    out << "\ncurse " << profile.curseUnlocked << " " << profile.curse << "\nbestiary";
    for (int k : profile.bestiary) out << " " << k;
    out << "\ndaily " << profile.dailyDay << " " << profile.dailyBest << " " << profile.dailyTries << "\n";
    out << "kingRecords";
    for (const auto& entry : profile.kingRecords) for (int value : entry) out << ' ' << value;
    out << '\n';
    out << "kingDaily " << profile.kingDailyDay << ' ' << profile.kingDailyBest << ' ' << profile.kingDailyTries << '\n';
    out << "kingMedals " << profile.kingMedals << "\n";
    out << "demonKingBest " << profile.demonKingBest << "\n";
    out << "seenTips " << profile.seenTips << '\n';
    out << "curseCleared " << profile.curseCleared << '\n';
    out << "blessing " << profile.blessing << ' ' << profile.blessingEarned << '\n';
    out << "awakened " << profile.awakened << '\n';
    out << "secretUnlock " << profile.secretUnlock << '\n';
    out << "skins";
    for (int v : profile.skin) out << ' ' << v;
    out << '\n';
    out << "monSkins " << profile.monSkin << '\n';
    out << "mercPoints";
    for (int v : profile.mercPoints) out << ' ' << v;
    out << "\nmercTalks";
    for (int v : profile.mercTalks) out << ' ' << v;
    out << "\nmercMet " << profile.mercMet << "\nbar " << (profile.barUnlocked ? 1 : 0) << "\nmercReq " << profile.mercRequest << "\nbarBell " << profile.barBell << "\nmercGear"; for (int g : profile.mercGear) out << " " << g; out << "\nbarFund " << profile.barFund << "\nbarLevel " << profile.barLevel << "\nbartender " << profile.bartender << "\ndrink " << (profile.drink ? 1 : 0) << "\nbarVisits " << profile.barVisits << "\nlastRun " << profile.lastRunCls << ' ' << profile.lastRunDepth << ' ' << (profile.lastRunWon ? 1 : 0) << ' ' << profile.lastRunKiller << ' ' << (profile.lastRunSaid ? 1 : 0) << "\nstash";
    for (const Item& it : profile.stash) out << ' ' << itemToStr(it);
    out << '\n';
    for (const char* key : {"upgrades", "awakeUpgrades"}) {
        out << key;
        for (const auto& row : key[0] == 'a' ? profile.awakeUpgrades : profile.upgrades)
            for (int v : row) out << ' ' << v;
        out << '\n';
    }
    writeFile(PROFILE_FILE, out.str());
}

std::string Game::saveFolder() const { return dataDir().u8string(); }

bool Game::hasSave() const {
    if (g_saveExists < 0) g_saveExists = fileExists(SAVE_FILE) ? 1 : 0;
    return g_saveExists == 1;
}

void Game::deleteSave() const {
    std::error_code ec;
    fs::remove(dataFile(SAVE_FILE), ec);
    fs::remove(exeDir() / SAVE_FILE, ec);     // an old save must not come back
    g_saveExists = 0;
}

// Saved at the start of every room and when the player leaves. The room is rebuilt from
// the seed, then the "room" line puts back what already happened in it.
void Game::saveRun() {
    if (kingActive || !runActive || hero.hp <= 0) return;   // never save a hero who is already dead
    std::ostringstream out;
    const Hero& h = hero;
    out << "version 1\n";
    out << "run " << static_cast<int>(h.cls) << " " << difficulty << " " << mode << " " << relic << " " << depth << " "
        << runSeed << " " << static_cast<int>(nodeType) << " " << static_cast<int>(theme) << " " << runEliteKills << "\n";
    out << "curse " << curse << "\nheroRoute " << bossSpacing() << '\n';
    out << "curseDepth " << (curseDepthBalance ? 1 : 0) << ' ' << (veteranCurseRun ? 1 : 0)
        << ' ' << (storyAwakenedTrial ? 1 : 0) << '\n';
    out << "awakened " << (hero.awakened ? 1 : 0) << '\n';
    if (hero.cls == ClassType::Tamer) out << "tamerHits " << tamerHitSerial << '\n';
    if (mercCount() > 0 || mercHiredDepth >= 0) {
        out << "mercs " << mercHiredDepth;
        for (const Merc& m : mercs) out << ' ' << (m.isPet() ? -1 : m.cls) << ' ' << (m.isPet() ? 0 : m.hp) << ' ' << (m.down ? 1 : 0) << ' ' << m.cd;
        out << '\n';
    }
    bool hasPets = false;
    for (const Merc& m : mercs) hasPets = hasPets || m.isPet();
    if (hasPets) {
        out << "pets";
        for (const Merc& m : mercs)
            out << ' ' << (m.isPet() ? m.petKind : -1) << ' ' << (m.petAwakened ? 1 : 0) << ' '
                << m.hp << ' ' << (m.down ? 1 : 0) << ' ' << m.cd;
        out << '\n';
    }
    if (daily()) out << "daily " << dailyDay << "\n";
    out << "roomEntryKills " << roomEntryKills << "\nbloodOath " << h.bloodOath << " " << h.bloodOathRarity << "\n";
    out << "altarTrial " << static_cast<int>(h.altarTrial) << " " << h.trialMob << " " << h.trialRarity << "\n";
    if (nodeType == NodeType::Boss && !mobs.empty() && miniBoss(mobs.front().squad.front().kind)) {
        const auto& squad = mobs.front().squad;
        out << "guardian " << squad.size() << " " << squad.front().turn << "\n";
    }
    out << "mystery " << mysteryFight << " " << (!props.empty() && nodeType == NodeType::Mystery && props.front().used)
        << " " << fountainLoss << " " << shrineCurse << "\n";
    out << "altarState " << h.altarPrizeDepth << " " << h.oracleUntil << " " << h.passage << " "
        << static_cast<int>(h.bossBlessing) << " " << h.trialWinsLeft << " " << h.altarPrizeSlots << "\n";
    if (std::any_of(props.begin(), props.end(), [](const Prop& p) { return p.kind == PROP_ALTAR; })) {
        out << "altarOffers";
        for (const auto& offer : altarOffers) out << " " << offer.bargain << " " << offer.rarity;
        out << "\n";
    }
    if (h.altarReward.valid()) out << "altarReward " << itemToStr(h.altarReward) << "\n";
    out << "stats " << static_cast<long long>(h.stats.seconds) << " " << h.stats.dealt << " " << h.stats.taken << " "
        << h.stats.bestHit << " " << h.stats.goldEarned << " " << h.stats.potions << " " << h.stats.rooms << "\n";
    if (h.stats.bestItem.valid()) out << "bestItem " << itemToStr(h.stats.bestItem) << "\n";
    out << "path";
    for (int p : path) out << " " << p;
    out << "\nhero " << h.level << " " << h.xp << " " << h.xpNext << " " << h.statPoints << " " << h.spentPoints << " " << h.hp
        << " " << h.mp << " " << h.gold << " " << h.kills << "\n";
    out << "attr";
    for (int a : h.attr) out << " " << a;
    out << "\nperk";
    for (int p : h.perk) out << " " << p;
    out << "\naperk";
    for (int p : h.aperk) out << " " << p;
    out << "\nbonus";
    for (int b : h.bonus) out << " " << b;
    out << "\ncons";
    for (int c : h.cons) out << " " << c;
    out << "\nequip";
    for (const Item& it : h.equip) out << " " << itemToStr(it);
    out << "\nbag";
    for (const Item& it : h.bag) out << " " << itemToStr(it);
    out << "\n";
    // what has already happened inside the current room
    bool chestUsed = false, serviceUsed = false, chestGone = true;
    for (const Prop& p : props) {
        if (p.kind == PROP_CHEST) { chestUsed = chestUsed || p.used; chestGone = false; }
        if (p.kind == PROP_FIRE || p.kind == PROP_ALTAR) serviceUsed = serviceUsed || p.used;
    }
    if (nodeType != NodeType::Treasure) chestGone = false;
    out << "room " << static_cast<int>(h.pos.x) << " " << static_cast<int>(h.pos.y) << " " << (treasureOpened ? 1 : 0) << " "
        << ((chestUsed || chestGone) ? 1 : 0) << " " << (serviceUsed ? 1 : 0);
    for (bool b : shopBought) out << " " << (b ? 1 : 0);
    out << " " << mobs.size();
    for (const Mob& m : mobs) {
        out << " " << static_cast<int>(m.pos.x) << " " << static_cast<int>(m.pos.y) << " " << m.squad.size();
        for (const Enemy& e : m.squad) out << " " << (e.alive ? std::max(1, e.hp) : 0);
    }
    out << "\n";
    if (writeFile(SAVE_FILE, out.str())) {
        g_saveExists = 1;
    } else {
        g_saveExists = fileExists(SAVE_FILE) ? 1 : 0;
        toast(T("Could not save the game!"), dataDir().u8string(), sf::Color(240, 90, 80));
    }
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
    difficulty = std::clamp(run[1], 0, DIFFICULTY_COUNT - 1);
    mode = std::clamp(run[2], 0, MODE_DAILY);
    relic = std::clamp(run[3], 0, RELIC_COUNT - 1);
    depth = std::clamp(run[4], 0, 999);
    legacyHeroRoute = getInt(kv, "heroRoute", LEGACY_BOSS_SPACING) == LEGACY_BOSS_SPACING;
    runSeed = seed | 1u;
    nodeType = static_cast<NodeType>(std::clamp(run[6], 0, NODE_TYPES - 1));
    theme = static_cast<Theme>(std::clamp(run[7], 0, THEME_COUNT - 1));
    runEliteKills = std::max(0, run[8]);
    const std::vector<int> cu = getInts(kv, "curse");
    curse = cu.empty() ? 0 : std::clamp(cu[0], 0, MAX_CURSE);
    const auto tuning = getInts(kv, "curseDepth");
    curseDepthBalance = storyCurseSetup() && !tuning.empty() && tuning[0] == 1;
    veteranCurseRun = curseDepthBalance && curse >= 3 && tuning.size() > 1 && tuning[1] == 1;
    storyAwakenedTrial = veteranCurseRun && tuning.size() > 2 && tuning[2] == 1;
    const std::vector<int> da = getInts(kv, "daily");
    dailyDay = da.empty() ? 0 : std::max(0, da[0]);
    path.clear();
    for (int p : getInts(kv, "path")) path.push_back(std::clamp(p, 0, NODE_TYPES - 1));
    h.level = std::clamp(hv[0], 1, 99);
    h.xp = std::max(0, hv[1]);
    h.xpNext = std::max(1, hv[2]);
    h.statPoints = std::clamp(hv[3], 0, 999);
    h.spentPoints = std::clamp(hv[4], 0, 999);
    h.gold = std::clamp(hv[7], 0, 999999);
    h.kills = std::max(0, hv[8]);
    const auto oath = getInts(kv, "bloodOath");
    h.bloodOath = !oath.empty() && oath[0] != 0;
    h.bloodOathRarity = oath.size() > 1 ? altarR(oath[1]) : 1;  // older saves: the plain (Rare) bargain
    const auto trial = getInts(kv, "altarTrial");
    if (!trial.empty()) h.altarTrial = static_cast<AltarTrial>(std::clamp(trial[0], 0, static_cast<int>(AltarTrial::Seal)));
    if (trial.size() > 1 && h.altarTrial != AltarTrial::None) h.trialMob = std::clamp(trial[1], -1, 63);
    h.trialRarity = trial.size() > 2 ? altarR(trial[2]) : R_RARE;
    if (h.altarTrial != AltarTrial::None) h.trialWinsLeft = 1;
    const auto altarState = getInts(kv, "altarState");
    if (altarState.size() >= 4) {
        h.altarPrizeDepth = std::clamp(altarState[0], -1, depth);
        h.oracleUntil = std::clamp(altarState[1], -1, depth + 2);
        if (h.altarTrial != AltarTrial::None && altarState.size() > 4) h.trialWinsLeft = std::clamp(altarState[4], 1, 2);
        if (altarState.size() > 5) h.altarPrizeSlots = std::clamp(altarState[5], 1, (1 << SLOT_COUNT) - 1);
        h.passage = altarState[2] != 0;
        h.bossBlessing = static_cast<BossBlessing>(std::clamp(altarState[3], 0, static_cast<int>(BossBlessing::Renewal)));
    }
    const auto reward = getInts(kv, "altarReward");
    std::size_t rewardPos = 0;
    h.altarReward = itemFromInts(reward, rewardPos);
    // run summary numbers (older saves have none and start from zero)
    if (kv.count("stats")) {
        std::istringstream ss(kv.at("stats"));
        long long v[7] = {};
        for (long long& x : v) if (!(ss >> x)) x = 0;
        const auto toInt = [](long long x) { return static_cast<int>(std::clamp(x, 0LL, 2000000000LL)); };
        h.stats.seconds = static_cast<float>(std::clamp(v[0], 0LL, 100000000LL));
        h.stats.dealt = std::max(0LL, v[1]);
        h.stats.taken = std::max(0LL, v[2]);
        h.stats.bestHit = toInt(v[3]);
        h.stats.goldEarned = toInt(v[4]);
        h.stats.potions = toInt(v[5]);
        h.stats.rooms = toInt(v[6]);
    }
    const auto best = getInts(kv, "bestItem");
    std::size_t bestPos = 0;
    h.stats.bestItem = itemFromInts(best, bestPos);
    for (int i = 0; i < ATTR_COUNT; ++i) h.attr[i] = std::clamp(attr[i], 0, 999);
    const std::vector<int> perk = getInts(kv, "perk");
    for (int t = 0; t < PERK_TIERS && t < static_cast<int>(perk.size()); ++t) h.perk[t] = std::clamp(perk[t], -1, 1);
    const std::vector<int> aperk = getInts(kv, "aperk");   // missing in older saves: awakened heroes pick again
    for (int t = 0; t < PERK_TIERS && t < static_cast<int>(aperk.size()); ++t) h.aperk[t] = std::clamp(aperk[t], -1, 1);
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
    h.awakened = getInt(kv, "awakened", 0) != 0;   // older saves: a normal hero
    hero = h;
    tamerHitSerial = std::clamp(getInt(kv, "tamerHits", 0), 0, 1000000);
    resetMercs();
    {
        const std::vector<int> mv = getInts(kv, "mercs");   // older saves have none
        if (mv.size() == 1 + 4 * MERC_MAX) {
            mercHiredDepth = mv[0];
            for (int i = 0; i < MERC_MAX; ++i) {
                const int c = mv[1 + 4 * i];
                if (c < 0 || c >= ORIGINAL_CLASS_COUNT || c == static_cast<int>(hero.cls)) continue;
                mercs[i].cls = c;
                mercs[i].hp = std::max(0, mv[2 + 4 * i]);
                mercs[i].down = mv[3 + 4 * i] != 0;
                mercs[i].cd = std::clamp(mv[4 + 4 * i], 0, 9);
            }
        }
    }
    {
        const std::vector<int> pv = getInts(kv, "pets");
        if (pv.size() == 5 * MERC_MAX) for (int i = 0; i < MERC_MAX; ++i) {
            const int at = 5 * i, kind = pv[at];
            if (kind < 0 || kind >= 4 || hero.cls != ClassType::Tamer) continue;
            mercs[i] = Merc{}; mercs[i].cls = -2; mercs[i].petKind = kind;
            mercs[i].petAwakened = pv[at + 1] != 0;
            mercs[i].hp = std::max(0, pv[at + 2]); mercs[i].down = pv[at + 3] != 0;
            mercs[i].cd = std::clamp(pv[at + 4], 0, 9);
        }
    }
    g_art.loadHeroMotion(hero.cls);
    deriveStats(hero);
    hero.hp = std::clamp(hv[5], 1, hero.maxHp);
    for (Merc& m : mercs) if (m.occupied()) m.hp = std::min(m.hp, mercStats(m).maxHp);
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
    loadRoom(std::clamp(getInt(kv, "roomEntryKills", hero.kills), 0, hero.kills));
    const auto mystery = getInts(kv, "mystery");
    fountainLoss = 0;
    shrineCurse = false;
    if (mystery.size() == 4) {
        fountainLoss = std::clamp(mystery[2], 0, 9999);
        shrineCurse = mystery[3] != 0;
        if (nodeType == NodeType::Mystery) {
            props.front().used = mystery[1] != 0;
            mysteryFight = std::clamp(mystery[0], -1, 1);
            if (mysteryFight >= 0) buildMysteryFight();
        }
    }
    const auto guardian = getInts(kv, "guardian");
    if (guardian.size() == 2 && nodeType == NodeType::Boss && !mobs.empty() && miniBoss(mobs.front().squad.front().kind)) {
        auto& squad = mobs.front().squad;
        const EnemyKind kind = squad.front().kind;
        const int partner = squad.size() > 1 && squad[1].kind == EnemyKind::GoblinElder ? 1 : 0;
        const int limit = (kind == EnemyKind::SlimeKing ? 3 : kind == EnemyKind::PitLord || kind == EnemyKind::BoneLord ? 2 : 1) + partner;
        squad.front().turn = std::clamp(guardian[1], 0, 99999);
        while (static_cast<int>(squad.size()) < std::clamp(guardian[0], 1, limit))
            squad.push_back(makeGuardianAdd(kind));
    }
    restoreRoom(getInts(kv, "room"));
    const auto offers = getInts(kv, "altarOffers");
    if (offers.size() == ALTAR_OFFERS * 2 &&
        std::any_of(props.begin(), props.end(), [](const Prop& p) { return p.kind == PROP_ALTAR; })) {
        for (int i = 0; i < ALTAR_OFFERS; ++i) {
            const int id = offers[2 * i];
            if (id >= 0 && id < ALTAR_BARGAINS) altarOffers[i] = {id, altarR(offers[2 * i + 1])};
        }
    }
    return true;
}

// Puts the room back the way it was when the game was saved: dead monsters stay dead,
// used chests and campfires stay used, bought goods stay sold.
void Game::restoreRoom(const std::vector<int>& r) {
    constexpr std::size_t SHOP_N = sizeof(shopBought) / sizeof(shopBought[0]);
    if (r.size() < 6 + SHOP_N) return;
    std::size_t i = 0;
    const sf::Vector2f pos(static_cast<float>(r[i]), static_cast<float>(r[i + 1]));
    i += 2;
    if (!blocked(pos.x, pos.y)) hero.pos = pos;
    treasureOpened = r[i++] != 0;
    const bool chestUsed = r[i++] != 0;
    const bool serviceUsed = r[i++] != 0;
    for (std::size_t b = 0; b < SHOP_N; ++b) shopBought[b] = r[i++] != 0;
    for (Prop& p : props) {
        if (p.kind == PROP_CHEST) p.used = chestUsed;
        if (p.kind == PROP_FIRE || p.kind == PROP_ALTAR) p.used = serviceUsed;
    }
    const int nMobs = std::clamp(r[i++], 0, 64);
    // an opened mimic chest turned into a monster
    if (chestUsed && treasureMimic) {
        Prop* chest = nullptr;
        for (Prop& p : props) if (p.kind == PROP_CHEST) chest = &p;
        if (static_cast<int>(mobs.size()) < nMobs) {
            Mob m;
            m.squad.push_back(makeEnemy(EnemyKind::Mimic, false, ELITE_NONE));
            m.pos = chest ? chest->pos : hero.pos;
            mobs.push_back(m);
        }
        props.erase(std::remove_if(props.begin(), props.end(), [](const Prop& p) { return p.kind == PROP_CHEST; }), props.end());
    }
    for (int k = 0; k < nMobs && i + 3 <= r.size(); ++k) {
        const int x = r[i], y = r[i + 1], n = std::clamp(r[i + 2], 0, 8);
        i += 3;
        if (i + n > r.size()) return;
        if (k < static_cast<int>(mobs.size())) {
            Mob& m = mobs[k];
            if (hero.altarTrial != AltarTrial::None && hero.trialMob == k) prepareTrialMob(k);
            if (!blocked(static_cast<float>(x), static_cast<float>(y))) m.pos = sf::Vector2f(static_cast<float>(x), static_cast<float>(y));
            for (int e = 0; e < n && e < static_cast<int>(m.squad.size()); ++e) {
                Enemy& en = m.squad[e];
                const int hp = std::clamp(r[i + e], 0, en.maxHp);
                en.hp = hp;
                en.alive = hp > 0;
                en.shownHp = en.ghostHp = static_cast<float>(hp);
            }
        }
        i += n;
    }
    if (hero.trialMob >= static_cast<int>(mobs.size())) hero.trialMob = -1;
    openCursedAltar(serviceUsed);   // a cleared Cursed Elite room keeps its altar
    if (roomClear() && (nodeType == NodeType::Fight || nodeType == NodeType::Elite || nodeType == NodeType::Boss ||
                        nodeType == NodeType::Cursed))
        audio.playTrack(nodeType == NodeType::Cursed ? Track::ExploreAltar : Track::Calm, themeDef().musicPitch);
}

#include "demonking.hpp"
