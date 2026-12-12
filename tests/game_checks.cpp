#include <set>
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
    const bool tips = game.settings.contextTips;
    click(center(optionArrow(6, 1)));
    game.loadSettings();
    assert(game.settings.contextTips != tips);
    game.settings.contextTips = false;
    game.profile.seenTips &= ~TipReserve;
    game.contextTip(TipReserve, "Tip");
    assert(!(game.profile.seenTips & TipReserve));
    game.settings.contextTips = true;
    game.contextTip(TipReserve, "Tip");
    const auto shown = game.toasts.size();
    game.contextTip(TipReserve, "Tip");
    assert(game.toasts.size() == shown);
    game.loadProfile();
    assert(game.profile.seenTips & TipReserve);
    assert(game.settings.speed == 2);
    assert(game.settings.lang == (language + 1) % LANG_COUNT);
    assert(game.settings.music == 40 && game.settings.sfx == 60);
    assert(game.settings.shake != shake && game.settings.fullscreen != fullscreen);
}

void checkClassUnlocks(Game& game) {
    game.profile = Profile{};
    game.state = State::Menu;
    for (int cls = 0; cls < CLASS_COUNT; ++cls)
        assert(game.classUnlocked(cls) == (cls < STARTER_CLASS_COUNT));
    game.activate(W_CLASS + static_cast<int>(ClassType::Mage));
    assert(game.state == State::Menu && !game.runActive);
    game.onKey(sf::Keyboard::Num7);
    assert(game.state == State::Menu && !game.runActive);

    auto finish = [&](int difficulty, int mode, bool won) {
        game.difficulty = difficulty;
        game.mode = mode;
        game.newRun(ClassType::Swordsman);
        game.depth = QUEEN_DEPTH;
        game.finishRun(won);
        game.profile = Profile{};
        game.loadProfile();
    };
    finish(0, 0, true);
    assert(!game.classUnlocked(static_cast<int>(ClassType::Mage)));
    finish(2, 1, false);
    assert(game.profile.bestStoryWin == 0);
    finish(1, 0, true);
    for (int cls = 0; cls < CLASS_COUNT; ++cls)
        assert(game.classUnlocked(cls) == (cls < NORMAL_CLASS_END));
    finish(2, 0, false);
    assert(!game.classUnlocked(static_cast<int>(ClassType::Samurai)));
    finish(2, 0, true);
    for (int cls = 0; cls < CLASS_COUNT; ++cls)
        assert(game.classUnlocked(cls) == (cls < HARD_CLASS_END));
    finish(ESCALATION_DIFFICULTY, 1, false);
    assert(!game.classUnlocked(static_cast<int>(ClassType::Necromancer)));
    finish(ESCALATION_DIFFICULTY, 0, true);
    for (int cls = 0; cls < ORIGINAL_CLASS_COUNT; ++cls) assert(game.classUnlocked(cls));
    assert(!game.classUnlocked(static_cast<int>(ClassType::Tamer)));

    // Prior versions did not record a persistent best Story win field.
    writeFile(PROFILE_FILE, "scores 2000 12 0 1 0 6 1\n");
    game.loadProfile();
    assert(game.profile.bestStoryWin == 1);
    writeFile(PROFILE_FILE, "ach " + std::to_string(1u << ACH_HARD) + "\n");
    game.loadProfile();
    assert(game.profile.bestStoryWin == 2);
    assert(!game.classUnlocked(static_cast<int>(ClassType::Necromancer)));
    writeFile(PROFILE_FILE, "scores 3500 12 0 3 0 8 1\n");
    game.loadProfile();
    assert(game.classUnlocked(static_cast<int>(ClassType::Necromancer)));
}

void checkNewClassSkills(Game& game) {
    game.difficulty = 2;
    game.mode = 0;
    for (int cls = NORMAL_CLASS_END; cls < HARD_CLASS_END; ++cls) {
        const auto type = static_cast<ClassType>(cls);
        game.state = State::Menu;
        game.startFromMenu(cls);
        assert(game.hero.cls == type && game.state == State::Exploring);
        assert(game.loadRun() && game.hero.cls == type && game.hero.equip[SLOT_WEAPON].kind == CLASSES[cls].weapon);
        for (int frame = 0; frame < WALK_FRAMES; ++frame) {
            assert(g_art.walkPic(type, frame));
            assert(g_art.stepPic(type, frame));
        }
        for (int pose = HF_IDLE; pose < HERO_FRAMES; ++pose) {
            assert(g_art.heroPic(type, pose));
            if (pose != HF_IDLE && pose != HF_DEFEATED)   // the defeated pose has no in-betweens
                for (int frame = 0; frame < POSE_INBETWEENS; ++frame)
                    assert(g_art.transitionPic(type, pose, frame));
        }
        game.startBattle(0);
        game.foes().assign(3, game.makeEnemy(EnemyKind::Golem, false, ELITE_NONE));
        for (auto& foe : game.foes()) foe.hp = foe.maxHp = 300;
        game.targetIdx = 0;
        game.hero.crit = 0;
        assert(game.useSkill(1));
        if (type == ClassType::Samurai) assert(game.hero.nextCrit && game.hero.barrier > 0);
        if (type == ClassType::Lancer) {
            assert(game.foes()[1].hp < 300 && game.foes()[2].hp < 300);
            assert(std::any_of(game.fxs.begin(), game.fxs.end(),
                               [](const Fx& effect) { return effect.kind == FxKind::Slash; }));
        }
        const int hp = game.foes()[0].hp;
        const auto effectsBefore = game.fxs.size();
        assert(game.useSkill(0) && game.foes()[0].hp < hp);
        if (type == ClassType::Lancer) {
            const auto firstNewEffect = game.fxs.begin() + effectsBefore;
            assert(std::any_of(firstNewEffect, game.fxs.end(),
                               [](const Fx& effect) { return effect.kind == FxKind::Thrust; }));
            assert(std::none_of(firstNewEffect, game.fxs.end(),
                                [](const Fx& effect) { return effect.kind == FxKind::Slash; }));
        }
        if (type == ClassType::Samurai) assert(!game.hero.nextCrit);
        if (type == ClassType::Spellblade) {
            game.hero.mp = 0;
            game.basicAttack();
            assert(game.hero.mp == 2);
        }
    }
}

void checkOpeningSkillLock(Game& game) {
    game.difficulty = 1;
    game.mode = 0;
    game.newRun(ClassType::Mage);
    for (int skill = 0; skill < 2; ++skill) {
        game.startBattle(0);
        game.battleIntro = 0.f;
        game.foes().assign(1, game.makeEnemy(EnemyKind::Ogre, false, ELITE_NONE));
        game.foes().front().atk = 1;
        game.foes().front().cd[0] = 10;
        for (int turn = 0; turn < 2; ++turn) {
            assert(game.turnCount == turn && game.skillsLocked());
            const int mp = game.hero.mp;
            for (int choice : {2, 3}) game.battleAction(choice);
            assert(game.turnCount == turn && game.hero.mp == mp && !game.busy());
            assert(game.hero.skillCd[0] == 0 && game.hero.skillCd[1] == 0);
            game.battleAction(4);
            for (int frame = 0; frame < 120 && game.busy(); ++frame)
                game.update(1.f / 60.f);
            assert(!game.busy());
        }
        assert(game.turnCount == 2 && !game.skillsLocked());
        const int mp = game.hero.mp;
        game.battleAction(2 + skill);
        assert(game.turnCount == 3);
        assert(game.hero.mp == mp - game.info().skills[skill].cost);
        assert(game.hero.skillCd[skill] == game.info().skills[skill].cooldown);
    }
}

void checkEscalationHeroSkills(Game& game) {
    auto prepare = [&](ClassType cls) {
        game.difficulty = ESCALATION_DIFFICULTY;
        game.mode = 0;
        game.state = State::Menu;
        game.startFromMenu(static_cast<int>(cls));
        assert(game.loadRun() && game.hero.cls == cls);
        assert(game.hero.equip[SLOT_WEAPON].kind == game.info().weapon);
        for (int f = 0; f < WALK_FRAMES; ++f) {
            assert(g_art.walkPic(cls, f));
            assert(g_art.stepPic(cls, f));
        }
        for (int pose = HF_IDLE; pose < HERO_FRAMES; ++pose) {
            assert(g_art.heroPic(cls, pose));
            if (pose != HF_IDLE && pose != HF_DEFEATED)   // the defeated pose has no in-betweens
                for (int f = 0; f < POSE_INBETWEENS; ++f) assert(g_art.transitionPic(cls, pose, f));
        }
        game.startBattle(0);
        game.battleIntro = 0.f;
        game.hero.dodge = 0;
        game.foes().assign(2, game.makeEnemy(EnemyKind::Slime, false, ELITE_NONE));
        for (auto& foe : game.foes()) { foe.hp = foe.maxHp = 300; foe.atk = 1; }
        game.targetIdx = 0;
    };
    auto finishTurn = [&] {
        for (int frame = 0; frame < 160 && game.busy(); ++frame) game.update(1.f / 60.f);
        assert(!game.busy() && game.result == BattleResult::None);
    };

    prepare(ClassType::MartialArtist);
    game.battleAction(4);
    finishTurn();
    assert(game.classCombat.crane);
    game.battleAction(1);
    finishTurn();
    assert(!game.classCombat.crane && !game.skillsLocked());
    game.battleAction(3);
    assert(game.classCombat.counterReady);
    const int fistTargetHp = game.foes()[0].hp;
    assert(game.damageHero(5, false, 0, false));
    assert(!game.classCombat.counterReady && game.foes()[0].hp < fistTargetHp);

    prepare(ClassType::Necromancer);
    game.foes()[0].hp = 1;
    const int kills = game.hero.kills;
    game.battleAction(1);
    finishTurn();
    assert(game.hero.kills == kills + 1 && game.classCombat.bones == 2);
    game.battleAction(4);
    finishTurn();
    const int skeletonTargetHp = game.foes()[1].hp;
    game.battleAction(2);
    assert(game.classCombat.bones == 1 && game.classCombat.skeletonTurns == 2);
    assert(game.foes()[1].hp < skeletonTargetHp && game.hero.kills == kills + 1);
    finishTurn();
    game.battleAction(3);
    assert(game.classCombat.skeletonTurns == 0 && game.classCombat.bones == 1);
    assert(game.hero.barrier == game.hero.maxHp * 35 / 100);

    prepare(ClassType::Runesmith);
    game.battleAction(1);
    finishTurn();
    game.battleAction(4);
    finishTurn();
    assert(game.classCombat.strikeRunes == 1 && game.classCombat.guardRunes == 1);
    game.battleAction(3);
    assert(game.classCombat.guardRunes == 0 && game.hero.barrier == game.hero.maxHp / 5);
    const int mirrorTargetHp = game.foes()[0].hp;
    game.damageHero(6, false, 0, false);
    assert(game.foes()[0].hp == mirrorTargetHp - 3 && game.classCombat.mirrorPercent == 0);
    game.damageHero(6, false, 0, false);
    assert(game.foes()[0].hp == mirrorTargetHp - 3);
    finishTurn();
    game.battleAction(2);
    assert(game.classCombat.strikeRunes == 0 && game.foes()[0].hp < mirrorTargetHp - 3);
}

void checkMotionCycles(Game& game) {
    static_assert(MOTION_FRAMES == 12);
    auto checkClip = [](const MotionCycle& cycle) {
        assert(cycle.front().gesture == 0.f && cycle.back().gesture == 0.f);
        float peak = 0.f;
        for (int i = 1; i < MOTION_FRAMES - 1; ++i) {
            const auto exact = sampleMotion(cycle, i / static_cast<float>(MOTION_FRAMES - 1));
            assert(std::abs(exact.gesture - cycle[i].gesture) < 0.0001f);
            peak = std::max(peak, exact.gesture);
        }
        assert(std::abs(peak - 1.f) < 0.0001f);
    };
    for (int cls = 0; cls < CLASS_COUNT; ++cls) {
        const auto type = static_cast<ClassType>(cls);
        for (int skill = 0; skill < 2; ++skill) {
            checkClip(heroSkillMotion(type, skill));
            game.newRun(type);
            game.startBattle(0);
            game.battleIntro = 0.f;
            game.turnCount = Game::FIRST_SKILL_TURN - 1;
            game.foes().assign(1, game.makeEnemy(EnemyKind::Ogre, false, ELITE_NONE));
            game.battleAction(skill + 2);
            assert(game.heroPoseSkill && game.heroSkillIndex == skill);
        }
    }

    sf::RenderTexture art;
    assert(art.create(128, 128));
    RS transform;
    transform.transform.translate(64.f, 62.f).scale(1.6f, 1.6f);
    for (int enemy = 0; enemy < ENEMY_KINDS; ++enemy) {
        const auto kind = static_cast<EnemyKind>(enemy);
        for (int action = 0; action <= static_cast<int>(Intent::Fly); ++action)
            checkClip(enemySkillMotion(kind, static_cast<Intent>(action)));
        std::vector<unsigned long long> keys;
        for (int frame = 0; frame < MOTION_FRAMES; ++frame) {
            art.clear(sf::Color::Transparent);
            drawEnemySprite(art, transform, kind, 0.f, false, frame * (2.f * PI / MOTION_FRAMES), 1.f);
            art.display();
            const auto pixels = art.getTexture().copyToImage();
            const auto* bytes = pixels.getPixelsPtr();
            unsigned long long key = 0;
            for (unsigned i = 0; i < 128 * 128 * 4; ++i) key = key * 1099511628211ULL + bytes[i];
            assert(key != 0 && std::find(keys.begin(), keys.end(), key) == keys.end());
            keys.push_back(key);
        }
    }
}

void checkAltarBargains(Game& game) {
    game.difficulty = 1;
    game.mode = 0;
    game.newRun(ClassType::Swordsman);
    game.depth = DRAGON_DEPTH - 2;
    game.genOptions();
    assert(std::any_of(game.options.begin(), game.options.end(),
                       [](const MapNode& node) { return node.type == NodeType::Altar; }));
    game.depth = DRAGON_DEPTH - 1;
    auto enter = [&] {
        game.beginNode(NodeType::Altar, static_cast<int>(Theme::Crypt));
        game.touchProp(game.props.front());
        assert(game.state == State::Altar && game.roomClear());
        game.altarOffers = {{{BLOOD_OATH, R_RARE}, {CRIMSON_TRADE, R_RARE}, {ASHEN_TITHE, R_RARE}}};
    };
    enter();
    const int maxHp = game.hero.maxHp;
    const int originalGold = game.hero.gold;
    const int originalPotions = game.hero.cons[C_POTION];
    game.activate(W_ALTAR_LEAVE);
    assert(game.state == State::Exploring && !game.props.front().used);
    assert(game.hero.maxHp == maxHp && game.hero.gold == originalGold);
    game.touchProp(game.props.front());
    game.acceptAltarBargain(BLOOD_OATH);
    assert(game.hero.bloodOath && game.props.front().used);
    assert(game.hero.maxHp == maxHp - maxHp * BLOOD_OATH_HP_PERCENT / 100);
    assert(game.loadRun() && game.hero.bloodOath && game.props.front().used);
    assert(game.hero.maxHp == maxHp - maxHp * BLOOD_OATH_HP_PERCENT / 100);

    enter();
    assert(!game.canTakeAltarBargain(BLOOD_OATH));
    game.hero.hp = game.altarTradeHp();
    game.acceptAltarBargain(CRIMSON_TRADE);
    assert(game.state == State::Altar && !game.props.front().used && game.hero.gold == originalGold);
    game.hero.hp = game.hero.maxHp;
    const int paid = game.altarTradeHp();
    const int gold = game.altarTradeGold();
    game.acceptAltarBargain(CRIMSON_TRADE);
    assert(game.hero.hp == game.hero.maxHp - paid && game.hero.gold == originalGold + gold);
    assert(game.loadRun() && game.props.front().used && game.hero.gold == originalGold + gold);
    assert(game.hero.bloodOath);

    enter();
    game.hero.cons[C_POTION] = 0;
    game.acceptAltarBargain(ASHEN_TITHE);
    assert(!game.props.front().used);
    game.hero.cons[C_POTION] = originalPotions;
    const int points = game.hero.statPoints;
    game.acceptAltarBargain(ASHEN_TITHE);
    assert(game.hero.cons[C_POTION] == originalPotions - 1 && game.hero.statPoints == points + ASHEN_TITHE_POINTS);
    assert(game.loadRun() && game.hero.statPoints == points + ASHEN_TITHE_POINTS);

    game.beginNode(NodeType::Fight, static_cast<int>(Theme::Crypt));
    game.startBattle(0);
    for (auto& enemy : game.foes()) { enemy.alive = false; enemy.hp = 0; }
    game.winBattle();
    assert(game.hero.bloodOath && game.hero.bag.empty());

    game.depth = DRAGON_DEPTH;
    game.beginNode(NodeType::Boss, static_cast<int>(Theme::Lair));
    game.startBattle(0);
    const int before = game.hero.hp;
    game.onFoeDeath(0, 0.f);
    game.winBattle();
    assert(!game.hero.bloodOath && game.hero.maxHp == maxHp && game.hero.hp == before);
    assert(game.hero.bag.size() == 1 && game.hero.bag[0].rarity == R_EPIC && game.hero.bag[0].slot == SLOT_WEAPON);
    game.settleBloodOath();
    assert(game.hero.bag.size() == 1);
    game.saveRun();
    assert(game.loadRun() && !game.hero.bloodOath && game.hero.bag.size() == 1);

    game.depth = QUEEN_DEPTH - 1;
    game.altarOffers = {{{BLOOD_OATH, R_RARE}, {CRIMSON_TRADE, R_RARE}, {ASHEN_TITHE, R_RARE}}};
    assert(!game.canTakeAltarBargain(BLOOD_OATH));
    game.mode = 1;
    assert(game.canTakeAltarBargain(BLOOD_OATH));
}

void checkAltarTrials(Game& game) {
    game.difficulty = 2;
    game.mode = 0;
    auto enterAltar = [&] {
        game.beginNode(NodeType::Altar, static_cast<int>(Theme::Crypt));
        game.touchProp(game.props.front());
        assert(game.state == State::Altar);
        game.altarOffers = {{{DRAGON_COVENANT, R_LEGEND}, {TRIAL_OF_MIGHT, R_RARE}, {SILVER_VOTIVE, R_RARE}}};
    };
    game.newRun(ClassType::Swordsman);
    game.depth = DRAGON_DEPTH - 1;
    enterAltar();
    game.acceptAltarBargain(DRAGON_COVENANT);
    assert(game.loadRun() && game.hero.altarTrial == AltarTrial::Dragons);
    assert(!game.canTakeAltarBargain(TRIAL_OF_MIGHT));
    game.depth = DRAGON_DEPTH;
    game.beginNode(NodeType::Boss, static_cast<int>(Theme::Lair));
    game.startBattle(0);
    assert(game.foeCount() == 3);
    const int dragonHp = game.foes()[0].maxHp;
    for (const auto& foe : game.foes()) assert(foe.kind == EnemyKind::Dragon && foe.maxHp == dragonHp);
    game.onFoeDeath(0, 0.f);
    game.saveRun();
    assert(game.loadRun());
    assert(game.mobs[0].squad.size() == 3 && !game.mobs[0].squad[0].alive);
    assert(game.hero.altarTrial == AltarTrial::Dragons && !game.hero.altarReward.valid());
    game.startBattle(0);
    for (int j = 1; j < 3; ++j) game.onFoeDeath(j, 0.f);
    Item filler;
    filler.slot = SLOT_RING;
    game.hero.bag.assign(BAG_SIZE, filler);
    game.winBattle();
    assert(game.hero.altarTrial == AltarTrial::None && game.hero.altarReward.rarity == R_LEGEND);
    game.saveRun();
    assert(game.loadRun() && game.hero.altarReward.valid());
    game.hero.bag.pop_back();
    game.claimAltarReward();
    game.claimAltarReward();
    assert(!game.hero.altarReward.valid() && game.hero.bag.size() == BAG_SIZE);
    assert(std::count_if(game.hero.bag.begin(), game.hero.bag.end(),
                         [](const Item& item) { return item.rarity == R_LEGEND; }) == 1);

    game.newRun(ClassType::Paladin);
    game.depth = DRAGON_DEPTH - 2;
    enterAltar();
    game.acceptAltarBargain(TRIAL_OF_MIGHT);
    ++game.depth;
    game.beginNode(NodeType::Fight, static_cast<int>(Theme::Crypt));
    const Enemy base = game.mobs[1].squad.front();
    const int ordinaryHp = game.mobs[0].squad.front().maxHp;
    game.startBattle(1);
    const Enemy powered = game.foes().front();
    auto boosted = [](int value) { return (value * 125 + 50) / 100; };
    assert(powered.maxHp == boosted(base.maxHp) && powered.atk == boosted(base.atk));
    assert(powered.def == boosted(base.def) && powered.mr == boosted(base.mr));
    game.foes().front().hp -= 3;
    game.saveRun();
    assert(game.loadRun() && game.hero.trialMob == 1);
    assert(game.mobs[1].squad.front().hp == powered.hp - 3 && game.mobs[1].squad.front().maxHp == powered.maxHp);
    assert(game.mobs[0].squad.front().maxHp == ordinaryHp);
    const int points = game.hero.statPoints;
    game.startBattle(0);
    for (int j = 0; j < game.foeCount(); ++j) game.onFoeDeath(j, 0.f);
    game.winBattle();
    assert(game.hero.statPoints == points && game.hero.altarTrial == AltarTrial::Might);
    game.startBattle(1);
    assert(game.foes().front().maxHp == powered.maxHp);
    for (int j = 0; j < game.foeCount(); ++j) game.onFoeDeath(j, 0.f);
    game.winBattle();
    game.settleAltarTrial();
    assert(game.hero.statPoints == points + ALTAR_TRIAL_POINTS && game.hero.altarTrial == AltarTrial::None);

    enterAltar();
    assert(!game.canTakeAltarBargain(SILVER_VOTIVE));
    const int cost = game.altarVotiveGold();
    game.hero.gold = cost;
    game.acceptAltarBargain(SILVER_VOTIVE);
    assert(game.hero.gold == 0 && game.hero.bag.back().slot == SLOT_RING && game.hero.bag.back().rarity == R_EPIC);
}

