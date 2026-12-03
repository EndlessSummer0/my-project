// dungeon_sfml.cpp
// Dungeon of the Demon Queen - single-file version.
//
// Requires SFML 2.5 or 2.6 (MinGW build for g++ on Windows).
// All graphics are drawn with shapes and all sounds are synthesized in code,
// so the only file the game needs besides the DLLs is a font.
//
// Build (Windows, g++, adjust the SFML paths to your install):
//   g++ -std=c++17 -O2 dungeon_sfml.cpp -o dungeon.exe ^
//       -ISFML/include -LSFML/lib ^
//       -lsfml-graphics -lsfml-window -lsfml-audio -lsfml-system
//
// Build (Linux/macOS):
//   g++ -std=c++17 -O2 dungeon_sfml.cpp -o dungeon
//       -lsfml-graphics -lsfml-window -lsfml-audio -lsfml-system
//
// Runtime files, placed next to the executable (Windows):
//   - SFML DLLs: sfml-graphics-2.dll, sfml-window-2.dll, sfml-system-2.dll,
//                sfml-audio-2.dll, openal32.dll
//   - MinGW runtime DLLs (libstdc++-6.dll, libgcc_s_seh-1.dll, libwinpthread-1.dll)
//   - font.otf (or any .ttf / .otf font named font.ttf)

#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>

// font_data.hpp holds font.otf as a byte array. If it is next to this file the
// font is built into the program; otherwise the game loads font.otf at runtime.
#if defined(__has_include)
#  if __has_include("font_data.hpp")
#    include "font_data.hpp"
#    define DUNGEON_EMBED_FONT
#  endif
#endif

#include <algorithm>
#include <array>
#include <cmath>
#include <deque>
#include <initializer_list>
#include <iostream>
#include <random>
#include <string>
#include <utility>
#include <vector>

