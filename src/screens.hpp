// screens.hpp - input (keyboard, mouse, controller), the clickable widgets of every
// screen, and all drawing.
#pragma once
#include "battle.hpp"

#include "screen_input.hpp"
#include "screen_stage.hpp"
#include "ui_glossary.hpp"
#include "screen_battle.hpp"
#include "screen_menus.hpp"
// Achievement pop-ups slide in at the top right.
void Game::drawToasts(float) {
    if (toasts.empty()) return;
    const Toast& t = toasts.front();
    const State scene = state == State::Paused ? pausedFrom : state;
    if (t.context && (scene == State::Character || scene == State::Shop ||
                      scene == State::Rest || scene == State::PerkChoice)) return;
    const float in = std::min(1.f, t.t * 4.f), out = std::min(1.f, (3.6f - t.t) * 4.f);
    const float k = std::min(in, out);
    // Grow for long translations (up to 440 wide) so the text never gets squeezed or cut off.
    const float need = std::max(textWidth(t.title, 15), textWidth(t.text, 12)) + 24.f;
    const bool battle = state == State::Battle;
    const float w = std::min(std::max(280.f, need), std::min(battle ? 430.f : 440.f, viewRect.width - 20.f));
    const bool wrap = textWidth(t.text, 12) > w - 24.f;   // long translations wrap onto two lines
    const float h = wrap ? 68.f : 54.f;
    // In battle the enemy info box fills the top right and the monsters stand below it, so the
    // toast slides in at the top left, under the turn banner and above the hero.
    const float x = battle ? std::max(0.f, viewRect.left) + 10.f - (w + 10.f) * (1.f - k)
                           : viewRect.left + viewRect.width - (w + 10.f) * k;
    const float y = battle ? 62.f : std::max(10.f, viewRect.top + 10.f);
    drawPanel(window, {x, y, w, h}, sf::Color(30, 24, 20, 240), t.col);
    drawTextFit(window, t.title, x + 12.f, y + 6.f, 15, w - 24.f, t.col);
    if (wrap) drawWrapped(window, t.text, x + 12.f, y + 27.f, 12, w - 24.f, 15.f, sf::Color(225, 220, 210), 2);
    else drawTextFit(window, t.text, x + 12.f, y + 28.f, 12, w - 24.f, sf::Color(225, 220, 210));
}

void Game::updateTutorial() {
    if (tutorialScene != state || time >= tutorialUntil || !settings.contextTips || (state == State::Battle && itemMenu))
        tutorialTarget = -1;
    if (kingActive || !settings.contextTips || !runActive) return;
    auto offer = [&](ContextTip flag, int target, const char* message) {
        if (profile.seenTips & flag) return;
        profile.seenTips |= flag;
        tutorialTarget = target;
        tutorialScene = state;
        tutorialMessage = message;
        tutorialUntil = time + 8.f;
        saveProfile();
    };
    switch (state) {
        case State::Battle:
            if (!inBattle() || busy() || itemMenu || result != BattleResult::None) break;
            if (!(profile.seenTips & TipFirstBattle))
                offer(TipFirstBattle, W_ACT + 3, "Defend when an enemy prepares a heavy hit.");
            else if (!skillsLocked())
                offer(TipSkillReady, W_ACT + 1, "Your class skills are ready to use.");
            break;
        case State::Shop: offer(TipFirstShop, W_BUY, "Buy a potion to heal in battle."); break;
        case State::Rest: offer(TipFirstRest, W_REST, "Rest to recover health before the next fight."); break;
        case State::PerkChoice: offer(TipFirstPerk, W_PERK, "Compare both perks before choosing a permanent upgrade."); break;
        default: break;
    }
}

