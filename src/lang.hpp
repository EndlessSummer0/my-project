// lang.hpp - translations. Text in the code is written in English and passed
// through T() (plain text) or F() (text with {0}, {1}... placeholders).
// The translations themselves are in lang_table.hpp.
#pragma once
#include "util.hpp"

enum Lang { LANG_EN, LANG_ES, LANG_PT, LANG_FR, LANG_COUNT };
const char* const LANG_NAMES[LANG_COUNT] = {"English", "Español", "Português", "Français"};

int g_lang = LANG_EN;

struct TrEntry {
    const char* en;
    const char* tr[LANG_COUNT - 1];   // es, pt, fr
};

#include "lang_table.hpp"

// Returns the text in the current language (or the English text if there is no translation).
const char* T(const char* en) {
    if (g_lang == LANG_EN || !en) return en;
    static std::unordered_map<std::string, const TrEntry*> index;
    if (index.empty())
        for (const TrEntry& e : TR_TABLE) index[e.en] = &e;
    const auto it = index.find(en);
    if (it == index.end()) {
#ifdef DUNGEON_TR_CHECK
        std::cerr << "untranslated: " << en << "\n";
#endif
        return en;
    }
    const char* s = it->second->tr[g_lang - 1];
    return (s && *s) ? s : en;
}

std::string toStr(const std::string& s) { return s; }
std::string toStr(const char* s) { return s; }
std::string toStr(int v) { return std::to_string(v); }

// F("You hit {0} for {1}.", name, 12): translates the pattern, then fills in the values.
template <typename... Args>
std::string F(const char* pattern, const Args&... args) {
    const std::string vals[] = {std::string(), toStr(args)...};
    const std::string p = T(pattern);
    std::string out;
    out.reserve(p.size() + 16);
    for (std::size_t i = 0; i < p.size(); ++i) {
        if (p[i] == '{' && i + 2 < p.size() && p[i + 2] == '}' && p[i + 1] >= '0' && p[i + 1] <= '9') {
            const std::size_t k = static_cast<std::size_t>(p[i + 1] - '0') + 1;
            if (k < sizeof(vals) / sizeof(vals[0])) out += vals[k];
            i += 2;
        } else {
            out += p[i];
        }
    }
    return out;
}