void checkRotatingAltarOffers(Game& game) {
    game.mode = 0;
    game.difficulty = 1;
    game.newRun(ClassType::Swordsman);
    game.depth = DRAGON_DEPTH - 1;
    game.beginNode(NodeType::Altar, static_cast<int>(Theme::Crypt));
    const auto dragonOffers = game.altarOffers;
    assert(ALTAR_DEFS[dragonOffers[0].bargain].immediate && dragonOffers[1].bargain == DRAGON_COVENANT);
    assert(dragonOffers[2].bargain != dragonOffers[0].bargain && dragonOffers[2].bargain != dragonOffers[1].bargain);
    assert(game.loadRun());
    for (int i = 0; i < ALTAR_OFFERS; ++i)
        assert(game.altarOffers[i].bargain == dragonOffers[i].bargain && game.altarOffers[i].rarity == dragonOffers[i].rarity);
    game.depth = QUEEN_DEPTH - 1;
    game.beginNode(NodeType::Altar, static_cast<int>(Theme::Throne));
    assert(game.altarOffers[1].bargain == QUEENS_COURT);
    assert(ALTAR_DEFS[QUEENS_COURT].rarity == BargainRarity::Legendary);

    auto prepare = [&](int bargain) {
        game.newRun(ClassType::Swordsman);
        game.depth = 3;
        game.beginNode(NodeType::Altar, static_cast<int>(Theme::Crypt));
        game.touchProp(game.props.front());
        game.altarOffers[0] = {bargain, R_RARE};
        return bargain;
    };
    auto fight = [&](int mob) {
        game.startBattle(mob);
        game.battleIntro = 0.f;
    };
    auto win = [&] {
        for (int i = 0; i < game.foeCount(); ++i) game.onFoeDeath(i, 0.f);
        game.winBattle();
    };
    auto room = [&] {
        ++game.depth;
        game.beginNode(NodeType::Fight, static_cast<int>(Theme::Crypt));
    };

    game.acceptAltarBargain(prepare(EMPTY_SATCHEL));
    room();
    for (int mob = 0; mob < 2; ++mob) {
        fight(mob);
        assert(game.battleItemsLocked());
        game.battleAction(5);
        assert(!game.itemMenu);
        win();
        if (mob == 0) {
            game.saveRun();
            assert(game.loadRun() && game.hero.trialWinsLeft == 1);
        }
    }
    assert(game.hero.altarTrial == AltarTrial::None && game.hero.bag.back().slot == SLOT_ARMOR);

    game.acceptAltarBargain(prepare(BORROWED_POWER));
    room();
    fight(0);
    assert(game.hero.mp == game.hero.maxMp / 2);
    const int borrowedPoints = game.hero.statPoints;
    win();
    assert(game.hero.statPoints == borrowedPoints + 3);

    game.acceptAltarBargain(prepare(SHATTERED_HOURGLASS));
    room();
    const int hourglassPoints = game.hero.statPoints;
    for (int mob = 0; mob < 2; ++mob) {
        fight(mob);
        game.turnCount = 2;
        assert(game.skillsLocked());
        game.turnCount = 3;
        assert(!game.skillsLocked());
        win();
    }
    assert(game.hero.statPoints == hourglassPoints + 4);

    const int collector = prepare(COLLECTOR);
    game.hero.bag.push_back(genItem(SLOT_ARMOR, R_EPIC, game.depth, game.hero.cls));
    game.acceptAltarBargain(collector);
    assert(game.altarChoice == AltarChoice::CollectorItem && !game.props.front().used);
    game.chooseAltarOption(0);
    assert(game.altarChoice == AltarChoice::CollectorSlot && game.hero.bag.size() == 1);
    game.chooseAltarOption(SLOT_RING);
    assert(game.props.front().used && game.hero.bag.size() == 1 && game.hero.bag[0].slot == SLOT_RING);

    const int debt = prepare(CRYPT_DEBT);
    const int coins = game.hero.gold;
    game.acceptAltarBargain(debt);
    assert(game.hero.gold == coins + game.altarDebtGold());
    room();
    for (int i = 0; i < 2; ++i) {
        fight(i);
        game.battleGold = 20;
        win();
        assert(game.battleGold == 0);
    }
    assert(game.hero.altarTrial == AltarTrial::None);

    game.acceptAltarBargain(prepare(LAST_STAND));
    room();
    fight(0);
    auto& empowered = game.foes().front();
    const int normalDamage = game.enemyRawDamage(empowered, 1.f, false);
    empowered.hp = empowered.maxHp / 2 - 1;
    assert(game.enemyRawDamage(empowered, 1.f, false) > normalDamage);
    win();
    game.saveRun();
    assert(game.loadRun() && game.hero.altarPrizeDepth == game.depth);
    game.openAltarPrize();
    assert(game.altarChoice == AltarChoice::Prize);
    game.chooseAltarOption(SLOT_WEAPON);
    assert(game.hero.bag.back().rarity == R_EPIC && game.hero.altarPrizeDepth == -1);

    const int oracle = prepare(BLIND_ORACLE);
    game.hero.gold = 100;
    const auto forecast = game.planOptionsAt(game.depth + 2);
    game.acceptAltarBargain(oracle);
    assert(game.loadRun() && game.hero.oracleUntil == game.depth + 2);
    const auto afterReload = game.planOptionsAt(game.depth + 2);
    assert(forecast.size() == afterReload.size());
    for (std::size_t i = 0; i < forecast.size(); ++i) assert(forecast[i].type == afterReload[i].type);

    game.acceptAltarBargain(prepare(PRICE_OF_PASSAGE));
    const int kills = game.hero.kills, xp = game.hero.xp, gold = game.hero.gold;
    game.options = {{NodeType::Fight, static_cast<int>(Theme::Crypt)}};
    game.chooseNode(0);
    assert(game.nodeType == NodeType::Passage && game.roomClear() && !game.hero.passage);
    assert(game.hero.kills == kills && game.hero.xp == xp && game.hero.gold == gold);

    game.acceptAltarBargain(prepare(MIRROR_DUEL));
    room();
    fight(0);
    assert(game.foeCount() == 1 && game.foes()[0].mirror);
    game.foes()[0].turn = 2;
    game.foes()[0].cd[0] = 0;
    game.chooseIntent(0);
    assert(game.foes()[0].intent == Intent::Heavy);
    sf::Color intentColor;
    assert(game.intentText(game.foes()[0], intentColor, false) == T(game.info().skills[0].name));
    game.saveRun();
    assert(game.loadRun() && game.mobs[0].squad.front().mirror);
    fight(0);
    win();
    game.saveRun();
    assert(game.loadRun());
    game.openAltarPrize();
    game.chooseAltarOption(SLOT_RING);
    assert(game.altarChoice == AltarChoice::Prize);
    game.chooseAltarOption(SLOT_WEAPON);
    assert(game.hero.bag.back().rarity == R_EPIC && game.hero.bag.back().slot == SLOT_WEAPON);

    game.acceptAltarBargain(prepare(UNBROKEN_SEAL));
    room();
    fight(0);
    game.hero.hp = game.hero.maxHp / 2 - 1;
    win();
    assert(game.hero.bag.empty() && game.hero.altarTrial == AltarTrial::None);

    game.relic = 3;
    const int broker = prepare(RELIC_BROKER);
    const int beforeDef = game.hero.def;
    game.acceptAltarBargain(broker);
    assert(game.altarChoice == AltarChoice::Blessing);
    game.chooseAltarOption(0);
    assert(game.relic == 0 && game.hero.def == beforeDef - 3 && game.hero.bossBlessing == BossBlessing::Ward);
    game.depth = DRAGON_DEPTH;
    game.beginNode(NodeType::Boss, static_cast<int>(Theme::Lair));
    fight(0);
    assert(game.hero.barrier == game.hero.maxHp * 3 / 10);
    win();
    assert(game.hero.bossBlessing == BossBlessing::None);

    game.profile.ach &= ~(1ull << ACH_COURT);
    game.acceptAltarBargain(prepare(QUEENS_COURT));
    game.depth = QUEEN_DEPTH;
    game.beginNode(NodeType::Boss, static_cast<int>(Theme::Throne));
    fight(0);
    assert(game.foeCount() == 3 && game.foes()[0].kind == EnemyKind::Queen &&
           game.foes()[1].kind == EnemyKind::Shaman && game.foes()[2].kind == EnemyKind::Golem);
    win();
    assert(game.profile.ach >> ACH_COURT & 1u);
}

void checkAltarRarity(Game& game) {
    game.difficulty = 1;
    game.mode = 0;
    game.newRun(ClassType::Rogue);
    std::set<std::string> seen;
    int rarityCount[RARITY_COUNT] = {};
    for (int d = 1; d < DRAGON_DEPTH; ++d) {
        game.depth = d;
        game.beginNode(NodeType::Altar, static_cast<int>(Theme::Crypt));
        const auto first = game.altarOffers;
        std::string key;
        for (int i = 0; i < ALTAR_OFFERS; ++i) {
            const AltarOffer& o = first[i];
            assert(o.bargain >= 0 && o.bargain < ALTAR_BARGAINS && o.rarity >= R_COMMON && o.rarity <= R_LEGEND);
            if (o.bargain == DRAGON_COVENANT) assert(o.rarity == R_LEGEND);
            for (int j = 0; j < i; ++j) assert(first[j].bargain != o.bargain);
            key += std::to_string(o.bargain) + ":" + std::to_string(o.rarity) + " ";
            ++rarityCount[o.rarity];
        }
        seen.insert(key);
        game.saveRun();
        assert(game.loadRun());
        for (int i = 0; i < ALTAR_OFFERS; ++i)
            assert(game.altarOffers[i].bargain == first[i].bargain && game.altarOffers[i].rarity == first[i].rarity);
    }
    assert(seen.size() >= 3);  // different altars show different offers

    // Late in Story, bargains with no boss left are not offered.
    game.depth = QUEEN_DEPTH - 1;
    for (int t = 0; t < 20; ++t) {
        game.runSeed += 2;
        game.beginNode(NodeType::Altar, static_cast<int>(Theme::Crypt));
        for (const AltarOffer& o : game.altarOffers)
            assert(o.bargain != BLOOD_OATH && o.bargain != DRAGON_COVENANT && o.bargain != TRIAL_OF_MIGHT);
    }

    // Rarity changes the reward.
    game.depth = 3;
    game.beginNode(NodeType::Altar, static_cast<int>(Theme::Crypt));
    game.touchProp(game.props.front());
    game.altarOffers = {{{SILVER_VOTIVE, R_LEGEND}, {ASHEN_TITHE, R_COMMON}, {CRIMSON_TRADE, R_EPIC}}};
    assert(game.altarTradeGold() == (30 + 3 * 5) * 150 / 100);
    assert(!game.canTakeAltarBargain(BLOOD_OATH));
    game.hero.gold = game.altarVotiveGold();
    game.hero.bag.clear();
    game.activate(W_ALTAR + 0);
    assert(game.hero.gold == 0 && game.hero.bag.back().rarity == R_LEGEND && game.hero.bag.back().slot == SLOT_RING);

    game.beginNode(NodeType::Altar, static_cast<int>(Theme::Crypt));
    game.touchProp(game.props.front());
    game.altarOffers = {{{ASHEN_TITHE, R_COMMON}, {BLOOD_OATH, R_EPIC}, {TRIAL_OF_MIGHT, R_LEGEND}}};
    const int pts = game.hero.statPoints;
    game.hero.cons[C_POTION] = 2;
    game.activate(W_ALTAR + 0);
    assert(game.hero.statPoints == pts + 1);

    game.beginNode(NodeType::Altar, static_cast<int>(Theme::Crypt));
    game.touchProp(game.props.front());
    game.altarOffers = {{{ASHEN_TITHE, R_COMMON}, {BLOOD_OATH, R_EPIC}, {TRIAL_OF_MIGHT, R_LEGEND}}};
    const int maxHp = game.hero.maxHp;
    game.activate(W_ALTAR + 1);
    assert(game.hero.bloodOath && game.hero.bloodOathRarity == R_EPIC && game.hero.maxHp == maxHp - maxHp * 10 / 100);
    game.saveRun();
    assert(game.loadRun() && game.hero.bloodOathRarity == R_EPIC && game.hero.maxHp == maxHp - maxHp * 10 / 100);

    game.beginNode(NodeType::Altar, static_cast<int>(Theme::Crypt));
    game.touchProp(game.props.front());
    game.altarOffers = {{{ASHEN_TITHE, R_COMMON}, {BLOOD_OATH, R_EPIC}, {TRIAL_OF_MIGHT, R_LEGEND}}};
    game.activate(W_ALTAR + 2);
    assert(game.hero.altarTrial == AltarTrial::Might && game.hero.trialRarity == R_LEGEND);
    game.saveRun();
    assert(game.loadRun() && game.hero.trialRarity == R_LEGEND);
    ++game.depth;
    game.beginNode(NodeType::Fight, static_cast<int>(Theme::Crypt));
    const Enemy base = game.mobs[0].squad.front();
    game.startBattle(0);
    assert(game.foes().front().maxHp == (base.maxHp * 150 + 50) / 100);
    const int before = game.hero.statPoints;
    for (int j = 0; j < game.foeCount(); ++j) game.onFoeDeath(j, 0.f);
    game.winBattle();
    game.settleAltarTrial();
    assert(game.hero.statPoints == before + 11);
}

void checkCharacterPotion(Game& game) {
    game.difficulty = 1;
    game.mode = 0;
    game.newRun(ClassType::Archer);
    game.openCharacter(false);
    game.charTab = 1;
    game.layoutWidgets();
    game.hero.cons[C_POTION] = 2;
    game.hero.hp = 1;
    game.activate(W_CH_POTION);
    assert(game.hero.cons[C_POTION] == 1 && game.hero.hp > 1 && game.state == State::Character);
    game.hero.hp = game.hero.maxHp;
    game.activate(W_CH_POTION);  // full health: nothing is used
    assert(game.hero.cons[C_POTION] == 1);
    game.hero.hp = 1;
    game.hero.cons[C_POTION] = 0;
    game.activate(W_CH_POTION);
    assert(game.hero.hp == 1 && game.hero.cons[C_POTION] == 0);
    game.closeCharacter(true);
}

void checkCursedRoom(Game& game) {
    game.difficulty = 1;
    game.mode = 0;
    game.newRun(ClassType::Swordsman);
    // never offered before depth 4, sometimes offered later
    bool seen = false;
    for (unsigned seed = 1; seed < 400; seed += 2) {
        game.runSeed = seed;
        for (int d = 0; d < QUEEN_DEPTH - 1; ++d) {
            game.depth = d;
            game.options.clear();
            game.genOptions();
            for (const MapNode& m : game.options) {
                if (m.type != NodeType::Cursed) continue;
                assert(d + 1 >= CURSED_MIN_DEPTH);
                seen = true;
            }
        }
    }
    assert(seen);

    game.depth = 5;
    game.beginNode(NodeType::Cursed, static_cast<int>(Theme::Crypt));
    assert(game.mobs.size() == 2);
    for (const Mob& m : game.mobs) {
        assert(m.squad.size() == 2);
        for (const Enemy& e : m.squad) assert(e.cursed && e.elite >= 0 && e.hp == e.maxHp);
    }
    assert(std::none_of(game.props.begin(), game.props.end(), [](const Prop& p) { return p.kind == PROP_ALTAR; }));
    // the boost survives a reload, with the same monsters
    const int hp0 = game.mobs[0].squad[0].maxHp;
    game.saveRun();
    assert(game.loadRun() && game.mobs[0].squad[0].cursed && game.mobs[0].squad[0].maxHp == hp0);

    game.hero.bag.clear();
    game.hero.stats = {};
    for (int i = 0; i < 2; ++i) {
        game.startBattle(i);
        for (auto& enemy : game.foes()) { enemy.alive = false; enemy.hp = 0; }
        game.winBattle();
        game.finishBattle();
    }
    assert(game.roomClear());
    assert(std::any_of(game.hero.bag.begin(), game.hero.bag.end(), [](const Item& it) { return it.rarity == R_LEGEND; }));
    assert(game.hero.stats.bestItem.rarity == R_LEGEND && game.hero.stats.rooms == 1 && game.hero.stats.dealt > 0);
    const auto altarCount = [&] {
        return std::count_if(game.props.begin(), game.props.end(), [](const Prop& p) { return p.kind == PROP_ALTAR; });
    };
    assert(altarCount() == 1 && !game.props.back().used);
    const auto offers = game.altarOffers;
    // the altar comes back after a reload with the same offers, and stays used once used
    game.saveRun();
    assert(game.loadRun() && altarCount() == 1 && !game.props.back().used);
    for (int i = 0; i < ALTAR_OFFERS; ++i)
        assert(game.altarOffers[i].bargain == offers[i].bargain && game.altarOffers[i].rarity == offers[i].rarity);
    game.props.back().used = true;
    game.saveRun();
    assert(game.loadRun() && altarCount() == 1 && game.props.back().used);
}

void checkRunStats(Game& game) {
    game.difficulty = 1;
    game.mode = 0;
    game.newRun(ClassType::Archer);
    game.beginNode(NodeType::Fight, static_cast<int>(Theme::Moss));
    assert(game.hero.stats.seconds == 0.f && game.hero.stats.dealt == 0 && !game.hero.stats.bestItem.valid());
    for (int i = 0; i < 120; ++i) game.update(1.f / 60.f);
    assert(game.hero.stats.seconds > 1.9f);
    game.gainGold(50);
    assert(game.hero.stats.goldEarned == 50);
    game.hero.hp = 1;
    game.hero.cons[C_POTION] = 1;
    game.usePotionExploring();
    assert(game.hero.stats.potions == 1);
    Item rare = genItem(SLOT_RING, R_RARE, 3, game.hero.cls), common = genItem(SLOT_RING, R_COMMON, 3, game.hero.cls);
    game.addItem(rare, false);
    game.addItem(common, false);
    assert(game.hero.stats.bestItem.rarity == R_RARE);
    game.startBattle(0);
    game.foes()[0].hp -= 7;
    game.applyHeroDamage(5);
    for (auto& enemy : game.foes()) { enemy.alive = false; enemy.hp = 0; }
    game.winBattle();
    game.finishBattle();
    assert(game.hero.stats.dealt >= 7 && game.hero.stats.taken == 5);
    const int bestRarity = game.hero.stats.bestItem.rarity; // combat can award better gear
    game.hero.stats.dealt = 3000000000LL;  // bigger than an int
    game.saveRun();
    assert(game.loadRun());
    assert(game.hero.stats.dealt == 3000000000LL && game.hero.stats.goldEarned >= 50 && game.hero.stats.potions == 1 &&
           game.hero.stats.bestItem.rarity == bestRarity && game.hero.stats.seconds >= 1.f);
    // the summary screen draws in every language
    game.endText = "test";
    game.state = State::GameOver;
    for (int l = 0; l < 4; ++l) { g_lang = l; game.draw(); }
    g_lang = 0;
    game.state = State::Exploring;
}

void checkCurseLevels(Game& game) {
    // Curses only count on Hard, and only up to what was unlocked.
    game.profile.curseUnlocked = 0;
    game.difficulty = CURSE_DIFFICULTY;
    game.curse = 0;
    game.mode = 0;
    game.focusId = -1;
    game.activate(W_DIFF);                          // nothing unlocked: Hard moves on
    assert(game.difficulty == CURSE_DIFFICULTY + 1 && game.curse == 0);
    game.difficulty = CURSE_DIFFICULTY;
    game.profile.curseUnlocked = 2;
    game.activate(W_DIFF);
    assert(game.difficulty == CURSE_DIFFICULTY && game.curse == 1);
    game.activate(W_DIFF);
    assert(game.curse == 2);
    game.activate(W_DIFF);                          // past the last unlocked level
    assert(game.difficulty == CURSE_DIFFICULTY + 1 && game.curse == 0);
    game.difficulty = 1;
    game.curse = 5;
    assert(!game.cursed(1));                        // Normal is never cursed

    // Clean Hard run against a full curse: stronger monsters, fewer potions, higher prices.
    game.difficulty = CURSE_DIFFICULTY;
    game.curse = 0;
    game.newRun(ClassType::Swordsman);
    const int potions = game.hero.cons[C_POTION];
    const Enemy plain = game.makeEnemy(EnemyKind::Ogre, false, -1);
    const Enemy boss = game.makeEnemy(EnemyKind::Dragon, false, -1);
    const int price = game.shopPrice(0), heal = game.potionHeal(), rest = game.restHeal();
    const int score = game.runScore(true);
    game.curse = MAX_CURSE;
    game.newRun(ClassType::Swordsman);
    assert(game.hero.cons[C_POTION] == potions - 1);
    const Enemy hard = game.makeEnemy(EnemyKind::Ogre, false, -1);
    const Enemy hardBoss = game.makeEnemy(EnemyKind::Dragon, false, -1);
    assert(hard.atk > plain.atk && hard.maxHp > plain.maxHp && hardBoss.maxHp > boss.maxHp * 13 / 10);
    assert(game.shopPrice(0) > price && game.potionHeal() < heal && game.restHeal() < rest);
    assert(game.runScore(true) > score);

    // The curse level survives a save and reload.
    game.curse = 4;
    game.saveRun();
    game.curse = 0;
    assert(game.loadRun() && game.curse == 4);

    // Winning Story on Hard unlocks the next level, once.
    game.profile.curseUnlocked = 4;
    game.finishRun(true);
    assert(game.profile.curseUnlocked == 5 && !game.curseUnlockNotice.empty());
    assert(game.profile.scores.front().curse == 4 || game.profile.scores.front().score != game.runScore(true));
    game.saveProfile();
    game.profile.curseUnlocked = 0;
    game.loadProfile();
    assert(game.profile.curseUnlocked == 5);
    game.state = State::Menu;
    game.focusId = W_DIFF;
    for (int l = 0; l < 4; ++l) { g_lang = l; game.draw(); }
    g_lang = 0;
    game.difficulty = 1;
    game.curse = 0;
}

void checkBestiary(Game& game) {
    game.difficulty = 1;
    game.newRun(ClassType::Archer);
    game.profile.bestiary.fill(0);
    game.startBattle(0);
    const int kind = static_cast<int>(game.foes()[0].kind);
    game.onFoeDeath(0, 0.f);
    assert(game.profile.bestiary[kind] == 1);
    game.saveProfile();
    game.profile.bestiary.fill(0);
    game.loadProfile();
    assert(game.profile.bestiary[kind] == 1);
    for (auto& enemy : game.foes()) { enemy.alive = false; enemy.hp = 0; }
    game.winBattle();
    game.finishBattle();
    // the page draws with known and unknown monsters, in every language
    game.state = State::Records;
    game.activate(W_REC_PAGE);
    assert(game.recPage == 1);
    for (int l = 0; l < 4; ++l) { g_lang = l; game.draw(); }
    g_lang = 0;
    game.activate(W_REC_BACK);
    assert(game.state == State::Menu && game.recPage == 0);
}

void checkDailyChallenge(Game& game) {
    // same date: same seed and hero; another date: a different seed
    assert(dailySeed(20261204) == dailySeed(20261204));
    assert(dailySeed(20261204) != dailySeed(20261205));
    assert(dailyClass(20261204) == dailyClass(20261204));
    bool classVaries = false;
    for (int d = 1; d <= 28; ++d) classVaries |= dailyClass(20261200 + d) != dailyClass(20261201);
    assert(classVaries);
    assert(dailyDateText(20261204) == "2026-12-04");

    game.state = State::Menu;
    game.profile.bestStoryWin = -1;          // the Daily hero can be played even while locked
    game.profile.dailyDay = 0;
    game.difficulty = 2;
    game.relic = 0;
    game.mode = 1;
    game.activate(W_MODE);
    assert(game.daily());
    game.dailyOverride = 20261204;
    const int hero = dailyClass(20261204);
    const int other = (hero + 1) % CLASS_COUNT;
    assert(game.classPlayable(hero) && !game.classPlayable(other));
    game.activate(W_DIFF);                   // fixed rules: the buttons do nothing
    assert(game.difficulty == 2);
    for (int l = 0; l < 4; ++l) { g_lang = l; game.layoutWidgets(); game.draw(); }
    g_lang = 0;
    game.startFromMenu(other);
    assert(game.state == State::Menu && game.focusId == W_CLASS + hero);
    game.startFromMenu(hero);
    assert(game.runActive && static_cast<int>(game.hero.cls) == hero);
    assert(game.runSeed == dailySeed(20261204) && game.difficulty == 1 && game.relic == 0 && game.curse == 0);
    assert(game.profile.dailyDay == 20261204 && game.profile.dailyTries == 1);
    // the first map is the same for every player that day
    game.openMap();
    std::vector<int> firstOptions;
    for (const auto& o : game.options) firstOptions.push_back(static_cast<int>(o.type));
    // a save keeps the Daily, and leaving brings back the player's own difficulty
    game.saveRun();
    game.returnToMenu();
    assert(game.difficulty == 2);
    assert(game.loadRun() && game.daily() && game.dailyDay == 20261204 && game.difficulty == 1);
    assert(game.runSeed == dailySeed(20261204));
    game.openMap();
    for (std::size_t i = 0; i < firstOptions.size(); ++i) assert(static_cast<int>(game.options[i].type) == firstOptions[i]);
    game.hero.hp = 0;
    game.finishRun(false);
    assert(game.profile.dailyBest > 0);
    game.state = State::GameOver;
    game.draw();
    game.saveProfile();
    game.profile.dailyBest = 0;
    game.profile.dailyTries = 0;
    game.loadProfile();
    assert(game.profile.dailyDay == 20261204 && game.profile.dailyBest > 0 && game.profile.dailyTries == 1);
    // a new day resets the count
    game.dailyOverride = 20261205;
    game.state = State::Menu;
    game.startFromMenu(dailyClass(20261205));
    assert(game.profile.dailyDay == 20261205 && game.profile.dailyTries == 1 && game.profile.dailyBest == 0);
    game.returnToMenu();
    game.dailyOverride = 0;
    game.mode = 0;
}

