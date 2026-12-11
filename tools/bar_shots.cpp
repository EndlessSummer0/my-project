// Screenshots of the bar with the tavern levels: main room (door), keeper (upgrade), back room, dummy, dice, armorer.
#define main game_main
#include "../dungeon_sfml.cpp"
#undef main
Game* G;
int shotN = 0;
void snap(const char* name) {
    G->draw();
    sf::Texture t; t.create(G->window.getSize().x, G->window.getSize().y); t.update(G->window);
    char buf[64]; snprintf(buf, sizeof buf, "/tmp/bar/%02d_%s.png", shotN++, name);
    t.copyToImage().saveToFile(buf);
}
void run(float sec) { for (int i = 0; i < int(sec * 60); ++i) { G->update(1.f / 60); G->layoutWidgets(); } }
void bar(int place, int act = 0) { G->state = State::Menu; G->frontMenu = false; G->heroStep = Game::HS_BAR; G->barPlace = place; G->barAct = act; G->focusId = -1; run(0.4f); }
int main() {
    loadFont(); Game g; G = &g; g.muted = true; g.applySettings(); g.createWindow(false);
    g.profile.bestStoryWin = 3; g.profile.barUnlocked = true; g.profile.bartender = 2; g.profile.blessing = 5;
    for (int i = 0; i < CLASS_COUNT; ++i) { g.profile.mercPoints[i] = (i * 3) % 13; g.profile.mercMet |= 1u << i; }
    g.profile.barLevel = 4; g.profile.barFund = 950; g.barMerc = 1;
    run(0.3f);
    bar(0); snap("main_room");
    bar(1); snap("keeper");
    bar(4); snap("back_room");
    bar(5, 0); snap("dummy");
    bar(5, 2); snap("armorer");
    bar(5, 1); g.barRollDice(1); run(0.2f); snap("dice");
    g.profile.barLevel = 2; bar(4); snap("back_room_l2");
    bar(2); snap("merc_screen");
    return 0;
}
