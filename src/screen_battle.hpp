// Battle stage, target information and the gameplay HUD.
// Included in order by screens.hpp; not a standalone header.

// ---------- Drawing: battle ----------
void Game::drawStatusIcon(float& x, float y, const std::string& label, int turns, sf::Color col) {
    const std::string s = turns > 0 ? label + " " + std::to_string(turns) : label;
    const float w = textWidth(s, 11) + 10.f;
    window.draw(rect({w, 16.f}, alpha(shade(col, -90), 0.9f), {x + w / 2.f, y + 8.f}, 0.f, col, 1.f));
    drawText(window, s, x + w / 2.f, y + 1.f, 11, col, true);
    x += w + 5.f;
}

void Game::drawBattleStage() {
    window.setView(shakenView());
    const ArtPic* bgArt = g_art.bgPic(static_cast<int>(theme));
    if (bgArt) {
        // the painted room covers everything above the HUD, keeping its shape; the floor stays in view
        const float pad = 60.f;
        const sf::FloatRect area(viewRect.left - pad, std::min(0.f, viewRect.top) - pad, viewRect.width + 2.f * pad,
                                 STAGE_H - std::min(0.f, viewRect.top) + pad);
        const sf::Vector2u ts = bgArt->tex.getSize();
        const float sc = std::max(area.width / ts.x, area.height / ts.y);
        sf::Sprite bg(bgArt->tex);
        bg.setScale(sc, sc);
        bg.setPosition(area.left + (area.width - ts.x * sc) / 2.f, STAGE_H + 25.f - ts.y * sc);
        // big backgrounds (1536x1024) have a floor strip in their bottom third: put the
        // fighters' feet about 78% down the picture, so they stand in the middle of it
        if (ts.y >= 600) bg.setPosition(bg.getPosition().x, HERO_STAGE_POS.y + 62.f - ts.y * 0.78f * sc);
        if (bg.getPosition().y > area.top) bg.setPosition(bg.getPosition().x, area.top);
        const bool big = ts.y >= 600;   // the big paintings are already dark: dim them less
        bg.setColor(big ? sf::Color(240, 238, 235) : sf::Color(205, 200, 195));
        window.draw(bg);
        gradientRect(window, {area.left, area.top, area.width, STAGE_H - area.top}, sf::Color(0, 0, 0, big ? 70 : 130), sf::Color(0, 0, 0, big ? 0 : 10));
    } else {
        drawWallMargins(0.5f);
        sf::Sprite bg(bgTex.getTexture());
        bg.setScale(1.f / BG_SCALE, 1.f / BG_SCALE);
        bg.setColor(sf::Color(140, 140, 140));
        window.draw(bg);
        gradientRect(window, {0.f, 0.f, WIN_W * 1.f, STAGE_H}, sf::Color(0, 0, 0, 170), sf::Color(0, 0, 0, 40));
    }

    // platforms
    const ThemeDef& th = themeDef();
    auto platform = [&](sf::Vector2f p, float r) {
        if (bgArt) {   // the painting has its own floor: just a soft shadow
            window.draw(circ(r * 0.8f, sf::Color(0, 0, 0, 110), p + sf::Vector2f(0, 4), NONE, 0.f, {1.f, 0.22f}));
            return;
        }
        window.draw(circ(r + 5.f, sf::Color(0, 0, 0, 120), p + sf::Vector2f(0, 8), NONE, 0.f, {1.f, 0.24f}));
        window.draw(circ(r, shade(th.floorB, -10), p, shade(th.floorB, 40), 3.f, {1.f, 0.22f}));
        window.draw(circ(r * 0.78f, shade(th.floorB, 10), p + sf::Vector2f(0, -2), NONE, 0.f, {1.f, 0.16f}));
    };
    platform(HERO_STAGE_POS + sf::Vector2f(0, 62), 90.f);
    for (int i = 0; i < foeCount(); ++i)
        if (foes()[i].death < 1.f) platform(foeBase(i) + sf::Vector2f(0, 23.f * foeScale(i)), foeCount() > 1 ? 62.f : 90.f);
    drawParticles(ambient, false);

    if (classCombat.skeletonTurns > 0) {
        RS summon;
        summon.transform.translate(SKELETON_STAGE_POS).scale(1.75f, 1.75f);
        drawShadow(SKELETON_STAGE_POS + sf::Vector2f(0.f, 30.f), 26.f, 6.f);
        drawEnemySprite(window, summon, EnemyKind::Skeleton, time);
    }

    drawMercsOnStage();
    // hero
    {
        if (kingInParty() && partyScene) drawPartyFighters();
        else {
        const sf::Vector2f hp = heroStagePos();
        g_flash = heroFlash > 0.f ? heroFlash * 4.f : 0.f;
        g_alpha = result == BattleResult::Lost && endTimer > 0.f ? clamp01(endTimer / 1.4f) : 1.f;
        RS rs;
        rs.transform.translate(hp).scale(STAGE_SCALE, STAGE_SCALE);
        if (hero.defending) window.draw(circ(28.f, sf::Color(120, 180, 255, 50), {0.f, 0.f}, sf::Color(150, 200, 255, 160), 1.f), rs);
        if (hero.barrier > 0) {
            const float p = 0.5f + 0.5f * std::sin(time * 4.f);
            window.draw(circ(26.f, sf::Color(255, 230, 140, u8(30 + 30 * p)), {0.f, 0.f}, sf::Color(255, 230, 140, 180), 1.f, {0.8f, 1.f}), rs);
        }
        if (hero.smokeTurns > 0 && std::fmod(time, 0.12f) < 0.02f)
            particles.push_back(Particle{hp + sf::Vector2f(randFloat(-40, 40), randFloat(-20, 50)), {randFloat(-10, 10), -15.f},
                                         1.2f, 1.2f, randFloat(8.f, 16.f), 0.f, 1.f, sf::Color(150, 150, 165, 90), false});
        const float pp = heroPose != Pose::Idle ? clamp01(heroPoseT / heroPoseDur) : 0.f;
        g_heroSkillPose = heroPoseSkill;
        g_heroDefeated = result == BattleResult::Lost && hero.hp <= 0;
        drawHeroSprite(window, rs, hero.cls, 0.f, false, time, heroRaging() && !g_heroDefeated, g_heroDefeated ? Pose::Idle : heroPose, pp, heroSkillIndex);
        g_heroSkillPose = g_heroDefeated = false;
        g_flash = 0.f;
        g_alpha = 1.f;
    }

    }

    // foes, back ones first
    std::array<int, 3> partyDrawOrder{{0, 1, 2}};
    std::vector<int> adventureDrawOrder;
    if (!kingInParty())
        for (int i = 0; i < foeCount(); ++i) adventureDrawOrder.push_back(i);
    int* order = kingInParty() ? partyDrawOrder.data() : adventureDrawOrder.data();
    if (foeCount() > 1)
        std::sort(order, order + foeCount(), [&](int a, int b) { return foeBase(a).y < foeBase(b).y; });
    for (int slot = 0; slot < foeCount(); ++slot) {
        const int i = order[slot];
        const Enemy& e = foes()[i];
        if (e.death >= 1.f) continue;
        const sf::Vector2f ep = foePos(i);
        const float deathF = e.death > 0.f ? clamp01(e.death) : 0.f;
        g_flash = e.flash > 0.f ? e.flash * 4.f : deathF * 1.5f;
        g_alpha = 1.f - deathF;
        const auto paintedPose = [&](int pose) {
            return (e.awakened && g_art.enemyAwakenedPic(e.kind, altForm(e), pose)) ||
                   g_art.foePosePic(e.kind, altForm(e), pose);
        };
        const bool posedDeath = deathF > 0.f && !e.mirror && paintedPose(MP_DEFEATED);
        if (posedDeath) {   // show the defeated painting for a moment, then let it fade
            g_flash = std::max(0.f, 1.f - deathF * 4.f) * 0.8f;
            g_alpha = deathF < 0.45f ? 1.f : 1.f - (deathF - 0.45f) / 0.55f;
        }
        const float s = foeScale(i);
        // Painted battle pose: defeated while dying, hurt while knocked back, attack or
        // special in the middle of an action.
        int monPose = MP_NONE;
        if (!e.mirror) {
            const float act = e.actionMotion > 0.f ? 1.f - e.actionMotion / e.actionDuration : -1.f;
            if (deathF > 0.f) monPose = MP_DEFEATED;
            else if (e.knock > 3.f) monPose = MP_HURT;
            else if (act >= 0.12f && act <= 0.9f) monPose = monsterActionPose(e.animatedIntent, e.kind);
            if (!paintedPose(monPose)) monPose = MP_NONE;
        }
        RS rs;
        if (monPose == MP_DEFEATED)   // the painted defeated pose just sinks a little while dissolving
            rs.transform.translate(ep + sf::Vector2f(0.f, deathF * 4.f * s / 3.f)).scale(-s, s);
        else   // death: the monster tips over and sinks while dissolving
            rs.transform.translate(ep + sf::Vector2f(0.f, deathF * 10.f * s / 3.f)).rotate(deathF * 25.f).scale(-s * (1.f + deathF * 0.15f), s * (1.f - deathF * 0.35f));
        if (e.elite >= 0 && deathF <= 0.f) {
            const float p = 0.5f + 0.5f * std::sin(time * 5.f);
            const sf::Color glow = e.cursed ? sf::Color(180, 80, 255) : sf::Color(255, 200, 60);
            window.draw(circ(24.f + p * 2.f, alpha(glow, (35 + 35 * p) / 255.f), {0.f, 0.f}), RS(sf::BlendAdd).transform * rs.transform);
        }
        if (e.shieldTurns > 0)
            window.draw(circ(26.f, sf::Color(230, 225, 200, 40), {0.f, 0.f}, sf::Color(230, 225, 200, 150), 1.f), rs);
        const bool charging = e.alive && e.intent == Intent::Heavy && !e.stunned && !e.frozen && result == BattleResult::None;
        if (charging) {
            const float p = 0.5f + 0.5f * std::sin(time * 14.f);
            window.draw(circ(26.f + p * 3.f, sf::Color(255, 60, 30, u8(40 + 50 * p)), {0.f, 0.f}), rs);
        }
        if (e.frozen) g_flash = std::max(g_flash, 0.35f);
        RS body = rs;
        if (e.actionMotion > 0.f && e.alive) {
            const float p = 1.f - e.actionMotion / e.actionDuration;
            const auto motion = sampleMotion(enemySkillMotion(e.kind, e.animatedIntent), p);
            body.transform.translate(motion.x, motion.y).rotate(motion.angle, {0.f, 16.f})
                          .scale(1.f + motion.stretch, 1.f - motion.stretch * 0.65f, 0.f, 16.f);
        }
        const float lungePhase = clamp01(1.f - e.lunge / 0.35f);
        if (e.mirror) {
            window.draw(circ(21.f, sf::Color(140, 69, 186, 55), {0.f, 0.f}), body);
            const int skill = e.animatedIntent == Intent::Heavy ? 0 : e.animatedIntent == Intent::Shield ? 1 : -1;
            const Pose pose = e.actionMotion <= 0.f ? Pose::Idle :
                              skill == 1 ? Pose::Block : info().usesMana ? Pose::Cast : Pose::Swing;
            g_heroSkillPose = skill >= 0;
            drawHeroSprite(window, body, hero.cls, 0.f, false, time, false, pose,
                           1.f - e.actionMotion / e.actionDuration, skill);
            g_heroSkillPose = false;
        } else {
            drawEnemySprite(window, body, e.kind, time + e.animOffset, altForm(e),
                            lungePhase * 2.f * PI, e.lunge > 0.f && monPose == MP_NONE ? 0.7f * std::sin(lungePhase * PI) : 0.f,
                            sf::Color::White, monPose, e.awakened);
        }
        if (kingActive && king.awakeningWards[i] > 0)
            window.draw(circ(25.f, sf::Color(180, 116, 255, 34), {0.f, 0.f}, sf::Color(204, 155, 255, 150),
                             1.f, {1.f, 1.15f}), rs);
        if (e.frozen) {
            window.draw(circ(24.f, sf::Color(170, 230, 255, 70), {0.f, 0.f}, sf::Color(220, 245, 255, 160), 1.f, {1.f, 1.2f}), rs);
            for (int k = 0; k < 5; ++k) {
                const float a = k * 72.f * PI / 180.f;
                window.draw(poly({{std::cos(a) * 18.f, std::sin(a) * 22.f}, {std::cos(a + 0.2f) * 26.f, std::sin(a + 0.2f) * 30.f},
                                  {std::cos(a + 0.35f) * 18.f, std::sin(a + 0.35f) * 22.f}}, sf::Color(200, 240, 255, 180)), rs);
            }
        }
        g_flash = 0.f;
        g_alpha = 1.f;
        if (!e.alive) continue;
        if (e.poisonTurns > 0 && std::fmod(time + i * 0.1f, 0.3f) < 0.02f)
            particles.push_back(Particle{ep + sf::Vector2f(randFloat(-10, 10) * s, randFloat(-10, 7) * s), {0.f, -30.f}, 0.8f, 0.8f, 3.f, 0.f, 1.f,
                                         sf::Color(130, 240, 80), true});
        if (e.burnTurns > 0 && std::fmod(time + i * 0.1f, 0.15f) < 0.02f)
            particles.push_back(Particle{ep + sf::Vector2f(randFloat(-10, 10) * s, randFloat(-3, 10) * s), {0.f, -60.f}, 0.6f, 0.6f, 3.5f, 0.f, 1.f,
                                         sf::Color(255, 140, 40), true});
        if (e.stunned)
            for (int k = 0; k < 3; ++k) {
                const float a = time * 4.f + k * 2.1f;
                window.draw(circ(4.f, sf::Color(255, 240, 120), ep + sf::Vector2f(std::cos(a) * 9.f * s, -23.f * s + std::sin(a) * 8.f)));
            }
    }

    drawProjectiles();
    renderLights(true);
    drawFx();
    drawParticles(ambient, true);
    drawParticles(particles, true);
    drawParticles(particles, false);

    // small HP bar, intent and target marker under / over every foe
    if (battleIntro <= 0.f)
        for (int i = 0; i < foeCount(); ++i) {
            const Enemy& e = foes()[i];
            if (!e.alive) continue;
            const sf::Vector2f b = foeBase(i);
            const float s = foeScale(i);
            if (foeCount() > 1) {
                const float y = b.y + 22.f * s + 4.f;
                drawBar(window, b.x - 34.f, y, 68.f, 6.f, e.shownHp, static_cast<float>(e.maxHp), sf::Color(210, 60, 55), e.ghostHp);
                if (result == BattleResult::None) {
                    sf::Color ic;
                    const std::string it = intentText(e, ic, true);
                    drawText(window, it, b.x, y + 7.f, 12, ic, true);
                    if (const std::string aim = aimLabel(e); !aim.empty()) drawText(window, aim, b.x, y + 20.f, 11, sf::Color(255, 230, 160), true);
                }
            }
            if (kingInParty()) {
                const char number[] = {static_cast<char>('1' + i), '\0'};
                window.draw(circ(7.f, sf::Color(138, 56, 55), {b.x, b.y - 24.f * s - 8.f}));
                drawText(window, number, b.x, b.y - 24.f * s - 15.f, 10, sf::Color::White, true);
            } else if (i == targetIdx && result == BattleResult::None && foeCount() > 1) {
                const float bob = std::sin(time * 6.f) * 3.f;
                const float ty = b.y - 24.f * s - 14.f + bob;
                window.draw(poly({{b.x - 8.f, ty}, {b.x + 8.f, ty}, {b.x, ty + 10.f}}, sf::Color(255, 220, 90), sf::Color(90, 60, 10), 1.5f));
            }
            if (focused(W_FOE + i) && keyboardNav) {
                window.draw(circ(22.f * s, NONE, b + sf::Vector2f(0.f, 20.f * s), sf::Color(255, 230, 120, 200), 2.f, {1.f, 0.25f}));
            }
        }
    drawTexts();
    window.setView(gameView);

    if (battleIntro <= 0.f) {
        fixTarget();
        drawFoePlate(foes()[std::clamp(targetIdx, 0, foeCount() - 1)]);
        if (kingInParty()) return;
        std::string banner;
        sf::Color bc(255, 230, 160);
        if (result == BattleResult::Won)       { banner = T("VICTORY"); bc = sf::Color(255, 215, 80); }
        else if (result == BattleResult::Lost) { banner = T("DEFEATED"); bc = sf::Color(255, 80, 70); }
        else if (result == BattleResult::Fled) { banner = T("ESCAPED"); }
        else if (busy())                       { banner = T("Enemy turn"); bc = sf::Color(255, 150, 130); }
        else                                   { banner = T("Your turn"); }
        drawText(window, banner, 225.f, 18.f, result == BattleResult::None ? 20 : 30, bc, true);
        if (result == BattleResult::None && !busy() && foeCount() > 1)
            drawText(window, T("Click a monster or press Tab to change target"), 225.f, 46.f, 11, sf::Color(170, 160, 150), true);
    }
}

