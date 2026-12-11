// Screens for the mercenary tactics: who a foe aims at, the potion target menu and a bracing mercenary.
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
int main(int, char**) {
    loadFont(); Game g; G = &g; g.muted = true; g.applySettings(); g.createWindow(false);
    g.startFromMenu(0); run(1.f);
    if (g.state == State::Map) { sf::Event ev; ev.type = sf::Event::KeyPressed; ev.key = {}; ev.key.code = sf::Keyboard::Enter; g.handleEvent(ev); run(1.f); }
    int m = 0;
    for (int i = 0; i < (int)g.mobs.size(); ++i) if (g.mobs[i].alive()) { m = i; break; }
    g.mobs[m].squad.assign(2, g.mobs[m].squad.front());
    g.mobs[m].squad[0].kind = EnemyKind::Bat; g.mobs[m].squad[1].kind = EnemyKind::Ogre;
    g.mercs[0].cls = (int)ClassType::Mage; g.mercs[1].cls = (int)ClassType::Berserker;
    for (Merc& x : g.mercs) { x.down = false; x.hp = g.mercStats(x).maxHp; x.cd = 0; }
    g.hero.cons[C_POTION] = 3;
    g.startBattle(m);
    for (auto& f : g.foes()) f.maxHp = f.hp = 900;
    run(1.6f); snap("u_aim");
    g.mercs[0].hp = g.mercStats(g.mercs[0]).maxHp / 3;
    g.itemMenu = true; g.battleAction(1); run(0.3f); snap("u_potion");
    g.potionPick = false; g.itemMenu = false;
    g.foes()[1].intent = Intent::Heavy; g.foes()[1].aim = 1; g.turnCount = 5;
    g.mercsAct(); run(0.35f); snap("u_guard");
    printf("guard %d %d\n", g.mercGuard[0], g.mercGuard[1]);
    for (auto& l : g.log) printf("  %s\n", l.c_str());
    return 0;
}
