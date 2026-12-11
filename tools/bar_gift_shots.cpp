// Screens for the tavern: the bartender talking about the last run, and a gift for a mercenary (4 languages).
#define main game_main
#include "../dungeon_sfml.cpp"
#undef main
Game* G;
void snap(const char* name) {
    G->draw();
    sf::Texture t; t.create(G->window.getSize().x, G->window.getSize().y); t.update(G->window);
    t.copyToImage().saveToFile(std::string("/tmp/bar/") + name + ".png");
}
void run(float sec) { for (int i = 0; i < int(sec * 60); ++i) { G->update(1.f / 60); G->layoutWidgets(); } }
void bar(int place) { G->state = State::Menu; G->frontMenu = false; G->heroStep = Game::HS_BAR; G->barPlace = place; G->focusId = -1; run(0.4f); }
int main(int argc, char** argv) {
    const int lang = argc > 1 ? atoi(argv[1]) : 0;
    loadFont(); Game g; G = &g; g.muted = true; g.applySettings(); g.createWindow(false);
    g_lang = lang;
    g.profile.bestStoryWin = 3; g.profile.barUnlocked = true; g.profile.bartender = 2;
    for (int i = 0; i < CLASS_COUNT; ++i) { g.profile.mercPoints[i] = (i * 3) % 13; g.profile.mercMet |= 1u << i; }
    g.profile.barLevel = 2; g.profile.barFund = 300; g.barMerc = 1;
    g.profile.lastRunCls = static_cast<int>(ClassType::Mage); g.profile.lastRunDepth = 13; g.profile.lastRunKiller = static_cast<int>(EnemyKind::Dragon); g.profile.lastRunSaid = false;
    run(0.3f);
    bar(0); g.barActivate(W_BAR_KEEP); run(0.3f); snap(("g_keeper" + std::to_string(lang)).c_str());
    bar(2); snap(("g_merc_before" + std::to_string(lang)).c_str());
    g.barGift(); run(0.2f); snap(("g_merc_after" + std::to_string(lang)).c_str());
    return 0;
}
