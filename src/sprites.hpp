// sprites.hpp - every character is drawn from simple shapes, around the origin,
// roughly 40 units tall and facing right. The caller positions, scales and flips
// it through the render states' transform.
#pragma once
#include "art.hpp"
#include "motion.hpp"

void drawSlime(sf::RenderTarget& t, RS rs, float time) {
    const float sq = std::sin(time * 4.f) * 0.08f;
    rs.transform.translate(0.f, 12.f).scale(1.f + sq, 1.f - sq).translate(0.f, -12.f);
    const sf::Color body(90, 200, 80), dark(30, 100, 40);
    t.draw(circ(14.f, body, {0.f, 2.f}, dark, 1.5f, {1.2f, 0.85f}), rs);
    t.draw(circ(9.f, sf::Color(125, 225, 105), {-1.f, 0.f}, NONE, 0.f, {1.2f, 0.7f}), rs);
    t.draw(circ(2.2f, sf::Color(60, 160, 60), {7.f, 6.f}), rs);
    t.draw(circ(1.5f, sf::Color(60, 160, 60), {-6.f, 7.f}), rs);
    t.draw(circ(3.f, sf::Color(255, 255, 255, 190), {-9.f, -4.f}), rs);
    t.draw(circ(1.4f, sf::Color(255, 255, 255, 190), {-5.f, -8.f}), rs);
    for (float x : {-5.f, 5.f}) {
        t.draw(circ(3.4f, sf::Color::White, {x, -2.f}, dark, 0.8f), rs);
        t.draw(circ(1.8f, sf::Color(15, 15, 15), {x + 0.8f, -1.5f}), rs);
    }
    t.draw(circ(2.2f, dark, {0.f, 5.f}, NONE, 0.f, {1.6f, 0.6f}), rs);
}

void drawSkeleton(sf::RenderTarget& t, RS rs, float time) {
    rs.transform.translate(0.f, std::sin(time * 3.f));
    const sf::Color bone(225, 220, 200), dark(110, 105, 90), line(60, 55, 50);
    t.draw(rect({3.5f, 11.f}, bone, {-3.5f, 15.f}, 0.f, line, 1.f), rs);
    t.draw(rect({3.5f, 11.f}, bone, {3.5f, 15.f}, 0.f, line, 1.f), rs);
    t.draw(rect({11.f, 3.5f}, bone, {0.f, 9.5f}, 0.f, line, 1.f), rs);
    t.draw(rect({3.f, 10.f}, bone, {0.f, 4.f}), rs);
    for (float y : {0.f, 3.5f, 7.f}) t.draw(rect({13.f, 2.f}, bone, {0.f, y}, 0.f, line, 0.8f), rs);
    t.draw(rect({3.f, 12.f}, bone, {-9.f, 4.f}, 12.f, line, 1.f), rs);
    // rusty sword
    t.draw(rect({2.5f, 19.f}, sf::Color(165, 150, 140), {15.f, -6.f}, 20.f, sf::Color(70, 60, 55), 0.8f), rs);
    t.draw(rect({8.f, 2.f}, sf::Color(120, 90, 40), {12.f, 3.f}, 20.f), rs);
    t.draw(rect({3.f, 12.f}, bone, {9.f, 4.f}, -25.f, line, 1.f), rs);
    // skull
    t.draw(circ(9.f, bone, {0.f, -9.f}, line, 1.2f), rs);
    t.draw(rect({9.f, 4.f}, bone, {0.f, -1.5f}, 0.f, line, 1.f), rs);
    for (float x : {-2.f, 0.f, 2.f}) t.draw(rect({0.8f, 3.f}, dark, {x, -1.5f}), rs);
    const float glow = 0.6f + 0.4f * std::sin(time * 5.f);
    for (float x : {-3.5f, 3.5f}) {
        t.draw(circ(2.8f, sf::Color(20, 15, 15), {x, -10.f}), rs);
        t.draw(circ(1.1f, sf::Color(255, 60, 50, u8(255 * glow)), {x, -10.f}), rs);
    }
    t.draw(poly({{0.f, -7.f}, {-1.3f, -4.8f}, {1.3f, -4.8f}}, dark), rs);
}

void drawLizard(sf::RenderTarget& t, RS rs, float time) {
    rs.transform.translate(0.f, std::sin(time * 3.5f));
    const sf::Color skin(80, 150, 60), dark(35, 80, 30), belly(160, 205, 115), spike(45, 100, 40);
    const float sway = std::sin(time * 5.f) * 3.f;
    t.draw(poly({{-12.f, -1.f}, {-29.f, 7.f + sway}, {-12.f, 6.f}}, skin, dark, 1.f), rs);
    t.draw(rect({4.f, 8.f}, skin, {-7.f, 11.f}, 0.f, dark, 1.f), rs);
    t.draw(rect({4.f, 8.f}, skin, {7.f, 11.f}, 0.f, dark, 1.f), rs);
    for (float x : {-9.f, -4.f, 1.f, 6.f})
        t.draw(poly({{x - 3.f, -8.f}, {x, -15.f}, {x + 3.f, -8.f}}, spike, dark, 0.8f), rs);
    t.draw(circ(13.f, skin, {0.f, 0.f}, dark, 1.5f, {1.3f, 0.85f}), rs);
    t.draw(circ(7.f, belly, {1.f, 4.f}, NONE, 0.f, {1.5f, 0.55f}), rs);
    for (sf::Vector2f p : {sf::Vector2f(-7.f, -2.f), {-2.f, -5.f}, {4.f, -2.f}, {-11.f, 2.f}})
        t.draw(circ(1.3f, dark, p), rs);
    t.draw(circ(7.5f, skin, {14.f, -6.f}, dark, 1.5f), rs);
    t.draw(circ(5.f, skin, {20.f, -4.f}, dark, 1.2f, {1.3f, 0.8f}), rs);
    t.draw(circ(0.9f, dark, {24.f, -5.f}), rs);
    t.draw(circ(2.7f, sf::Color(255, 220, 60), {15.f, -9.f}, dark, 0.8f), rs);
    t.draw(rect({1.f, 4.f}, sf::Color::Black, {15.f, -9.f}), rs);
    if (std::fmod(time, 2.2f) < 0.3f) {
        t.draw(rect({7.f, 1.3f}, sf::Color(220, 60, 80), {28.f, -3.f}), rs);
        t.draw(seg({31.f, -3.f}, {33.f, -5.f}, 1.f, sf::Color(220, 60, 80)), rs);
        t.draw(seg({31.f, -3.f}, {33.f, -1.f}, 1.f, sf::Color(220, 60, 80)), rs);
    }
}

void drawOgre(sf::RenderTarget& t, RS rs, float time) {
    rs.transform.translate(0.f, std::sin(time * 2.f) * 1.2f);
    const sf::Color skin(125, 85, 55), dark(65, 40, 25), light(160, 118, 82), wood(115, 78, 42);
    t.draw(circ(4.5f, skin, {-18.f, -8.f}, dark, 1.2f), rs);
    t.draw(circ(4.5f, skin, {18.f, -8.f}, dark, 1.2f), rs);
    t.draw(rect({7.f, 9.f}, dark, {-8.f, 18.f}), rs);
    t.draw(rect({7.f, 9.f}, dark, {8.f, 18.f}), rs);
    t.draw(circ(19.f, skin, {0.f, 0.f}, dark, 2.f), rs);
    t.draw(circ(10.f, light, {0.f, 7.f}, NONE, 0.f, {1.1f, 0.75f}), rs);
    t.draw(rect({28.f, 6.f}, sf::Color(95, 62, 35), {0.f, 14.f}, 0.f, sf::Color(50, 30, 15), 1.f), rs);
    t.draw(rect({22.f, 3.5f}, dark, {0.f, -11.f}, 0.f), rs);
    for (float x : {-7.f, 7.f}) {
        t.draw(circ(3.2f, sf::Color(240, 230, 200), {x, -6.f}), rs);
        t.draw(circ(1.6f, sf::Color(200, 30, 30), {x, -5.5f}), rs);
    }
    t.draw(circ(3.f, sf::Color(110, 70, 45), {0.f, -1.f}), rs);
    t.draw(rect({14.f, 3.f}, sf::Color(50, 20, 15), {0.f, 4.5f}), rs);
    t.draw(poly({{-6.f, 4.f}, {-3.f, 4.f}, {-4.5f, -2.f}}, sf::Color(245, 240, 225)), rs);
    t.draw(poly({{6.f, 4.f}, {3.f, 4.f}, {4.5f, -2.f}}, sf::Color(245, 240, 225)), rs);
    // club
    t.draw(rect({6.f, 24.f}, wood, {23.f, -8.f}, 15.f, dark, 1.2f), rs);
    t.draw(circ(7.f, wood, {26.f, -19.f}, dark, 1.5f), rs);
    for (float a : {0.f, 1.2f, 2.4f, 3.6f, 4.8f}) {
        const sf::Vector2f c(26.f + std::cos(a) * 7.f, -19.f + std::sin(a) * 7.f);
        t.draw(circ(1.6f, sf::Color(170, 170, 180), c), rs);
    }
    t.draw(circ(6.f, skin, {19.f, 4.f}, dark, 1.5f), rs);
}

void drawDemon(sf::RenderTarget& t, RS rs, float time) {
    rs.transform.translate(0.f, std::sin(time * 3.f) * 3.f);
    const sf::Color red(170, 35, 40), dark(80, 10, 15), wing(95, 20, 30), horn(55, 28, 28);
    for (float side : {-1.f, 1.f}) {
        RS w = rs;
        w.transform.translate(side * 6.f, -4.f).rotate(side * std::sin(time * 6.f) * 14.f);
        t.draw(poly({{0.f, -2.f}, {side * 26.f, -17.f}, {side * 29.f, 2.f}, {side * 20.f, 12.f}, {0.f, 6.f}},
                    wing, dark, 1.f), w);
        for (sf::Vector2f tip : {sf::Vector2f(side * 26.f, -17.f), {side * 29.f, 2.f}, {side * 20.f, 12.f}})
            t.draw(seg({0.f, 0.f}, tip, 1.5f, dark), w);
    }
    t.draw(rect({2.5f, 14.f}, red, {9.f, 14.f}, -50.f, dark, 0.8f), rs);
    t.draw(poly({{14.f, 18.f}, {20.f, 16.f}, {17.f, 22.f}}, red, dark, 0.8f), rs);
    t.draw(circ(14.f, red, {0.f, 0.f}, dark, 1.6f), rs);
    t.draw(circ(8.f, sf::Color(135, 22, 30), {0.f, 6.f}, NONE, 0.f, {1.2f, 0.8f}), rs);
    t.draw(poly({{-9.f, -8.f}, {-17.f, -25.f}, {-4.f, -12.f}}, horn, sf::Color(25, 10, 10), 1.f), rs);
    t.draw(poly({{9.f, -8.f}, {17.f, -25.f}, {4.f, -12.f}}, horn, sf::Color(25, 10, 10), 1.f), rs);
    for (float x : {-5.f, 5.f}) {
        t.draw(circ(4.5f, sf::Color(255, 200, 60, 70), {x, -3.f}), rs);
        t.draw(circ(3.f, sf::Color(255, 230, 60), {x, -3.f}), rs);
        t.draw(rect({1.f, 3.6f}, sf::Color::Black, {x, -3.f}), rs);
    }
    t.draw(poly({{-6.f, 4.f}, {6.f, 4.f}, {0.f, 9.f}}, sf::Color(60, 5, 10)), rs);
    t.draw(poly({{-4.f, 4.f}, {-2.f, 4.f}, {-3.f, 6.5f}}, sf::Color::White), rs);
    t.draw(poly({{4.f, 4.f}, {2.f, 4.f}, {3.f, 6.5f}}, sf::Color::White), rs);
}

