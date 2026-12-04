#define main game_main
#include "/home/user/my-project/dungeon_sfml.cpp"
#undef main
Game* G;
void snap(const char* name) {
    G->draw();
    sf::Texture t; t.create(G->window.getSize().x, G->window.getSize().y); t.update(G->window);
    t.copyToImage().saveToFile(std::string("/tmp/shots/") + name + ".png");
}
void run(float sec) { for (int i = 0; i < int(sec * 60); ++i) { G->update(1.f / 60); G->layoutWidgets(); } }
int main(int argc, char** argv) {
    loadFont(); Game g; G = &g; g.muted = true; g.applySettings(); g.createWindow(false);
    int cls = argc > 1 ? atoi(argv[1]) : 0;
    run(0.5f); snap("menu");
    g.startFromMenu(cls); run(1.f);
    if (g.state == State::Map) { snap("map"); sf::Event ev; ev.type = sf::Event::KeyPressed; ev.key = {}; ev.key.code = sf::Keyboard::Enter; g.handleEvent(ev); run(1.f); }
    // walk the hero a bit
    g.target = g.hero.pos + sf::Vector2f(120, 30); g.hasTarget = true;
    for (int i = 0; i < 20; ++i) { g.update(1.f/60); }
    snap("explore");
    int m = 0;
    for (int i = 0; i < (int)g.mobs.size(); ++i) if (g.mobs[i].alive()) { m = i; break; }
    if (argc > 2) { // force a given monster lineup
        for (auto& e : g.mobs[m].squad) e.kind = static_cast<EnemyKind>(atoi(argv[2]));
    }
    g.startBattle(m); run(1.5f); snap("battle");
    g.basicAttack(); run(0.15f); snap("attack");
    run(2.5f);
    if (!g.busy()) { g.useSkill(0); run(0.2f); snap("skill"); }
    run(3.f); snap("after");
    g.openMap(); run(0.5f); snap("map");
    if (g.shopItems.empty()) { for (int i = 0; i < 3; ++i) g.shopItems.push_back(genItem(i, 2, 1, g.hero.cls)); }
    g.hero.cons[C_BOMB] = 2;
    Prop pr{PROP_MERCHANT, g.hero.pos, false}; g.touchProp(pr); g.layoutWidgets(); run(0.2f); snap("shop");
    return 0;
}
