#include "../src/persist.hpp"
#include <cassert>
#include <iostream>

int main() {
    auto temp = (fs::temp_directory_path() / "delve-curse-depth-test.XXXXXX").string();
    assert(mkdtemp(temp.data()) && setenv("XDG_DATA_HOME", temp.c_str(), 1) == 0);
    assert(loadFont());
    Game g;
    g.settings.music=g.settings.sfx=0;
    g.mode=0; g.difficulty=CURSE_DIFFICULTY; g.curse=10;
    g.profile.awakened=1u;
    g.menuClass=0; g.playAwakened=true; g.veteranCursePick=false;
    assert(g.veteranCurseAvailable());
    g.heroStep=Game::HS_HERO;
    assert(g.heroesActivate(W_CURSE_VETERAN) && g.veteranCursePick);
    assert(g.heroesActivate(W_CURSE_VETERAN) && !g.veteranCursePick);
    g.newRun(ClassType::Swordsman);
    assert(g.curseDepthBalance && !g.veteranCurseRun);
    assert(g.hero.statPoints==2 && g.levelAttributePoints(10)==4);
    const auto enemy = [&](EnemyKind k,int d,bool tuned,bool trial) {
        g.depth=d;g.curseDepthBalance=tuned;g.veteranCurseRun=trial;
        rng.seed(713u);
        return g.makeEnemy(k,false,ELITE_NONE);
    };
    for(int d=0;d<=g.dragonDepth();++d) {
        auto baseline=enemy(EnemyKind::Lizard,d,false,false);
        auto tuned=enemy(EnemyKind::Lizard,d,true,false);
        assert(baseline.hp==tuned.hp && baseline.atk==tuned.atk);
    }
    auto stock=enemy(EnemyKind::Queen,g.queenDepth(),false,false);
    auto deeper=enemy(EnemyKind::Queen,g.queenDepth(),true,false);
    auto veteran=enemy(EnemyKind::Queen,g.queenDepth(),true,true);
    assert(stock.hp<deeper.hp && deeper.hp<veteran.hp && stock.atk<deeper.atk && deeper.atk<veteran.atk);
    int previousHp=0,previousAttack=0;
    for(int curse=1;curse<=MAX_CURSE;++curse) {
        g.curse=curse;
        auto e=enemy(EnemyKind::Queen,g.queenDepth(),true,false);
        assert(e.hp>=previousHp && e.atk>=previousAttack);
        previousHp=e.hp;previousAttack=e.atk;
    }
    for (int curse : {2,3,4,5,7}) {
        g.curse=curse; g.playAwakened=true; g.veteranCursePick=true;
        assert(g.veteranCurseAvailable() == (curse>=3));
        g.newRun(ClassType::Swordsman);
        assert(g.veteranCurseRun == (curse>=3));
        assert(g.hero.statPoints == (curse>=5 ? 2 : 4));
        assert(g.levelAttributePoints(10)==4);
        g.saveRun(); assert(g.loadRun());
        assert(g.veteranCurseRun == (curse>=3));
        assert(g.hero.statPoints == (curse>=5 ? 2 : 4));
        if(curse>=3) {
            auto reg=enemy(EnemyKind::Queen,g.queenDepth(),true,false);
            auto veteran=enemy(EnemyKind::Queen,g.queenDepth(),true,true);
            assert(veteran.hp>reg.hp && veteran.atk>reg.atk);
        }
    }
    g.veteranCursePick=false;
    for (bool awakened : {false,true}) for (int curse=0; curse<=MAX_CURSE; ++curse) {
        g.curse=curse; g.playAwakened=awakened;
        g.newRun(ClassType::Swordsman); assert(!g.veteranCurseRun);
        assert(g.hero.statPoints == (curse>=5 ? 2 : 4));
        assert(g.levelAttributePoints(10)==4);
        assert(g.loadRun() && g.hero.statPoints == (curse>=5 ? 2 : 4));
    }
    // Old V2 standard Curse 5 could have four unspent points. Continue preserves them.
    g.curse=5; g.veteranCursePick=false; g.playAwakened=false;
    g.newRun(ClassType::Swordsman); g.hero.statPoints=4; g.saveRun();
    assert(g.loadRun() && !g.veteranCurseRun && g.hero.statPoints==4);
    for (int mode : {1,MODE_DAILY}) {
        g.mode=mode; g.curse=10;
        g.newRun(ClassType::Swordsman);
        assert(!g.curseDepthBalance && !g.veteranCurseRun && g.hero.statPoints==4);
    }
    g.mode=0; g.playAwakened=true;
    g.curse=10;
    for(int mode : {1,MODE_DAILY,MODE_DEMON_KING}) {
        g.mode=mode;
        auto a=enemy(EnemyKind::Queen,g.queenDepth(),false,false);
        auto b=enemy(EnemyKind::Queen,g.queenDepth(),true,true);
        assert(a.hp==b.hp && a.atk==b.atk && g.levelAttributePoints(10)==4);
    }
    g.mode=0; g.veteranCursePick=true;
    g.newRun(ClassType::Swordsman);
    assert(g.veteranCurseRun && g.hero.statPoints==2);
    g.hero.level=8;
    assert(g.gainXp(g.hero.xpNext) && g.hero.level==9 && g.hero.statPoints==6);
    assert(g.gainXp(g.hero.xpNext) && g.hero.level==10 && g.hero.statPoints==9);
    g.depth=g.dragonDepth()+3;
    g.beginNode(NodeType::Fight,static_cast<int>(g.themeForDepth(g.depth)));
    assert(!g.mobs.empty());
    g.mobs[0].squad[0].hp-=1;
    const int hp=g.mobs[0].squad[0].hp,maxHp=g.mobs[0].squad[0].maxHp;
    g.saveRun();
    assert(g.loadRun() && g.veteranCurseRun && g.curseDepthBalance && g.hero.statPoints==9);
    assert(g.mobs[0].squad[0].hp==hp && g.mobs[0].squad[0].maxHp==maxHp);
    auto legacy=readKeyValues(SAVE_FILE);
    legacy.erase("curseDepth");
    std::ostringstream old;
    for(const auto& [key,value]:legacy)old<<key<<' '<<value<<'\n';
    assert(writeFile(SAVE_FILE,old.str()) && g.loadRun());
    assert(!g.curseDepthBalance && !g.veteranCurseRun && g.hero.statPoints==9);
    assert(g.gainXp(g.hero.xpNext) && g.hero.statPoints==13);
    g.playAwakened=false;
    assert(!g.veteranCurseAvailable());
    g.newRun(ClassType::Swordsman);
    assert(!g.veteranCurseRun && g.hero.statPoints==2);
    // New Veteran runs opt in to V4; V3 runs carrying only two fields do not.
    g.curse=10; g.mode=0; g.playAwakened=true; g.veteranCursePick=true;
    g.newRun(ClassType::Swordsman);
    assert(g.storyAwakenedTrialActive() && g.hero.statPoints==2);
    g.saveRun(); assert(g.loadRun() && g.storyAwakenedTrialActive());
    auto v3=readKeyValues(SAVE_FILE); v3["curseDepth"]="1 1";
    std::ostringstream v3Contents;
    for(const auto& [key,value]:v3)v3Contents<<key<<' '<<value<<'\n';
    assert(writeFile(SAVE_FILE,v3Contents.str()) && g.loadRun());
    assert(g.veteranCurseRun && !g.storyAwakenedTrialActive() && g.hero.statPoints==2);
    g.newRun(ClassType::Swordsman);

    const auto start = [&](EnemyKind k,bool awakened) {
        g.mobs.clear(); g.mobs.emplace_back(); g.nodeType=NodeType::Boss;
        auto e=g.makeEnemy(k,false,ELITE_NONE);
        e.awakened=awakened;
        g.mobs[0].squad.push_back(e); g.hero.hp=g.hero.maxHp;
        g.startBattle(0);
    };
    for (int curse : {7,8,10}) {
        g.curse=curse; g.runSeed=713u; rng.seed(713u);
        start(EnemyKind::SlimeKing,true);
        auto& slime=g.foes()[0]; slime.hp=slime.maxHp/2;
        ++g.turnCount; // the hero action that crosses the threshold
        g.kingAwakeningThreshold(slime);
        const int shield=slime.maxHp/5;
        assert(slime.storyWard==shield && shield>0 && slime.storyWardUntil==g.turnCount+1);
        assert(g.kingAbsorbAwakeningWard(0,shield+1)==1 && slime.storyWard==0);
        g.kingAwakeningThreshold(slime); assert(slime.storyWard==0);
    }
    start(EnemyKind::SlimeKing,true);
    g.foes()[0].hp=g.foes()[0].maxHp/2;
    ++g.turnCount; g.kingAwakeningThreshold(g.foes()[0]);
    const int until=g.foes()[0].storyWardUntil;
    g.endRound(); assert(g.foes()[0].storyWard>0 && g.turnCount<until);
    g.turnCount=until; g.endRound(); assert(g.foes()[0].storyWard==0);
    g.storyAwakenedTrial=false;
    start(EnemyKind::SlimeKing,true);
    g.foes()[0].hp=g.foes()[0].maxHp/2;
    g.kingAwakeningThreshold(g.foes()[0]); assert(g.foes()[0].storyWard==0);
    g.storyAwakenedTrial=true;
    start(EnemyKind::SlimeKing,false);
    g.foes()[0].hp=g.foes()[0].maxHp/2;
    g.kingAwakeningThreshold(g.foes()[0]); assert(g.foes()[0].storyWard==0);

    start(EnemyKind::Lich,true);
    sf::Color col;
    g.chooseIntent(0);
    assert(g.foes()[0].intent==Intent::Phase && g.intentText(g.foes()[0],col,false).find("weaken")!=std::string::npos);
    const int normalPower=g.heroAttackPower();
    g.enemyAct(0);
    assert(g.foes()[0].phaseTurns==2 && g.hero.weakTurns==2);
    g.tickHeroStatus(); assert(g.hero.weakTurns==1 && g.heroAttackPower()<normalPower);
    g.tickHeroStatus(); assert(g.hero.weakTurns==0 && g.heroAttackPower()==normalPower);
    g.enemyAct(0); assert(g.hero.weakTurns==0);
    g.foes()[0].turn=1; g.chooseIntent(0); assert(g.foes()[0].intent==Intent::Drain);
    std::cout<<"Cursed-depth and Veteran awakened checks passed\n";
}
