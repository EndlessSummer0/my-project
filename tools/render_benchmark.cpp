// Linux benchmark. Link the game's SFML libraries and libGL.
// Run with an isolated XDG_DATA_HOME and identical display settings.
#include "../src/persist.hpp"
extern "C" void glFinish();
extern "C" const unsigned char* glGetString(unsigned int name);
constexpr unsigned int GL_RENDERER = 0x1F01;

long memoryKiB(const char* field) {
    std::ifstream status("/proc/self/status");
    std::string line;
    while (std::getline(status, line))
        if (line.rfind(field, 0) == 0) return std::stol(line.substr(std::string_view(field).size()));
    return -1;
}

// Bytes of every texture the game holds right now (RGBA, plus a third for mipmaps where they are made).
std::size_t textureBytes(int* count = nullptr) {
    std::size_t bytes = 0;
    int n = 0;
    const auto add = [&](const ArtPic& pic, bool mip = true) {
        if (!pic.ok) return;
        const auto size = pic.tex.getSize();
        const std::size_t raw = static_cast<std::size_t>(size.x) * size.y * 4;
        bytes += mip ? raw * 4 / 3 : raw;
        ++n;
    };
    const auto addAll = [&](const auto& list, bool mip = true) { for (const auto& pic : list) add(pic, mip); };
    addAll(g_art.awakened);
    for (const auto& row : g_art.hero) addAll(row);
    for (const auto& row : g_art.walk) addAll(row);
    for (const auto& row : g_art.step) addAll(row);
    for (const auto& cls : g_art.transition) for (const auto& row : cls) addAll(row);
    for (const auto& row : g_art.enemyAwakened) addAll(row);
    addAll(g_art.monster);
    for (const auto& row : g_art.monPose) addAll(row);
    addAll(g_art.prop); addAll(g_art.smith);
    addAll(g_art.fireMotion.frames); addAll(g_art.smithMotion.frames);
    addAll(g_art.icon); addAll(g_art.node); addAll(g_art.fx);
    addAll(g_art.bg, false);
    add(g_art.portrait);
    add(g_art.badgeEscalation);
    addAll(g_art.skinPose);
    addAll(g_art.skinWalk);
    addAll(g_art.monSkinIdle);
    for (const auto& [name, entry] : g_art.lazy) add(entry.art, name.rfind("bg_",0) != 0);
    if (count) *count = n;
    return bytes;
}

