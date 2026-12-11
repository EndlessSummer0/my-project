// Two mercenaries at once: melee lunge + a ranged one. Frames at fixed times after the hero's action.
#define main game_main
#include "../dungeon_sfml.cpp"
#undef main
Game* G;
void snap(const char* name) {
    G->draw();
    sf::Texture t; t.create(G->window.getSize().x, G->window.getSize().y); t.update(G->window);
    t.copyToImage().saveToFile(std::string("/tmp/shots/") + name + ".png");
}
void run(float sec) { for (int i = 0; i < int(sec * 60 + 0.5f); ++i) { G->update(1.f / 60); G->layoutWidgets(); } }
int main(int argc, char** argv) {
    const int c0 = argc > 1 ? atoi(argv[1]) : 0, c1 = argc > 2 ? atoi(argv[2]) : 1;   // class ids of mercenary 0 and 1
    const char* tag = argc > 3 ? argv[3] : "d";
    loadFont(); Game g; G = &g; g.muted = true; g.applySettings(); g.createWindow(false);
    g.startFromMenu(0); run(1.f);
    if (g.state == State::Map) { sf::Event ev; ev.type = sf::Event::KeyPressed; ev.key = {}; ev.key.code = sf::Keyboard::Enter; g.handleEvent(ev); run(1.f); }
    int m = 0;
    for (int i = 0; i < (int)g.mobs.size(); ++i) if (g.mobs[i].alive()) { m = i; break; }
    for (auto& e : g.mobs[m].squad) e.kind = EnemyKind::Ogre;
    const int cl[2] = {c0, c1};
    for (int i = 0; i < 2; ++i) { g.mercs[i].cls = cl[i]; g.mercs[i].down = false; g.mercs[i].hp = g.mercStats(g.mercs[i]).maxHp; g.mercs[i].cd = 0; }
    g.startBattle(m);
    for (auto& f : g.foes()) f.maxHp = f.hp = 900;
    run(1.5f); snap((std::string(tag) + "_0").c_str());
    const int hp0 = g.foes()[0].hp;
    g.battleAction(1);
    // frames: hero swings, merc 0 lunge, merc 0 hit lands, merc 1 starts, merc 1 lunge, after
    const float t[7] = {0.2f, 0.45f, 0.62f, 0.7f, 0.85f, 1.05f, 1.3f}; float now = 0;
    for (int i = 0; i < 7; ++i) { run(t[i] - now); now = t[i]; fprintf(stderr, "t=%.2f wait %.2f %.2f lunge %.2f %.2f foeHp %d\n", now, g.mercWait[0], g.mercWait[1], g.mercLunge[0], g.mercLunge[1], g.foes()[0].hp); snap((std::string(tag) + "_" + std::to_string(i + 1)).c_str()); }
    run(2.f);
    printf("foe hp %d -> %d; mercLunge %.2f %.2f wait %.2f %.2f\n", hp0, g.foes()[0].hp, g.mercLunge[0], g.mercLunge[1], g.mercWait[0], g.mercWait[1]);
    for (auto& l : g.log) printf("  %s\n", l.c_str());
    return 0;
}