namespace {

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
constexpr int LIGHT_SCALE = 2;
constexpr int BG_SCALE = 2;                    // room background is pre-rendered at 2x for sharp full screen                 // light map is rendered at 1/2 resolution   // hard cap keeps big effects cheap

const sf::Vector2f HERO_STAGE_POS(220.f, 250.f);
const sf::Vector2f ENEMY_STAGE_POS(585.f, 235.f);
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
// The game is laid out at 800x520 and scaled up to fill the screen. Text is
// rasterised at the real screen size (then scaled back down) so it stays sharp.
float g_textScale = 1.f;

sf::Text makeText(const std::string& s, unsigned size) {
    sf::Text text(s, font, static_cast<unsigned>(std::round(size * g_textScale)));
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
        if (!line.empty() && sf::Text(tryLine, font, size).getLocalBounds().width > maxW) {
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

void drawButton(sf::RenderTarget& t, const sf::FloatRect& r, const std::string& label,
                bool hover, bool enabled = true, const std::string& sub = "", unsigned size = 16) {
    const sf::Color top = !enabled ? sf::Color(55, 50, 50) : hover ? sf::Color(150, 110, 60) : sf::Color(95, 68, 44);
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
    drawText(t, label, r.left + r.width / 2.f, ty, size, tc, true);
    if (!sub.empty())
        drawText(t, sub, r.left + r.width / 2.f, r.top + r.height - 17.f, 11,
                 enabled ? sf::Color(230, 200, 140) : sf::Color(200, 120, 110), true);
}

// ---------- Sound (synthesized at startup, no audio files needed) ----------
enum class Sfx {
    Click, Swing, Hit, Crit, Hurt, Dodge, Heal, LevelUp, EnemyDie, Door, Bubble,
    Fire, Charge, Smash, Shield, Roar, Flee, Pickup, Encounter, Victory, GameOver, Error,
    Frost, Zap, Flap, Screech, Count
};

enum Wave { Sine, Square, Saw, Noise, Triangle };

struct Note {
    float f0, f1, dur, vol;
    Wave wave;
};

using Layer = std::vector<Note>;

// Renders layers of notes (each layer plays its notes one after another) and mixes them.
std::vector<sf::Int16> synth(const std::vector<Layer>& layers) {
    constexpr unsigned SR = 44100;
    std::vector<float> mix;
    std::mt19937 nrng(1234);
    std::uniform_real_distribution<float> nd(-1.f, 1.f);

    for (const Layer& layer : layers) {
        std::size_t idx = 0;
        for (const Note& n : layer) {
            const int len = static_cast<int>(n.dur * SR);
            double phase = 0.0, holdPhase = 1.0;
            float hold = 0.f;
            for (int i = 0; i < len; ++i, ++idx) {
                const float t = static_cast<float>(i) / SR;
                const float p = static_cast<float>(i) / len;
                const float f = n.f0 + (n.f1 - n.f0) * p;
                phase += f / SR;
                const float ph = static_cast<float>(phase - std::floor(phase));
                float s = 0.f;
                switch (n.wave) {
                    case Sine:     s = std::sin(2.f * PI * ph); break;
                    case Square:   s = ph < 0.5f ? 1.f : -1.f; break;
                    case Saw:      s = 2.f * ph - 1.f; break;
                    case Triangle: s = 4.f * std::fabs(ph - 0.5f) - 1.f; break;
                    case Noise:
                        holdPhase += f / SR;
                        if (holdPhase >= 1.0) { holdPhase -= std::floor(holdPhase); hold = nd(nrng); }
                        s = hold;
                        break;
                }
                const float env = std::min(1.f, t / 0.004f) * (1.f - p) * (1.f - p);
                if (idx >= mix.size()) mix.resize(idx + 1, 0.f);
                mix[idx] += s * env * n.vol;
            }
        }
    }
    std::vector<sf::Int16> out(mix.size());
    for (std::size_t i = 0; i < mix.size(); ++i)
        out[i] = static_cast<sf::Int16>(std::clamp(mix[i] * 0.45f, -1.f, 1.f) * 32767.f);
    return out;
}

// A slow, dark ambient loop. All frequencies complete whole cycles in LOOP seconds,
// so the loop is seamless.
std::vector<sf::Int16> synthMusic() {
    constexpr unsigned SR = 22050;
    constexpr float LOOP = 12.f;
    const int len = static_cast<int>(LOOP * SR);
    std::vector<sf::Int16> out(len);
    const float drips[] = {1.3f, 4.1f, 6.7f, 9.9f};
    for (int i = 0; i < len; ++i) {
        const float t = static_cast<float>(i) / SR;
        const float lfo1 = 0.6f + 0.4f * std::sin(2.f * PI * t / 6.f);
        const float lfo2 = 0.6f + 0.4f * std::sin(2.f * PI * t / 4.f + 1.f);
        float s = 0.f;
        s += 0.32f * std::sin(2.f * PI * 55.f * t) * lfo1;
        s += 0.18f * std::sin(2.f * PI * 82.5f * t) * lfo2;
        s += 0.12f * std::sin(2.f * PI * 110.f * t) * lfo1;
        s += 0.06f * std::sin(2.f * PI * 130.75f * t) * lfo2;   // minor third, gives the eerie colour
        for (float d : drips) {
            const float dt = t - d;
            if (dt >= 0.f && dt < 0.4f)
                s += 0.1f * std::sin(2.f * PI * (1500.f - dt * 900.f) * dt) * std::exp(-dt * 12.f);
        }
        out[i] = static_cast<sf::Int16>(std::clamp(s * 0.6f, -1.f, 1.f) * 32767.f);
    }
    return out;
}

struct Audio {
    std::array<sf::SoundBuffer, static_cast<std::size_t>(Sfx::Count)> buffers;
    std::array<sf::Sound, 16> voices;
    std::size_t nextVoice = 0;
    sf::SoundBuffer musicBuf;
    sf::Sound music;
    bool muted = false;

    void load(Sfx s, const std::vector<Layer>& layers) {
        const std::vector<sf::Int16> data = synth(layers);
        buffers[static_cast<std::size_t>(s)].loadFromSamples(data.data(), data.size(), 1, 44100);
    }

    void init() {
        load(Sfx::Click,     {{{1300, 900, 0.04f, 0.3f, Square}}});
        load(Sfx::Error,     {{{220, 180, 0.08f, 0.3f, Square}, {180, 150, 0.1f, 0.3f, Square}}});
        load(Sfx::Swing,     {{{3500, 700, 0.13f, 0.5f, Noise}}});
        load(Sfx::Hit,       {{{2200, 300, 0.12f, 0.7f, Noise}}, {{190, 55, 0.16f, 0.9f, Sine}}});
        load(Sfx::Crit,      {{{4500, 400, 0.22f, 0.7f, Noise}}, {{420, 90, 0.2f, 0.3f, Square}},
                              {{130, 40, 0.3f, 1.f, Sine}}});
        load(Sfx::Hurt,      {{{320, 110, 0.18f, 0.35f, Square}}, {{900, 200, 0.15f, 0.45f, Noise}}});
        load(Sfx::Dodge,     {{{500, 4200, 0.16f, 0.35f, Noise}}});
        load(Sfx::Heal,      {{{523, 523, 0.08f, 0.5f, Triangle}, {659, 659, 0.08f, 0.5f, Triangle},
                               {784, 784, 0.08f, 0.5f, Triangle}, {1046, 1046, 0.25f, 0.5f, Triangle}}});
        load(Sfx::LevelUp,   {{{523, 523, 0.07f, 0.25f, Square}, {659, 659, 0.07f, 0.25f, Square},
                               {784, 784, 0.07f, 0.25f, Square}, {1046, 1046, 0.07f, 0.25f, Square},
                               {1318, 1318, 0.07f, 0.25f, Square}, {1568, 1568, 0.4f, 0.25f, Square}},
                              {{262, 262, 0.35f, 0.4f, Triangle}, {392, 392, 0.5f, 0.4f, Triangle}}});
        load(Sfx::EnemyDie,  {{{420, 55, 0.4f, 0.3f, Square}}, {{1500, 100, 0.4f, 0.45f, Noise}}});
        load(Sfx::Door,      {{{95, 60, 0.6f, 0.45f, Saw}}, {{300, 90, 0.6f, 0.25f, Noise}},
                              {{0, 0, 0.45f, 0.f, Sine}, {392, 392, 0.12f, 0.3f, Triangle}, {523, 523, 0.3f, 0.3f, Triangle}}});
        load(Sfx::Bubble,    {{{700, 300, 0.1f, 0.4f, Sine}, {650, 250, 0.1f, 0.4f, Sine}, {800, 350, 0.12f, 0.35f, Sine}}});
        load(Sfx::Fire,      {{{1200, 3200, 0.4f, 0.5f, Noise}}, {{160, 70, 0.4f, 0.35f, Saw}}});
        load(Sfx::Charge,    {{{80, 320, 0.65f, 0.35f, Saw}}, {{200, 900, 0.65f, 0.15f, Noise}}});
        load(Sfx::Smash,     {{{95, 28, 0.45f, 1.f, Sine}}, {{900, 90, 0.35f, 0.85f, Noise}}});
        load(Sfx::Shield,    {{{820, 800, 0.28f, 0.35f, Triangle}}, {{1230, 1200, 0.28f, 0.2f, Sine}}});
        load(Sfx::Roar,      {{{115, 65, 0.8f, 0.45f, Saw}}, {{420, 140, 0.8f, 0.35f, Noise}},
                              {{58, 45, 0.8f, 0.5f, Square}}});
        load(Sfx::Flee,      {{{600, 1200, 0.12f, 0.25f, Square}, {800, 1700, 0.12f, 0.2f, Square}}});
        load(Sfx::Pickup,    {{{988, 988, 0.06f, 0.3f, Square}, {1319, 1319, 0.18f, 0.3f, Square}}});
        load(Sfx::Encounter, {{{220, 440, 0.1f, 0.3f, Square}, {330, 660, 0.1f, 0.3f, Square},
                               {440, 880, 0.18f, 0.3f, Square}}, {{2000, 200, 0.3f, 0.3f, Noise}}});
        load(Sfx::Victory,   {{{523, 523, 0.15f, 0.4f, Triangle}, {659, 659, 0.15f, 0.4f, Triangle},
                               {784, 784, 0.15f, 0.4f, Triangle}, {1046, 1046, 0.7f, 0.45f, Triangle}},
                              {{262, 262, 0.45f, 0.3f, Square}, {392, 392, 0.75f, 0.25f, Square}}});
        load(Sfx::GameOver,  {{{392, 392, 0.3f, 0.4f, Triangle}, {370, 370, 0.3f, 0.4f, Triangle},
                               {349, 349, 0.3f, 0.4f, Triangle}, {330, 320, 0.9f, 0.45f, Triangle}},
                              {{98, 98, 1.2f, 0.4f, Saw}, {82, 80, 0.8f, 0.4f, Saw}}});

        load(Sfx::Frost,     {{{3000, 5200, 0.3f, 0.35f, Noise}}, {{1568, 1568, 0.05f, 0.25f, Triangle},
                              {2093, 2093, 0.05f, 0.25f, Triangle}, {2637, 2637, 0.2f, 0.25f, Triangle}}});
        load(Sfx::Zap,       {{{1800, 300, 0.18f, 0.3f, Square}}, {{900, 2400, 0.12f, 0.25f, Saw}}});
        load(Sfx::Flap,      {{{600, 200, 0.07f, 0.4f, Noise}, {0, 0, 0.05f, 0.f, Sine}, {600, 200, 0.07f, 0.4f, Noise}}});
        load(Sfx::Screech,   {{{1400, 2600, 0.25f, 0.25f, Saw}}, {{1500, 2800, 0.25f, 0.2f, Square}}});

        const std::vector<sf::Int16> m = synthMusic();
        musicBuf.loadFromSamples(m.data(), m.size(), 1, 22050);
        music.setBuffer(musicBuf);
        music.setLoop(true);
        music.setVolume(40.f);
    }

    void play(Sfx s, float volume = 85.f, float pitchVar = 0.06f) {
        if (muted) return;
        sf::Sound* voice = nullptr;
        for (sf::Sound& v : voices)
            if (v.getStatus() == sf::Sound::Stopped) { voice = &v; break; }
        if (!voice) { voice = &voices[nextVoice]; nextVoice = (nextVoice + 1) % voices.size(); }
        voice->setBuffer(buffers[static_cast<std::size_t>(s)]);
        voice->setVolume(volume);
        voice->setPitch(1.f + randFloat(-pitchVar, pitchVar));
        voice->play();
    }

    void startMusic(float pitch) {
        music.setPitch(pitch);
        if (music.getStatus() != sf::Sound::Playing) music.play();
        music.setVolume(muted ? 0.f : 40.f);
    }

    void toggleMute() {
        muted = !muted;
        music.setVolume(muted ? 0.f : 40.f);
        if (muted) for (sf::Sound& v : voices) v.stop();
    }
};

// ---------- Game data ----------
enum class ClassType { Swordsman, Archer, Berserker, Mage };
constexpr int CLASS_COUNT = 4;

// The four primary attributes. Everything else (HP, damage, defence...) is derived from them.
enum Attr { STR, DEX, INT, CON, ATTR_COUNT };
const char* const ATTR_NAMES[ATTR_COUNT] = {"Strength", "Dexterity", "Intelligence", "Constitution"};
const char* const ATTR_SHORT[ATTR_COUNT] = {"STR", "DEX", "INT", "CON"};
constexpr int POINTS_PER_LEVEL = 3;

struct SkillDef {
    const char* name;
    const char* desc;
    int cost, cooldown;
};

struct ClassStats {
    const char* name;
    const char* passive;
    SkillDef skills[2];
    bool usesMana;                       // Mage uses Mana, everyone else Stamina
    int attrs[ATTR_COUNT];               // starting attributes
    int baseHp, baseAtk, baseMag, baseDef, baseMr, baseCrit, baseDodge;
    sf::Color color;
};

const ClassStats CLASSES[CLASS_COUNT] = {
    {"Swordsman", "Defend blocks 80% of damage",
     {{"Power Strike", "2x damage, 40% chance to stun", 12, 3},
      {"Rally", "Heal 25% HP and cure poison, burn, weakness", 10, 4}},
     false, {5, 3, 1, 6}, 72, 4, 0, 5, 2, 5, 3, sf::Color(70, 130, 220)},
    {"Archer", "Attacks scale with DEX, dodges more often",
     {{"Volley", "3 arrows, each can crit", 14, 3},
      {"Venom Arrow", "Hit and poison the enemy for 4 turns", 8, 4}},
     false, {3, 6, 2, 4}, 58, 1, 0, 2, 3, 8, 8, sf::Color(80, 170, 90)},
    {"Berserker", "Rage: +50% ATK below 40% HP",
     {{"Frenzy", "2.5x damage, costs 10% HP", 8, 2},
      {"War Cry", "Enemy deals 30% less damage for 3 turns", 8, 4}},
     false, {7, 2, 0, 6}, 95, 2, 0, 4, 2, 6, 3, sf::Color(200, 70, 50)},
    {"Mage", "Spells hit Magic Res, not DEF. +3 Mana per turn",
     {{"Fireball", "2x magic damage and burns", 12, 3},
      {"Frost Lance", "1.3x magic damage, 45% to freeze", 10, 4}},
     true, {1, 3, 7, 4}, 52, 2, 6, 1, 6, 5, 5, sf::Color(130, 110, 235)},
};

enum class EnemyKind { Slime, Bat, Skeleton, Lizard, Shaman, Wraith, Ogre, Golem, Dragon, Demon, Queen };
constexpr int ENEMY_KINDS = 11;

struct EnemyStats {
    const char* name;
    int hp, atk, def, mr, xp, dodge;
    bool magicBasic;    // basic attack is magic (uses the hero's Magic Res)
    bool boss;          // fought alone, can't flee
    bool final;         // beating it wins the game
    const char* ability;
    sf::Color deathColor;
};

const EnemyStats ENEMIES[ENEMY_KINDS] = {
    {"Slime",        34, 12,  0, 2, 10,  0, false, false, false, "Regenerates, acid corrodes armor", {110, 220, 90}},
    {"Cave Bat",     28, 13,  0, 1, 11, 30, false, false, false, "Evasive, bite flurry, blood suck", {170, 120, 150}},
    {"Skeleton",     50, 18,  3, 1, 15,  0, false, false, false, "Bone Shield", {230, 225, 200}},
    {"Lizard",       64, 22,  3, 2, 20,  5, false, false, false, "Venom Bite", {120, 200, 90}},
    {"Goblin Shaman",56, 22,  2, 9, 22,  0, true,  false, false, "Mends wounds, Hex of Weakness", {120, 200, 120}},
    {"Wraith",       75, 26,  2, 7, 26, 10, true,  false, false, "Phases out (resists physical), drains life", {150, 210, 255}},
    {"Ogre",        115, 30,  4, 2, 30,  0, false, false, false, "Club Smash (telegraphed)", {255, 150, 90}},
    {"Stone Golem", 140, 31, 13, 0, 34,  0, false, false, false, "Harden, Quake. Weak to magic", {190, 180, 170}},
    {"Red Dragon",  350, 28,  8, 6, 90,  0, false, true,  false, "Fire Breath, Tail Sweep, takes flight", {255, 110, 50}},
    {"Demon",       140, 37,  5, 9, 42,  5, false, false, false, "Hellfire Bolt, Dark Pact", {255, 120, 60}},
    {"Demon Queen", 480, 38,  8, 10, 0,  0, true,  true,  true,  "Dark Hellfire, Curse, Soul Drain", {200, 90, 255}},
};

struct Difficulty {
    const char* name;
    float hpMul, atkMul, xpMul;
    int potions;
};

const Difficulty DIFFICULTIES[] = {
    {"Easy",   0.8f,  0.8f, 1.25f, 4},
    {"Normal", 1.0f,  1.0f, 1.0f,  3},
    {"Hard",   1.2f,  1.15f, 1.0f, 3},
};

enum class Theme { Moss, Bones, Swamp, Crypt, Hall, Forge, Lair, Hell, Throne };

struct RoomDef {
    const char* title;
    Theme theme;
    std::array<EnemyKind, 4> enemies;
    int count;
    sf::Color floorA, floorB, wall, ambient, torch;
    float musicPitch;
};

using EK = EnemyKind;
const RoomDef ROOMS[] = {
    {"Room 1: Mossy Cellar", Theme::Moss, {EK::Slime, EK::Bat, EK::Slime}, 3,
     {52, 70, 48}, {58, 78, 54}, {58, 66, 52}, {75, 90, 80}, {255, 170, 90}, 1.f},
    {"Room 2: Bone Catacombs", Theme::Bones, {EK::Skeleton, EK::Bat, EK::Skeleton, EK::Slime}, 4,
     {78, 74, 70}, {86, 82, 78}, {80, 76, 72}, {75, 75, 95}, {255, 165, 95}, 0.98f},
    {"Room 3: Swamp Den", Theme::Swamp, {EK::Lizard, EK::Shaman, EK::Lizard}, 3,
     {45, 60, 55}, {50, 68, 62}, {48, 62, 58}, {60, 85, 85}, {220, 200, 110}, 0.96f},
    {"Room 4: Haunted Crypt", Theme::Crypt, {EK::Wraith, EK::Skeleton, EK::Bat, EK::Wraith}, 4,
     {58, 62, 74}, {64, 68, 80}, {62, 66, 78}, {60, 70, 105}, {150, 200, 255}, 0.94f},
    {"Room 5: Ogre Hall", Theme::Hall, {EK::Ogre, EK::Shaman, EK::Ogre}, 3,
     {90, 72, 50}, {98, 80, 57}, {92, 70, 48}, {95, 80, 65}, {255, 160, 80}, 0.93f},
    {"Room 6: Golem Forge", Theme::Forge, {EK::Golem, EK::Lizard, EK::Golem, EK::Wraith}, 4,
     {66, 62, 60}, {72, 68, 66}, {70, 64, 60}, {90, 75, 70}, {255, 150, 70}, 0.91f},
    {"Room 7: Dragon's Lair", Theme::Lair, {EK::Dragon}, 1,
     {84, 62, 46}, {92, 68, 50}, {88, 60, 46}, {105, 70, 55}, {255, 140, 60}, 0.88f},
    {"Room 8: Hellgate", Theme::Hell, {EK::Demon, EK::Wraith, EK::Demon, EK::Shaman}, 4,
     {70, 35, 30}, {78, 40, 34}, {74, 34, 30}, {105, 55, 50}, {255, 110, 60}, 0.9f},
    {"Room 9: Throne of Ash", Theme::Throne, {EK::Queen}, 1,
     {50, 40, 55}, {58, 46, 63}, {56, 42, 62}, {70, 55, 90}, {210, 120, 255}, 0.84f},
};
constexpr int ROOM_COUNT = static_cast<int>(sizeof(ROOMS) / sizeof(ROOMS[0]));

struct Hero {
    ClassType cls;
    int level, xp, xpNext, statPoints;
    int attr[ATTR_COUNT];
    // bonuses from loot
    int bonusAtk, bonusMag, bonusDef, bonusMr, bonusHp, bonusMp;
    // derived (see Game::recalcStats)
    int maxHp, maxMp, atk, mag, def, mr, crit, dodge;
    int hp, mp, potions;
    sf::Vector2f pos;
    float facing, walk, safeTimer, stepTimer;
    bool moving;
    // battle state
    int skillCd[2];
    int poisonTurns, poisonDmg, burnTurns, burnDmg, weakTurns, sunderTurns;
    bool defending;
    int kills;
};

// What an enemy will do on its next turn. It is shown to the player in advance.
enum class Intent { Attack, Heavy, Heal, Shield, Poison, Fire, Curse, Drain, Phase, Flurry, Sunder, Pact, Fly };

struct Enemy {
    EnemyKind kind;
    int hp, maxHp, atk, def, mr;
    sf::Vector2f pos, dir;
    float timer;
    bool alive;
    int turn;
    int cd[3];                       // ability cooldowns
    Intent intent;
    int shieldTurns, phaseTurns, flyTurns;
    int poisonTurns, poisonDmg, burnTurns, burnDmg, weakTurns;
    bool stunned, frozen, phase2, aggro;
    float facing, animOffset;
};

struct Particle {
    sf::Vector2f pos, vel;
    float life, maxLife, size, gravity, drag;
    sf::Color col;
    bool glow;
};

struct FloatText {
    sf::Vector2f pos;
    std::string text;
    sf::Color col;
    float life, delay;
    unsigned size;
};

enum class ProjKind { Arrow, Fireball, DarkOrb, Drain, Frost, Arcane, Venom };

struct Projectile {
    sf::Vector2f from, to;
    float t, dur, delay;
    ProjKind kind;
};

struct Light {
    sf::Vector2f pos;
    float radius;
    sf::Color col;
};

enum class State { Menu, Exploring, Battle, Paused, GameOver, Victory, Character };
enum class BattleResult { None, Won, Lost, Fled };

// ---------- Menus ----------
const sf::FloatRect MENU_RECTS[CLASS_COUNT] = {
    sf::FloatRect(90.f, 134.f, 620.f, 56.f),
    sf::FloatRect(90.f, 196.f, 620.f, 56.f),
    sf::FloatRect(90.f, 258.f, 620.f, 56.f),
    sf::FloatRect(90.f, 320.f, 620.f, 56.f),
};
const sf::FloatRect DIFF_RECT(250.f, 386.f, 300.f, 36.f);

constexpr int BATTLE_BUTTONS = 6;
const sf::FloatRect BATTLE_RECTS[BATTLE_BUTTONS] = {
    sf::FloatRect(14.f,  474.f, 124.f, 40.f),
    sf::FloatRect(143.f, 474.f, 124.f, 40.f),
    sf::FloatRect(272.f, 474.f, 124.f, 40.f),
    sf::FloatRect(401.f, 474.f, 124.f, 40.f),
    sf::FloatRect(530.f, 474.f, 124.f, 40.f),
    sf::FloatRect(659.f, 474.f, 127.f, 40.f),
};

// character / level-up screen
const sf::FloatRect CHAR_PANEL(70.f, 24.f, 660.f, 472.f);
sf::FloatRect charMinus(int i) { return {398.f, 140.f + i * 66.f, 34.f, 34.f}; }
sf::FloatRect charPlus(int i)  { return {478.f, 140.f + i * 66.f, 34.f, 34.f}; }
const sf::FloatRect CHAR_OK(420.f, 438.f, 180.f, 40.f);
const sf::FloatRect CHAR_RESET(220.f, 438.f, 180.f, 40.f);

const sf::FloatRect PAUSE_RECTS[4] = {
    sf::FloatRect(300.f, 170.f, 200.f, 38.f),
    sf::FloatRect(300.f, 216.f, 200.f, 38.f),
    sf::FloatRect(300.f, 262.f, 200.f, 38.f),
    sf::FloatRect(300.f, 308.f, 200.f, 38.f),
};

int digitOf(sf::Keyboard::Key k) {
    if (k >= sf::Keyboard::Num1 && k <= sf::Keyboard::Num6)       return k - sf::Keyboard::Num1 + 1;
    if (k >= sf::Keyboard::Numpad1 && k <= sf::Keyboard::Numpad6) return k - sf::Keyboard::Numpad1 + 1;
    return 0;
}

// ---------- Sprites ----------
// Every sprite is drawn around the origin (0,0), roughly 40 units tall, facing right.
// The caller positions, scales and flips it with the render states' transform.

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

void drawEnemySprite(sf::RenderTarget& t, const RS& rs, EnemyKind k, float time, bool rage = false) {
    switch (k) {
        case EnemyKind::Slime:    drawSlime(t, rs, time);       break;
        case EnemyKind::Bat:      drawBat(t, rs, time);         break;
        case EnemyKind::Skeleton: drawSkeleton(t, rs, time);    break;
        case EnemyKind::Lizard:   drawLizard(t, rs, time);      break;
        case EnemyKind::Shaman:   drawShaman(t, rs, time);      break;
        case EnemyKind::Wraith:   drawWraith(t, rs, time, rage); break;
        case EnemyKind::Ogre:     drawOgre(t, rs, time);        break;
        case EnemyKind::Golem:    drawGolem(t, rs, time, rage); break;
        case EnemyKind::Dragon:   drawDragon(t, rs, time, rage); break;
        case EnemyKind::Demon:    drawDemon(t, rs, time);       break;
        case EnemyKind::Queen:    drawQueen(t, rs, time, rage); break;
    }
}

void drawLegs(sf::RenderTarget& t, const RS& rs, float walk, bool moving, sf::Color col) {
    const float s = moving ? std::sin(walk) : 0.f;
    t.draw(rect({4.5f, 8.f}, col, {-4.f, 13.f - std::max(0.f, s) * 2.5f}, s * 12.f, shade(col, -40), 1.f), rs);
    t.draw(rect({4.5f, 8.f}, col, {4.f, 13.f - std::max(0.f, -s) * 2.5f}, -s * 12.f, shade(col, -40), 1.f), rs);
}

void drawHeroSprite(sf::RenderTarget& t, RS rs, ClassType cls, float walk, bool moving, float time,
                    bool raging = false) {
    const float bob = moving ? -std::fabs(std::sin(walk)) * 2.f : std::sin(time * 2.f) * 0.6f;
    rs.transform.translate(0.f, bob);
    if (raging) {
        const float p = std::sin(time * 8.f);
        t.draw(circ(20.f + p * 2.f, sf::Color(255, 40, 30, 60), {0.f, 0.f}), rs);
    }
    switch (cls) {
        case ClassType::Swordsman: {
            const sf::Color blue(70, 130, 220), dark(25, 50, 100), steel(185, 190, 205), steelDark(80, 85, 100);
            t.draw(poly({{-7.f, -6.f}, {7.f, -6.f}, {11.f, 14.f}, {-11.f, 14.f}}, sf::Color(40, 60, 140), dark, 1.f), rs);
            drawLegs(t, rs, walk, moving, sf::Color(70, 70, 90));
            t.draw(circ(11.f, blue, {0.f, 3.f}, dark, 1.5f, {1.f, 1.05f}), rs);
            t.draw(rect({18.f, 3.f}, sf::Color(90, 60, 30), {0.f, 8.f}), rs);
            t.draw(rect({3.f, 3.f}, sf::Color(230, 190, 70), {0.f, 8.f}), rs);
            t.draw(poly({{-18.f, -6.f}, {-7.f, -6.f}, {-7.f, 4.f}, {-12.5f, 11.f}, {-18.f, 4.f}}, steel, steelDark, 1.2f), rs);
            t.draw(rect({1.8f, 9.f}, blue, {-12.5f, 1.f}), rs);
            t.draw(rect({7.f, 1.8f}, blue, {-12.5f, -1.f}), rs);
            t.draw(rect({3.f, 21.f}, sf::Color(225, 225, 240), {15.f, -8.f}, 25.f, sf::Color(90, 90, 110), 0.8f), rs);
            t.draw(rect({9.f, 2.5f}, sf::Color(220, 175, 60), {10.5f, 1.f}, 25.f), rs);
            t.draw(rect({2.5f, 5.f}, sf::Color(90, 60, 30), {9.f, 4.f}, 25.f), rs);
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
            // bow
            const sf::Vector2f bc(6.f, 1.f);
            sf::Vector2f prev;
            for (int i = 0; i <= 8; ++i) {
                const float a = (-70.f + 140.f * i / 8.f) * PI / 180.f;
                const sf::Vector2f p = bc + sf::Vector2f(std::cos(a) * 11.f, std::sin(a) * 15.f);
                if (i > 0) t.draw(seg(prev, p, 2.6f, brown), rs);
                prev = p;
            }
            const sf::Vector2f top = bc + sf::Vector2f(std::cos(-70.f * PI / 180.f) * 11.f, -std::sin(70.f * PI / 180.f) * 15.f);
            const sf::Vector2f bot(top.x, -top.y + 2.f * bc.y);
            t.draw(seg(top, bot, 0.8f, sf::Color(240, 240, 240)), rs);
            t.draw(rect({15.f, 1.3f}, sf::Color(210, 190, 150), {12.f, 1.f}), rs);
            t.draw(poly({{19.f, -1.f}, {23.f, 1.f}, {19.f, 3.f}}, sf::Color(200, 200, 210)), rs);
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
            // axe
            t.draw(rect({3.f, 30.f}, sf::Color(110, 75, 40), {15.f, -3.f}, 15.f, sf::Color(60, 40, 20), 1.f), rs);
            t.draw(poly({{16.f, -19.f}, {27.f, -24.f}, {29.f, -11.f}, {19.f, -11.f}}, steel, sf::Color(70, 70, 85), 1.f), rs);
            t.draw(seg({27.f, -23.f}, {29.f, -12.f}, 1.2f, sf::Color(240, 240, 250)), rs);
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
            t.draw(poly({{-5.f, -5.f}, {5.f, -5.f}, {0.f, 6.f}}, sf::Color(225, 225, 230)), rs);   // beard
            t.draw(circ(1.2f, sf::Color(30, 30, 60), {1.f, -10.f}), rs);
            t.draw(circ(1.2f, sf::Color(30, 30, 60), {4.5f, -10.f}), rs);
            // pointy hat
            t.draw(rect({22.f, 3.5f}, robe, {0.f, -15.f}, 0.f, dark, 1.f), rs);
            t.draw(poly({{-8.f, -16.f}, {8.f, -16.f}, {-4.f, -34.f}}, robe, dark, 1.f), rs);
            t.draw(circ(1.5f, trim, {-1.f, -22.f}), rs);
            t.draw(circ(1.f, trim, {2.f, -18.5f}), rs);
            // staff
            t.draw(rect({2.5f, 36.f}, sf::Color(110, 75, 45), {14.f, 0.f}, 0.f, sf::Color(60, 40, 20), 0.8f), rs);
            t.draw(circ(7.f + pulse * 2.f, sf::Color(120, 180, 255, 60), {14.f, -20.f}), rs);
            t.draw(circ(4.f, sf::Color(150, 210, 255), {14.f, -20.f}, sf::Color(60, 90, 200), 1.f), rs);
            t.draw(circ(1.3f, sf::Color::White, {13.f, -21.5f}), rs);
            t.draw(circ(4.f, skin, {12.f, 4.f}, sf::Color(130, 90, 70), 0.8f), rs);
            break;
        }
    }
}

// ---------- Game ----------
struct Game {
    sf::RenderWindow window;
    sf::View gameView;          // maps the game area onto the window, filling the whole screen
    sf::FloatRect viewRect{0.f, 0.f, WIN_W * 1.f, WIN_H * 1.f};   // everything visible, in game units
    sf::RenderTexture wallTex;  // repeating brick pattern used to fill the screen margins
    bool fullscreen = true;
    sf::Clock frameClock;
    Audio audio;

    sf::RenderTexture bgTex;      // pre-rendered room floor, walls and decorations
    sf::RenderTexture lightTex;   // light map, multiplied over the scene

    State state = State::Menu;
    State pausedFrom = State::Exploring;
    int difficulty = 1;
    Hero hero{};
    int roomIdx = 0;
    std::vector<Enemy> enemies;
    std::vector<sf::Vector2f> torches;
    std::vector<Light> staticLights;
    int battleIdx = -1;
    std::deque<std::string> log;
    bool hasTarget = false;
    sf::Vector2f target{};
    std::string endText;

    // effects
    float time = 0.f;
    std::vector<Particle> particles;
    std::vector<Particle> ambient;
    std::vector<FloatText> texts;
    std::vector<Projectile> projectiles;
    std::vector<std::pair<float, Sfx>> pendingSfx;
    float shake = 0.f;
    float fade = 0.f;        // black overlay, fades out
    float flashWhite = 0.f;  // white overlay, fades out
    float endScreenTime = 0.f;

    // battle
    float battleIntro = 0.f;
    float enemyDelay = -1.f;
    float endTimer = -1.f;
    BattleResult result = BattleResult::None;
    float heroLunge = 0.f, enemyLunge = 0.f, heroFlash = 0.f, enemyFlash = 0.f;
    float enemyDeath = 0.f;
    float shownHeroHp = 0.f, ghostHeroHp = 0.f, shownEnemyHp = 0.f, ghostEnemyHp = 0.f;
    int turnCount = 0;

    // character screen
    int pending[ATTR_COUNT] = {0, 0, 0, 0};
    bool charLevelUp = false;

    bool lightingOk = true;
    sf::Texture softDotTex, hardDotTex;

    Game() {
        createWindow(fullscreen);
        createDotTextures(softDotTex, hardDotTex);
        // The room background is pre-rendered at 2x so it stays crisp when scaled to full screen.
        if (bgTex.create(WIN_W * BG_SCALE, MAP_H * TILE * BG_SCALE)) {
            bgTex.setSmooth(true);
            bgTex.setView(sf::View(sf::FloatRect(0.f, 0.f, WIN_W * 1.f, STAGE_H)));
        } else {
            std::cerr << "Warning: could not create the background texture.\n";
        }
        // The light map is soft, so half resolution looks the same and costs 4x less.
        lightingOk = lightTex.create(WIN_W / LIGHT_SCALE, MAP_H * TILE / LIGHT_SCALE);
        if (lightingOk) {
            lightTex.setSmooth(true);
            lightTex.setView(sf::View(sf::FloatRect(0.f, 0.f, WIN_W * 1.f, STAGE_H)));
        }
        if (wallTex.create(2 * TILE * BG_SCALE, 2 * TILE * BG_SCALE)) {
            wallTex.setView(sf::View(sf::FloatRect(0.f, 0.f, 2.f * TILE, 2.f * TILE)));
            wallTex.setRepeated(true);
            wallTex.setSmooth(true);
        }
        particles.reserve(MAX_PARTICLES);
        audio.init();
        audio.startMusic(1.f);
    }

    // Opens the window either fullscreen (desktop resolution) or as a large window.
    void createWindow(bool fs) {
        fullscreen = fs;
        const sf::VideoMode desktop = sf::VideoMode::getDesktopMode();
        if (fs) {
            window.create(desktop, "Dungeon of the Demon Queen", sf::Style::Fullscreen);
        } else {
            // biggest size that fits comfortably on the desktop, keeping the game's shape
            const float k = std::max(1.f, std::min(desktop.width * 0.85f / WIN_W, desktop.height * 0.85f / WIN_H));
            window.create(sf::VideoMode(static_cast<unsigned>(WIN_W * k), static_cast<unsigned>(WIN_H * k)),
                          "Dungeon of the Demon Queen", sf::Style::Default);
        }
        window.setFramerateLimit(60);
        window.setKeyRepeatEnabled(false);
        setWindowIcon();
        updateView();
    }

    void toggleFullscreen() { createWindow(!fullscreen); }

    // Scales the game to fill the whole window without stretching it. The 800x520 game
    // area stays in the centre; any extra space on the sides (wide screens) or above and
    // below (tall screens) becomes a margin that is filled with walls / background art.
    void updateView() {
        const sf::Vector2u size = window.getSize();
        const float sx = static_cast<float>(size.x) / WIN_W, sy = static_cast<float>(size.y) / WIN_H;
        const float scale = std::min(sx, sy);
        const float vw = size.x / scale, vh = size.y / scale;   // visible area in game units
        viewRect = sf::FloatRect(-(vw - WIN_W) / 2.f, -(vh - WIN_H) / 2.f, vw, vh);
        gameView = sf::View(viewRect);
        g_textScale = std::clamp(scale, 1.f, 4.f);
    }

    // Draws the Swordsman into a small image and uses it as the window/taskbar icon.
    void setWindowIcon() {
        sf::RenderTexture rt;
        if (!rt.create(64, 64)) return;
        rt.clear(sf::Color::Transparent);
        RS rs;
        rs.transform.translate(30.f, 36.f).scale(1.9f, 1.9f);
        drawHeroSprite(rt, rs, ClassType::Swordsman, 0.f, false, 0.f);
        rt.display();
        const sf::Image img = rt.getTexture().copyToImage();
        window.setIcon(64, 64, img.getPixelsPtr());
    }

    // ----- lookups -----
    const RoomDef& room() const { return ROOMS[roomIdx]; }
    const EnemyStats& statsOf(const Enemy& e) const { return ENEMIES[static_cast<int>(e.kind)]; }
    const ClassStats& info() const { return CLASSES[static_cast<int>(hero.cls)]; }
    const char* resName() const { return info().usesMana ? "MP" : "SP"; }
    const Difficulty& diff() const { return DIFFICULTIES[difficulty]; }
    float mapBottom() const { return STAGE_H; }

    sf::Vector2f mouse() const {
        return window.mapPixelToCoords(sf::Mouse::getPosition(window), gameView);
    }
    bool hovered(const sf::FloatRect& r) const { return r.contains(mouse()); }

    void addLog(const std::string& s) {
        log.push_back(s);
        while (log.size() > MAX_LOG) log.pop_front();
    }

    bool doorOpen() const {
        return std::none_of(enemies.begin(), enemies.end(), [](const Enemy& e) { return e.alive; });
    }

    int aliveCount() const {
        return static_cast<int>(std::count_if(enemies.begin(), enemies.end(),
                                              [](const Enemy& e) { return e.alive; }));
    }

    bool heroRaging() const { return hero.cls == ClassType::Berserker && hero.hp * 10 < hero.maxHp * 4; }

    // ----- effects -----
    void burst(sf::Vector2f pos, int count, sf::Color col, float spMin, float spMax, float sizeMin,
               float sizeMax, float life, float gravity = 0.f, bool glow = false, float drag = 0.9f) {
        count = std::min(count, static_cast<int>(MAX_PARTICLES) - static_cast<int>(particles.size()));
        for (int i = 0; i < count; ++i) {
            const float a = randFloat(0.f, 2.f * PI);
            const float sp = randFloat(spMin, spMax);
            const float l = life * randFloat(0.6f, 1.2f);
            particles.push_back(Particle{pos, {std::cos(a) * sp, std::sin(a) * sp}, l, l,
                                         randFloat(sizeMin, sizeMax), gravity, drag, col, glow});
        }
    }

    void floatText(sf::Vector2f pos, const std::string& s, sf::Color col, unsigned size = 18,
                   float delay = 0.f) {
        texts.push_back(FloatText{pos + sf::Vector2f(randFloat(-8.f, 8.f), 0.f), s, col, 1.1f, delay, size});
    }

    void playLater(Sfx s, float delay) { pendingSfx.emplace_back(delay, s); }

    static sf::Color projColor(ProjKind k) {
        switch (k) {
            case ProjKind::Fireball: return sf::Color(255, 150, 40);
            case ProjKind::DarkOrb:  return sf::Color(200, 80, 255);
            case ProjKind::Drain:    return sf::Color(255, 60, 90);
            case ProjKind::Frost:    return sf::Color(150, 220, 255);
            case ProjKind::Arcane:   return sf::Color(170, 140, 255);
            case ProjKind::Venom:    return sf::Color(140, 255, 90);
            default:                 return sf::Color(255, 240, 200);
        }
    }

    void clearEffects() {
        particles.clear();
        texts.clear();
        projectiles.clear();
    }

    // ----- collision -----
    bool blocked(float x, float y) const {
        const int tx = static_cast<int>(std::floor(x / TILE));
        const int ty = static_cast<int>(std::floor(y / TILE));
        if (tx < 0 || ty < 0 || tx >= MAP_W || ty >= MAP_H) return true;
        if (tx == MAP_W - 1 && ty == DOOR_Y) return !doorOpen();
        return tx == 0 || ty == 0 || tx == MAP_W - 1 || ty == MAP_H - 1;
    }

    bool canOccupy(sf::Vector2f p, float r) const {
        return !blocked(p.x - r, p.y - r) && !blocked(p.x + r, p.y - r) &&
               !blocked(p.x - r, p.y + r) && !blocked(p.x + r, p.y + r);
    }

    // Moves one axis at a time so entities slide along walls.
    void moveWithSlide(sf::Vector2f& pos, sf::Vector2f delta, float r) const {
        const sf::Vector2f tx(pos.x + delta.x, pos.y);
        if (canOccupy(tx, r)) pos.x = tx.x;
        const sf::Vector2f ty(pos.x, pos.y + delta.y);
        if (canOccupy(ty, r)) pos.y = ty.y;
    }

    bool overlapsEnemy(sf::Vector2f p) const {
        for (const Enemy& e : enemies)
            if (length(p - e.pos) < 2.f * TILE) return true;
        return false;
    }

    // ----- room background (rendered once per room) -----
    void buildBackground() {
        std::mt19937 lr(static_cast<unsigned>(roomIdx * 7919 + 17));
        auto R  = [&](int lo, int hi) { return std::uniform_int_distribution<int>(lo, hi)(lr); };
        auto RF = [&](float lo, float hi) { return std::uniform_real_distribution<float>(lo, hi)(lr); };
        const RoomDef& r = room();
        sf::RenderTexture& bg = bgTex;
        bg.clear(sf::Color::Black);

        // floor slabs
        for (int ty = 1; ty < MAP_H - 1; ++ty) {
            for (int tx = 1; tx < MAP_W - 1; ++tx) {
                const float x = static_cast<float>(tx * TILE), y = static_cast<float>(ty * TILE);
                const sf::Color base = shade((tx + ty) % 2 ? r.floorA : r.floorB, R(-6, 6));
                sf::RectangleShape s({TILE - 2.f, TILE - 2.f});
                s.setPosition(x + 1.f, y + 1.f);
                s.setFillColor(base);
                bg.draw(s);
                bg.draw(rect({TILE - 2.f, 2.f}, shade(base, 16), {x + TILE / 2.f, y + 2.f}));
                bg.draw(rect({2.f, TILE - 2.f}, shade(base, 10), {x + 2.f, y + TILE / 2.f}));
                bg.draw(rect({TILE - 2.f, 2.f}, shade(base, -22), {x + TILE / 2.f, y + TILE - 2.f}));
                bg.draw(rect({2.f, TILE - 2.f}, shade(base, -16), {x + TILE - 2.f, y + TILE / 2.f}));
                if (R(1, 100) <= 22) {
                    sf::Vector2f a(x + RF(8, 32), y + RF(8, 32));
                    for (int k = 0; k < 3; ++k) {
                        const sf::Vector2f b = a + sf::Vector2f(RF(-8, 8), RF(-8, 8));
                        bg.draw(seg(a, b, 1.f, shade(base, -30)));
                        a = b;
                    }
                }
                if (R(1, 100) <= 30)
                    bg.draw(circ(RF(1.f, 2.2f), shade(base, R(0, 1) ? 18 : -18), {x + RF(6, 34), y + RF(6, 34)}));
            }
        }
        // shadow cast by the top and left walls onto the floor
        gradientRect(bg, {TILE, TILE, (MAP_W - 2) * TILE * 1.f, 14.f}, sf::Color(0, 0, 0, 110), sf::Color(0, 0, 0, 0));
        {
            sf::VertexArray va(sf::Quads, 4);
            va[0] = sf::Vertex({TILE * 1.f, TILE * 1.f}, sf::Color(0, 0, 0, 90));
            va[1] = sf::Vertex({TILE + 10.f, TILE * 1.f}, sf::Color(0, 0, 0, 0));
            va[2] = sf::Vertex({TILE + 10.f, (MAP_H - 1) * TILE * 1.f}, sf::Color(0, 0, 0, 0));
            va[3] = sf::Vertex({TILE * 1.f, (MAP_H - 1) * TILE * 1.f}, sf::Color(0, 0, 0, 90));
            bg.draw(va);
        }

        // room decorations
        auto floorPt = [&]() {
            return sf::Vector2f(RF(1.3f * TILE, (MAP_W - 1.3f) * TILE), RF(1.3f * TILE, (MAP_H - 1.3f) * TILE));
        };
        switch (r.theme) {
            case Theme::Moss:  // moss and mushrooms
                for (int i = 0; i < 16; ++i)
                    bg.draw(circ(RF(8, 20), sf::Color(70, 130, 50, 70), floorPt(), NONE, 0.f, {1.f, RF(0.5f, 0.9f)}));
                for (int i = 0; i < 7; ++i) {
                    const sf::Vector2f p = floorPt();
                    bg.draw(rect({3.f, 6.f}, sf::Color(220, 210, 180), p + sf::Vector2f(0, 3)));
                    bg.draw(circ(5.f, sf::Color(190, 50, 40), p, sf::Color(90, 20, 20), 1.f, {1.f, 0.6f}));
                    bg.draw(circ(1.f, sf::Color::White, p + sf::Vector2f(-2, -1)));
                }
                break;
            case Theme::Bones:  // bones, skulls, cobwebs
                for (int i = 0; i < 12; ++i) {
                    const sf::Vector2f p = floorPt();
                    const float a = RF(0, 180);
                    const sf::Vector2f d(std::cos(a * PI / 180.f) * 6.f, std::sin(a * PI / 180.f) * 6.f);
                    const sf::Color b(205, 200, 180);
                    bg.draw(rect({12.f, 2.5f}, b, p, a));
                    for (float s : {-1.f, 1.f}) bg.draw(circ(2.f, b, p + d * s));
                }
                for (int i = 0; i < 4; ++i) {
                    const sf::Vector2f p = floorPt();
                    bg.draw(circ(5.f, sf::Color(215, 210, 190), p, sf::Color(90, 85, 75), 1.f));
                    bg.draw(circ(1.4f, sf::Color(30, 25, 25), p + sf::Vector2f(-2, -0.5f)));
                    bg.draw(circ(1.4f, sf::Color(30, 25, 25), p + sf::Vector2f(2, -0.5f)));
                }
                for (sf::Vector2f c : {sf::Vector2f(TILE, TILE), {(MAP_W - 1) * TILE * 1.f, TILE * 1.f}}) {
                    const float dir = c.x < WIN_W / 2 ? 1.f : -1.f;
                    for (int k = 0; k < 5; ++k) {
                        const float a = k * 22.f * PI / 180.f;
                        bg.draw(seg(c, c + sf::Vector2f(dir * std::cos(a) * 30.f, std::sin(a) * 30.f), 1.f, sf::Color(220, 220, 220, 90)));
                    }
                    for (float rr : {10.f, 18.f, 26.f})
                        for (int k = 0; k < 4; ++k) {
                            const float a0 = k * 22.f * PI / 180.f, a1 = (k + 1) * 22.f * PI / 180.f;
                            bg.draw(seg(c + sf::Vector2f(dir * std::cos(a0) * rr, std::sin(a0) * rr),
                                        c + sf::Vector2f(dir * std::cos(a1) * rr, std::sin(a1) * rr), 1.f, sf::Color(220, 220, 220, 70)));
                        }
                }
                break;
            case Theme::Swamp:  // puddles and reeds
                for (int i = 0; i < 9; ++i) {
                    const sf::Vector2f p = floorPt();
                    const float rr = RF(10, 22);
                    bg.draw(circ(rr, sf::Color(35, 75, 85, 200), p, sf::Color(25, 50, 50, 200), 2.f, {1.f, 0.55f}));
                    bg.draw(circ(rr * 0.4f, sf::Color(120, 170, 180, 90), p + sf::Vector2f(-rr * 0.3f, -2), NONE, 0.f, {1.f, 0.4f}));
                }
                for (int i = 0; i < 10; ++i) {
                    const sf::Vector2f p = floorPt();
                    for (int k = -1; k <= 1; ++k)
                        bg.draw(seg(p, p + sf::Vector2f(k * 4.f, -RF(10, 16)), 1.5f, sf::Color(90, 130, 60)));
                }
                break;
            case Theme::Hall: {  // rug, hay and barrels
                const sf::Vector2f c(WIN_W / 2.f, DOOR_Y * TILE + TILE / 2.f);
                bg.draw(rect({300.f, 130.f}, sf::Color(120, 35, 35), c, 0.f, sf::Color(200, 160, 70), 3.f));
                bg.draw(rect({280.f, 110.f}, NONE, c, 0.f, sf::Color(170, 120, 50), 1.5f));
                for (int k = -3; k <= 3; ++k)
                    bg.draw(poly({c + sf::Vector2f(k * 36.f, -12), c + sf::Vector2f(k * 36.f + 12, 0),
                                  c + sf::Vector2f(k * 36.f, 12), c + sf::Vector2f(k * 36.f - 12, 0)}, sf::Color(170, 120, 50)));
                for (int i = 0; i < 5; ++i) {
                    const sf::Vector2f p = floorPt();
                    bg.draw(circ(12.f, sf::Color(200, 170, 80), p, sf::Color(150, 120, 50), 1.f, {1.3f, 0.6f}));
                    for (int k = 0; k < 6; ++k)
                        bg.draw(seg(p, p + sf::Vector2f(RF(-16, 16), RF(-6, 6)), 1.f, sf::Color(230, 200, 110)));
                }
                for (sf::Vector2f p : {sf::Vector2f(1.6f * TILE, 1.6f * TILE), {(MAP_W - 1.6f) * TILE, (MAP_H - 1.6f) * TILE}}) {
                    bg.draw(circ(13.f, sf::Color(120, 80, 40), p, sf::Color(60, 40, 20), 2.f));
                    bg.draw(circ(9.f, NONE, p, sf::Color(90, 90, 100), 1.5f));
                }
                break;
            }
            case Theme::Hell:  // lava cracks
                for (int i = 0; i < 7; ++i) {
                    sf::Vector2f a = floorPt();
                    staticLights.push_back(Light{a, 70.f, sf::Color(120, 45, 10)});
                    for (int k = 0; k < 5; ++k) {
                        const sf::Vector2f b = a + sf::Vector2f(RF(-22, 22), RF(-14, 14));
                        bg.draw(seg(a, b, 5.f, sf::Color(120, 30, 10)));
                        bg.draw(seg(a, b, 2.5f, sf::Color(255, 140, 30)));
                        bg.draw(seg(a, b, 1.f, sf::Color(255, 230, 120)));
                        a = b;
                    }
                }
                break;
            case Theme::Throne: {  // carpet and throne
                const float cx = MAP_W / 2.f * TILE;
                bg.draw(rect({60.f, (MAP_H - 2) * TILE * 1.f}, sf::Color(110, 20, 45), {cx, MAP_H * TILE / 2.f}, 0.f, sf::Color(220, 170, 60), 2.f));
                for (int k = 0; k < 7; ++k)
                    bg.draw(poly({{cx, TILE * 1.4f + k * 42.f}, {cx + 9, TILE * 1.4f + k * 42.f + 9},
                                  {cx, TILE * 1.4f + k * 42.f + 18}, {cx - 9, TILE * 1.4f + k * 42.f + 9}}, sf::Color(220, 170, 60)));
                bg.draw(rect({54.f, 30.f}, sf::Color(70, 30, 60), {cx, TILE + 14.f}, 0.f, sf::Color(220, 170, 60), 2.f));
                bg.draw(rect({70.f, 10.f}, sf::Color(90, 40, 80), {cx, TILE + 4.f}, 0.f, sf::Color(220, 170, 60), 2.f));
                for (float px : {cx - 120.f, cx + 120.f, cx - 260.f, cx + 260.f}) {
                    bg.draw(circ(14.f, sf::Color(90, 80, 100), {px, TILE * 2.2f}, sf::Color(40, 35, 50), 2.f));
                    bg.draw(circ(14.f, sf::Color(90, 80, 100), {px, (MAP_H - 2.2f) * TILE}, sf::Color(40, 35, 50), 2.f));
                }
                for (float px : {cx - 120.f, cx + 120.f})
                    staticLights.push_back(Light{{px, TILE * 2.2f}, 90.f, sf::Color(110, 40, 140)});
                break;
            }
            case Theme::Crypt: {  // tombs, candles, ghostly mist
                for (int i = 0; i < 5; ++i) {
                    const sf::Vector2f p(RF(2.5f * TILE, (MAP_W - 2.5f) * TILE), (i % 2 ? 2.f : MAP_H - 2.f) * TILE);
                    bg.draw(rect({34.f, 18.f}, sf::Color(95, 98, 110), p, 0.f, sf::Color(40, 42, 50), 2.f));
                    bg.draw(rect({28.f, 4.f}, sf::Color(120, 124, 138), p + sf::Vector2f(0, -5)));
                    bg.draw(rect({3.f, 10.f}, sf::Color(70, 72, 82), p + sf::Vector2f(0, 2)));
                    bg.draw(rect({9.f, 3.f}, sf::Color(70, 72, 82), p + sf::Vector2f(0, 0)));
                }
                for (int i = 0; i < 8; ++i) {
                    const sf::Vector2f p = floorPt();
                    bg.draw(rect({4.f, 8.f}, sf::Color(230, 225, 200), p));
                    bg.draw(circ(2.f, sf::Color(255, 220, 140), p + sf::Vector2f(0, -6)));
                    staticLights.push_back(Light{p, 45.f, sf::Color(90, 110, 140)});
                }
                for (int i = 0; i < 14; ++i)
                    bg.draw(circ(RF(14, 30), sf::Color(150, 170, 220, 18), floorPt(), NONE, 0.f, {1.6f, 0.5f}));
                break;
            }
            case Theme::Forge: {  // anvils, molten channels, scrap
                const float y = DOOR_Y * TILE + TILE / 2.f;
                for (float yy : {y - 2.f * TILE, y + 2.f * TILE}) {
                    bg.draw(rect({(MAP_W - 6) * TILE * 1.f, 12.f}, sf::Color(60, 30, 20), {WIN_W / 2.f, yy}, 0.f, sf::Color(40, 35, 35), 3.f));
                    bg.draw(rect({(MAP_W - 6) * TILE * 1.f - 4.f, 6.f}, sf::Color(255, 140, 40), {WIN_W / 2.f, yy}));
                    bg.draw(rect({(MAP_W - 6) * TILE * 1.f - 4.f, 2.f}, sf::Color(255, 230, 140), {WIN_W / 2.f, yy}));
                    for (float x = 4.f * TILE; x < (MAP_W - 3) * TILE; x += 110.f)
                        staticLights.push_back(Light{{x, yy}, 80.f, sf::Color(130, 60, 15)});
                }
                for (int i = 0; i < 3; ++i) {
                    const sf::Vector2f p = floorPt();
                    bg.draw(rect({30.f, 8.f}, sf::Color(60, 60, 70), p, 0.f, sf::Color(25, 25, 30), 1.5f));
                    bg.draw(rect({14.f, 10.f}, sf::Color(50, 50, 58), p + sf::Vector2f(0, 9)));
                    bg.draw(poly({p + sf::Vector2f(15, -4), p + sf::Vector2f(24, 0), p + sf::Vector2f(15, 4)}, sf::Color(60, 60, 70)));
                }
                for (int i = 0; i < 18; ++i)
                    bg.draw(rect({RF(4, 10), RF(2, 4)}, sf::Color(R(80, 120), R(70, 90), R(60, 80)), floorPt(), RF(0, 180)));
                break;
            }
            case Theme::Lair: {  // gold hoard, scorch marks, big bones
                for (int i = 0; i < 6; ++i)
                    bg.draw(circ(RF(18, 34), sf::Color(20, 12, 8, 90), floorPt(), NONE, 0.f, {1.f, 0.6f}));
                for (sf::Vector2f c : {sf::Vector2f(3.f * TILE, 2.2f * TILE), {(MAP_W - 3.f) * TILE, (MAP_H - 2.2f) * TILE},
                                       {(MAP_W - 4.f) * TILE, 2.f * TILE}}) {
                    bg.draw(circ(34.f, sf::Color(170, 130, 40), c, sf::Color(110, 80, 20), 2.f, {1.f, 0.55f}));
                    for (int k = 0; k < 26; ++k)
                        bg.draw(circ(3.f, sf::Color(240, R(190, 220), 70), c + sf::Vector2f(RF(-28, 28), RF(-14, 12)), sf::Color(150, 110, 30), 0.8f));
                    bg.draw(poly({c + sf::Vector2f(-6, -12), c + sf::Vector2f(-2, -20), c + sf::Vector2f(2, -12)}, sf::Color(220, 60, 80)));
                    staticLights.push_back(Light{c, 70.f, sf::Color(120, 90, 20)});
                }
                for (int i = 0; i < 3; ++i) {  // giant ribs
                    const sf::Vector2f p = floorPt();
                    for (int k = 0; k < 4; ++k)
                        bg.draw(seg(p + sf::Vector2f(k * 9.f, 0), p + sf::Vector2f(k * 9.f + 6.f, -14.f), 3.f, sf::Color(215, 205, 180)));
                    bg.draw(seg(p + sf::Vector2f(-4, 0), p + sf::Vector2f(34, 0), 3.f, sf::Color(200, 190, 165)));
                }
                break;
            }
        }

        // walls: brick pattern
        for (int ty = 0; ty < MAP_H; ++ty) {
            for (int tx = 0; tx < MAP_W; ++tx) {
                if (!(tx == 0 || ty == 0 || tx == MAP_W - 1 || ty == MAP_H - 1)) continue;
                const float x = static_cast<float>(tx * TILE), y = static_cast<float>(ty * TILE);
                sf::RectangleShape back({TILE * 1.f, TILE * 1.f});
                back.setPosition(x, y);
                back.setFillColor(shade(r.wall, -30));
                bg.draw(back);
                for (int row = 0; row < 4; ++row) {
                    const float off = (row + ty) % 2 ? 0.f : 10.f;
                    for (float bx = -off; bx < TILE; bx += 20.f) {
                        const float l = std::max(bx, 0.f), rgt = std::min(bx + 19.f, TILE - 1.f);
                        if (rgt <= l) continue;
                        const sf::Color bc = shade(r.wall, R(-8, 10));
                        sf::RectangleShape b({rgt - l, 9.f});
                        b.setPosition(x + l, y + row * 10.f);
                        b.setFillColor(bc);
                        bg.draw(b);
                        sf::RectangleShape h({rgt - l, 1.f});
                        h.setPosition(x + l, y + row * 10.f);
                        h.setFillColor(shade(bc, 22));
                        bg.draw(h);
                    }
                }
            }
        }
        // repeating brick tile (2x2 wall tiles) for the screen margins
        wallTex.clear(shade(r.wall, -30));
        for (int row = 0; row < 8; ++row) {
            const float off = row % 2 ? 0.f : 10.f;
            for (float bx = -off; bx < 2.f * TILE; bx += 20.f) {
                const float l = std::max(bx, 0.f), rgt = std::min(bx + 19.f, 2.f * TILE);
                if (rgt <= l) continue;
                const sf::Color bc = shade(r.wall, R(-8, 10));
                sf::RectangleShape b({rgt - l, 9.f});
                b.setPosition(l, row * 10.f);
                b.setFillColor(bc);
                wallTex.draw(b);
                sf::RectangleShape h({rgt - l, 1.f});
                h.setPosition(l, row * 10.f);
                h.setFillColor(shade(bc, 22));
                wallTex.draw(h);
            }
        }
        wallTex.display();

        // darker inner edge of the wall ring gives a bit of depth
        sf::RectangleShape edge({(MAP_W - 2) * TILE * 1.f, (MAP_H - 2) * TILE * 1.f});
        edge.setPosition(TILE, TILE);
        edge.setFillColor(NONE);
        edge.setOutlineThickness(3.f);
        edge.setOutlineColor(sf::Color(0, 0, 0, 120));
        bg.draw(edge);

        // torch brackets
        torches.clear();
        for (int x : {3, 8, 13, 17}) torches.push_back({x * TILE + TILE / 2.f, TILE * 0.55f});
        for (int x : {5, 14}) torches.push_back({x * TILE + TILE / 2.f, (MAP_H - 1) * TILE + TILE * 0.45f});
        for (sf::Vector2f p : torches) {
            bg.draw(rect({6.f, 12.f}, sf::Color(60, 45, 35), p + sf::Vector2f(0, 8), 0.f, sf::Color(25, 20, 15), 1.f));
            bg.draw(rect({10.f, 4.f}, sf::Color(90, 70, 50), p + sf::Vector2f(0, 2), 0.f, sf::Color(25, 20, 15), 1.f));
        }
        bg.display();
    }

    // ----- rooms and flow -----
    void loadRoom(int idx) {
        roomIdx = idx;
        const RoomDef& rd = room();
        enemies.clear();
        staticLights.clear();
        clearEffects();
        ambient.clear();
        hasTarget = false;
        battleIdx = -1;
        state = State::Exploring;
        hero.pos = sf::Vector2f(1.5f * TILE, DOOR_Y * TILE + TILE / 2.f);
        hero.facing = 1.f;

        for (int i = 0; i < rd.count; ++i) {
            const EnemyStats& st = ENEMIES[static_cast<int>(rd.enemies[i])];
            sf::Vector2f p;
            if (st.boss) {
                p = sf::Vector2f(MAP_W / 2.f * TILE, 2.7f * TILE);
            } else {
                for (int attempt = 0; attempt < 300; ++attempt) {
                    p = sf::Vector2f(randInt(3, MAP_W - 3) * TILE + TILE / 2.f,
                                     randInt(1, MAP_H - 2) * TILE + TILE / 2.f);
                    if (length(p - hero.pos) >= 4.f * TILE && !overlapsEnemy(p)) break;
                }
            }
            Enemy e{};
            e.kind = rd.enemies[i];
            e.hp = e.maxHp = static_cast<int>(st.hp * diff().hpMul);
            e.atk = static_cast<int>(std::round(st.atk * diff().atkMul));
            e.def = st.def;
            e.mr = st.mr;
            e.pos = p;
            e.alive = true;
            e.facing = -1.f;
            e.animOffset = randFloat(0.f, 10.f);
            enemies.push_back(e);
        }
        buildBackground();
        fade = 1.f;
        audio.startMusic(rd.musicPitch);
        addLog(std::string("Entered ") + rd.title);
        if (rd.enemies[0] == EnemyKind::Queen) addLog("A cold voice echoes: \"Kneel, mortal.\"");
        if (rd.enemies[0] == EnemyKind::Dragon) addLog("Something huge breathes in the dark...");
    }

    // Derives every secondary stat from the four attributes, the level and loot bonuses.
    static void deriveStats(Hero& h) {
        const ClassStats& c = CLASSES[static_cast<int>(h.cls)];
        const int* a = h.attr;
        h.maxHp = c.baseHp + 8 * a[CON] + 5 * (h.level - 1) + h.bonusHp;
        h.maxMp = (c.usesMana ? 10 + 5 * a[INT] : 14 + 3 * a[CON]) + h.bonusMp;
        h.atk   = c.baseAtk + (h.cls == ClassType::Archer ? a[STR] + 2 * a[DEX] : 2 * a[STR] + a[DEX] / 2) + h.bonusAtk;
        h.mag   = c.baseMag + 2 * a[INT] + h.bonusMag;
        h.def   = c.baseDef + a[CON] / 2 + h.bonusDef;
        h.mr    = c.baseMr + a[INT] / 2 + h.bonusMr;
        h.crit  = std::min(60, c.baseCrit + a[DEX]);
        h.dodge = std::min(40, c.baseDodge + a[DEX] / 2);
    }

    // Recomputes stats; any growth of max HP / MP is also added to the current value.
    void recalcStats() {
        const int oldHp = hero.maxHp, oldMp = hero.maxMp;
        deriveStats(hero);
        hero.hp = std::min(hero.maxHp, hero.hp + std::max(0, hero.maxHp - oldHp));
        hero.mp = std::min(hero.maxMp, hero.mp + std::max(0, hero.maxMp - oldMp));
    }

    void startGame(ClassType c) {
        const ClassStats& s = CLASSES[static_cast<int>(c)];
        hero = Hero{};
        hero.cls = c;
        hero.level = 1;
        hero.xpNext = 20;
        for (int i = 0; i < ATTR_COUNT; ++i) hero.attr[i] = s.attrs[i];
        deriveStats(hero);
        hero.hp = hero.maxHp;
        hero.mp = hero.maxMp;
        hero.potions = diff().potions;
        log.clear();
        turnCount = 0;
        addLog(std::string("You are a ") + s.name + ". Good luck.");
        audio.play(Sfx::Click);
        loadRoom(0);
        state = State::Exploring;
    }

    void nextRoom() {
        if (roomIdx + 1 >= ROOM_COUNT) return;
        addLog("You step through the door...");
        audio.play(Sfx::Door, 60.f);
        loadRoom(roomIdx + 1);
    }

    int potionHeal() const { return 25 + hero.maxHp / 5; }

    void usePotionExploring() {
        if (hero.potions <= 0) { addLog("You have no potions left!"); audio.play(Sfx::Error); return; }
        if (hero.hp >= hero.maxHp) { addLog("You are already at full health."); audio.play(Sfx::Error); return; }
        --hero.potions;
        const int before = hero.hp;
        hero.hp = std::min(hero.maxHp, hero.hp + potionHeal());
        addLog("You drink a potion (+" + std::to_string(hero.hp - before) + " HP).");
        floatText(hero.pos + sf::Vector2f(0, -25), "+" + std::to_string(hero.hp - before), sf::Color(110, 255, 120));
        burst(hero.pos, 18, sf::Color(120, 255, 140), 20.f, 60.f, 1.5f, 3.f, 0.8f, -40.f, true);
        audio.play(Sfx::Heal);
    }

    // ----- character sheet / level up -----
    void openCharacter(bool levelUp) {
        charLevelUp = levelUp;
        for (int& p : pending) p = 0;
        hasTarget = false;
        state = State::Character;
        audio.play(levelUp ? Sfx::Pickup : Sfx::Click);
    }

    int pendingTotal() const { return pending[0] + pending[1] + pending[2] + pending[3]; }

    void addPoint(int a, int d) {
        if (d > 0 && pendingTotal() >= hero.statPoints) { audio.play(Sfx::Error); return; }
        if (d < 0 && pending[a] <= 0) { audio.play(Sfx::Error); return; }
        pending[a] += d;
        audio.play(Sfx::Click, 60.f, 0.f);
    }

    void closeCharacter(bool apply) {
        if (apply && pendingTotal() > 0) {
            for (int i = 0; i < ATTR_COUNT; ++i) hero.attr[i] += pending[i];
            hero.statPoints -= pendingTotal();
            recalcStats();
            addLog("Attributes raised. You feel stronger.");
            burst(hero.pos, 30, sf::Color(255, 220, 100), 30.f, 120.f, 1.5f, 3.f, 1.f, -40.f, true);
            audio.play(Sfx::LevelUp, 60.f);
        } else {
            audio.play(Sfx::Click);
        }
        for (int& p : pending) p = 0;
        state = State::Exploring;
    }

    // ----- exploration -----
    void updateExploring(float dt) {
        using K = sf::Keyboard;
        sf::Vector2f dir(0.f, 0.f);
        if (window.hasFocus()) {
            if (K::isKeyPressed(K::A) || K::isKeyPressed(K::Left))  dir.x -= 1.f;
            if (K::isKeyPressed(K::D) || K::isKeyPressed(K::Right)) dir.x += 1.f;
            if (K::isKeyPressed(K::W) || K::isKeyPressed(K::Up))    dir.y -= 1.f;
            if (K::isKeyPressed(K::S) || K::isKeyPressed(K::Down))  dir.y += 1.f;
        }

        if (dir.x != 0.f || dir.y != 0.f) {
            hasTarget = false;                 // keyboard overrides click-to-move
        } else if (hasTarget) {
            dir = target - hero.pos;
            if (length(dir) < 3.f) {
                hasTarget = false;
                dir = sf::Vector2f(0.f, 0.f);
            }
        }

        const sf::Vector2f before = hero.pos;
        moveWithSlide(hero.pos, normalized(dir) * (PLAYER_SPEED * dt), PLAYER_R);
        hero.moving = length(hero.pos - before) > 0.1f;
        if (hasTarget && !hero.moving) hasTarget = false;   // stuck on a wall
        if (hero.moving) {
            hero.walk += dt * 13.f;
            if (std::fabs(dir.x) > 0.1f) hero.facing = dir.x > 0.f ? 1.f : -1.f;
            hero.stepTimer -= dt;
            if (hero.stepTimer <= 0.f) {
                hero.stepTimer = 0.22f;
                particles.push_back(Particle{hero.pos + sf::Vector2f(0, 16), {randFloat(-10, 10), randFloat(-15, -5)},
                                             0.5f, 0.5f, 2.5f, 0.f, 0.95f, sf::Color(200, 190, 170, 120), false});
            }
        }
        if (hero.safeTimer > 0.f) hero.safeTimer -= dt;

        if (doorOpen() && hero.pos.x > (MAP_W - 1) * TILE) {
            nextRoom();
            return;
        }

        updateEnemies(dt);

        if (hero.safeTimer > 0.f) return;
        for (int i = 0; i < static_cast<int>(enemies.size()); ++i) {
            const Enemy& e = enemies[i];
            const float reach = statsOf(e).boss ? 40.f : PLAYER_R + ENEMY_R + 4.f;
            if (e.alive && length(e.pos - hero.pos) < reach) {
                startBattle(i);
                return;
            }
        }
    }

    void updateEnemies(float dt) {
        for (Enemy& e : enemies) {
            if (!e.alive || statsOf(e).boss) continue;

            const sf::Vector2f toHero = hero.pos - e.pos;
            e.aggro = hero.safeTimer <= 0.f && length(toHero) < AGGRO_RANGE;

            float speed = ENEMY_SPEED;
            if (e.aggro) {
                e.dir = normalized(toHero);
                speed = ENEMY_CHASE_SPEED;
            } else {
                e.timer -= dt;
                if (e.timer <= 0.f) {
                    e.timer = randFloat(0.6f, 1.6f);
                    if (chance(25)) {
                        e.dir = sf::Vector2f(0.f, 0.f);
                    } else {
                        const float a = randFloat(0.f, 2.f * PI);
                        e.dir = sf::Vector2f(std::cos(a), std::sin(a));
                    }
                }
            }
            if (std::fabs(e.dir.x) > 0.1f) e.facing = e.dir.x > 0.f ? 1.f : -1.f;

            const sf::Vector2f before = e.pos;
            moveWithSlide(e.pos, e.dir * (speed * dt), ENEMY_R);
            if (e.pos == before && length(e.dir) > 0.f)
                e.timer = 0.f;                 // hit a wall: pick a new direction next frame
        }
    }

    // ----- battle -----
    sf::Vector2f heroStagePos() const {
        float x = HERO_STAGE_POS.x;
        if (battleIntro > 0.f) x -= 320.f * (battleIntro / BATTLE_INTRO_TIME);
        if (heroLunge > 0.f) x += std::sin((1.f - heroLunge / 0.35f) * PI) * 70.f;
        return {x, HERO_STAGE_POS.y};
    }

    sf::Vector2f enemyStagePos() const {
        float x = ENEMY_STAGE_POS.x;
        if (battleIntro > 0.f) x += 320.f * (battleIntro / BATTLE_INTRO_TIME);
        if (enemyLunge > 0.f) x -= std::sin((1.f - enemyLunge / 0.35f) * PI) * 70.f;
        return {x, ENEMY_STAGE_POS.y};
    }

    // Visual "alternate form" of a sprite: phased wraith, hardened golem, flying dragon, enraged queen.
    bool altForm(const Enemy& e) const {
        switch (e.kind) {
            case EnemyKind::Wraith: return e.phaseTurns > 0;
            case EnemyKind::Golem:  return e.shieldTurns > 0;
            default:                return e.phase2;
        }
    }

    void startBattle(int idx) {
        battleIdx = idx;
        state = State::Battle;
        hasTarget = false;
        clearEffects();
        Enemy& e = enemies[idx];
        const EnemyStats& st = statsOf(e);
        battleIntro = BATTLE_INTRO_TIME;
        flashWhite = 1.f;
        enemyDelay = -1.f;
        endTimer = -1.f;
        result = BattleResult::None;
        heroLunge = enemyLunge = heroFlash = enemyFlash = enemyDeath = 0.f;
        hero.skillCd[0] = hero.skillCd[1] = 0;
        hero.defending = false;
        hero.mp = hero.maxMp;                  // stamina / mana is refilled before every fight
        // fresh fight: the enemy's temporary effects are gone
        e.shieldTurns = e.phaseTurns = e.poisonTurns = e.burnTurns = e.weakTurns = 0;
        e.stunned = e.frozen = false;
        for (int& c : e.cd) c = st.boss ? 1 : randInt(0, 1);
        e.intent = Intent::Attack;
        if (!st.boss) chooseIntent(e);
        shownHeroHp = ghostHeroHp = static_cast<float>(hero.hp);
        shownEnemyHp = ghostEnemyHp = static_cast<float>(e.hp);
        if (e.kind == EnemyKind::Queen) {
            addLog("The Demon Queen rises from her throne!");
            audio.play(Sfx::Roar);
            shake = 10.f;
        } else if (e.kind == EnemyKind::Dragon) {
            addLog("The Red Dragon awakens, smoke curling from its jaws!");
            audio.play(Sfx::Roar);
            shake = 12.f;
        } else {
            addLog("A " + std::string(st.name) + " attacks!");
            audio.play(Sfx::Encounter, 70.f);
        }
    }

    bool busy() const { return battleIntro > 0.f || enemyDelay > 0.f || endTimer > 0.f; }

    int heroAttackPower() const {
        float a = static_cast<float>(hero.atk);
        if (heroRaging()) a *= 1.5f;
        if (hero.weakTurns > 0) a *= 0.7f;
        return static_cast<int>(a);
    }

    int heroSpellPower() const {
        float a = static_cast<float>(hero.mag);
        if (hero.weakTurns > 0) a *= 0.7f;
        return static_cast<int>(a);
    }

    int heroDef() const { return hero.sunderTurns > 0 ? hero.def / 2 : hero.def; }

    int effDef(const Enemy& e) const { return e.def + (e.shieldTurns > 0 ? 8 : 0); }

    // Chance that a physical attack misses this enemy (bats are evasive, a flying dragon is hard to reach).
    int enemyEvasion(const Enemy& e) const {
        return statsOf(e).dodge + (e.kind == EnemyKind::Dragon && e.phase2 ? 25 : 0);
    }

    // Rolls one hero hit against the current enemy and shows it. Returns damage (0 = missed).
    int heroHit(float mult, float delay = 0.f, bool sound = true, bool magic = false) {
        Enemy& e = enemies[battleIdx];
        const sf::Vector2f p = ENEMY_STAGE_POS + sf::Vector2f(0.f, -50.f);
        if (!magic && chance(enemyEvasion(e))) {
            floatText(p, "MISS", sf::Color(200, 200, 200), 20, delay);
            if (sound) playLater(Sfx::Dodge, delay + 0.05f);
            return 0;
        }
        const bool crit = chance(hero.crit);
        float a = (magic ? heroSpellPower() : heroAttackPower()) * mult;
        if (crit) a *= magic ? 1.5f : 1.6f;
        if (!magic && e.phaseTurns > 0) a *= 0.4f;     // a phased wraith barely feels weapons
        const int dmg = dmgTo(a, magic ? e.mr : effDef(e));
        e.hp -= dmg;
        const sf::Color col = magic ? sf::Color(170, 200, 255) : sf::Color::White;
        if (crit) floatText(p, "CRIT " + std::to_string(dmg) + "!", sf::Color(255, 220, 60), 26, delay);
        else      floatText(p, std::to_string(dmg), col, 22, delay);
        if (sound) playLater(crit ? Sfx::Crit : Sfx::Hit, delay + 0.08f);
        return dmg;
    }

    void onEnemyHitFx(float strength) {
        enemyFlash = 0.22f;
        shake = std::max(shake, strength);
        burst(ENEMY_STAGE_POS, 16, sf::Color(255, 240, 200), 80.f, 240.f, 1.5f, 3.5f, 0.45f, 300.f, true);
    }

    void shoot(ProjKind k, float delay = 0.f, float dur = 0.25f) {
        projectiles.push_back(Projectile{HERO_STAGE_POS + sf::Vector2f(30, -10),
                                         ENEMY_STAGE_POS + sf::Vector2f(-10.f, randFloat(-20, 10)), 0.f, dur, delay, k});
    }

    void stunEnemy(Enemy& e, bool frozen) {
        (frozen ? e.frozen : e.stunned) = true;
        floatText(ENEMY_STAGE_POS + sf::Vector2f(0, -90), frozen ? "FROZEN" : "STUNNED",
                  frozen ? sf::Color(150, 230, 255) : sf::Color(150, 200, 255), 18, 0.2f);
        if (e.intent == Intent::Heavy) addLog("Its attack is interrupted!");
    }

    // Uses one of the two class skills. Returns false if nothing happened.
    bool useSkill(int idx) {
        Enemy& e = enemies[battleIdx];
        const std::string name = statsOf(e).name;
        switch (hero.cls) {
            case ClassType::Swordsman:
                if (idx == 0) {
                    heroLunge = 0.35f;
                    const int d = heroHit(2.f);
                    onEnemyHitFx(10.f);
                    burst(ENEMY_STAGE_POS, 24, sf::Color(140, 190, 255), 100.f, 300.f, 2.f, 4.f, 0.5f, 0.f, true);
                    std::string msg = d > 0 ? "POWER STRIKE! " + std::to_string(d) + " damage." : "Power Strike misses!";
                    if (d > 0 && e.hp > 0 && chance(40)) { stunEnemy(e, false); msg += " Stunned!"; }
                    addLog(msg);
                    audio.play(Sfx::Swing);
                } else {
                    const int before = hero.hp;
                    hero.hp = std::min(hero.maxHp, hero.hp + hero.maxHp / 4);
                    hero.poisonTurns = hero.burnTurns = hero.weakTurns = hero.sunderTurns = 0;
                    addLog("RALLY! +" + std::to_string(hero.hp - before) + " HP, ailments cured.");
                    floatText(HERO_STAGE_POS + sf::Vector2f(0, -70), "+" + std::to_string(hero.hp - before), sf::Color(110, 255, 120), 22);
                    burst(HERO_STAGE_POS, 34, sf::Color(255, 230, 140), 30.f, 120.f, 2.f, 4.f, 1.f, -80.f, true);
                    audio.play(Sfx::Heal);
                }
                return true;
            case ClassType::Archer:
                if (idx == 0) {
                    int total = 0;
                    for (int i = 0; i < 3; ++i) {
                        const float delay = 0.12f * i;
                        shoot(ProjKind::Arrow, delay, 0.22f);
                        total += heroHit(0.8f, delay + 0.22f);
                        playLater(Sfx::Swing, delay);
                    }
                    enemyFlash = 0.5f;
                    shake = std::max(shake, 6.f);
                    addLog("VOLLEY! Three arrows deal " + std::to_string(total) + " damage.");
                } else {
                    shoot(ProjKind::Venom, 0.f, 0.25f);
                    playLater(Sfx::Swing, 0.f);
                    const int d = heroHit(1.f, 0.25f);
                    if (d > 0) {
                        e.poisonTurns = 4;
                        e.poisonDmg = 3 + hero.attr[DEX];
                        addLog("VENOM ARROW! " + std::to_string(d) + " damage, the " + name + " is poisoned.");
                        floatText(ENEMY_STAGE_POS + sf::Vector2f(0, -90), "POISONED", sf::Color(150, 255, 90), 16, 0.3f);
                        playLater(Sfx::Bubble, 0.3f);
                    } else {
                        addLog("The venom arrow misses!");
                    }
                }
                return true;
            case ClassType::Berserker:
                if (idx == 0) {
                    const int cost = std::max(1, hero.maxHp * 10 / 100);
                    if (hero.hp <= cost) {
                        addLog("You are too weak to use Frenzy!");
                        audio.play(Sfx::Error);
                        return false;
                    }
                    hero.hp -= cost;
                    heroFlash = 0.15f;
                    heroLunge = 0.35f;
                    floatText(HERO_STAGE_POS + sf::Vector2f(0, -60), "-" + std::to_string(cost), sf::Color(255, 120, 100), 16);
                    const int d = heroHit(2.5f);
                    onEnemyHitFx(12.f);
                    burst(ENEMY_STAGE_POS, 30, sf::Color(255, 80, 50), 100.f, 320.f, 2.f, 4.5f, 0.55f, 200.f, true);
                    addLog("FRENZY! You bleed " + std::to_string(cost) + " and deal " + std::to_string(d) + ".");
                    audio.play(Sfx::Roar, 60.f);
                } else {
                    e.weakTurns = 3;
                    addLog("WAR CRY! The " + name + " cowers (-30% damage).");
                    floatText(ENEMY_STAGE_POS + sf::Vector2f(0, -90), "WEAKENED", sf::Color(255, 170, 90), 18);
                    burst(HERO_STAGE_POS, 30, sf::Color(255, 120, 60), 60.f, 200.f, 2.f, 4.f, 0.7f, 0.f, true);
                    shake = std::max(shake, 8.f);
                    audio.play(Sfx::Roar);
                }
                return true;
            case ClassType::Mage:
                if (idx == 0) {
                    shoot(ProjKind::Fireball, 0.f, 0.3f);
                    audio.play(Sfx::Fire);
                    const int d = heroHit(2.f, 0.3f, true, true);
                    e.burnTurns = 3;
                    e.burnDmg = 3 + hero.mag / 5;
                    enemyFlash = 0.5f;
                    shake = std::max(shake, 8.f);
                    addLog("FIREBALL! " + std::to_string(d) + " damage, the " + name + " is burning.");
                    floatText(ENEMY_STAGE_POS + sf::Vector2f(0, -90), "BURNING", sf::Color(255, 150, 60), 16, 0.35f);
                } else {
                    shoot(ProjKind::Frost, 0.f, 0.25f);
                    audio.play(Sfx::Frost);
                    const int d = heroHit(1.3f, 0.25f, true, true);
                    std::string msg = "FROST LANCE! " + std::to_string(d) + " damage.";
                    if (e.hp > 0 && chance(45)) { stunEnemy(e, true); msg += " Frozen solid!"; }
                    enemyFlash = 0.4f;
                    addLog(msg);
                }
                return true;
        }
        return false;
    }

    void battleAction(int choice) {
        if (state != State::Battle || busy()) return;
        Enemy& e = enemies[battleIdx];
        const EnemyStats& st = statsOf(e);
        bool acted = false;

        switch (choice) {
            case 1:
                if (hero.cls == ClassType::Mage) {
                    shoot(ProjKind::Arcane, 0.f, 0.2f);
                    audio.play(Sfx::Zap, 70.f);
                    const int d = heroHit(0.8f, 0.2f, true, true);
                    enemyFlash = 0.4f;
                    addLog("Arcane Bolt hits the " + std::string(st.name) + " for " + std::to_string(d) + ".");
                } else {
                    heroLunge = 0.35f;
                    const int d = heroHit(1.f);
                    if (d > 0) {
                        onEnemyHitFx(5.f);
                        addLog("You hit the " + std::string(st.name) + " for " + std::to_string(d) + ".");
                    } else {
                        addLog("The " + std::string(st.name) + " evades your attack!");
                    }
                    audio.play(Sfx::Swing, 60.f);
                }
                acted = true;
                break;
            case 2:
            case 3: {
                const int idx = choice - 2;
                const SkillDef& sk = info().skills[idx];
                if (hero.skillCd[idx] > 0) {
                    addLog(std::string(sk.name) + " is recharging (" + std::to_string(hero.skillCd[idx]) +
                           (hero.skillCd[idx] == 1 ? " turn)." : " turns)."));
                    audio.play(Sfx::Error);
                    return;
                }
                if (hero.mp < sk.cost) {
                    addLog(std::string("Not enough ") + resName() + " for " + sk.name + ". Defend to recover.");
                    audio.play(Sfx::Error);
                    return;
                }
                acted = useSkill(idx);
                if (acted) {
                    hero.skillCd[idx] = sk.cooldown;
                    hero.mp -= sk.cost;
                }
                break;
            }
            case 4: {
                hero.defending = true;
                const int gain = std::min(hero.maxMp - hero.mp, 8);
                hero.mp += gain;
                addLog("You raise your guard" + (gain > 0 ? " and catch your breath (+" + std::to_string(gain) + " " + resName() + ")." : "."));
                floatText(HERO_STAGE_POS + sf::Vector2f(0, -70), "GUARD", sf::Color(150, 200, 255), 18);
                burst(HERO_STAGE_POS, 14, sf::Color(150, 200, 255), 40.f, 90.f, 2.f, 3.f, 0.6f, 0.f, true);
                audio.play(Sfx::Shield);
                acted = true;
                break;
            }
            case 5:
                if (hero.potions <= 0) {
                    addLog("You have no potions left!");
                    audio.play(Sfx::Error);
                    return;
                }
                if (hero.hp >= hero.maxHp) {
                    addLog("You are already at full health.");
                    audio.play(Sfx::Error);
                    return;
                } else {
                    --hero.potions;
                    const int before = hero.hp;
                    hero.hp = std::min(hero.maxHp, hero.hp + potionHeal());
                    addLog("You drink a potion (+" + std::to_string(hero.hp - before) + " HP).");
                    floatText(HERO_STAGE_POS + sf::Vector2f(0, -70), "+" + std::to_string(hero.hp - before),
                              sf::Color(110, 255, 120), 22);
                    burst(HERO_STAGE_POS + sf::Vector2f(0, 30), 30, sf::Color(120, 255, 140), 20.f, 80.f, 2.f, 4.f, 1.f, -90.f, true);
                    audio.play(Sfx::Heal);
                    acted = true;
                }
                break;
            case 6:
                if (st.boss) {
                    addLog(std::string("There is no escape from the ") + st.name + "!");
                    audio.play(Sfx::Error);
                    return;
                }
                if (chance(fleeChance())) {
                    addLog("You escaped!");
                    audio.play(Sfx::Flee);
                    result = BattleResult::Fled;
                    endTimer = 0.45f;
                    return;
                }
                addLog("You failed to escape!");
                audio.play(Sfx::Error);
                acted = true;
                break;
            default:
                return;
        }

        if (!acted) return;
        ++turnCount;
        if (e.hp <= 0) {
            winBattle();
            return;
        }
        enemyDelay = ENEMY_TURN_DELAY + (hero.cls == ClassType::Archer && choice == 2 ? 0.35f : 0.f);
    }

    int fleeChance() const { return std::min(85, 40 + 2 * hero.attr[DEX]); }

    // Returns false if the attack was dodged.
    bool damageHero(int dmg, bool canDodge = true) {
        const sf::Vector2f p = HERO_STAGE_POS + sf::Vector2f(0.f, -60.f);
        if (canDodge && chance(hero.dodge)) {
            addLog("You dodge the attack!");
            floatText(p, "DODGE", sf::Color(180, 255, 180), 20);
            audio.play(Sfx::Dodge);
            return false;
        }
        if (hero.defending) {
            const float keep = hero.cls == ClassType::Swordsman ? 0.2f : 0.4f;
            dmg = std::max(1, static_cast<int>(dmg * keep));
            floatText(p + sf::Vector2f(0, -24), "BLOCKED", sf::Color(150, 200, 255), 14);
            audio.play(Sfx::Shield, 60.f);
        }
        hero.hp -= dmg;
        heroFlash = 0.25f;
        shake = std::max(shake, hero.defending ? 3.f : 7.f);
        floatText(p, "-" + std::to_string(dmg), sf::Color(255, 90, 80), 22);
        burst(HERO_STAGE_POS, 14, sf::Color(220, 40, 40), 60.f, 200.f, 1.5f, 3.5f, 0.5f, 300.f);
        audio.play(Sfx::Hurt);
        return true;
    }

    // Damage an enemy attack would do before random spread, dodge and blocking.
    int enemyRawDamage(const Enemy& e, float mult, bool magic) const {
        const float a = e.atk * mult * (e.weakTurns > 0 ? 0.7f : 1.f);
        return std::max(1, static_cast<int>(std::max(a * 0.25f, a - (magic ? hero.mr : heroDef()))));
    }

    int enemyDamage(const Enemy& e, float mult, bool magic) const {
        return std::max(1, enemyRawDamage(e, mult, magic) + randInt(-2, 2));
    }

    float heavyMult(const Enemy& e) const {
        switch (e.kind) {
            case EnemyKind::Skeleton: return 1.9f;
            case EnemyKind::Ogre:     return 2.5f;
            case EnemyKind::Golem:    return 2.3f;
            case EnemyKind::Dragon:   return e.phase2 ? 2.6f : 2.3f;
            default:                  return 2.2f;
        }
    }
    bool heavyMagic(const Enemy& e) const { return e.kind == EnemyKind::Dragon || e.kind == EnemyKind::Queen; }

    const char* heavyName(const Enemy& e) const {
        switch (e.kind) {
            case EnemyKind::Skeleton: return "Bone Crusher";
            case EnemyKind::Ogre:     return "Club Smash";
            case EnemyKind::Golem:    return "Quake";
            case EnemyKind::Dragon:   return "Fire Breath";
            default:                  return "Dark Hellfire";
        }
    }

    // Picks what the enemy does next turn. The choice is shown to the player so they can react.
    void chooseIntent(Enemy& e) {
        const bool lowHp = e.hp < e.maxHp * 6 / 10;
        auto ready = [&](int i, int pct) { return e.cd[i] == 0 && chance(pct); };
        Intent in = Intent::Attack;
        switch (e.kind) {
            case EnemyKind::Slime:
                if (lowHp && ready(0, 70))                         in = Intent::Heal;
                else if (hero.sunderTurns == 0 && ready(1, 40))    in = Intent::Sunder;
                break;
            case EnemyKind::Bat:
                if (e.hp < e.maxHp * 7 / 10 && ready(1, 60))       in = Intent::Drain;
                else if (ready(0, 50))                             in = Intent::Flurry;
                break;
            case EnemyKind::Skeleton:
                if (e.shieldTurns == 0 && ready(0, 55))            in = Intent::Shield;
                else if (ready(1, 40))                             in = Intent::Heavy;
                break;
            case EnemyKind::Lizard:
                if (hero.poisonTurns == 0 && ready(0, 65))         in = Intent::Poison;
                else if (ready(1, 35))                             in = Intent::Flurry;
                break;
            case EnemyKind::Shaman:
                if (lowHp && ready(0, 75))                         in = Intent::Heal;
                else if (hero.weakTurns == 0 && ready(1, 60))      in = Intent::Curse;
                break;
            case EnemyKind::Wraith:
                if (e.phaseTurns == 0 && ready(0, 55))             in = Intent::Phase;
                else if (ready(1, 55))                             in = Intent::Drain;
                break;
            case EnemyKind::Ogre:
                if (ready(0, 60))                                  in = Intent::Heavy;
                break;
            case EnemyKind::Golem:
                if (e.shieldTurns == 0 && ready(0, 50))            in = Intent::Shield;
                else if (ready(1, 55))                             in = Intent::Heavy;
                break;
            case EnemyKind::Dragon:
                if (!e.phase2 && e.hp <= e.maxHp / 2)              in = Intent::Fly;
                else if (ready(0, 60))                             in = Intent::Heavy;
                else if (hero.sunderTurns == 0 && ready(1, 55))    in = Intent::Sunder;
                break;
            case EnemyKind::Demon:
                if (ready(0, 60))                                  in = Intent::Fire;
                else if (e.hp > e.maxHp / 2 && ready(1, 35))       in = Intent::Pact;
                break;
            case EnemyKind::Queen:
                if (!e.phase2 && e.hp <= e.maxHp / 2)              in = Intent::Fly;
                else if (ready(0, 55))                             in = Intent::Heavy;
                else if (!e.phase2 && hero.weakTurns == 0 && ready(1, 50)) in = Intent::Curse;
                else if (e.phase2 && ready(1, 60))                 in = Intent::Drain;
                break;
        }
        e.intent = in;
        if (in == Intent::Heavy) {
            switch (e.kind) {
                case EnemyKind::Ogre:     addLog("The Ogre raises its club high... (Defend!)"); break;
                case EnemyKind::Golem:    addLog("The Golem lifts both fists... (Defend!)"); break;
                case EnemyKind::Skeleton: addLog("The Skeleton winds up a heavy blow..."); break;
                case EnemyKind::Dragon:   addLog("The Dragon draws a deep breath... (Defend!)"); break;
                default:                  addLog("The Queen gathers dark fire... (Defend!)"); break;
            }
            audio.play(Sfx::Charge);
        }
    }

    // Short text shown on the enemy plate describing its next move.
    std::string intentText(const Enemy& e, sf::Color& col) const {
        const bool mag = statsOf(e).magicBasic;
        const std::string hit = " ~" + std::to_string(enemyRawDamage(e, 1.f, mag));
        col = sf::Color(255, 200, 160);
        switch (e.intent) {
            case Intent::Attack: return std::string(mag ? "Magic attack" : "Attack") + hit;
            case Intent::Heavy:
                col = sf::Color(255, 90, 70);
                return std::string(heavyName(e)) + " ~" + std::to_string(enemyRawDamage(e, heavyMult(e), heavyMagic(e))) + "  DEFEND!";
            case Intent::Heal:   col = sf::Color(120, 255, 140); return e.kind == EnemyKind::Slime ? "Regenerate" : "Mend wounds";
            case Intent::Shield: col = sf::Color(230, 225, 200); return e.kind == EnemyKind::Golem ? "Harden (+8 DEF)" : "Bone Shield (+8 DEF)";
            case Intent::Poison: col = sf::Color(150, 255, 90);  return "Venom Bite" + std::string(" ~") + std::to_string(enemyRawDamage(e, 0.8f, false)) + " +poison";
            case Intent::Fire:   col = sf::Color(255, 150, 60);  return "Hellfire ~" + std::to_string(enemyRawDamage(e, 1.3f, true)) + " +burn";
            case Intent::Curse:  col = sf::Color(200, 130, 255); return "Hex: weaken you";
            case Intent::Drain:  col = sf::Color(255, 90, 120);
                return "Life Drain ~" + std::to_string(enemyRawDamage(e, e.kind == EnemyKind::Bat ? 0.9f : 1.f, e.kind != EnemyKind::Bat));
            case Intent::Phase:  col = sf::Color(150, 210, 255); return "Phase out (weapons -60%)";
            case Intent::Flurry: return "Flurry 3x ~" + std::to_string(enemyRawDamage(e, 0.5f, false));
            case Intent::Sunder: col = sf::Color(255, 180, 90);
                return std::string(e.kind == EnemyKind::Slime ? "Acid" : "Tail Sweep") + " ~" +
                       std::to_string(enemyRawDamage(e, e.kind == EnemyKind::Slime ? 0.7f : 1.2f, false)) + " -DEF";
            case Intent::Pact:   col = sf::Color(255, 80, 80);   return "Dark Pact (+ATK)";
            case Intent::Fly:    col = sf::Color(255, 80, 80);   return e.kind == EnemyKind::Dragon ? "Take flight!" : "ASCEND!";
        }
        return "";
    }

    void enemyBasicAttack(Enemy& e, float mult = 1.f) {
        enemyLunge = 0.35f;
        const bool mag = statsOf(e).magicBasic;
        if (mag) projectiles.push_back(Projectile{ENEMY_STAGE_POS, HERO_STAGE_POS, 0.f, 0.25f, 0.f,
                                                  e.kind == EnemyKind::Wraith ? ProjKind::Frost : ProjKind::DarkOrb});
        if (damageHero(enemyDamage(e, mult, mag), !mag))
            addLog("The " + std::string(statsOf(e).name) + (mag ? " blasts you with magic!" : " attacks you!"));
    }

    void healEnemy(Enemy& e, int amount) {
        const int before = e.hp;
        e.hp = std::min(e.maxHp, e.hp + amount);
        floatText(ENEMY_STAGE_POS + sf::Vector2f(0.f, -95.f), "+" + std::to_string(e.hp - before), sf::Color(110, 255, 120), 22, 0.3f);
    }

    void enemyAct(Enemy& e) {
        const EnemyStats& st = statsOf(e);
        const std::string name = st.name;
        const sf::Vector2f overEnemy = ENEMY_STAGE_POS + sf::Vector2f(0.f, -95.f);
        const sf::Vector2f overHero = HERO_STAGE_POS + sf::Vector2f(0, -90);

        switch (e.intent) {
            case Intent::Attack:
                enemyBasicAttack(e);
                break;
            case Intent::Heavy: {
                enemyLunge = 0.35f;
                const bool mag = heavyMagic(e);
                addLog(std::string(heavyName(e)) + "!");
                if (mag) {
                    projectiles.push_back(Projectile{ENEMY_STAGE_POS, HERO_STAGE_POS, 0.f, 0.3f, 0.f,
                                                     e.kind == EnemyKind::Dragon ? ProjKind::Fireball : ProjKind::DarkOrb});
                    audio.play(Sfx::Fire);
                } else {
                    audio.play(Sfx::Smash);
                    burst(HERO_STAGE_POS + sf::Vector2f(0, 50), 30, sf::Color(150, 120, 90), 80.f, 250.f, 2.f, 5.f, 0.7f, 400.f);
                }
                shake = 16.f;
                if (damageHero(enemyDamage(e, heavyMult(e), mag), e.kind != EnemyKind::Golem) && mag) {
                    hero.burnTurns = 3;
                    hero.burnDmg = e.kind == EnemyKind::Dragon ? 7 : 6;
                    floatText(overHero, "BURNING", sf::Color(255, 150, 60), 16);
                }
                e.cd[0] = e.kind == EnemyKind::Golem || e.kind == EnemyKind::Skeleton ? 0 : (e.phase2 ? 3 : 4);
                if (e.kind == EnemyKind::Golem || e.kind == EnemyKind::Skeleton) e.cd[1] = 4;
                break;
            }
            case Intent::Heal: {
                const int heal = e.maxHp * (e.kind == EnemyKind::Slime ? 30 : 25) / 100;
                healEnemy(e, heal);
                addLog("The " + name + (e.kind == EnemyKind::Slime ? " oozes and regenerates!" : " chants and mends its wounds!"));
                burst(ENEMY_STAGE_POS, 24, sf::Color(120, 255, 120), 20.f, 80.f, 2.f, 4.f, 0.9f, -80.f, true);
                audio.play(Sfx::Bubble);
                e.cd[0] = 4;
                break;
            }
            case Intent::Shield:
                e.shieldTurns = 3;
                addLog(e.kind == EnemyKind::Golem ? "The Golem's stone skin hardens! (+8 DEF)" : "The Skeleton raises a Bone Shield! (+8 DEF)");
                floatText(overEnemy, e.kind == EnemyKind::Golem ? "HARDEN" : "BONE SHIELD", sf::Color(230, 225, 200), 18);
                audio.play(Sfx::Shield);
                e.cd[0] = 5;
                break;
            case Intent::Poison:
                enemyLunge = 0.35f;
                addLog("Venom Bite!");
                if (damageHero(enemyDamage(e, 0.8f, false))) {
                    hero.poisonTurns = 3;
                    hero.poisonDmg = 3 + roomIdx;
                    addLog("You are poisoned!");
                    floatText(overHero, "POISONED", sf::Color(150, 255, 90), 16);
                    audio.play(Sfx::Bubble, 60.f);
                }
                e.cd[0] = 4;
                break;
            case Intent::Fire:
                addLog("Hellfire Bolt!");
                projectiles.push_back(Projectile{ENEMY_STAGE_POS, HERO_STAGE_POS, 0.f, 0.3f, 0.f, ProjKind::Fireball});
                audio.play(Sfx::Fire);
                if (damageHero(enemyDamage(e, 1.3f, true))) {
                    hero.burnTurns = 2;
                    hero.burnDmg = 6;
                    floatText(overHero, "BURNING", sf::Color(255, 150, 60), 16);
                }
                e.cd[0] = 4;
                break;
            case Intent::Curse:
                hero.weakTurns = 3;
                addLog(e.kind == EnemyKind::Queen ? "Curse of Weakness! Your power drops." : "The Shaman hexes you! Your power drops.");
                floatText(overHero, "WEAKENED", sf::Color(200, 130, 255), 16);
                burst(HERO_STAGE_POS, 26, sf::Color(170, 80, 255), 30.f, 120.f, 2.f, 4.f, 0.9f, -60.f, true);
                audio.play(Sfx::Bubble);
                e.cd[1] = 6;
                break;
            case Intent::Drain: {
                const bool bat = e.kind == EnemyKind::Bat;
                addLog(bat ? "The Bat sinks its fangs in and drinks!" : "Life Drain! The " + name + " feeds on your life.");
                projectiles.push_back(Projectile{HERO_STAGE_POS, ENEMY_STAGE_POS, 0.f, 0.4f, 0.1f, ProjKind::Drain});
                audio.play(bat ? Sfx::Screech : Sfx::Charge, 50.f);
                enemyLunge = bat ? 0.35f : 0.f;
                const int d = enemyDamage(e, bat ? 0.9f : 1.f, !bat);
                const int hpBefore = hero.hp;
                if (damageHero(d, bat)) healEnemy(e, hpBefore - hero.hp);
                e.cd[1] = e.kind == EnemyKind::Queen ? 3 : 4;
                break;
            }
            case Intent::Phase:
                e.phaseTurns = 3;
                addLog("The Wraith fades out of this world! (weapons -60%)");
                floatText(overEnemy, "PHASED", sf::Color(150, 210, 255), 18);
                burst(ENEMY_STAGE_POS, 30, sf::Color(150, 210, 255), 30.f, 120.f, 2.f, 4.f, 0.8f, -40.f, true);
                audio.play(Sfx::Frost, 60.f);
                e.cd[0] = 5;
                break;
            case Intent::Flurry: {
                enemyLunge = 0.35f;
                addLog(e.kind == EnemyKind::Bat ? "The Bat attacks in a frenzy!" : "The Lizard claws three times!");
                audio.play(e.kind == EnemyKind::Bat ? Sfx::Flap : Sfx::Swing);
                for (int i = 0; i < 3; ++i) damageHero(enemyDamage(e, 0.5f, false));
                (e.kind == EnemyKind::Bat ? e.cd[0] : e.cd[1]) = 3;
                break;
            }
            case Intent::Sunder: {
                enemyLunge = 0.35f;
                const bool slime = e.kind == EnemyKind::Slime;
                addLog(slime ? "The Slime spits acid on your armor!" : "Tail Sweep! Your armor cracks.");
                audio.play(slime ? Sfx::Bubble : Sfx::Smash);
                if (damageHero(enemyDamage(e, slime ? 0.7f : 1.2f, false))) {
                    hero.sunderTurns = 3;
                    floatText(overHero, "ARMOR BROKEN", sf::Color(255, 180, 90), 16);
                }
                e.cd[1] = 4;
                break;
            }
            case Intent::Pact: {
                const int cost = e.maxHp / 10;
                e.hp = std::max(1, e.hp - cost);
                e.atk += 4;
                addLog("The Demon makes a Dark Pact: it bleeds, but grows stronger!");
                floatText(overEnemy, "ATK UP", sf::Color(255, 80, 80), 20);
                burst(ENEMY_STAGE_POS, 40, sf::Color(255, 40, 40), 40.f, 160.f, 2.f, 4.f, 0.9f, -60.f, true);
                audio.play(Sfx::Roar, 60.f);
                e.cd[1] = 6;
                break;
            }
            case Intent::Fly:
                e.phase2 = true;
                e.atk = e.atk * 5 / 4;
                e.cd[0] = 1;
                if (e.kind == EnemyKind::Dragon) {
                    addLog("The Dragon takes to the air! Weapons will often miss.");
                    floatText(overEnemy, "AIRBORNE", sf::Color(255, 120, 60), 26);
                    audio.play(Sfx::Flap);
                } else {
                    addLog("The Demon Queen ASCENDS! Her power surges!");
                    floatText(overEnemy, "ENRAGED", sf::Color(255, 70, 60), 26);
                }
                burst(ENEMY_STAGE_POS, 70, sf::Color(255, 60, 60), 80.f, 380.f, 2.f, 5.f, 1.f, 0.f, true);
                audio.play(Sfx::Roar);
                shake = 18.f;
                flashWhite = 0.6f;
                break;
        }
    }

    // Damage over time on the enemy. Returns true if it killed the enemy.
    bool tickEnemyStatus(Enemy& e) {
        const sf::Vector2f p = ENEMY_STAGE_POS + sf::Vector2f(-30.f, -40.f);
        if (e.poisonTurns > 0) {
            e.hp -= e.poisonDmg;
            --e.poisonTurns;
            floatText(p, "-" + std::to_string(e.poisonDmg), sf::Color(150, 255, 90), 18, 0.35f);
            burst(ENEMY_STAGE_POS, 10, sf::Color(130, 230, 80), 20.f, 60.f, 2.f, 3.f, 0.8f, -60.f);
        }
        if (e.burnTurns > 0) {
            e.hp -= e.burnDmg;
            --e.burnTurns;
            floatText(p + sf::Vector2f(0, 20), "-" + std::to_string(e.burnDmg), sf::Color(255, 150, 60), 18, 0.5f);
            burst(ENEMY_STAGE_POS, 12, sf::Color(255, 140, 40), 20.f, 70.f, 2.f, 3.5f, 0.7f, -120.f, true);
        }
        if (e.weakTurns > 0) --e.weakTurns;
        if (e.shieldTurns > 0) --e.shieldTurns;
        if (e.phaseTurns > 0) --e.phaseTurns;
        return e.hp <= 0;
    }

    void enemyTurn() {
        Enemy& e = enemies[battleIdx];
        ++e.turn;
        if (e.stunned || e.frozen) {
            addLog("The " + std::string(statsOf(e).name) + (e.frozen ? " is frozen and can't act!" : " is stunned and can't act!"));
            floatText(ENEMY_STAGE_POS + sf::Vector2f(0, -95), "...", sf::Color(150, 200, 255), 22);
            e.stunned = e.frozen = false;
        } else {
            enemyAct(e);
        }

        // end of round: damage over time, status timers, resource regen
        if (tickEnemyStatus(e) && hero.hp > 0) {
            addLog("The " + std::string(statsOf(e).name) + " succumbs to its wounds!");
            winBattle();
            return;
        }
        const sf::Vector2f p = HERO_STAGE_POS + sf::Vector2f(30.f, -40.f);
        if (hero.poisonTurns > 0 && hero.hp > 0) {
            hero.hp -= hero.poisonDmg;
            --hero.poisonTurns;
            floatText(p, "-" + std::to_string(hero.poisonDmg), sf::Color(150, 255, 90), 18, 0.35f);
            burst(HERO_STAGE_POS, 10, sf::Color(130, 230, 80), 20.f, 60.f, 2.f, 3.f, 0.8f, -60.f);
            addLog("Poison deals " + std::to_string(hero.poisonDmg) + " damage.");
        }
        if (hero.burnTurns > 0 && hero.hp > 0) {
            hero.hp -= hero.burnDmg;
            --hero.burnTurns;
            floatText(p + sf::Vector2f(0, 20), "-" + std::to_string(hero.burnDmg), sf::Color(255, 150, 60), 18, 0.5f);
            burst(HERO_STAGE_POS, 12, sf::Color(255, 140, 40), 20.f, 70.f, 2.f, 3.5f, 0.7f, -120.f, true);
            addLog("You burn for " + std::to_string(hero.burnDmg) + " damage.");
        }
        if (hero.weakTurns > 0) --hero.weakTurns;
        if (hero.sunderTurns > 0) --hero.sunderTurns;
        for (int& c : hero.skillCd) if (c > 0) --c;
        hero.mp = std::min(hero.maxMp, hero.mp + (info().usesMana ? 6 : 3));
        hero.defending = false;

        if (hero.hp <= 0) {
            hero.hp = 0;
            result = BattleResult::Lost;
            endTimer = 1.4f;
            addLog("You collapse...");
            burst(HERO_STAGE_POS, 40, sf::Color(200, 30, 30), 40.f, 200.f, 2.f, 4.f, 1.f, 200.f);
            return;
        }
        for (int& c : e.cd) if (c > 0) --c;
        chooseIntent(e);
    }

    void winBattle() {
        Enemy& e = enemies[battleIdx];
        const EnemyStats& st = statsOf(e);
        e.hp = 0;
        result = BattleResult::Won;
        endTimer = st.boss ? 2.f : 1.1f;
        enemyDelay = -1.f;
        enemyDeath = 0.001f;
        addLog("You defeated the " + std::string(st.name) + "!");
        playLater(Sfx::EnemyDie, 0.15f);
        burst(ENEMY_STAGE_POS, st.boss ? 120 : 50, st.deathColor, 60.f, 320.f, 2.f, 5.f, 1.1f, 150.f, true);
        if (st.boss) shake = 20.f;
    }

    // Returns true if the hero gained at least one level.
    bool gainXp(int amount) {
        hero.xp += amount;
        bool leveled = false;
        while (hero.xp >= hero.xpNext) {
            hero.xp -= hero.xpNext;
            ++hero.level;
            hero.xpNext = 20 + 15 * (hero.level - 1);
            hero.statPoints += POINTS_PER_LEVEL;
            recalcStats();
            hero.hp = std::min(hero.maxHp, hero.hp + hero.maxHp * 3 / 10);
            addLog("LEVEL UP! Lv " + std::to_string(hero.level) + "  (+" + std::to_string(POINTS_PER_LEVEL) +
                   " attribute points, +5 HP)");
            floatText(hero.pos + sf::Vector2f(0, -45), "LEVEL UP!", sf::Color(255, 215, 80), 24, 0.3f);
            burst(hero.pos, 50, sf::Color(255, 220, 100), 40.f, 180.f, 1.5f, 3.5f, 1.2f, -40.f, true);
            playLater(Sfx::LevelUp, 0.3f);
            leveled = true;
        }
        return leveled;
    }

    void rollLoot() {
        const int roll = randInt(1, 100);
        const sf::Vector2f p = hero.pos + sf::Vector2f(0, -30);
        const bool mage = hero.cls == ClassType::Mage;
        std::string what;
        sf::Color col(255, 255, 255);
        if (roll <= 14) {
            ++hero.potions;
            what = "a Potion";
            col = sf::Color(255, 110, 130);
        } else if (roll <= 26) {
            if (mage) { hero.bonusMag += 2; what = "an Arcane Tome (+2 Magic)"; }
            else      { hero.bonusAtk += 2; what = "a Whetstone (+2 Attack)"; }
            col = sf::Color(255, 190, 110);
        } else if (roll <= 36) {
            hero.bonusDef += 1;
            what = "an Iron Buckle (+1 DEF)";
            col = sf::Color(150, 200, 255);
        } else if (roll <= 44) {
            hero.bonusHp += 10;
            what = "a Heart Gem (+10 Max HP)";
            col = sf::Color(255, 90, 120);
        } else if (roll <= 51) {
            hero.bonusMr += 2;
            what = "a Rune Charm (+2 Magic Res)";
            col = sf::Color(190, 150, 255);
        } else if (roll <= 57) {
            hero.bonusMp += 6;
            what = mage ? "a Mana Crystal (+6 Max MP)" : "a Stamina Tonic (+6 Max SP)";
            col = sf::Color(120, 200, 255);
        } else {
            return;
        }
        recalcStats();
        addLog("It dropped " + what + "!");
        floatText(p, "+" + what.substr(what.find(' ') + 1), col, 16, 0.9f);
        playLater(Sfx::Pickup, 0.9f);
    }

    void finishBattle() {
        Enemy& e = enemies[battleIdx];
        const EnemyStats& st = statsOf(e);
        hero.poisonTurns = hero.burnTurns = hero.weakTurns = hero.sunderTurns = 0;
        hero.defending = false;
        clearEffects();
        bool leveled = false;

        switch (result) {
            case BattleResult::Won: {
                e.alive = false;
                ++hero.kills;
                if (st.final) {
                    endText = "The Demon Queen has fallen. The dungeon is silent once more.";
                    state = State::Victory;
                    endScreenTime = 0.f;
                    audio.play(Sfx::Victory);
                    audio.music.setPitch(1.1f);
                    return;
                }
                state = State::Exploring;
                const int xp = static_cast<int>(st.xp * diff().xpMul);
                addLog("+" + std::to_string(xp) + " XP");
                floatText(e.pos + sf::Vector2f(0, -20), "+" + std::to_string(xp) + " XP", sf::Color(140, 220, 255), 16);
                burst(e.pos, 30, sf::Color(255, 200, 120), 40.f, 150.f, 1.5f, 3.5f, 0.8f, 0.f, true);
                leveled = gainXp(xp);
                if (e.kind == EnemyKind::Dragon) {
                    hero.potions += 2;
                    hero.statPoints += 3;
                    leveled = true;
                    addLog("Dragon's hoard: 2 Potions and a Dragon Heart (+3 attribute points)!");
                    playLater(Sfx::Pickup, 0.9f);
                } else {
                    rollLoot();
                }
                if (doorOpen()) {
                    const int heal = hero.maxHp / 10;
                    hero.hp = std::min(hero.maxHp, hero.hp + heal);
                    addLog("Room cleared! +" + std::to_string(heal) + " HP. The door is open.");
                    playLater(Sfx::Door, 0.5f);
                    burst({(MAP_W - 0.5f) * TILE, DOOR_Y * TILE + TILE / 2.f}, 40,
                          sf::Color(120, 255, 150), 30.f, 140.f, 1.5f, 3.5f, 1.2f, 0.f, true);
                }
                hero.safeTimer = 0.8f;
                break;
            }
            case BattleResult::Lost:
                endText = "You fell in " + std::string(room().title) + ".";
                state = State::GameOver;
                endScreenTime = 0.f;
                audio.play(Sfx::GameOver);
                audio.music.setPitch(0.7f);
                return;
            case BattleResult::Fled: {
                state = State::Exploring;
                const sf::Vector2f away = normalized(hero.pos - e.pos);
                moveWithSlide(hero.pos, (length(away) > 0.f ? away : sf::Vector2f(-1.f, 0.f)) * 50.f, PLAYER_R);
                hero.safeTimer = 2.f;
                break;
            }
            case BattleResult::None:
                break;
        }
        battleIdx = -1;
        result = BattleResult::None;
        if (leveled && hero.statPoints > 0) openCharacter(true);
    }

    void updateBattle(float dt) {
        if (battleIntro > 0.f) battleIntro = std::max(0.f, battleIntro - dt);
        heroLunge = std::max(0.f, heroLunge - dt);
        enemyLunge = std::max(0.f, enemyLunge - dt);
        heroFlash = std::max(0.f, heroFlash - dt);
        enemyFlash = std::max(0.f, enemyFlash - dt);
        if (enemyDeath > 0.f) enemyDeath += dt;

        const Enemy& e = enemies[battleIdx];
        auto approach = [&](float& shown, float& ghost, float target) {
            shown += (target - shown) * std::min(1.f, dt * 12.f);
            if (ghost < shown) ghost = shown;
            ghost = std::max(shown, ghost - dt * 40.f);
        };
        approach(shownHeroHp, ghostHeroHp, static_cast<float>(std::max(0, hero.hp)));
        approach(shownEnemyHp, ghostEnemyHp, static_cast<float>(std::max(0, e.hp)));

        if (enemyDelay > 0.f) {
            enemyDelay -= dt;
            if (enemyDelay <= 0.f) {
                enemyDelay = -1.f;
                enemyTurn();
            }
        }
        if (endTimer > 0.f) {
            endTimer -= dt;
            if (endTimer <= 0.f) {
                endTimer = -1.f;
                finishBattle();
            }
        }
    }

    // ----- generic per-frame update -----
    void updateEffects(float dt) {
        for (Particle& p : particles) {
            p.vel.y += p.gravity * dt;
            p.vel *= std::pow(p.drag, dt * 10.f);
            p.pos += p.vel * dt;
            p.life -= dt;
        }
        particles.erase(std::remove_if(particles.begin(), particles.end(),
                                       [](const Particle& p) { return p.life <= 0.f; }), particles.end());

        for (FloatText& f : texts) {
            if (f.delay > 0.f) { f.delay -= dt; continue; }
            f.pos.y -= 38.f * dt;
            f.life -= dt;
        }
        texts.erase(std::remove_if(texts.begin(), texts.end(),
                                   [](const FloatText& f) { return f.life <= 0.f; }), texts.end());

        for (Projectile& p : projectiles) {
            if (p.delay > 0.f) { p.delay -= dt; continue; }
            p.t += dt;
            if (p.t >= p.dur) {
                const sf::Color c = projColor(p.kind);
                burst(p.to, p.kind == ProjKind::Arrow ? 6 : 24, c, 60.f, 220.f, 1.5f, 4.f, 0.5f, 100.f, true);
            }
        }
        projectiles.erase(std::remove_if(projectiles.begin(), projectiles.end(),
                                         [](const Projectile& p) { return p.t >= p.dur; }), projectiles.end());

        for (auto& ps : pendingSfx) {
            ps.first -= dt;
            if (ps.first <= 0.f) audio.play(ps.second);
        }
        pendingSfx.erase(std::remove_if(pendingSfx.begin(), pendingSfx.end(),
                                        [](const std::pair<float, Sfx>& p) { return p.first <= 0.f; }), pendingSfx.end());

        shake = std::max(0.f, shake - dt * 40.f);
        fade = std::max(0.f, fade - dt * 2.5f);
        flashWhite = std::max(0.f, flashWhite - dt * 3.f);
        updateAmbient(dt);
    }

    void updateAmbient(float dt) {
        const bool inDungeon = state == State::Exploring || state == State::Battle;
        const std::size_t want = 45;
        while (ambient.size() < want) {
            Particle p{};
            const Theme th = room().theme;
            if (!inDungeon || th == Theme::Hell || th == Theme::Forge || th == Theme::Lair) {   // rising embers
                p.pos = inDungeon ? sf::Vector2f(randFloat(0.f, WIN_W * 1.f), randFloat(TILE, STAGE_H))
                                  : sf::Vector2f(randFloat(viewRect.left, viewRect.left + viewRect.width),
                                                 randFloat(viewRect.top, viewRect.top + viewRect.height));
                p.vel = {randFloat(-8.f, 8.f), randFloat(-35.f, -12.f)};
                p.col = sf::Color(255, randInt(90, 170), 40);
                p.glow = true;
            } else if (th == Theme::Swamp) {          // fireflies
                p.pos = {randFloat(TILE, WIN_W - TILE * 1.f), randFloat(TILE, STAGE_H - TILE)};
                p.vel = {randFloat(-12.f, 12.f), randFloat(-12.f, 12.f)};
                p.col = sf::Color(200, 255, 120);
                p.glow = true;
            } else if (th == Theme::Throne || th == Theme::Crypt) {   // dark sparks / ghost wisps
                p.pos = {randFloat(TILE, WIN_W - TILE * 1.f), randFloat(TILE, STAGE_H - TILE)};
                p.vel = {randFloat(-6.f, 6.f), randFloat(-20.f, -5.f)};
                p.col = th == Theme::Throne ? sf::Color(190, 110, 255) : sf::Color(150, 200, 255);
                p.glow = true;
            } else {                            // dust motes
                p.pos = {randFloat(TILE, WIN_W - TILE * 1.f), randFloat(TILE, STAGE_H - TILE)};
                p.vel = {randFloat(-6.f, 6.f), randFloat(-4.f, 4.f)};
                p.col = sf::Color(230, 220, 200, 110);
            }
            p.maxLife = p.life = randFloat(2.f, 6.f);
            p.size = randFloat(0.8f, 2.f);
            p.drag = 1.f;
            ambient.push_back(p);
        }
        for (Particle& p : ambient) {
            p.pos += p.vel * dt;
            p.life -= dt;
        }
        ambient.erase(std::remove_if(ambient.begin(), ambient.end(),
                                     [](const Particle& p) { return p.life <= 0.f; }), ambient.end());
    }

    // ----- input -----
    void handleEvent(const sf::Event& ev) {
        switch (ev.type) {
            case sf::Event::Closed:
                window.close();
                break;
            case sf::Event::KeyPressed:
                onKey(ev.key.code);
                break;
            case sf::Event::MouseButtonPressed:
                if (ev.mouseButton.button == sf::Mouse::Left)
                    onClick(window.mapPixelToCoords({ev.mouseButton.x, ev.mouseButton.y}, gameView));
                break;
            case sf::Event::Resized:
                updateView();
                break;
            default:
                break;
        }
    }

    void pause() {
        pausedFrom = state;
        state = State::Paused;
        audio.play(Sfx::Click);
    }

    void pauseAction(int i) {
        audio.play(Sfx::Click);
        switch (i) {
            case 0: state = pausedFrom; break;
            case 1: audio.toggleMute(); break;
            case 2: state = State::Menu; clearEffects(); ambient.clear(); audio.startMusic(1.f); break;
            case 3: window.close(); break;
            default: break;
        }
    }

    void cycleDifficulty(int d) {
        difficulty = (difficulty + d + 3) % 3;
        audio.play(Sfx::Click);
    }

    void onKey(sf::Keyboard::Key k) {
        if (k == sf::Keyboard::M) { audio.toggleMute(); return; }
        if (k == sf::Keyboard::F11 ||
            (k == sf::Keyboard::Enter && (sf::Keyboard::isKeyPressed(sf::Keyboard::LAlt) ||
                                          sf::Keyboard::isKeyPressed(sf::Keyboard::RAlt)))) {
            toggleFullscreen();
            return;
        }
        const int digit = digitOf(k);
        switch (state) {
            case State::Menu:
                if (k == sf::Keyboard::Escape) window.close();
                else if (digit >= 1 && digit <= CLASS_COUNT) startGame(static_cast<ClassType>(digit - 1));
                else if (k == sf::Keyboard::D || k == sf::Keyboard::Right) cycleDifficulty(1);
                else if (k == sf::Keyboard::Left) cycleDifficulty(-1);
                break;
            case State::Battle:
                if (k == sf::Keyboard::Escape) pause();
                else if (digit >= 1) battleAction(digit);
                break;
            case State::Exploring:
                if (k == sf::Keyboard::Escape || k == sf::Keyboard::P) pause();
                else if (k == sf::Keyboard::H) usePotionExploring();
                else if (k == sf::Keyboard::C) openCharacter(false);
                break;
            case State::Character:
                if (digit >= 1 && digit <= ATTR_COUNT) addPoint(digit - 1, 1);
                else if (k == sf::Keyboard::BackSpace) { for (int& p : pending) p = 0; audio.play(Sfx::Click); }
                else if (k == sf::Keyboard::Enter || k == sf::Keyboard::C) closeCharacter(true);
                else if (k == sf::Keyboard::Escape) closeCharacter(false);
                break;
            case State::Paused:
                if (k == sf::Keyboard::Escape || k == sf::Keyboard::P || k == sf::Keyboard::Enter) pauseAction(0);
                else if (k == sf::Keyboard::Q) pauseAction(2);
                else if (k == sf::Keyboard::X) pauseAction(3);
                break;
            case State::GameOver:
            case State::Victory:
                if (endScreenTime > 1.f && (k == sf::Keyboard::Enter || k == sf::Keyboard::Escape)) {
                    state = State::Menu;
                    audio.startMusic(1.f);
                }
                break;
        }
    }

    void onClick(sf::Vector2f p) {
        switch (state) {
            case State::Menu:
                for (int i = 0; i < CLASS_COUNT; ++i)
                    if (MENU_RECTS[i].contains(p)) { startGame(static_cast<ClassType>(i)); return; }
                if (DIFF_RECT.contains(p)) cycleDifficulty(1);
                break;
            case State::Battle:
                for (int i = 0; i < BATTLE_BUTTONS; ++i)
                    if (BATTLE_RECTS[i].contains(p)) { battleAction(i + 1); break; }
                break;
            case State::Exploring:
                if (p.y < mapBottom()) {
                    target = p;
                    hasTarget = true;
                }
                break;
            case State::Paused:
                for (int i = 0; i < 4; ++i)
                    if (PAUSE_RECTS[i].contains(p)) { pauseAction(i); break; }
                break;
            case State::Character:
                for (int i = 0; i < ATTR_COUNT; ++i) {
                    if (charPlus(i).contains(p)) addPoint(i, 1);
                    if (charMinus(i).contains(p)) addPoint(i, -1);
                }
                if (CHAR_OK.contains(p)) closeCharacter(true);
                else if (CHAR_RESET.contains(p)) { for (int& q : pending) q = 0; audio.play(Sfx::Click); }
                break;
            case State::GameOver:
            case State::Victory:
                if (endScreenTime > 1.f) {
                    state = State::Menu;
                    audio.startMusic(1.f);
                }
                break;
        }
    }

    // ----- drawing: shared -----
    // All particles of one kind go into a single vertex array and one draw call.
    sf::VertexArray particleBatch{sf::Quads};
    sf::VertexArray haloBatch{sf::Quads};

    void drawParticles(const std::vector<Particle>& ps, bool glowPass) {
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

    void drawTexts() {
        for (const FloatText& f : texts) {
            if (f.delay > 0.f) continue;
            const float a = clamp01(f.life * 2.f);
            const float pop = 1.f + std::max(0.f, f.life - 0.9f) * 2.f;
            sf::Text t = makeText(f.text, f.size);
            const sf::FloatRect b = t.getLocalBounds();
            t.setOrigin(b.left + b.width / 2.f, b.top + b.height / 2.f);
            t.setPosition(f.pos);
            t.setScale(pop / g_textScale, pop / g_textScale);
            t.setFillColor(alpha(f.col, a));
            t.setOutlineColor(sf::Color(0, 0, 0, u8(255 * a)));
            t.setOutlineThickness(2.f * g_textScale);
            window.draw(t);
        }
    }

    void drawShadow(sf::Vector2f c, float rx, float ry, float a = 0.35f) {
        window.draw(circ(rx, sf::Color(0, 0, 0, u8(255 * a)), c, NONE, 0.f, {1.f, ry / rx}));
    }

    float torchFlicker(int i) const {
        return 0.85f + 0.1f * std::sin(time * 13.f + i * 1.7f) + 0.05f * std::sin(time * 23.f + i * 3.1f);
    }

    void drawFlame(sf::Vector2f p, float f, float scale = 1.f) {
        const sf::Vector2f c = p + sf::Vector2f(0.f, -4.f * scale);
        window.draw(circ(9.f * scale * f, sf::Color(255, 140, 40, 50), c), sf::BlendAdd);
        window.draw(circ(4.5f * scale, sf::Color(255, 120, 30), c, NONE, 0.f, {f, 1.5f * f}), sf::BlendAdd);
        window.draw(circ(2.5f * scale, sf::Color(255, 230, 120), c + sf::Vector2f(0, 1.5f * scale), NONE, 0.f, {f, 1.4f * f}), sf::BlendAdd);
    }

    // Builds the light map: ambient room colour plus additive light sources.
    void renderLights(bool battle) {
        const RoomDef& r = room();
        if (!lightingOk) {   // no render-texture support: simple darkening instead
            gradientRect(window, {0.f, 0.f, WIN_W * 1.f, STAGE_H}, sf::Color(0, 0, 0, 60), sf::Color(0, 0, 0, 90));
            return;
        }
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
            addLight(lightTex, heroStagePos(), 210.f, sf::Color(200, 190, 170));
            addLight(lightTex, enemyStagePos(), 230.f, sf::Color(200, 180, 170));
            for (const Projectile& p : projectiles) {
                if (p.delay > 0.f || p.kind == ProjKind::Arrow) continue;
                const sf::Vector2f pos = p.from + (p.to - p.from) * (p.t / p.dur);
                addLight(lightTex, pos, 120.f, projColor(p.kind) * sf::Color(200, 200, 200));
            }
        } else {
            addLight(lightTex, hero.pos, 170.f, sf::Color(150, 140, 120));
            if (doorOpen())
                addLight(lightTex, {(MAP_W - 0.5f) * TILE, DOOR_Y * TILE + TILE / 2.f}, 120.f, sf::Color(60, 200, 90));
            for (const Enemy& e : enemies) {
                if (!e.alive) continue;
                switch (e.kind) {
                    case EnemyKind::Queen:  addLight(lightTex, e.pos, 130.f, sf::Color(120, 40, 160)); break;
                    case EnemyKind::Dragon: addLight(lightTex, e.pos, 140.f, sf::Color(140, 60, 20)); break;
                    case EnemyKind::Demon:  addLight(lightTex, e.pos, 60.f, sf::Color(100, 30, 10)); break;
                    case EnemyKind::Wraith: addLight(lightTex, e.pos, 60.f, sf::Color(40, 70, 110)); break;
                    case EnemyKind::Shaman: addLight(lightTex, e.pos, 50.f, sf::Color(30, 90, 40)); break;
                    default: break;
                }
            }
        }
        for (const Particle& p : particles)
            if (p.glow && p.size > 3.f) addLight(lightTex, p.pos, 30.f, alpha(p.col, 1.f) * sf::Color(120, 120, 120));
        flushLights(lightTex);
        lightTex.display();
        sf::Sprite s(lightTex.getTexture());
        s.setScale(static_cast<float>(LIGHT_SCALE), static_cast<float>(LIGHT_SCALE));
        window.draw(s, sf::BlendMultiply);
    }

    sf::View shakenView() const {
        sf::View v = gameView;
        if (shake > 0.f) v.move(randFloat(-shake, shake) * 0.6f, randFloat(-shake, shake) * 0.6f);
        return v;
    }

    // Fills the parts of the screen outside the 800-wide room with more wall, fading to dark.
    void drawWallMargins(float brightness) {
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
        const float pad = 30.f;   // overdraw so screen shake never shows a gap
        const float left = v.left - pad, right = v.left + v.width + pad, top = v.top - pad;
        wallArea({left, top, -left, STAGE_H - top});                       // left side
        wallArea({WIN_W * 1.f, top, right - WIN_W, STAGE_H - top});        // right side
        wallArea({0.f, top, WIN_W * 1.f, -top});                           // above the room
        // fade towards the screen edges so the eye stays on the room
        if (v.left < 0.f) {
            hGradientRect(window, {left, top, -left, STAGE_H - top}, sf::Color(0, 0, 0, 200), sf::Color(0, 0, 0, 60));
            hGradientRect(window, {WIN_W * 1.f, top, right - WIN_W, STAGE_H - top}, sf::Color(0, 0, 0, 60), sf::Color(0, 0, 0, 200));
        }
        if (v.top < 0.f)
            gradientRect(window, {left, top, right - left, -top}, sf::Color(0, 0, 0, 200), sf::Color(0, 0, 0, 60));
    }

    // ----- drawing: exploration -----
    void drawDoor() {
        const float x = (MAP_W - 1) * TILE, y = DOOR_Y * TILE;
        if (doorOpen()) {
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

    void drawWorldEnemies() {
        // sort by y so lower entities overlap higher ones
        std::vector<int> order;
        for (int i = 0; i < static_cast<int>(enemies.size()); ++i)
            if (enemies[i].alive) order.push_back(i);
        std::sort(order.begin(), order.end(), [&](int a, int b) { return enemies[a].pos.y < enemies[b].pos.y; });

        for (int i : order) {
            const Enemy& e = enemies[i];
            const EnemyStats& st = statsOf(e);
            const float scale = e.kind == EnemyKind::Dragon ? 1.35f : st.boss ? 1.25f : 1.f;
            drawShadow(e.pos + sf::Vector2f(0, 15.f * scale), 13.f * scale, 4.5f * scale);
            RS rs;
            rs.transform.translate(e.pos).scale(e.facing * scale, scale);
            drawEnemySprite(window, rs, e.kind, time + e.animOffset, altForm(e));

            if (e.hp < e.maxHp)
                drawBar(window, e.pos.x - 16.f, e.pos.y - 28.f * scale, 32.f, 4.f,
                        static_cast<float>(e.hp), static_cast<float>(e.maxHp), sf::Color(220, 70, 60));
            if (e.aggro)
                drawText(window, "!", e.pos.x, e.pos.y - 48.f, 18, sf::Color(255, 220, 80), true);
        }
    }

    void drawWorldHero() {
        drawShadow(hero.pos + sf::Vector2f(0, 16), 12.f, 4.f);
        if (hasTarget) {
            const float p = 0.5f + 0.5f * std::sin(time * 8.f);
            window.draw(circ(6.f + p * 2.f, NONE, target, sf::Color(255, 230, 90, 180), 1.5f, {1.f, 0.5f}));
        }
        if (hero.safeTimer > 0.f && std::fmod(time, 0.2f) < 0.1f) return;  // blink while invulnerable
        RS rs;
        rs.transform.translate(hero.pos).scale(hero.facing, 1.f);
        drawHeroSprite(window, rs, hero.cls, hero.walk, hero.moving, time, heroRaging());
    }

    void drawExploration() {
        window.setView(shakenView());
        drawWallMargins(0.75f);
        sf::Sprite bgSprite(bgTex.getTexture());
        bgSprite.setScale(1.f / BG_SCALE, 1.f / BG_SCALE);
        window.draw(bgSprite);
        drawDoor();
        drawParticles(particles, false);
        drawParticles(ambient, false);

        // draw enemies and hero in y order relative to each other
        const bool heroInFront = std::all_of(enemies.begin(), enemies.end(),
                                             [&](const Enemy& e) { return !e.alive || e.pos.y <= hero.pos.y; });
        if (heroInFront) { drawWorldEnemies(); drawWorldHero(); }
        else             { drawWorldHero(); drawWorldEnemies(); }

        renderLights(false);

        for (int i = 0; i < static_cast<int>(torches.size()); ++i) drawFlame(torches[i], torchFlicker(i));
        drawParticles(ambient, true);
        drawParticles(particles, true);
        drawTexts();
        window.setView(gameView);
    }

    // ----- drawing: battle stage -----
    void drawStatusIcon(float& x, float y, const std::string& label, int turns, sf::Color col) {
        const std::string s = turns > 0 ? label + " " + std::to_string(turns) : label;
        sf::Text t(s, font, 11);
        const float w = t.getLocalBounds().width + 10.f;
        window.draw(rect({w, 16.f}, alpha(shade(col, -90), 0.9f), {x + w / 2.f, y + 8.f}, 0.f, col, 1.f));
        drawText(window, s, x + w / 2.f, y + 1.f, 11, col, true);
        x += w + 5.f;
    }

    void drawBattleStage() {
        const Enemy& e = enemies[battleIdx];
        const EnemyStats& st = statsOf(e);
        window.setView(shakenView());
        drawWallMargins(0.5f);

        sf::Sprite bg(bgTex.getTexture());
        bg.setScale(1.f / BG_SCALE, 1.f / BG_SCALE);
        bg.setColor(sf::Color(140, 140, 140));
        window.draw(bg);
        gradientRect(window, {0.f, 0.f, WIN_W * 1.f, STAGE_H}, sf::Color(0, 0, 0, 170), sf::Color(0, 0, 0, 40));

        // platforms
        for (sf::Vector2f p : {HERO_STAGE_POS + sf::Vector2f(0, 62), ENEMY_STAGE_POS + sf::Vector2f(0, 70)}) {
            window.draw(circ(95.f, sf::Color(0, 0, 0, 120), p + sf::Vector2f(0, 8), NONE, 0.f, {1.f, 0.24f}));
            window.draw(circ(90.f, shade(room().floorB, -10), p, shade(room().floorB, 40), 3.f, {1.f, 0.22f}));
            window.draw(circ(70.f, shade(room().floorB, 10), p + sf::Vector2f(0, -2), NONE, 0.f, {1.f, 0.16f}));
        }

        drawParticles(ambient, false);

        // hero
        const sf::Vector2f hp = heroStagePos();
        {
            g_flash = heroFlash > 0.f ? heroFlash * 4.f : 0.f;
            g_alpha = result == BattleResult::Lost && endTimer > 0.f ? clamp01(endTimer / 1.4f) : 1.f;
            RS rs;
            rs.transform.translate(hp).scale(STAGE_SCALE, STAGE_SCALE);
            if (hero.defending) window.draw(circ(28.f, sf::Color(120, 180, 255, 50), {0.f, 0.f}, sf::Color(150, 200, 255, 160), 1.f), rs);
            drawHeroSprite(window, rs, hero.cls, 0.f, false, time, heroRaging());
            g_flash = 0.f;
            g_alpha = 1.f;
        }

        // enemy
        if (enemyDeath < 0.8f) {
            const sf::Vector2f ep = enemyStagePos();
            const float deathF = enemyDeath > 0.f ? clamp01(enemyDeath / 0.8f) : 0.f;
            g_flash = enemyFlash > 0.f ? enemyFlash * 4.f : deathF;
            g_alpha = 1.f - deathF;
            const float kindScale = e.kind == EnemyKind::Slime ? 1.15f : e.kind == EnemyKind::Dragon ? 1.05f
                                  : e.kind == EnemyKind::Bat ? 1.1f : st.boss ? 1.25f : 1.f;
            const float s = STAGE_SCALE * kindScale * (1.f + deathF * 0.3f);
            RS rs;
            rs.transform.translate(ep).scale(-s, s);
            if (e.shieldTurns > 0)
                window.draw(circ(26.f, sf::Color(230, 225, 200, 40), {0.f, 0.f}, sf::Color(230, 225, 200, 150), 1.f), rs);
            const bool charging = e.intent == Intent::Heavy && !e.stunned && !e.frozen && result == BattleResult::None;
            if (charging) {
                const float p = 0.5f + 0.5f * std::sin(time * 14.f);
                window.draw(circ(26.f + p * 3.f, sf::Color(255, 60, 30, u8(40 + 50 * p)), {0.f, 0.f}), rs);
            }
            if (e.frozen) g_flash = std::max(g_flash, 0.35f);
            drawEnemySprite(window, rs, e.kind, time + e.animOffset, altForm(e));
            if (e.frozen) {
                window.draw(circ(24.f, sf::Color(170, 230, 255, 70), {0.f, 0.f}, sf::Color(220, 245, 255, 160), 1.f, {1.f, 1.2f}), rs);
                for (int k = 0; k < 5; ++k) {
                    const float a = k * 72.f * PI / 180.f;
                    window.draw(poly({{std::cos(a) * 18.f, std::sin(a) * 22.f}, {std::cos(a + 0.2f) * 26.f, std::sin(a + 0.2f) * 30.f},
                                      {std::cos(a + 0.35f) * 18.f, std::sin(a + 0.35f) * 22.f}}, sf::Color(200, 240, 255, 180)), rs);
                }
            }
            if (e.poisonTurns > 0 && std::fmod(time, 0.3f) < 0.02f)
                particles.push_back(Particle{ep + sf::Vector2f(randFloat(-30, 30), randFloat(-30, 20)), {0.f, -30.f}, 0.8f, 0.8f, 3.f, 0.f, 1.f,
                                             sf::Color(130, 240, 80), true});
            if (e.burnTurns > 0 && std::fmod(time, 0.15f) < 0.02f)
                particles.push_back(Particle{ep + sf::Vector2f(randFloat(-30, 30), randFloat(-10, 30)), {0.f, -60.f}, 0.6f, 0.6f, 3.5f, 0.f, 1.f,
                                             sf::Color(255, 140, 40), true});
            if (e.stunned)
                for (int k = 0; k < 3; ++k) {
                    const float a = time * 4.f + k * 2.1f;
                    window.draw(circ(4.f, sf::Color(255, 240, 120), ep + sf::Vector2f(std::cos(a) * 28.f, -70.f + std::sin(a) * 8.f)));
                }
            g_flash = 0.f;
            g_alpha = 1.f;
        }

        // projectiles
        for (const Projectile& p : projectiles) {
            if (p.delay > 0.f) continue;
            const float f = p.t / p.dur;
            const sf::Vector2f pos = p.from + (p.to - p.from) * f + sf::Vector2f(0.f, -std::sin(f * PI) * 30.f);
            const sf::Vector2f d = normalized(p.to - p.from);
            switch (p.kind) {
                case ProjKind::Venom:
                    window.draw(circ(10.f, sf::Color(120, 255, 80, 70), pos), sf::BlendAdd);
                    [[fallthrough]];
                case ProjKind::Arrow:
                    window.draw(seg(pos - d * 26.f, pos, 3.f, sf::Color(210, 190, 150)));
                    window.draw(poly({pos + d * 8.f, pos + sf::Vector2f(-d.y, d.x) * 4.f, pos - sf::Vector2f(-d.y, d.x) * 4.f},
                                     sf::Color(220, 220, 230)));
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
                case ProjKind::DarkOrb:
                case ProjKind::Arcane:
                case ProjKind::Drain: {
                    const sf::Color c = projColor(p.kind);
                    window.draw(circ(20.f, alpha(c, 0.35f), pos), sf::BlendAdd);
                    window.draw(circ(9.f, c, pos), sf::BlendAdd);
                    window.draw(circ(4.f, sf::Color(255, 230, 255), pos), sf::BlendAdd);
                    particles.push_back(Particle{pos, {randFloat(-30, 30), randFloat(-30, 30)}, 0.35f, 0.35f, 4.f, 0.f, 0.9f, c, true});
                    break;
                }
            }
        }

        renderLights(true);
        drawParticles(ambient, true);
        drawParticles(particles, true);
        drawParticles(particles, false);
        drawTexts();
        window.setView(gameView);

        // enemy plate (top right)
        if (battleIntro <= 0.f) {
            const sf::FloatRect plate(450.f, 10.f, 336.f, 92.f);
            drawPanel(window, plate);
            drawText(window, st.name, plate.left + 12.f, plate.top + 5.f, 17,
                     st.boss ? sf::Color(230, 150, 255) : sf::Color(255, 210, 160));
            {
                std::string info = "DEF " + std::to_string(effDef(e)) + "  RES " + std::to_string(e.mr);
                if (enemyEvasion(e) > 0) info += "  EVA " + std::to_string(enemyEvasion(e)) + "%";
                sf::Text measure(info, font, 11);
                drawText(window, info, plate.left + plate.width - 12.f - measure.getLocalBounds().width, plate.top + 9.f, 11,
                         sf::Color(190, 180, 170));
            }
            drawBar(window, plate.left + 12.f, plate.top + 28.f, plate.width - 24.f, 13.f, shownEnemyHp,
                    static_cast<float>(e.maxHp), sf::Color(210, 60, 55), ghostEnemyHp,
                    std::to_string(std::max(0, e.hp)) + " / " + std::to_string(e.maxHp));
            float ix = plate.left + 12.f;
            const float iy = plate.top + 47.f;
            if (e.phase2) drawStatusIcon(ix, iy, e.kind == EnemyKind::Dragon ? "AIRBORNE" : "ENRAGED", 0, sf::Color(255, 80, 70));
            if (e.shieldTurns > 0) drawStatusIcon(ix, iy, "+DEF", e.shieldTurns, sf::Color(230, 225, 200));
            if (e.phaseTurns > 0) drawStatusIcon(ix, iy, "PHASED", e.phaseTurns, sf::Color(150, 210, 255));
            if (e.poisonTurns > 0) drawStatusIcon(ix, iy, "POISON", e.poisonTurns, sf::Color(150, 255, 90));
            if (e.burnTurns > 0) drawStatusIcon(ix, iy, "BURN", e.burnTurns, sf::Color(255, 150, 60));
            if (e.weakTurns > 0) drawStatusIcon(ix, iy, "WEAK", e.weakTurns, sf::Color(255, 170, 90));
            if (e.stunned) drawStatusIcon(ix, iy, "STUNNED", 0, sf::Color(150, 200, 255));
            if (e.frozen) drawStatusIcon(ix, iy, "FROZEN", 0, sf::Color(150, 230, 255));

            // intent: what the enemy will do next turn
            if (result == BattleResult::None) {
                sf::Color ic;
                std::string it = intentText(e, ic);
                if (e.stunned || e.frozen) { it = "Can't act next turn"; ic = sf::Color(150, 200, 255); }
                const bool danger = e.intent == Intent::Heavy && !e.stunned && !e.frozen;
                const float p = 0.5f + 0.5f * std::sin(time * 10.f);
                drawText(window, "Next:", plate.left + 12.f, plate.top + 68.f, 13, sf::Color(170, 160, 150));
                drawText(window, it, plate.left + 56.f, plate.top + 67.f, 14,
                         danger ? lerpColor(ic, sf::Color(255, 230, 140), p) : ic);
                if (danger)
                    drawText(window, "!! " + std::string(heavyName(e)) + " incoming - DEFEND !!", ENEMY_STAGE_POS.x - 30.f, 112.f, 17,
                             lerpColor(sf::Color(255, 80, 60), sf::Color(255, 220, 120), p), true);
            }

            // turn banner
            std::string banner;
            sf::Color bc(255, 230, 160);
            if (result == BattleResult::Won)      { banner = "VICTORY"; bc = sf::Color(255, 215, 80); }
            else if (result == BattleResult::Lost) { banner = "DEFEATED"; bc = sf::Color(255, 80, 70); }
            else if (result == BattleResult::Fled) { banner = "ESCAPED"; }
            else if (enemyDelay > 0.f)             { banner = "Enemy turn"; bc = sf::Color(255, 150, 130); }
            else                                   { banner = "Your turn"; }
            drawText(window, banner, 235.f, 22.f, result == BattleResult::None ? 20 : 30, bc, true);
        }
    }

    // ----- drawing: HUD -----
    void drawHeroStats(float y0) {
        drawText(window, std::string(info().name) + "   Lv " + std::to_string(hero.level), 20, y0, 16, sf::Color(235, 235, 235));
        const std::string st = info().usesMana
            ? "MAG " + std::to_string(heroSpellPower()) + "  RES " + std::to_string(hero.mr) + "  DEF " + std::to_string(heroDef())
            : "ATK " + std::to_string(heroAttackPower()) + "  DEF " + std::to_string(heroDef()) + "  RES " + std::to_string(hero.mr);
        drawText(window, st, 390.f - sf::Text(st, font, 13).getLocalBounds().width, y0 + 2.f, 13,
                 hero.weakTurns > 0 || hero.sunderTurns > 0 ? sf::Color(220, 140, 255) : sf::Color(190, 190, 190));
        const float hpVal = state == State::Battle ? shownHeroHp : static_cast<float>(hero.hp);
        const float ghost = state == State::Battle ? ghostHeroHp : -1.f;
        const float frac = static_cast<float>(hero.hp) / hero.maxHp;
        const sf::Color hpCol = frac > 0.5f ? sf::Color(70, 200, 90) : frac > 0.25f ? sf::Color(220, 180, 50) : sf::Color(220, 60, 50);
        drawBar(window, 20, y0 + 22.f, 370, 14, hpVal, static_cast<float>(hero.maxHp), hpCol, ghost,
                "HP " + std::to_string(std::max(0, hero.hp)) + " / " + std::to_string(hero.maxHp));
        drawBar(window, 20, y0 + 39.f, 370, 9, static_cast<float>(hero.mp), static_cast<float>(hero.maxMp),
                info().usesMana ? sf::Color(70, 110, 230) : sf::Color(200, 170, 60));
        drawText(window, std::string(resName()) + " " + std::to_string(hero.mp) + "/" + std::to_string(hero.maxMp),
                 205.f, y0 + 35.5f, 11, sf::Color(240, 240, 240), true);
        drawBar(window, 20, y0 + 51.f, 370, 4, static_cast<float>(hero.xp), static_cast<float>(hero.xpNext),
                sf::Color(90, 170, 255));
    }

    void drawLog(float y0) {
        sf::RectangleShape divider({2.f, HUD_H - 20.f});
        divider.setPosition(405.f, y0 + 6.f);
        divider.setFillColor(sf::Color(90, 70, 50));
        window.draw(divider);
        int row = 0;
        const int n = static_cast<int>(log.size());
        for (const std::string& line : log) {
            const float a = 0.45f + 0.55f * (row + 1) / std::max(1, n);
            drawText(window, line, 418, y0 + 2.f + row * 19.f, 13, alpha(sf::Color(230, 225, 215), a));
            ++row;
        }
    }

    void drawHUD() {
        const float y0 = mapBottom();
        const float hl = viewRect.left, hw = viewRect.width;
        const float hudBottom = std::max(WIN_H * 1.f, viewRect.top + viewRect.height);
        gradientRect(window, {hl, y0, hw, HUD_H * 1.f}, sf::Color(40, 30, 32), sf::Color(20, 15, 17));
        if (hudBottom > WIN_H) {
            sf::RectangleShape below({hw, hudBottom - WIN_H});
            below.setPosition(hl, WIN_H * 1.f);
            below.setFillColor(sf::Color(20, 15, 17));
            window.draw(below);
        }
        sf::RectangleShape trim({hw, 3.f});
        trim.setPosition(hl, y0);
        trim.setFillColor(sf::Color(150, 115, 65));
        window.draw(trim);

        if (state == State::Battle || (state == State::Paused && pausedFrom == State::Battle)) {
            drawHeroStats(y0 + 6.f);
            float ix = 20.f;
            const float iy = y0 + 66.f;
            if (hero.defending)       drawStatusIcon(ix, iy, "GUARD", 0, sf::Color(150, 200, 255));
            if (hero.poisonTurns > 0) drawStatusIcon(ix, iy, "POISON", hero.poisonTurns, sf::Color(150, 255, 90));
            if (hero.burnTurns > 0)   drawStatusIcon(ix, iy, "BURN", hero.burnTurns, sf::Color(255, 150, 60));
            if (hero.weakTurns > 0)   drawStatusIcon(ix, iy, "WEAK", hero.weakTurns, sf::Color(200, 130, 255));
            if (hero.sunderTurns > 0) drawStatusIcon(ix, iy, "ARMOR -50%", hero.sunderTurns, sf::Color(255, 180, 90));
            if (heroRaging())         drawStatusIcon(ix, iy, "RAGE", 0, sf::Color(255, 80, 60));
            drawLog(y0 + 6.f);

            // tooltip for the hovered skill, otherwise a tip
            std::string tip = "Watch the enemy's next move. Defend blocks and restores " + std::string(resName()) + ".";
            for (int i = 0; i < 2; ++i)
                if (hovered(BATTLE_RECTS[i + 1]))
                    tip = std::string(info().skills[i].name) + ": " + info().skills[i].desc + "  (" +
                          std::to_string(info().skills[i].cost) + " " + resName() + ", cd " + std::to_string(info().skills[i].cooldown) + ")";
            drawWrapped(window, tip, 20.f, y0 + 83.f, 12, 375.f, 14.f, sf::Color(175, 165, 150), 2);

            const Enemy& e = enemies[battleIdx];
            const bool canAct = !busy();
            auto skillSub = [&](int i) {
                if (hero.skillCd[i] > 0) return "wait " + std::to_string(hero.skillCd[i]);
                return std::to_string(info().skills[i].cost) + " " + resName();
            };
            auto skillOk = [&](int i) { return hero.skillCd[i] == 0 && hero.mp >= info().skills[i].cost; };
            const std::string labels[BATTLE_BUTTONS] = {
                std::string("1 ") + (hero.cls == ClassType::Mage ? "Arcane Bolt" : "Attack"),
                std::string("2 ") + info().skills[0].name, std::string("3 ") + info().skills[1].name,
                "4 Defend", "5 Potion", "6 Flee"};
            const std::string subs[BATTLE_BUTTONS] = {
                "", skillSub(0), skillSub(1), "+8 " + std::string(resName()), "x" + std::to_string(hero.potions),
                statsOf(e).boss ? "no escape" : std::to_string(fleeChance()) + "%"};
            const bool enabled[BATTLE_BUTTONS] = {true, skillOk(0), skillOk(1), true, hero.potions > 0, !statsOf(e).boss};
            for (int i = 0; i < BATTLE_BUTTONS; ++i)
                drawButton(window, BATTLE_RECTS[i], labels[i], canAct && hovered(BATTLE_RECTS[i]),
                           enabled[i] && canAct, subs[i], 14);
        } else {
            drawText(window, room().title, 20, y0 + 8.f, 18, sf::Color(230, 190, 90));
            drawHeroStats(y0 + 34.f);
            drawText(window, "Potions: " + std::to_string(hero.potions) + " (H)    Enemies left: " +
                                 std::to_string(aliveCount()) + (doorOpen() ? "    Door: OPEN" : ""),
                     20, y0 + 96.f, 14, doorOpen() ? sf::Color(140, 255, 160) : sf::Color(220, 220, 220));
            if (hero.statPoints > 0) {
                const float p = 0.6f + 0.4f * std::sin(time * 5.f);
                drawText(window, std::to_string(hero.statPoints) + " attribute points to spend - press C", 20, y0 + 116.f, 13,
                         alpha(sf::Color(255, 215, 90), p));
            }
            drawText(window, "WASD/click: move  H: potion  C: stats  Esc: pause  F11: full", 20, y0 + 136.f, 11,
                     sf::Color(150, 145, 140));
            drawLog(y0 + 6.f);
        }
    }

    // ----- drawing: screens -----
    void drawBackdrop() {
        gradientRect(window, viewRect, sf::Color(30, 16, 24), sf::Color(8, 6, 10));
        addLightless();
        drawParticles(ambient, true);
    }

    // Big soft glow at the bottom of menu screens.
    void addLightless() {
        constexpr int N = 30;
        sf::VertexArray va(sf::TriangleFan, N + 2);
        const sf::Vector2f c(WIN_W / 2.f, WIN_H + 60.f);
        va[0] = sf::Vertex(c, sf::Color(120, 40, 20, 160));
        for (int i = 0; i <= N; ++i) {
            const float a = static_cast<float>(i) / N * 2.f * PI;
            va[i + 1] = sf::Vertex(c + sf::Vector2f(std::cos(a) * 520.f, std::sin(a) * 300.f), sf::Color(0, 0, 0, 0));
        }
        window.draw(va, sf::BlendAdd);
    }

    void drawTitle(const std::string& s, float y, unsigned size, sf::Color col) {
        const float p = 0.5f + 0.5f * std::sin(time * 2.f);
        drawText(window, s, WIN_W / 2.f, y + 3.f, size, sf::Color(0, 0, 0, 150), true);
        sf::Text glow = makeText(s, size);
        const sf::FloatRect b = glow.getLocalBounds();
        glow.setOrigin(b.left + b.width / 2.f, 0.f);
        glow.setPosition(WIN_W / 2.f, y);
        glow.setFillColor(NONE);
        glow.setOutlineThickness((5.f + p * 2.f) * g_textScale);
        glow.setOutlineColor(alpha(col, 0.18f));
        window.draw(glow, sf::BlendAdd);
        drawText(window, s, WIN_W / 2.f, y, size, col, true);
    }

    void drawMenu() {
        drawBackdrop();
        drawTitle("DUNGEON OF THE DEMON QUEEN", 34.f, 38, sf::Color(235, 190, 90));
        drawText(window, "Choose your hero  (click or press 1 - 4)", WIN_W / 2.f, 96.f, 17,
                 sf::Color(200, 195, 190), true);

        for (int i = 0; i < CLASS_COUNT; ++i) {
            const ClassStats& c = CLASSES[i];
            const sf::FloatRect& r = MENU_RECTS[i];
            const bool hov = hovered(r);
            gradientRect(window, r, hov ? sf::Color(95, 70, 45, 240) : sf::Color(55, 40, 32, 230),
                         hov ? sf::Color(55, 38, 25, 240) : sf::Color(30, 22, 20, 230));
            sf::RectangleShape box({r.width, r.height});
            box.setPosition(r.left, r.top);
            box.setFillColor(NONE);
            box.setOutlineThickness(2.f);
            box.setOutlineColor(hov ? sf::Color(255, 215, 120) : sf::Color(150, 115, 65));
            window.draw(box);

            RS rs;
            rs.transform.translate(r.left + 40.f, r.top + r.height / 2.f + 4.f).scale(1.3f, 1.3f);
            drawHeroSprite(window, rs, static_cast<ClassType>(i), time * 10.f, hov, time + i);

            drawText(window, std::to_string(i + 1) + ")  " + c.name, r.left + 84.f, r.top + 5.f, 19, c.color);
            drawText(window, std::string(c.skills[0].name) + "  /  " + c.skills[1].name + "   (" +
                                 (c.usesMana ? "Mana" : "Stamina") + ")",
                     r.left + 84.f, r.top + 28.f, 12, sf::Color(225, 215, 200));
            drawText(window, std::string("Passive: ") + c.passive, r.left + 84.f, r.top + 41.f, 11, sf::Color(170, 165, 160));
            std::string attrs;
            for (int k = 0; k < ATTR_COUNT; ++k) attrs += std::string(ATTR_SHORT[k]) + " " + std::to_string(c.attrs[k]) + "  ";
            drawText(window, attrs, r.left + r.width - 12.f - sf::Text(attrs, font, 12).getLocalBounds().width,
                     r.top + 9.f, 12, sf::Color(200, 200, 200));
        }

        drawButton(window, DIFF_RECT, std::string("Difficulty:  ") + diff().name, hovered(DIFF_RECT));
        drawText(window, "D / arrows to change", WIN_W / 2.f, 426.f, 12, sf::Color(150, 145, 140), true);
        drawText(window, "Explore with WASD / arrows or the mouse. Touch a monster to fight it.",
                 WIN_W / 2.f, 450.f, 14, sf::Color(175, 170, 165), true);
        drawText(window, "Every enemy shows its next move - plan around it! Spend attribute points with C.",
                 WIN_W / 2.f, 470.f, 14, sf::Color(175, 170, 165), true);
        drawText(window, std::string("Esc: quit     F11: fullscreen / window     M: sound ") + (audio.muted ? "OFF" : "ON"),
                 WIN_W / 2.f, 496.f, 12, sf::Color(130, 125, 120), true);
    }

    // Character sheet: spend attribute points and see what they change.
    void drawCharacter() {
        sf::RectangleShape dim({viewRect.width, viewRect.height});
        dim.setPosition(viewRect.left, viewRect.top);
        dim.setFillColor(sf::Color(0, 0, 0, 150));
        window.draw(dim);
        const sf::FloatRect P = CHAR_PANEL;
        drawPanel(window, P, sf::Color(26, 20, 24, 245));
        drawTitle(charLevelUp ? "LEVEL UP!" : "CHARACTER", P.top + 10.f, 30, sf::Color(255, 210, 90));

        const int left = hero.statPoints - pendingTotal();
        drawText(window, std::string(info().name) + "  -  Level " + std::to_string(hero.level), P.left + 24.f, P.top + 60.f, 16,
                 info().color);
        drawText(window, "Points to spend: " + std::to_string(left), P.left + 24.f, P.top + 84.f, 16,
                 left > 0 ? sf::Color(255, 215, 90) : sf::Color(170, 165, 160));

        const bool mage = info().usesMana;
        const std::string effects[ATTR_COUNT] = {
            hero.cls == ClassType::Archer ? "+1 Attack" : "+2 Attack Power",
            hero.cls == ClassType::Archer ? "+2 Attack, +1% crit, dodge, flee" : "+1% crit, +0.5% dodge, +2% flee",
            mage ? "+2 Magic Power, +5 Mana, +0.5 Res" : "+0.5 Magic Resistance",
            mage ? "+8 HP, +0.5 Defense" : "+8 HP, +3 Stamina, +0.5 Defense"};
        for (int i = 0; i < ATTR_COUNT; ++i) {
            const float y = charMinus(i).top;
            drawText(window, ATTR_NAMES[i], P.left + 24.f, y - 2.f, 18, sf::Color(235, 225, 210));
            drawText(window, effects[i], P.left + 24.f, y + 20.f, 12, sf::Color(165, 160, 150));
            drawButton(window, charMinus(i), "-", hovered(charMinus(i)), pending[i] > 0, "", 24);
            const int v = hero.attr[i] + pending[i];
            drawText(window, std::to_string(v), charMinus(i).left + 57.f, y + 5.f, 20,
                     pending[i] > 0 ? sf::Color(120, 255, 140) : sf::Color::White, true);
            drawButton(window, charPlus(i), "+", hovered(charPlus(i)), left > 0, "", 24);
            drawText(window, std::to_string(i + 1), charPlus(i).left + 44.f, y + 9.f, 12, sf::Color(130, 125, 120));
        }

        // derived stats, with the change the pending points would make
        Hero preview = hero;
        for (int i = 0; i < ATTR_COUNT; ++i) preview.attr[i] += pending[i];
        deriveStats(preview);
        const float cx = 548.f;
        drawText(window, "Stats", cx, P.top + 84.f, 16, sf::Color(230, 190, 90));
        struct Row { const char* name; int now, next; const char* suffix; };
        const Row rows[] = {
            {"Health", hero.maxHp, preview.maxHp, ""},
            {mage ? "Mana" : "Stamina", hero.maxMp, preview.maxMp, ""},
            {"Attack Power", hero.atk, preview.atk, ""},
            {"Magic Power", hero.mag, preview.mag, ""},
            {"Defense", hero.def, preview.def, ""},
            {"Magic Res", hero.mr, preview.mr, ""},
            {"Crit chance", hero.crit, preview.crit, "%"},
            {"Dodge", hero.dodge, preview.dodge, "%"},
        };
        float ry = P.top + 112.f;
        for (const Row& r : rows) {
            drawText(window, r.name, cx, ry, 13, sf::Color(190, 185, 175));
            drawText(window, std::to_string(r.next) + r.suffix, cx + 118.f, ry, 13,
                     r.next > r.now ? sf::Color(120, 255, 140) : sf::Color::White);
            if (r.next > r.now)
                drawText(window, "+" + std::to_string(r.next - r.now), cx + 150.f, ry, 12, sf::Color(120, 255, 140));
            ry += 24.f;
        }
        drawText(window, "Items: ATK +" + std::to_string(hero.bonusAtk) + "  MAG +" + std::to_string(hero.bonusMag) +
                             "  DEF +" + std::to_string(hero.bonusDef),
                 cx, ry + 6.f, 11, sf::Color(150, 145, 140));
        drawText(window, "RES +" + std::to_string(hero.bonusMr) + "  HP +" + std::to_string(hero.bonusHp) +
                             "  " + resName() + " +" + std::to_string(hero.bonusMp),
                 cx, ry + 21.f, 11, sf::Color(150, 145, 140));

        drawButton(window, CHAR_RESET, "Undo (Backspace)", hovered(CHAR_RESET), pendingTotal() > 0, "", 14);
        drawButton(window, CHAR_OK, pendingTotal() > 0 ? "Confirm (Enter)" : "Close (Enter)", hovered(CHAR_OK), true, "", 14);
        if (left > 0 && pendingTotal() == 0)
            drawText(window, "Unspent points are kept - press C while exploring to spend them later.",
                     WIN_W / 2.f, CHAR_PANEL.top + CHAR_PANEL.height - 82.f, 12, sf::Color(150, 145, 140), true);
    }

    void drawPause() {
        sf::RectangleShape dim({viewRect.width, viewRect.height});
        dim.setPosition(viewRect.left, viewRect.top);
        dim.setFillColor(sf::Color(0, 0, 0, 160));
        window.draw(dim);
        drawPanel(window, {260.f, 90.f, 280.f, 340.f});
        drawTitle("PAUSED", 104.f, 30, sf::Color(235, 190, 90));
        const std::string labels[4] = {"Resume  (Esc)", std::string("Sound: ") + (audio.muted ? "OFF" : "ON") + "  (M)",
                                       "Quit to menu  (Q)", "Exit game  (X)"};
        for (int i = 0; i < 4; ++i) drawButton(window, PAUSE_RECTS[i], labels[i], hovered(PAUSE_RECTS[i]));
        drawText(window, "Battle: 1 Attack  2/3 Skills  4 Defend", WIN_W / 2.f, 362.f, 12, sf::Color(170, 165, 160), true);
        drawText(window, "5 Potion  6 Flee    C: character sheet", WIN_W / 2.f, 380.f, 12, sf::Color(170, 165, 160), true);
        drawText(window, "Read the enemy's next move and plan!", WIN_W / 2.f, 400.f, 12, sf::Color(170, 165, 160), true);
    }

    void drawEnd() {
        drawBackdrop();
        const bool won = state == State::Victory;
        if (won && std::fmod(time, 0.25f) < 0.02f)
            burst({randFloat(100.f, 700.f), randFloat(80.f, 260.f)}, 30,
                  sf::Color(255, randInt(150, 230), randInt(40, 120)), 40.f, 200.f, 1.5f, 3.f, 1.2f, 80.f, true);
        drawParticles(particles, true);
        drawTitle(won ? "VICTORY!" : "GAME OVER", 120.f, 56, won ? sf::Color(255, 210, 90) : sf::Color(230, 70, 60));
        drawText(window, endText, WIN_W / 2.f, 215.f, 18, sf::Color::White, true);

        RS rs;
        rs.transform.translate(WIN_W / 2.f, 300.f).scale(2.f, 2.f);
        if (!won) rs.transform.rotate(90.f);
        g_alpha = won ? 1.f : 0.6f;
        drawHeroSprite(window, rs, hero.cls, 0.f, false, time, false);
        g_alpha = 1.f;

        drawText(window, std::string(info().name) + "  -  Level " + std::to_string(hero.level) + "  -  " +
                             std::to_string(hero.kills) + " monsters slain  -  " + diff().name,
                 WIN_W / 2.f, 360.f, 15, sf::Color(220, 210, 190), true);
        if (endScreenTime > 1.f)
            drawText(window, "Press Enter or click to return to the menu.", WIN_W / 2.f, 420.f, 15,
                     alpha(sf::Color(180, 175, 170), 0.6f + 0.4f * std::sin(time * 3.f)), true);
    }

    void drawOverlays() {
        if (fade > 0.f) {
            sf::RectangleShape r({viewRect.width, viewRect.height});
            r.setPosition(viewRect.left, viewRect.top);
            r.setFillColor(sf::Color(0, 0, 0, u8(255 * fade)));
            window.draw(r);
        }
        if (flashWhite > 0.f) {
            sf::RectangleShape r({viewRect.width, viewRect.height});
            r.setPosition(viewRect.left, viewRect.top);
            r.setFillColor(sf::Color(255, 255, 255, u8(200 * flashWhite)));
            window.draw(r);
        }
    }

    void drawScene(State s) {
        switch (s) {
            case State::Menu:
                drawMenu();
                break;
            case State::Exploring:
                drawExploration();
                drawHUD();
                break;
            case State::Battle:
                if (battleIdx < 0 || battleIdx >= static_cast<int>(enemies.size())) break;
                drawBattleStage();
                drawHUD();
                break;
            case State::GameOver:
            case State::Victory:
                drawEnd();
                break;
            case State::Paused:
                drawScene(pausedFrom);
                drawPause();
                break;
            case State::Character:
                drawExploration();
                drawHUD();
                drawCharacter();
                break;
        }
    }

    void draw() {
        window.clear(sf::Color(18, 14, 16));
        window.setView(gameView);
        drawScene(state);
        drawOverlays();
        window.display();
    }

    // ----- main loop -----
    void update(float dt) {
        if (state == State::Paused) return;
        time += dt;
        if (state == State::Exploring) updateExploring(dt);
        if (state == State::Battle && battleIdx >= 0) updateBattle(dt);
        if (state == State::GameOver || state == State::Victory) endScreenTime += dt;
        updateEffects(dt);
    }

    void run() {
        while (window.isOpen()) {
            sf::Event ev;
            while (window.pollEvent(ev)) handleEvent(ev);
            const float dt = std::min(frameClock.restart().asSeconds(), 0.05f);
            update(dt);
            draw();
        }
    }
};

} // namespace

// ---------- Entry point ----------
int main() {
    if (!loadFont()) {
        std::cerr << "Could not load a font. Place font.otf or font.ttf next to the program.\n";
        return 1;
    }
    Game game;
    game.run();
    return 0;
}