void checkOrdinaryStoryPools(Game& game) {
    game.mode = 0;
    game.difficulty = 2;
    game.newRun(ClassType::Swordsman);
    const auto noBosses = [&] {
        assert(!game.mobs.empty());
        for (const auto& mob : game.mobs)
            for (const auto& foe : mob.squad) assert(!ENEMIES[static_cast<int>(foe.kind)].boss);
    };
    for (bool legacy : {false, true}) {
        game.legacyHeroRoute = legacy;
        for (int curse = 1; curse <= 10; ++curse) {
            game.curse = curse;
            for (const auto node : {NodeType::Fight, NodeType::Elite, NodeType::Cursed}) {
                game.depth = game.dragonDepth() + 1;
                game.runSeed = 71517u + curse;
                game.nodeType = node;
                game.theme = game.themeForDepth(game.depth);
                game.mobs.clear();
                game.spawnMobs();
                noBosses();
                if (!legacy) assert(game.theme == Theme::Lair);
            }
        }
        game.depth = game.dragonDepth();
        game.nodeType = NodeType::Boss;
        game.mobs.clear();
        game.spawnMobs();
        assert(game.mobs.size() == 1 && game.mobs[0].squad.size() == 1 &&
               game.mobs[0].squad[0].kind == EnemyKind::Dragon);
        game.hero.altarTrial = AltarTrial::Dragons;
        game.mobs.clear();
        game.spawnMobs();
        assert(game.mobs[0].squad.size() == 3);
        for (const auto& foe : game.mobs[0].squad) assert(foe.kind == EnemyKind::Dragon);
        game.hero.altarTrial = AltarTrial::None;
    }
    game.curse = 0;
}

void checkAreaUpdate(Game& game) {
    game.mode = 0;
    game.difficulty = 1;
    game.newRun(ClassType::Swordsman);
    assert(game.nodeType == NodeType::Fight);          // the run never opens on a boss
    assert(game.hero.statPoints == 4 && POINTS_PER_LEVEL == 4 && BOSS_SPACING - 1 == 5);
    assert(game.gainXp(game.hero.xpNext) && game.hero.level == 2 && game.hero.statPoints == 8);
    game.saveRun();
    auto legacy = readKeyValues(SAVE_FILE);
    legacy.erase("heroRoute");
    std::ostringstream previous;
    for (const auto& [key, value] : legacy) previous << key << ' ' << value << '\n';
    assert(writeFile(SAVE_FILE, previous.str()) && game.loadRun());
    assert(game.bossSpacing() == 4 && game.queenDepth() == 16 && game.hero.statPoints == 8);
    game.newRun(ClassType::Swordsman);

    // Every boss gate has five intervening rooms in a new run.
    for (int depth = 1; depth <= QUEEN_DEPTH; ++depth) {
        const auto doors = game.planOptionsAt(depth);
        const bool boss = depth % BOSS_SPACING == 0;
        assert(boss == (doors.size() == 1 && doors[0].type == NodeType::Boss));
    }
    // every mini-boss turns up for some run seed, on its own depth
    std::vector<std::pair<int, unsigned>> guardians;      // depth, a seed that picks a new kind
    {
        std::vector<EnemyKind> seen;
        for (unsigned seed = 1; seed < 4000 && seen.size() < 10; seed += 2)
            for (int depth : {MINI_BOSS_EARLY_DEPTH, MINI_BOSS_LATE_DEPTH}) {
                const EnemyKind k = areaGuardian(depth, seed);
                assert(miniBoss(k));
                if (std::find(seen.begin(), seen.end(), k) == seen.end()) { seen.push_back(k); guardians.push_back({depth, seed}); }
            }
        assert(seen.size() == 10);
    }
    for (const auto& [depth, seed] : guardians) {
        game.runSeed = seed;
        game.depth = depth;
        game.beginNode(NodeType::Boss, static_cast<int>(game.themeForDepth(depth)));
        const auto kind = game.mobs.front().squad.front().kind;
        assert(kind == areaGuardian(depth, seed));
        // the second mini-boss always comes with the Great Goblin Shaman
        const bool paired = depth == MINI_BOSS_LATE_DEPTH;
        assert(game.mobs.front().squad.size() == (paired ? 2u : 1u));
        if (paired) assert(game.mobs.front().squad[1].kind == EnemyKind::GoblinElder && game.mobs.front().squad[1].follower);
        if (paired) assert(game.loadRun() && game.mobs.front().squad.size() == 2u);
        assert(miniBoss(kind) && game.loadRun() && game.mobs.front().squad.front().kind == kind);
        game.startBattle(0);
        game.battleIntro = 0.f;
        game.battleAction(6);
        assert(game.result == BattleResult::None);
        if (kind == EnemyKind::SlimeKing) {
            game.foes().front().hp /= 2;
            game.guardianRound();
            assert(game.foeCount() == 3);
            game.saveRun();
            assert(game.loadRun() && game.mobs.front().squad.size() == 3);
            game.startBattle(0);
        }
        game.hero.bag.clear();
        const int points = game.hero.statPoints;
        for (int i = 0; i < game.foeCount(); ++i) game.onFoeDeath(i, 0.f);
        game.winBattle();
        game.finishBattle();
        assert(!game.hero.bag.empty() && game.hero.bag.back().rarity == R_EPIC && game.hero.statPoints > points);
    }

    game.depth = 5;
    game.beginNode(NodeType::Rest, static_cast<int>(Theme::Forge));
    game.hero.equip[SLOT_WEAPON] = genItem(SLOT_WEAPON, R_COMMON, 5, game.hero.cls);
    const Item before = game.hero.equip[SLOT_WEAPON];
    game.touchProp(game.props.front());
    game.activate(W_SMITH_OPEN);
    const int price = game.smithPrice(before);
    game.hero.gold = price - 1;
    game.smithUpgrade(SLOT_WEAPON);
    assert(game.hero.equip[SLOT_WEAPON].rarity == R_COMMON && !game.props.front().used);
    game.hero.gold = price;
    game.smithUpgrade(SLOT_WEAPON);
    assert(game.hero.gold == 0 && game.hero.equip[SLOT_WEAPON].rarity == R_RARE && game.props.front().used);
    assert(game.loadRun() && game.props.front().used && game.hero.equip[SLOT_WEAPON].kind == before.kind);
    for (int i = 0; i < STAT_COUNT; ++i) assert(game.hero.equip[SLOT_WEAPON].stat[i] >= before.stat[i]);

    game.beginNode(NodeType::Rest, static_cast<int>(Theme::Forge));
    game.hero.bag = {genItem(SLOT_RING, R_EPIC, 5, game.hero.cls), genItem(SLOT_RING, R_LEGEND, 5, game.hero.cls)};
    game.hero.gold = 1000;
    game.touchProp(game.props.front());
    game.activate(W_SMITH_OPEN);
    game.smithUpgrade(SLOT_COUNT);
    game.smithUpgrade(SLOT_COUNT + 1);
    assert(game.hero.gold == 1000 && !game.props.front().used);
    assert(game.hero.bag[0].rarity == R_EPIC && game.hero.bag[1].rarity == R_LEGEND);

    game.depth = 9;
    for (int event = 0; event < static_cast<int>(std::size(MYSTERIES)); ++event) {
        for (int choice = 0; choice < 3 && MYSTERIES[event].choices[choice]; ++choice) {
            game.beginNode(NodeType::Mystery, static_cast<int>(Theme::Hell));
            const int seededEvent = game.mysteryEvent;
            assert(game.loadRun() && game.mysteryEvent == seededEvent);
            game.mysteryEvent = event;
            game.hero.gold = 100;
            game.touchProp(game.props.front());
            game.chooseMystery(choice);
            const int fight = game.mysteryFight;
            assert(game.state == State::MysteryResult && game.hero.hp > 0 && game.hero.gold >= 0);
            assert(game.loadRun() && game.props.front().used && game.mysteryFight == fight);
            if (fight >= 0) assert(game.mobs.size() == 1 && game.mobs.front().alive());
        }
    }
}

void checkKingRoomRecoveryAndPerks(Game& game) {
    game.mode = MODE_DEMON_KING;
    game.kingActive = true;
    game.newKing();
    game.king.dp = 500;
    game.kingSelected = 0;
    assert(game.kingRecruit(0) && game.kingRecruit(1) && game.kingRecruit(2));
    auto& downed = game.king.roster.front();
    downed.hp = 0;
    downed.recovery = 1;
    assert(game.kingRoomCount(0) == 2 && game.kingRoomShows(downed));
    game.kingSelected = 1;
    assert(!game.kingRoomShows(downed));
    game.kingSelected = 0;
    assert(game.kingRecruit(0));
    assert(game.kingRoomCount(0) == 3 && game.saveKing() && game.loadKing());
    game.kingHealDefender(game.king.roster.front());
    assert(game.kingRoomCount(0) == 3 && game.king.roster.front().room == -1);
    assert(game.king.roster.front().hp > 0 && !game.king.roster.front().recovery);

    game.king.xp = 180;
    for (int rank = 1; rank <= 3; ++rank) {
        std::fill(std::begin(game.king.perks), std::end(game.king.perks), -1);
        game.king.perks[rank - 1] = 5;
        assert(game.kingPathRank(5) == rank);
        std::array<int, KING_ROOMS> forecast{};
        for (int i = 0; i < KING_ROOMS; ++i) forecast[i] = game.kingChaosBonus(i);
        assert(std::count(forecast.begin(), forecast.end(), rank == 1 ? 10 : 15) == (rank == 3 ? 2 : 1));
        assert(game.saveKing() && game.loadKing());
        for (int i = 0; i < KING_ROOMS; ++i) assert(forecast[i] == game.kingChaosBonus(i));
    }
    // Exercise both single-hero and party combat using actual defender battle IDs.
    for (int partyWins : {0, 5}) {
        game.king.wins = partyWins;
        game.king.command = false;
        game.startInvasion();
        game.enterKingRoom();
        assert(game.inBattle() && game.kingInParty() == (partyWins >= 5));
        auto& defender = game.foes().front();
        const unsigned serial = game.king.serial;
        const int id = game.kingBattleIds[0];
        assert(id > 0);
        for (int rank = 1; rank <= 3; ++rank) {
            std::fill(std::begin(game.king.perks), std::end(game.king.perks), -1);
            game.king.perks[rank - 1] = 3;
            for (int seed = 0; ; ++seed) {
                std::mt19937 roll(static_cast<unsigned>(seed) ^ (12347u * serial + 27211u * id));
                if (roll() % 100 < static_cast<unsigned>(10 + 10 * rank)) { game.king.seed = seed; break; }
            }
            game.king.reviveAttempts = 0;
            defender.hp = 0;
            defender.alive = true;
            game.onFoeDeath(0, 0.f);
            assert(defender.alive && defender.hp == defender.maxHp * 30 / 100);
            defender.hp = 0;
            game.onFoeDeath(0, 0.f);
            assert(!defender.alive);
            game.king.perks[rank - 1] = 4;
            defender.hp = 1;
            defender.alive = true;
            defender.atk = 40;
            defender.intent = Intent::Attack;
            game.hero.hp = game.hero.maxHp;
            game.hero.dodge = 0;
            const int oldHp = game.hero.hp;
            game.foeTurn(0);
            const int dealt = oldHp - std::max(0, game.hero.hp);
            assert(dealt > 0 && defender.hp == std::min(defender.maxHp, 1 + dealt * (4 + 4 * rank) / 100));
        }
        game.finishInvasion(true);
        game.king.pendingEvent = -1;
        game.kingActivate(W_KING_NEXT);
    }
    game.returnToMenu();
}

void checkKingBestiary(Game& game) {
    const auto before = game.profile.kingRecords;
    game.profile.kingRecords = {};
    game.state = State::KingBestiary;
    game.kingBookCategory = game.kingBookFamily = game.kingBookPage = game.kingBookSort = 0;
    game.refreshKingBestiary();
    const int slime = static_cast<int>(EnemyKind::Slime);
    const int golem = static_cast<int>(EnemyKind::Golem);
    assert(std::string_view(game.kingBookName(slime)) == "???");
    game.kingRecord(slime, 0);
    game.kingRecord(golem, 0);
    game.kingRecord(slime, 1);
    game.refreshKingBestiary();
    assert(game.kingBookEntries.front().id == slime);
    game.kingActivate(W_KING_BOOK_SORT);
    assert(game.kingBookEntries.front().id == golem);
    game.kingActivate(W_KING_BOOK_SORT);
    assert(game.kingBookEntries.front().id == slime);
    const int all = game.kingBookCount;
    game.kingActivate(W_KING_BOOK_CATEGORY);
    assert(game.kingBookCount == all - CLASS_COUNT);
    for (int family = 0; family < 5; ++family) {
        game.kingActivate(W_KING_BOOK_FAMILY);
        assert(game.kingBookCount > 0);
        for (int i = 0; i < game.kingBookCount; ++i) assert(game.kingBookEntries[i].family == family);
    }
    game.kingActivate(W_KING_BOOK_CATEGORY);
    assert(game.kingBookCount == CLASS_COUNT && game.kingBookPage == 0);
    game.kingActivate(W_KING_BOOK_NEXT);
    assert(game.kingBookPage == 1);
    game.kingActivate(W_KING_BOOK_NEXT);
    assert(game.kingBookPage == 1);
    game.kingActivate(W_KING_BOOK_PREV);
    assert(game.kingBookPage == 0);
    game.profile.kingRecords = before;
    game.kingActivate(W_KING_BACK);
}

void checkKingPlanningRoundTrip(Game& game) {
    struct Scenario { int difficulty, priorWave, wins, size; bool festival, returning, variant; };
    const Scenario scenarios[] = {
        {0, 1, 0, 1, false, true, false}, {1, 7, 2, 2, false, false, false},
        {2, 21, 20, 3, false, true, true}, {2, 23, 20, 2, true, false, true},
        {1, 29, 20, 3, false, false, false}, {2, 29, 20, 3, false, false, true},
    };
    const auto identity = [](const KingMemory& m) {
        return std::make_tuple(m.id, m.cls, m.level, m.personality, m.name, m.room, m.type);
    };
    game.mode = MODE_DEMON_KING;
    game.kingActive = true;
    game.kingNewRule = KingRule::Roguelike;
    for (const auto& scenario : scenarios) {
        game.kingNewDifficulty = scenario.difficulty;
        game.newKing();
        auto& k = game.king;
        k.shortRestriction = scenario.variant ? 2 : 0;
        k.longRestriction = 3;
        k.seed = 71517;
        k.serial = scenario.priorWave;
        k.wins = scenario.wins;
        k.festival = scenario.festival;
        k.treasureMap = scenario.returning;
        if (scenario.returning) k.memory.push_back({9, 2, 5, KP_CAUTIOUS, 1, 0, static_cast<int>(KingRoom::Curse)});
        assert(game.kingRecruit(2));
        const int dp = k.dp;
        const int party = game.kingParty();
        assert(party == scenario.size);
        std::array<KingMemory, 3> planned{};
        for (int i = 0; i < party; ++i) planned[i] = game.kingPreview(i);
        if (scenario.returning) assert(planned[0].id == 9);
        if (scenario.priorWave == 29) assert(planned[2].personality == KP_ZEALOT);
        const auto checkPlan = [&] {
            assert(k.phase == KingPhase::Invasion && k.party == party &&
                   k.serial == scenario.priorWave + 1 && k.dp == dp);
            for (int i = 0; i < party; ++i) assert(identity(k.trails[i].hero) == identity(planned[i]));
        };
        game.startInvasion();
        checkPlan();
        game.enterKingRoom();
        assert(game.state == State::Battle);
        if (party == 1) {
            assert(game.hero.cons[C_POTION] > 0);
            game.useConsumable(C_POTION);
            // The legacy solo path commits the remaining inventory when a room ends.
            k.potions = game.hero.cons[C_POTION];
            assert(game.hero.level == planned[0].level && static_cast<int>(game.hero.cls) == planned[0].cls);
        } else {
            for (int i = 0; i < party; ++i) {
                auto& h = game.partyFighters[i].hero;
                assert(h.level == planned[i].level && static_cast<int>(h.cls) == planned[i].cls);
                if (h.cons[C_POTION]) --h.cons[C_POTION];
            }
        }
        assert(game.saveKing());
        const auto checkpoint = readKeyValues(KING_FILE);
        assert(getInts(checkpoint, "invader").size() == 12 && getInts(checkpoint, "progress").size() == 14);
        assert(getInts(checkpoint, "partyProgress").size() == (party == 1 ? 0 : 42));
        assert(game.loadKing());
        checkPlan();
        if (party == 1) assert(k.potions == getInts(checkpoint, "progress")[8]);
        else {
            game.advanceKing();
            const auto progress = getInts(checkpoint, "partyProgress");
            for (int i = 0; i < party; ++i)
                assert(game.partyFighters[i].hero.cons[C_POTION] == progress[i * 14 + 13]);
        }
    }

    game.newKing();
    game.king.dp = 500;
    game.kingSelected = KING_THRONE;
    assert(game.kingRecruit(0) && game.kingRecruit(0) && game.kingRecruit(0));
    assert(game.kingRoomCapacity(0) == 3 && game.kingRoomCapacity(KING_THRONE) == 2);
    assert(game.king.roster.back().room == -1 && game.loadKing());
    assert(game.kingRoomCount(KING_THRONE) == 2 && game.king.roster.back().room == -1);
    game.king.roster.back().room = KING_THRONE;
    assert(game.saveKing());
    const auto invalid = readKeyValues(KING_FILE);
    assert(!game.loadKing());
    game.openKing();
    assert(game.state == State::KingStart && game.kingSlots[0].used);
    game.kingActivate(W_KING_SLOT + 0);
    assert(game.kingUnreadable && game.state == State::KingResults);
    game.kingActivate(W_KING_BACK);
    assert(readKeyValues(KING_FILE) == invalid);
    game.newKing();
    game.kingActive = false;
    assert(game.loadRun());
}

void checkHardDefense28(Game& g) {
    g.mode = MODE_DEMON_KING;
    g.kingActive = true;
    g.kingNewDifficulty = 2;
    g.kingNewRule = KingRule::Roguelike;
    g.newKing();
    g.king.shortRestriction = 2;
    g.king.longRestriction = 3;
    auto& k = g.king;
    assert(k.defense28());
    assert((kingWeightSlots(k, k.built, 0) == std::array<int, 3>{2, 0, 1}));
    assert((kingWeightSlots(k, k.built, 2) == std::array<int, 3>{1, 1, 1}));
    assert(kingGuard(k, k.built) == 3);
    assert((kingWeightSlots(k, k.built, 4) == std::array<int, 3>{0, 0, 2}));
    k.serial = 21;
    k.wins = 20;
    const auto disabledPreview = [&] {
        const int level = g.kingPreview(0).level;
        const auto slots = kingWeightSlots(k, k.built, 0);
        k.shortRestriction = 0;
        assert(g.kingPreview(0).level == level && kingWeightSlots(k, k.built, 0) == slots);
        k.shortRestriction = 2;
    };
    for (int diff : {0, 1}) {
        k.difficulty = diff;
        assert(!k.defense28());
        disabledPreview();
    }
    k.difficulty = 2;
    k.dailyDay = 20261206;
    assert(!k.defense28());
    disabledPreview();
    k.dailyDay = 0;
    k.festival = true;
    assert(g.kingParty() == 2 && kingAdvanceLevels(k, 22, 2, 0) == 0);
    k.festival = false;
    k.memory.push_back({4, 0, 6, KP_BRAVE, 0, 1, 0});
    const int returningLevel = g.kingPreview(0).level;
    k.shortRestriction = 0;
    const int returningBase = g.kingPreview(0).level;
    k.shortRestriction = 2;
    assert(returningLevel == returningBase + 2);
    k.trails[0].hero = g.kingPreview(0);
    k.serial = 22;
    k.party = 3;
    g.kingRemember(k.trails[0]);
    assert(k.memory.back().level == returningBase);
    k.memory.clear();
    k.trails = {};
    k.serial = k.wins = 0;
    k.party = 1;
    k.dp = 1000;
    g.kingSelected = 0;
    assert(g.kingRecruit(7) && g.kingRecruit(6) && g.kingRecruit(2));
    assert(k.roster[0].room == 0 && k.roster[1].room == -1 && k.roster[2].room == 0);
    k.roster[0].hp = 0;
    k.roster[0].recovery = 1;
    assert(g.kingCanAssign(0, k.roster[1]));
    k.roster[1].room = 0;
    g.kingHealDefender(k.roster[0]);
    assert(k.roster[0].room == -1 && k.roster[1].room == 0);
    // Build the three-room detour, then remove the shortcut.
    for (int i : {6, 7, 8}) { g.kingSelected = i; assert(g.kingEditRoom(true)); }
    assert(k.dp == 1000 - 110 - 75 - 25 - 45 - 50 - 55);
    g.kingSelected = 2;
    assert(g.kingEditRoom(false));
    assert(kingDistances(k.built, 0)[3] == 5 && kingGuard(k, k.built) == 3);
    assert((kingWeightSlots(k, k.built, 3) == std::array<int, 3>{0, 1, 2}));
    const auto layout = k.built;
    k.closedRoom = 7;
    assert((kingWeightSlots(k, layout, 3) == std::array<int, 3>{0, 1, 2}));

    for (int wave : {5, 6, 8, 9, 11, 12, 17, 18, 21, 22, 23, 24, 25, 29, 30}) {
        k.phase = KingPhase::Planning;
        k.completed = false;
        k.pendingEvent = k.closedRoom = -1;
        k.loot.clear();
        k.serial = wave - 1;
        k.wins = 20;
        k.memory.clear();
        k.festival = false;
        const int expected = wave / 6;
        for (int i = 0; i < 3; ++i) {
            const int actual = g.kingPreview(i).level;
            k.shortRestriction = 0;
            const int base = g.kingPreview(i).level;
            k.shortRestriction = 2;
            assert(actual - base == (wave < 9 || wave == 30 ? 0 : 1 + (wave >= 22 && i == (wave - 22) % 3)));
        }
        g.startInvasion();
        assert(k.phase == KingPhase::Invasion && k.serial == wave && k.party == 3);
        assert(g.saveKing() && g.loadKing());
        g.loadKingParty();
        for (const auto& f : g.partyFighters) assert(f.hero.cons[C_POTION] == expected);
        if (wave == 24 || wave == 30) {
            g.enterKingRoom();
            g.partyOrder[0] = 0;
            g.partyOrderSize = 1;
            g.partyCursor = 0;
            g.partyFighters[0].hero.hp = 1;
            g.playPartyTurn(-1);
            assert(g.partyFighters[0].hero.cons[C_POTION] == expected - 1);
            assert(g.partyFighters[1].hero.cons[C_POTION] == expected);
            assert(g.saveKing() && g.loadKing());
            g.advanceKing();
            g.enterKingRoom();
            assert(g.partyFighters[0].hero.cons[C_POTION] == expected - 1);
        }
    }
    // Use a late-wave solo formation without overriding its threat/party rules.
    k.phase = KingPhase::Planning;
    k.completed = false;
    k.pendingEvent = -1;
    k.loot.clear();
    k.serial = 23;
    k.wins = 0;
    g.startInvasion();
    assert(k.party == 1 && k.potions == 4);
    g.enterKingRoom();
    g.hero.hp = 1;
    const int hp = g.hero.maxHp;
    g.useConsumable(C_POTION);
    assert(g.hero.hp == 1 + (hp * 12 + 99) / 100 && k.potions == 3);
    assert(g.saveKing() && g.loadKing());
    g.advanceKing();
    g.enterKingRoom();
    assert(g.hero.cons[C_POTION] == 3);
    g.kingActive = false;
    assert(g.loadRun());
}

