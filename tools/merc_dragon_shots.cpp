// Screenshots of a mercenary fighting and of the dragon's breath (Fire and Magma).
#define main game_main
#include "../dungeon_sfml.cpp"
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
    g.startFromMenu(0); run(1.f);
    if (g.state == State::Map) { sf::Event ev; ev.type = sf::Event::KeyPressed; ev.key = {}; ev.key.code = sf::Keyboard::Enter; g.handleEvent(ev); run(1.f); }
    int m = 0;
    for (int i = 0; i < (int)g.mobs.size(); ++i) if (g.mobs[i].alive()) { m = i; break; }
    for (auto& e : g.mobs[m].squad) e.kind = EnemyKind::Dragon;
    g.mercs[0].cls = 1; g.mercs[0].down = false; g.mercs[0].hp = g.mercStats(g.mercs[0]).maxHp; g.mercs[0].cd = 0;
    g.startBattle(m); g.foes()[0].maxHp = g.foes()[0].hp = 400; run(1.5f); snap("m_battle");
    const int hp0 = g.foes()[0].hp;
    g.battleAction(1); run(0.75f); snap("m_attack"); run(0.1f); snap("m_attack2"); run(2.f);
    printf("dragon hp %d -> %d, log lines:\n", hp0, g.foes()[0].hp);
    for (auto& l : g.log) printf("  %s\n", l.c_str());
    g.foes()[0].intent = Intent::Heavy; g.enemyAct(0, false); { const float D = g.foes()[0].actionDuration; run(0.06f * 0 + 0.06f); snap("m_fire_a"); run(0.12f * D); snap("m_fire"); run(0.7f * D); snap("m_fire_end"); run(0.2f); snap("m_fire_gone"); }
    fprintf(stderr, "state %d foes %d result %d\n", (int)g.state, (int)g.foeCount(), (int)g.result); if (g.foeCount() == 0 || g.state != State::Battle) return 3; g.foes()[0].phase2 = true; fprintf(stderr, "foePos %f %f scale %f\n", g.foePos(0).x, g.foePos(0).y, g.foeScale(0)); run(1.f); g.foes()[0].intent = Intent::Heavy; g.enemyAct(0, false); { const float D = g.foes()[0].actionDuration; run(0.06f); snap("g_a"); run(0.12f * D); snap("g_b"); run(0.35f * D); snap("g_c"); run(0.35f * D); snap("g_d"); run(0.3f); snap("g_e"); }
    return 0;
}