// Panel with the targeted monster's details and its next move.
void Game::drawFoePlate(const Enemy& e) {
    const EnemyStats& st = statsOf(e);
    const sf::FloatRect plate(450.f, 8.f, 336.f, 112.f);
    drawPanel(window, plate);
    const std::string name = foeName(e);
    drawTextFit(window, name, plate.left + 12.f, plate.top + 5.f, 17, 180.f,
                st.boss ? sf::Color(230, 150, 255) : e.elite >= 0 ? sf::Color(255, 210, 90) : sf::Color(255, 210, 160));
    std::string infoS = F("DEF {0}  RES {1}", effDef(e), effMr(e));
    if (enemyEvasion(e) > 0) infoS += "  " + F("EVA {0}%", enemyEvasion(e));
    drawTextRight(window, infoS, plate.left + plate.width - 12.f, plate.top + 9.f, 11, sf::Color(190, 180, 170));
    drawBar(window, plate.left + 12.f, plate.top + 28.f, plate.width - 24.f, 13.f, e.shownHp,
            static_cast<float>(e.maxHp), sf::Color(210, 60, 55), e.ghostHp,
            std::to_string(std::max(0, e.hp)) + " / " + std::to_string(e.maxHp));
    // weaknesses and resistances
    float x = plate.left + 12.f;
    const float wy = plate.top + 46.f;
    if (st.weak) {
        drawText(window, T("Weak:"), x, wy, 11, sf::Color(170, 160, 150));
        x += textWidth(T("Weak:"), 11) + 4.f;
        for (int el = 0; el < ELEM_COUNT; ++el)
            if (st.weak & (1 << el)) {
                drawText(window, T(ELEM_NAMES[el]), x, wy, 11, ELEM_COLORS[el]);
                x += textWidth(T(ELEM_NAMES[el]), 11) + 6.f;
            }
        x += 6.f;
    }
    if (st.resist) {
        drawText(window, T("Resists:"), x, wy, 11, sf::Color(170, 160, 150));
        x += textWidth(T("Resists:"), 11) + 4.f;
        for (int el = 0; el < ELEM_COUNT; ++el)
            if (st.resist & (1 << el)) {
                drawText(window, T(ELEM_NAMES[el]), x, wy, 11, shade(ELEM_COLORS[el], -50));
                x += textWidth(T(ELEM_NAMES[el]), 11) + 6.f;
            }
    }
    float ix = plate.left + 12.f;
    const float iy = plate.top + 64.f;
    if (e.cursed) drawStatusIcon(ix, iy, T("CURSED"), 0, sf::Color(200, 130, 255));
    if (e.elite >= 0) drawStatusIcon(ix, iy, T(ELITE_NAMES[e.elite]), 0, sf::Color(255, 210, 90));
    if (e.graveMarked) drawStatusIcon(ix, iy, T("MARKED"), 0, sf::Color(175, 150, 205));
    if (e.lastStand) drawStatusIcon(ix, iy, T("LAST STAND"), 0, sf::Color(235, 125, 115));
    if (e.phase2) drawStatusIcon(ix, iy, e.kind == EnemyKind::Dragon ? T("MAGMA FORM") : T("ENRAGED"), 0, sf::Color(255, 80, 70));
    if (queenProtected(e)) drawStatusIcon(ix, iy, T("DMG TAKEN -50%"), 0, sf::Color(215, 170, 255));
    if (storyAwakenedTrialActive() && e.storyWard > 0)
        drawStatusIcon(ix, iy, F("WARD +{0}", e.storyWard), 0, sf::Color(150, 225, 195));
    if (royalFury(e)) drawStatusIcon(ix, iy, T("FURY +30%"), 0, sf::Color(255, 95, 85));
    else if (e.royalPowerTurns > 0) drawStatusIcon(ix, iy, T("DAMAGE +20%"), e.royalPowerTurns, sf::Color(255, 180, 105));
    if (e.shieldTurns > 0) drawStatusIcon(ix, iy, "+DEF", e.shieldTurns, sf::Color(230, 225, 200));
    if (e.phaseTurns > 0) drawStatusIcon(ix, iy, T("PHASED"), e.phaseTurns, sf::Color(150, 210, 255));
    if (e.shadowHits > 0) drawStatusIcon(ix, iy, T("SHADOW"), e.shadowHits, sf::Color(235, 90, 120));
    if (e.poisonTurns > 0) drawStatusIcon(ix, iy, T("POISON"), e.poisonTurns, sf::Color(150, 255, 90));
    if (e.burnTurns > 0) drawStatusIcon(ix, iy, T("BURN"), e.burnTurns, sf::Color(255, 150, 60));
    if (e.weakTurns > 0) drawStatusIcon(ix, iy, T("WEAK"), e.weakTurns, sf::Color(255, 170, 90));
    if (e.stunned) drawStatusIcon(ix, iy, T("STUNNED"), 0, sf::Color(150, 200, 255));
    if (e.frozen) drawStatusIcon(ix, iy, T("FROZEN"), 0, sf::Color(150, 230, 255));
    if (result == BattleResult::None && e.alive) {
        sf::Color ic;
        std::string it = intentText(e, ic, false);
        if (const std::string aim = aimLabel(e); !aim.empty()) it += "  " + aim;
        const bool danger = e.intent == Intent::Heavy && !e.stunned && !e.frozen;
        const float p = 0.5f + 0.5f * std::sin(time * 10.f);
        drawText(window, T("Next:"), plate.left + 12.f, plate.top + 87.f, 13, sf::Color(170, 160, 150));
        drawTextFit(window, it, plate.left + 16.f + textWidth(T("Next:"), 13), plate.top + 86.f, 14, 250.f,
                    danger ? lerpColor(ic, sf::Color(255, 230, 140), p) : ic);
    }
    // a warning for any heavy attack coming from any foe
    if (!kingInParty() && result == BattleResult::None)
        for (int i = 0; i < foeCount(); ++i) {
            const Enemy& f = foes()[i];
            if (f.alive && f.intent == Intent::Heavy && !f.stunned && !f.frozen) {
                const float p = 0.5f + 0.5f * std::sin(time * 10.f);
                drawText(window, F("!! {0} incoming - DEFEND !!", heavyName(f)), 400.f, 336.f, 16,
                         lerpColor(sf::Color(255, 80, 60), sf::Color(255, 220, 120), p), true);
                break;
            }
        }
}

