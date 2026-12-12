// Shared visual effects, lighting and the exploration stage.
// Included in order by screens.hpp; not a standalone header.

// ---------- Drawing: shared ----------
// All particles of one kind go into a single vertex array and one draw call.
void Game::drawParticles(const std::vector<Particle>& ps, bool glowPass) {
    particleBatch.clear();
    haloBatch.clear();
    for (const Particle& p : ps) {
        if (p.glow != glowPass) continue;
        const float f = clamp01(p.life / p.maxLife);
        const float a = std::min(1.f, f * 2.f) * (std::min(1.f, (p.maxLife - p.life) * 4.f) * 0.5f + 0.5f);
        sf::Color c = p.col;
        c.a = u8(c.a * a);
        const float r = p.size * (0.4f + 0.6f * f);
        pushDot(particleBatch, p.pos, r, c);
        if (glowPass) pushDot(haloBatch, p.pos, r * 3.f, alpha(c, a * 0.45f));
    }
    RS rs(glowPass ? sf::BlendAdd : sf::BlendAlpha);
    rs.texture = g_hardDot;
    window.draw(particleBatch, rs);
    if (glowPass) {
        rs.texture = g_softDot;
        window.draw(haloBatch, rs);
    }
}

void Game::drawTexts() {
    for (const FloatText& f : texts) {
        if (f.delay > 0.f) continue;
        const float maxLife = f.big ? 1.3f : 1.1f;
        const float age = maxLife - f.life;
        const float a = clamp01(f.life * 2.5f);
        // pop: grows quickly, overshoots, settles
        const float pop = age < 0.12f ? 0.4f + age / 0.12f * (f.big ? 1.1f : 0.8f) : 1.f + std::max(0.f, 0.25f - (age - 0.12f)) * (f.big ? 1.2f : 0.6f);
        sf::Text t = makeText(f.text, f.size);
        const sf::FloatRect b = t.getLocalBounds();
        t.setOrigin(b.left + b.width / 2.f, b.top + b.height / 2.f);
        t.setPosition(f.pos + (f.big && age < 0.3f ? sf::Vector2f(randFloat(-2.f, 2.f), randFloat(-2.f, 2.f)) : sf::Vector2f()));
        t.setScale(pop / g_textScale, pop / g_textScale);
        t.setFillColor(alpha(f.col, a));
        t.setOutlineColor(sf::Color(0, 0, 0, u8(255 * a)));
        t.setOutlineThickness((f.big ? 3.f : 2.f) * g_textScale);
        window.draw(t);
    }
}

