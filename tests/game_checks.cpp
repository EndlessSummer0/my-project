// Run on Linux with SFML 2.6 and an X11 display (Xvfb also works).
#include "../src/persist.hpp"
#include <cassert>
#include <iostream>

void checkOptions(Game& game, bool fullscreen) {
    game.createWindow(fullscreen);
    game.state = State::Options;
    game.layoutWidgets();
    auto click = [&](sf::Vector2f pos) {
        const auto pixel = game.window.mapCoordsToPixel(pos, game.gameView);
        sf::Event event{};
        event.type = sf::Event::MouseButtonPressed;
        event.mouseButton = {sf::Mouse::Left, pixel.x, pixel.y};
        game.handleEvent(event);
    };
    auto center = [](const sf::FloatRect& r) {
        return sf::Vector2f{r.left + r.width / 2.f, r.top + r.height / 2.f};
    };
    game.settings.speed = 1;
    const auto row = optionRow(3);
    click({row.left + 5.f, row.top + 15.f});
    assert(game.settings.speed == 1);
    click(center(optionArrow(3, -1)));
    assert(game.settings.speed == 0);
    click(center(optionArrow(3, 1)));
    assert(game.settings.speed == 1);
    game.onNav(1, 0);
    assert(game.settings.speed == 2);
    const int language = game.settings.lang;
    const bool shake = game.settings.shake;
    game.settings.music = game.settings.sfx = 50;
    click(center(optionArrow(0, 1)));
    click(center(optionArrow(1, -1)));
    click(center(optionArrow(2, 1)));
    click(center(optionArrow(4, 1)));
    click(center(optionArrow(5, 1)));
    game.loadSettings();
    assert(game.settings.speed == 2);
    assert(game.settings.lang == (language + 1) % LANG_COUNT);
    assert(game.settings.music == 40 && game.settings.sfx == 60);
    assert(game.settings.shake != shake && game.settings.fullscreen != fullscreen);
}

