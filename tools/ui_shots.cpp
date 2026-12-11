// Takes a screenshot of every main screen (front menu, Heroes hub and its steps, the bar, records, options,
// character sheet, map, shop, campfire, battle, Demon King) into /tmp/ui/ for an interface review.
#define main game_main
#include "../dungeon_sfml.cpp"
#undef main
Game* G;
std::filesystem::path outputDir = "/tmp/ui";
int shotN = 0;
void snap(const char* name) {
    G->draw();
    sf::Texture t; t.create(G->window.getSize().x, G->window.getSize().y); t.update(G->window);
    char buf[64]; snprintf(buf, sizeof buf, "%02d_%s.png", shotN++, name);
    if (!t.copyToImage().saveToFile((outputDir / buf).string())) std::exit(1);
}
void run(float sec) { for (int i = 0; i < int(sec * 60); ++i) { G->update(1.f / 60); G->layoutWidgets(); } }
void heroes(int step) { G->state = State::Menu; G->frontMenu = false; G->heroStep = step; G->focusId = -1; run(0.4f); }
int main(int argc, char** argv) {
    if (!loadFont()) return 1;
    if (argc > 1) outputDir = argv[1];
    std::filesystem::create_directories(outputDir);
    Game g; G = &g;
    g.settings.lang = argc > 2 ? std::clamp(std::atoi(argv[2]), 0, LANG_COUNT - 1) : LANG_EN;
    g.muted = true; g.applySettings(); g.createWindow(false);
    rng.seed(424242);
    g.profile.bestStoryWin = 3; g.profile.barUnlocked = true; g.profile.bartender = 2; g.profile.blessing = 800; g.profile.blessingEarned = 900;
    for (int i = 0; i < CLASS_COUNT; ++i) { g.profile.mercPoints[i] = (i * 3) % 13; g.profile.mercMet |= 1u << i; }
    g.profile.awakened = 0b101; g.profile.curseCleared = 3;
    run(0.5f); snap("front_menu");
    heroes(Game::HS_HUB); snap("heroes_hub");
    g.mode = 0; heroes(Game::HS_MODE); snap("mode");
    heroes(Game::HS_DIFF); g.focusId = W_HH_DIFF + 1; snap("difficulty");
    g.menuClass = 3; heroes(Game::HS_HERO); snap("hero_select");
    g.awakenClass = 0; heroes(Game::HS_AWAKEN); snap("awakening");
    heroes(Game::HS_UPGRADE); snap("upgrades");
    heroes(Game::HS_SKINS); snap("skins");
    heroes(Game::HS_SECRET); snap("secret_heroes");
    g.barPlace = 0; heroes(Game::HS_BAR); snap("bar_room");
    g.barPlace = 1; heroes(Game::HS_BAR); snap("bar_keeper");
    g.barPlace = 2; g.barStash = false; g.barMerc = 1; heroes(Game::HS_BAR); snap("bar_merc");
    g.barPlace = 3; heroes(Game::HS_BAR); snap("bar_trophies");
    g.barPlace = 0; g.state = State::Menu;
    g.frontMenu = true; g.openOptions(State::Menu); run(0.3f); snap("options");
    g.state = State::Records; for (int p = 0; p < REC_PAGES; ++p) { g.recPage = p; run(0.3f); char n[32]; snprintf(n, sizeof n, "records_%d", p); snap(n); }
    g.openMedals(false, false); run(0.3f); snap("medals");
    g.state = State::Menu; g.frontMenu = false; g.heroStep = Game::HS_HERO; g.menuClass = 0; g.startFromMenu(0); run(1.f);
    if (g.state == State::Map) { snap("map"); sf::Event ev; ev.type = sf::Event::KeyPressed; ev.key = {}; ev.key.code = sf::Keyboard::Enter; g.handleEvent(ev); run(1.f); }
    snap("explore");
    g.openCharacter(false); run(0.3f); snap("character");
    g.state = State::Exploring; run(0.2f);
    if (g.shopItems.empty()) for (int i = 0; i < 3; ++i) g.shopItems.push_back(genItem(i, 2, 1, g.hero.cls));
    Prop pr{PROP_MERCHANT, g.hero.pos, false}; g.touchProp(pr); g.layoutWidgets(); run(0.3f); snap("shop");
    g.state = State::Rest; run(0.3f); snap("campfire");
    g.state = State::PerkChoice; g.perkTier = 0; g.focusId = W_PERK;
    g.keyboardNav = true; run(0.3f); snap("perk_choice");
    g.keyboardNav = false;
    g.state = State::Exploring; run(0.2f);
    int m = 0; for (int i = 0; i < (int)g.mobs.size(); ++i) if (g.mobs[i].alive()) { m = i; break; }
    g.startBattle(m); run(1.5f); g.focusId = W_ACT + 1; snap("battle");
    g.turnCount = g.firstSkillTurn() - 1;
    g.keyboardNav = true; g.focusId = W_ACT + 1; run(0.3f); snap("skill_ready");
    g.openKing(); run(0.4f); snap("king_entry");
    return 0;
}