// Weapon slashes, claw marks, shock rings, light beams and other short effects.
void Game::drawFx() {
    for (const Fx& f : fxs) {
        if (f.delay > 0.f) continue;
        const float p = clamp01(f.t / f.dur);
        const float a = 1.f - p;
        RS rs(sf::BlendAdd);
        rs.transform.translate(f.pos).rotate(f.rot).scale(f.size, f.size);
        switch (f.kind) {
            case FxKind::Slash: case FxKind::Cross: {
                // a crescent that sweeps across, thick in the middle
                for (int pass = 0; pass < (f.kind == FxKind::Cross ? 2 : 1); ++pass) {
                    RS r2 = rs;
                    if (f.kind == FxKind::Cross) r2.transform.rotate(pass ? 45.f : -45.f);
                    const int N = 14;
                    const float sweep = std::min(1.f, p * 3.f);
                    sf::VertexArray va(sf::TriangleStrip);
                    for (int i = 0; i <= N; ++i) {
                        const float k = static_cast<float>(i) / N * sweep;
                        const float ang = (-60.f + 120.f * k) * PI / 180.f;
                        const float w = std::sin(k / std::max(0.01f, sweep) * PI) * 7.f * (1.f - p * 0.6f);
                        const sf::Vector2f dirv(std::cos(ang), std::sin(ang));
                        const sf::Color c = alpha(f.col, a * (0.3f + 0.7f * k / std::max(0.01f, sweep)));
                        va.append(sf::Vertex(dirv * (34.f - w), c));
                        va.append(sf::Vertex(dirv * (34.f + w), c));
                    }
                    window.draw(va, r2);
                }
                break;
            }
            case FxKind::Thrust: {
                const float tip = -24.f + 36.f * std::min(1.f, p * 3.f);
                const sf::Vertex streak[] = {
                    {{tip - 34.f, 0.f}, alpha(f.col, 0.f)},
                    {{tip - 8.f, -3.f}, alpha(f.col, a)},
                    {{tip, 0.f}, alpha(sf::Color::White, a)},
                    {{tip - 8.f, 3.f}, alpha(f.col, a)},
                };
                window.draw(streak, std::size(streak), sf::TriangleFan, rs);
                break;
            }
            case FxKind::Claw:
                for (int k = -1; k <= 1; ++k) {
                    const float len = 30.f * std::min(1.f, p * 4.f);
                    window.draw(seg({k * 9.f - 10.f, -15.f}, {k * 9.f - 10.f + len * 0.6f, -15.f + len}, 3.f * a + 1.f, alpha(f.col, a)), rs);
                }
                break;
            case FxKind::Bite: {
                const float close = std::min(1.f, p * 3.f);
                for (int s = -1; s <= 1; s += 2)
                    for (int k = 0; k < 4; ++k) {
                        const float x = -15.f + k * 10.f;
                        const float y = s * (22.f - close * 16.f);
                        window.draw(poly({{x - 4.f, y}, {x + 4.f, y}, {x, y - s * 9.f}}, alpha(f.col, a)), rs);
                    }
                break;
            }
            case FxKind::Ring: {
                const float r = 10.f + p * 60.f;
                sf::CircleShape c(r, 40);
                c.setOrigin(r, r);
                c.setScale(1.f, 0.45f);
                c.setFillColor(NONE);
                c.setOutlineThickness(4.f * a + 1.f);
                c.setOutlineColor(alpha(f.col, a));
                window.draw(c, rs);
                break;
            }
            case FxKind::Impact:
                for (int k = 0; k < 8; ++k) {
                    const float ang = k * PI / 4.f + 0.2f;
                    const float r0 = 8.f + p * 20.f, r1 = r0 + 18.f * a;
                    window.draw(seg({std::cos(ang) * r0, std::sin(ang) * r0}, {std::cos(ang) * r1, std::sin(ang) * r1}, 3.f, alpha(f.col, a)), rs);
                }
                window.draw(circ(14.f * a + 2.f, alpha(sf::Color::White, a * 0.8f), {0.f, 0.f}), rs);
                break;
            case FxKind::Beam: {
                const float w = 26.f * std::sin(p * PI);
                gradientRect(window, {f.pos.x - w / 2.f * f.size, 0.f, w * f.size, f.pos.y}, alpha(f.col, 0.f), alpha(f.col, 0.75f * a));
                window.draw(circ(30.f * f.size, alpha(f.col, 0.4f * a), f.pos, NONE, 0.f, {1.f, 0.35f}), sf::BlendAdd);
                if (randInt(0, 2) == 0)
                    particles.push_back(Particle{f.pos + sf::Vector2f(randFloat(-15.f, 15.f) * f.size, randFloat(-60.f, 0.f)),
                                                 {0.f, -80.f}, 0.6f, 0.6f, 2.5f, 0.f, 1.f, f.col, true});
                break;
            }
            case FxKind::Shards:
                for (int k = -3; k <= 3; ++k) {
                    const float h = (26.f - std::abs(k) * 5.f) * std::min(1.f, p * 4.f);
                    window.draw(poly({{k * 9.f - 5.f, 0.f}, {k * 9.f + 5.f, 0.f}, {k * 9.f + 1.f, -h}}, alpha(f.col, a)), rs);
                }
                break;
            case FxKind::Rune: {
                RS r2 = rs;
                r2.transform.scale(1.f, 0.35f).rotate(time * 120.f);
                const float r = 40.f * std::min(1.f, p * 3.f);
                sf::CircleShape c(r, 6);
                c.setOrigin(r, r);
                c.setFillColor(NONE);
                c.setOutlineThickness(2.f);
                c.setOutlineColor(alpha(f.col, a));
                window.draw(c, r2);
                r2.transform.rotate(30.f);
                window.draw(c, r2);
                window.draw(circ(r * 1.15f, NONE, {0.f, 0.f}, alpha(f.col, a * 0.7f), 1.5f), r2);
                break;
            }
            case FxKind::Picture: {   // a painted attack effect: pops in, then fades
                const ArtPic* pic = g_art.posePic(f.pic, MP_FX);
                if (!pic) break;
                const sf::Vector2u ts = pic->tex.getSize();
                const float k = 1.f / static_cast<float>(std::max(ts.x, ts.y)) * (0.85f + 0.15f * std::min(1.f, p * 5.f));
                sf::Sprite sp(pic->tex);
                sp.setOrigin(pic->anchor);
                sp.setScale(f.mirror ? -k : k, k);
                sp.setColor(sf::Color(255, 255, 255, u8(255 * std::min(1.f, a * 1.6f) * g_alpha)));
                RS r2 = rs;
                r2.blendMode = sf::BlendAlpha;
                window.draw(sp, r2);
                break;
            }
            case FxKind::PetCall: {
                const ArtPic* pic = g_art.lazyPic("fx_tamer_pet_call");
                if (!pic) break;
                sf::Sprite sprite(pic->tex);
                sprite.setOrigin(pic->anchor);
                const sf::Vector2u size = pic->tex.getSize();
                const float scale = f.size / static_cast<float>(std::max(size.x, size.y)) * (0.8f + 0.2f * p);
                sprite.setScale(scale, scale);
                sprite.setColor(sf::Color(255, 255, 255, u8(255 * a * g_alpha)));
                RS spriteRs(sf::BlendAlpha);
                spriteRs.transform.translate(f.pos);
                window.draw(sprite, spriteRs);
                break;
            }
            case FxKind::Bubble: {
                const float r = 70.f * (0.8f + 0.2f * std::min(1.f, p * 4.f));
                window.draw(circ(r, alpha(f.col, 0.18f * a), {0.f, 0.f}, alpha(f.col, 0.8f * a), 2.f, {0.75f, 1.f}), rs);
                if (const ArtPic* pic = g_art.fxPic(FXA_SHIELD)) {
                    sf::Sprite sp(pic->tex);
                    sp.setOrigin(pic->anchor);
                    sp.setScale(pic->upp * r * 1.6f, pic->upp * r * 2.1f);
                    sp.setColor(sf::Color(255, 255, 255, u8(150 * a)));
                    RS r2 = rs;
                    r2.blendMode = sf::BlendAdd;
                    window.draw(sp, r2);
                }
                break;
            }
        }
    }
}