void drawQueen(sf::RenderTarget& t, RS rs, float time, bool rage) {
    rs.transform.translate(0.f, std::sin(time * 2.f) * 2.f);
    const sf::Color robe = rage ? sf::Color(150, 25, 70) : sf::Color(120, 30, 140);
    const sf::Color robeDark = rage ? sf::Color(70, 5, 30) : sf::Color(60, 10, 75);
    const sf::Color gold(235, 190, 60), skin(215, 185, 225), hair(40, 15, 55);
    const float pulse = std::sin(time * 3.f);
    const sf::Color aura = rage ? sf::Color(255, 60, 60, 55) : sf::Color(170, 60, 220, 50);
    t.draw(circ(32.f + pulse * 2.f, aura, {0.f, -2.f}), rs);
    t.draw(circ(24.f + pulse * 1.5f, aura, {0.f, -2.f}), rs);

    const float flutter = std::sin(time * 2.5f) * 2.f;
    t.draw(poly({{-10.f, -8.f}, {10.f, -8.f}, {23.f + flutter, 26.f}, {-23.f + flutter, 26.f}}, robeDark), rs);
    t.draw(circ(11.f, hair, {0.f, -15.f}), rs);
    t.draw(rect({5.f, 18.f}, hair, {-8.f, -6.f}), rs);
    t.draw(rect({5.f, 18.f}, hair, {8.f, -6.f}), rs);
    t.draw(poly({{-8.f, -6.f}, {8.f, -6.f}, {16.f, 24.f}, {-16.f, 24.f}}, robe, robeDark, 1.2f), rs);
    t.draw(rect({32.f, 3.f}, gold, {0.f, 23.f}), rs);
    t.draw(rect({14.f, 2.5f}, gold, {0.f, 1.f}), rs);
    t.draw(poly({{0.f, -6.f}, {3.f, 1.f}, {0.f, 8.f}, {-3.f, 1.f}}, gold), rs);
    t.draw(circ(2.f, sf::Color(255, 60, 120), {0.f, -3.f}), rs);
    t.draw(rect({3.f, 12.f}, robe, {-10.f, 2.f}, 20.f, robeDark, 1.f), rs);
    t.draw(rect({3.f, 12.f}, robe, {11.f, 0.f}, -30.f, robeDark, 1.f), rs);
    t.draw(circ(8.f, skin, {0.f, -15.f}, sf::Color(120, 80, 130), 1.f), rs);
    for (float x : {-3.f, 3.f}) {
        t.draw(circ(2.6f, sf::Color(255, 140, 40, 90), {x, -15.f}), rs);
        t.draw(circ(1.6f, rage ? sf::Color(255, 60, 40) : sf::Color(255, 150, 40), {x, -15.f}), rs);
    }
    t.draw(rect({4.f, 1.2f}, sf::Color(150, 20, 60), {0.f, -10.5f}), rs);
    t.draw(rect({18.f, 4.f}, gold, {0.f, -22.f}, 0.f, sf::Color(150, 110, 30), 0.8f), rs);
    for (float x : {-7.f, 0.f, 7.f}) {
        t.draw(poly({{x - 3.f, -23.f}, {x + 3.f, -23.f}, {x, x == 0.f ? -32.f : -29.f}}, gold), rs);
        t.draw(circ(1.3f, sf::Color(220, 30, 60), {x, -22.f}), rs);
    }
    // staff
    t.draw(rect({2.5f, 46.f}, sf::Color(60, 40, 30), {17.f, 1.f}), rs);
    const sf::Color orb = rage ? sf::Color(255, 90, 60) : sf::Color(255, 120, 220);
    t.draw(circ(8.f + pulse * 1.5f, alpha(orb, 0.3f), {17.f, -23.f}), rs);
    t.draw(circ(4.5f, orb, {17.f, -23.f}, shade(orb, -110), 1.f), rs);
    t.draw(circ(1.5f, sf::Color::White, {15.8f, -24.5f}), rs);
}

void drawBat(sf::RenderTarget& t, RS rs, float time) {
    rs.transform.translate(0.f, -6.f + std::sin(time * 6.f) * 4.f);
    const sf::Color fur(85, 60, 80), dark(35, 22, 35), wing(110, 70, 100), membrane(150, 90, 120);
    const float flap = std::sin(time * 18.f);
    for (float side : {-1.f, 1.f}) {
        RS w = rs;
        w.transform.rotate(side * flap * 25.f);
        t.draw(poly({{0.f, -3.f}, {side * 12.f, -12.f}, {side * 26.f, -8.f}, {side * 22.f, 0.f},
                     {side * 16.f, -2.f}, {side * 11.f, 4.f}, {0.f, 3.f}}, membrane, dark, 1.f), w);
        t.draw(seg({0.f, -2.f}, {side * 12.f, -12.f}, 1.6f, wing), w);
        t.draw(seg({side * 12.f, -12.f}, {side * 26.f, -8.f}, 1.4f, wing), w);
    }
    t.draw(circ(8.f, fur, {0.f, 0.f}, dark, 1.2f, {1.f, 1.15f}), rs);
    t.draw(poly({{-6.f, -6.f}, {-8.f, -15.f}, {-2.f, -8.f}}, fur, dark, 0.8f), rs);
    t.draw(poly({{6.f, -6.f}, {8.f, -15.f}, {2.f, -8.f}}, fur, dark, 0.8f), rs);
    for (float x : {-3.f, 3.f}) t.draw(circ(1.8f, sf::Color(255, 70, 60), {x + 1.f, -3.f}), rs);
    t.draw(poly({{0.f, 3.f}, {2.5f, 3.f}, {1.2f, 6.f}}, sf::Color::White), rs);
    t.draw(poly({{3.5f, 3.f}, {5.5f, 3.f}, {4.5f, 5.5f}}, sf::Color::White), rs);
}

void drawShaman(sf::RenderTarget& t, RS rs, float time) {
    rs.transform.translate(0.f, std::sin(time * 3.f) * 1.2f);
    const sf::Color skin(110, 160, 70), dark(45, 75, 30), robe(120, 70, 40), robeDark(60, 35, 20);
    const float pulse = 0.5f + 0.5f * std::sin(time * 4.f);
    t.draw(poly({{-7.f, -2.f}, {7.f, -2.f}, {12.f, 18.f}, {-12.f, 18.f}}, robe, robeDark, 1.f), rs);
    for (float x : {-8.f, -3.f, 2.f, 7.f}) t.draw(poly({{x, 15.f}, {x + 4.f, 15.f}, {x + 2.f, 20.f}}, robeDark), rs);
    t.draw(rect({16.f, 2.5f}, sf::Color(200, 170, 80), {0.f, 6.f}), rs);
    for (float x : {-4.f, 0.f, 4.f}) t.draw(circ(1.4f, sf::Color(230, 225, 200), {x, 1.f}), rs);
    t.draw(circ(8.5f, skin, {0.f, -9.f}, dark, 1.2f), rs);
    t.draw(poly({{-6.f, -12.f}, {-17.f, -16.f}, {-7.f, -7.f}}, skin, dark, 1.f), rs);
    t.draw(poly({{6.f, -12.f}, {17.f, -16.f}, {7.f, -7.f}}, skin, dark, 1.f), rs);
    for (float x : {-3.f, 3.f}) t.draw(circ(1.8f, sf::Color(255, 230, 60), {x + 1.f, -10.f}), rs);
    t.draw(rect({6.f, 1.2f}, dark, {1.f, -5.f}), rs);
    t.draw(poly({{-1.f, -5.f}, {1.f, -5.f}, {0.f, -3.f}}, sf::Color::White), rs);
    // skull headdress
    t.draw(circ(4.5f, sf::Color(225, 220, 200), {0.f, -18.f}, sf::Color(110, 100, 90), 0.8f), rs);
    for (float x : {-1.6f, 1.6f}) t.draw(circ(1.f, sf::Color(30, 25, 25), {x, -18.5f}), rs);
    for (float a : {-40.f, 0.f, 40.f})
        t.draw(rect({2.f, 9.f}, sf::Color(200, 60, 50), {std::sin(a * PI / 180.f) * 6.f, -23.f}, a), rs);
    // staff with glowing gem
    t.draw(rect({2.f, 34.f}, sf::Color(100, 70, 40), {14.f, 2.f}, 0.f, sf::Color(50, 35, 20), 0.6f), rs);
    t.draw(circ(6.f + pulse * 2.f, sf::Color(120, 255, 140, 60), {14.f, -16.f}), rs);
    t.draw(circ(3.2f, sf::Color(130, 255, 150), {14.f, -16.f}, sf::Color(40, 120, 60), 0.8f), rs);
    t.draw(circ(3.5f, skin, {11.f, 2.f}, dark, 0.8f), rs);
}

void drawWraith(sf::RenderTarget& t, RS rs, float time, bool phased) {
    rs.transform.translate(0.f, -4.f + std::sin(time * 2.5f) * 3.f);
    const float a = phased ? 0.45f : 0.9f;
    const sf::Color cloth = alpha(sf::Color(60, 70, 95), a), dark = alpha(sf::Color(20, 22, 35), a);
    const sf::Color glow(150, 220, 255);
    t.draw(circ(20.f, alpha(glow, phased ? 0.08f : 0.15f), {0.f, 0.f}), rs);
    sf::ConvexShape tail(7);
    const float w = std::sin(time * 4.f) * 3.f;
    const sf::Vector2f pts[7] = {{-10.f, -10.f}, {10.f, -10.f}, {13.f, 10.f}, {8.f + w, 22.f},
                                 {2.f, 15.f}, {-5.f - w, 23.f}, {-13.f, 10.f}};
    for (int i = 0; i < 7; ++i) tail.setPoint(i, pts[i]);
    tail.setFillColor(tint(cloth));
    tail.setOutlineColor(tint(dark));
    tail.setOutlineThickness(1.f);
    t.draw(tail, rs);
    // reaching arms
    for (float side : {-1.f, 1.f}) {
        const float reach = std::sin(time * 3.f + side) * 3.f;
        t.draw(seg({side * 8.f, -4.f}, {side * 18.f + reach, 4.f}, 4.f, cloth), rs);
        for (int k = -1; k <= 1; ++k)
            t.draw(seg({side * 18.f + reach, 4.f}, {side * 22.f + reach, 6.f + k * 3.f}, 1.f, alpha(sf::Color(200, 220, 240), a)), rs);
    }
    t.draw(circ(10.f, cloth, {0.f, -12.f}, dark, 1.f), rs);
    t.draw(circ(7.f, sf::Color(10, 10, 18), {1.f, -11.f}), rs);
    const float e = 0.7f + 0.3f * std::sin(time * 6.f);
    for (float x : {-2.f, 4.f}) {
        t.draw(circ(2.6f, alpha(glow, 0.4f * e), {x, -12.f}), rs);
        t.draw(circ(1.3f, sf::Color(220, 245, 255), {x, -12.f}), rs);
    }
}

