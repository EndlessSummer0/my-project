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
    std::cout << "scene,rss_kib,hwm_kib,p50_ms,p95_ms,p99_ms,walk_textures,walk_rgba_bytes\n";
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
                  << ',' << times[59] << ',' << times[113] << ',' << times[118] << ',' << walkCount << ',' << walkBytes << std::endl;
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
        game.startBattle(0);
        game.battleIntro = game.flashWhite = 0.f;
        sample("battle");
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
}