// Painted projectiles. They point along their flight direction (the arc's tangent).
bool Game::drawProjectileArt(const Projectile& p, sf::Vector2f pos, sf::Vector2f d) {
    int pic = -1;
    float size = 34.f, spin = 0.f;
    switch (p.kind) {
        case ProjKind::Arrow:    pic = FXA_ARROW; size = 38.f; break;
        case ProjKind::Venom:    pic = FXA_VENOM; size = 42.f; break;
        case ProjKind::Fireball: pic = FXA_FIREBALL; size = 46.f; break;
        case ProjKind::Frost:    pic = FXA_ICE; size = 40.f; break;
        case ProjKind::Arcane:
        case ProjKind::DarkOrb:  pic = FXA_ORB; size = 32.f; spin = time * 360.f; break;
        case ProjKind::Dagger:   pic = FXA_DAGGER; size = 30.f; spin = time * 1500.f; break;
        default: break;
    }
    const ArtPic* a = pic >= 0 ? g_art.fxPic(pic) : nullptr;
    if (p.kind == ProjKind::Bomb) a = g_art.iconPic(ICON_BOMB), size = 24.f, spin = time * 400.f;
    if (!a) return false;
    // direction including the arc
    const float f = p.t / p.dur, arc = p.kind == ProjKind::Bomb ? 90.f : 30.f;
    const sf::Vector2f vel = (p.to - p.from) / p.dur + sf::Vector2f(0.f, -std::cos(f * PI) * PI * arc / p.dur);
    const float ang = spin != 0.f ? spin : std::atan2(vel.y, vel.x) * 180.f / PI;
    (void)d;
    const sf::Color glow = p.kind == ProjKind::Bomb ? NONE : alpha(projColor(p.kind), 0.3f);
    if (glow.a) window.draw(circ(size * 0.45f, glow, pos), sf::BlendAdd);
    drawIcon(window, *a, pos, size, sf::Color::White, ang);
    if (p.kind == ProjKind::Fireball || p.kind == ProjKind::Bomb || randInt(0, 2) == 0)
        particles.push_back(Particle{pos, {randFloat(-25, 25), randFloat(-25, 25)}, 0.3f, 0.3f, p.kind == ProjKind::Fireball ? 4.f : 2.5f,
                                     p.kind == ProjKind::Fireball ? -50.f : 0.f, 0.9f,
                                     p.kind == ProjKind::Bomb ? sf::Color(255, 200, 80) : projColor(p.kind), true});
    return true;
}