void drawGolem(sf::RenderTarget& t, RS rs, float time, bool hardened) {
    rs.transform.translate(0.f, std::sin(time * 1.6f) * 1.f);
    const sf::Color stone = hardened ? sf::Color(150, 150, 170) : sf::Color(130, 120, 110);
    const sf::Color dark = shade(stone, -60), light = shade(stone, 30);
    const sf::Color rune(255, 160, 60);
    const float g = 0.6f + 0.4f * std::sin(time * 3.f);
    t.draw(rect({9.f, 11.f}, dark, {-8.f, 19.f}, 0.f, shade(dark, -30), 1.f), rs);
    t.draw(rect({9.f, 11.f}, dark, {8.f, 19.f}, 0.f, shade(dark, -30), 1.f), rs);
    t.draw(poly({{-16.f, -10.f}, {16.f, -10.f}, {19.f, 6.f}, {12.f, 16.f}, {-12.f, 16.f}, {-19.f, 6.f}}, stone, dark, 1.6f), rs);
    t.draw(poly({{-10.f, -6.f}, {6.f, -8.f}, {0.f, 2.f}}, light), rs);
    t.draw(seg({-6.f, 4.f}, {2.f, 10.f}, 1.f, dark), rs);
    t.draw(seg({8.f, -4.f}, {12.f, 6.f}, 1.f, dark), rs);
    // glowing rune core
    t.draw(circ(6.f, alpha(rune, 0.25f * g), {0.f, 2.f}), rs);
    t.draw(poly({{0.f, -3.f}, {4.f, 2.f}, {0.f, 7.f}, {-4.f, 2.f}}, lerpColor(sf::Color(120, 60, 20), rune, g)), rs);
    // arms
    for (float side : {-1.f, 1.f}) {
        t.draw(circ(6.f, stone, {side * 20.f, -6.f}, dark, 1.2f), rs);
        t.draw(rect({8.f, 14.f}, stone, {side * 22.f, 5.f}, side * -8.f, dark, 1.2f), rs);
        t.draw(circ(6.5f, light, {side * 23.f, 14.f}, dark, 1.2f), rs);
    }
    // head
    t.draw(rect({13.f, 10.f}, stone, {0.f, -15.f}, 0.f, dark, 1.2f), rs);
    t.draw(rect({9.f, 2.f}, sf::Color(30, 25, 25), {1.f, -15.f}), rs);
    for (float x : {-2.f, 4.f}) t.draw(circ(1.3f, lerpColor(sf::Color(150, 70, 20), rune, g), {x, -15.f}), rs);
    if (hardened)
        for (int k = 0; k < 4; ++k)
            t.draw(seg({-18.f + k * 11.f, -12.f}, {-14.f + k * 11.f, 14.f}, 1.f, sf::Color(220, 230, 255, 120)), rs);
}

void drawDragon(sf::RenderTarget& t, RS rs, float time, bool flying) {
    const float hover = flying ? -10.f + std::sin(time * 4.f) * 4.f : std::sin(time * 2.f) * 1.5f;
    rs.transform.translate(0.f, hover);
    const sf::Color scale(175, 45, 35), dark(80, 15, 15), belly(235, 170, 90), horn(230, 220, 190), wing(130, 30, 30);
    const float flap = std::sin(time * (flying ? 10.f : 3.f));
    // far wing
    {
        RS w = rs;
        w.transform.translate(-4.f, -8.f).rotate(-10.f + flap * (flying ? 22.f : 8.f));
        t.draw(poly({{0.f, 0.f}, {-14.f, -26.f}, {-30.f, -22.f}, {-26.f, -8.f}, {-20.f, 2.f}}, shade(wing, -30), dark, 1.f), w);
    }
    // tail
    const float sway = std::sin(time * 3.f) * 4.f;
    t.draw(poly({{-12.f, 4.f}, {-26.f, 10.f + sway}, {-36.f, 4.f + sway}, {-26.f, 4.f + sway}, {-12.f, -2.f}}, scale, dark, 1.f), rs);
    t.draw(poly({{-36.f, 4.f + sway}, {-42.f, 0.f + sway}, {-38.f, 8.f + sway}}, horn), rs);
    // legs
    t.draw(rect({7.f, 12.f}, scale, {-8.f, 16.f}, 0.f, dark, 1.f), rs);
    t.draw(rect({7.f, 12.f}, scale, {9.f, 16.f}, 0.f, dark, 1.f), rs);
    for (float x : {-8.f, 9.f}) t.draw(poly({{x - 4.f, 22.f}, {x + 6.f, 22.f}, {x + 3.f, 25.f}}, horn), rs);
    // body
    t.draw(circ(16.f, scale, {0.f, 4.f}, dark, 1.6f, {1.2f, 0.9f}), rs);
    t.draw(circ(10.f, belly, {4.f, 8.f}, NONE, 0.f, {1.1f, 0.7f}), rs);
    for (int k = 0; k < 4; ++k) t.draw(rect({14.f, 1.f}, shade(belly, -40), {4.f, 3.f + k * 3.5f}), rs);
    for (float x : {-12.f, -6.f, 0.f, 6.f})
        t.draw(poly({{x - 3.f, -8.f}, {x, -14.f}, {x + 3.f, -8.f}}, dark), rs);
    // neck + head
    t.draw(poly({{6.f, -6.f}, {14.f, -22.f}, {22.f, -20.f}, {16.f, 2.f}}, scale, dark, 1.f), rs);
    t.draw(circ(8.f, scale, {20.f, -24.f}, dark, 1.2f), rs);
    t.draw(poly({{22.f, -30.f}, {36.f, -24.f}, {36.f, -19.f}, {22.f, -18.f}}, scale, dark, 1.f), rs);
    t.draw(rect({13.f, 1.5f}, dark, {30.f, -20.5f}), rs);
    t.draw(circ(1.f, sf::Color::Black, {34.f, -25.f}), rs);
    t.draw(poly({{16.f, -30.f}, {6.f, -40.f}, {20.f, -32.f}}, horn, shade(horn, -80), 0.8f), rs);
    t.draw(poly({{20.f, -31.f}, {14.f, -42.f}, {24.f, -31.f}}, horn, shade(horn, -80), 0.8f), rs);
    t.draw(circ(2.4f, sf::Color(255, 220, 60), {22.f, -26.f}, dark, 0.6f), rs);
    t.draw(rect({0.8f, 3.f}, sf::Color::Black, {22.f, -26.f}), rs);
    if (std::fmod(time, 1.6f) < 0.5f)   // smoke from the nostrils
        t.draw(circ(2.f + std::fmod(time, 1.6f) * 6.f, sf::Color(90, 90, 90, 90), {38.f + std::fmod(time, 1.6f) * 10.f, -26.f}), rs);
    // near wing
    {
        RS w = rs;
        w.transform.translate(2.f, -8.f).rotate(10.f - flap * (flying ? 26.f : 10.f));
        t.draw(poly({{0.f, 0.f}, {-8.f, -30.f}, {-24.f, -34.f}, {-28.f, -16.f}, {-18.f, 2.f}}, wing, dark, 1.2f), w);
        for (sf::Vector2f tip : {sf::Vector2f(-8.f, -30.f), {-24.f, -34.f}, {-28.f, -16.f}})
            t.draw(seg({0.f, 0.f}, tip, 1.4f, dark), w);
    }
}


void drawMimic(sf::RenderTarget& t, RS rs, float time, bool open) {
    const float chomp = open ? 0.5f + 0.5f * std::sin(time * 9.f) : 0.08f + 0.05f * std::sin(time * 2.f);
    const sf::Color wood(130, 85, 45), dark(70, 45, 25), gold(225, 185, 70);
    t.draw(circ(17.f, sf::Color(0, 0, 0, 60), {0.f, 15.f}, NONE, 0.f, {1.1f, 0.25f}), rs);
    // box
    t.draw(rect({34.f, 18.f}, wood, {0.f, 8.f}, 0.f, dark, 1.5f), rs);
    t.draw(rect({34.f, 3.f}, gold, {0.f, 1.f}), rs);
    for (float x : {-13.f, 13.f}) t.draw(rect({3.f, 18.f}, gold, {x, 8.f}), rs);
    // mouth and teeth
    t.draw(rect({30.f, 4.f + chomp * 14.f}, sf::Color(90, 10, 20), {0.f, -1.f - chomp * 7.f}), rs);
    for (int i = 0; i < 6; ++i) {
        const float x = -13.f + i * 5.2f;
        t.draw(poly({{x, -1.f}, {x + 4.f, -1.f}, {x + 2.f, -5.f}}, sf::Color(240, 235, 215)), rs);
    }
    if (chomp > 0.3f) t.draw(circ(5.f, sf::Color(220, 70, 90), {4.f, -2.f - chomp * 4.f}, NONE, 0.f, {1.4f, 0.6f}), rs);
    // lid, hinged at the back, opens with the mouth
    RS lid = rs;
    lid.transform.rotate(-chomp * 35.f, {-17.f, -1.f});
    t.draw(rect({34.f, 12.f}, wood, {0.f, -7.f}, 0.f, dark, 1.5f), lid);
    t.draw(rect({34.f, 3.f}, gold, {0.f, -2.f}), lid);
    for (int i = 0; i < 6; ++i) {
        const float x = -13.f + i * 5.2f;
        t.draw(poly({{x, -1.f}, {x + 4.f, -1.f}, {x + 2.f, 4.f}}, sf::Color(240, 235, 215)), lid);
    }
    t.draw(circ(2.5f, sf::Color(255, 220, 60), {5.f, -9.f}), lid);
    t.draw(circ(1.2f, sf::Color::Black, {5.5f, -9.f}), lid);
    t.draw(circ(2.5f, sf::Color(255, 220, 60), {11.f, -9.f}), lid);
    t.draw(circ(1.2f, sf::Color::Black, {11.5f, -9.f}), lid);
}

// Each stride uses twelve sampled poses. Deform the painted sprite in one draw
// so walkers can move both feet and fliers can bend their wings.
struct EnemyStride {
    float swing, lift, bob;
};

EnemyStride enemyStrideAt(float phase) {
    static const auto cycle = [] {
        std::array<EnemyStride, MOTION_FRAMES> poses{};
        for (int i = 0; i < MOTION_FRAMES; ++i) {
            const float angle = i * 2.f * PI / MOTION_FRAMES;
            poses[i] = {std::sin(angle), std::cos(angle), std::cos(2.f * angle)};
        }
        return poses;
    }();
    float frame = std::fmod(phase * (MOTION_FRAMES / (2.f * PI)), static_cast<float>(MOTION_FRAMES));
    if (frame < 0.f) frame += MOTION_FRAMES;
    const int i = std::min(static_cast<int>(frame), MOTION_FRAMES - 1);
    const float t = frame - i;
    const auto& a = cycle[i];
    const auto& b = cycle[(i + 1) % MOTION_FRAMES];
    return {a.swing + (b.swing - a.swing) * t, a.lift + (b.lift - a.lift) * t, a.bob + (b.bob - a.bob) * t};
}