// ---------- Drawing: HUD ----------
void Game::drawHeroStats(float y0) {
    drawText(window, std::string(T(info().name)) + "   " + F("Lv {0}", hero.level), 20, y0, 16, sf::Color(235, 235, 235));
    const std::string st = info().usesMana && hero.cls == ClassType::Mage
        ? F("MAG {0}  RES {1}  DEF {2}", heroSpellPower(), heroMr(), heroDef())
        : F("ATK {0}  DEF {1}  RES {2}", heroAttackPower(), heroDef(), heroMr());
    drawTextRight(window, st, 390.f, y0 + 2.f, 13,
                  hero.weakTurns > 0 || hero.sunderTurns > 0 ? sf::Color(220, 140, 255) : sf::Color(190, 190, 190));
    const float hpVal = state == State::Battle ? shownHeroHp : static_cast<float>(hero.hp);
    const float ghost = state == State::Battle ? ghostHeroHp : -1.f;
    const float frac = static_cast<float>(hero.hp) / hero.maxHp;
    const sf::Color hpCol = frac > 0.5f ? sf::Color(70, 200, 90) : frac > 0.25f ? sf::Color(220, 180, 50) : sf::Color(220, 60, 50);
    std::string hpLabel = std::string(T("HP")) + " " + std::to_string(std::max(0, hero.hp)) + " / " + std::to_string(hero.maxHp);
    if (hero.barrier > 0) hpLabel += "  (+" + std::to_string(hero.barrier) + ")";
    drawBar(window, 20, y0 + 22.f, 370, 14, hpVal, static_cast<float>(hero.maxHp), hpCol, ghost, hpLabel);
    drawBar(window, 20, y0 + 39.f, 370, 9, static_cast<float>(hero.mp), static_cast<float>(hero.maxMp),
            info().usesMana ? sf::Color(70, 110, 230) : sf::Color(200, 170, 60));
    drawText(window, std::string(T(resName())) + " " + std::to_string(hero.mp) + "/" + std::to_string(hero.maxMp),
             205.f, y0 + 35.5f, 11, sf::Color(240, 240, 240), true);
    drawBar(window, 20, y0 + 51.f, 370, 4, static_cast<float>(hero.xp), static_cast<float>(hero.xpNext), sf::Color(90, 170, 255));
}

