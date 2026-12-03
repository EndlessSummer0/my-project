// dungeon_sfml.cpp
// Dungeon of the Demon Queen - single-file version.
//
// Requires SFML 2.5 or 2.6 (MinGW build for g++ on Windows).
//
// Build (Windows, g++ 11.3, adjust the SFML paths to your install):
//   g++ -std=c++17 -O2 dungeon_sfml.cpp -o dungeon.exe ^
//       -I"C:/SFML/include" -L"C:/SFML/lib" ^
//       -lsfml-graphics -lsfml-window -lsfml-system
//
// Build (Linux/macOS):
//   g++ -std=c++17 -O2 dungeon_sfml.cpp -o dungeon -lsfml-graphics -lsfml-window -lsfml-system
//
// Runtime files, placed next to the executable:
//   - SFML DLLs: sfml-graphics-2.dll, sfml-window-2.dll, sfml-system-2.dll
//   - MinGW runtime DLLs (libstdc++-6.dll, libgcc_s_seh-1.dll, libwinpthread-1.dll)
//   - font.ttf (any TrueType font; arial.ttf also works if it's copied here)

#include <SFML/Graphics.hpp>

#include <algorithm>
#include <cmath>
#include <deque>
#include <iostream>
#include <random>
#include <string>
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

constexpr float PLAYER_R     = 12.f;
constexpr float ENEMY_R      = 14.f;
constexpr float PLAYER_SPEED = 170.f;
constexpr float ENEMY_SPEED  = 45.f;
constexpr std::size_t MAX_LOG = 5;

// ---------- Random ----------
std::mt19937 rng{std::random_device{}()};
int   randInt(int lo, int hi)       { return std::uniform_int_distribution<int>(lo, hi)(rng); }
float randFloat(float lo, float hi) { return std::uniform_real_distribution<float>(lo, hi)(rng); }
bool  chance(int pct)               { return randInt(1, 100) <= pct; }

int dmgTo(int atk, int def) { return std::max(1, atk - def + randInt(-2, 2)); }

// ---------- Vector helpers ----------
float length(sf::Vector2f v) { return std::sqrt(v.x * v.x + v.y * v.y); }

sf::Vector2f normalized(sf::Vector2f v) {
    const float l = length(v);
    return l > 0.0001f ? sf::Vector2f(v.x / l, v.y / l) : sf::Vector2f(0.f, 0.f);
}

// ---------- Font ----------
sf::Font font;