void drawEnemyStride(sf::RenderTarget& target, const ArtPic& pic, RS rs, EnemyKind kind,
                     float phase, float strength, float sx, float sy, float y, sf::Color color, bool airborne) {
    const auto step = enemyStrideAt(phase);
    const auto size = pic.tex.getSize();
    const bool wings = kind == EnemyKind::Bat || (kind == EnemyKind::Dragon && airborne);
    const bool floating = kind == EnemyKind::Wraith || (kind == EnemyKind::Queen && airborne);
    const bool hopping = kind == EnemyKind::Slime || kind == EnemyKind::Mimic;
    const bool heavy = kind == EnemyKind::Golem || kind == EnemyKind::Ogre;
    const float stride = heavy ? 2.8f : kind == EnemyKind::Dragon ? 2.6f : 4.f;
    constexpr int columns = 8, rows = 6;
    std::array<sf::Vertex, (columns + 1) * (rows + 1)> vertices{};
    color.a = u8(color.a * g_alpha);
    for (int iy = 0; iy <= rows; ++iy) {
        const float v = static_cast<float>(iy) / rows;
        const float foot = motionEase((v - .55f) / .45f);
        for (int ix = 0; ix <= columns; ++ix) {
            const float u = static_cast<float>(ix) / columns;
            const sf::Vector2f uv(u * size.x, v * size.y);
            const float x = (uv.x - pic.anchor.x) * pic.upp * sx;
            const float py = (uv.y - pic.anchor.y) * pic.upp * sy;
            float dx, dy;
            if (wings) {
                const float wing = std::min(1.f, std::fabs(x) / 23.f);
                dx = 1.6f * step.lift * (x / 23.f);
                dy = 8.f * step.swing * wing * wing + 1.8f * step.lift;
            } else if (floating) {
                dx = 3.5f * step.swing * v;
                dy = 2.6f * step.lift + 1.4f * step.swing * v;
            } else if (hopping) {
                const float jump = 0.5f + 0.5f * step.swing;
                dx = -0.12f * x * step.lift;
                dy = -4.f * jump - 0.14f * py * step.lift;
            } else {
                const float side = std::clamp(x / 8.f, -1.f, 1.f);
                const float legLift = std::max(0.f, step.lift * side);
                dx = stride * step.swing * side * foot - 0.7f * step.swing * (1.f - foot);
                dy = -(heavy ? 0.9f : 3.3f) * legLift * foot - (heavy ? 0.8f : 1.1f) * (1.f - step.bob) * (1.f - foot);
            }
            vertices[iy * (columns + 1) + ix] = {{x + dx * strength, y + pic.foot + py + dy * strength}, color, uv};
        }
    }
    std::array<sf::Vertex, columns * rows * 6> triangles{};
    std::size_t n = 0;
    for (int iy = 0; iy < rows; ++iy) {
        for (int ix = 0; ix < columns; ++ix) {
            const int a = iy * (columns + 1) + ix;
            const int b = a + columns + 1;
            for (int vertex : {a, b, a + 1, a + 1, b, b + 1}) triangles[n++] = vertices[vertex];
        }
    }
    rs.texture = &pic.tex;
    const float flash = clamp01(g_flash);
    if (flash > 0.f && g_art.shaderOk) {
        g_art.flashShader.setUniform("flash", flash);
        rs.shader = &g_art.flashShader;
    }
    target.draw(triangles.data(), triangles.size(), sf::Triangles, rs);
}

// ---------- Painted monsters ----------
// Idle motion for the pictures: breathing, hovering, squishing. alt = the
// monster's second form (wraith phased, golem hardened, dragon flying, queen enraged).
// Which painted battle pose an enemy shows for an action (MP_ATTACK or MP_SPECIAL).
int monsterActionPose(Intent intent, EnemyKind kind = EnemyKind::Slime) {
    // Some bosses were painted the other way round: the Vampire Lord's feast is his
    // special picture, the Mimic King's and Demon King's warned blows are their attacks.
    if (kind == EnemyKind::VampireLord && intent == Intent::Drain) return MP_SPECIAL;
    if ((kind == EnemyKind::MimicKing || kind == EnemyKind::DemonKing) && intent == Intent::Heavy) return MP_ATTACK;
    switch (intent) {
        case Intent::Attack: case Intent::Flurry: case Intent::Sunder: case Intent::Drain: return MP_ATTACK;
        default: return MP_SPECIAL;
    }
}

bool drawEnemyArt(sf::RenderTarget& t, RS rs, EnemyKind k, float time, bool alt,
                  float walkPhase, float walkWeight, sf::Color tintColor = sf::Color::White, int pose = MP_NONE, bool awakened = false) {
    if (awakened) {
        const int frame = pose == MP_NONE ? MP_IDLE : pose;
        if (const auto* picture = g_art.enemyAwakenedPic(k, alt, frame)) {
            const float bob = frame == MP_IDLE ? std::sin(time * 4.f) * (0.7f + walkWeight) : 0.f;
            drawPic(t, *picture, rs, {0.f, bob}, -1.f, 1.f, tintColor);
            return true;
        }
    }
    // A mini-boss with its own painting is drawn at real size.
    // Without one it borrows its base monster's picture, bigger and tinted.
    const bool ownPic = miniBoss(k) && g_art.ownMonsterPic(k);
    const bool mini = miniBoss(k) && !ownPic;
    const sf::Color miniColor = mini ? ENEMIES[static_cast<int>(k)].deathColor : sf::Color::White;
    if (mini) rs.transform.scale(1.42f, 1.42f);
    const ArtPic* p = g_art.monsterPic(k);
    // The Red Dragon's second form is the painted Magma Dragon: it stays on the ground.
    const ArtPic* magma = k == EnemyKind::Dragon && alt ? g_art.posePic(MAGMA_POSES, MP_IDLE) : nullptr;
    if (magma) { p = magma; alt = false; }
    const ArtPic* posed = g_art.foePosePic(k, alt || magma, pose);
    k = baseEnemy(k);
    if (!p) return false;
    // A painted battle pose (attack, special, hurt, defeated): already facing the hero.
    if (posed) {
        float y = 0.f;
        sf::Color col = mini ? miniColor : sf::Color::White;
        if (!ownPic) {
            if (pose != MP_DEFEATED) {
                if (k == EnemyKind::Bat) y = std::sin(time * 5.f) * 2.f;
                if (k == EnemyKind::Wraith) y = std::sin(time * 2.2f) * 2.f;
                if (k == EnemyKind::Dragon && alt) y = -14.f;
            }
            if (k == EnemyKind::Wraith) col.a = alt && pose != MP_DEFEATED ? 110 : 235;
            if (k == EnemyKind::Golem && alt) col = sf::Color(170, 190, 255);
            if (k == EnemyKind::Queen && alt && pose != MP_DEFEATED) {
                const float pl = 0.5f + 0.5f * std::sin(time * 6.f);
                t.draw(circ(26.f + pl * 3.f, sf::Color(255, 40, 60, u8((50 + 40 * pl) * g_alpha)), {0.f, -6.f}), RS(sf::BlendAdd).transform * rs.transform);
                col = sf::Color(255, 190, 190);
            }
        }
        drawPic(t, *posed, rs, {0.f, y}, -1.f, 1.f, col * tintColor);
        return true;
    }
    float sx = 1.f, sy = 1.f, y = 0.f;
    sf::Color col = mini ? miniColor : sf::Color::White;
    switch (k) {
        case EnemyKind::Slime: {
            const float q = std::sin(time * 4.f) * 0.07f;
            sx = 1.f + q; sy = 1.f - q;
            break;
        }
        case EnemyKind::Bat:
            y = std::sin(time * 5.f) * 3.f;
            sy = 0.9f + 0.1f * std::fabs(std::sin(time * 9.f));
            break;
        case EnemyKind::Wraith:
            y = std::sin(time * 2.2f) * 2.5f;
            col.a = alt ? 110 : 235;
            break;
        case EnemyKind::Dragon:
            if (alt) {
                y = -14.f + std::sin(time * 3.f) * 3.f;
                t.draw(circ(20.f, sf::Color(0, 0, 0, u8(60 * g_alpha)), {0.f, 16.f}, NONE, 0.f, {1.2f, 0.25f}), rs);
            } else {
                sy = 1.f + std::sin(time * 2.f) * 0.015f;
            }
            break;
        case EnemyKind::Golem:
            sy = 1.f + std::sin(time * 1.5f) * 0.01f;
            if (alt) col = sf::Color(170, 190, 255);
            break;
        case EnemyKind::Queen:
            sy = 1.f + std::sin(time * 2.f) * 0.015f;
            if (alt) {
                const float pl = 0.5f + 0.5f * std::sin(time * 6.f);
                t.draw(circ(26.f + pl * 3.f, sf::Color(255, 40, 60, u8((50 + 40 * pl) * g_alpha)), {0.f, -6.f}), RS(sf::BlendAdd).transform * rs.transform);
                col = sf::Color(255, 190, 190);
            }
            break;
        default:
            sy = 1.f + std::sin(time * 2.5f) * 0.025f;
            break;
    }
    if (alt && (k == EnemyKind::Dragon || k == EnemyKind::Queen) && walkWeight <= 0.f) {
        walkPhase = time * (k == EnemyKind::Dragon ? 9.f : 5.f);
        walkWeight = 0.75f;
    }
    col *= tintColor;
    if (walkWeight > 0.f) drawEnemyStride(t, *p, rs, k, walkPhase, walkWeight, sx, sy, y, col, alt);
    else drawPic(t, *p, rs, {0.f, y}, sx, sy, col);
    return true;
}

void drawEnemySprite(sf::RenderTarget& t, RS rs, EnemyKind k, float time, bool rage = false,
                     float walkPhase = 0.f, float walkWeight = 0.f, sf::Color tintColor = sf::Color::White, int pose = MP_NONE, bool awakened = false) {
    if (drawEnemyArt(t, rs, k, time, rage, walkPhase, walkWeight, tintColor, pose, awakened)) return;
    if (walkWeight > 0.f) {
        const auto step = enemyStrideAt(walkPhase);
        rs.transform.translate(0.f, -1.6f * (1.f - step.bob) * walkWeight)
                    .rotate(5.f * step.swing * walkWeight, {0.f, 16.f});
    }
    switch (k) {
        case EnemyKind::Slime:    drawSlime(t, rs, time);        break;
        case EnemyKind::Bat:      drawBat(t, rs, time);          break;
        case EnemyKind::Skeleton: drawSkeleton(t, rs, time);     break;
        case EnemyKind::Lizard:   drawLizard(t, rs, time);       break;
        case EnemyKind::Shaman:   drawShaman(t, rs, time);       break;
        case EnemyKind::Wraith:   drawWraith(t, rs, time, rage); break;
        case EnemyKind::Ogre:     drawOgre(t, rs, time);         break;
        case EnemyKind::Golem:    drawGolem(t, rs, time, rage);  break;
        case EnemyKind::Dragon:   drawDragon(t, rs, time, rage); break;
        case EnemyKind::Demon:    drawDemon(t, rs, time);        break;
        case EnemyKind::Queen:    drawQueen(t, rs, time, rage);  break;
        case EnemyKind::Mimic:    drawMimic(t, rs, time, true);  break;
    }
}

// ---------- Props: merchant, campfire, treasure chest ----------
ArtProp altarArtForTheme(Theme theme) {
    if (theme == Theme::Crypt) return ART_ALTAR_CRYPT;
    if (theme == Theme::Hell || theme == Theme::Throne) return ART_ALTAR_COURT;
    return ART_CURSED_ALTAR;
}