void Game::drawLog(float y0) {
    sf::RectangleShape divider({2.f, HUD_H - 20.f});
    divider.setPosition(405.f, y0 + 6.f);
    divider.setFillColor(sf::Color(90, 70, 50));
    window.draw(divider);
    int row = 0;
    const int n = static_cast<int>(log.size());
    for (const std::string& line : log) {
        const float a = 0.45f + 0.55f * (row + 1) / std::max(1, n);
        drawTextFit(window, line, 418, y0 + 2.f + row * 19.f, 13, 372.f, alpha(sf::Color(230, 225, 215), a));
        ++row;
    }
}

void Game::drawBattleButtons(float y0) {
    const bool canAct = !busy() && result == BattleResult::None;
    // tooltip for the focused button, otherwise a tip
    std::string tip = F("Watch the enemies' next moves. Defend blocks and restores {0}.", T(resName()));
    for (int i = 0; i < 2; ++i)
        if (focused(W_ACT + i + 1)) {
            const SkillDef& sk = info().skills[i];
            tip = std::string(T(sk.name)) + ": " + T(sk.desc) + "  " + F("({0} {1}, cooldown {2})", skillCost(i), T(resName()), skillCooldown(i));
        }
    const bool skillFocus = focused(W_ACT + 1) || focused(W_ACT + 2);
    if (skillsLocked() && skillFocus) tip = F("Class skills unlock on turn {0}.", firstSkillTurn());
    if (itemMenu) tip = T("Using an item takes your turn. Esc: back");
    if (focused(W_ITEM + C_POTION)) tip = F("Potion: heal {0} HP.", potionHeal());
    if (focused(W_ITEM + C_ETHER)) tip = F("Ether: restore 30 {0}.", T(resName()));
    if (focused(W_ITEM + C_BOMB)) tip = F("Bomb: {0} fire to the target, {1} to other foes.", bombPower(true), bombPower(false));
    if (itemMenu && potionPick) tip = T("Who drinks the potion?");
    if (skillFocus && !skillsLocked() && !itemMenu) {
        const auto* term = drawGlossary(window, tip, {20.f, y0 + 83.f, 375.f, 28.f}, 12, mouse(), keyboardNav);
        if (term) {
            drawPanel(window, {18.f, y0 - 30.f, 378.f, 24.f});
            drawTextFit(window, glossaryExplanation(*term), 26.f, y0 - 27.f, 12, 362.f, UI_HELP_COLOR);
        }
    } else {
        drawWrappedFit(window, tip, 20.f, y0 + 83.f, UI_HELP_SIZE, 375.f, 38.f, UI_HELP_COLOR);
    }

    if (itemMenu && potionPick) {   // who drinks the potion
        for (int i = 0; i < 3; ++i) {
            const int t = i - 1;
            std::string name = i == 0 ? std::string(T("You")) : "", sub2;
            if (i == 0) sub2 = std::to_string(hero.hp) + "/" + std::to_string(hero.maxHp);
            else if (mercValid(t)) { name = MERC_LORE[mercs[t].cls].name; sub2 = std::to_string(mercs[t].hp) + "/" + std::to_string(mercStats(mercs[t]).maxHp); }
            else if (mercs[t].cls >= 0) { name = MERC_LORE[mercs[t].cls].name; sub2 = T("DOWN"); }
            drawButton(window, BATTLE_RECTS[i], name.empty() ? std::string("-") : std::to_string(i + 1) + " " + name,
                       canAct && focused(W_ITEM + i), canAct && potionTargetOk(t), sub2, 14);
        }
        drawButton(window, BATTLE_RECTS[3], std::string("4 ") + T("Back"), focused(W_ITEM_BACK), true, "", 14);
        return;
    }
    if (itemMenu) {
        const std::string sub[CONS_COUNT] = {"x" + std::to_string(hero.cons[C_POTION]), "x" + std::to_string(hero.cons[C_ETHER]),
                                             "x" + std::to_string(hero.cons[C_BOMB])};
        for (int i = 0; i < CONS_COUNT; ++i)
        {
            drawButton(window, BATTLE_RECTS[i], std::to_string(i + 1) + " " + T(CONS_NAMES[i]), canAct && focused(W_ITEM + i),
                       canAct && hero.cons[i] > 0, sub[i], 14);
            if (const ArtPic* ic = g_art.iconPic(ICON_POTION + i))
                drawIcon(window, *ic, {BATTLE_RECTS[i].left + 16.f, BATTLE_RECTS[i].top + BATTLE_RECTS[i].height / 2.f},
                         std::min(24.f, BATTLE_RECTS[i].height - 6.f), hero.cons[i] > 0 ? sf::Color::White : sf::Color(120, 120, 120, 150));
        }
        drawButton(window, BATTLE_RECTS[3], std::string("4 ") + T("Back"), focused(W_ITEM_BACK), true, "", 14);
        return;
    }
    bool boss = false;
    for (const Enemy& e : foes()) boss = boss || (e.alive && statsOf(e).boss);
    auto extraSkillCostMet = [&](int i) {
        if (hero.cls != ClassType::Necromancer) return true;
        if (i == 0 && classCombat.skeletonTurns > 0) return false;
        return classCombat.bones > 0 || (i == 1 && classCombat.skeletonTurns > 0);
    };
    auto skillSub = [&](int i) {
        if (skillsLocked()) return F("wait {0}", firstSkillTurn() - 1 - turnCount);
        if (hero.skillCd[i] > 0) return F("wait {0}", hero.skillCd[i]);
        if (!extraSkillCostMet(i)) return std::string(T(classCombat.skeletonTurns > 0 ? "Skeleton active" : "Need Bone"));
        return std::to_string(skillCost(i)) + " " + T(resName());
    };
    auto skillOk = [&](int i) { return !skillsLocked() && hero.skillCd[i] == 0 && hero.mp >= skillCost(i) && extraSkillCostMet(i); };
    int items = 0;
    for (int c : hero.cons) items += c;
    const std::string labels[BATTLE_BUTTONS] = {
        std::string("1 ") + T(info().basicName), std::string("2 ") + T(info().skills[0].name),
        std::string("3 ") + T(info().skills[1].name), std::string("4 ") + T("Defend"), std::string("5 ") + T("Items"),
        std::string("6 ") + T("Flee")};
    const std::string subs[BATTLE_BUTTONS] = {
        "", skillSub(0), skillSub(1), "+8 " + std::string(T(resName())), battleItemsLocked() ? std::string(T("Forbidden")) : "x" + std::to_string(items),
        boss ? std::string(T("no escape")) : std::to_string(fleeChance()) + "%"};
    const bool enabled[BATTLE_BUTTONS] = {true, skillOk(0), skillOk(1), true, items > 0 && !battleItemsLocked(), !boss};
    for (int i = 0; i < BATTLE_BUTTONS; ++i)
        drawButton(window, BATTLE_RECTS[i], labels[i], canAct && focused(W_ACT + i), enabled[i] && canAct, subs[i], 14);
}

