// A hero wearing a costume in a real battle: idle, then frames of skill 1 (args: class, skin, tag). /tmp/skins/b_<tag>_<n>.png
#define main game_main
#include "../dungeon_sfml.cpp"
#undef main
Game* G;
void snap(const std::string& name) {
    G->draw();
    sf::Texture t; t.create(G->window.getSize().x, G->window.getSize().y); t.update(G->window);
    t.copyToImage().saveToFile("/tmp/skins/" + name + ".png");
}
void run(float sec) { for (int i = 0; i < int(sec * 60 + 0.5f); ++i) { G->update(1.f / 60); G->layoutWidgets(); } }
int main(int argc, char** argv) {
    const int cls = argc > 1 ? atoi(argv[1]) : 7, skin = argc > 2 ? atoi(argv[2]) : 2;
    const std::string tag = argc > 3 ? argv[3] : "x";
    loadFont(); Game g; G = &g; g.muted = true; g.applySettings(); g.createWindow(false);
    g.profile.bestStoryWin = 3; g.profile.classWins = (1u << CLASS_COUNT) - 1; g.profile.skin.fill(0); g.profile.skin[cls] = skin;
    g.startFromMenu(cls); run(1.f);
    if (g.state == State::Map) { sf::Event ev; ev.type = sf::Event::KeyPressed; ev.key = {}; ev.key.code = sf::Keyboard::Enter; g.handleEvent(ev); run(1.f); }
    int m = 0;
    for (int i = 0; i < (int)g.mobs.size(); ++i) if (g.mobs[i].alive()) { m = i; break; }
    for (auto& e : g.mobs[m].squad) e.kind = EnemyKind::Ogre;
    g.startBattle(m);
    for (auto& f : g.foes()) f.maxHp = f.hp = 900;
    g.turnCount = 10; run(1.2f); snap("b_" + tag + "_0");
    g.useSkill(0);
    const float t[6] = {0.15f, 0.3f, 0.45f, 0.6f, 0.8f, 1.1f}; float now = 0;
    for (int i = 0; i < 6; ++i) { run(t[i] - now); now = t[i]; snap("b_" + tag + "_" + std::to_string(i + 1)); }
    return 0;
}