void Game::drawProjectiles() {
    for (const Projectile& p : projectiles) {
        if (p.delay > 0.f) continue;
        const float f = p.t / p.dur;
        const float arc = p.kind == ProjKind::Bomb ? 90.f : 30.f;
        const sf::Vector2f pos = p.from + (p.to - p.from) * f + sf::Vector2f(0.f, -std::sin(f * PI) * arc);
        const sf::Vector2f d = normalized(p.to - p.from);
        if (drawProjectileArt(p, pos, d)) continue;
        switch (p.kind) {
            case ProjKind::Venom:
                window.draw(circ(10.f, sf::Color(120, 255, 80, 70), pos), sf::BlendAdd);
                [[fallthrough]];
            case ProjKind::Arrow:
                window.draw(seg(pos - d * 26.f, pos, 3.f, sf::Color(210, 190, 150)));
                window.draw(poly({pos + d * 8.f, pos + sf::Vector2f(-d.y, d.x) * 4.f, pos - sf::Vector2f(-d.y, d.x) * 4.f},
                                 sf::Color(220, 220, 230)));
                break;
            case ProjKind::Dagger: {
                RS rs;
                rs.transform.translate(pos).rotate(time * 1500.f);
                window.draw(rect({18.f, 4.f}, sf::Color(220, 225, 235), {0.f, 0.f}, 0.f, sf::Color(90, 90, 100), 1.f), rs);
                break;
            }
            case ProjKind::Bomb:
                window.draw(circ(9.f, sf::Color(40, 40, 50), pos, sf::Color(20, 20, 25), 1.5f));
                window.draw(circ(4.f, sf::Color(255, 200, 80), pos + sf::Vector2f(5.f, -9.f)), sf::BlendAdd);
                particles.push_back(Particle{pos + sf::Vector2f(5.f, -9.f), {randFloat(-30, 30), randFloat(-40, 0)}, 0.3f, 0.3f, 2.f, 0.f, 0.9f,
                                             sf::Color(255, 200, 80), true});
                break;
            case ProjKind::Fireball:
                window.draw(circ(18.f, sf::Color(255, 120, 30, 90), pos), sf::BlendAdd);
                window.draw(circ(10.f, sf::Color(255, 180, 60), pos), sf::BlendAdd);
                window.draw(circ(5.f, sf::Color(255, 250, 200), pos), sf::BlendAdd);
                particles.push_back(Particle{pos, {randFloat(-30, 30), randFloat(-30, 30)}, 0.3f, 0.3f, 4.f, -50.f, 0.9f,
                                             sf::Color(255, 140, 40), true});
                break;
            case ProjKind::Frost:
                window.draw(circ(16.f, sf::Color(120, 200, 255, 80), pos), sf::BlendAdd);
                window.draw(poly({pos + d * 16.f, pos + sf::Vector2f(-d.y, d.x) * 5.f - d * 8.f,
                                  pos - sf::Vector2f(-d.y, d.x) * 5.f - d * 8.f}, sf::Color(210, 245, 255)));
                particles.push_back(Particle{pos, {randFloat(-20, 20), randFloat(-20, 20)}, 0.4f, 0.4f, 3.f, 0.f, 0.9f,
                                             sf::Color(170, 230, 255), true});
                break;
            default: {
                const sf::Color c = projColor(p.kind);
                window.draw(circ(20.f, alpha(c, 0.35f), pos), sf::BlendAdd);
                window.draw(circ(9.f, c, pos), sf::BlendAdd);
                window.draw(circ(4.f, sf::Color(255, 230, 255), pos), sf::BlendAdd);
                particles.push_back(Particle{pos, {randFloat(-30, 30), randFloat(-30, 30)}, 0.35f, 0.35f, 4.f, 0.f, 0.9f, c, true});
                break;
            }
        }
    }
}