void Game::drawHUD() {
    const float y0 = STAGE_H;
    const float hl = viewRect.left, hw = viewRect.width;
    const float hudBottom = std::max(WIN_H * 1.f, viewRect.top + viewRect.height);
    gradientRect(window, {hl, y0, hw, HUD_H * 1.f}, sf::Color(40, 30, 32), sf::Color(20, 15, 17));
    if (hudBottom > WIN_H) {
        sf::RectangleShape below({hw, hudBottom - WIN_H + 2.f});
        below.setPosition(hl, WIN_H - 1.f);
        below.setFillColor(sf::Color(20, 15, 17));
        window.draw(below);
    }
    sf::RectangleShape trim({hw, 3.f});
    trim.setPosition(hl, y0);
    trim.setFillColor(sf::Color(150, 115, 65));
    window.draw(trim);

    if (difficulty == ESCALATION_DIFFICULTY) {
        std::ostringstream mult;
        mult << escalationMultiplier(hero.kills);
        // on a dark plate so it stays readable over the torches and the wall
        const std::string line = F("{0} kills  +{1}%  {2}x next room", hero.kills, std::to_string(5LL * hero.kills), mult.str());
        const float x = std::max(20.f, hl + 20.f);
        const float w = std::min(345.f, textWidth(line, 13));
        sf::RectangleShape plate({w + 16.f, 20.f});
        plate.setPosition(x - 8.f, y0 - 23.f);
        plate.setFillColor(sf::Color(12, 9, 10, 170));
        window.draw(plate);
        drawTextFit(window, line, x, y0 - 21.f, 13, 345.f, sf::Color(255, 215, 120));
    }

    float altarStatusY = y0 - 21.f;
    auto altarStatus = [&](const std::string& text, sf::Color color) {
        drawTextRight(window, text, 785.f, altarStatusY, 13, color);
        altarStatusY -= 18.f;
    };
    if (hero.bloodOath) altarStatus(F("Blood Oath: -{0}% max HP", bloodOathPercent(hero.bloodOathRarity)), sf::Color(235, 169, 228));
    if (hero.altarTrial != AltarTrial::None) {
        for (int id = 0; id < ALTAR_BARGAINS; ++id) {
            if (bargainTrial(id) != hero.altarTrial) continue;
            altarStatus(F("{0} active", T(ALTAR_DEFS[id].name)), sf::Color(235, 169, 228));
            break;
        }
    }
    if (hero.altarReward.valid())
        altarStatus(T("Reward waiting: free a bag slot"), sf::Color(255, 205, 108));

    const bool battle = state == State::Battle || (state == State::Paused && pausedFrom == State::Battle) ||
                        ((state == State::Options) && optionsFrom == State::Paused && pausedFrom == State::Battle);
    if (battle && inBattle()) {
        drawHeroStats(y0 + 6.f);
        float ix = 20.f;
        const float iy = y0 + 64.f;
        if (hero.defending)       drawStatusIcon(ix, iy, T("GUARD"), 0, sf::Color(150, 200, 255));
        if (hero.barrier > 0)     drawStatusIcon(ix, iy, T("SHIELD"), hero.barrierTurns, sf::Color(255, 230, 140));
        if (hero.smokeTurns > 0)  drawStatusIcon(ix, iy, T("SMOKE"), hero.smokeTurns, sf::Color(180, 180, 195));
        if (hero.poisonTurns > 0) drawStatusIcon(ix, iy, T("POISON"), hero.poisonTurns, sf::Color(150, 255, 90));
        if (hero.burnTurns > 0)   drawStatusIcon(ix, iy, T("BURN"), hero.burnTurns, sf::Color(255, 150, 60));
        if (hero.weakTurns > 0)   drawStatusIcon(ix, iy, T("WEAK"), hero.weakTurns, sf::Color(200, 130, 255));
        if (hero.critCurseTurns > 0) drawStatusIcon(ix, iy, T("CRIT CURSED"), hero.critCurseTurns, sf::Color(235, 90, 120));
        if (hero.sunderTurns > 0) drawStatusIcon(ix, iy, T("ARMOR -50%"), hero.sunderTurns, sf::Color(255, 180, 90));
        if (hero.cls == ClassType::MartialArtist)
            drawStatusIcon(ix, iy, T(classCombat.crane ? "CRANE" : "TIGER"), 0, info().color);
        if (hero.cls == ClassType::Necromancer) {
            drawStatusIcon(ix, iy, F("BONES {0}", classCombat.bones), 0, info().color);
            if (classCombat.skeletonTurns > 0) drawStatusIcon(ix, iy, T("SKELETON"), classCombat.skeletonTurns, info().color);
        }
        if (hero.cls == ClassType::Runesmith) {
            drawStatusIcon(ix, iy, F("STRIKE {0}", classCombat.strikeRunes), 0, info().color);
            drawStatusIcon(ix, iy, F("GUARD {0}", classCombat.guardRunes), 0, info().color);
        }
        if (heroRaging())         drawStatusIcon(ix, iy, T("RAGE"), 0, sf::Color(255, 80, 60));
        drawLog(y0 + 6.f);
        drawBattleButtons(y0);
    } else {
        // Long area names (Spanish, French) shrink so they never run into the gold.
        const std::string goldText = F("{0} gold", hero.gold);
        const float areaW = 390.f - 20.f - textWidth(goldText, 14) - 12.f;
        drawTextFit(window, F("Depth {0}: {1}", depth, T(themeDef().name)), 20, y0 + 8.f, 17, areaW, sf::Color(230, 190, 90));
        drawTextRight(window, goldText, 390.f, y0 + 10.f, 14, sf::Color(255, 215, 80));
        drawHeroStats(y0 + 32.f);
        std::string line = F("Potions {0} (H)   Ethers {1}   Bombs {2}", hero.cons[C_POTION], hero.cons[C_ETHER], hero.cons[C_BOMB]);
        drawTextFit(window, line, 20, y0 + 94.f, 13, 370.f, sf::Color(220, 220, 220));
        const bool clear = roomClear();
        if (hero.statPoints > 0) {
            const float p = 0.6f + 0.4f * std::sin(time * 5.f);
            drawTextFit(window, F("{0} attribute points to spend - press C", hero.statPoints), 20, y0 + 113.f, 13, 370.f,
                        alpha(sf::Color(255, 215, 90), p));
        } else {
            drawTextFit(window, clear ? std::string(T("The door is open - go right to continue"))
                                      : F("Monsters left: {0}", aliveMobs()),
                        20, y0 + 113.f, 13, 370.f, clear ? sf::Color(140, 255, 160) : sf::Color(200, 190, 180));
        }
        drawTextFit(window, T("WASD/click: move  H: potion  C: character  Esc: pause"), 20, y0 + 136.f, 11, 370.f,
                    sf::Color(150, 145, 140));
        drawLog(y0 + 6.f);
    }
}