void checkKingDaily(Game& game) {
    const auto campaign = readKeyValues(KING_FILE);
    game.mode = MODE_DEMON_KING;
    game.dailyOverride = 20261205;
    game.openKingDaily();
    assert(game.state == State::KingDaily && game.kingDailySlot);
    const int choice = game.kingDailyRecruit(0);
    const int recruited = game.profile.kingRecords[static_cast<int>(KING_RECRUITS[choice].kind)][0];
    assert(writeFile(KING_DAILY_FILE, "unreadable bytes!"));
    const auto readBytes = [](const fs::path& path) {
        std::ifstream in(path, std::ios::binary);
        return std::string(std::istreambuf_iterator<char>(in), {});
    };
    const auto dailyFile = dataFile(KING_DAILY_FILE);
    auto backup = dailyFile;
    backup += ".unreadable.bak";
    const int oldTries = game.profile.kingDailyTries;
    game.openKingDaily();
    assert(game.kingUnreadable);
    game.kingActivate(W_KING_DAILY_RECRUIT);
    game.kingActivate(W_KING_DAILY_BEGIN);
    game.startKingDaily(0);
    assert(readBytes(dailyFile) == "unreadable bytes!" && game.profile.kingDailyTries == oldTries);
    game.kingActivate(W_KING_DAILY_BACKUP);
    assert(!game.kingUnreadable && readBytes(backup) == "unreadable bytes!");
    assert(readBytes(dailyFile) == "unreadable bytes!");
    game.kingActivate(W_KING_DAILY_RECRUIT);
    assert(game.state == State::KingDaily && game.profile.kingDailyTries == oldTries);
    game.kingActivate(W_KING_DAILY_BEGIN);
    assert(game.state == State::KingDungeon && game.king.dailyOfficial && game.kingGoal() == 10);
    assert(game.king.roster.front().recruit == choice && game.profile.kingDailyTries == 1);
    assert(game.profile.kingRecords[static_cast<int>(KING_RECRUITS[choice].kind)][0] == recruited + 1);
    const auto seed = game.king.seed;
    const auto plan = game.kingPreview(0);
    const auto built = game.king.built;
    const auto room = game.king.slots[2].type;
    for (int n = 1; n <= KING_DAILY_LENGTH; ++n) {
        game.startInvasion();
        assert(game.king.serial == n && game.king.phase == KingPhase::Invasion);
        game.king.trails[0].result = 1;
        game.finishInvasion(true);
        assert(game.king.completed == (n == KING_DAILY_LENGTH));
        assert(game.king.pendingEvent == -1);
        if (!game.king.completed) game.kingActivate(W_KING_NEXT);
    }
    assert(game.profile.kingDailyBest == game.kingDailyScore() && game.profile.kingDailyBest > 0);
    assert(game.loadKing() && game.king.completed && game.king.dailyOfficial);
    const int official = game.profile.kingDailyBest;
    game.kingActivate(W_KING_NEXT);
    assert(game.state == State::KingDaily);
    game.startKingDaily(0);
    assert(!game.king.dailyOfficial && game.profile.kingDailyTries == 2);
    assert(game.king.seed == seed && game.king.built == built && game.king.slots[2].type == room);
    const auto replay = game.kingPreview(0);
    assert(plan.cls == replay.cls && plan.level == replay.level && plan.personality == replay.personality);
    game.startInvasion();
    game.finishInvasion(false);
    assert(game.profile.kingDailyBest == official);
    assert(readKeyValues(KING_FILE) == campaign);
    const auto records = game.profile.kingRecords;
    game.loadProfile();
    assert(game.profile.kingRecords == records && game.profile.kingDailyTries == 2 && game.profile.kingDailyBest == official);
    game.dailyOverride = 0;
    game.kingActivate(W_KING_BACK);
    game.kingDailySlot = false;
}

void checkDemonKing(Game& game) {
    game.mode = 0;
    game.difficulty = 1;
    game.newRun(ClassType::Swordsman);
    game.saveRun();
    const auto adventure = readKeyValues(SAVE_FILE);
    const auto bestiary = game.profile.bestiary;
    game.mode = MODE_DEMON_KING;
    game.openKing();
    assert(game.state == State::KingSetup);
    game.kingActivate(W_KING_RULE + 2);
    assert(game.kingNewRule == KingRule::Persistent);
    game.kingActivate(W_KING_RULE);
    game.kingActivate(W_KING_CONFIRM);
    assert(game.state == State::KingDifficulty);
    game.kingActivate(W_KING_DIFFICULTY + 2);
    assert(game.kingNewDifficulty == 2);
    game.kingActivate(W_KING_DIFFICULTY + 1);
    game.kingActivate(W_KING_CONFIRM);
    assert(game.kingActive && game.state == State::KingDungeon && game.king.dp == KING_START_DP);
    assert(!game.kingRecruit(10) && game.king.roster.empty());
    game.kingActivate(W_KING_SHOP);
    game.kingActivate(W_KING_RECRUIT_ITEM + 2);
    game.kingActivate(W_KING_RECRUIT_ITEM + 2);
    assert(game.king.roster.empty());
    game.kingActivate(W_KING_BUY);
    game.kingActivate(W_KING_BUY);
    assert(game.king.roster.size() == 1 && game.king.roster.front().id == 1 && game.king.dp == KING_START_DP - 25);
    game.kingActivate(W_KING_BACK);
    assert(game.loadKing() && game.king.roster.front().hp == ENEMIES[static_cast<int>(EnemyKind::Skeleton)].hp);
    game.kingActivate(W_KING_ROOM + 1);
    game.kingActivate(W_KING_SET_ROOM + static_cast<int>(KingRoom::Trap));
    game.kingActivate(W_KING_TRAP);
    assert(game.king.slots[1].upgraded);

    {   // Saved campaigns live in slots: continue one, start a new one without losing the old, delete one.
        const int savedDp = game.king.dp;
        assert(game.kingSlot == 0);
        game.kingActivate(W_KING_BACK);   // room menu -> dungeon
        game.kingActivate(W_KING_BACK);   // dungeon -> main menu
        assert(!game.kingActive && game.state == State::Menu);
        game.mode = MODE_DEMON_KING;
        game.openKing();
        assert(game.state == State::KingStart && game.kingSlots[0].used && game.kingSlots[0].readable);
        assert(!game.kingSlots[1].used && !game.kingSlots[2].used && game.kingFreeSlot() == 1);
        game.layoutWidgets();
        game.kingActivate(W_KING_NEW_CAMPAIGN);
        assert(game.state == State::KingSetup && !game.kingReplacing && game.kingNewSlot == 1);
        game.kingActivate(W_KING_CANCEL);
        assert(game.state == State::KingStart);
        game.kingActivate(W_KING_SLOT + 0);
        assert(game.state == State::KingDungeon && game.king.dp == savedDp && game.king.slots[1].upgraded && game.kingSlot == 0);
        game.king.command = false;
        game.king.speed = 4;
        const auto beforeInvasion = game.king;
        game.startInvasion();
        assert(game.king.phase == KingPhase::Invasion);
        for (int frame = 0; frame < 3 && game.king.phase == KingPhase::Invasion; ++frame) game.update(.05f);
        assert(game.king.phase == KingPhase::Invasion && game.saveKing());
        game.kingActivate(W_KING_BACK);
        assert(!game.kingActive);
        game.openKing();
        assert(game.state == State::KingStart && game.kingSlots[0].invading);
        game.kingActivate(W_KING_SLOT + 0);
        assert(game.king.phase == KingPhase::Invasion && (game.state == State::Battle || game.state == State::KingTravel));
        for (int frame = 0; frame < 30000 && game.king.phase == KingPhase::Invasion; ++frame) game.update(.12f);
        assert(game.state == State::KingResults);
        // After the Final Assault: keep playing or go to the menu; a new campaign goes to a free slot.
        game.king.completed = game.king.showVictory = true;
        game.king.loot.clear();
        assert(game.saveKing());
        const auto wonCampaign = readKeyValues(KING_SLOT_FILES[0]);
        game.layoutWidgets();
        game.kingActivate(W_KING_NEW);
        assert(game.state == State::KingSetup && !game.kingReplacing && game.kingNewSlot == 1);
        game.kingActivate(W_KING_CANCEL);
        assert(game.state == State::KingResults);
        game.kingActivate(W_KING_NEW);
        game.kingActivate(W_KING_CONFIRM);
        assert(game.state == State::KingDifficulty);
        game.kingActivate(W_KING_CONFIRM);
        assert(game.state == State::KingDungeon && !game.king.completed && game.king.serial == 0 && game.king.dp >= KING_START_DP);
        assert(game.kingSlot == 1 && fileExists(KING_SLOT_FILES[1]) && readKeyValues(KING_SLOT_FILES[0]) == wonCampaign);
        // The lobby shows both; the won one says so. Delete needs two presses.
        game.kingActivate(W_KING_BACK);
        game.openKing();
        assert(game.state == State::KingStart && game.kingSlots[0].completed && game.kingSlots[1].used && game.kingFreeSlot() == 2);
        game.layoutWidgets();
        game.kingActivate(W_KING_SLOT_DELETE + 1);
        assert(fileExists(KING_SLOT_FILES[1]) && game.kingDeleteArm == 1);
        game.kingActivate(W_KING_SLOT_DELETE + 1);
        assert(!fileExists(KING_SLOT_FILES[1]) && !game.kingSlots[1].used && game.kingDeleteArm == -1);
        assert(readKeyValues(KING_SLOT_FILES[0]) == wonCampaign);
        // An empty slot card starts a new campaign there; with every slot used, New campaign is gone.
        for (int slot : {1, 2}) {
            game.kingActivate(W_KING_SLOT + slot);
            assert(game.state == State::KingSetup && game.kingNewSlot == slot);
            game.kingActivate(W_KING_CONFIRM);
            game.kingActivate(W_KING_CONFIRM);
            assert(game.state == State::KingDungeon && game.kingSlot == slot && fileExists(KING_SLOT_FILES[slot]));
            game.kingActivate(W_KING_BACK);
            game.openKing();
        }
        game.layoutWidgets();
        assert(game.kingFreeSlot() < 0 && std::none_of(game.widgets.begin(), game.widgets.end(),
               [](const Widget& w) { return w.id == W_KING_NEW_CAMPAIGN; }));
        // A fallen Roguelite passes its Vault on once: the old save keeps the campaign but not the items.
        game.kingActivate(W_KING_SLOT_DELETE + 2);
        game.kingActivate(W_KING_SLOT_DELETE + 2);
        game.kingActivate(W_KING_SLOT + 1);
        assert(game.kingSlot == 1 && game.state == State::KingDungeon);
        game.king.rule = KingRule::Roguelite;
        game.king.lost = true;
        game.king.phase = KingPhase::Results;
        game.king.vault.clear();
        game.king.vault.push_back(genItem(0, R_EPIC, 8, ClassType::Swordsman));
        assert(game.saveKing());
        game.state = State::KingResults;
        game.kingActivate(W_KING_NEW);
        assert(game.state == State::KingSetup && game.kingNewSlot == 2 && game.kingNewRule == KingRule::Roguelite);
        game.kingActivate(W_KING_CONFIRM);
        game.kingActivate(W_KING_CONFIRM);
        const auto epic = [](const Item& it) { return it.rarity == R_EPIC; };
        assert(game.kingSlot == 2 && std::count_if(game.king.recovered.begin(), game.king.recovered.end(), epic) +
                                     std::count_if(game.king.vault.begin(), game.king.vault.end(), epic) >= 1);
        game.kingSlot = 1;
        assert(game.loadKing() && game.king.lost && game.king.vault.empty() && game.king.recovered.empty());
        // Back to slot 1 alone, with the planning state the rest of the checks expect.
        for (int slot : {1, 2}) { std::error_code ec; fs::remove(dataFile(KING_SLOT_FILES[slot]), ec); }
        game.kingSlot = 0;
        game.king = beforeInvasion;
        assert(game.saveKing());
        game.state = State::KingDungeon;
    }

    for (int wins : {0, 2, 5}) {
        game.newKing();
        game.king.wins = wins;
        game.king.command = false;
        game.king.speed = 4;
        game.startInvasion();
        const int expected = wins == 0 ? 1 : wins == 2 ? 2 : 3;
        assert(game.king.party == expected && game.king.phase == KingPhase::Invasion);
        assert(game.loadKing() && game.king.phase == KingPhase::Invasion);
        game.advanceKing();
        for (int frame = 0; frame < 30000 && game.king.phase == KingPhase::Invasion; ++frame)
            game.update(.12f);
        assert(game.state == State::KingResults && game.king.phase == KingPhase::Results);
        const int dp = game.king.dp;
        const auto result = game.king.earned;
        game.finishInvasion(true);
        assert(game.king.dp == dp && dp == KING_START_DP + result);
        assert(game.loadKing() && game.king.phase == KingPhase::Results && game.king.dp == dp);
        assert(game.profile.bestiary == bestiary);
    }
    game.newKing();
    game.king.wins = 5;
    game.king.command = false;
    game.king.dp = KING_RECRUITS[10].price - 1;
    assert(!game.kingRecruit(10));
    game.king.dp = 700;
    assert(game.kingRecruit(7) && game.kingRecruit(7) && game.kingRecruit(7));
    game.kingSelected = 1;
    assert(game.kingRecruit(7) && game.kingRecruit(7) && game.kingRecruit(7));
    game.startInvasion();
    for (int frame = 0; frame < 30000 && game.king.phase == KingPhase::Invasion; ++frame)
        game.update(.12f);
    assert(game.state == State::KingResults && !game.king.lost && game.king.invader == 3 && game.king.wins == 6);
    int totalKills = 0;
    for (int kills : game.king.kills) totalKills += kills;
    assert(totalKills + game.king.fled == 3 && game.king.earned == game.kingReward());
    game.newKing();
    game.king.dp = 1000;
    assert(game.kingRecruit(0));
    game.king.roster[0].xp = 48;
    const int oldHp = game.kingDefenderMax(game.king.roster[0]);
    assert(game.kingEvolve(0) && game.king.roster[0].id == 1 && game.king.roster[0].room == 0);
    assert(game.kingDefenderMax(game.king.roster[0]) > oldHp);
    game.king.xp = 100;
    assert(game.king.level() == 6 && game.kingPendingPerk() == 0);
    game.kingActivate(W_KING_PERKS);
    game.kingActivate(W_KING_PERK + 2);
    assert(game.kingPendingPerk() == 1 && game.king.perks[0] == 2);
    assert(game.loadKing() && game.king.roster[0].evolved && game.king.perks[0] == 2);

    for (const auto rule : {KingRule::Roguelike, KingRule::Roguelite, KingRule::Persistent}) {
        game.kingNewRule = rule;
        game.newKing();
        game.king.dp = 11;
        game.king.wins = 9;
        game.king.phase = KingPhase::Invasion;
        game.king.waveThreat = 3;
        game.finishInvasion(false);
        assert(game.loadKing() && game.king.lost && game.king.rule == rule);
        if (rule == KingRule::Persistent) {
            assert(game.king.dp >= 30 && game.kingThreat() == 2);
            game.king.pendingEvent = -1;
            game.kingActivate(W_KING_NEXT);
            assert(game.king.phase == KingPhase::Planning && !game.king.lost);
        } else {
            assert(game.king.dp == 11);
            game.kingActivate(W_KING_NEW);
            assert(game.state == State::KingSetup && !game.kingReplacing && game.kingNewSlot == 1);
            game.kingActivate(W_KING_CANCEL);
            assert(game.state == State::KingResults && game.kingSlot == 0 && game.loadKing() && game.king.wins == 9);
        }
    }

    game.kingNewRule = KingRule::Roguelite;
    game.newKing();
    assert(game.king.dp == KING_START_DP + game.profile.demonKingBest / 3 * 10);
    game.kingNewRule = KingRule::Roguelike;
    game.newKing();
    game.king.slots[0].type = KingRoom::Curse;
    game.king.slots[1].type = KingRoom::Treasure;
    game.kingSelected = 2;
    assert(game.kingRecruit(7));
    game.king.roster[0].hp = 1;
    game.startInvasion();
    game.enterKingRoom();
    assert(game.king.room == 1 && game.king.curseMask != 0);
    game.enterKingRoom();
    assert(game.king.room == 2);
    game.enterKingRoom();
    assert(game.state == State::Battle && game.foes()[0].hp >= game.foes()[0].maxHp * 3 / 10);
    for (int i = 0; i < 100 && !game.kingWaiting(); ++i) game.update(.12f);
    assert(game.kingWaiting());
    game.hero.hp = 1;
    game.hero.dodge = 0;
    game.kingActivate(W_KING_ATTACK);
    for (int i = 0; i < 160 && game.king.phase == KingPhase::Invasion; ++i) game.update(.12f);
    assert(game.king.phase == KingPhase::Results && !game.king.lost && game.king.treasureBonus == 20);
    assert(game.king.roster[0].xp > 0 && game.king.xp > 0);

    game.newKing();
    game.startInvasion();
    while (game.state == State::KingTravel) game.enterKingRoom();
    assert(game.king.command && game.foes()[0].demonKing);
    game.onFoeDeath(0, 0.f);
    game.finishKingBattle();
    assert(game.state == State::KingResults && game.king.lost);

    game.newKing();
    auto oldCampaign = readKeyValues(KING_FILE);
    for (const char* key : {"kingFinal", "kingLevels", "kingRoomDamage", "kingDefenderKills", "kingRetiredBest", "kingRecovered"}) oldCampaign.erase(key);
    auto writeLegacy = [&] {
        std::ostringstream legacy;
        for (const auto& [key, value] : oldCampaign) legacy << key << ' ' << value << '\n';
        return writeFile(KING_FILE, legacy.str());
    };
    assert(writeLegacy() && game.loadKing());
    assert(game.king.speed == 1 && game.king.slots[KING_THRONE].level == 1);
    for (const char* key : {"kingVault", "kingLoot", "kingGear", "kingEvents", "kingEventItem", "kingEntered", "kingLootTaken"})
        oldCampaign.erase(key);
    assert(writeLegacy() && game.loadKing() && game.king.vault.empty());
    for (const char* key : {"grid", "route", "history", "memories", "trails", "kingDifficulty"}) oldCampaign.erase(key);
    assert(writeLegacy() && game.loadKing() && game.king.built == 31 && game.king.history.empty());
    oldCampaign.erase("progress");
    oldCampaign.erase("defenderProgress");
    oldCampaign.erase("partyProgress");
    assert(writeLegacy() && game.loadKing());
    assert(game.king.command && game.king.rule == KingRule::Roguelike && game.king.level() == 1);
    game.kingActivate(W_KING_BACK);
    assert(readKeyValues(SAVE_FILE) == adventure && game.loadRun() && game.mode == 0);
}

void checkKingGrid(Game& game) {
    game.frontMenu = true;
    game.state = State::Menu;
    game.activate(W_HOME_HEROES);
    game.activate(W_HERO_STORY + MODE_DAILY);
    assert(!game.frontMenu && game.mode == MODE_DAILY);
    game.activate(W_HOME_BACK);
    game.activate(W_HOME_MEDALS);
    game.activate(W_MEDAL_KING);
    assert(game.state == State::Medals && game.demonMedals);
    game.activate(W_HOME_BACK);
    game.activate(W_HOME_KING);
    game.openKing();
    game.kingNewRule = KingRule::Roguelike;
    game.kingNewDifficulty = 1;
    game.newKing();
    game.kingSelected = 2;
    assert(!game.kingEditRoom(false));
    game.kingSelected = 11;
    const unsigned base = game.king.built;
    // Slot 11 is attached to room 2. It is disconnected if that intermediate room is absent.
    assert(!kingLayoutValid((base & ~(1u << 2)) | (1u << 11)));
    for (int i : {5, 6, 7, 8, 9}) {
        game.king.dp = 1000;
        game.kingSelected = i;
        assert(game.kingEditRoom(true));
    }
    game.king.slots[5].type = KingRoom::Treasure;
    game.kingSelected = 1;
    assert(game.kingRecruit(0));
    auto m = game.kingPreview(0);
    for (int personality : {KP_BRAVE, KP_GREEDY, KP_CAUTIOUS, KP_HUNTER, KP_ZEALOT}) {
        m.personality = personality;
        game.king.slots[1].type = personality == KP_CAUTIOUS ? KingRoom::Trap : KingRoom::Combat;
        const int room = game.kingPickRoom(0, 1, m);
        assert(room == (personality == KP_BRAVE || personality == KP_ZEALOT ? 1 : 5));
    }
    int room = 0;
    unsigned visited = 1;
    while (room != KING_THRONE) {
        room = game.kingPickRoom(room, visited, m);
        assert(room > 0 && !(visited & (1u << room)));
        visited |= 1u << room;
    }
    assert(game.saveKing() && game.loadKing() && game.king.built != base);

    game.king.branching = true;
    game.king.phase = KingPhase::Invasion;
    game.king.invader = 0;
    game.king.party = 1;
    game.king.room = 1;
    game.king.hp = 1;
    game.hero.maxHp = 100;
    game.king.trails[0].hero.personality = KP_CAUTIOUS;
    game.king.trails[0].visited = 3;
    game.king.trails[0].worst = 1;
    game.king.serial = 1;
    while (((199u * game.king.serial + 59u) ^ ((199u * game.king.serial + 59u) >> 5)) % 100 >= 75) ++game.king.serial;
    game.kingFinishTrail(false);
    assert(game.king.fled == 1 && game.king.memory.size() == 1 && game.king.trails[0].result == 2);
    assert(game.king.lootTaken == 0 && game.king.loot.empty());
    assert(game.kingReward() < game.king.earned + 20);
    const int memoryId = game.king.memory.front().id;
    game.king.serial |= 1;
    const auto returning = game.kingPreview(0);
    assert(returning.id == memoryId && returning.level > game.king.memory.front().level);
    game.king.phase = KingPhase::Invasion;
    game.king.invader = 0;
    game.king.room = 1;
    game.king.fled = 0;
    game.king.trails[0].hero = returning;
    game.kingFinishTrail(true);
    assert(game.king.bounty == 35 && game.king.memory.empty());
    const int dp = game.king.dp;
    assert(game.loadKing() && game.king.bounty == 35);
    game.finishInvasion(true);
    assert(game.king.dp == dp);
    for (int i = 0; i < 25; ++i) {
        ++game.king.serial;
        game.king.phase = KingPhase::Invasion;
        game.finishInvasion(true);
    }
    assert(game.loadKing() && game.king.history.size() == 20 && game.king.history.front().serial == game.king.serial);
    game.kingActivate(W_KING_BACK);
    game.frontMenu = false;
    assert(game.loadRun());
}

