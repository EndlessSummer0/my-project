// util.hpp - constants, random numbers, colours, shape and text helpers.
#pragma once
#include <limits>
#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <deque>
#include <fstream>
#include <functional>
#include <initializer_list>
#include <iostream>
#include <map>
#include <random>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#if defined(__has_include)
#  if __has_include("../font_data.hpp")
#    include "../font_data.hpp"
#    define DUNGEON_EMBED_FONT
#  endif
#endif

// ---------- Layout ----------
constexpr int   TILE   = 40;
constexpr int   MAP_W  = 20;
constexpr int   MAP_H  = 9;
constexpr int   DOOR_Y = MAP_H / 2;
constexpr int   HUD_H  = 160;
constexpr int   WIN_W  = MAP_W * TILE;
constexpr int   WIN_H  = MAP_H * TILE + HUD_H;
constexpr float STAGE_H = static_cast<float>(MAP_H * TILE);

constexpr float PI = 3.14159265f;

constexpr float PLAYER_R          = 12.f;
constexpr float ENEMY_R           = 14.f;
constexpr float PLAYER_SPEED      = 170.f;
constexpr float ENEMY_SPEED       = 45.f;
constexpr float ENEMY_CHASE_SPEED = 72.f;
constexpr float AGGRO_RANGE       = 3.2f * TILE;
constexpr float ENEMY_TURN_DELAY  = 0.8f;
constexpr float BATTLE_INTRO_TIME = 0.55f;
constexpr std::size_t MAX_LOG     = 5;
constexpr std::size_t MAX_PARTICLES = 700;
constexpr int LIGHT_SCALE = 4;
constexpr float BG_SCALE = 1.5f;               // supersample the procedural floor and wall textures

const sf::Vector2f HERO_STAGE_POS(210.f, 250.f);
constexpr float STAGE_SCALE = 3.f;

// ---------- Random ----------
std::mt19937 rng{std::random_device{}()};
int   randInt(int lo, int hi)       { return std::uniform_int_distribution<int>(lo, hi)(rng); }
float randFloat(float lo, float hi) { return std::uniform_real_distribution<float>(lo, hi)(rng); }
bool  chance(int pct)               { return randInt(1, 100) <= pct; }

int dmgTo(float atk, int def) { return std::max(1, static_cast<int>(atk) - def + randInt(-2, 2)); }

// ---------- Math / colour helpers ----------
float length(sf::Vector2f v) { return std::sqrt(v.x * v.x + v.y * v.y); }

sf::Vector2f normalized(sf::Vector2f v) {
    const float l = length(v);
    return l > 0.0001f ? sf::Vector2f(v.x / l, v.y / l) : sf::Vector2f(0.f, 0.f);
}

float clamp01(float v) { return std::clamp(v, 0.f, 1.f); }

sf::Uint8 u8(float v) { return static_cast<sf::Uint8>(std::clamp(v, 0.f, 255.f)); }

sf::Color lerpColor(sf::Color a, sf::Color b, float t) {
    return sf::Color(u8(a.r + (b.r - a.r) * t), u8(a.g + (b.g - a.g) * t),
                     u8(a.b + (b.b - a.b) * t), u8(a.a + (b.a - a.a) * t));
}

sf::Color shade(sf::Color c, int d) {
    return sf::Color(u8(c.r + d), u8(c.g + d), u8(c.b + d), c.a);
}

sf::Color alpha(sf::Color c, float a) { c.a = u8(a * 255.f); return c; }

// ---------- Font ----------
sf::Font font;

bool loadFont() {
#ifdef DUNGEON_EMBED_FONT
    // The font is compiled into the program (see font_data.hpp), so no font file is needed.
    if (font.loadFromMemory(FONT_DATA, sizeof(FONT_DATA))) return true;
#endif
    const char* paths[] = {
        "font.ttf",
        "font.otf",
        "arial.ttf",
        "C:/Windows/Fonts/arial.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
        "/System/Library/Fonts/Supplemental/Arial.ttf",
        "/Library/Fonts/Arial.ttf",
    };
    for (const char* p : paths)
        if (font.loadFromFile(p)) return true;
    return false;
}