void Game::drawShadow(sf::Vector2f c, float rx, float ry, float a) {
    window.draw(circ(rx, sf::Color(0, 0, 0, u8(255 * a)), c, NONE, 0.f, {1.f, ry / rx}));
}

float Game::torchFlicker(int i) const {
    return 0.85f + 0.1f * std::sin(time * 13.f + i * 1.7f) + 0.05f * std::sin(time * 23.f + i * 3.1f);
}

void Game::drawFlame(sf::Vector2f p, float f, float scale) {
    const sf::Vector2f c = p + sf::Vector2f(0.f, -4.f * scale);
    window.draw(circ(9.f * scale * f, sf::Color(255, 140, 40, 50), c), sf::BlendAdd);
    window.draw(circ(4.5f * scale, sf::Color(255, 120, 30), c, NONE, 0.f, {f, 1.5f * f}), sf::BlendAdd);
    window.draw(circ(2.5f * scale, sf::Color(255, 230, 120), c + sf::Vector2f(0, 1.5f * scale), NONE, 0.f, {f, 1.4f * f}), sf::BlendAdd);
}

// Builds the light map: ambient room colour plus additive light sources.
void Game::renderLights(bool battle) {
    const ThemeDef& r = themeDef();
    if (!lightingOk) {
        gradientRect(window, {0.f, 0.f, WIN_W * 1.f, STAGE_H}, sf::Color(0, 0, 0, 60), sf::Color(0, 0, 0, 90));
        return;
    }
    const int tick = static_cast<int>(time * 30.f);
    if (tick != lightTick || battle != lightWasBattle) {
        lightTick = tick;
        lightWasBattle = battle;
        rebuildLightMap(battle);
    }
    sf::Sprite s(lightTex.getTexture());
    s.setScale(static_cast<float>(LIGHT_SCALE), static_cast<float>(LIGHT_SCALE));
    window.draw(s, sf::BlendMultiply);
}