void drawCursedAltar(sf::RenderTarget& target, RS rs, float time, bool used, ArtProp kind = ART_CURSED_ALTAR) {
    const ArtPic* art = g_art.propPic(kind);
    if (!art && kind != ART_CURSED_ALTAR) art = g_art.propPic(ART_CURSED_ALTAR);
    if (art) {
        drawPic(target, *art, rs, {0.f, 0.f}, 1.f, 1.f, used ? sf::Color(145, 139, 150) : sf::Color::White);
        return;
    }
    const sf::Color edge(39, 28, 46), stone(81, 66, 89), top(131, 109, 140);
    const sf::Color violet = used ? sf::Color(102, 83, 111) : sf::Color(197, 122, 248);
    target.draw(poly({{-23.f, 15.f}, {23.f, 15.f}, {28.f, 21.f}, {-28.f, 21.f}}, stone, edge, 1.2f), rs);
    target.draw(poly({{-16.f, -5.f}, {16.f, -5.f}, {19.f, 15.f}, {-19.f, 15.f}}, stone, edge, 1.2f), rs);
    target.draw(poly({{-24.f, -7.f}, {-17.f, -15.f}, {17.f, -15.f}, {24.f, -7.f}, {17.f, -3.f}, {-17.f, -3.f}},
                     top, edge, 1.3f), rs);
    target.draw(poly({{0.f, 0.f}, {5.f, 6.f}, {0.f, 12.f}, {-5.f, 6.f}}, NONE, violet, 1.2f), rs);
    const float bob = used ? 4.f : std::sin(time * 3.f) * 2.f;
    if (!used) target.draw(circ(15.f, sf::Color(167, 84, 223, 42), {0.f, -23.f + bob}), rs);
    rs.transform.translate(0.f, bob);
    target.draw(poly({{0.f, -36.f}, {8.f, -23.f}, {0.f, -13.f}, {-8.f, -23.f}}, violet, edge, 1.2f), rs);
    target.draw(poly({{0.f, -35.f}, {0.f, -14.f}, {-7.f, -23.f}}, shade(violet, 30)), rs);
}

void drawChest(sf::RenderTarget& t, RS rs, float time, bool open) {
    if (const ArtPic* p = g_art.propPic(open ? ART_CHEST_OPEN : ART_CHEST)) {
        t.draw(circ(17.f, sf::Color(0, 0, 0, 60), {0.f, 14.f}, NONE, 0.f, {1.1f, 0.25f}), rs);
        if (open) t.draw(circ(16.f, sf::Color(255, 220, 120, 70), {0.f, -2.f}), RS(sf::BlendAdd).transform * rs.transform);
        drawPic(t, *p, rs);
        const float glint = std::fmod(time, 2.5f);
        if (!open && glint < 0.3f)
            t.draw(circ(2.f + glint * 6.f, sf::Color(255, 255, 220, u8(255 * (1.f - glint / 0.3f))), {9.f, -4.f}), rs);
        return;
    }
    const sf::Color wood(130, 85, 45), dark(70, 45, 25), gold(225, 185, 70);
    t.draw(circ(17.f, sf::Color(0, 0, 0, 60), {0.f, 15.f}, NONE, 0.f, {1.1f, 0.25f}), rs);
    if (open) t.draw(circ(14.f, sf::Color(255, 220, 120, 90), {0.f, -4.f}), rs);
    t.draw(rect({34.f, 18.f}, wood, {0.f, 8.f}, 0.f, dark, 1.5f), rs);
    t.draw(rect({34.f, 3.f}, gold, {0.f, 1.f}), rs);
    for (float x : {-13.f, 13.f}) t.draw(rect({3.f, 18.f}, gold, {x, 8.f}), rs);
    RS lid = rs;
    lid.transform.rotate(open ? -100.f : 0.f, {-17.f, -1.f});
    t.draw(rect({34.f, 12.f}, wood, {0.f, -7.f}, 0.f, dark, 1.5f), lid);
    t.draw(rect({34.f, 3.f}, gold, {0.f, -2.f}), lid);
    for (float x : {-13.f, 13.f}) t.draw(rect({3.f, 12.f}, gold, {x, -7.f}), lid);
    if (!open) {
        t.draw(rect({6.f, 7.f}, gold, {0.f, 1.f}, 0.f, sf::Color(120, 90, 30), 1.f), rs);
        const float glint = std::fmod(time, 2.5f);
        if (glint < 0.3f) t.draw(circ(2.f + glint * 6.f, sf::Color(255, 255, 220, u8(255 * (1.f - glint / 0.3f))), {10.f, -6.f}), rs);
    }
}

// Returns true when the painted frames already supply their own embers.
bool drawCampfire(sf::RenderTarget& t, RS rs, float time, bool animate = true) {
    const ArtPic* frame = animate ? g_art.servicePic(g_art.fireMotion, "firemotion_", FIREMOTION_FRAME_END_MS, time) : nullptr;
    if (const ArtPic* p = frame ? frame : g_art.propPic(ART_CAMPFIRE)) {
        const float f = 0.5f + 0.5f * std::sin(time * 11.f) * std::sin(time * 7.f + 1.f);
        t.draw(circ(20.f + f * 3.f, sf::Color(255, 140, 50, u8(45 + 25 * f)), {0.f, -2.f}), RS(sf::BlendAdd).transform * rs.transform);
        drawPic(t, *p, rs);
        return frame != nullptr;
    }
    t.draw(circ(18.f, sf::Color(0, 0, 0, 70), {0.f, 10.f}, NONE, 0.f, {1.2f, 0.3f}), rs);
    for (int i = 0; i < 7; ++i) {
        const float a = i * 2.f * PI / 7.f;
        t.draw(circ(3.f, sf::Color(110, 105, 100), {std::cos(a) * 14.f, 9.f + std::sin(a) * 4.f}, sf::Color(60, 55, 50), 1.f), rs);
    }
    t.draw(rect({24.f, 4.f}, sf::Color(100, 65, 35), {0.f, 7.f}, 20.f, sf::Color(50, 30, 15), 1.f), rs);
    t.draw(rect({24.f, 4.f}, sf::Color(110, 70, 40), {0.f, 7.f}, -20.f, sf::Color(50, 30, 15), 1.f), rs);
    for (int k = 0; k < 3; ++k) {
        const float f = 0.8f + 0.2f * std::sin(time * (9.f + k * 3.f) + k);
        const float x = (k - 1) * 4.f;
        t.draw(poly({{x - 5.f, 6.f}, {x + 5.f, 6.f}, {x + std::sin(time * 6.f + k) * 2.f, -10.f * f - (k == 1 ? 6.f : 0.f)}},
                    k == 1 ? sf::Color(255, 200, 70) : sf::Color(255, 120, 40)), rs);
    }
    t.draw(poly({{-2.5f, 6.f}, {2.5f, 6.f}, {0.f, -4.f}}, sf::Color(255, 245, 180)), rs);
    return false;
}

// Play the authored cycle first. Fallback drawings supply their own impact effects.
void drawBlacksmithArt(sf::RenderTarget& t, RS rs, float time) {
    if (const ArtPic* frame = g_art.servicePic(g_art.smithMotion, "smithmotion_", SMITHMOTION_FRAME_END_MS, time)) {
        drawPic(t, *frame, rs);
        return;
    }
    const ArtPic* p = g_art.propPic(ART_BLACKSMITH);
    if (!p) {
        g_art.loadSmith();
        static constexpr int steps[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 10, 11, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21};
        if (const ArtPic* frame = g_art.smithPic(steps[static_cast<unsigned>(time * 15.f) % std::size(steps)])) {
            drawPic(t, *frame, rs);
            return;
        }
    }
    const float PERIOD = 1.25f;
    const float ts = std::fmod(time, PERIOD);                     // seconds since the last strike
    const unsigned strike = static_cast<unsigned>(time / PERIOD);
    // The blade lies at (120, 207) in the original canvas, relative to the (160, 302) pivot.
    const sf::Vector2f hit = p ? sf::Vector2f(-40.f * p->upp, p->foot - 95.f * p->upp) : sf::Vector2f(2.f, 2.f);
    if (p) {
        // wind up (taller) before the strike, a small squash right after it
        const float up = ts > PERIOD - 0.45f ? (ts - (PERIOD - 0.45f)) / 0.45f : 0.f;
        const float squash = ts < 0.18f ? 1.f - ts / 0.18f : 0.f;
        drawPic(t, *p, rs, {0.f, 0.f}, 1.f + 0.008f * squash, 1.f + 0.012f * up * up - 0.018f * squash);
    } else {
        const float f = 0.5f + 0.5f * std::sin(time * 9.f) * std::sin(time * 5.f + 2.f);
        t.draw(poly({{-20.f, 4.f}, {8.f, 4.f}, {4.f, 9.f}, {-14.f, 9.f}}, sf::Color(95, 95, 105), sf::Color(40, 40, 48), 1.f), rs);
        t.draw(rect({12.f, 9.f}, sf::Color(80, 80, 90), {-11.f, 13.f}, 0.f, sf::Color(40, 40, 48), 1.f), rs);
        t.draw(rect({20.f, 3.f}, sf::Color(255, u8(150 + 60 * f), 60), {-8.f, 2.f}), rs);
    }
    RS add(sf::BlendAdd);
    add.transform = rs.transform;
    if (ts < 0.2f) {   // white-hot flash along the blade
        const float k = 1.f - ts / 0.2f;
        t.draw(circ(6.f, sf::Color(255, 140, 50, u8(35 * k)), hit, NONE, 0.f, {1.8f, 0.7f}), add);
        t.draw(circ(3.f, sf::Color(255, 230, 160, u8(90 * k)), hit, NONE, 0.f, {1.8f, 0.6f}), add);
    }
    if (ts < 0.7f) {
        for (unsigned i = 0; i < 9; ++i) {
            unsigned h = (strike * 9u + i) * 2654435761u;
            h ^= h >> 15; h *= 2246822519u; h ^= h >> 13;
            const float r1 = (h & 1023u) / 1023.f, r2 = ((h >> 10) & 1023u) / 1023.f, r3 = ((h >> 20) & 1023u) / 1023.f;
            const float life = 0.35f + 0.35f * r3;
            if (ts > life) continue;
            const sf::Vector2f v(-35.f + 60.f * r1, -55.f + 30.f * r2);
            const sf::Vector2f a(hit.x + v.x * ts, hit.y + v.y * ts + 45.f * ts * ts);
            const sf::Vector2f b(a.x - v.x * 0.03f, a.y - (v.y + 90.f * ts) * 0.03f);
            const float k = 1.f - ts / life;
            t.draw(seg(b, a, 0.9f, sf::Color(255, u8(150 + 100 * k), u8(60 * k), u8(255 * k))), add);
        }
    }
}