// ---------- Shape helpers ----------
// Global modifiers used for hit flashes and fade-outs of sprites.
float g_flash = 0.f;   // 0..1, tints shapes towards white
float g_alpha = 1.f;   // 0..1, fades shapes out

sf::Color tint(sf::Color c) {
    if (g_flash > 0.f) c = lerpColor(c, sf::Color(255, 255, 255, c.a), clamp01(g_flash));
    c.a = u8(c.a * g_alpha);
    return c;
}

const sf::Color NONE = sf::Color::Transparent;
using RS = sf::RenderStates;

sf::CircleShape circ(float r, sf::Color fill, sf::Vector2f c, sf::Color outline = NONE,
                     float thick = 0.f, sf::Vector2f scale = {1.f, 1.f}) {
    sf::CircleShape s(r, r > 10.f ? 32 : 18);
    s.setOrigin(r, r);
    s.setPosition(c);
    s.setScale(scale);
    s.setFillColor(tint(fill));
    if (thick > 0.f) {
        s.setOutlineThickness(thick);
        s.setOutlineColor(tint(outline));
    }
    return s;
}

sf::RectangleShape rect(sf::Vector2f size, sf::Color fill, sf::Vector2f c, float rot = 0.f,
                        sf::Color outline = NONE, float thick = 0.f) {
    sf::RectangleShape s(size);
    s.setOrigin(size.x / 2.f, size.y / 2.f);
    s.setPosition(c);
    s.setRotation(rot);
    s.setFillColor(tint(fill));
    if (thick > 0.f) {
        s.setOutlineThickness(thick);
        s.setOutlineColor(tint(outline));
    }
    return s;
}

sf::ConvexShape poly(std::initializer_list<sf::Vector2f> pts, sf::Color fill,
                     sf::Color outline = NONE, float thick = 0.f) {
    sf::ConvexShape s(pts.size());
    std::size_t i = 0;
    for (const sf::Vector2f& p : pts) s.setPoint(i++, p);
    s.setFillColor(tint(fill));
    if (thick > 0.f) {
        s.setOutlineThickness(thick);
        s.setOutlineColor(tint(outline));
    }
    return s;
}

// A thick line from a to b.
sf::RectangleShape seg(sf::Vector2f a, sf::Vector2f b, float thick, sf::Color col) {
    const sf::Vector2f d = b - a;
    sf::RectangleShape s(sf::Vector2f(length(d), thick));
    s.setOrigin(0.f, thick / 2.f);
    s.setPosition(a);
    s.setRotation(std::atan2(d.y, d.x) * 180.f / PI);
    s.setFillColor(tint(col));
    return s;
}

// ---------- Batched soft sprites ----------
// Lights and particles are drawn as textured quads that share one small
// texture, so hundreds of them cost a single draw call instead of one each.
constexpr float DOT_SIZE = 64.f;
// The textures are owned by Game (globals holding GPU resources can crash at
// program exit); these pointers just let the helpers below reach them.
const sf::Texture* g_softDot = nullptr;   // white, alpha falls off smoothly from the centre
const sf::Texture* g_hardDot = nullptr;   // white, crisp anti-aliased circle

void createDotTextures(sf::Texture& softTex, sf::Texture& hardTex) {
    const unsigned n = static_cast<unsigned>(DOT_SIZE);
    sf::Image soft, hard;
    soft.create(n, n, sf::Color::Transparent);
    hard.create(n, n, sf::Color::Transparent);
    for (unsigned y = 0; y < n; ++y) {
        for (unsigned x = 0; x < n; ++x) {
            const float dx = (x + 0.5f) / n * 2.f - 1.f, dy = (y + 0.5f) / n * 2.f - 1.f;
            const float d = std::sqrt(dx * dx + dy * dy);
            const float f = clamp01(1.f - d);
            soft.setPixel(x, y, sf::Color(255, 255, 255, u8(255.f * f * f)));
            hard.setPixel(x, y, sf::Color(255, 255, 255, u8(255.f * clamp01((1.f - d) * n / 2.f))));
        }
    }
    softTex.loadFromImage(soft);
    hardTex.loadFromImage(hard);
    softTex.setSmooth(true);
    hardTex.setSmooth(true);
    g_softDot = &softTex;
    g_hardDot = &hardTex;
}