void Game::rebuildLightMap(bool battle) {
    const ThemeDef& r = themeDef();
    lightTex.clear(battle ? shade(r.ambient, -25) : r.ambient);
    for (int i = 0; i < static_cast<int>(torches.size()); ++i) {
        const float f = torchFlicker(i);
        addLight(lightTex, torches[i], 150.f * f, lerpColor(sf::Color::Black, r.torch, 0.8f * f));
    }
    for (const Light& l : staticLights) {
        const float f = 0.85f + 0.15f * std::sin(time * 2.f + l.pos.x);
        addLight(lightTex, l.pos, l.radius * f, l.col);
    }
    if (battle) {
        if (kingInParty() && partyScene) {
            for (int i = 0; i < king.party; ++i)
                if (!king.trails[i].result)
                    addLight(lightTex, i == partyActor ? heroStagePos() : partyPosition(i), 135.f, sf::Color(165, 155, 145));
        } else addLight(lightTex, heroStagePos(), 210.f, sf::Color(200, 190, 170));
        for (int i = 0; i < foeCount(); ++i)
            if (foes()[i].death < 1.f) addLight(lightTex, foePos(i), foeCount() > 1 ? 160.f : 230.f, sf::Color(200, 180, 170));
        for (const Projectile& p : projectiles) {
            if (p.delay > 0.f || p.kind == ProjKind::Arrow || p.kind == ProjKind::Dagger) continue;
            const sf::Vector2f pos = p.from + (p.to - p.from) * (p.t / p.dur);
            addLight(lightTex, pos, 120.f, projColor(p.kind) * sf::Color(200, 200, 200));
        }
    } else {
        addLight(lightTex, hero.pos, 170.f, sf::Color(150, 140, 120));
        if (roomClear())
            addLight(lightTex, {(MAP_W - 0.5f) * TILE, DOOR_Y * TILE + TILE / 2.f}, 120.f, sf::Color(60, 200, 90));
        for (const Prop& p : props) {
            if (p.kind == PROP_FIRE) addLight(lightTex, p.pos, 220.f * torchFlicker(9), sf::Color(220, 130, 50));
            else if (p.kind == PROP_ALTAR && !p.used) addLight(lightTex, p.pos, 120.f, sf::Color(132, 62, 175));
            else if (p.kind == PROP_MERCHANT) addLight(lightTex, p.pos + sf::Vector2f(13.f, 10.f), 110.f, sf::Color(170, 130, 60));
            else addLight(lightTex, p.pos, 70.f, sf::Color(120, 100, 40));
        }
        for (const Mob& m : mobs) {
            if (!m.alive()) continue;
            const Enemy& e = m.leader();
            if (e.cursed) addLight(lightTex, m.pos, 80.f, sf::Color(120, 50, 170));
            else if (e.elite >= 0) addLight(lightTex, m.pos, 70.f, sf::Color(130, 100, 30));
            switch (e.kind) {
                case EnemyKind::Queen:  addLight(lightTex, m.pos, 130.f, sf::Color(120, 40, 160)); break;
                case EnemyKind::Dragon: addLight(lightTex, m.pos, 140.f, sf::Color(140, 60, 20)); break;
                case EnemyKind::Demon:  addLight(lightTex, m.pos, 60.f, sf::Color(100, 30, 10)); break;
                case EnemyKind::Wraith: addLight(lightTex, m.pos, 60.f, sf::Color(40, 70, 110)); break;
                case EnemyKind::Shaman: addLight(lightTex, m.pos, 50.f, sf::Color(30, 90, 40)); break;
                default: break;
            }
        }
    }
    for (const Particle& p : particles)
        if (p.glow && p.size > 3.f) addLight(lightTex, p.pos, 30.f, alpha(p.col, 1.f) * sf::Color(120, 120, 120));
    flushLights(lightTex);
    lightTex.display();
}

sf::View Game::shakenView() const {
    sf::View v = gameView;
    if (shake > 0.f) v.move(randFloat(-shake, shake) * 0.6f, randFloat(-shake, shake) * 0.6f);
    if (zoom > 0.f) {   // a short punch-in towards the stage
        const float z = 1.f - 0.07f * std::sin(clamp01(zoom) * PI * 0.5f);
        v.zoom(z);
        v.move(0.f, -40.f * (1.f - z) * 10.f);
    }
    return v;
}

// Fills the parts of the screen outside the 800-wide room with more wall, fading to dark.
void Game::drawWallMargins(float brightness) {
    const sf::FloatRect v = viewRect;
    const sf::Color tintCol(u8(255 * brightness), u8(255 * brightness), u8(255 * brightness));
    auto wallArea = [&](sf::FloatRect a) {
        if (a.width <= 0.f || a.height <= 0.f) return;
        sf::RectangleShape r({a.width, a.height});
        r.setPosition(a.left, a.top);
        r.setTexture(&wallTex.getTexture());
        r.setTextureRect(sf::IntRect(static_cast<int>(std::floor(a.left * BG_SCALE)), static_cast<int>(std::floor(a.top * BG_SCALE)),
                                     static_cast<int>(a.width * BG_SCALE), static_cast<int>(a.height * BG_SCALE)));
        r.setFillColor(tintCol);
        window.draw(r);
    };
    const float pad = 60.f;   // overdraw so screen shake and zoom never show a gap
    const float left = v.left - pad, right = v.left + v.width + pad, top = v.top - pad;
    wallArea({left, top, -left, STAGE_H - top});
    wallArea({WIN_W * 1.f, top, right - WIN_W, STAGE_H - top});
    wallArea({0.f, top, WIN_W * 1.f, -top});
    if (v.left < 0.f) {
        hGradientRect(window, {left, top, -left, STAGE_H - top}, sf::Color(0, 0, 0, 200), sf::Color(0, 0, 0, 60));
        hGradientRect(window, {WIN_W * 1.f, top, right - WIN_W, STAGE_H - top}, sf::Color(0, 0, 0, 60), sf::Color(0, 0, 0, 200));
    }
    if (v.top < 0.f)
        gradientRect(window, {left, top, right - left, -top}, sf::Color(0, 0, 0, 200), sf::Color(0, 0, 0, 60));
}