void Game::drawTutorial() {
    if (kingActive || !settings.contextTips || tutorialTarget < 0 || tutorialScene != state || time >= tutorialUntil) return;
    const auto widget = std::find_if(widgets.begin(), widgets.end(), [&](const Widget& w) { return w.id == tutorialTarget; });
    if (widget == widgets.end()) return;
    const auto& r = widget->r;
    sf::RectangleShape ring({r.width + 6.f, r.height + 6.f});
    ring.setPosition(r.left - 3.f, r.top - 3.f);
    ring.setFillColor(NONE);
    ring.setOutlineThickness(2.f);
    ring.setOutlineColor(sf::Color(255, 230, 120, 210));
    window.draw(ring);
    sf::FloatRect label;
    switch (state) {
        case State::Battle:
            if (focused(W_ACT + 1) || focused(W_ACT + 2)) return;
            label = {18.f, 440.f, 379.f, 32.f};
            break;
        case State::Shop: label = {54.f, 465.f, 515.f, 24.f}; break;
        case State::Rest: label = {30.f, 365.f, 280.f, 44.f}; break;
        case State::PerkChoice: label = {90.f, 432.f, 620.f, 34.f}; break;
        default: return;
    }
    drawPanel(window, label, sf::Color(28, 22, 26));
    drawWrappedFit(window, T(tutorialMessage), label.left + 8.f, label.top + 4.f,
                   UI_HELP_SIZE, label.width - 16.f, label.height - 4.f, UI_HELP_COLOR);
}

void Game::drawOverlays() {
    if (fade > 0.f) dimScreen(u8(255 * clamp01(fade)));
    if (flashWhite > 0.f) {
        sf::RectangleShape r({viewRect.width, viewRect.height});
        r.setPosition(viewRect.left, viewRect.top);
        r.setFillColor(sf::Color(255, 255, 255, u8(200 * clamp01(flashWhite))));
        window.draw(r);
    }
    drawToasts(0.f);
    drawTutorial();
}

void Game::drawScene(State s) {
    if (s == State::Medals) { drawMedals(); return; }
    if (kingActive && s != State::Options) { drawKing(); return; }
    switch (s) {
        case State::Menu:       drawMenu(); break;
        case State::Options:    drawOptions(); break;
        case State::Records:    drawRecords(); break;
        case State::Exploring:  drawExploration(); drawHUD(); break;
        case State::Battle:
            if (!inBattle()) break;
            drawBattleStage();
            drawHUD();
            break;
        case State::Paused:     drawScene(pausedFrom); drawPause(); break;
        case State::Character:  drawCharacter(); break;
        case State::PerkChoice: drawPerkChoice(); break;
        case State::Map:        drawMap(); break;
        case State::Shop:       drawShop(); break;
        case State::Rest:       drawRest(); break;
        case State::Blacksmith: drawBlacksmith(); break;
        case State::Mystery: case State::MysteryResult: drawMystery(); break;
        case State::Altar:      drawAltarMenu(); break;
        case State::AltarChoice: drawAltarChoice(); break;
        case State::Treasure:   drawTreasure(); break;
        case State::GameOver: case State::Victory: drawEnd(); break;
    }
}

void Game::draw() {
    g_art.beginArtFrame(state == State::Menu && !kingActive && (frontMenu || heroStep == HS_HUB));
    // Records and Medals show every class, so the last run's awakened glow must not leak onto them.
    g_heroAwakened = state != State::Menu && state != State::Records && state != State::Medals && !kingActive && hero.awakened;
    g_art.loadAwakened(g_heroAwakened ? static_cast<int>(hero.cls) : -1);
    { const int skinCls = activeSkinClass(); g_art.loadSkin(skinCls, skinCls >= 0 ? profile.skin[skinCls] : 0); }
    g_art.setMonsterSkins(monsterSkinMask());
    const State scene = state == State::Paused ? pausedFrom : state;
    unsigned awakenedMask = 0;
    const auto collectAwakened = [&](const Mob& mob) {
        for (const auto& enemy : mob.squad)
            if (enemy.awakened && (enemy.alive || enemy.death < 1.f)) {
                awakenedMask |= 1u << monsterPoseSlot(enemy.kind, altForm(enemy));
                if (enemy.kind == EnemyKind::Dragon && scene == State::Battle)
                    awakenedMask |= (1u << MAGMA_POSES) | (1u << monsterPoseSlot(enemy.kind));
            }
    };
    if (scene == State::Battle && inBattle()) collectAwakened(mobs[battleMob]);
    else if (!kingActive && (scene == State::Exploring || scene == State::Character || scene == State::PerkChoice ||
             scene == State::Shop || scene == State::Rest || scene == State::Blacksmith || scene == State::Treasure ||
             scene == State::Mystery || scene == State::MysteryResult || scene == State::Altar || scene == State::AltarChoice))
        for (const auto& mob : mobs) collectAwakened(mob);
    if (kingActive && state == State::KingManage && kingManagedUnit >= 0 &&
        kingManagedUnit < static_cast<int>(king.roster.size()) && king.roster[kingManagedUnit].awakened)
        awakenedMask |= 1u << monsterPoseSlot(kingEvolution(KING_RECRUITS[king.roster[kingManagedUnit].recruit].kind));
    g_art.loadAwakenedEnemies(awakenedMask, scene == State::Battle ? awakenedMask : 0);
    const int focusedClass = focusId >= W_CLASS && focusId < W_CLASS + CLASS_COUNT ? focusId - W_CLASS : menuClass;
    const bool heroSelection = state == State::Menu && !frontMenu && mode != MODE_DEMON_KING && heroStep == HS_HERO;
    g_art.previewHeroWalk(heroSelection && focusedClass >= 0 && focusedClass < CLASS_COUNT &&
                          classPlayable(focusedClass) ? focusedClass : -1);
    if (scene != State::Rest && scene != State::Blacksmith) {
        g_art.unloadSmith();
        g_art.unloadServiceMotion(g_art.smithMotion);
    }
    if (kingActive || nodeType != NodeType::Rest ||
        (scene != State::Rest && scene != State::Blacksmith && scene != State::Exploring && scene != State::Character))
        g_art.unloadServiceMotion(g_art.fireMotion);
    if (state == State::Menu) {
        g_art.unloadBackground();
        g_art.unloadHeroMotion();
        g_art.loadMonsterPoses(0);
    }
    window.clear(sf::Color(18, 14, 16));
    window.setView(gameView);
    drawScene(state);
    drawOverlays();
    window.display();
    g_art.finishArtFrame();
}