// Appends a quad of radius r centred on c, textured with a whole dot texture.
void pushDot(sf::VertexArray& va, sf::Vector2f c, float r, sf::Color col) {
    va.append(sf::Vertex(c + sf::Vector2f(-r, -r), col, {0.f, 0.f}));
    va.append(sf::Vertex(c + sf::Vector2f(r, -r), col, {DOT_SIZE, 0.f}));
    va.append(sf::Vertex(c + sf::Vector2f(r, r), col, {DOT_SIZE, DOT_SIZE}));
    va.append(sf::Vertex(c + sf::Vector2f(-r, r), col, {0.f, DOT_SIZE}));
}

sf::VertexArray g_lightBatch(sf::Quads);

// Queues a soft radial light; flushLights draws all queued lights at once.
void addLight(sf::RenderTarget&, sf::Vector2f c, float r, sf::Color col) {
    col.a = 255;
    pushDot(g_lightBatch, c, r, col);
}

void flushLights(sf::RenderTarget& t) {
    RS rs(sf::BlendAdd);
    rs.texture = g_softDot;
    t.draw(g_lightBatch, rs);
    g_lightBatch.clear();
}

// Vertical gradient rectangle.
void gradientRect(sf::RenderTarget& t, sf::FloatRect r, sf::Color top, sf::Color bottom) {
    sf::VertexArray va(sf::Quads, 4);
    va[0] = sf::Vertex({r.left, r.top}, top);
    va[1] = sf::Vertex({r.left + r.width, r.top}, top);
    va[2] = sf::Vertex({r.left + r.width, r.top + r.height}, bottom);
    va[3] = sf::Vertex({r.left, r.top + r.height}, bottom);
    t.draw(va);
}

// Horizontal gradient rectangle.
void hGradientRect(sf::RenderTarget& t, sf::FloatRect r, sf::Color left, sf::Color right) {
    sf::VertexArray va(sf::Quads, 4);
    va[0] = sf::Vertex({r.left, r.top}, left);
    va[1] = sf::Vertex({r.left + r.width, r.top}, right);
    va[2] = sf::Vertex({r.left + r.width, r.top + r.height}, right);
    va[3] = sf::Vertex({r.left, r.top + r.height}, left);
    t.draw(va);
}

// ---------- Text and UI helpers ----------
// All strings are UTF-8 (needed for accents in the translations).
sf::String U(const std::string& s) { return sf::String::fromUtf8(s.begin(), s.end()); }

// The game is laid out at 800x520 and scaled up to fill the screen. Text is
// rasterised at the real screen size (then scaled back down) so it stays sharp.
float g_textScale = 1.f;

// Width of a text in game units. Measured at the same pixel size the text is drawn
// at (so no extra glyphs are made) and remembered, because the menus ask for the
// same widths every frame.
float textWidth(const std::string& s, unsigned size) {
    static std::unordered_map<std::string, float> cache;
    static float cacheScale = 0.f;
    if (cacheScale != g_textScale || cache.size() > 6000) {
        cache.clear();
        cacheScale = g_textScale;
    }
    std::string key;
    key.reserve(s.size() + 4);
    key += static_cast<char>(size & 0xFF);
    key += static_cast<char>(1);
    key += s;
    const auto it = cache.find(key);
    if (it != cache.end()) return it->second;
    const unsigned real = static_cast<unsigned>(std::round(size * g_textScale));
    const float w = sf::Text(U(s), font, real).getLocalBounds().width / g_textScale;
    cache.emplace(std::move(key), w);
    return w;
}

sf::Text makeText(const std::string& s, unsigned size) {
    sf::Text text(U(s), font, static_cast<unsigned>(std::round(size * g_textScale)));
    text.setScale(1.f / g_textScale, 1.f / g_textScale);
    return text;
}