void drawMerchant(sf::RenderTarget& t, RS rs, float time) {
    if (const ArtPic* p = g_art.propPic(ART_MERCHANT)) {
        t.draw(circ(22.f, sf::Color(255, 200, 100, 30), {0.f, -10.f}), RS(sf::BlendAdd).transform * rs.transform);
        drawPic(t, *p, rs, {0.f, 0.f}, 1.f, 1.f + std::sin(time * 2.f) * 0.008f);
        return;
    }
    const float bob = std::sin(time * 2.f) * 0.6f;
    rs.transform.translate(0.f, bob);
    const sf::Color cloak(110, 60, 120), dark(50, 25, 60), skin(220, 180, 140);
    // big backpack with pots and scrolls
    t.draw(rect({16.f, 22.f}, sf::Color(120, 85, 50), {-9.f, -2.f}, -8.f, sf::Color(60, 40, 20), 1.f), rs);
    t.draw(circ(4.f, sf::Color(200, 70, 90), {-12.f, -14.f}, sf::Color(90, 20, 30), 1.f), rs);
    t.draw(rect({3.f, 12.f}, sf::Color(230, 220, 190), {-5.f, -15.f}, 15.f), rs);
    t.draw(poly({{-9.f, -6.f}, {9.f, -6.f}, {13.f, 15.f}, {-13.f, 15.f}}, cloak, dark, 1.2f), rs);
    t.draw(rect({22.f, 3.f}, sf::Color(220, 180, 70), {0.f, 6.f}), rs);
    t.draw(circ(3.5f, sf::Color(240, 200, 70), {5.f, 9.f}, sf::Color(140, 100, 30), 1.f), rs);   // coin purse
    t.draw(circ(8.f, skin, {1.f, -10.f}, sf::Color(130, 90, 70), 1.f), rs);
    t.draw(poly({{-9.f, -12.f}, {9.f, -12.f}, {0.f, -26.f}}, cloak, dark, 1.f), rs);
    t.draw(rect({22.f, 3.f}, cloak, {0.f, -12.f}, 0.f, dark, 1.f), rs);
    t.draw(circ(1.2f, sf::Color(30, 30, 30), {2.f, -10.f}), rs);
    t.draw(circ(1.2f, sf::Color(30, 30, 30), {5.5f, -10.f}), rs);
    t.draw(poly({{-2.f, -6.f}, {8.f, -6.f}, {3.f, 1.f}}, sf::Color(200, 200, 205)), rs);   // beard
    // lantern
    const float sw = std::sin(time * 1.5f) * 6.f;
    t.draw(seg({13.f, -2.f}, {13.f + sw * 0.2f, 6.f}, 1.f, sf::Color(80, 80, 80)), rs);
    t.draw(circ(8.f, sf::Color(255, 200, 90, 50), {13.f + sw * 0.3f, 10.f}), rs);
    t.draw(rect({6.f, 8.f}, sf::Color(255, 220, 120), {13.f + sw * 0.3f, 10.f}, sw, sf::Color(70, 60, 40), 1.f), rs);
}

// ---------- Heroes ----------
// Pose of the hero's weapon arm during an action. p runs from 0 to 1.

// Weapon rotation for a swing: wind up, strike through, recover.
float swingAngle(float p, float windup, float follow) {
    if (p < 0.35f) { const float k = p / 0.35f; return windup * (1.f - (1.f - k) * (1.f - k)); }
    if (p < 0.55f) return windup + (follow - windup) * ((p - 0.35f) / 0.2f);
    const float k = (p - 0.55f) / 0.45f;
    return follow * (1.f - k * k * (3.f - 2.f * k));
}

void drawLegs(sf::RenderTarget& t, const RS& rs, float walk, bool moving, sf::Color col) {
    const float s = moving ? std::sin(walk) : 0.f;
    t.draw(rect({4.5f, 8.f}, col, {-4.f, 13.f - std::max(0.f, s) * 2.5f}, s * 12.f, shade(col, -40), 1.f), rs);
    t.draw(rect({4.5f, 8.f}, col, {4.f, 13.f - std::max(0.f, -s) * 2.5f}, -s * 12.f, shade(col, -40), 1.f), rs);
}

RS rotatedAbout(RS rs, sf::Vector2f pivot, float angle) {
    rs.transform.rotate(angle, pivot);
    return rs;
}

// ---------- Painted heroes ----------
bool g_heroAwakened = false;    // draw the golden aura of an awakened hero
bool g_heroSkillPose = false;   // the running pose belongs to a skill (picks the skill picture)
bool g_heroDefeated = false;    // the hero lost: show the painted defeated pose

bool drawHeroArt(sf::RenderTarget& t, const RS& rs, ClassType cls, float walk, bool moving, float time,
                 Pose pose, float pp, const MotionFrame* motion, int skill) {
    if (!g_art.heroPic(cls, HF_IDLE)) return false;
    if (g_heroDefeated) {
        const ArtPic* down = g_heroAwakened ? g_art.awakenedPic(cls, AW_DEFEATED) : nullptr;
        if (!down) down = g_art.heroPic(cls, HF_DEFEATED);
        if (down) {
            drawPic(t, *down, rs);
            return true;
        }
    }
    if (moving) {
        const int sample = static_cast<int>(std::floor(walk * (2 * WALK_FRAMES) / (2.f * PI)));
        const int cycle = (sample % (2 * WALK_FRAMES) + 2 * WALK_FRAMES) % (2 * WALK_FRAMES);
        const int f = cycle / 2;
        const ArtPic* w = cycle % 2 ? g_art.stepPic(cls, f) : nullptr;
        if (!w) w = g_art.walkPic(cls, f);
        if (w) {
            drawPic(t, *w, rs);
            return true;
        }
    }
    int frame = HF_IDLE;
    float push = 0.f;
    float phase = 0.f;
    switch (pose) {
        case Pose::Idle: break;
        case Pose::Hurt:
            frame = HF_HURT;
            phase = pp < 0.16f ? pp / 0.16f : (1.f - pp) / 0.84f;
            break;
        case Pose::Block:
            frame = g_heroSkillPose ? HF_FOCUS : HF_GUARD;
            if (!g_art.heroPic(cls, frame)) frame = g_heroSkillPose ? HF_SKILL : HF_IDLE;
            phase = std::min({1.f, pp / 0.27f, (1.f - pp) / 0.32f});
            push = phase * 3.f;
            break;
        default: {
            frame = g_heroSkillPose || pose == Pose::Heavy ? HF_SKILL : HF_ATTACK;
            const bool otherSkill = (cls == ClassType::Lancer && pose == Pose::Swing) ||
                                    (cls == ClassType::Spellblade && pose == Pose::Cast);
            if (g_heroSkillPose && otherSkill && g_art.heroPic(cls, HF_FOCUS)) frame = HF_FOCUS;
            // Time the painted contact pose around the strike, then unwind
            // through recovery with the continuous body motion below.
            const float contact = pose == Pose::Stab ? 0.44f : pose == Pose::Cast ? 0.59f : 0.48f;
            phase = clamp01(std::min(pp / contact, (1.f - pp) / (0.91f - contact)));
            phase *= phase;
            break;
        }
    }
    if (motion) {
        phase = motion->gesture;
        push = 0.f;
    }
    const ArtPic* p = g_art.heroPic(cls, HF_IDLE);
    if (frame != HF_IDLE) {
        const int sample = static_cast<int>(std::round(clamp01(phase) * (POSE_INBETWEENS + 1)));
        const ArtPic* action = nullptr;
        if (sample == POSE_INBETWEENS + 1) action = g_art.heroPic(cls, frame);
        else if (sample > 0) action = g_art.transitionPic(cls, frame, sample - 1);
        if (!action && phase >= 0.5f) action = g_art.heroPic(cls, frame);
        if (action) p = action;
    }
    if (g_heroAwakened) {
        AwakenedFrame awake = AW_IDLE;
        if (frame != HF_IDLE && phase >= 0.45f) {
            if (pose == Pose::Hurt) awake = AW_HURT;
            else if (g_heroSkillPose && skill >= 0) awake = skill == 1 ? AW_SKILL2 : AW_SKILL;
            else if (pose == Pose::Block) awake = AW_GUARD;
            else awake = AW_ATTACK;
        }
        if (const auto* painted = g_art.awakenedPic(cls, awake)) p = painted;
    }
    // Subtle breathing and continuous motion between the painted frames.
    float sy = 1.f + std::sin(time * 2.5f) * 0.012f;
    float sx = 1.f;
    if (!motion && (pose == Pose::Heavy || pose == Pose::Swing || pose == Pose::Stab)) {
        push += swingAngle(pp, -2.f, pose == Pose::Stab ? 7.f : 4.f);
        const float flex = std::sin(pp * PI);
        sx += 0.06f * flex;
        sy -= 0.04f * flex;
    } else if (!motion && (pose == Pose::Cast || pose == Pose::Shoot)) {
        const float lift = std::sin(pp * PI);
        sy += 0.035f * lift;
        push -= 2.f * lift;
    }
    drawPic(t, *p, rs, {push, 0.f}, sx, sy);
    return true;
}