void Game::openMedals(bool demons, bool fromKing) {
    demonMedals = demons;
    medalsFromKing = fromKing;
    medalPage = 0;
    state = State::Medals;
    focusId = -1;
}

void Game::drawMedals() {
    drawBackdrop();
    drawTitle(T("Achievements"), 18.f, 30, sf::Color(235, 190, 90));
    drawButton(window, {180.f, 64.f, 210.f, 38.f}, T("Heroes Mode"), focused(W_MEDAL_HERO) || !demonMedals);
    drawButton(window, {410.f, 64.f, 210.f, 38.f}, T("Demon King Mode"), focused(W_MEDAL_KING) || demonMedals);
    const std::uint64_t bits = demonMedals ? profile.kingMedals : profile.ach;
    const int size = demonMedals ? static_cast<int>(std::size(KING_MEDALS)) : ACH_COUNT;
    const AchDef* medals = demonMedals ? KING_MEDALS : ACHIEVEMENTS;
    const int pages = (size + MEDALS_PER_PAGE - 1) / MEDALS_PER_PAGE;
    medalPage = std::clamp(medalPage, 0, pages - 1);
    for (int k = 0; k < MEDALS_PER_PAGE; ++k) {
        const int i = medalPage * MEDALS_PER_PAGE + k;
        if (i >= size) break;
        const bool got = bits >> i & 1u;
        const sf::FloatRect r = medalCard(k);
        drawCard(window, r, false, true, got ? sf::Color(226, 191, 104) : sf::Color(100, 84, 120));
        if (got) window.draw(circ(9.f, sf::Color(226, 191, 104), {r.left + r.width - 18.f, r.top + 16.f}));
        drawTextFit(window, T(medals[i].name), r.left + 12, r.top + 8, 17, r.width - 44,
                    got ? sf::Color(250, 222, 150) : sf::Color(171, 155, 178));
        drawWrapped(window, T(medals[i].desc), r.left + 12, r.top + 36, 13, r.width - 24, 16, sf::Color(205, 193, 207), 3);
    }
    int earned = 0;
    for (int i = 0; i < size; ++i) earned += static_cast<int>(bits >> i & 1u);
    drawText(window, F("Page {0} / {1}", medalPage + 1, pages) + "   -   " + F("{0} / {1} earned", earned, size), WIN_W / 2.f, 434.f, 14,
             sf::Color(220, 200, 160), true);
    drawButton(window, MEDAL_PREV, T("Previous"), focused(W_MEDAL_PREV));
    drawButton(window, MEDAL_NEXT, T("Next"), focused(W_MEDAL_NEXT));
    drawButton(window, MEDAL_BACK, T("Back"), focused(W_HOME_BACK));
}

#include "heroes_menu.hpp"
#include "mercenary.hpp"