int main() {
    auto prefix = (fs::temp_directory_path() / "dungeon-game-checks.XXXXXX").string();
    if (!mkdtemp(prefix.data()) || setenv("XDG_DATA_HOME", prefix.c_str(), 1) != 0) {
        std::cerr << "Could not isolate the game's test saves.\n";
        return 1;
    }
    assert(loadFont());
    Game game;
    for (int k = 0; k < ENEMY_KINDS; ++k)
        assert(g_art.monsterPic(static_cast<EnemyKind>(k)));
    assert(g_art.monsterPic(EnemyKind::Dragon) != g_art.monsterPic(EnemyKind::Queen));
    checkOptions(game, false);
    checkOptions(game, true);

    game.difficulty = ESCALATION_DIFFICULTY;
    for (int mode : {0, 1}) {
        game.mode = mode;
        game.newRun(ClassType::Swordsman);
        assert(game.roomEntryKills == 0);
        const auto base = game.makeEnemy(EnemyKind::Dragon, false, ELITE_NONE);
        for (int kills : {1, 5, 10, 20, 50, 100, 180, 200, 500, 1000, 2000}) {
            game.roomEntryKills = kills;
            const auto dragon = game.makeEnemy(EnemyKind::Dragon, false, ELITE_NONE);
            const double mult = 1.0 + kills * 0.05;
            assert(std::abs(dragon.maxHp - base.maxHp * mult) <= 0.500001);
            assert(std::abs(dragon.atk - base.atk * mult) <= 0.500001);
            assert(std::abs(dragon.def - base.def * mult) <= 0.500001);
            assert(std::abs(dragon.mr - base.mr * mult) <= 0.500001);
        }
        game.hero.kills = 5;
        game.beginNode(NodeType::Fight, 0);
        const int originalHp = game.mobs.back().squad.front().maxHp;
        game.battleMob = 0;
        game.onFoeDeath(0, 0.f);
        game.onFoeDeath(0, 0.f);
        assert(game.hero.kills == 6);
        assert(game.mobs.back().squad.front().maxHp == originalHp);
        game.saveRun();
        assert(game.loadRun());
        assert(game.hero.kills == 6 && game.roomEntryKills == 5);
        assert(!game.mobs.front().squad.front().alive);
        assert(game.mobs.back().squad.front().maxHp == originalHp);
        game.beginNode(NodeType::Fight, 0);
        assert(game.roomEntryKills == 6);
    }

    game.difficulty = 2;
    game.newRun(ClassType::Paladin);
    {
        // A pre-update save lacks the new room-entry field.
        const auto file = dataDir() / SAVE_FILE;
        std::ifstream in(file);
        std::ostringstream oldSave;
        for (std::string line; std::getline(in, line);)
            if (line.rfind("roomEntryKills ", 0) != 0) oldSave << line << '\n';
        in.close();
        std::ofstream out(file);
        out << oldSave.str();
    }
    assert(game.loadRun() && game.difficulty == 2 && game.hero.cls == ClassType::Paladin);

    for (int cls = 0; cls < CLASS_COUNT; ++cls) {
        int wipes = 0;
        const auto type = static_cast<ClassType>(cls);
        game.newRun(type);
        for (int frame = 0; frame < WALK_FRAMES; ++frame) {
            assert(g_art.walkPic(type, frame));
            assert(g_art.stepPic(type, frame));
        }
        for (int pose = HF_ATTACK; pose < HERO_FRAMES; ++pose)
            for (int frame = 0; frame < POSE_INBETWEENS; ++frame)
                assert(g_art.transitionPic(type, pose, frame));
        if (cls > 0) assert(!g_art.stepPic(static_cast<ClassType>(cls - 1), 0));
        const Hero startingHero = game.hero;
        for (unsigned trial = 0; trial < 100; ++trial) {
            game.hero = startingHero;
            game.clearEffects();
            rng.seed(trial);
            game.battleMob = 0;
            game.foes().assign(3, game.makeEnemy(EnemyKind::Slime, true, ELITE_NONE));
            game.targetIdx = 0;
            game.hero.firstHit = true;
            assert(game.useSkill(0));
            if (std::all_of(game.foes().begin(), game.foes().end(), [](const Enemy& foe) { return foe.hp <= 0; }))
                ++wipes;
        }
        assert(wipes == 0);
    }

    game.newRun(ClassType::Berserker);
    game.battleMob = 0;
    game.targetIdx = 0;
    game.hero.perk[0] = 0;
    game.hero.perk[1] = 0;
    game.hero.hp = game.hero.maxHp / 2;
    const int before = game.hero.hp;
    game.hero.atk = 500;
    game.foes().assign(3, game.makeEnemy(EnemyKind::Golem, false, ELITE_NONE));
    assert(game.useSkill(0));
    assert(game.hero.hp <= before - game.hero.maxHp / 10 + game.hero.maxHp / 5);

    for (int difficulty = 0; difficulty < DIFFICULTY_COUNT; ++difficulty) {
        game.difficulty = difficulty;
        game.newRun(ClassType::Paladin);
        game.battleMob = 0;
        game.foes().assign(2, game.makeEnemy(EnemyKind::Shaman, false, ELITE_NONE));
        for (unsigned seed = 0; seed < 30; ++seed) {
            rng.seed(seed);
            game.chooseIntent(0);
            game.chooseIntent(1);
            assert(game.foes()[0].intent != Intent::Heal && game.foes()[1].intent != Intent::Heal);
        }
        auto& lead = game.foes()[0];
        lead = game.makeEnemy(EnemyKind::Dragon, false, ELITE_NONE);
        lead.hp = lead.maxHp / 2;
        game.chooseIntent(0);
        assert(lead.intent == Intent::Fly);
        game.enemyAct(0);
        game.chooseIntent(0);
        assert(lead.phase2 && lead.intent != Intent::Fly);
    }

    for (int speed = 0; speed < 3; ++speed) {
        game.newRun(ClassType::Swordsman);
        game.startBattle(0);
        game.battleIntro = 0.f;
        game.settings.speed = speed;
        game.foes().assign(1, game.makeEnemy(EnemyKind::Demon, false, ELITE_NONE));
        game.foes()[0].intent = Intent::Fire;
        game.hero.dodge = 0;
        game.actQueue = {0};
        game.actTimer = 0.01f;
        const int hp = game.hero.hp;
        game.updateBattle(0.02f);
        assert(game.hero.hp == hp && game.pendingEnemyImpact == 0);
        const float travel = game.actTimer;
        game.updateBattle(travel / 2.f);
        assert(game.hero.hp == hp);
        game.updateBattle(travel / 2.f + 0.001f);
        assert(game.hero.hp < hp && game.pendingEnemyImpact == -1);
        assert(game.foes()[0].turn == 1);
    }

    rng.seed(41);
    for (int depth : {0, 6, 12, 120}) {
        for (int bonus : {0, 25}) {
            int legendary = 0;
            for (int i = 0; i < 100000; ++i) legendary += rollRarity(depth, bonus) == R_LEGEND;
            const int percent = std::min(5, 1 + depth / 6 + (bonus > 0 ? 2 : 0));
            assert(std::abs(legendary - percent * 1000) < 300);
            std::cout << "Loot depth " << depth << ", bonus " << bonus << ": " << legendary / 1000.0 << "% legendary\n";
        }
    }
    game.window.close();
    fs::remove_all(prefix);
    std::cout << "Game checks passed\n";
}