// ---------- Drawing: exploration ----------
void Game::drawDoor() {
    const float x = (MAP_W - 1) * TILE, y = DOOR_Y * TILE;
    if (roomClear()) {
        window.draw(rect({TILE * 1.f, TILE * 1.f}, sf::Color(10, 12, 10), {x + TILE / 2.f, y + TILE / 2.f}));
        for (int k = 0; k < 3; ++k) {
            const float ph = std::fmod(time * 1.5f + k / 3.f, 1.f);
            const sf::Color c(90, 255, 130, u8(255 * (1.f - ph)));
            const float cx = x + 8.f + ph * 22.f;
            window.draw(seg({cx, y + 12.f}, {cx + 7.f, y + 20.f}, 3.f, c));
            window.draw(seg({cx + 7.f, y + 20.f}, {cx, y + 28.f}, 3.f, c));
        }
    } else {
        const sf::Color wood(110, 70, 40), dark(55, 35, 20), iron(70, 70, 80);
        window.draw(rect({TILE - 6.f, TILE * 1.f}, wood, {x + TILE / 2.f, y + TILE / 2.f}, 0.f, dark, 2.f));
        for (float px : {x + 12.f, x + 20.f, x + 28.f})
            window.draw(rect({1.f, TILE - 4.f}, dark, {px, y + TILE / 2.f}));
        for (float py : {y + 9.f, y + 31.f})
            window.draw(rect({TILE - 6.f, 4.f}, iron, {x + TILE / 2.f, py}, 0.f, sf::Color(30, 30, 35), 1.f));
        window.draw(circ(2.5f, sf::Color(200, 170, 60), {x + 9.f, y + TILE / 2.f}, sf::Color(90, 70, 20), 1.f));
    }
}