bool loadFont() {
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

// ---------- Shape and text helpers ----------
sf::CircleShape makeCircle(float r, sf::Color col, sf::Vector2f c) {
    sf::CircleShape s(r);
    s.setOrigin(r, r);
    s.setPosition(c);
    s.setFillColor(col);
    return s;
}

sf::RectangleShape makeRect(sf::Vector2f size, sf::Color col, sf::Vector2f c, float rot = 0.f) {
    sf::RectangleShape s(size);
    s.setOrigin(size.x / 2.f, size.y / 2.f);
    s.setPosition(c);
    s.setRotation(rot);
    s.setFillColor(col);
    return s;
}

sf::ConvexShape makeTri(sf::Vector2f a, sf::Vector2f b, sf::Vector2f c, sf::Color col) {
    sf::ConvexShape s(3);
    s.setPoint(0, a);
    s.setPoint(1, b);
    s.setPoint(2, c);
    s.setFillColor(col);
    return s;
}

void drawText(sf::RenderTarget& t, const std::string& s, float x, float y,
              unsigned size, sf::Color col = sf::Color::White) {
    sf::Text text(s, font, size);
    text.setPosition(x, y);
    text.setFillColor(col);
    t.draw(text);
}

void drawBar(sf::RenderTarget& t, float x, float y, float w, float h,
             int cur, int maxValue, sf::Color fill) {
    sf::RectangleShape bg(sf::Vector2f(w, h));
    bg.setPosition(x, y);
    bg.setFillColor(sf::Color(50, 40, 40));
    t.draw(bg);

    const float frac = std::clamp(static_cast<float>(cur) / maxValue, 0.f, 1.f);
    sf::RectangleShape fg(sf::Vector2f(w * frac, h));
    fg.setPosition(x, y);
    fg.setFillColor(fill);
    t.draw(fg);
}

void drawButton(sf::RenderTarget& t, const sf::FloatRect& r,
                const std::string& label, bool hover) {
    sf::RectangleShape box(sf::Vector2f(r.width, r.height));
    box.setPosition(r.left, r.top);
    box.setFillColor(hover ? sf::Color(115, 84, 52) : sf::Color(70, 50, 35));
    box.setOutlineThickness(2.f);
    box.setOutlineColor(sf::Color(200, 160, 90));
    t.draw(box);

    sf::Text text(label, font, 16);
    const sf::FloatRect b = text.getLocalBounds();
    text.setOrigin(b.left + b.width / 2.f, b.top + b.height / 2.f);
    text.setPosition(r.left + r.width / 2.f, r.top + r.height / 2.f);
    t.draw(text);
}

// ---------- Game data ----------
enum class ClassType { Swordsman, Archer, Berserker };

struct ClassStats {
    const char* name;
    const char* special;
    int maxHp, atk, def;
    sf::Color color;
};

const ClassStats CLASSES[] = {
    {"Swordsman", "Power Strike", 120, 16, 8, sf::Color(70, 130, 220)},
    {"Archer",    "Volley",        90, 16, 4, sf::Color(80, 170, 90)},
    {"Berserker", "Frenzy",       110, 18, 3, sf::Color(200, 70, 50)},
};

enum class EnemyKind { Slime, Skeleton, Lizard, Ogre, Demon, Queen };

struct EnemyStats {
    const char* name;
    int hp, atk, def, count;
    bool boss;
};

const EnemyStats ENEMIES[] = {
    {"Slime",        20,  4, 0, 3, false},
    {"Skeleton",     30,  6, 1, 3, false},
    {"Lizard",       40,  8, 2, 3, false},
    {"Ogre",         60, 10, 3, 3, false},
    {"Demon",        80, 13, 4, 3, false},
    {"Demon Queen", 150, 18, 5, 1, true},
};

struct RoomDef {
    const char* title;
    EnemyKind kind;
    sf::Color floorA, floorB, wall;
};

const RoomDef ROOMS[] = {
    {"Room 1: Mossy Cellar",   EnemyKind::Slime,    sf::Color(52, 70, 48), sf::Color(58, 78, 54), sf::Color(35, 45, 33)},
    {"Room 2: Bone Catacombs", EnemyKind::Skeleton, sf::Color(78, 74, 70), sf::Color(86, 82, 78), sf::Color(50, 47, 45)},
    {"Room 3: Swamp Den",      EnemyKind::Lizard,   sf::Color(45, 60, 55), sf::Color(50, 68, 62), sf::Color(30, 42, 38)},
    {"Room 4: Ogre Hall",      EnemyKind::Ogre,     sf::Color(90, 72, 50), sf::Color(98, 80, 57), sf::Color(60, 45, 30)},
    {"Room 5: Hellgate",       EnemyKind::Demon,    sf::Color(70, 35, 30), sf::Color(78, 40, 34), sf::Color(45, 20, 18)},
    {"Room 6: Throne of Ash",  EnemyKind::Queen,    sf::Color(50, 40, 55), sf::Color(58, 46, 63), sf::Color(30, 22, 35)},
};
constexpr int ROOM_COUNT = 6;
static_assert(sizeof(ROOMS) / sizeof(ROOMS[0]) == ROOM_COUNT, "room count mismatch");

struct Hero {
    ClassType cls;
    int hp, maxHp, atk, def, potions;
    sf::Vector2f pos;
};

struct Enemy {
    EnemyKind kind;
    int hp;
    sf::Vector2f pos, dir;
    float timer;
    bool alive;
    int turn;
};

enum class State { Menu, Exploring, Battle, GameOver, Victory };

const sf::FloatRect MENU_RECTS[3] = {
    sf::FloatRect(80.f, 180.f, 640.f, 56.f),
    sf::FloatRect(80.f, 256.f, 640.f, 56.f),
    sf::FloatRect(80.f, 332.f, 640.f, 56.f),
};
const char* const MENU_LABELS[3] = {
    "1)  Swordsman  -  sturdy. Power Strike deals double damage",
    "2)  Archer  -  agile. 20% dodge. Volley fires three arrows",
    "3)  Berserker  -  brutal. Hits harder below 40% HP",
};
const sf::FloatRect BATTLE_RECTS[3] = {
    sf::FloatRect(20.f,  480.f, 250.f, 32.f),
    sf::FloatRect(275.f, 480.f, 250.f, 32.f),
    sf::FloatRect(530.f, 480.f, 250.f, 32.f),
};

int digitOf(sf::Keyboard::Key k) {
    if (k >= sf::Keyboard::Num1 && k <= sf::Keyboard::Num3)       return k - sf::Keyboard::Num1 + 1;
    if (k >= sf::Keyboard::Numpad1 && k <= sf::Keyboard::Numpad3) return k - sf::Keyboard::Numpad1 + 1;
    return 0;
}

// ---------- Sprites (drawn with shapes, no image files needed) ----------
void drawEyes(sf::RenderTarget& t, sf::Vector2f a, sf::Vector2f b, float r, sf::Color col) {
    t.draw(makeCircle(r, col, a));
    t.draw(makeCircle(r, col, b));
}

void drawSlime(sf::RenderTarget& t, sf::Vector2f c) {
    sf::CircleShape body = makeCircle(ENEMY_R, sf::Color(90, 200, 80), c);
    body.setScale(1.15f, 0.8f);
    t.draw(body);
    const sf::Vector2f l = c + sf::Vector2f(-5, -3), r = c + sf::Vector2f(5, -3);
    drawEyes(t, l, r, 3.f, sf::Color::White);
    drawEyes(t, l, r, 1.5f, sf::Color::Black);
}

void drawSkeleton(sf::RenderTarget& t, sf::Vector2f c) {
    const sf::Color bone(225, 220, 200), dark(120, 115, 100);
    t.draw(makeRect(sf::Vector2f(5, 14), bone, c + sf::Vector2f(0, 12)));
    t.draw(makeRect(sf::Vector2f(12, 2), dark, c + sf::Vector2f(0, 8)));
    t.draw(makeRect(sf::Vector2f(12, 2), dark, c + sf::Vector2f(0, 13)));
    t.draw(makeCircle(11, bone, c + sf::Vector2f(0, -7)));
    t.draw(makeRect(sf::Vector2f(12, 4), bone, c + sf::Vector2f(0, 4)));
    drawEyes(t, c + sf::Vector2f(-4, -8), c + sf::Vector2f(4, -8), 2.8f, sf::Color::Black);
}

void drawLizard(sf::RenderTarget& t, sf::Vector2f c) {
    const sf::Color skin(80, 150, 60), belly(130, 190, 100);
    t.draw(makeRect(sf::Vector2f(16, 5), skin, c + sf::Vector2f(-18, 2), -12.f));
    t.draw(makeRect(sf::Vector2f(3, 7), skin, c + sf::Vector2f(-6, 11)));
    t.draw(makeRect(sf::Vector2f(3, 7), skin, c + sf::Vector2f(6, 11)));
    sf::CircleShape body = makeCircle(13, skin, c);
    body.setScale(1.3f, 0.85f);
    t.draw(body);
    sf::CircleShape bel = makeCircle(7, belly, c + sf::Vector2f(0, 3));
    bel.setScale(1.4f, 0.6f);
    t.draw(bel);
    const sf::Vector2f l = c + sf::Vector2f(5, -4), r = c + sf::Vector2f(9, -4);
    drawEyes(t, l, r, 2.5f, sf::Color(255, 220, 60));
    drawEyes(t, l, r, 1.1f, sf::Color::Black);
}

void drawOgre(sf::RenderTarget& t, sf::Vector2f c) {
    const sf::Color skin(125, 85, 55), white(245, 240, 225);
    t.draw(makeCircle(20, skin, c));
    t.draw(makeRect(sf::Vector2f(30, 5), sf::Color(60, 40, 25), c + sf::Vector2f(0, 9)));
    t.draw(makeTri(c + sf::Vector2f(-9, 5), c + sf::Vector2f(-4, 5), c + sf::Vector2f(-6, -1), white));
    t.draw(makeTri(c + sf::Vector2f(9, 5), c + sf::Vector2f(4, 5), c + sf::Vector2f(6, -1), white));
    drawEyes(t, c + sf::Vector2f(-7, -6), c + sf::Vector2f(7, -6), 3.f, sf::Color(230, 40, 30));
}

void drawDemon(sf::RenderTarget& t, sf::Vector2f c) {
    const sf::Color red(170, 35, 40), horn(60, 30, 30);
    t.draw(makeTri(c + sf::Vector2f(10, 8), c + sf::Vector2f(22, 14), c + sf::Vector2f(12, 12), red));
    t.draw(makeTri(c + sf::Vector2f(-10, -6), c + sf::Vector2f(-16, -22), c + sf::Vector2f(-3, -11), horn));
    t.draw(makeTri(c + sf::Vector2f(10, -6), c + sf::Vector2f(16, -22), c + sf::Vector2f(3, -11), horn));
    t.draw(makeCircle(14, red, c));
    const sf::Vector2f l = c + sf::Vector2f(-5, -2), r = c + sf::Vector2f(5, -2);
    drawEyes(t, l, r, 3.f, sf::Color(255, 230, 60));
    drawEyes(t, l, r, 1.2f, sf::Color::Black);
}

void drawQueen(sf::RenderTarget& t, sf::Vector2f c) {
    const sf::Color robe(120, 30, 140), gold(235, 190, 60);
    t.draw(makeCircle(17, robe, c));
    t.draw(makeRect(sf::Vector2f(26, 6), gold, c + sf::Vector2f(0, -15)));
    for (float x : {-9.f, 0.f, 9.f})
        t.draw(makeTri(c + sf::Vector2f(x - 4, -18), c + sf::Vector2f(x + 4, -18),
                       c + sf::Vector2f(x, -28), gold));
    drawEyes(t, c + sf::Vector2f(-6, -3), c + sf::Vector2f(6, -3), 2.8f, sf::Color(255, 140, 40));
}

void drawEnemySprite(sf::RenderTarget& t, EnemyKind k, sf::Vector2f c) {
    switch (k) {
        case EnemyKind::Slime:    drawSlime(t, c);    break;
        case EnemyKind::Skeleton: drawSkeleton(t, c); break;
        case EnemyKind::Lizard:   drawLizard(t, c);   break;
        case EnemyKind::Ogre:     drawOgre(t, c);     break;
        case EnemyKind::Demon:    drawDemon(t, c);    break;
        case EnemyKind::Queen:    drawQueen(t, c);    break;
    }
}

void drawHeroSprite(sf::RenderTarget& t, ClassType cls, sf::Vector2f c) {
    const sf::Color body = CLASSES[static_cast<int>(cls)].color;
    switch (cls) {
        case ClassType::Swordsman:
            t.draw(makeRect(sf::Vector2f(3, 20), sf::Color(210, 210, 220), c + sf::Vector2f(13, -4), 30.f));
            break;
        case ClassType::Archer:
            t.draw(makeRect(sf::Vector2f(3, 24), sf::Color(120, 80, 40), c + sf::Vector2f(-14, 0)));
            t.draw(makeRect(sf::Vector2f(1, 22), sf::Color::White, c + sf::Vector2f(-12, 0)));
            break;
        case ClassType::Berserker:
            t.draw(makeRect(sf::Vector2f(3, 20), sf::Color(120, 80, 40), c + sf::Vector2f(14, 0), 20.f));
            t.draw(makeRect(sf::Vector2f(9, 10), sf::Color(190, 190, 200), c + sf::Vector2f(17, -8), 20.f));
            break;
    }
    t.draw(makeCircle(PLAYER_R, body, c));
    const sf::Vector2f l = c + sf::Vector2f(-4, -3), r = c + sf::Vector2f(4, -3);
    drawEyes(t, l, r, 2.5f, sf::Color::White);
    drawEyes(t, l, r, 1.2f, sf::Color::Black);
}

// ---------- Game ----------
struct Game {
    sf::RenderWindow window{sf::VideoMode(WIN_W, WIN_H), "Dungeon of the Demon Queen"};
    sf::Clock frameClock;

    State state = State::Menu;
    Hero hero{};
    int roomIdx = 0;
    std::vector<Enemy> enemies;
    int battleIdx = -1;
    std::deque<std::string> log;
    bool hasTarget = false;
    sf::Vector2f target{};
    std::string endText;

    Game() { window.setFramerateLimit(60); }

    // ----- lookups -----
    const RoomDef& room() const { return ROOMS[roomIdx]; }
    const EnemyStats& statsOf(const Enemy& e) const { return ENEMIES[static_cast<int>(e.kind)]; }
    const ClassStats& info() const { return CLASSES[static_cast<int>(hero.cls)]; }
    float mapBottom() const { return static_cast<float>(MAP_H * TILE); }

    sf::Vector2f mouse() const {
        const sf::Vector2i m = sf::Mouse::getPosition(window);
        return sf::Vector2f(static_cast<float>(m.x), static_cast<float>(m.y));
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

    // ----- rooms and flow -----
    void loadRoom(int idx) {
        roomIdx = idx;
        const EnemyStats& st = ENEMIES[static_cast<int>(room().kind)];
        enemies.clear();
        hasTarget = false;
        battleIdx = -1;
        hero.pos = sf::Vector2f(1.5f * TILE, DOOR_Y * TILE + TILE / 2.f);

        for (int i = 0; i < st.count; ++i) {
            sf::Vector2f p;
            for (int attempt = 0; attempt < 300; ++attempt) {
                p = sf::Vector2f(randInt(3, MAP_W - 3) * TILE + TILE / 2.f,
                                 randInt(1, MAP_H - 2) * TILE + TILE / 2.f);
                if (length(p - hero.pos) >= 3.f * TILE && !overlapsEnemy(p)) break;
            }
            enemies.push_back(Enemy{room().kind, st.hp, p, sf::Vector2f(0.f, 0.f), 0.f, true, 0});
        }
        addLog(std::string("Entered ") + room().title);
    }

    void startGame(ClassType c) {
        const ClassStats& s = CLASSES[static_cast<int>(c)];
        hero = Hero{c, s.maxHp, s.maxHp, s.atk, s.def, 3, sf::Vector2f(0.f, 0.f)};
        log.clear();
        addLog(std::string("You are a ") + s.name + ".");
        loadRoom(0);
        state = State::Exploring;
    }

    void nextRoom() {
        if (roomIdx + 1 >= ROOM_COUNT) {
            endText = "The Demon Queen has fallen. The dungeon is silent once more.";
            state = State::Victory;
            return;
        }
        addLog("You step through the door...");
        loadRoom(roomIdx + 1);
    }

    // ----- exploration -----
    void updateExploring(float dt) {
        using K = sf::Keyboard;
        sf::Vector2f dir(0.f, 0.f);
        if (K::isKeyPressed(K::A) || K::isKeyPressed(K::Left))  dir.x -= 1.f;
        if (K::isKeyPressed(K::D) || K::isKeyPressed(K::Right)) dir.x += 1.f;
        if (K::isKeyPressed(K::W) || K::isKeyPressed(K::Up))    dir.y -= 1.f;
        if (K::isKeyPressed(K::S) || K::isKeyPressed(K::Down))  dir.y += 1.f;

        if (dir.x != 0.f || dir.y != 0.f) {
            hasTarget = false;                 // keyboard overrides click-to-move
        } else if (hasTarget) {
            dir = target - hero.pos;
            if (length(dir) < 3.f) {
                hasTarget = false;
                dir = sf::Vector2f(0.f, 0.f);
            }
        }

        moveWithSlide(hero.pos, normalized(dir) * (PLAYER_SPEED * dt), PLAYER_R);

        if (doorOpen() && hero.pos.x > (MAP_W - 1) * TILE) {
            nextRoom();
            return;
        }

        updateEnemies(dt);

        for (int i = 0; i < static_cast<int>(enemies.size()); ++i) {
            const Enemy& e = enemies[i];
            if (e.alive && length(e.pos - hero.pos) < PLAYER_R + ENEMY_R + 4.f) {
                startBattle(i);
                return;
            }
        }
    }

    void updateEnemies(float dt) {
        for (Enemy& e : enemies) {
            if (!e.alive || statsOf(e).boss) continue;

            e.timer -= dt;
            if (e.timer <= 0.f) {
                e.timer = randFloat(0.6f, 1.6f);
                if (chance(25)) {
                    e.dir = sf::Vector2f(0.f, 0.f);
                } else {
                    const float a = randFloat(0.f, 6.2832f);
                    e.dir = sf::Vector2f(std::cos(a), std::sin(a));
                }
            }

            const sf::Vector2f before = e.pos;
            moveWithSlide(e.pos, e.dir * (ENEMY_SPEED * dt), ENEMY_R);
            if (e.pos == before && length(e.dir) > 0.f)
                e.timer = 0.f;                 // hit a wall: pick a new direction next frame
        }
    }

    // ----- battle -----
    void startBattle(int idx) {
        battleIdx = idx;
        state = State::Battle;
        hasTarget = false;
        addLog("A " + std::string(statsOf(enemies[idx]).name) + " attacks!");
    }

    int playerAtk() const {
        const bool enraged = hero.cls == ClassType::Berserker && hero.hp * 10 < hero.maxHp * 4;
        return enraged ? hero.atk * 3 / 2 : hero.atk;
    }

    bool useSpecial(Enemy& e, const EnemyStats& st) {
        switch (hero.cls) {
            case ClassType::Swordsman: {
                const int d = dmgTo(hero.atk * 2, st.def);
                e.hp -= d;
                addLog("POWER STRIKE! " + std::to_string(d) + " damage.");
                return true;
            }
            case ClassType::Archer: {
                int total = 0;
                for (int i = 0; i < 3; ++i) total += dmgTo(hero.atk * 3 / 4, st.def);
                e.hp -= total;
                addLog("VOLLEY! Three arrows deal " + std::to_string(total) + " damage.");
                return true;
            }
            case ClassType::Berserker: {
                if (hero.hp <= 15) {
                    addLog("You are too weak to use Frenzy!");
                    return false;
                }
                hero.hp -= 15;
                const int d = dmgTo(hero.atk * 5 / 2, st.def);
                e.hp -= d;
                addLog("FRENZY! You cut yourself for 15 and deal " + std::to_string(d) + ".");
                return true;
            }
        }
        return false;
    }

    void battleAction(int choice) {
        Enemy& e = enemies[battleIdx];
        const EnemyStats& st = statsOf(e);
        bool acted = true;

        if (choice == 1) {
            const int d = dmgTo(playerAtk(), st.def);
            e.hp -= d;
            addLog("You hit the " + std::string(st.name) + " for " + std::to_string(d) + ".");
        } else if (choice == 2) {
            acted = useSpecial(e, st);
        } else if (choice == 3) {
            if (hero.potions <= 0) {
                addLog("You have no potions left!");
                acted = false;
            } else {
                --hero.potions;
                hero.hp = std::min(hero.maxHp, hero.hp + 35);
                addLog("You drink a potion (+35 HP).");
            }
        }

        if (!acted) return;
        if (e.hp <= 0) {
            onEnemyDefeated(e, st);
            return;
        }
        enemyTurn(e, st);
    }

    void onEnemyDefeated(Enemy& e, const EnemyStats& st) {
        e.alive = false;
        addLog("You defeated the " + std::string(st.name) + "!");
        if (chance(40)) {
            ++hero.potions;
            addLog("It dropped a potion!");
        }
        if (doorOpen()) {
            hero.hp = std::min(hero.maxHp, hero.hp + 20);
            addLog("Room cleared! +20 HP. The door is open.");
        }
        battleIdx = -1;
        state = State::Exploring;
    }

    void enemyTurn(Enemy& e, const EnemyStats& st) {
        int dmg = std::max(1, st.atk - hero.def + randInt(-2, 2));

        if (st.boss && ++e.turn % 3 == 0) {
            dmg *= 2;
            addLog("The Demon Queen unleashes HELLFIRE!");
        }

        if (hero.cls == ClassType::Archer && chance(20)) {
            addLog("You dodge the " + std::string(st.name) + "'s attack!");
        } else {
            hero.hp -= dmg;
            addLog("The " + std::string(st.name) + " hits you for " + std::to_string(dmg) + ".");
        }

        if (hero.hp <= 0) {
            hero.hp = 0;
            endText = "You fell in " + std::string(room().title) + ".";
            state = State::GameOver;
        }
    }

    // ----- input -----
    void handleEvent(const sf::Event& ev) {
        switch (ev.type) {
            case sf::Event::Closed:
                window.close();
                break;
            case sf::Event::KeyPressed:
                if (ev.key.code == sf::Keyboard::Escape) window.close();
                else onKey(ev.key.code);
                break;
            case sf::Event::MouseButtonPressed:
                if (ev.mouseButton.button == sf::Mouse::Left)
                    onClick(sf::Vector2f(static_cast<float>(ev.mouseButton.x),
                                         static_cast<float>(ev.mouseButton.y)));
                break;
            default:
                break;
        }
    }

    void onKey(sf::Keyboard::Key k) {
        const int digit = digitOf(k);
        switch (state) {
            case State::Menu:
                if (digit >= 1 && digit <= 3) startGame(static_cast<ClassType>(digit - 1));
                break;
            case State::Battle:
                if (digit >= 1 && digit <= 3) battleAction(digit);
                break;
            case State::GameOver:
            case State::Victory:
                if (k == sf::Keyboard::Enter) state = State::Menu;
                break;
            case State::Exploring:
                break;
        }
    }

    void onClick(sf::Vector2f p) {
        switch (state) {
            case State::Menu:
                for (int i = 0; i < 3; ++i)
                    if (MENU_RECTS[i].contains(p)) { startGame(static_cast<ClassType>(i)); break; }
                break;
            case State::Battle:
                for (int i = 0; i < 3; ++i)
                    if (BATTLE_RECTS[i].contains(p)) { battleAction(i + 1); break; }
                break;
            case State::Exploring:
                if (p.y < mapBottom()) {
                    target = p;
                    hasTarget = true;
                }
                break;
            case State::GameOver:
            case State::Victory:
                state = State::Menu;
                break;
        }
    }

    // ----- drawing -----
    void drawMap() {
        const RoomDef& r = room();
        const bool open = doorOpen();
        for (int ty = 0; ty < MAP_H; ++ty) {
            for (int tx = 0; tx < MAP_W; ++tx) {
                sf::RectangleShape tile(sf::Vector2f(TILE, TILE));
                tile.setPosition(static_cast<float>(tx * TILE), static_cast<float>(ty * TILE));
                tile.setOutlineThickness(-1.f);
                tile.setOutlineColor(sf::Color(0, 0, 0, 50));

                if (tx == MAP_W - 1 && ty == DOOR_Y) {
                    tile.setFillColor(open ? sf::Color(70, 190, 100) : sf::Color(120, 120, 135));
                } else if (tx == 0 || ty == 0 || tx == MAP_W - 1 || ty == MAP_H - 1) {
                    tile.setFillColor(r.wall);
                } else {
                    tile.setFillColor((tx + ty) % 2 ? r.floorA : r.floorB);
                }
                window.draw(tile);
            }
        }
        drawText(window, open ? ">" : "+", (MAP_W - 1) * TILE + 12.f, DOOR_Y * TILE + 6.f, 22);
    }

    void drawShadow(sf::Vector2f c, float r) {
        sf::CircleShape s = makeCircle(r, sf::Color(0, 0, 0, 90), c + sf::Vector2f(0, r - 2));
        s.setScale(1.1f, 0.35f);
        window.draw(s);
    }

    void drawEnemies() {
        for (int i = 0; i < static_cast<int>(enemies.size()); ++i) {
            const Enemy& e = enemies[i];
            if (!e.alive) continue;
            const EnemyStats& st = statsOf(e);

            drawShadow(e.pos, ENEMY_R);
            drawEnemySprite(window, e.kind, e.pos);

            // Small health bar above each living enemy.
            drawBar(window, e.pos.x - 16.f, e.pos.y - ENEMY_R - 10.f, 32.f, 4.f,
                    std::max(0, e.hp), st.hp, sf::Color(220, 70, 60));

            if (state == State::Battle && i == battleIdx) {
                sf::RectangleShape ring(sf::Vector2f(2 * ENEMY_R + 10, 2 * ENEMY_R + 10));
                ring.setOrigin(ring.getSize() / 2.f);
                ring.setPosition(e.pos);
                ring.setFillColor(sf::Color::Transparent);
                ring.setOutlineThickness(2.f);
                ring.setOutlineColor(sf::Color(255, 80, 80));
                window.draw(ring);
            }
        }
    }

    void drawHero() {
        drawShadow(hero.pos, PLAYER_R);
        if (hasTarget) {
            window.draw(makeCircle(4.f, sf::Color(255, 230, 90, 160), target));
        }
        drawHeroSprite(window, hero.cls, hero.pos);
    }

    void drawHUD() {
        const float y0 = mapBottom();
        sf::RectangleShape panel(sf::Vector2f(WIN_W, HUD_H));
        panel.setPosition(0.f, y0);
        panel.setFillColor(sf::Color(30, 24, 26));
        window.draw(panel);

        const sf::Color gold(230, 190, 90), grey(170, 170, 170);
        const std::string heroLine = std::string(info().name) + "  HP " +
                                     std::to_string(hero.hp) + "/" + std::to_string(hero.maxHp);

        if (state == State::Battle) {
            const Enemy& e = enemies[battleIdx];
            const EnemyStats& st = statsOf(e);
            drawText(window, std::string("Battle: ") + st.name, 20, y0 + 8, 18, gold);
            drawText(window, heroLine, 20, y0 + 34, 15);
            drawBar(window, 20, y0 + 54, 360, 14, hero.hp, hero.maxHp, sf::Color(70, 200, 90));
            drawText(window, std::string(st.name) + "  HP " + std::to_string(std::max(0, e.hp)) +
                             "/" + std::to_string(st.hp), 20, y0 + 78, 15);
            drawBar(window, 20, y0 + 98, 360, 14, std::max(0, e.hp), st.hp, sf::Color(220, 70, 60));

            const std::string labels[3] = {
                "1) Attack",
                std::string("2) ") + info().special,
                "3) Potion (" + std::to_string(hero.potions) + ")",
            };
            for (int i = 0; i < 3; ++i)
                drawButton(window, BATTLE_RECTS[i], labels[i], hovered(BATTLE_RECTS[i]));
        } else {
            drawText(window, room().title, 20, y0 + 8, 18, gold);
            drawText(window, heroLine, 20, y0 + 34, 15);
            drawBar(window, 20, y0 + 54, 360, 14, hero.hp, hero.maxHp, sf::Color(70, 200, 90));
            drawText(window, "Enemies left: " + std::to_string(aliveCount()) +
                             "   Potions: " + std::to_string(hero.potions), 20, y0 + 78, 15);
            drawText(window, "Move: WASD / arrows, or click the floor.", 20, y0 + 104, 14, grey);
            drawText(window, "Walk into a monster to fight. Esc quits.", 20, y0 + 124, 14, grey);
        }

        int row = 0;
        for (const std::string& line : log)
            drawText(window, line, 420, y0 + 8 + row++ * 20.f, 14, sf::Color(220, 220, 220));
    }

    void drawMenu() {
        drawText(window, "DUNGEON OF THE DEMON QUEEN", 110, 60, 34, sf::Color(230, 190, 90));
        drawText(window, "Choose your class (click or press 1 / 2 / 3)", 210, 115, 18,
                 sf::Color(200, 200, 200));
        for (int i = 0; i < 3; ++i)
            drawButton(window, MENU_RECTS[i], MENU_LABELS[i], hovered(MENU_RECTS[i]));
        drawText(window, "Move with WASD / arrows or click the floor. Walk into monsters to fight.",
                 60, 420, 15, sf::Color(170, 170, 170));
        drawText(window, "Battles: click the buttons or press 1 / 2 / 3.",
                 60, 444, 15, sf::Color(170, 170, 170));
    }

    void drawEnd() {
        const bool won = state == State::Victory;
        drawText(window, won ? "VICTORY!" : "GAME OVER", 240, 150, 48,
                 won ? sf::Color(230, 190, 90) : sf::Color(220, 70, 60));
        drawText(window, endText, 80, 240, 18);
        drawText(window, "Press Enter or click to return to the menu.", 200, 300, 16,
                 sf::Color(170, 170, 170));
    }

    void draw() {
        window.clear(sf::Color(18, 14, 16));
        switch (state) {
            case State::Menu:
                drawMenu();
                break;
            case State::Exploring:
            case State::Battle:
                drawMap();
                drawEnemies();
                drawHero();
                drawHUD();
                break;
            case State::GameOver:
            case State::Victory:
                drawEnd();
                break;
        }
        window.display();
    }

    // ----- main loop -----
    void run() {
        while (window.isOpen()) {
            sf::Event ev;
            while (window.pollEvent(ev)) handleEvent(ev);

            const float dt = std::min(frameClock.restart().asSeconds(), 0.05f);
            if (state == State::Exploring) updateExploring(dt);

            draw();
        }
    }
};

} // namespace

// ---------- Entry point ----------
int main() {
    if (!loadFont()) {
        std::cerr << "Could not load a font. Place font.ttf next to the program.\n";
        return 1;
    }
    Game game;
    game.run();
    return 0;
}