void checkRenderResourceLifetime(Game& game) {
    game.kingActive = false;
    game.state = State::Menu;
    g_art.unloadSmith();
    assert(!g_art.smithPic(0));
    g_art.loadSmith();
    assert(g_art.smithPic(0));
    assert(!g_art.fireMotion.attempted && !g_art.smithMotion.attempted);
    assert(serviceFrame(0.f, FIREMOTION_FRAME_END_MS) == 0);
    assert(serviceFrame(.034f, SMITHMOTION_FRAME_END_MS) == 0);
    assert(serviceFrame(.081f, SMITHMOTION_FRAME_END_MS) == 1);
    assert(serviceFrame(.650f, SMITHMOTION_FRAME_END_MS) == 12);
    assert(serviceFrame(1.430f, SMITHMOTION_FRAME_END_MS) == 0);
    assert(g_art.servicePic(g_art.fireMotion, "firemotion_", FIREMOTION_FRAME_END_MS, .5f));
    assert(g_art.servicePic(g_art.smithMotion, "smithmotion_", SMITHMOTION_FRAME_END_MS, .65f));
    g_art.loadHeroMotion(ClassType::Swordsman);
    assert(g_art.heroPic(ClassType::Swordsman, HF_ATTACK));
    assert(g_art.bgPic(static_cast<int>(Theme::Bones)));
    game.draw();
    assert(!g_art.smithPic(0) && g_art.bgLoaded == -1);
    assert(!g_art.fireMotion.attempted && !g_art.smithMotion.attempted);
    assert(!g_art.heroPic(ClassType::Swordsman, HF_ATTACK));
    assert(g_art.heroPic(ClassType::Swordsman, HF_IDLE));
    g_art.loadHeroMotion(ClassType::Swordsman);
    assert(g_art.heroPic(ClassType::Swordsman, HF_ATTACK));
}

void checkKingTreasures(Game& game) {
    game.kingNewRule = KingRule::Roguelike;
    game.kingNewDifficulty = 1;
    game.newKing();
    game.king.dp = 2000;
    assert(game.kingRecruit(0));
    Item gear = genItem(SLOT_RING, R_EPIC, 5, ClassType::Swordsman);
    gear.stat[ST_HP] = 16;
    gear.stat[ST_ATK] = 8;
    game.king.vault.assign(KING_VAULT_LIMIT, gear);
    game.hero = Hero{};
    game.hero.equip[SLOT_RING] = gear;
    game.king.phase = KingPhase::Invasion;
    game.king.waveThreat = 4;
    game.king.seed = 33;
    for (int i = 1; i <= 100 && game.king.loot.empty(); ++i) {
        game.king.serial = i;
        game.kingDropLoot();
    }
    assert(game.king.vault.size() == KING_VAULT_LIMIT && game.king.loot.size() == 1);
    assert(game.saveKing() && game.loadKing() && game.king.loot.size() == 1);
    assert(!game.kingDisposeItem(0, true));
    game.king.phase = KingPhase::Results;
    const int before = game.king.dp;
    assert(game.kingDisposeItem(0, true));
    assert(game.king.vault.size() == KING_VAULT_LIMIT && game.king.loot.empty());
    assert(game.loadKing() && game.king.dp == before + 40);
    assert(!game.kingDisposeItem(KING_VAULT_LIMIT, true) && game.king.dp == before + 40);
    game.king.phase = KingPhase::Planning;
    game.kingManagedUnit = 0;
    const int hp = game.kingDefenderMax(game.king.roster[0]);
    assert(game.kingGearChange(0) && game.kingDefenderMax(game.king.roster[0]) == hp + 4);
    assert(game.king.vault.size() == KING_VAULT_LIMIT - 1);
    game.king.roster[0].xp = 48;
    assert(game.kingEvolve(0) && game.loadKing() && game.king.roster[0].gear.stat[ST_HP] == 16);
    assert(game.kingGearChange(-1) && game.king.vault.size() == KING_VAULT_LIMIT && !game.king.roster[0].gear.valid());
    assert(game.kingGearChange(0) && game.kingRemoveDefender() && game.king.vault.size() == KING_VAULT_LIMIT);

    for (const int pair : {0, 1, 2, 6, 8}) {
        game.newKing();
        game.king.dp = 2000;
        assert(game.kingRecruit(pair) && game.kingRecruit(pair));
        const auto family = KING_RECRUITS[pair].family;
        assert(game.kingSynergies(0)[static_cast<int>(family)] == 10);
        assert(game.kingSynergies(1)[static_cast<int>(family)] == 0);
        Enemy enemy;
        enemy.maxHp = 100; enemy.def = 20; enemy.atk = 20;
        game.kingApplySynergy(enemy, family, 10);
        switch (family) {
            case KingFamily::Beast: assert(enemy.dodgeBonus == 10); break;
            case KingFamily::Undead: assert(enemy.maxHp == 110); break;
            case KingFamily::Brute: assert(enemy.def == 22); break;
            case KingFamily::Arcane: assert(enemy.kingMagic == 2); break;
            case KingFamily::Fiend: assert(enemy.atk == 22); break;
        }
        assert(game.kingRecruit(pair));
        assert(game.kingSynergies(0)[static_cast<int>(family)] == 15);
        game.king.roster.front().recovery = 1;
        assert(game.kingSynergies(0)[static_cast<int>(family)] == 10);
    }

    for (int event = 0; event < static_cast<int>(KingEvent::Count); ++event) {
        for (int choice = 0; choice < 3; ++choice) {
            game.newKing();
            game.king.rule = KingRule::Persistent;
            game.king.dp = 1000;
            assert(game.kingRecruit(0));
            for (int room : {5, 6, 7, 8, 9}) {
                game.kingSelected = room;
                assert(game.kingEditRoom(true));
            }
            game.king.serial = 5;
            const int caveRoom = game.kingCaveRoom();
            assert(caveRoom >= 0);
            game.king.phase = KingPhase::Results;
            game.king.pendingEvent = event;
            game.king.eventItem = gear;
            if (!game.kingEventAllowed(choice)) continue;
            assert(game.saveKing() && game.loadKing() && game.king.pendingEvent == event);
            const int available = game.king.dp;
            assert(game.kingChooseEvent(choice));
            assert(!game.kingChooseEvent(choice) && game.loadKing() && game.king.pendingEvent < 0);
            if (choice == 0) assert(game.king.dp == available - KING_EVENTS[event].cost);
            if (choice == 2) assert(game.king.dp == available + (event == static_cast<int>(KingEvent::Spy) ? 18 : 12));
            switch (static_cast<KingEvent>(event)) {
                case KingEvent::Merchant: assert(game.king.vault.size() == (choice == 0 ? 1u : 0u)); break;
                case KingEvent::Deserters: assert(game.king.roster.size() == (choice == 0 ? 2u : 1u)); break;
                case KingEvent::Plague: assert(game.king.plague == (choice == 1)); break;
                case KingEvent::Festival: assert(game.king.festival == (choice == 0)); break;
                case KingEvent::Spy: assert(game.king.scoutUntil == (choice == 0 ? 8 : 0)); break;
                case KingEvent::CaveIn: assert(game.king.closedRoom == (choice == 1 ? caveRoom : -1)); break;
                case KingEvent::Ritual: assert(game.king.xp == (choice == 0 ? 20 : 0)); break;
                case KingEvent::TreasureMap: assert(game.king.treasureMap == (choice == 0)); break;
                case KingEvent::Count: break;
            }
            assert(kingLayoutValid(game.kingOpenRooms()) && kingHasCombat(game.king, game.kingOpenRooms()));
        }
    }
    game.king.rule = KingRule::Persistent;
    game.king.phase = KingPhase::Results;
    game.king.lost = true;
    game.king.dp = 30;
    game.king.eventItem = gear;
    game.king.pendingEvent = static_cast<int>(KingEvent::Merchant);
    assert(!game.kingEventAllowed(0) && game.kingChooseEvent(1) && game.king.dp == 30);
    game.king.seed = 235;
    game.king.serial = 7;
    game.kingScheduleEvent();
    const int scheduled = game.king.pendingEvent;
    game.kingScheduleEvent();
    assert(game.king.pendingEvent == scheduled);
    game.king.history.assign(20, KingHistory{});
    game.kingHistoryPage = 0;
    game.state = State::KingHistory;
    for (int i = 0; i < 7; ++i) game.kingActivate(W_KING_HISTORY_NEXT);
    assert(game.kingHistoryPage == 3);
    game.kingActivate(W_KING_HISTORY_PREV);
    assert(game.kingHistoryPage == 2);
    game.kingActive = false;
    assert(game.loadRun());
}

void checkKingPartFive(Game& game) {
    game.mode = MODE_DEMON_KING;
    game.kingActive = true;
    game.kingNewRule = KingRule::Roguelike;
    game.kingNewDifficulty = 1;
    game.newKing();
    game.king.dp = 500;
    game.kingSelected = KING_THRONE;
    const int queenBase = game.kingMaxHp();
    assert(game.kingUpgradeRoom() && game.king.dp == 465);
    assert(game.kingMaxHp() == queenBase * 110 / 100);
    assert(game.kingUpgradeRoom() && game.king.dp == 395);
    assert(game.kingMaxHp() == queenBase * 120 / 100 && !game.kingUpgradeRoom());
    game.king.xp = 100;
    assert(game.kingMaxHp() > queenBase * 120 / 100);
    game.king.kingHp -= 9;
    const int queenHp = game.king.kingHp;
    assert(game.saveKing() && game.loadKing() && game.king.kingHp == queenHp);

    game.kingSelected = 1;
    assert(game.kingUpgradeRoom() && game.kingRoomUpgradeRefund(1) == 17);
    int budget = game.king.dp;
    game.state = State::KingRoomMenu;
    game.kingActivate(W_KING_SET_ROOM + 1);
    assert(game.king.slots[1].type == KingRoom::Trap && game.king.slots[1].level == 1);
    assert(game.king.dp == budget + 17 - 25);
    game.kingSelected = 5;
    assert(game.kingEditRoom(true) && game.kingUpgradeRoom() && game.kingUpgradeRoom());
    budget = game.king.dp;
    assert(game.kingEditRoom(false) && game.king.dp == budget + 52 && game.king.slots[5].level == 1);

    game.kingSelected = KING_THRONE;
    assert(game.kingRecruit(0));
    game.king.command = false;
    game.startInvasion();
    game.king.room = KING_THRONE;
    game.enterKingRoom();
    assert(game.foeCount() == 1 && !game.foes()[0].demonKing);
    game.foes()[0].hp = 0;
    game.result = BattleResult::Won;
    game.finishKingBattle();
    assert(game.king.rulerStage == 1 && game.state == State::KingTravel);
    game.enterKingRoom();
    // the Demon King stands at the Queen's side, rested for every throne fight
    assert(game.foeCount() == 2 && game.foes()[0].kind == EnemyKind::Queen && game.foes()[0].demonKing);
    assert(game.foes()[1].kind == EnemyKind::DemonKing && !game.foes()[1].demonKing && game.foes()[1].hp == game.foes()[1].maxHp);
    assert(game.foes()[1].maxHp == game.foes()[0].maxHp * 60 / 100);
    assert(game.foeName(game.foes()[0]) == "Demon Queen");
    assert(game.foes()[0].hp == queenHp);
    game.foes()[0].hp -= 3;
    game.result = BattleResult::Lost;
    game.finishKingBattle();
    assert(game.king.phase == KingPhase::Results && !game.king.lost && game.king.wins == 1);
    const int remaining = game.king.kingHp;
    assert(game.loadKing() && game.king.kingHp == remaining);

    const Item gear = genItem(SLOT_ARMOR, R_EPIC, 5, ClassType::Swordsman);
    for (auto rule : {KingRule::Roguelike, KingRule::Roguelite, KingRule::Persistent}) {
        game.newKing();
        game.king.rule = rule;
        assert(game.kingRecruit(0));
        game.king.roster[0].gear = gear;
        game.king.phase = KingPhase::Invasion;
        game.finishInvasion(false);
        assert(game.loadKing());
        assert(game.king.roster[0].gear.valid() == (rule == KingRule::Persistent));
        assert(game.king.vault.size() == (rule == KingRule::Roguelite ? 1u : 0u));
        if (rule != KingRule::Roguelite) assert(!game.kingDisposeItem(0, true));
        else {
            game.state = State::KingVault;
            game.kingActivate(W_KING_VAULT_ITEM);
            budget = game.king.dp;
            game.kingActivate(W_KING_SELL_ITEM);
            assert(game.kingSellConfirm && game.king.dp == budget);
            game.kingActivate(W_KING_SELL_ITEM);
            assert(!game.kingSellConfirm && game.king.dp == budget + 40 && game.king.vault.empty());
        }
    }

    game.newKing();
    game.king.dp = 2000;
    game.king.roster.resize(KING_ROSTER_LIMIT);
    game.king.previousEvent = static_cast<int>(KingEvent::Plague);
    int scheduled = 0;
    for (int serial = 1; serial <= 120; ++serial) {
        game.king.serial = serial;
        game.kingScheduleEvent();
        const int event = game.king.pendingEvent;
        if (event < 0) continue;
        ++scheduled;
        assert(event != game.king.previousEvent && event != static_cast<int>(KingEvent::CaveIn));
        assert(event != static_cast<int>(KingEvent::Deserters) && event != static_cast<int>(KingEvent::TreasureMap));
    }
    assert(scheduled > 0);

    int speed = 1;
    for (int seed : {851, 71517, 4215}) {
        game.newKing();
        game.king.seed = seed;
        game.king.speed = 1;
        game.king.command = false;
        assert(game.kingRecruit(0));
        const auto planning = game.king;
        game.startInvasion();
        game.skipKing(true);
        assert(game.king.phase == KingPhase::Results);
        const auto skipped = readKeyValues(KING_FILE);
        game.king = planning;
        game.startInvasion();
        game.king.speed = speed;
        for (int frame = 0; frame < 200000 && game.king.phase == KingPhase::Invasion; ++frame) {
            if (frame % 123 == 0) rng();
            game.updateKing(KING_STEP);
        }
        assert(game.king.phase == KingPhase::Results);
        assert(game.loadKing() && game.king.speed == speed);
        game.king.speed = 1;
        assert(game.saveKing() && readKeyValues(KING_FILE) == skipped);
        speed *= 2;
        game.king = planning;
        game.king.command = true;
        game.startInvasion();
        game.skipKing(true);
        assert(game.king.phase == KingPhase::Invasion && game.kingWaiting());
    }

    for (int serial : {29, 41}) {
        game.newKing();
        game.king.serial = serial;
        game.king.wins = serial;
        const int expected = std::max(1, game.kingLevelFor(4) - 4) + 3;
        assert(game.saveKing() && game.loadKing());
        game.startInvasion();
        assert(game.king.serial == serial + 1 && game.king.finalAssault && game.king.party == 3);
        assert(game.king.trails[2].hero.level == expected);
        // The final invasion sends 6 hero groups, one after another; only the first has the champion.
        assert(game.kingGroups(game.king.serial) == 6 && game.kingChampion(2));
        for (int group = 1; group < 6; ++group) {
            game.finishInvasion(true);
            assert(game.king.phase == KingPhase::Invasion && game.king.group == group && !game.kingChampion(2));
            assert(game.loadKing() && game.king.group == group && game.king.phase == KingPhase::Invasion);
        }
        game.finishInvasion(true);
        assert(game.loadKing() && game.king.showVictory && game.king.completed && !game.kingFinalNext());
    }
    game.kingActive = false;
    assert(game.loadRun());
}

void checkKingBalance(Game& game) {
    game.mode = MODE_DEMON_KING;
    game.kingActive = true;
    int totalWins = 0;
    for (int path : {0, 3, 4, 5}) for (int difficulty : {0, 1, 2}) {
        int wins = 0, survived = 0;
        const std::array<int, 2> seeds{71517, 4215};
        for (const int seed : seeds) {
            game.kingNewRule = KingRule::Roguelike;
            game.kingNewDifficulty = difficulty;
            game.newKing();
            game.king.command = false;
            game.king.seed = seed;
            // Keep the entrance and throne staffed, and spend surplus DP on traps.
            for (int wave = 0; wave < KING_GOAL; ++wave) {
                for (int room : {0, KING_THRONE}) {
                    game.kingSelected = room;
                    if (game.kingRoomCount(room) >= (room == 0 ? 3 : 2)) continue;
                    if (game.king.dp >= KING_RECRUITS[7].price) game.kingRecruit(7);
                    else if (wave == 0) game.kingRecruit(2);
                }
                for (int room : {1, 2, 3}) {
                    game.kingSelected = room;
                    game.state = State::KingRoomMenu;
                    if (game.king.slots[room].type == KingRoom::Combat && game.king.dp >= 95) {
                        game.kingActivate(W_KING_SET_ROOM + 1);
                        game.kingActivate(W_KING_TRAP);
                    }
                    while (game.king.slots[room].type == KingRoom::Trap && game.king.dp >= 110 &&
                           game.king.slots[room].level < 3 && game.kingUpgradeRoom()) {}
                }
                if (game.king.dp >= 140) {
                    game.kingSelected = KING_THRONE;
                    game.kingUpgradeRoom();
                }
                if (game.kingPendingPerk() >= 0) {
                    game.state = State::KingPerks;
                    game.kingActivate(W_KING_PERK + path);
                }
                game.state = State::KingRecruit;
                for (std::size_t i = 0; i < game.king.roster.size(); ++i) game.kingActivate(W_KING_HEAL);
                for (int i = 0; i < static_cast<int>(game.king.roster.size()); ++i) {
                    if (game.king.roster[i].level() == 5 && game.king.dp >= 85) game.kingEvolve(i);
                    if (!game.king.roster[i].gear.valid() && !game.king.vault.empty()) {
                        game.kingManagedUnit = i;
                        assert(game.kingGearChange(0));
                    }
                }
                game.startInvasion();
                game.skipKing(true);
                assert(game.king.phase == KingPhase::Results && game.king.serial == wave + 1);
                if (game.king.lost || game.king.completed) break;
                while (!game.king.loot.empty()) assert(game.kingDisposeItem(0, true));
                game.state = State::KingResults;
                game.kingActivate(W_KING_NEXT);
                if (game.state == State::KingEvent) assert(game.kingChooseEvent(1));
            }
            assert(game.king.wins >= 10);
            wins += game.king.completed;
            survived += game.king.wins;
        }
        std::cout << DIFFICULTIES[difficulty].name << " Demon King balance with " << KING_PATHS[path] << ": " << 100 * wins / seeds.size()
                  << "% win rate, " << static_cast<double>(survived) / seeds.size() << " average invasions survived\n";
        totalWins += wins;
    }
    // This simple trap build now loses often (sensible builds win about 60% on Normal), but a campaign must still be winnable.
    assert(totalWins > 0);
    game.kingActive = false;
    assert(game.loadRun());
}

void checkAdventureBattleBaseline(Game& game) {
    // Recorded from Part 5 before editing the shared battle code.
    const int seeds[] = {11, 73, 95};
    const auto kinds = {EnemyKind::Slime, EnemyKind::Bat, EnemyKind::Skeleton};
    const int results[] = {1, 2, 2};
    const int turns[] = {15, 11, 5};
    const int hp[] = {10, 0, 0};
    game.kingActive = false;
    for (int mode : {0, 1, MODE_DAILY}) {
        int trial = 0;
        for (auto kind : kinds) {
            game.mode = mode;
            game.difficulty = 1;
            game.depth = 2;
            game.hero = Hero{};
            game.hero.cls = ClassType::Swordsman;
            game.deriveStats(game.hero);
            game.hero.hp = game.hero.maxHp;
            rng.seed(seeds[trial]);
            game.mobs.clear();
            game.mobs.emplace_back();
            game.mobs.front().squad.push_back(game.makeEnemy(kind, false, ELITE_NONE));
            game.startBattle(0);
            for (int tick = 0; tick < 20000 && game.result == BattleResult::None; ++tick) {
                game.updateBattle(KING_STEP);
                if (!game.busy() && game.result == BattleResult::None) game.battleAction(1);
            }
            assert(static_cast<int>(game.result) == results[trial]);
            assert(game.turnCount == turns[trial] && game.hero.hp == hp[trial]);
            ++trial;
        }
    }
}

