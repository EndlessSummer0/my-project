// Included after screen input layouts and before the screens that use it.
struct GlossaryTerm {
    const char* label;
    const char* definition;
    std::array<std::string_view, LANG_COUNT> forms;
};

static constexpr GlossaryTerm UI_GLOSSARY[] = {
    {"Stun", "The stunned unit misses its next action.", {"stun stuns stunned", "aturdir aturde aturdido", "atordoar atordoa atordoado atordoamento", "étourdir étourdit étourdi"}},
    {"Weak", "A weakened unit deals less damage.", {"weak weakens weakened weakness", "debilidad debilita debilitado", "fraqueza enfraquece enfraquecido", "faiblesse affaiblit affaibli"}},
    {"Burn", "Burn deals fire damage over time.", {"burn burns burning", "quemadura quema quemado", "queimadura queima queimado", "brûlure brûle brûlé"}},
    {"Poison", "Poison deals damage over time.", {"poison poisons poisoned", "veneno envenena envenenado", "veneno envenena envenenado", "poison empoisonne empoisonné"}},
    {"Stamina", "Physical heroes spend stamina on skills.", {"stamina", "aguante", "vigor", "endurance"}},
    {"Mana", "Spellcasters spend mana on skills.", {"mana", "maná", "mana", "mana"}},
    {"Shield", "A shield absorbs damage before you lose HP.", {"shield shields shielded", "escudo escudos", "escudo escudos", "bouclier boucliers"}},
    {"Crit", "A critical hit deals extra damage.", {"crit critical crits", "crítico críticos", "crítico críticos", "critique critiques"}},
    {"Rune", "The Runesmith builds runes and spends them on skills.", {"rune runes", "runa runas", "runa runas", "rune runes"}},
};

static const GlossaryTerm* glossaryWord(std::string word) {
    const auto start = word.find_first_not_of("0123456789+-([");
    if (start == std::string::npos) return nullptr;
    word = word.substr(start, word.find_last_not_of(".,:;!?)]%") - start + 1);
    auto normalized = sf::String::fromUtf8(word.begin(), word.end());
    for (std::size_t i = 0; i < normalized.getSize(); ++i) {
        auto& c = normalized[i];
        if ((c >= 'A' && c <= 'Z') || (c >= 0xc0 && c <= 0xde && c != 0xd7)) c += 32;
    }
    const auto utf = normalized.toUtf8();
    std::string_view lower(reinterpret_cast<const char*>(utf.data()), utf.size());
    if (g_lang == LANG_FR) {
        if (const auto apostrophe = lower.rfind('\''); apostrophe != std::string_view::npos)
            lower.remove_prefix(apostrophe + 1);
        else if (const auto apostrophe = lower.rfind("’"); apostrophe != std::string_view::npos)
            lower.remove_prefix(apostrophe + std::string_view("’").size());
    }
    for (const auto& term : UI_GLOSSARY) {
        const auto forms = term.forms[g_lang];
        for (std::size_t i = 0; i < forms.size();) {
            const auto end = std::min(forms.find(' ', i), forms.size());
            if (forms.substr(i, end - i) == lower) return &term;
            i = end + 1;
        }
    }
    return nullptr;
}

// Draw the paragraph with clickable-looking underlines. Mouse points to a specific
// word; keyboard and controller focus explain the first keyword in that widget.
static const GlossaryTerm* drawGlossary(sf::RenderTarget& target, const std::string& text,
                                       sf::FloatRect box, unsigned size, sf::Vector2f pointer, bool focus) {
    while (size > 9 && wrappedLines(text, size, box.width) * (size + 2.f) > box.height) --size;
    const float lineHeight = size + 2.f;
    const float space = textWidth("a a", size) - textWidth("aa", size);
    float x = box.left, y = box.top;
    const GlossaryTerm* first = nullptr;
    const GlossaryTerm* hovered = nullptr;
    for (std::size_t i = 0; i < text.size();) {
        const auto end = std::min(text.find(' ', i), text.size());
        const auto word = text.substr(i, end - i);
        i = end + 1;
        if (word.empty()) continue;
        const float w = textWidth(word, size);
        if (x > box.left && x + w > box.left + box.width) { x = box.left; y += lineHeight; }
        if (y + lineHeight > box.top + box.height) break;
        const auto* term = glossaryWord(word);
        const auto color = term ? sf::Color(255, 218, 147) : UI_HELP_COLOR;
        drawText(target, word, x, y, size, color);
        if (term) {
            target.draw(seg({x, y + size + 1.f}, {x + w, y + size + 1.f}, 1.f, color));
            if (!first) first = term;
            if (sf::FloatRect(x, y, w, lineHeight).contains(pointer)) hovered = term;
        }
        x += w + space;
    }
    return hovered ? hovered : focus ? first : nullptr;
}

static std::string glossaryExplanation(const GlossaryTerm& term) {
    return std::string(T(term.label)) + " · " + T(term.definition);
}