// Monsters, props and the hero, sorted so lower things overlap higher ones.
void Game::drawWorld() {
    struct Item3 { float y; int kind; int idx; };
    std::vector<Item3> order;
    for (int i = 0; i < static_cast<int>(mobs.size()); ++i) if (mobs[i].alive()) order.push_back({mobs[i].pos.y, 0, i});
    for (int i = 0; i < static_cast<int>(props.size()); ++i) order.push_back({props[i].pos.y, 1, i});
    order.push_back({hero.pos.y, 2, 0});
    std::sort(order.begin(), order.end(), [](const Item3& a, const Item3& b) { return a.y < b.y; });

    for (const Item3& o : order) {
        if (o.kind == 0) {
            const Mob& m = mobs[o.idx];
            const Enemy& lead = m.leader();
            const EnemyStats& st = statsOf(lead);
            const float scale = lead.kind == EnemyKind::Dragon ? 1.35f : st.boss ? 1.25f : 1.f;
            // the rest of the squad follows behind the leader, a bit smaller
            int shown = 0;
            for (const Enemy& f : m.squad) {
                if (!f.alive || &f == &lead) continue;
                const sf::Vector2f off(-m.facing * (14.f + shown * 6.f), shown ? 9.f : -9.f);
                RS rs;
                rs.transform.translate(m.pos + off).scale(m.facing * 0.72f, 0.72f);
                drawShadow(m.pos + off + sf::Vector2f(0, 11.f), 9.f, 3.f);
                drawEnemySprite(window, rs, f.kind, time + m.animOffset + 1.3f * (shown + 1), false,
                                m.walkPhase + 1.1f * (shown + 1), m.walkWeight, sf::Color::White, MP_NONE, f.awakened);
                ++shown;
            }
            drawShadow(m.pos + sf::Vector2f(0, 15.f * scale), 13.f * scale, 4.5f * scale);
            if (lead.elite >= 0) {
                const float p = 0.5f + 0.5f * std::sin(time * 5.f);
                const sf::Color glow = lead.cursed ? sf::Color(180, 80, 255) : sf::Color(255, 200, 60);
                window.draw(circ(20.f * scale + p * 3.f, alpha(glow, (40 + 40 * p) / 255.f), m.pos), sf::BlendAdd);
            }
            RS rs;
            rs.transform.translate(m.pos).scale(m.facing * scale, scale);
            drawEnemySprite(window, rs, lead.kind, time + m.animOffset, false, m.walkPhase, m.walkWeight, sf::Color::White, MP_NONE, lead.awakened);
            if (lead.hp < lead.maxHp)
                drawBar(window, m.pos.x - 16.f, m.pos.y - 28.f * scale, 32.f, 4.f,
                        static_cast<float>(lead.hp), static_cast<float>(lead.maxHp), sf::Color(220, 70, 60));
            if (m.aggro) drawText(window, "!", m.pos.x, m.pos.y - 48.f, 18, sf::Color(255, 220, 80), true);
            if (shown > 0) drawText(window, "x" + std::to_string(shown + 1), m.pos.x + 14.f, m.pos.y - 34.f * scale, 11, sf::Color(255, 210, 170));
        } else if (o.kind == 1) {
            const Prop& p = props[o.idx];
            RS rs;
            rs.transform.translate(p.pos);
            switch (p.kind) {
                case PROP_MERCHANT:
                    drawShadow(p.pos + sf::Vector2f(0, 16), 14.f, 4.f);
                    rs.transform.scale(-1.1f, 1.1f);
                    drawMerchant(window, rs, time);
                    break;
                case PROP_FIRE:
                    if (!drawCampfire(window, rs, time) && randInt(0, 3) == 0)
                        particles.push_back(Particle{p.pos + sf::Vector2f(randFloat(-6, 6), -8.f), {randFloat(-8, 8), randFloat(-60, -30)},
                                                     1.f, 1.f, 1.5f, 0.f, 1.f, sf::Color(255, 170, 60), true});
                    break;
                case PROP_MYSTERY:
                    drawCursedAltar(window, rs, time, p.used);
                    if (!p.used) drawText(window, "?", p.pos.x, p.pos.y - 38.f, 25, sf::Color(209, 165, 255), true);
                    break;
                case PROP_ALTAR:
                    drawCursedAltar(window, rs, time, p.used, altarArtForTheme(theme));
                    break;
                case PROP_CHEST:
                    rs.transform.scale(1.1f, 1.1f);
                    drawChest(window, rs, time, treasureOpened);
                    break;
            }
            if (!(p.used && p.kind != PROP_MERCHANT) && length(hero.pos - p.pos) < 90.f) {
                const char* label = p.kind == PROP_MERCHANT ? T("Shop") : p.kind == PROP_FIRE ? T("Rest")
                                                                    : p.kind == PROP_ALTAR ? T("Bargain") : T("Open");
                drawText(window, label, p.pos.x, p.pos.y - 46.f + std::sin(time * 4.f) * 2.f, 13, sf::Color(255, 225, 140), true);
            }
        } else {
            drawShadow(hero.pos + sf::Vector2f(0, 16), 12.f, 4.f);
            if (hasTarget) {
                const float p = 0.5f + 0.5f * std::sin(time * 8.f);
                window.draw(circ(6.f + p * 2.f, NONE, target, sf::Color(255, 230, 90, 180), 1.5f, {1.f, 0.5f}));
            }
            if (!(hero.safeTimer > 0.f && std::fmod(time, 0.2f) < 0.1f)) {
                RS rs;
                rs.transform.translate(hero.pos).scale(hero.facing, 1.f);
                drawHeroSprite(window, rs, hero.cls, hero.walk, hero.moving, time, heroRaging());
            }
        }
    }
}

void Game::drawExploration() {
    window.setView(shakenView());
    drawWallMargins(0.75f);
    sf::Sprite bgSprite(bgTex.getTexture());
    bgSprite.setScale(1.f / BG_SCALE, 1.f / BG_SCALE);
    window.draw(bgSprite);
    drawDoor();
    drawParticles(particles, false);
    drawParticles(ambient, false);
    drawWorld();
    renderLights(false);
    for (int i = 0; i < static_cast<int>(torches.size()); ++i) drawFlame(torches[i], torchFlicker(i));
    drawParticles(ambient, true);
    drawParticles(particles, true);
    drawTexts();
    window.setView(gameView);
}

