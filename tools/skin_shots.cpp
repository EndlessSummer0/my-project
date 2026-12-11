// Screenshots of the Skins screen for every hero and costume: /tmp/skins/s_<hero>_<skin>.png (arg: language index).
#define main game_main
#include "../dungeon_sfml.cpp"
#undef main
Game* G;
void snap(const std::string& name) {
    G->draw();
    sf::Texture t; t.create(G->window.getSize().x, G->window.getSize().y); t.update(G->window);
    t.copyToImage().saveToFile("/tmp/skins/" + name + ".png");
}
void run(float sec) { for (int i = 0; i < int(sec * 60); ++i) { G->update(1.f / 60); G->layoutWidgets(); } }
int main(int argc, char** argv) {
    loadFont(); Game g; G = &g; g.muted = true; g.applySettings(); g.createWindow(false);
    g_lang = argc > 1 ? atoi(argv[1]) : 0;
    g.profile.bestStoryWin = 3; g.profile.classWins = (1u << CLASS_COUNT) - 1;
    g.state = State::Menu; g.frontMenu = false; g.heroStep = Game::HS_SKINS; g.skinsTab = 0; g.focusId = -1;
    for (int c = 0; c < 12; ++c) for (int s = 0; s < SKIN_COUNT; ++s) {
        g.profile.skin.fill(0); g.profile.skin[c] = s; g.skinsSel = c; run(0.5f);
        snap(std::string("s_") + Art::HERO_NAMES[c] + "_" + std::to_string(s));
    }
    return 0;
}