void drawText(sf::RenderTarget& t, const std::string& s, float x, float y,
              unsigned size, sf::Color col = sf::Color::White, bool centered = false) {
    sf::Text text = makeText(s, size);
    text.setFillColor(col);
    text.setOutlineColor(sf::Color(0, 0, 0, col.a));
    text.setOutlineThickness((size >= 20 ? 2.f : 1.f) * g_textScale);
    if (centered) {
        const sf::FloatRect b = text.getLocalBounds();
        text.setOrigin(std::round(b.left + b.width / 2.f), 0.f);
    }
    text.setPosition(std::round(x), std::round(y));
    t.draw(text);
}

// Largest size <= size at which s fits into maxW.
unsigned fitSize(const std::string& s, unsigned size, float maxW, unsigned minSize = 8) {
    while (size > minSize && textWidth(s, size) > maxW) --size;
    return size;
}

void drawTextFit(sf::RenderTarget& t, const std::string& s, float x, float y, unsigned size, float maxW,
                 sf::Color col = sf::Color::White, bool centered = false) {
    const unsigned fs = fitSize(s, size, maxW);
    drawText(t, s, x, y + (size - fs) * 0.5f, fs, col, centered);
}

void drawTextRight(sf::RenderTarget& t, const std::string& s, float right, float y, unsigned size,
                   sf::Color col = sf::Color::White) {
    drawText(t, s, right - textWidth(s, size), y, size, col);
}

// Draws text word-wrapped to maxW; returns the number of lines used.
int drawWrapped(sf::RenderTarget& t, const std::string& s, float x, float y, unsigned size, float maxW,
                float lineH, sf::Color col, int maxLines = 3) {
    std::string line, word;
    int lines = 0;
    auto flush = [&]() {
        if (!line.empty() && lines < maxLines) drawText(t, line, x, y + lines * lineH, size, col);
        ++lines;
        line.clear();
    };
    std::size_t i = 0;
    while (i <= s.size()) {
        const std::size_t j = std::min(s.find(' ', i), s.size());
        word = s.substr(i, j - i);
        const std::string tryLine = line.empty() ? word : line + " " + word;
        if (!line.empty() && textWidth(tryLine, size) > maxW) {
            flush();
            line = word;
        } else {
            line = tryLine;
        }
        i = j + 1;
    }
    if (!line.empty()) flush();
    return lines;
}

// How many lines drawWrapped would use for this text.
int wrappedLines(const std::string& s, unsigned size, float maxW) {
    std::string line;
    int lines = 0;
    std::size_t i = 0;
    while (i <= s.size()) {
        const std::size_t j = std::min(s.find(' ', i), s.size());
        const std::string word = s.substr(i, j - i);
        const std::string tryLine = line.empty() ? word : line + " " + word;
        if (!line.empty() && textWidth(tryLine, size) > maxW) { ++lines; line = word; }
        else line = tryLine;
        i = j + 1;
    }
    return lines + (line.empty() ? 0 : 1);
}

// Word-wraps text inside a box of maxW x maxH, using a smaller size (down to 9) when it would not fit.
void drawWrappedFit(sf::RenderTarget& t, const std::string& s, float x, float y, unsigned size, float maxW, float maxH,
                    sf::Color col) {
    unsigned fs = size;
    while (fs > 9 && wrappedLines(s, fs, maxW) * (fs + 2.f) > maxH) --fs;
    drawWrapped(t, s, x, y, fs, maxW, fs + 2.f, col, std::max(1, static_cast<int>(maxH / (fs + 2.f))));
}

void drawPanel(sf::RenderTarget& t, sf::FloatRect r, sf::Color fill = sf::Color(28, 22, 26, 235),
               sf::Color border = sf::Color(150, 115, 65)) {
    sf::RectangleShape box({r.width, r.height});
    box.setPosition(r.left, r.top);
    box.setFillColor(fill);
    box.setOutlineThickness(2.f);
    box.setOutlineColor(border);
    t.draw(box);
    sf::RectangleShape inner({r.width - 6.f, r.height - 6.f});
    inner.setPosition(r.left + 3.f, r.top + 3.f);
    inner.setFillColor(NONE);
    inner.setOutlineThickness(1.f);
    inner.setOutlineColor(sf::Color(border.r / 2, border.g / 2, border.b / 2, 160));
    t.draw(inner);
}