void checkKingParties(Game& game) {
    game.mode = MODE_DEMON_KING;
    game.kingActive = true;
    game.kingNewRule = KingRule::Roguelike;
    game.kingNewDifficulty = 1;
    for (const int seed : {851, 71517, 4215}) {
        game.newKing();
        game.king.dp = 950;
        game.king.wins = 5;
        game.king.serial = 4;
        game.king.seed = seed;
        game.king.command = false;
        game.kingSelected = 0;
        assert(game.kingRecruit(2) && game.kingRecruit(4) && game.kingRecruit(7));
        const auto planning = game.king;
        game.startInvasion();
        assert(game.king.grouped && game.king.party == 3);
        assert(std::count_if(g_art.motionClasses.begin(), g_art.motionClasses.end(), [](int c) { return c >= 0; }) == 3);
        game.skipKing(true);
        assert(game.king.phase == KingPhase::Results && g_art.motionClasses[0] < 0);
        const auto skipped = readKeyValues(KING_FILE);

        game.king = planning;
        game.startInvasion();
        for (int tick = 0; tick < 15000 && game.king.phase == KingPhase::Invasion; ++tick)
            game.updateKing(KING_STEP);
        assert(game.king.phase == KingPhase::Results && readKeyValues(KING_FILE) == skipped);

        game.king = planning;
        game.startInvasion();
        for (int tick = 0; tick < 2000 && game.partyAction < 3; ++tick) game.updateKing(KING_STEP);
        assert(game.partyScene && game.partyAction >= 3 && game.foeCount() == 3);
        assert(game.loadKing() && !game.partyCheckpoint.empty());
        game.advanceKing();
        game.skipKing(true);
        assert(game.king.phase == KingPhase::Results);
        const auto resumed = readKeyValues(KING_FILE);
        for (const char* key : {"campaign", "kingLootTaken", "kingVault", "kingGear", "kingRoomDamage", "trails", "history"}) {
            const auto a = resumed.find(key), b = skipped.find(key);
            if (a == resumed.end() || b == skipped.end()) assert(a == resumed.end() && b == skipped.end());
            else assert(a->second == b->second);
        }
    }

    game.newKing();
    game.king.wins = 5;
    game.king.dp = 1000;
    game.kingSelected = 0;
    assert(game.kingRecruit(0) && game.kingRecruit(2) && game.kingRecruit(7));
    game.king.command = true;
    game.startInvasion();
    game.skipKing(true);
    assert(game.kingWaiting());
    game.foes()[0].hp = 1;
    game.foes()[0].atk = 60;
    game.foes()[1].atk = 12;
    game.foes()[2].maxHp = 500;
    game.foes()[2].atk = 12;
    game.foes()[2].demonKing = true;
    for (int personality : {KP_BRAVE, KP_GREEDY, KP_CAUTIOUS, KP_HUNTER, KP_ZEALOT}) {
        game.king.trails[0].hero.personality = personality;
        const int target = game.partyHeroTarget(0);
        assert(target == (personality == KP_BRAVE || personality == KP_ZEALOT ? 2 : 0));
    }
    game.king.trails[0].hero.personality = KP_CAUTIOUS;
    game.partyFighters[0].hero.hp = 1;
    game.king.serial = 4;
    game.checkPartyRetreats();
    assert(game.king.invader == 1 && game.king.trails[0].result == 2);
    const auto before = game.king.kills[game.king.room];
    game.king.previous = 1;
    game.king.slots[1].type = KingRoom::Treasure;
    game.king.trails[1].hero.id = 25;
    game.king.memory.push_back(game.king.trails[1].hero);
    const auto bounty = game.king.bounty;
    const int loot = game.king.lootTaken;
    game.settlePartyHero(1, 1);
    const int awardedLoot = game.king.lootTaken;
    game.settlePartyHero(1, 1);
    assert(game.king.bounty == bounty + 35 && game.king.treasureBonus == 20);
    assert(awardedLoot <= loot + 1 && game.king.lootTaken == awardedLoot);
    assert(game.king.invader == 2 && game.king.kills[game.king.room] == before + 1);
    assert(game.partyDefenderTarget() == 2);
    game.newKing();
    game.king.wins = 5;
    game.king.command = false;
    game.king.serial = 7;
    game.startInvasion();
    game.king.slots[0].type = KingRoom::Trap;
    std::array<int, 3> startingHp{};
    for (int i = 0; i < 3; ++i) startingHp[i] = game.partyFighters[i].hero.hp;
    game.enterKingRoom();
    for (int i = 0; i < 3; ++i)
        assert(game.partyFighters[i].hero.hp == startingHp[i] - 16);
    game.king.slots[game.king.room].type = KingRoom::Curse;
    game.enterKingRoom();
    for (int i = 0; i < 3; ++i) assert(game.king.invaders[i].curseMask != 0);
    game.king.slots[game.king.room].type = KingRoom::Regeneration;
    for (int i = 0; i < 3; ++i) game.partyFighters[i].hero.hp = 5;
    game.enterKingRoom();
    for (int i = 0; i < 3; ++i) {
        const auto& h = game.partyFighters[i].hero;
        assert(h.hp == std::min(h.maxHp, 5 + h.maxHp * KING_REGEN_HEAL / 100));
    }
    // A lone invader is healed 40% by a Regeneration room too.
    game.newKing();
    game.king.command = false;
    game.startInvasion();
    assert(game.king.party == 1 && game.state == State::KingTravel);
    game.king.slots[0].type = KingRoom::Regeneration;
    game.king.hp = 1;
    game.enterKingRoom();
    assert(game.king.hp == std::min(game.hero.maxHp, 1 + game.hero.maxHp * KING_REGEN_HEAL / 100));
    // Invader potions heal 20% of max HP.
    game.hero.hp = 1;
    game.hero.cons[C_POTION] = 1;
    game.useConsumable(C_POTION);
    assert(game.hero.hp == 1 + (game.hero.maxHp * KING_POTION_HEAL + 99) / 100 && game.hero.cons[C_POTION] == 0);
    game.newKing();
    game.king.wins = 5;
    game.king.serial = 6;
    game.startInvasion();
    // A Part 5 mid-invasion save only contains the current invader's HP.
    game.resetKingParty();
    game.king.grouped = false;
    game.king.invader = 1;
    game.king.hp = 21;
    game.king.mp = 7;
    game.king.poison = 2; game.king.poisonDmg = 3;
    game.king.burn = 4; game.king.burnDmg = 5;
    game.king.weak = 6; game.king.sunder = 7;
    game.king.smoke = 8; game.king.barrier = 9; game.king.barrierTurns = 10;
    game.king.curseMask = 3; game.king.trapDamage = 11; game.king.potions = 2;
    game.king.trails[0].result = 1;
    assert(game.saveKing() && game.loadKing());
    game.advanceKing();
    assert(game.king.grouped && game.king.invader == 1 && game.king.trails[0].result == 1);
    assert(game.partyFighters[1].hero.hp == 21 && game.partyFighters[1].hero.mp == 7);
    const auto& restored = game.partyFighters[1].hero;
    assert(restored.poisonTurns == 2 && restored.poisonDmg == 3 && restored.burnTurns == 4 && restored.burnDmg == 5);
    assert(restored.weakTurns == 6 && restored.sunderTurns == 7 && restored.smokeTurns == 8);
    assert(restored.barrier == 9 && restored.barrierTurns == 10 && restored.cons[C_POTION] == 2);
    assert(game.king.invaders[1].curseMask == 3 && game.king.invaders[1].trapDamage == 11);
    assert(game.partyFighters[2].hero.hp == game.partyFighters[2].hero.maxHp);
    // Reload after the throne guards fall, then continue into the Queen encounter.
    game.newKing();
    game.king.wins = 5;
    game.king.seed = 71517;
    game.king.command = true;
    game.kingSelected = KING_THRONE;
    assert(game.kingRecruit(0));
    game.startInvasion();
    game.enterKingRoom();
    assert(game.state == State::KingTravel && game.king.room == 1);
    const auto hallway = readKeyValues(KING_FILE);
    assert(game.loadKing() && game.king.room == 1 && game.king.previous == 0);
    game.advanceKing();
    assert(game.saveKing() && readKeyValues(KING_FILE) == hallway);
    while (game.state == State::KingTravel && game.king.room != KING_THRONE) game.enterKingRoom();
    game.enterKingRoom();
    assert(game.partyScene && game.foeCount() == 1 && !game.foes()[0].demonKing);
    game.onFoeDeath(0, 0.f);
    game.updateKing(BATTLE_INTRO_TIME + 0.1f);
    assert(game.king.rulerStage == 1 && game.state == State::KingTravel);
    const auto throne = readKeyValues(KING_FILE);
    assert(game.loadKing() && game.king.room == KING_THRONE && game.king.rulerStage == 1);
    game.advanceKing();
    game.enterKingRoom();
    assert(game.partyScene && game.foeCount() == 2 && game.foes()[0].demonKing && game.foes()[1].kind == EnemyKind::DemonKing);
    assert(readKeyValues(KING_FILE).at("partyProgress") == throne.at("partyProgress"));
    game.skipKing(true);
    assert(game.kingWaiting());
    const int target = game.partyDefenderTarget();
    game.kingActivate(W_KING_TARGET + target);
    const int cursor = game.partyCursor, action = game.partyAction;
    const auto order = game.partyOrder;
    assert(game.partyCommandTarget == target && game.saveKing() && game.loadKing());
    game.advanceKing();
    game.enterKingRoom();
    game.skipKing(true);
    assert(game.kingWaiting() && game.partyCommandTarget == target);
    assert(game.partyCursor == cursor && game.partyAction == action && game.partyOrder == order);
    game.kingActivate(W_KING_CONTROL);
    game.skipKing(true);
    assert(game.king.phase == KingPhase::Results);
    game.kingActive = false;
    assert(game.loadRun());
}

// The painted monster battle poses load only for the kinds in the current fight and are freed on the menu.
void checkMonsterPoses(Game& game) {
    game.startFromMenu(0);
    game.startBattle(0);
    game.foes().assign(3, game.makeEnemy(EnemyKind::Golem, false, ELITE_NONE));
    game.foes()[1] = game.makeEnemy(EnemyKind::Bat, false, ELITE_NONE);
    game.foes()[2] = game.makeEnemy(EnemyKind::Lich, false, ELITE_NONE);   // the revised Lich has its own poses
    game.startBattle(0);
    for (int pose = MP_ATTACK; pose < MP_IDLE; ++pose) {
        assert(g_art.monsterPosePic(EnemyKind::Golem, pose));
        assert(g_art.monsterPosePic(EnemyKind::Bat, pose));
        assert(g_art.monsterPosePic(EnemyKind::Lich, pose));
        assert(!g_art.monsterPosePic(baseEnemy(EnemyKind::Lich), pose));
        assert(!g_art.monsterPosePic(EnemyKind::Dragon, pose));
    }
    assert(g_art.heroPic(ClassType::Swordsman, HF_DEFEATED));
    game.returnToMenu();
    game.draw();
    for (int k = 0; k < POSED_MONSTERS; ++k)
        for (int pose = MP_ATTACK; pose < MP_COUNT; ++pose) assert(!g_art.posePic(k, pose));
    assert(monsterActionPose(Intent::Attack) == MP_ATTACK && monsterActionPose(Intent::Fire) == MP_SPECIAL);
}

// The five new bosses: poses, the Vampire Lord's Blade Shadow and Rogue curse, the
// Magma Dragon, the Demon King joining the Queen, and old Demon King records.
void checkNewBosses(Game& game) {
    game.startFromMenu(0);
    game.startBattle(0);
    game.battleIntro = 0.f;
    // own poses for every new boss, and the Magma form's pictures with the Dragon
    game.foes().assign(1, game.makeEnemy(EnemyKind::VampireLord, false, ELITE_NONE));
    game.foes().push_back(game.makeEnemy(EnemyKind::GoblinElder, true, ELITE_NONE));
    game.foes().push_back(game.makeEnemy(EnemyKind::Dragon, false, ELITE_NONE));
    game.startBattle(0);
    game.battleIntro = 0.f;
    for (int pose = MP_ATTACK; pose < MP_IDLE; ++pose) {
        assert(g_art.foePosePic(EnemyKind::VampireLord, false, pose) && g_art.foePosePic(EnemyKind::GoblinElder, false, pose));
        assert(g_art.foePosePic(EnemyKind::Dragon, true, pose) != g_art.foePosePic(EnemyKind::Dragon, false, pose));
        assert(!g_art.foePosePic(EnemyKind::MimicKing, false, pose));
        assert(!g_art.foePosePic(EnemyKind::SlimeKing, false, pose));   // older mini-bosses keep one painting
    }
    assert(g_art.posePic(MAGMA_POSES, MP_IDLE));
    for (int k = static_cast<int>(EnemyKind::VampireLord); k < ENEMY_KINDS; ++k)
        assert(g_art.ownMonsterPic(static_cast<EnemyKind>(k)));
    game.draw();

    // Vampire Lord: Blood Feast heals by the damage dealt and starts Blade Shadow
    game.newRun(ClassType::Swordsman);
    game.startBattle(0);
    game.battleIntro = 0.f;
    game.foes().assign(1, game.makeEnemy(EnemyKind::VampireLord, false, ELITE_NONE));
    game.startBattle(0);
    game.battleIntro = 0.f;
    auto& vamp = game.foes()[0];
    vamp.dodgeBonus = -100;   // no plain misses, so only Blade Shadow can stop a hit
    assert(vamp.intent == Intent::Attack && vamp.shadowHits == 0);
    game.chooseIntent(0);
    assert(vamp.intent == Intent::Attack);     // the first turn is always the thrust
    vamp.turn = 1;
    vamp.cd[1] = 0;       // a round has passed
    game.chooseIntent(0);
    assert(vamp.intent == Intent::Drain);
    vamp.hp = vamp.maxHp / 2;
    const int hpBefore = game.hero.hp;
    game.hero.barrier = 0;
    game.enemyAct(0);
    assert(vamp.shadowHits == 3 && vamp.cd[1] == 5);
    assert(vamp.hp - game.foes()[0].maxHp / 2 == hpBefore - game.hero.hp);
    assert(game.hero.critCurseTurns == 0);     // only a Rogue is cursed
    game.chooseIntent(0);
    assert(vamp.intent == Intent::Attack);
    // crits deal nothing, normal hits work
    game.hero.nextCrit = true;
    const int vampHp = vamp.hp;
    assert(game.heroHit(0, 1.f, E_PHYS, 0.f, false, false, true) == 0 && vamp.hp == vampHp);
    assert(game.heroHit(0, 1.f, E_ARCANE, 0.f, false, true, true) >= 0);
    game.hero.crit = 0;
    game.hero.nextCrit = false;
    assert(game.heroHit(0, 1.f, E_PHYS, 0.f, false, true, true) > 0);
    // a shielded feast still starts the shadow
    vamp.shadowHits = 0;
    vamp.intent = Intent::Drain;
    game.hero.barrier = 100000;
    game.enemyAct(0);
    assert(vamp.shadowHits == 3);
    game.hero.barrier = 0;
    // three hero actions, then crits land again
    vamp.hp = vamp.maxHp;
    for (int i = 0; i < 3; ++i) {
        assert(game.foes()[0].shadowHits == 3 - i);
        game.actQueue.clear();
        game.actTimer = -1.f;
        game.battleAction(4);     // defend
    }
    assert(game.foes()[0].shadowHits == 0);

    // Rogue: the feast curses crits for 3 turns and removes the sure opening crit
    game.newRun(ClassType::Rogue);
    game.startBattle(0);
    game.battleIntro = 0.f;
    game.foes().assign(1, game.makeEnemy(EnemyKind::VampireLord, false, ELITE_NONE));
    game.startBattle(0);
    game.battleIntro = 0.f;
    game.foes()[0].intent = Intent::Drain;
    game.foes()[0].dodgeBonus = -100;
    game.enemyAct(0);
    assert(game.hero.critCurseTurns == 3);
    game.foes()[0].shadowHits = 3;
    game.hero.crit = 0;
    game.hero.firstHit = true;
    assert(game.heroHit(0, 1.f, E_PHYS, 0.f, false, false, true) > 0);   // cursed: no opening bonus, no crit, not dodged
    game.hero.critCurseTurns = 0;
    game.hero.firstHit = true;
    game.hero.crit = 100 - ROGUE_OPENING_CRIT;   // the opening Stab's +30% makes this a sure crit
    assert(game.heroHit(0, 1.f, E_PHYS, 0.f, false, false, true) == 0);  // the opening Stab crit is dodged
    game.hero.crit = 0;

    // Great Goblin Shaman: Evil Eye weakens once, without damage, and never stacks
    game.foes().assign(1, game.makeEnemy(EnemyKind::GoblinElder, false, ELITE_NONE));
    game.startBattle(0);
    auto& elder = game.foes()[0];
    elder.turn = 1;
    elder.cd[1] = 0;
    game.hero.weakTurns = 0;
    game.chooseIntent(0);
    assert(elder.intent == Intent::Curse);
    const int hpCurse = game.hero.hp;
    game.enemyAct(0);
    assert(game.hero.weakTurns > 0 && game.hero.hp == hpCurse);
    elder.cd[1] = 0;
    game.chooseIntent(0);
    assert(elder.intent == Intent::Attack);

    // Mimic King: warned Chest Bite, then the Golden Shell (no gold is stolen)
    game.foes().assign(1, game.makeEnemy(EnemyKind::MimicKing, false, ELITE_NONE));
    game.startBattle(0);
    auto& mk = game.foes()[0];
    mk.turn = 1;
    game.chooseIntent(0);
    assert(mk.intent == Intent::Heavy);
    game.hero.gold = 500;
    game.enemyAct(0);
    assert(game.hero.gold == 500);
    mk.turn = 2;
    game.chooseIntent(0);
    assert(mk.intent == Intent::Shield);
    game.enemyAct(0);
    assert(mk.shieldTurns > 0);

    // Red Dragon at half health: Magma form heals 20% and gains 20% stats, and stays reachable
    game.foes().assign(1, game.makeEnemy(EnemyKind::Dragon, false, ELITE_NONE));
    game.startBattle(0);
    auto& dragon = game.foes()[0];
    dragon.hp = dragon.maxHp / 2;
    const int atk = dragon.atk, def = dragon.def, mr = dragon.mr;
    game.chooseIntent(0);
    assert(dragon.intent == Intent::Fly);
    game.enemyAct(0);
    assert(dragon.phase2 && dragon.hp == dragon.maxHp / 2 + dragon.maxHp / 5);
    assert(dragon.atk == atk + atk / 5 && dragon.def == def + def / 5 && dragon.mr == mr + mr / 5);
    assert(game.enemyEvasion(dragon) == ENEMIES[static_cast<int>(EnemyKind::Dragon)].dodge);

    // Demon Queen at half health: the Demon King joins and heals her
    game.foes().assign(1, game.makeEnemy(EnemyKind::Queen, false, ELITE_NONE));
    game.startBattle(0);
    assert(g_art.foePosePic(EnemyKind::DemonKing, false, MP_ATTACK));
    const int half = game.foes()[0].maxHp / 2;
    game.foes()[0].hp = half + 1;
    game.demonKingArrives();
    assert(game.foeCount() == 1 && !game.foes()[0].summoned);
    game.foes()[0].hp = half;
    game.foes()[0].stunned = true;
    game.battleIntro = 0.f;
    game.battleAction(4);
    assert(game.foeCount() == 2 && game.foes()[1].kind == EnemyKind::DemonKing && game.foes()[1].alive);
    assert(game.foes()[0].hp == game.foes()[0].maxHp && game.foes()[0].summoned);
    assert(!game.foes()[0].phase2 && game.battleStartHp.size() == 2u && game.actQueue.size() == 1u);
    game.demonKingArrives();
    assert(game.foeCount() == 2);
    game.chooseIntent(0);
    assert(game.foes()[0].intent == Intent::Fly); // the King's heal does not cancel Ascend
    game.foes()[0].stunned = false;
    game.enemyAct(0);
    assert(game.foes()[0].phase2 && game.foeCount() == 2);
    assert(game.queenProtected(game.foes()[0]));
    assert(game.reduceQueenDamage(game.foes()[0], 0) == 0);
    assert(game.reduceQueenDamage(game.foes()[0], 21) == 11);
    assert(game.reduceQueenDamage(game.foes()[1], 21) == 11);
    assert(game.foes()[0].royalPowerTurns == 3 && game.foes()[1].royalPowerTurns == 3);
    assert(!game.royalFury(game.foes()[0]));
    game.foes()[0].atk = 1000;
    const int pairDamage = game.enemyRawDamage(game.foes()[0], 1.f, true);
    const auto savedRng = rng;
    // A fixed bonus keeps the hit above minimum damage even with a low-level hero.
    const int protectedHit = game.heroHit(0, 1.f, E_HOLY, 0.f, false, true, false, 100);
    game.foes()[0].hp = game.foes()[0].maxHp;
    game.foes()[1].alive = false;
    game.foes()[1].hp = 0;
    assert(!game.queenProtected(game.foes()[0]));
    assert(game.royalFury(game.foes()[0]));
    assert(game.enemyRawDamage(game.foes()[0], 1.f, true) > pairDamage);
    rng = savedRng;
    const int unprotectedHit = game.heroHit(0, 1.f, E_HOLY, 0.f, false, true, false, 100);
    assert(unprotectedHit > 1 && protectedHit == (unprotectedHit + 1) / 2);

    // Damage over time can cross the threshold with a full court.
    game.foes().assign(1, game.makeEnemy(EnemyKind::Queen, false, ELITE_NONE));
    game.foes().push_back(game.makeEnemy(EnemyKind::Shaman, false, ELITE_NONE));
    game.foes().push_back(game.makeEnemy(EnemyKind::Golem, false, ELITE_NONE));
    game.startBattle(0);
    game.foes()[0].hp = game.foes()[0].maxHp / 2 + 1;
    game.foes()[0].burnTurns = 1;
    game.foes()[0].burnDmg = 10;
    game.hero.hp = game.hero.maxHp;
    game.endRound();
    assert(game.foes()[0].hp <= game.foes()[0].maxHp / 2);
    assert(game.foeCount() == 3 && !game.foes()[0].summoned);
    game.foes()[2].alive = false;
    game.foes()[2].hp = 0;
    game.foes()[2].death = 1.f;
    game.endRound();
    assert(game.foes()[2].kind == EnemyKind::DemonKing && game.foes()[2].alive && game.foes()[0].summoned);
    game.draw();

    // Demon King mode records saved before the new monsters keep the hero rows
    const Profile keep = game.profile;
    {
        std::string line = "kingRecords";
        for (int row = 0; row < 19 + CLASS_COUNT; ++row)
            for (int c = 0; c < 3; ++c) line += ' ' + std::to_string(row * 3 + c + 1);
        writeFile(PROFILE_FILE, line + "\n");
    }
    game.loadProfile();
    assert(game.profile.kingRecords[0][0] == 1 && game.profile.kingRecords[18][2] == 18 * 3 + 3);
    assert(game.profile.kingRecords[19][0] == 0 && game.profile.kingRecords[22][2] == 0);
    assert(game.profile.kingRecords[ENEMY_KINDS][0] == 19 * 3 + 1);
    assert(game.profile.kingRecords[ENEMY_KINDS + CLASS_COUNT - 1][2] == (19 + CLASS_COUNT) * 3);
    game.profile = keep;
    game.saveProfile();
    game.returnToMenu();
}

static void checkMotionResidency() {
    g_art.previewHeroWalk(-1);
    g_art.unloadHeroMotion();
    for (int id = 0; id < Art::PAINTED_HERO_COUNT; ++id) {
        const auto cls = static_cast<ClassType>(id);
        assert(g_art.heroPic(cls, HF_IDLE) && !g_art.walkPic(cls, 0));
        g_art.previewHeroWalk(id);
        const auto* walk = g_art.walkPic(cls, 0);
        assert(walk && !g_art.heroPic(cls, HF_ATTACK));
        const auto handle = walk->tex.getNativeHandle();
        g_art.loadHeroMotion(cls);
        g_art.previewHeroWalk(-1);
        assert(g_art.walkPic(cls, 0)->tex.getNativeHandle() == handle);
        const auto other = static_cast<ClassType>((id + 1) % Art::PAINTED_HERO_COUNT);
        g_art.loadPartyMotion({other, cls}, 2);
        assert(g_art.walkPic(cls, 0)->tex.getNativeHandle() == handle);
        assert(g_art.walkPic(other, 0) && g_art.heroPic(other, HF_ATTACK));
        g_art.loadHeroMotion(other);
        assert(!g_art.walkPic(cls, 0) && !g_art.heroPic(cls, HF_ATTACK));
        g_art.unloadHeroMotion();
    }
}

void checkAwakenedArt() {
    for (int i = 0; i < ICON_COUNT; ++i) assert(g_art.iconPic(i));
    Item item;
    item.slot = SLOT_WEAPON;
    const std::pair<int, int> weapons[] = {
        {W_KATANA, ICON_KATANA}, {W_LANCE, ICON_LANCE}, {W_SPELLSWORD, ICON_SPELLSWORD},
        {W_FISTS, ICON_GAUNTLETS}, {W_BONE_WAND, ICON_BONE_WAND}, {W_RUNE_HAMMER, ICON_RUNE_HAMMER}
    };
    for (const auto& [kind, icon] : weapons) {
        item.kind = kind;
        assert(itemIcon(item) == icon);
    }
    assert(relicIcon(RELIC_COUNT - 1) == ICON_SIGIL);
    for (int id = 0; id < Art::PAINTED_HERO_COUNT; ++id) {
        g_art.loadAwakened(id);
        const auto cls = static_cast<ClassType>(id);
        for (int frame = 0; frame < AW_COUNT; ++frame)
            assert(g_art.awakenedPic(cls, static_cast<AwakenedFrame>(frame)));
        const auto next = static_cast<ClassType>((id + 1) % Art::PAINTED_HERO_COUNT);
        assert(!g_art.awakenedPic(next, AW_IDLE));
    }
    g_art.loadAwakened(-1);
    assert(std::none_of(g_art.awakened.begin(), g_art.awakened.end(),
                        [](const ArtPic& pic) { return pic.ok; }));
}

void checkSkins(Game& game) {
    game.profile.classWins = 0;
    game.profile.skin.fill(0);
    assert(game.skinUnlocked(3, 0));
    assert(!game.skinUnlocked(3, 1));                    // no win with the Mage yet
    game.profile.classWins = 1u << 3;
    assert(game.skinUnlocked(3, 1));
    assert(!game.skinUnlocked(0, 1) && Art::skinArtReady(0));    // no win with the Swordsman yet
    game.profile.classWins = (1u << CLASS_COUNT) - 1;
    assert(game.skinUnlocked(0, 1));                              // the Swordsman's costume is embedded now
    game.profile.skin[3] = 1;
    game.profile.skin[7] = 1;
    game.saveProfile();
    game.profile.skin.fill(0);
    game.loadProfile();
    assert(game.profile.skin[3] == 1 && game.profile.skin[7] == 1 && game.profile.skin[4] == 0);
    game.profile.skin.fill(0);
    game.saveProfile();
    game.loadProfile();
    assert(game.profile.skin[3] == 0);
    game.profile.classWins = 0;
}