int main() {
    sf::Clock startup;
    if (!loadFont()) return 1;
    Game game;
    game.createWindow(false);
    game.window.setVerticalSyncEnabled(false);
    game.window.setFramerateLimit(0);
    const auto frame = [&] {
        game.time += 1.f / 60.f;
        game.fade = 0.f;
        game.layoutWidgets();
        game.draw();
        glFinish();
    };
    frame();
    std::cout << "startup_ms," << startup.getElapsedTime().asMilliseconds() << '\n';
    const auto resolution = game.window.getSize();
    std::cout << "window," << resolution.x << 'x' << resolution.y << ",vsync off,uncapped\n";
    std::cout << "renderer," << glGetString(GL_RENDERER) << '\n';
    std::cout << "scene,rss_kib,hwm_kib,p50_ms,p95_ms,p99_ms,walk_textures,walk_rgba_bytes,textures,texture_mib\n";
    const auto print = [&](const char* scene, std::vector<float>& times) {
        std::sort(times.begin(), times.end());
        const auto at = [&](double q) { return times[std::min(times.size() - 1, static_cast<std::size_t>(q * times.size()))]; };
        int count = 0;
        const double mib = textureBytes(&count) / 1048576.0;
        std::cout << scene << ',' << memoryKiB("VmRSS:") << ',' << memoryKiB("VmHWM:") << ',' << at(0.5) << ',' << at(0.95)
                  << ',' << at(0.99) << ",,," << count << ',' << mib << std::endl;
    };
    // Frames that also run the game's update, so effects and AI move as they do in play.
    // Plays the invasion until it ends (results screen frames are not counted). In Command,
    // every defender turn is answered with a plain attack, as a player clicking would.
    const auto invade = [&](const char* scene, bool command) {
        std::vector<float> times;
        for (int i = 0; i < 20000 && game.king.phase == KingPhase::Invasion; ++i) {
            sf::Clock timer;
            if (command && game.kingWaiting()) game.kingCommand(false);
            game.update(1.f / 60.f);
            frame();
            times.push_back(timer.getElapsedTime().asMicroseconds() / 1000.f);
        }
        print(scene, times);
        std::cout << scene << "_frames," << times.size() << ",groups," << game.king.group + 1 << '\n';
    };
    // Time each drawing layer on its own (glFinish after each), averaged over 60 frames.
    const auto layers = [&](const char* scene) {
        double bg = 0, world = 0, lights = 0, parts = 0, hud = 0, total = 0;
        for (int i = 0; i < 60; ++i) {
            game.time += 1.f / 60.f;
            game.layoutWidgets();
            game.window.clear();
            sf::Clock all, step;
            const auto lap = [&](double& slot) { glFinish(); slot += step.restart().asMicroseconds() / 1000.0; };
            game.window.setView(game.shakenView());
            game.drawWallMargins(0.75f);
            sf::Sprite back(game.bgTex.getTexture());
            back.setScale(1.f / BG_SCALE, 1.f / BG_SCALE);
            game.window.draw(back);
            game.drawDoor();
            lap(bg);
            game.drawParticles(game.particles, false);
            game.drawParticles(game.ambient, false);
            lap(parts);
            game.drawWorld();
            lap(world);
            game.renderLights(false);
            for (int t = 0; t < static_cast<int>(game.torches.size()); ++t) game.drawFlame(game.torches[t], game.torchFlicker(t));
            lap(lights);
            game.drawParticles(game.ambient, true);
            game.drawParticles(game.particles, true);
            game.drawTexts();
            lap(parts);
            game.window.setView(game.gameView);
            game.drawHUD();
            lap(hud);
            total += all.getElapsedTime().asMicroseconds() / 1000.0;
            game.window.display();
        }
        std::cout << "layers_" << scene << ",background," << bg / 60 << ",world_sprites," << world / 60 << ",lights," << lights / 60
                  << ",particles_text," << parts / 60 << ",hud," << hud / 60 << ",total," << total / 60 << '\n';
    };
    const auto sample = [&](const char* scene) {
        for (int i = 0; i < 20; ++i) frame();
        std::array<float, 120> times{};
        for (float& elapsed : times) {
            sf::Clock timer;
            frame();
            elapsed = timer.getElapsedTime().asMicroseconds() / 1000.f;
        }
        std::sort(times.begin(), times.end());
        std::size_t walkCount = 0, walkBytes = 0;
        for (const auto& frames : g_art.walk)
            for (const auto& pic : frames)
                if (pic.ok) {
                    const auto size = pic.tex.getSize();
                    ++walkCount;
                    walkBytes += static_cast<std::size_t>(size.x) * size.y * 4;
                }
        std::cout << scene << ',' << memoryKiB("VmRSS:") << ',' << memoryKiB("VmHWM:")
                  << ',' << times[59] << ',' << times[113] << ',' << times[118] << ',' << walkCount << ',' << walkBytes;
        int count = 0;
        const double mib = textureBytes(&count) / 1048576.0;
        std::cout << ',' << count << ',' << mib << std::endl;
    };
    const char* captureDir = std::getenv("DQ_RENDER_CAPTURES");
    if (!captureDir) {
        sample("menu");
        game.activate(W_HOME_HEROES);
        game.focusId = W_CLASS;
        sample("selection");
        game.newRun(ClassType::Swordsman);
        game.runSeed = 71517;
        game.loadRoom();
        game.mobs[0].squad = {game.makeEnemy(EnemyKind::Slime, false, ELITE_NONE),
                             game.makeEnemy(EnemyKind::Bat, true, ELITE_NONE),
                             game.makeEnemy(EnemyKind::Skeleton, true, ELITE_NONE)};
        sample("exploration");
        layers("exploration");
        {   // room to room: building the next room, background and light map
            std::vector<float> times;
            for (int i = 0; i < 12; ++i) {
                sf::Clock timer;
                ++game.depth;
                game.loadRoom();
                frame();
                times.push_back(timer.getElapsedTime().asMicroseconds() / 1000.f);
            }
            print("room_transition", times);
            game.depth = 1;
            game.loadRoom();
        }
        game.nodeType = NodeType::Rest;
        game.loadRoom();
        sample("rest_room");
        layers("rest_room");
        game.state = State::Rest;
        sample("rest_cards");
        game.state = State::Blacksmith;
        sample("blacksmith");
        game.state = State::Exploring;
        game.nodeType = NodeType::Fight;
        game.loadRoom();
        game.mobs[0].squad = {game.makeEnemy(EnemyKind::Slime, false, ELITE_NONE),
                             game.makeEnemy(EnemyKind::Bat, true, ELITE_NONE),
                             game.makeEnemy(EnemyKind::Skeleton, true, ELITE_NONE)};
        {   // the first battle: start, the battle painting, then the first frame (fonts, light map, poses)
            sf::Clock timer;
            game.startBattle(0);
            const float start = timer.restart().asMicroseconds() / 1000.f;
            g_art.bgPic(static_cast<int>(game.theme));
            glFinish();
            const float painting = timer.restart().asMicroseconds() / 1000.f;
            frame();
            const float first = timer.restart().asMicroseconds() / 1000.f;
            frame();
            const float second = timer.restart().asMicroseconds() / 1000.f;
            std::cout << "battle_load_ms,start," << start << ",background_painting," << painting << ",first_frame," << first
                      << ",second_frame," << second << '\n';
        }
        game.battleIntro = game.flashWhite = 0.f;
        sample("battle");
        {   // battle layers: the stage (background, fighters, effects) and the HUD
            double stage = 0, hud = 0;
            for (int i = 0; i < 60; ++i) {
                game.time += 1.f / 60.f;
                game.layoutWidgets();
                game.window.clear();
                sf::Clock step;
                game.drawBattleStage();
                glFinish();
                stage += step.restart().asMicroseconds() / 1000.0;
                game.window.setView(game.gameView);
                game.drawHUD();
                glFinish();
                hud += step.restart().asMicroseconds() / 1000.0;
                game.window.display();
            }
            std::cout << "layers_battle,stage," << stage / 60 << ",hud," << hud / 60 << '\n';
        }
        {   // a busy turn: every foe hit, bursts of particles, the hero attacking
            std::vector<float> times;
            for (int i = 0; i < 240; ++i) {
                if (i % 30 == 0)
                    for (int j = 0; j < game.foeCount(); ++j) {
                        game.hitFx(j, 12.f, 0.f, true);
                        game.burst(game.foeBase(j), 40, sf::Color(255, 140, 40), 20.f, 90.f, 2.f, 4.f, 0.8f, -60.f, true);
                    }
                sf::Clock timer;
                game.updateEffects(1.f / 60.f);
                frame();
                times.push_back(timer.getElapsedTime().asMicroseconds() / 1000.f);
            }
            print("battle_effects", times);
        }
        game.returnToMenu();
        game.openKing();
        game.newKing();
        game.king.seed = 71517;
        game.kingSelected = KING_THRONE;
        game.kingRecruit(0);
        game.king.command = true;
        game.startInvasion();
        game.king.room = KING_THRONE;
        game.enterKingRoom();
        sample("command");
        game.king.command = false;
        sample("watch");
        // A long invasion (three hero groups) at 4x speed, once in Watch and once in Command.
        for (const bool command : {false, true}) {
            game.returnToMenu();
            game.openKing();
            game.newKing();
            game.king.seed = 71517;
            game.king.dp = 2000;
            game.kingSelected = KING_THRONE;
            for (int r = 0; r < 3; ++r) game.kingRecruit(r);
            game.king.serial = 13;
            game.king.command = command;
            game.king.speed = 4;
            game.startInvasion();
            invade(command ? "king_invasion_command" : "king_invasion_watch", command);
        }

        game.returnToMenu();
        game.kingActive = false;
        game.activate(W_HOME_HEROES);
        game.heroStep = Game::HS_BAR;
        game.profile.barUnlocked = true;
        game.profile.bartender = 2;
        game.profile.mercMet = 0xf;
        game.barPlace = 0;
        game.frontMenu = false;
        sample("tavern_four_guests");
        game.profile.bestiary.fill(1);
        game.barPlace = 3;
        sample("tavern_trophies");

        if (std::getenv("DQ_RENDER_SOAK"))
            for (int cycle = 0; cycle < 24; ++cycle) {
                game.returnToMenu();
                game.activate(W_HOME_HEROES);
                game.focusId = W_CLASS;
                sample("soak_selection");
                game.newRun(static_cast<ClassType>(cycle % Art::PAINTED_HERO_COUNT));
                game.runSeed = 71517;
                game.loadRoom();
                game.startBattle(0);
                game.battleIntro = game.flashWhite = 0.f;
                sample("soak_battle");
                game.returnToMenu();
                game.openKing();
                game.newKing();
                sample("soak_king");
                std::cout << "soak_cycle," << cycle << ",rss_kib," << memoryKiB("VmRSS:") << '\n';
            }

    } else {
        game.returnToMenu();
        game.newRun(ClassType::Swordsman);
        game.runSeed = 71517;
        game.loadRoom();
        game.mobs[0].squad = {game.makeEnemy(EnemyKind::Dragon, false, ELITE_NONE)};
        game.mobs[0].squad[0].phase2 = true;
        game.startBattle(0);
        game.battleIntro = game.flashWhite = game.fade = 0.f;
        auto& dragon = game.foes()[0];
        const auto snap = [&](const char* name) {
            game.layoutWidgets();
            game.window.clear(sf::Color(18, 14, 16));
            game.window.setView(game.gameView);
            game.drawScene(game.state);
            game.drawOverlays();
            const auto size = game.window.getSize();
            sf::Texture shot;
            if (!shot.create(size.x, size.y)) return false;
            shot.update(game.window);  // read the back buffer before display() swaps it
            const bool saved = shot.copyToImage().saveToFile(
                std::string(captureDir) + '/' + name + ".png");
            game.window.display();
            return saved;
        };
        if (!snap("magma-idle")) return 1;
        dragon.actionMotion = 0.5f;
        dragon.actionDuration = 1.f;
        dragon.animatedIntent = Intent::Attack;
        if (!snap("magma-attack")) return 1;
        dragon.animatedIntent = Intent::Fire;
        if (!snap("magma-special")) return 1;
        dragon.actionMotion = 0.f;
        dragon.knock = 4.f;
        if (!snap("magma-hurt")) return 1;
        dragon.knock = 0.f;
        dragon.death = 0.3f;
        if (!snap("magma-defeated")) return 1;
    }
    return 0;
}