// Bar with a dark frame, a light top highlight and an optional "ghost" showing recent loss.
void drawBar(sf::RenderTarget& t, float x, float y, float w, float h,
             float cur, float maxValue, sf::Color fill, float ghost = -1.f,
             const std::string& label = "") {
    sf::RectangleShape frame({w + 2.f, h + 2.f});
    frame.setPosition(x - 1.f, y - 1.f);
    frame.setFillColor(sf::Color(10, 8, 8));
    t.draw(frame);
    sf::RectangleShape bg({w, h});
    bg.setPosition(x, y);
    bg.setFillColor(sf::Color(55, 40, 40));
    t.draw(bg);

    if (ghost > cur) {
        const float gf = clamp01(ghost / maxValue);
        sf::RectangleShape g({w * gf, h});
        g.setPosition(x, y);
        g.setFillColor(sf::Color(240, 220, 170));
        t.draw(g);
    }
    const float frac = clamp01(cur / maxValue);
    gradientRect(t, {x, y, w * frac, h}, shade(fill, 45), shade(fill, -35));
    sf::RectangleShape hl({w * frac, std::max(1.f, h / 4.f)});
    hl.setPosition(x, y + 1.f);
    hl.setFillColor(sf::Color(255, 255, 255, 60));
    t.draw(hl);

    if (!label.empty()) drawText(t, label, x + w / 2.f, y + h / 2.f - 8.f, 12, sf::Color::White, true);
}

constexpr unsigned UI_HELP_SIZE = 13;
const sf::Color UI_HELP_COLOR(218, 207, 190);

void drawLock(sf::RenderTarget& target, sf::Vector2f center) {
    const sf::Color gold(239, 202, 133);
    sf::CircleShape shackle(4.f);
    shackle.setPosition(center.x - 4.f, center.y - 7.f);
    shackle.setFillColor(sf::Color::Transparent);
    shackle.setOutlineColor(gold);
    shackle.setOutlineThickness(1.5f);
    target.draw(shackle);
    sf::RectangleShape body({12.f, 8.f});
    body.setPosition(center.x - 6.f, center.y - 1.f);
    body.setFillColor(gold);
    target.draw(body);
}

void drawButton(sf::RenderTarget& t, const sf::FloatRect& r, const std::string& label,
                bool hover, bool enabled = true, const std::string& sub = "", unsigned size = 16, bool primary = false) {
    const sf::Color top = !enabled ? sf::Color(55, 50, 50) : hover ? sf::Color(150, 110, 60) : primary ? sf::Color(133, 92, 41) : sf::Color(95, 68, 44);
    const sf::Color bot = !enabled ? sf::Color(38, 34, 34) : hover ? sf::Color(100, 70, 38) : sf::Color(58, 40, 27);
    gradientRect(t, r, top, bot);
    sf::RectangleShape box({r.width, r.height});
    box.setPosition(r.left, r.top);
    box.setFillColor(NONE);
    box.setOutlineThickness(2.f);
    box.setOutlineColor(enabled ? (hover ? sf::Color(255, 215, 120) : sf::Color(200, 160, 90))
                                : sf::Color(90, 85, 80));
    t.draw(box);

    const sf::Color tc = enabled ? sf::Color::White : sf::Color(140, 135, 130);
    const float ty = sub.empty() ? r.top + r.height / 2.f - 10.f : r.top + 2.f;
    drawTextFit(t, label, r.left + r.width / 2.f, ty, size, r.width - 8.f, tc, true);
    if (!sub.empty())
        drawTextFit(t, sub, r.left + r.width / 2.f, r.top + r.height - 17.f, 11, r.width - 8.f,
                    enabled ? sf::Color(230, 200, 140) : sf::Color(200, 120, 110), true);
}