void checkMercenaries(Game& game) {
    // Affinity levels and the shared constants.
    assert(mercLevel(0) == 0 && mercLevel(1) == 0 && mercLevel(2) == 1 && mercLevel(8) == 3 && mercLevel(9) == 4 && mercLevel(12) == 5 && mercLevel(16) == 6 && mercLevel(37) == 9 && mercLevel(38) == 10 && mercLevel(99) == 10);
    assert(MERC_TALK_LEVEL[MERC_TALKS - 1] == MERC_LEVELS);
    // Every mercenary talk exists in all four languages for the original 12 heroes.
    for (int lang = 0; lang < LANG_COUNT; ++lang) {
        g_lang = lang;
        for (int c = 0; c < ORIGINAL_CLASS_COUNT; ++c)
            for (int t = 0; t < MERC_TALKS; ++t) {
                const std::string text = game.mercTalkText(c, t);
                assert(text.size() > 10 && text.find("{0}") == std::string::npos);
            }
    }
    g_lang = LANG_EN;

    // Mercenaries only exist in Heroes Mode on Normal and above (Hard, Curses, Escalation); never in Easy, Daily or Demon King.
    game.kingActive = false;
    game.mode = 0;
    game.difficulty = 0;
    game.newRun(ClassType::Swordsman);
    assert(!game.mercEnabled());
    for (int d : {1, 2, 3}) { game.difficulty = d; assert(game.mercEnabled()); }
    game.mode = MODE_DAILY;
    assert(!game.mercEnabled());
    game.mode = 0;
    game.difficulty = 1;
    game.newRun(ClassType::Swordsman);

    // Offers are deterministic, never the hero's own class, and about MERC_OFFER_PCT of campfires have one.
    int offers = 0, found = -1;
    game.runSeed = 12345;
    for (int d = 1; d <= 400; ++d) {
        game.depth = d;
        const int c = game.mercOffer();
        assert(c == game.mercOffer());
        assert(c != static_cast<int>(ClassType::Swordsman) && c < CLASS_COUNT);
        if (c >= 0) { ++offers; if (found < 0) found = d; }
    }
    assert(offers > 400 * MERC_OFFER_PCT / 100 - 60 && offers < 400 * MERC_OFFER_PCT / 100 + 60 && found > 0);
    game.depth = found;
    const int cls = game.mercOffer();

    // Hiring: costs gold, one per campfire, at most MERC_MAX.
    game.hero.gold = game.mercPrice() - 1;
    assert(!game.hireMerc() && game.mercCount() == 0);
    game.hero.gold = game.mercPrice() + 7;
    assert(game.hireMerc() && game.mercCount() == 1 && game.hero.gold == 7 && game.mercs[0].cls == cls);
    assert(game.mercOffer() < 0);                       // the same campfire offers nobody else
    assert(game.mercs[0].hp == game.mercStats(game.mercs[0]).maxHp && game.mercStats(game.mercs[0]).maxHp > 0);
    assert(game.mercsAlive() == 1);

    // A second mercenary at another campfire; a third is never offered.
    for (int d = found + 1; d <= 400 && game.mercCount() < 2; ++d) {
        game.depth = d;
        if (game.mercOffer() >= 0) { game.hero.gold = 9999; assert(game.hireMerc()); }
    }
    assert(game.mercCount() == MERC_MAX && game.mercs[0].cls != game.mercs[1].cls);
    for (int d = 1; d <= 400; ++d) { game.depth = d; assert(game.mercOffer() < 0); }

    // In battle: a mercenary acts after the hero, and can fall.
    game.depth = 3;
    game.startBattle(0);
    game.battleIntro = 0.f;
    game.foes().assign(1, game.makeEnemy(EnemyKind::Ogre, false, ELITE_NONE));
    game.foes().front().atk = 1;
    game.foes().front().cd[0] = 10;
    game.foes().front().hp = game.foes().front().maxHp = 100000;
    const int foeHp = game.foes().front().hp;
    game.battleAction(4);                               // Defend: only the mercenaries hit
    assert(game.foes().front().hp < foeHp);
    for (int frame = 0; frame < 240 && game.busy(); ++frame) game.update(1.f / 60.f);
    game.damageMerc(0, 1000000, false);
    assert(game.mercs[0].down && game.mercs[0].hp == 0 && game.mercsAlive() == 1);
    const int hpBefore = game.foes().front().hp;
    game.damageMerc(1, 1000000, false);
    assert(game.mercsAlive() == 0);
    game.turnCount = 5;
    game.mercsAct();                                    // nobody left standing: nothing happens
    assert(game.foes().front().hp == hpBefore);

    // Resting gets them back up with half their HP.
    game.mercsRest();
    for (const Merc& m : game.mercs) assert(!m.down && m.hp == std::max(1, game.mercStats(m).maxHp / 2));
    assert(game.mercsAlive() == 2);

    // Who an enemy goes for, bracing against big blows, and potions for mercenaries.
    {
        // Never the hero you are playing, not even when you asked for that hero at the bar.
        const Merc keep[2] = {game.mercs[0], game.mercs[1]};
        game.resetMercs();
        game.profile.mercRequest = 1u << static_cast<int>(game.hero.cls);
        for (int d = 1; d <= 120; ++d) { game.depth = d; assert(game.mercOffer() != static_cast<int>(game.hero.cls)); }
        game.profile.mercRequest = 0;
        game.mercs[0] = keep[0];
        game.mercs[1] = keep[1];

        game.mercs[0].cls = static_cast<int>(ClassType::Mage);
        game.mercs[1].cls = static_cast<int>(ClassType::Berserker);
        for (Merc& m : game.mercs) { m.down = false; m.hp = game.mercStats(m).maxHp; m.cd = 0; }
        game.hero.hp = game.hero.maxHp;
        game.depth = 3;
        game.startBattle(0);
        game.battleIntro = 0.f;
        game.foes().assign(1, game.makeEnemy(EnemyKind::Bat, false, ELITE_NONE));
        Enemy& foe = game.foes().front();
        foe.hp = foe.maxHp = 100000;
        foe.intent = Intent::Attack;
        foe.lastAim = -2;
        // A sneaky monster goes for the soft mage; the same state always gives the same choice.
        assert(game.pickFoeAim(0) == 0 && game.pickFoeAim(0) == 0);
        // A brute goes for the hero while everyone is healthy, but a nearly dead mercenary draws it.
        foe.kind = EnemyKind::Ogre;
        assert(game.pickFoeAim(0) == -1);
        game.mercs[0].hp = std::max(1, game.mercStats(game.mercs[0]).maxHp / 10);
        assert(game.pickFoeAim(0) == 0);
        game.mercs[0].hp = game.mercStats(game.mercs[0]).maxHp;
        // It likes to change target: after hitting the hero it looks at someone else when it is close.
        foe.lastAim = -1;
        const int changed = game.pickFoeAim(0);
        assert(changed == -1 || changed >= 0);
        // The chosen target is shown, and nobody else can be picked when no mercenary stands.
        foe.aim = 0;
        assert(game.aimLabel(foe).find("->") == 0);
        for (Merc& m : game.mercs) m.down = true;
        assert(game.pickFoeAim(0) == -1 && game.aimLabel(foe).empty());
        for (Merc& m : game.mercs) m.down = false;

        // A warned heavy blow aimed at a mercenary: that mercenary braces (no attack) and takes much less.
        foe.intent = Intent::Heavy;
        foe.aim = 0;
        game.turnCount = 5;
        const int foeBefore = foe.hp;
        game.mercsAct();
        assert(game.mercGuard[0] && !game.mercGuard[1] && foe.hp < foeBefore);   // the other one still attacked
        const int full = game.mercStats(game.mercs[0]).maxHp;
        game.mercs[0].hp = full;
        game.damageMerc(0, 20, false);
        const int guarded = full - game.mercs[0].hp;
        game.mercGuard[0] = false;
        game.mercs[0].hp = full;
        game.damageMerc(0, 20, false);
        const int plain = full - game.mercs[0].hp;
        assert(guarded > 0 && guarded < plain);
        game.mercs[0].hp = full;
        for (Merc& m : game.mercs) m.down = false;

        // Potions: choose who drinks; only a hurt, standing target can.
        game.hero.cons[C_POTION] = 3;
        game.hero.hp = game.hero.maxHp;
        game.mercs[0].hp = std::max(1, full / 4);
        assert(!game.potionTargetOk(-1) && game.potionTargetOk(0) && !game.potionTargetOk(1));
        game.itemMenu = true;
        game.battleAction(1);
        assert(game.potionPick && game.itemMenu && game.hero.cons[C_POTION] == 3);
        game.battleAction(4);                              // back out
        assert(!game.potionPick && game.itemMenu);
        game.battleAction(1);
        const int before = game.mercs[0].hp;
        game.battleAction(2);                              // you are at full health: the potion goes to the mercenary
        assert(!game.potionPick && !game.itemMenu && game.hero.cons[C_POTION] == 2);
        assert(game.mercs[0].hp == std::min(full, before + game.mercPotionHeal(0)));
        // Outside a fight the potion goes to the most hurt mercenary when you are fine, and is kept when nobody is hurt.
        game.mercs[1].hp = std::max(1, game.mercStats(game.mercs[1]).maxHp / 3);
        game.mercs[0].hp = full;
        const int beforeWalk = game.mercs[1].hp;
        game.usePotionExploring();
        assert(game.hero.cons[C_POTION] == 1 && game.mercs[1].hp > beforeWalk);
        game.mercs[1].hp = game.mercStats(game.mercs[1]).maxHp;
        game.usePotionExploring();
        assert(game.hero.cons[C_POTION] == 1);
        game.mercsRest();
    }

    // Gifts at the bar and the bartender's words about the last run.
    {
        const int c = game.mercs[0].cls;
        game.profile.mercMet |= 1u << c;
        game.barMerc = c;
        game.barGifted = 0;
        game.profile.mercPoints[c] = 0;
        game.profile.barFund = 100;
        assert(game.barGift() && game.profile.mercPoints[c] == BAR_GIFT_POINTS && game.profile.barFund == 100 - BAR_GIFT_COST);
        assert(game.barGift() && game.profile.mercPoints[c] == BAR_GIFT_POINTS && game.profile.barFund == 100 - BAR_GIFT_COST);   // once per visit
        game.barGifted = 0;
        game.profile.mercPoints[c] = BAR_GIFT_MAX_POINTS;
        game.barGift();
        assert(game.profile.mercPoints[c] == BAR_GIFT_MAX_POINTS && game.profile.barFund == 100 - BAR_GIFT_COST);               // the cap
        game.profile.mercPoints[c] = 0;
        game.profile.barFund = BAR_GIFT_COST - 1;
        game.barGift();
        assert(game.profile.mercPoints[c] == 0 && game.profile.barFund == BAR_GIFT_COST - 1);                                    // too poor
        game.profile.mercPoints[c] = 0;

        game.profile.lastRunCls = static_cast<int>(ClassType::Mage);
        game.profile.lastRunDepth = 13;
        game.profile.lastRunWon = false;
        game.profile.lastRunKiller = static_cast<int>(EnemyKind::Dragon);
        game.profile.lastRunSaid = false;
        for (int lang = 0; lang < LANG_COUNT; ++lang) {
            g_lang = lang;
            const std::string said = game.lastRunComment();
            assert(said.size() > 20 && said.find("{") == std::string::npos && said.find("13") != std::string::npos);
        }
        g_lang = LANG_EN;
        assert(game.lastRunComment().find("Dragon") != std::string::npos);
        game.saveProfile();
        game.profile.lastRunCls = -1;
        game.profile.lastRunSaid = true;
        game.loadProfile();
        assert(game.profile.lastRunCls == static_cast<int>(ClassType::Mage) && game.profile.lastRunDepth == 13 && !game.profile.lastRunWon &&
               game.profile.lastRunKiller == static_cast<int>(EnemyKind::Dragon) && !game.profile.lastRunSaid);
        game.profile.lastRunWon = true;
        assert(game.lastRunComment().find("all the way") != std::string::npos);
        game.profile.lastRunSaid = true;
    }

    // The run is saved with the mercenaries.
    game.state = State::Exploring;
    game.runActive = true;
    game.hero.hp = std::max(1, game.hero.hp);
    game.mercs[1].down = true;
    game.mercs[1].hp = 0;
    const Merc saved[2] = {game.mercs[0], game.mercs[1]};
    const int savedDepth = game.mercHiredDepth;
    game.saveRun();
    game.resetMercs();
    assert(game.mercCount() == 0);
    assert(game.loadRun());
    for (int i = 0; i < MERC_MAX; ++i) assert(game.mercs[i].cls == saved[i].cls && game.mercs[i].hp == saved[i].hp && game.mercs[i].down == saved[i].down);
    assert(game.mercHiredDepth == savedDepth);

    // Winning with mercenaries: affinity, the bar opens for the first time, and it survives a reload.
    assert(!game.profile.barUnlocked);
    const int c0 = game.mercs[0].cls;
    game.profile.mercPoints[c0] = 0;
    game.mercsWin();
    assert(game.profile.barUnlocked && game.profile.mercPoints[c0] == MERC_WIN_POINTS && (game.profile.mercMet >> c0 & 1u));
    game.profile.mercTalks[c0] = 1;
    game.saveProfile();
    game.profile.barUnlocked = false;
    game.profile.mercPoints[c0] = 0;
    game.profile.mercTalks[c0] = 0;
    game.loadProfile();
    assert(game.profile.barUnlocked && game.profile.mercPoints[c0] == MERC_WIN_POINTS && game.profile.mercTalks[c0] == 1);

    // Affinity makes them tougher: level 5 gives more HP and attack than level 0.
    Merc probe;
    probe.cls = static_cast<int>(ClassType::Paladin);
    game.profile.mercPoints[probe.cls] = 0;
    const Game::MercStats base = game.mercStats(probe);
    game.profile.mercPoints[probe.cls] = MERC_LEVEL_POINTS[MERC_LEVELS - 1];
    const Game::MercStats top = game.mercStats(probe);
    assert(top.maxHp > base.maxHp && top.atk > base.atk);
    game.profile.mercPoints.fill(0);
    game.profile.mercTalks.fill(0);
    game.profile.mercMet = 0;
    game.profile.barUnlocked = false;
    game.resetMercs();

    // The bar stash: 1 slot, 2 at affinity 3, 3 at affinity 5; send an item, save, reload, take it into a new run.
    game.profile.mercPoints.fill(0);
    assert(game.stashSlots() == 1);
    game.profile.mercPoints[2] = MERC_LEVEL_POINTS[2];
    assert(game.stashSlots() == 2);
    game.profile.mercPoints[5] = MERC_LEVEL_POINTS[4];
    assert(game.stashSlots() == 3);
    game.profile.mercPoints.fill(0);
    game.profile.stash = {};
    game.mode = 0; game.difficulty = 1;
    game.newRun(ClassType::Mage);
    Item gift; gift.slot = SLOT_RING; gift.rarity = 2; gift.tier = 1; gift.stat[0] = 7;
    game.hero.bag.push_back(gift);
    assert(game.stashSendItem(0) && game.hero.bag.empty() && game.stashCount() == 1);
    game.hero.bag.push_back(gift);
    assert(!game.stashSendItem(0) && game.hero.bag.size() == 1);   // one slot only, so the second stays in the bag
    game.saveProfile();
    game.profile.stash = {};
    game.loadProfile();
    assert(game.profile.stash[0].valid() && game.profile.stash[0].rarity == 2 && game.profile.stash[0].stat[0] == 7);
    game.newRun(ClassType::Rogue);
    game.stashPick = 0;
    game.takeStashPick();
    assert(game.hero.bag.size() == 1 && !game.profile.stash[0].valid() && game.stashPick == -1);
    game.profile.stash = {};

    // A message left with the bartender: that hero is offered at the next campfire, even without the usual chance.
    game.newRun(ClassType::Mage);
    game.profile.mercRequest = 1u << static_cast<int>(ClassType::Samurai);
    game.mode = 0; game.difficulty = 1; game.depth = 3;
    assert(game.mercOffer() == static_cast<int>(ClassType::Samurai));
    game.profile.mercRequest = 1u << static_cast<int>(ClassType::Mage);   // never offers the hero you play
    assert(game.mercOffer() != static_cast<int>(ClassType::Mage));
    game.profile.mercRequest = 1u << static_cast<int>(ClassType::Samurai);
    game.hero.gold = 999;
    assert(game.hireMerc() && game.profile.mercRequest == 0);   // hiring clears the message
    assert(game.profile.barBell == 1u << static_cast<int>(ClassType::Samurai));   // the bar's door bell will ring for them
    game.saveProfile();
    game.profile.mercRequest = 5;
    game.profile.barBell = 0;
    game.loadProfile();
    assert(game.profile.mercRequest == 0 && game.profile.barBell == 1u << static_cast<int>(ClassType::Samurai));
    // Tavern fund: 20% of the gold left at the end of a run (Normal and above, not Daily), saved with the profile.
    game.profile.barFund = 0; game.profile.barLevel = 1;
    game.mode = 0; game.difficulty = 1;
    game.newRun(ClassType::Mage);
    game.hero.gold = 255;
    game.finishRun(false);
    assert(game.profile.barFund == 255 * BAR_FUND_PCT / 100 && !game.fundNotice.empty());
    game.newRun(ClassType::Mage);
    game.difficulty = 0; game.hero.gold = 500;   // Easy pays nothing
    game.finishRun(false);
    assert(game.profile.barFund == 255 * BAR_FUND_PCT / 100 && game.fundNotice.empty());
    game.profile.barLevel = 3;
    game.saveProfile();
    game.profile.barFund = 0; game.profile.barLevel = 1;
    game.loadProfile();
    assert(game.profile.barFund == 255 * BAR_FUND_PCT / 100 && game.profile.barLevel == 3);
    game.profile.barFund = 0; game.profile.barLevel = 1;
    game.mode = 0; game.difficulty = 1;
    // Tavern levels, the back room: dummy (+1 affinity once per visit, up to affinity 4), armorer (gear levels), dice (own generator).
    game.profile.barLevel = 1; game.profile.barFund = 0;
    assert(!game.barUpgradeTavern() && game.profile.barLevel == 1);
    game.profile.barFund = BAR_LEVEL_COST[1];
    assert(game.barUpgradeTavern() && game.profile.barLevel == 2 && game.profile.barFund == 0);
    game.profile.barFund = BAR_LEVEL_COST[2] + BAR_LEVEL_COST[3];
    assert(game.barUpgradeTavern() && game.barUpgradeTavern() && game.profile.barLevel == 4 && game.profile.barFund == 0);
    game.profile.barFund = 99999;
    assert(!game.barUpgradeTavern() && game.profile.barLevel == 4);
    game.profile.mercMet = 1u << 2; game.barMerc = 2; game.profile.mercPoints[2] = 8; game.barTrained = false;
    assert(game.barTrain() && game.profile.mercPoints[2] == 9 && game.barTrained && !game.barTrain());
    game.barTrained = false;
    assert(!game.barTrain() && game.profile.mercPoints[2] == 9);   // affinity 4 is the training limit
    game.barMerc = 5;
    assert(!game.barTrain());                                      // not met yet
    game.barMerc = 2; game.profile.mercGear.fill(0); game.profile.barFund = GEAR_COST[0] - 1;
    assert(!game.barArmor() && game.profile.mercGear[2] == 0);
    Merc gm; gm.cls = 2;
    const int hp0 = game.mercStats(gm).maxHp;
    game.profile.barFund = GEAR_COST[0] + GEAR_COST[1] + GEAR_COST[2];
    assert(game.barArmor() && game.barArmor() && game.barArmor() && game.profile.mercGear[2] == GEAR_MAX && game.profile.barFund == 0);
    assert(game.mercStats(gm).maxHp > hp0 * 12 / 10 && !game.barArmor());
    game.saveProfile(); game.profile.mercGear.fill(0); game.loadProfile();
    assert(game.profile.mercGear[2] == GEAR_MAX);
    game.profile.mercGear.fill(0);
    game.profile.barFund = 1000; game.profile.blessing = 1; game.diceLeft = 3; game.diceBlessUsed = false;
    assert(game.barDice(0, 8, 5) == 1 && game.profile.barFund == 1000 + DICE_STAKE[0]);
    assert(game.barDice(1, 4, 9) == -1 && game.profile.barFund == 1000 + DICE_STAKE[0] - DICE_STAKE[1]);
    assert(game.barDice(2, 7, 7) == 0 && game.profile.barFund == 1000 + DICE_STAKE[0] - DICE_STAKE[1]);
    assert(game.barDice(0, 12, 2) == 2 && game.diceLeft == 0);     // no games left
    game.diceLeft = 2;
    assert(game.barDice(3, 10, 3) == 1 && game.profile.blessing == 2 && game.diceBlessUsed);
    assert(game.barDice(3, 10, 3) == 2 && game.profile.blessing == 2);   // one blessing bet per visit
    game.profile.barFund = 10;
    assert(game.barDice(0, 10, 3) == 2 && game.profile.barFund == 10);   // cannot cover the stake
    game.diceLeft = 3; game.diceBlessUsed = false;
    for (int i = 0; i < 40; ++i) { game.profile.barFund = 1000; game.diceLeft = 1; game.barRollDice(0); assert(game.diceMine[0] >= 1 && game.diceMine[0] <= 6 && game.diceTheirs[1] >= 1 && game.diceTheirs[1] <= 6); }
    game.profile.barFund = 0; game.profile.barLevel = 1; game.profile.mercPoints.fill(0); game.profile.mercMet = 0; game.profile.blessing = 0;
    // The bartender, the drink and the seats in the bar.
    game.profile.bartender = 2;
    game.profile.drink = true;
    game.profile.barVisits = 7;
    game.saveProfile();
    game.profile.bartender = 0; game.profile.drink = false; game.profile.barVisits = 0;
    game.loadProfile();
    assert(game.profile.bartender == 2 && game.profile.drink && game.profile.barVisits == 7);
    game.profile.mercMet = 0b111111;
    for (int i = 0; i < CLASS_COUNT; ++i) game.profile.mercPoints[i] = i == 4 ? 9 : 0;
    const std::vector<int> seated = barSeated(game.profile);
    assert(seated.size() == static_cast<std::size_t>(BAR_SEATS) && seated[0] == 4);   // the best friend sits first, four seats only
    game.mode = 0;
    game.difficulty = 1;
    game.state = State::Menu;
    game.startFromMenu(static_cast<int>(ClassType::Swordsman));
    const int potionsWithDrink = game.hero.cons[C_POTION], goldWithDrink = game.hero.gold;
    assert(!game.profile.drink);   // used up by the run
    game.state = State::Menu;
    game.startFromMenu(static_cast<int>(ClassType::Swordsman));   // the same run with no drink
    assert(game.hero.cons[C_POTION] == potionsWithDrink - 1 && game.hero.gold == goldWithDrink + BAR_DRINK_GOLD);
    game.profile.drink = true;
    game.mode = 2;                 // the Daily keeps the drink for later
    game.state = State::Menu;
    game.startFromMenu(static_cast<int>(ClassType::Swordsman));
    assert(game.profile.drink);
    game.profile.drink = false;
    game.mode = 0;
    game.resetMercs();
    game.profile.mercMet = 0;
    game.profile.bartender = 0;
}