void drawHeroSprite(sf::RenderTarget& t, RS rs, ClassType cls, float walk, bool moving, float time,
                    bool raging = false, Pose pose = Pose::Idle, float pp = 0.f, int skill = -1) {
    const float bob = moving ? -std::fabs(std::sin(walk)) * 2.f : std::sin(time * 2.f) * 0.6f;
    rs.transform.translate(0.f, bob);
    if (pose == Pose::Hurt) rs.transform.rotate(-12.f * std::sin(pp * PI), {0.f, 16.f});
    MotionFrame motion;
    const bool useSkillMotion = g_heroSkillPose && pose != Pose::Idle && skill >= 0;
    if (useSkillMotion) {
        motion = sampleMotion(heroSkillMotion(cls, skill), pp);
        rs.transform.translate(motion.x, motion.y).rotate(motion.angle, {0.f, 16.f})
                    .scale(1.f + motion.stretch, 1.f - motion.stretch * 0.6f, 0.f, 16.f);
    } else if (pose == Pose::Heavy || pose == Pose::Swing) {
        rs.transform.rotate(swingAngle(pp, -7.f, 10.f), {0.f, 16.f});
    }
    if (raging) {
        const float p = std::sin(time * 8.f);
        t.draw(circ(20.f + p * 2.f, sf::Color(255, 40, 30, 60), {0.f, 0.f}), rs);
    }
    if (g_heroAwakened) {
        const float aura = !moving && g_art.awakenedPic(cls, AW_IDLE) ? 0.35f : 1.f;
        const float p = 0.5f + 0.5f * std::sin(time * 3.f);
        RS glow = rs;
        glow.blendMode = sf::BlendAdd;
        t.draw(circ(24.f + 3.f * p, sf::Color(255, 200, 80, u8((40 + 25 * p) * g_alpha * aura)), {0.f, 0.f}, NONE, 0.f, {0.8f, 1.1f}), glow);
        t.draw(circ(15.f, sf::Color(255, 235, 150, u8((40 + 20 * p) * g_alpha * aura)), {0.f, 0.f}, NONE, 0.f, {0.8f, 1.1f}), glow);
    }
    if (drawHeroArt(t, rs, cls, walk, moving, time, pose, pp, useSkillMotion ? &motion : nullptr, skill)) return;
    float swing = 0.f;
    if (pose == Pose::Swing) swing = swingAngle(pp, -70.f, 105.f);
    if (pose == Pose::Heavy) swing = swingAngle(pp, -120.f, 135.f);
    const float block = pose == Pose::Block ? std::sin(std::min(1.f, pp * 2.f) * PI * 0.5f) : 0.f;
    const float cast = pose == Pose::Cast ? std::sin(pp * PI) : 0.f;
    const float stab = pose == Pose::Stab ? std::sin(pp * PI) : 0.f;

    switch (cls) {
        case ClassType::Swordsman: {
            const sf::Color blue(70, 130, 220), dark(25, 50, 100), steel(185, 190, 205), steelDark(80, 85, 100);
            t.draw(poly({{-7.f, -6.f}, {7.f, -6.f}, {11.f, 14.f}, {-11.f, 14.f}}, sf::Color(40, 60, 140), dark, 1.f), rs);
            drawLegs(t, rs, walk, moving, sf::Color(70, 70, 90));
            t.draw(circ(11.f, blue, {0.f, 3.f}, dark, 1.5f, {1.f, 1.05f}), rs);
            t.draw(rect({18.f, 3.f}, sf::Color(90, 60, 30), {0.f, 8.f}), rs);
            t.draw(rect({3.f, 3.f}, sf::Color(230, 190, 70), {0.f, 8.f}), rs);
            RS sh = rs;
            sh.transform.translate(block * 16.f, -block * 3.f);
            t.draw(poly({{-18.f, -6.f}, {-7.f, -6.f}, {-7.f, 4.f}, {-12.5f, 11.f}, {-18.f, 4.f}}, steel, steelDark, 1.2f), sh);
            t.draw(rect({1.8f, 9.f}, blue, {-12.5f, 1.f}), sh);
            t.draw(rect({7.f, 1.8f}, blue, {-12.5f, -1.f}), sh);
            const RS w = rotatedAbout(rs, {9.f, 4.f}, swing);
            if (pose == Pose::Heavy && pp > 0.2f && pp < 0.6f)
                t.draw(rect({7.f, 25.f}, sf::Color(140, 200, 255, 110), {15.f, -8.f}, 25.f), w);
            t.draw(rect({3.f, 21.f}, sf::Color(225, 225, 240), {15.f, -8.f}, 25.f, sf::Color(90, 90, 110), 0.8f), w);
            t.draw(rect({9.f, 2.5f}, sf::Color(220, 175, 60), {10.5f, 1.f}, 25.f), w);
            t.draw(rect({2.5f, 5.f}, sf::Color(90, 60, 30), {9.f, 4.f}, 25.f), w);
            t.draw(circ(8.5f, steel, {0.f, -10.f}, steelDark, 1.3f), rs);
            t.draw(rect({11.f, 2.2f}, sf::Color(20, 20, 30), {1.5f, -10.f}), rs);
            t.draw(rect({1.5f, 6.f}, sf::Color(20, 20, 30), {3.f, -8.f}), rs);
            t.draw(poly({{-2.f, -18.f}, {2.f, -18.f}, {-8.f, -25.f}}, sf::Color(210, 40, 40)), rs);
            break;
        }
        case ClassType::Archer: {
            const sf::Color green(80, 170, 90), dark(30, 80, 40), cloak(50, 110, 60), brown(120, 80, 40);
            t.draw(rect({5.f, 15.f}, brown, {-7.f, -2.f}, -25.f, sf::Color(60, 40, 20), 1.f), rs);
            for (float x : {-11.f, -9.f, -7.f})
                t.draw(poly({{x, -10.f}, {x + 2.f, -10.f}, {x + 1.f, -14.f}}, sf::Color(235, 235, 235)), rs);
            drawLegs(t, rs, walk, moving, sf::Color(75, 62, 42));
            t.draw(poly({{-9.f, -6.f}, {9.f, -6.f}, {12.f, 15.f}, {-12.f, 15.f}}, cloak, dark, 1.2f), rs);
            t.draw(circ(8.5f, green, {0.f, 3.f}, dark, 1.2f), rs);
            t.draw(rect({16.f, 2.5f}, brown, {0.f, 7.f}), rs);
            t.draw(poly({{-6.f, -14.f}, {4.f, -17.f}, {-12.f, -20.f}}, cloak, dark, 1.f), rs);
            t.draw(circ(9.f, cloak, {0.f, -10.f}, dark, 1.3f), rs);
            t.draw(circ(5.5f, sf::Color(35, 28, 28), {2.f, -9.f}), rs);
            t.draw(circ(1.2f, sf::Color(240, 240, 200), {1.f, -9.5f}), rs);
            t.draw(circ(1.2f, sf::Color(240, 240, 200), {4.5f, -9.5f}), rs);
            // bow; when shooting the string is drawn back, then released
            const float draw = pose == Pose::Shoot ? (pp < 0.5f ? std::sin(pp / 0.5f * PI * 0.5f) : std::max(0.f, 1.f - (pp - 0.5f) * 8.f)) : 0.f;
            const bool nocked = pose != Pose::Shoot || pp < 0.5f;
            const sf::Vector2f bc(6.f, 1.f);
            sf::Vector2f prev;
            for (int i = 0; i <= 8; ++i) {
                const float a = (-70.f + 140.f * i / 8.f) * PI / 180.f;
                const sf::Vector2f p = bc + sf::Vector2f(std::cos(a) * (11.f + draw * 2.f), std::sin(a) * 15.f);
                if (i > 0) t.draw(seg(prev, p, 2.6f, brown), rs);
                prev = p;
            }
            const sf::Vector2f top = bc + sf::Vector2f(std::cos(-70.f * PI / 180.f) * (11.f + draw * 2.f), -std::sin(70.f * PI / 180.f) * 15.f);
            const sf::Vector2f bot(top.x, -top.y + 2.f * bc.y);
            const sf::Vector2f pull(top.x - draw * 10.f, bc.y);
            t.draw(seg(top, pull, 0.8f, sf::Color(240, 240, 240)), rs);
            t.draw(seg(pull, bot, 0.8f, sf::Color(240, 240, 240)), rs);
            if (nocked) {
                const float ax = 12.f - draw * 10.f;
                t.draw(rect({15.f, 1.3f}, sf::Color(210, 190, 150), {ax, 1.f}), rs);
                t.draw(poly({{ax + 7.f, -1.f}, {ax + 11.f, 1.f}, {ax + 7.f, 3.f}}, sf::Color(200, 200, 210)), rs);
            }
            break;
        }
        case ClassType::Berserker: {
            const sf::Color skin(220, 165, 125), skinDark(130, 80, 60), fur(115, 75, 45), steel(165, 165, 180);
            drawLegs(t, rs, walk, moving, sf::Color(85, 55, 38));
            t.draw(circ(4.5f, skin, {-11.f, 4.f}, skinDark, 1.f), rs);
            t.draw(circ(11.5f, skin, {0.f, 3.f}, skinDark, 1.3f), rs);
            t.draw(poly({{-11.f, -3.f}, {-3.f, -4.f}, {-3.f, 13.f}, {-10.f, 12.f}}, fur), rs);
            t.draw(poly({{11.f, -3.f}, {3.f, -4.f}, {3.f, 13.f}, {10.f, 12.f}}, fur), rs);
            t.draw(rect({20.f, 3.f}, sf::Color(170, 40, 30), {0.f, 9.f}), rs);
            t.draw(seg({-2.f, -1.f}, {2.f, 5.f}, 1.5f, sf::Color(170, 40, 30)), rs);
            t.draw(circ(8.f, skin, {0.f, -10.f}, skinDark, 1.2f), rs);
            t.draw(poly({{-6.f, -8.f}, {6.f, -8.f}, {0.f, 1.f}}, sf::Color(205, 115, 40)), rs);
            t.draw(rect({9.f, 1.5f}, sf::Color(190, 40, 30), {1.f, -11.5f}), rs);
            t.draw(circ(1.2f, sf::Color::Black, {-1.5f, -11.5f}), rs);
            t.draw(circ(1.2f, sf::Color::Black, {3.5f, -11.5f}), rs);
            t.draw(circ(8.5f, steel, {0.f, -14.f}, sf::Color(80, 80, 95), 1.f, {1.f, 0.6f}), rs);
            t.draw(poly({{-7.f, -16.f}, {-16.f, -26.f}, {-4.f, -19.f}}, sf::Color(235, 225, 200), sf::Color(120, 110, 90), 0.8f), rs);
            t.draw(poly({{7.f, -16.f}, {16.f, -26.f}, {4.f, -19.f}}, sf::Color(235, 225, 200), sf::Color(120, 110, 90), 0.8f), rs);
            // axe, swung around the hand
            const RS w = rotatedAbout(rs, {11.f, 5.f}, swing);
            if (pose == Pose::Heavy && pp > 0.25f && pp < 0.6f)
                t.draw(circ(14.f, sf::Color(255, 80, 40, 90), {23.f, -17.f}), w);
            t.draw(rect({3.f, 30.f}, sf::Color(110, 75, 40), {15.f, -3.f}, 15.f, sf::Color(60, 40, 20), 1.f), w);
            t.draw(poly({{16.f, -19.f}, {27.f, -24.f}, {29.f, -11.f}, {19.f, -11.f}}, steel, sf::Color(70, 70, 85), 1.f), w);
            t.draw(seg({27.f, -23.f}, {29.f, -12.f}, 1.2f, sf::Color(240, 240, 250)), w);
            t.draw(circ(4.5f, skin, {11.f, 5.f}, skinDark, 1.f), rs);
            break;
        }
        case ClassType::Mage: {
            const sf::Color robe(90, 70, 200), dark(35, 25, 90), trim(230, 200, 90), skin(235, 200, 170);
            const float pulse = 0.5f + 0.5f * std::sin(time * 4.f);
            drawLegs(t, rs, walk, moving, sf::Color(60, 50, 110));
            t.draw(poly({{-7.f, -6.f}, {7.f, -6.f}, {13.f, 16.f}, {-13.f, 16.f}}, robe, dark, 1.2f), rs);
            t.draw(rect({26.f, 2.5f}, trim, {0.f, 15.f}), rs);
            t.draw(rect({2.5f, 20.f}, trim, {0.f, 5.f}), rs);
            t.draw(rect({16.f, 2.5f}, sf::Color(120, 60, 40), {0.f, 6.f}), rs);
            t.draw(circ(7.5f, skin, {0.f, -9.f}, sf::Color(130, 90, 70), 1.f), rs);
            t.draw(poly({{-5.f, -5.f}, {5.f, -5.f}, {0.f, 6.f}}, sf::Color(225, 225, 230)), rs);
            t.draw(circ(1.2f, sf::Color(30, 30, 60), {1.f, -10.f}), rs);
            t.draw(circ(1.2f, sf::Color(30, 30, 60), {4.5f, -10.f}), rs);
            t.draw(rect({22.f, 3.5f}, robe, {0.f, -15.f}, 0.f, dark, 1.f), rs);
            t.draw(poly({{-8.f, -16.f}, {8.f, -16.f}, {-4.f, -34.f}}, robe, dark, 1.f), rs);
            t.draw(circ(1.5f, trim, {-1.f, -22.f}), rs);
            t.draw(circ(1.f, trim, {2.f, -18.5f}), rs);
            // staff, raised forward while casting
            const RS w = rotatedAbout(rs, {12.f, 4.f}, 30.f * cast + swing * 0.4f);
            t.draw(rect({2.5f, 36.f}, sf::Color(110, 75, 45), {14.f, 0.f}, 0.f, sf::Color(60, 40, 20), 0.8f), w);
            t.draw(circ(7.f + pulse * 2.f + cast * 9.f, sf::Color(120, 180, 255, u8(60 + cast * 80)), {14.f, -20.f}), w);
            t.draw(circ(4.f + cast * 1.5f, sf::Color(150, 210, 255), {14.f, -20.f}, sf::Color(60, 90, 200), 1.f), w);
            t.draw(circ(1.3f, sf::Color::White, {13.f, -21.5f}), w);
            t.draw(circ(4.f, skin, {12.f, 4.f}, sf::Color(130, 90, 70), 0.8f), rs);
            break;
        }
        case ClassType::Rogue: {
            const sf::Color leather(60, 60, 75), dark(25, 25, 35), hood(45, 45, 60), skin(220, 180, 150);
            drawLegs(t, rs, walk, moving, sf::Color(50, 45, 55));
            t.draw(poly({{-8.f, -5.f}, {8.f, -5.f}, {11.f, 14.f}, {-11.f, 14.f}}, sf::Color(70, 30, 40), dark, 1.f), rs);   // cape
            t.draw(circ(9.f, leather, {0.f, 3.f}, dark, 1.2f), rs);
            t.draw(seg({-7.f, -3.f}, {6.f, 9.f}, 2.f, sf::Color(110, 80, 50)), rs);            // strap
            for (float y : {0.f, 4.f}) t.draw(rect({2.f, 3.f}, sf::Color(180, 180, 190), {-3.f + y * 0.9f, y}, 40.f), rs);
            t.draw(rect({16.f, 2.5f}, sf::Color(110, 80, 50), {0.f, 8.f}), rs);
            // off-hand dagger, held backwards
            const RS off = rotatedAbout(rs, {-9.f, 5.f}, -stab * 40.f);
            t.draw(rect({2.f, 12.f}, sf::Color(200, 205, 215), {-11.f, 9.f}, 20.f, sf::Color(90, 90, 100), 0.6f), off);
            t.draw(circ(3.5f, skin, {-9.f, 5.f}, sf::Color(130, 90, 70), 0.8f), rs);
            t.draw(circ(8.5f, hood, {0.f, -10.f}, dark, 1.2f), rs);
            t.draw(poly({{-8.f, -13.f}, {2.f, -20.f}, {-13.f, -18.f}}, hood, dark, 1.f), rs);
            t.draw(circ(5.f, skin, {2.5f, -9.f}), rs);
            t.draw(rect({9.f, 4.f}, sf::Color(30, 30, 40), {3.f, -6.f}), rs);                 // mask
            t.draw(circ(1.1f, sf::Color(30, 30, 30), {2.f, -10.f}), rs);
            t.draw(circ(1.1f, sf::Color(30, 30, 30), {5.f, -10.f}), rs);
            // main dagger, thrust forward when stabbing
            RS w = rs;
            w.transform.translate(stab * 12.f, -stab * 2.f).rotate(swing * 0.6f, {10.f, 4.f});
            t.draw(poly({{12.f, 3.f}, {24.f, 1.5f}, {12.f, 0.f}}, sf::Color(215, 220, 230), sf::Color(100, 100, 110), 0.6f), w);
            t.draw(rect({2.f, 7.f}, sf::Color(90, 60, 30), {11.f, 1.5f}), w);
            if (pose == Pose::Stab && pp > 0.3f && pp < 0.7f)
                t.draw(seg({14.f, 1.5f}, {30.f, 1.5f}, 3.f, sf::Color(255, 255, 255, 120)), w);
            t.draw(circ(3.5f, skin, {10.f + stab * 12.f, 4.f}, sf::Color(130, 90, 70), 0.8f), rs);
            break;
        }
        case ClassType::Paladin: {
            const sf::Color white(225, 225, 235), gold(225, 185, 70), dark(90, 90, 110), cloth(240, 240, 245);
            t.draw(poly({{-7.f, -6.f}, {7.f, -6.f}, {12.f, 15.f}, {-12.f, 15.f}}, sf::Color(180, 40, 50), sf::Color(90, 20, 25), 1.f), rs);
            drawLegs(t, rs, walk, moving, sf::Color(170, 170, 185));
            t.draw(circ(11.f, white, {0.f, 3.f}, dark, 1.5f, {1.f, 1.05f}), rs);
            t.draw(rect({8.f, 2.f}, gold, {0.f, 2.f}), rs);
            t.draw(rect({2.f, 9.f}, gold, {0.f, 3.f}), rs);
            t.draw(rect({18.f, 3.f}, sf::Color(120, 90, 50), {0.f, 9.f}), rs);
            // round shield with a sun
            RS sh = rs;
            sh.transform.translate(block * 16.f, -block * 3.f);
            t.draw(circ(9.f, cloth, {-12.f, 2.f}, gold, 1.5f), sh);
            t.draw(circ(3.5f, gold, {-12.f, 2.f}), sh);
            for (int k = 0; k < 8; ++k) {
                const float a = k * PI / 4.f;
                t.draw(seg({-12.f + std::cos(a) * 4.f, 2.f + std::sin(a) * 4.f}, {-12.f + std::cos(a) * 7.f, 2.f + std::sin(a) * 7.f}, 1.f, gold), sh);
            }
            // mace
            const RS w = rotatedAbout(rs, {10.f, 4.f}, swing - 15.f * cast);
            if (cast > 0.1f || (pose == Pose::Heavy && pp > 0.2f && pp < 0.6f))
                t.draw(circ(10.f, sf::Color(255, 240, 150, 110), {17.f, -16.f}), w);
            t.draw(rect({3.f, 24.f}, sf::Color(120, 85, 45), {13.f, -5.f}, 15.f, sf::Color(60, 40, 20), 0.8f), w);
            t.draw(circ(5.f, gold, {16.5f, -16.f}, sf::Color(140, 100, 30), 1.f), w);
            for (int k = 0; k < 4; ++k) {
                const float a = k * PI / 2.f + 0.4f;
                t.draw(poly({{16.5f + std::cos(a) * 4.f, -16.f + std::sin(a) * 4.f}, {16.5f + std::cos(a + 0.4f) * 8.f, -16.f + std::sin(a + 0.4f) * 8.f},
                             {16.5f + std::cos(a + 0.8f) * 4.f, -16.f + std::sin(a + 0.8f) * 4.f}}, gold), w);
            }
            t.draw(circ(4.f, white, {10.f, 4.f}, dark, 1.f), rs);
            // helmet with plume
            t.draw(circ(8.5f, white, {0.f, -10.f}, dark, 1.3f), rs);
            t.draw(rect({3.f, 10.f}, sf::Color(30, 30, 40), {4.f, -9.f}), rs);
            t.draw(rect({10.f, 2.f}, sf::Color(30, 30, 40), {3.f, -11.f}), rs);
            t.draw(rect({11.f, 2.f}, gold, {0.f, -17.f}), rs);
            t.draw(poly({{-1.f, -18.f}, {3.f, -18.f}, {-6.f, -28.f}, {-9.f, -24.f}}, sf::Color(230, 50, 50)), rs);
            break;
        }
        case ClassType::Samurai:
        case ClassType::Lancer:
        case ClassType::Spellblade: {
            const bool samurai = cls == ClassType::Samurai;
            const bool lancer = cls == ClassType::Lancer;
            const sf::Color dye = CLASSES[static_cast<int>(cls)].color;
            const sf::Color outline(30, 30, 43), steel(197, 211, 224), skin(213, 163, 119);
            const float stride = moving ? std::sin(walk) : 0.f;
            if (!samurai)
                t.draw(poly({{-8.f, -8.f}, {-3.f, -5.f}, {-9.f + stride * 4.f, 16.f}, {-16.f + stride * 4.f, 12.f}},
                            shade(dye, -65), outline, 1.f), rs);
            drawLegs(t, rs, walk, moving, shade(dye, -85));
            t.draw(poly({{-8.f, -7.f}, {7.f, -7.f}, {10.f, 9.f}, {6.f, 13.f}, {-10.f, 13.f}},
                        shade(dye, -34), outline, 1.3f), rs);
            if (samurai) {
                for (float y : {-3.f, 1.f, 5.f, 9.f})
                    t.draw(rect({17.f + 0.35f * y, 3.f}, dye, {-1.f, y}, 0.f, outline, 0.7f), rs);
            } else {
                t.draw(poly({{-7.f, -6.f}, {7.f, -6.f}, {6.f, 4.f}, {0.f, 8.f}, {-6.f, 5.f}},
                            lancer ? steel : dye, outline, 1.f), rs);
                if (!lancer) t.draw(rect({4.f, 4.f}, sf::Color(192, 237, 255), {1.f, 1.f}, 45.f), rs);
            }
            t.draw(rect({17.f, 2.5f}, outline, {0.f, 8.f}), rs);
            t.draw(circ(7.f, skin, {1.5f, -11.f}, outline, 1.f), rs);
            if (samurai) {
                t.draw(poly({{-11.f, -9.f}, {-7.f, -19.f}, {4.f, -21.f}, {8.f, -16.f}, {8.f, -12.f}, {-7.f, -12.f}},
                            shade(dye, -28), outline, 1.f), rs);
                t.draw(poly({{-2.f, -18.f}, {-6.f, -24.f}, {2.f, -21.f}, {7.f, -24.f}, {5.f, -17.f}},
                            sf::Color(245, 204, 112), outline, 0.7f), rs);
            } else if (lancer) {
                t.draw(poly({{-8.f, -10.f}, {-9.f, -16.f}, {-3.f, -21.f}, {6.f, -19.f}, {10.f, -13.f}, {3.f, -12.f}},
                            steel, outline, 1.f), rs);
                t.draw(rect({9.f, 2.f}, outline, {5.f, -13.f}), rs);
                t.draw(poly({{-4.f, -20.f}, {-13.f, -25.f}, {-14.f, -19.f}, {-6.f, -17.f}}, dye), rs);
            } else {
                t.draw(poly({{-8.f, -6.f}, {-10.f, -13.f}, {-3.f, -23.f}, {9.f, -17.f}, {6.f, -13.f}, {-4.f, -14.f}},
                            shade(dye, -55), outline, 1.1f), rs);
                t.draw(seg({-7.f, -9.f}, {-4.f, -15.f}, 1.4f, dye), rs);
            }
            t.draw(rect({1.6f, 1.6f}, outline, {6.f, -11.f}), rs);
            RS weapon = rs;
            weapon.transform.translate(stab * 13.f + stride * 1.7f, -cast * 5.f)
                            .rotate(swing - block * 75.f - cast * 20.f, {9.f, 3.f});
            if (lancer) {
                t.draw(seg({-20.f, 11.f}, {28.f, -3.f}, 2.7f, sf::Color(123, 85, 58)), weapon);
                t.draw(poly({{22.f, -5.f}, {38.f, -7.f}, {26.f, 1.f}}, steel, outline, 0.9f), weapon);
                t.draw(seg({25.f, -3.f}, {34.f, -6.f}, 0.9f, sf::Color::White), weapon);
            } else {
                const sf::Color edge = samurai ? steel : sf::Color(173, 224, 255);
                if (samurai)
                    t.draw(poly({{10.f, 2.f}, {13.f, 3.f}, {26.f, -8.f}, {32.f, -17.f}, {27.f, -15.f}},
                                edge, outline, 0.8f), weapon);
                else {
                    t.draw(poly({{10.f, 1.f}, {13.f, 4.f}, {30.f, -10.f}, {32.f, -16.f}, {25.f, -14.f}},
                                edge, outline, 0.9f), weapon);
                    t.draw(seg({14.f, 0.f}, {27.f, -12.f}, 1.f, dye), weapon);
                    if (g_heroSkillPose && pose != Pose::Idle)
                        t.draw(circ(9.f, alpha(dye, 0.35f * std::sin(pp * PI)), {25.f, -10.f}), weapon);
                }
                t.draw(seg({8.f, -1.f}, {14.f, 5.f}, 2.f, sf::Color(228, 186, 104)), weapon);
            }
            t.draw(circ(3.f, shade(dye, -12), {9.f, 3.f}, outline, 0.8f), weapon);
            break;
        }
        case ClassType::MartialArtist:
        case ClassType::Necromancer:
        case ClassType::Runesmith:
            drawHeroSprite(t, rs, cls == ClassType::Necromancer ? ClassType::Mage : ClassType::Swordsman,
                           walk, moving, time, false, pose, pp);
            break;
        case ClassType::Count:
            break;
    }
}