void checkAwakenedEncounters(Game& g) {
    g.kingActive = false;
    g.mode = 0;
    g.difficulty = CURSE_DIFFICULTY;
    g.newRun(ClassType::Swordsman);
    g.runSeed = 71517;
    g.depth = 3 * g.bossSpacing();
    const int second = g.depth;
    assert(miniBoss(g.bossAtDepth(second)));
    g.curse = 2;
    assert(g.awakenedEncounter(NodeType::Elite, second) == 0);
    std::array<int, 3> rooms{};
    for (unsigned seed = 1; seed <= 128; ++seed) {
        g.runSeed = seed;
        for (int curse = 7; curse <= 9; ++curse) {
            g.curse = curse;
            rooms[curse - 7] += g.awakenedEncounter(NodeType::Fight, second) > 0;
        }
        g.curse = 8;
        assert(g.awakenedEncounter(NodeType::Elite, second) == 2);
        assert(g.awakenedEncounter(NodeType::Boss, second) == 1);
    }
    assert(rooms[0] > 0 && rooms[0] < rooms[1] && rooms[1] < rooms[2] && rooms[2] == 128);
    g.runSeed = 71517;
    g.curse = 8;
    g.beginNode(NodeType::Boss, 0);
    assert(g.mobs.front().squad.front().awakened);
    for (int curse : {9, 10}) {
        g.curse = curse;
        for (auto node : {NodeType::Fight, NodeType::Elite, NodeType::Cursed, NodeType::Boss}) {
            g.beginNode(node, 0);
            for (const auto& mob : g.mobs)
                for (const auto& enemy : mob.squad) assert(enemy.awakened);
        }
    }
    const auto before = g.mobs.front().squad.front();
    g.saveRun();
    assert(g.loadRun());
    const auto& restored = g.mobs.front().squad.front();
    assert(restored.awakened && restored.hp == before.hp && restored.atk == before.atk);
    assert(g.makeGuardianAdd(EnemyKind::SlimeKing).awakened);

    g.curse = 0;
    g.difficulty = ESCALATION_DIFFICULTY;
    for (int mode : {0, 1}) {
        g.mode = mode;
        g.depth = second - 1;
        assert(!g.makeEnemy(EnemyKind::Slime, false, ELITE_NONE).awakened);
        assert(miniBoss(g.bossAtDepth(g.bossSpacing())) && miniBoss(g.bossAtDepth(second)));
        g.genOptions();
        assert(g.options.size() == 1 && g.options.front().type == NodeType::Boss);
        g.depth = second;
        g.beginNode(NodeType::Boss, 0);
        assert(g.mobs.front().squad.front().awakened && g.makeGuardianAdd(EnemyKind::BoneLord).awakened);
    }
    g.mode = MODE_DAILY;
    assert(!g.allEnemiesAwakened(second));

    Enemy enemy;
    enemy.hp = enemy.maxHp = 100;
    enemy.atk = 50;
    awakenEnemy(enemy);
    awakenEnemy(enemy);
    assert(enemy.hp == 115 && enemy.maxHp == 115 && enemy.atk == 54);

    constexpr unsigned kinds = (1u << POSED_MONSTERS) - 1;
    for (int id = 0; id < POSED_MONSTERS; ++id) {
        g_art.loadAwakenedEnemies(1u << id, 1u << id);
        const bool magma = id == MAGMA_POSES;
        const auto type = magma ? EnemyKind::Dragon : static_cast<EnemyKind>(id);
        for (int pose = MP_ATTACK; pose <= MP_IDLE; ++pose)
            assert(g_art.enemyAwakenedPic(type, magma, pose));
        assert(!g_art.enemyAwakenedPic(type, magma, MP_FX)); // Existing combat effects are drawn separately.
    }
    assert((g_art.awakeEnemyIdle & kinds) == 1u << MAGMA_POSES);
    g_art.loadAwakenedEnemies(0, 0);
    assert(!g_art.enemyAwakenedPic(EnemyKind::Dragon, true, MP_IDLE));
}

void checkRoyalAwakening(Game& g) {
    g.kingDailySlot = false;
    g.mode = MODE_DEMON_KING;
    g.kingActive = true;
    g.kingNewDifficulty = 1;
    g.kingNewRule = KingRule::Persistent;
    g.newKing();
    g.king.seed = 71517;
    g.king.phase = KingPhase::Invasion;
    g.king.serial = 1;
    g.finishInvasion(true);
    g.finishInvasion(true);
    assert(g.king.cursedPoints == 1);
    g.king.phase = KingPhase::Invasion;
    ++g.king.serial;
    g.finishInvasion(false);
    assert(g.king.cursedPoints == 1);
    g.king.phase = KingPhase::Planning;
    g.king.cursedPoints = 24;
    g.state = State::KingRoomMenu;
    g.kingSelected = KING_THRONE;
    for (int ruler = 0; ruler < KR_COUNT; ++ruler) {
        assert(g.kingRoyalUpgrade(ruler));
        assert(g.kingRoyalUpgrade(ruler));
        assert(!g.kingRoyalUpgrade(ruler));
    }
    assert(g.king.cursedPoints == 0 && g.loadKing());
    assert(g.king.royal[KR_KING] == 2 && g.king.royal[KR_QUEEN] == 2);
    g.king.dp = 1000;
    g.kingSelected = 0;
    assert(g.kingRecruit(0) && g.kingRecruit(5));
    const int slime = static_cast<int>(g.king.roster.size()) - 2;
    const int lich = slime + 1;
    for (int i : {slime, lich}) {
        g.king.roster[i].xp = 48;
        assert(g.kingEvolve(i));
    }
    assert(g.kingAwakenDefender(slime));
    assert(!g.kingCanAwakenDefender(lich));
    g.king.roster[lich].room = -1;
    assert(g.kingAwakenDefender(lich));
    assert(!g.kingCanAssign(0, g.king.roster[lich]));
    assert(g.loadKing() && g.king.roster[slime].awakened && g.king.roster[lich].awakened);
    g.king.dailyDay = 20261207;
    assert(!g.kingCanAwakenDefender(slime));
    g.king.dailyDay = 0;
    g.king.command = true;
    g.king.pendingEvent = -1;
    g.king.wins = 8;
    g.startInvasion();
    assert(g.king.grouped);
    g.king.room = KING_THRONE;
    g.king.rulerStage = 1;
    g.enterKingRoom();
    assert(g.inBattle() && g.foeCount() == 2);
    auto& queen = g.foes().front();
    const int queenMax = queen.maxHp;
    assert(queen.demonKing && queen.awakened && g.foes()[1].awakened);
    queen.hp = queenMax / 2;
    g.kingAwakeningThreshold(queen);
    const int ward = g.king.awakeningWards[0];
    assert(ward > 0 && g.king.awakeningWeak >= 0);
    assert(g.kingAbsorbAwakeningWard(0, ward) == 0);
    g.kingAwakeningThreshold(queen);
    assert(!g.king.awakeningWards[0]);
    g.kingAwakeningAction(1, Intent::Heavy, 10);
    assert(g.king.royalMarked >= 0);
    g.kingAwakeningAction(0, Intent::Attack, 10);
    assert(g.king.royalMarked == -1 && queen.hp > queenMax / 2);
    g.kingActivate(W_KING_DECREE);
    assert(g.king.decreeArmed);
    g.skillCasting = true;
    assert(g.kingReduceSkillDamage(20) == 10 && g.kingReduceSkillDamage(20) == 20);
    g.skillCasting = false;
    assert(g.saveKing() && g.loadKing());
    assert(g.king.decreeUsed && g.king.oathMarked && g.king.awakeningUsed == 3u);
    g.advanceKing();
    g.enterKingRoom();
    assert(g.partyScene && g.king.decreeUsed && g.king.awakeningUsed == 3u);
    assert(g.foes()[0].awakened && g.foes()[1].awakened);

    // Watch spends its decree on the first damaging skill without a button press.
    g.king.command = false;
    g.king.decreeUsed = false;
    g.skillCasting = true;
    assert(g.kingReduceSkillDamage(20) == 10 && g.king.decreeUsed);
    g.skillCasting = false;
    g.king.awakeningUsed = 0;
    g.king.awakeningWards.fill(0);
    auto& squad = g.foes();
    squad = {g.makeEnemy(EnemyKind::Lich, false, ELITE_NONE), g.makeEnemy(EnemyKind::SlimeKing, false, ELITE_NONE),
             g.makeEnemy(EnemyKind::ForgeTitan, false, ELITE_NONE)};
    for (auto& defender : squad) defender.awakened = true;
    g.chooseIntent(0);
    assert(squad[0].intent == Intent::Curse);
    g.foeTurn(0, false);
    assert(g.king.awakeningWeak == g.kingStrongestInvader() && (g.king.awakeningUsed & 1u));
    squad[1].hp = squad[1].maxHp / 2;
    g.kingAwakeningThreshold(squad[1]);
    assert(g.king.awakeningWards[1] > 0);
    g.king.awakeningWards[1] = 0;
    g.chooseIntent(2);
    assert(squad[2].intent == Intent::Shield);
    g.foeTurn(2, false);
    assert(g.king.awakeningWards[1] > 0 && g.king.awakeningWards[0] == 0);

    // The five newer awakenings, their prices and the Bat's evolution.
    assert(kingEvolution(EnemyKind::Bat) == EnemyKind::VampireLord);
    for (EnemyKind k : {EnemyKind::BoneLord, EnemyKind::Matriarch, EnemyKind::VampireLord, EnemyKind::OgreChief, EnemyKind::PitLord})
        assert(kingAwakenable(k));
    assert(kingAwakenCost(EnemyKind::BoneLord) == 75 && kingAwakenCost(EnemyKind::Matriarch) == 90 &&
           kingAwakenCost(EnemyKind::VampireLord) == 90 && kingAwakenCost(EnemyKind::OgreChief) == 110 &&
           kingAwakenCost(EnemyKind::PitLord) == 150 && kingAwakenCost(EnemyKind::Lich) == 75);
    g.king.awakeningUsed = 0;
    g.king.awakeningWards.fill(0);
    squad = {g.makeEnemy(EnemyKind::BoneLord, false, ELITE_NONE), g.makeEnemy(EnemyKind::VampireLord, false, ELITE_NONE),
             g.makeEnemy(EnemyKind::PitLord, false, ELITE_NONE)};
    for (auto& defender : squad) defender.awakened = true;
    // Bone Lord: rises once at half HP, then takes half damage.
    squad[0].hp = 1;
    g.onFoeDeath(0, 0.f);
    assert(squad[0].alive && squad[0].hp == squad[0].maxHp / 2 && (g.king.awakeningUsed & 1u));
    assert(g.kingAbsorbAwakeningWard(0, 20) == 10);
    squad[0].hp = 0;
    g.onFoeDeath(0, 0.f);
    assert(!squad[0].alive);
    // Vampire Lord: the first attack heals half the damage; the second does not.
    squad[1].hp = squad[1].maxHp - 20;
    g.kingAwakeningAction(1, Intent::Attack, 12);
    assert(squad[1].hp == squad[1].maxHp - 14);
    g.kingAwakeningAction(1, Intent::Attack, 12);
    assert(squad[1].hp == squad[1].maxHp - 14);
    // Pit Lord: the first hit burns, and a quarter of what he takes comes back.
    g.hero.burnTurns = 0;
    g.kingAwakeningAction(2, Intent::Attack, 8);
    assert(g.hero.burnTurns >= 3);
    g.hero.hp = g.hero.maxHp;
    g.kingReflect(2, 40);
    assert(g.hero.hp == g.hero.maxHp - 10);
    g.hero.hp = 3;
    g.kingReflect(2, 400);
    assert(g.hero.hp == 1);
    g.hero.hp = g.hero.maxHp;
    // Matriarch: the first hit poisons the strongest invader.
    squad = {g.makeEnemy(EnemyKind::Matriarch, false, ELITE_NONE)};
    squad[0].awakened = true;
    g.king.awakeningUsed = 0;
    g.hero.poisonTurns = 0;
    g.kingAwakeningAction(0, Intent::Attack, 9);
    assert(g.hero.poisonTurns >= 3 || g.partyScene);
    // Ogre Chief: war cry rallies allies for one round...
    squad = {g.makeEnemy(EnemyKind::OgreChief, false, ELITE_NONE), g.makeEnemy(EnemyKind::Slime, false, ELITE_NONE)};
    squad[0].awakened = true;
    g.king.awakeningUsed = 0;
    g.battleStartHp = {squad[0].hp, squad[1].hp};
    squad[0].hp = squad[0].maxHp / 2;
    g.kingAwakeningThreshold(squad[0]);
    assert(g.foeCount() == 2 && squad[1].rallyAtk > 0);
    g.kingEndRoundAwakening();
    assert(squad[1].rallyAtk == 0);
    // ...and with no ally left he calls an Ogre guard.
    squad = {g.makeEnemy(EnemyKind::OgreChief, false, ELITE_NONE)};
    squad[0].awakened = true;
    g.king.awakeningUsed = 0;
    g.battleStartHp = {squad[0].hp};
    squad[0].hp = squad[0].maxHp / 2;
    g.kingAwakeningThreshold(squad[0]);
    assert(g.foeCount() == 2 && g.foes()[1].kind == EnemyKind::Ogre && g.foes()[1].alive);
    g.kingActive = false;
    // Heroes Mode: the same tricks work on awakened enemies (Hard Curse, Infinite Escalation).
    squad = {g.makeEnemy(EnemyKind::BoneLord, false, ELITE_NONE)};
    squad[0].awakened = true;
    assert(g.kingBoneRise(0) && squad[0].hp == std::max(1, squad[0].maxHp / 2) && !g.kingBoneRise(0));
    assert(g.kingAbsorbAwakeningWard(0, 20) == 10);
    squad = {g.makeEnemy(EnemyKind::PitLord, false, ELITE_NONE)};
    squad[0].awakened = true;
    g.hero.burnTurns = 0;
    g.kingAwakeningAction(0, Intent::Attack, 8);
    assert(g.hero.burnTurns >= 3);
    g.hero.hp = g.hero.maxHp;
    g.kingReflect(0, 40);
    assert(g.hero.hp == g.hero.maxHp - 10);
    squad = {g.makeEnemy(EnemyKind::Matriarch, false, ELITE_NONE)};
    squad[0].awakened = true;
    g.hero.poisonTurns = 0;
    g.kingAwakeningAction(0, Intent::Attack, 9);
    assert(g.hero.poisonTurns >= 3);
    squad = {g.makeEnemy(EnemyKind::OgreChief, false, ELITE_NONE)};
    squad[0].awakened = true;
    g.battleStartHp = {squad[0].hp};
    squad[0].hp = squad[0].maxHp / 2;
    g.kingAwakeningThreshold(squad[0]);
    assert(g.foeCount() == 2 && g.foes()[1].kind == EnemyKind::Ogre);
    // Infinite Demon King: invaders grow with every invasion won, and keep growing after the 30th.
    g.king.dailyDay = 0;
    g.king.escalation = false;
    g.king.wins = KING_GOAL - 1;
    assert(g.kingScalingPercent() == 0);
    g.king.wins = KING_GOAL + 4;
    assert(g.kingScalingPercent() == 5 * KING_ENDLESS_PCT);
    g.king.escalation = true;
    g.king.wins = 10;
    assert(g.kingScalingPercent() == 10 * KING_ESCALATION_PCT);
    g.king.wins = 100000;
    assert(g.kingScalingPercent() == KING_SCALING_CAP);
    g.king.escalation = false;
    g.king.wins = 0;
}

void checkTamer(Game& game) {
    assert(CLASS_COUNT == ORIGINAL_CLASS_COUNT + 1);
    game.kingActive = false;
    game.mode = 0;
    game.difficulty = 1;
    game.profile = Profile{};
    assert(!game.classUnlocked(static_cast<int>(ClassType::Tamer)));
    game.profile.secretUnlock = 1;
    assert(game.classUnlocked(static_cast<int>(ClassType::Tamer)));
    game.newRun(ClassType::Tamer);
    assert(game.hero.cls == ClassType::Tamer && game.skillCost(0) == CLASSES[static_cast<int>(ClassType::Tamer)].skills[0].cost);

    // Active Tame only accepts a weakened, supported, non-boss enemy and does not count it as a kill.
    game.state = State::Battle;
    game.foes().assign(1, game.makeEnemy(EnemyKind::Slime, false, ELITE_NONE));
    game.foes()[0].hp = std::max(1, game.foes()[0].maxHp / 5);
    game.targetIdx = 0;
    const int killsBefore = game.hero.kills;
    assert(game.useSkill(0));
    assert(!game.foes()[0].alive && game.mercCount() == 1 && game.mercs[0].isPet());
    assert(game.mercs[0].petKind == static_cast<int>(EnemyKind::Slime) && game.hero.kills == killsBefore);
    game.foes().assign(1, game.makeEnemy(EnemyKind::Dragon, false, ELITE_NONE));
    game.foes()[0].hp = 1;
    assert(!game.tameableEnemy(game.foes()[0]) && !game.tameEnemy(0, true));

    // A free companion slot is required. A pet and a mercenary can share the two slots without replacing either.
    game.mercs[1] = Merc{};
    game.mercs[1].cls = static_cast<int>(ClassType::Mage);
    game.mercs[1].hp = game.mercStats(game.mercs[1]).maxHp;
    const Merc pair[2] = {game.mercs[0], game.mercs[1]};
    game.foes().assign(1, game.makeEnemy(EnemyKind::Bat, false, ELITE_NONE));
    game.foes()[0].hp = 1;
    assert(game.mercCount() == 2 && !game.tameEnemy(0, true));
    assert(game.mercs[0].isPet() && game.mercs[1].cls == static_cast<int>(ClassType::Mage));

    // Deterministic passive tame uses a private seed hash and never consumes the battle RNG.
    game.resetMercs();
    game.foes().assign(1, game.makeEnemy(EnemyKind::Lizard, false, ELITE_NONE));
    game.foes()[0].hp = std::max(1, game.foes()[0].maxHp / 5);
    game.tamerHitSerial = 0; game.turnCount = 2; game.depth = 3;
    auto succeeds = [&](unsigned seed) {
        unsigned h = seed ^ (static_cast<unsigned>(game.depth + 1) * 0x9e3779b9u) ^ 0x85ebca6bu ^
                     static_cast<unsigned>(game.turnCount * 0xc2b2ae35u);
        h ^= h >> 16; h *= 0x7feb352du; h ^= h >> 15;
        return h % 100u < 25u;
    };
    unsigned tameSeed = 1;
    while (!succeeds(tameSeed)) ++tameSeed;
    game.runSeed = tameSeed;
    rng.seed(88123); const auto nextRng = rng(); rng.seed(88123);
    assert(game.tameEnemy(0, false) && game.mercs[0].petKind == static_cast<int>(EnemyKind::Lizard));
    assert(rng() == nextRng);

    // A Potion revives a fallen pet; a rest revives it at half HP. Both retain the shared slots.
    game.mercs[0].down = true; game.mercs[0].hp = 0;
    assert(game.potionTargetOk(0));
    game.potionTarget = 0; game.useConsumable(C_POTION); game.potionTarget = -1;
    assert(!game.mercs[0].down && game.mercs[0].hp == game.mercStats(game.mercs[0]).maxHp / 2);
    game.mercs[0].down = true; game.mercs[0].hp = 0;
    game.mercsRest();
    assert(!game.mercs[0].down && game.mercs[0].hp == game.mercStats(game.mercs[0]).maxHp / 2);

    // Save/load preserves both pet-specific data and the mercenary schema; an old run without pets defaults empty.
    game.mercs[0].petAwakened = true;
    game.tamerHitSerial = 19;
    game.state = State::Exploring; game.runActive = true; game.hero.hp = std::max(1, game.hero.hp);
    game.saveRun();
    game.resetMercs();
    assert(game.loadRun());
    assert(game.mercs[0].isPet() && game.mercs[0].petAwakened && game.mercs[0].petKind == static_cast<int>(EnemyKind::Lizard));
    assert(game.mercs[1].cls == static_cast<int>(ClassType::Mage) && game.tamerHitSerial == 19);
    game.resetMercs(); game.saveRun();
    assert(game.loadRun() && game.mercCount() == 0);

    // Existing profiles stay locked; the Slime route opens the gallery entry after 100 recorded kills.
    writeFile(PROFILE_FILE, "wins 0\n");
    game.loadProfile();
    assert(game.profile.secretUnlock == 0 && !game.classUnlocked(static_cast<int>(ClassType::Tamer)));
    game.profile.bestiary[static_cast<int>(EnemyKind::Slime)] = 100;
    game.checkTamerUnlock();
    assert(game.classUnlocked(static_cast<int>(ClassType::Tamer)) && (game.profile.secretUnlock & 1u));
    for (int lang = 0; lang < LANG_COUNT; ++lang) {
        g_lang = lang;
        assert(std::string(T(CLASSES[static_cast<int>(ClassType::Tamer)].name)).size() > 3);
        assert(std::string(T(CLASSES[static_cast<int>(ClassType::Tamer)].skills[0].name)).size() > 2);
    }
    g_lang = LANG_EN;
}

int main() {
    auto prefix = (fs::temp_directory_path() / "dungeon-game-checks.XXXXXX").string();
    if (!mkdtemp(prefix.data()) || setenv("XDG_DATA_HOME", prefix.c_str(), 1) != 0) {
        std::cerr << "Could not isolate the game's test saves.\n";
        return 1;
    }
    assert(loadFont());
    { Game baseline; checkAdventureBattleBaseline(baseline); }
    Game game;
    assert(g_art.propPic(ART_CURSED_ALTAR));
    checkAwakenedArt();
    for (int k = 0; k < ENEMY_KINDS; ++k)
        assert(g_art.monsterPic(static_cast<EnemyKind>(k)));
    assert(g_art.monsterPic(EnemyKind::Dragon) != g_art.monsterPic(EnemyKind::Queen));
    checkOptions(game, false);
    checkOptions(game, true);
    checkClassUnlocks(game);
    checkNewClassSkills(game);
    checkMonsterPoses(game);
    checkNewBosses(game);
    checkEscalationHeroSkills(game);
    checkOpeningSkillLock(game);
    checkMotionCycles(game);
    checkMotionResidency();
    checkAltarBargains(game);
    checkAltarTrials(game);
    checkRotatingAltarOffers(game);
    checkAltarRarity(game);
    checkCharacterPotion(game);
    checkCursedRoom(game);
    checkRunStats(game);
    checkCurseLevels(game);
    checkBestiary(game);
    checkDailyChallenge(game);
    checkDemonKing(game);
    checkKingGrid(game);
    checkKingTreasures(game);
    checkKingPartFive(game);
    checkKingBalance(game);
    checkKingParties(game);
    checkKingRoomRecoveryAndPerks(game);
    checkKingBestiary(game);
    checkKingPlanningRoundTrip(game);
    checkHardDefense28(game);
    checkKingDaily(game);
    checkRenderResourceLifetime(game);
    checkOrdinaryStoryPools(game);
    checkAreaUpdate(game);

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

    for (int cls = 0; cls < NORMAL_CLASS_END; ++cls) {
        int wipes = 0;
        const auto type = static_cast<ClassType>(cls);
        game.newRun(type);
        for (int frame = 0; frame < WALK_FRAMES; ++frame) {
            assert(g_art.walkPic(type, frame));
            assert(g_art.stepPic(type, frame));
        }
        for (int pose = HF_ATTACK; pose <= HF_HURT; ++pose)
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
        const float visualDuration = game.foes()[0].actionDuration;
        assert(std::abs(travel / visualDuration - 0.6f) < 0.001f);
        game.updateBattle(travel / 2.f);
        assert(game.hero.hp == hp);
        game.updateBattle(travel / 2.f + 0.001f);
        assert(game.hero.hp < hp && game.pendingEnemyImpact == -1);
        assert(game.foes()[0].turn == 1);
        assert(game.foes()[0].actionMotion > 0.f && game.foes()[0].actionMotion < visualDuration * 0.41f);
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
    checkAwakenedEncounters(game);
    checkRoyalAwakening(game);
    checkMercenaries(game);
    checkTamer(game);
    checkSkins(game);
    game.window.close();
    fs::remove_all(prefix);
    std::cout << "Game checks passed\n";
}
