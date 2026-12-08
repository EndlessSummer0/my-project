// room_decor.hpp - what each exploration room looks like: the zone's materials (damp wood in the
// cellar, wall niches in the catacombs, roots in the swamp...) and the room type's own furniture
// (shelves and crates at the merchant, benches at the campfire, a niche around the chest...).
// Everything here is painted once into the room's background texture when the room loads, so it
// costs nothing per frame. It is only decoration: nothing here blocks the hero or the monsters, and
// it uses the background's own random numbers, never the game's, so spawns and loot don't change.
#pragma once

namespace decor {

// Places in the room (game units). The floor is x 40-760, y 40-320; the hero walks in at the left
// door and leaves by the right one on the door row; services stand in the centre; a boss waits
// near the top of the centre column.
constexpr float FLOOR_L = TILE, FLOOR_R = (MAP_W - 1) * TILE, FLOOR_T = TILE, FLOOR_B = (MAP_H - 1) * TILE;
const sf::Vector2f CENTRE(MAP_W / 2.f * TILE, DOOR_Y * TILE + TILE / 2.f);
const sf::Vector2f BOSS_SPOT(MAP_W / 2.f * TILE, 2.7f * TILE);
constexpr float TORCH_X[] = {3 * TILE + TILE / 2.f, 8 * TILE + TILE / 2.f, 13 * TILE + TILE / 2.f, 17 * TILE + TILE / 2.f};

// Spots that clutter must stay off, so the way between the doors, the service in the centre and
// the boss stay easy to read.
inline bool keepOut(sf::Vector2f p, float r, NodeType type) {
    const float doorMid = CENTRE.y;
    if (std::fabs(p.y - doorMid) < TILE + r) return true;                 // the walking line
    const bool centreProp = type == NodeType::Shop || type == NodeType::Rest || type == NodeType::Altar ||
                            type == NodeType::Treasure || type == NodeType::Mystery || type == NodeType::Cursed;
    if (centreProp && length(p - CENTRE) < 2.f * TILE + r) return true;
    if (type == NodeType::Boss && length(p - BOSS_SPOT) < 2.4f * TILE + r) return true;
    if (type == NodeType::Rest && p.x > FLOOR_R - 130.f - r && p.y < FLOOR_T + 70.f + r) return true;   // the smith's corner
    if (type == NodeType::Mystery && (length(p - sf::Vector2f(FLOOR_R - 70.f, FLOOR_B - 46.f)) < 50.f + r ||   // the stone ring
                                      length(p - sf::Vector2f(FLOOR_L + 70.f, FLOOR_T + 34.f)) < 30.f + r)) return true;   // the statue
    if (type == NodeType::Elite)                                                                          // the broken pillars
        for (float x : {FLOOR_L + 170.f, FLOOR_R - 210.f})
            for (float y : {FLOOR_T + 50.f, FLOOR_B - 46.f})
                if (length(p - sf::Vector2f(x, y)) < 34.f + r) return true;
    return false;
}

struct Painter {
    sf::RenderTarget& bg;
    std::mt19937& lr;
    Theme theme;
    NodeType type;
    const ThemeDef& th;
    std::vector<Light>& lights;

    int R(int lo, int hi) { return std::uniform_int_distribution<int>(lo, hi)(lr); }
    float RF(float lo, float hi) { return std::uniform_real_distribution<float>(lo, hi)(lr); }
    sf::Vector2f anyPt() { return {RF(FLOOR_L + 12.f, FLOOR_R - 12.f), RF(FLOOR_T + 12.f, FLOOR_B - 12.f)}; }
    // a free spot near the walls (top or bottom band), away from the walking line and the centre
    sf::Vector2f edgePt(float r = 10.f) {
        sf::Vector2f p = anyPt();
        for (int i = 0; i < 40 && keepOut(p, r, type); ++i) p = anyPt();
        return p;
    }
    void draw(const sf::Drawable& d) { bg.draw(d); }

    // ---- small pieces used by several rooms ----
    void plank(sf::Vector2f c, float len, float rot, sf::Color wood, bool damp) {
        draw(rect({len, 9.f}, wood, c, rot, shade(wood, -35), 1.f));
        const float a = rot * PI / 180.f;
        const sf::Vector2f along(std::cos(a), std::sin(a)), across(-std::sin(a), std::cos(a));
        for (float k : {-2.f, 1.5f})                                       // grain
            draw(seg(c - along * (len * 0.45f) + across * k, c + along * (len * 0.3f) + across * k, 0.8f, shade(wood, -18)));
        draw(circ(1.2f, shade(wood, -45), c + along * (len * 0.38f)));    // a nail
        if (damp) draw(circ(len * 0.22f, sf::Color(20, 30, 22, 110), c - along * (len * 0.32f), NONE, 0.f, {1.f, 0.5f}));
    }
    // A patch of floorboards set into the stone, some missing, dark where the damp got in.
    void boards(sf::Vector2f c, int rows, float w, sf::Color wood) {
        const float h = 9.f, top = c.y - rows * h / 2.f;
        draw(rect({w + 4.f, rows * h + 4.f}, sf::Color(14, 12, 10), c));
        for (int i = 0; i < rows; ++i) {
            const float y = top + i * h + h / 2.f;
            float x = c.x - w / 2.f;
            while (x < c.x + w / 2.f - 4.f) {
                const float len = std::min(RF(22.f, 40.f), c.x + w / 2.f - x);
                if (R(0, 9) != 0) {                                        // now and then a board is gone
                    const sf::Color b = shade(wood, R(-14, 8));
                    draw(rect({len - 1.f, h - 1.f}, b, {x + len / 2.f, y}, 0.f, shade(b, -40), 0.8f));
                    draw(seg({x + 2.f, y - 1.5f}, {x + len - 4.f, y - 1.5f}, 0.7f, shade(b, -18)));
                    draw(circ(0.9f, shade(b, -50), {x + 2.5f, y}));
                    draw(circ(0.9f, shade(b, -50), {x + len - 3.5f, y}));
                    if (R(0, 2) == 0) draw(rect({len * 0.4f, h - 2.f}, sf::Color(16, 28, 20, 120), {x + len * 0.2f + 1.f, y}));   // damp end
                }
                x += len;
            }
        }
        draw(rect({w + 4.f, 3.f}, sf::Color(0, 0, 0, 60), {c.x, top - 1.5f}));
    }
    void crate(sf::Vector2f c, float s, sf::Color wood) {
        draw(rect({s + 4.f, 6.f}, sf::Color(0, 0, 0, 70), c + sf::Vector2f(2.f, s * 0.5f + 1.f)));
        draw(rect({s, s}, wood, c, 0.f, shade(wood, -45), 1.5f));
        draw(rect({s - 6.f, s - 6.f}, NONE, c, 0.f, shade(wood, -22), 1.f));
        draw(seg(c + sf::Vector2f(-s / 2.f + 3.f, -s / 2.f + 3.f), c + sf::Vector2f(s / 2.f - 3.f, s / 2.f - 3.f), 2.f, shade(wood, -15)));
        draw(rect({s, 2.f}, shade(wood, 25), c + sf::Vector2f(0.f, -s / 2.f + 1.f)));
    }
    void sack(sf::Vector2f c, sf::Color cloth) {
        draw(circ(9.f, cloth, c, shade(cloth, -40), 1.f, {1.f, 0.8f}));
        draw(circ(3.f, shade(cloth, -20), c + sf::Vector2f(0.f, -7.f)));
        draw(seg(c + sf::Vector2f(-2.f, -9.f), c + sf::Vector2f(2.f, -9.f), 1.5f, sf::Color(150, 120, 70)));
    }
    void stain(sf::Vector2f c, float r, sf::Color col) {
        for (int k = 0; k < 3; ++k)
            draw(circ(r * RF(0.5f, 1.f), col, c + sf::Vector2f(RF(-r, r) * 0.5f, RF(-r, r) * 0.3f), NONE, 0.f, {1.f, RF(0.45f, 0.7f)}));
    }
    bool nearTorch(float x, float gap = 18.f) const {
        for (float tx : TORCH_X) if (std::fabs(x - tx) < gap) return true;
        return false;
    }
    // x spots along the top wall that stay clear of the torches (and of `avoid` if given)
    std::vector<float> wallSpots(float step, float gap, float avoidX = -1000.f, float avoidGap = 0.f) {
        std::vector<float> xs;
        for (float x = FLOOR_L + 30.f; x < FLOOR_R - 30.f; x += step)
            if (!nearTorch(x, gap) && std::fabs(x - avoidX) > avoidGap) xs.push_back(x);
        return xs;
    }
    void rubble(sf::Vector2f c, int n, sf::Color stone) {
        for (int k = 0; k < n; ++k) {
            const sf::Vector2f p = c + sf::Vector2f(RF(-16.f, 16.f), RF(-8.f, 10.f));
            const float r = RF(1.5f, 4.f);
            draw(poly({p + sf::Vector2f(-r, 0.f), p + sf::Vector2f(-r * 0.3f, -r), p + sf::Vector2f(r, -r * 0.4f), p + sf::Vector2f(r * 0.6f, r * 0.7f)},
                      shade(stone, R(-15, 10)), shade(stone, -50), 0.6f));
        }
    }
    void crack(sf::Vector2f a, int steps, float len, sf::Color col, float w = 1.f) {
        for (int k = 0; k < steps; ++k) {
            const sf::Vector2f b = a + sf::Vector2f(RF(-len, len), RF(-len, len) * 0.6f);
            draw(seg(a, b, w, col));
            a = b;
        }
    }
    sf::Color stoneOf() const { return shade(th.wall, 10); }
    // A worn line on the floor between the two doors: the way through is the clearest thing in the room.
    void walkway() {
        const float y = CENTRE.y;
        gradientRect(bg, {FLOOR_L, y - TILE * 0.9f, FLOOR_R - FLOOR_L, TILE * 0.9f}, sf::Color(255, 240, 210, 0), sf::Color(255, 240, 210, 16));
        gradientRect(bg, {FLOOR_L, y, FLOOR_R - FLOOR_L, TILE * 0.9f}, sf::Color(255, 240, 210, 16), sf::Color(255, 240, 210, 0));
        for (int i = 0; i < 16; ++i) {                                     // scuffs left by boots
            const sf::Vector2f p(RF(FLOOR_L + 30.f, FLOOR_R - 30.f), y + RF(-14.f, 14.f));
            draw(seg(p, p + sf::Vector2f(RF(5.f, 11.f), RF(-1.f, 1.f)), 1.f, sf::Color(0, 0, 0, 40)));
        }
    }

    // ---- the zone's materials ----
    void zoneFloor() {
        switch (theme) {
            case Theme::Moss: {   // damp wood: old planks and a broken crate along the walls, water stains
                const sf::Color wood(84, 60, 38);
                // two patches of old floorboards against the walls
                const sf::Vector2f spots[] = {{FLOOR_L + 70.f, FLOOR_B - 24.f}, {FLOOR_R - 90.f, FLOOR_B - 24.f},
                                              {FLOOR_L + 150.f, FLOOR_T + 24.f}, {FLOOR_R - 210.f, FLOOR_T + 24.f}};
                int placed = 0;
                for (int i = R(0, 3), k = 0; k < 4 && placed < 2; ++k, i = (i + 1) % 4)
                    if (!keepOut(spots[i], 34.f, type)) { boards(spots[i] + sf::Vector2f(RF(-20.f, 20.f), 0.f), 4, RF(70.f, 100.f), wood); ++placed; }
                for (int i = 0; i < 3; ++i) {                                  // a few loose planks lying by the walls
                    const sf::Vector2f p = edgePt(18.f);
                    plank(p, RF(26.f, 38.f), RF(-12.f, 12.f), shade(wood, R(-10, 8)), true);
                }
                for (int i = 0; i < 5; ++i) stain(edgePt(16.f), RF(10.f, 18.f), sf::Color(15, 30, 22, 70));
                const sf::Vector2f c(FLOOR_L + RF(30.f, 60.f), FLOOR_B - 22.f);       // a rotten crate in a corner
                crate(c, 22.f, wood);
                draw(seg(c + sf::Vector2f(-11.f, 6.f), c + sf::Vector2f(4.f, 11.f), 2.f, sf::Color(30, 22, 15)));
                plank(c + sf::Vector2f(26.f, 6.f), 24.f, 14.f, shade(wood, -12), true);
                break;
            }
            case Theme::Bones:    // catacombs: bone piles heaped against the walls
                for (int i = 0; i < 3; ++i) {
                    const sf::Vector2f p = edgePt(20.f);
                    for (int k = 0; k < 7; ++k) {
                        const sf::Vector2f q = p + sf::Vector2f(RF(-12.f, 12.f), RF(-5.f, 5.f));
                        const float a = RF(0.f, 180.f);
                        draw(rect({10.f, 2.2f}, sf::Color(196, 190, 170), q, a, sf::Color(110, 104, 90), 0.5f));
                    }
                    draw(circ(4.5f, sf::Color(212, 206, 186), p + sf::Vector2f(0.f, -3.f), sf::Color(100, 95, 85), 0.8f));
                    draw(circ(1.2f, sf::Color(30, 25, 25), p + sf::Vector2f(-1.7f, -3.5f)));
                    draw(circ(1.2f, sf::Color(30, 25, 25), p + sf::Vector2f(1.7f, -3.5f)));
                }
                break;
            case Theme::Swamp:    // roots growing in from the walls
                for (int i = 0; i < 7; ++i) {
                    const bool top = i % 2 == 0;
                    sf::Vector2f a(RF(FLOOR_L + 20.f, FLOOR_R - 20.f), top ? FLOOR_T : FLOOR_B);
                    if (type == NodeType::Boss && std::fabs(a.x - BOSS_SPOT.x) < 110.f) continue;
                    float w = 5.f;
                    for (int k = 0; k < 6 && w > 0.8f; ++k) {
                        const sf::Vector2f b = a + sf::Vector2f(RF(-10.f, 10.f), (top ? 1.f : -1.f) * RF(5.f, 10.f));
                        draw(seg(a, b, w, sf::Color(70, 52, 34)));
                        draw(seg(a, b, w * 0.4f, sf::Color(100, 78, 52)));
                        if (R(0, 2) == 0) draw(seg(b, b + sf::Vector2f(RF(-10.f, 10.f), (top ? 1.f : -1.f) * RF(3.f, 8.f)), w * 0.4f, sf::Color(70, 52, 34)));
                        a = b;
                        w *= 0.72f;
                    }
                }
                break;
            case Theme::Crypt:    // headstones standing against the top wall
                for (float x : wallSpots(70.f, 24.f, BOSS_SPOT.x, type == NodeType::Boss ? 80.f : 0.f)) {
                    const sf::Vector2f c(x + RF(-8.f, 8.f), FLOOR_T + 12.f);
                    const sf::Color st = shade(sf::Color(105, 108, 120), R(-12, 8));
                    draw(rect({18.f, 5.f}, sf::Color(0, 0, 0, 70), c + sf::Vector2f(2.f, 10.f)));
                    draw(rect({16.f, 16.f}, st, c + sf::Vector2f(0.f, 2.f), RF(-6.f, 6.f), shade(st, -55), 1.f));
                    draw(circ(8.f, st, c + sf::Vector2f(0.f, -5.f), shade(st, -55), 1.f));
                    draw(rect({14.f, 8.f}, st, c + sf::Vector2f(0.f, -1.f)));
                    draw(rect({2.f, 9.f}, shade(st, -40), c + sf::Vector2f(0.f, -2.f)));
                    draw(rect({7.f, 2.f}, shade(st, -40), c + sf::Vector2f(0.f, -4.f)));
                }
                break;
            case Theme::Hall:     // the shadows of the thick roof beams fall across the floor
                for (float x : {FLOOR_L + 100.f, FLOOR_L + 300.f, FLOOR_R - 300.f, FLOOR_R - 100.f})
                    draw(poly({{x - 14.f, FLOOR_T}, {x + 14.f, FLOOR_T}, {x + 50.f, FLOOR_B}, {x + 22.f, FLOOR_B}}, sf::Color(0, 0, 0, 34)));
                for (int i = 0; i < 3; ++i) {                                     // a fallen beam end
                    const sf::Vector2f p = edgePt(22.f);
                    draw(rect({34.f, 12.f}, sf::Color(92, 62, 36), p, RF(-15.f, 15.f), sf::Color(44, 28, 16), 1.5f));
                    draw(circ(5.f, sf::Color(140, 102, 64), p + sf::Vector2f(16.f, 0.f), sf::Color(60, 40, 22), 1.f, {0.5f, 1.f}));
                }
                break;
            case Theme::Forge: {  // riveted metal plates by the walls
                for (int i = 0; i < 5; ++i) {
                    sf::Vector2f p = edgePt(22.f);
                    for (int k = 0; k < 20 && std::fabs(std::fabs(p.y - CENTRE.y) - 2.f * TILE) < 18.f; ++k) p = edgePt(22.f);   // off the channels
                    const sf::Color m = shade(sf::Color(78, 76, 80), R(-10, 10));
                    draw(rect({36.f, 22.f}, m, p, 0.f, shade(m, -40), 1.5f));
                    draw(seg(p + sf::Vector2f(-16.f, -9.f), p + sf::Vector2f(16.f, -9.f), 1.f, shade(m, 30)));
                    for (float dx : {-14.f, 14.f}) for (float dy : {-7.f, 7.f}) draw(circ(1.4f, shade(m, 40), p + sf::Vector2f(dx, dy)));
                    if (R(0, 1)) draw(circ(6.f, sf::Color(100, 50, 30, 80), p + sf::Vector2f(RF(-8.f, 8.f), RF(-4.f, 4.f)), NONE, 0.f, {1.f, 0.6f}));   // rust
                }
                break;
            }
            case Theme::Lair:     // burnt rock: charred boulders by the walls
                for (int i = 0; i < 5; ++i) {
                    const sf::Vector2f p = edgePt(24.f);
                    const float rr = RF(10.f, 18.f);
                    draw(circ(rr * 1.1f, sf::Color(0, 0, 0, 70), p + sf::Vector2f(2.f, rr * 0.5f), NONE, 0.f, {1.f, 0.4f}));
                    draw(poly({p + sf::Vector2f(-rr, rr * 0.4f), p + sf::Vector2f(-rr * 0.7f, -rr * 0.5f), p + sf::Vector2f(0.f, -rr * 0.8f),
                               p + sf::Vector2f(rr * 0.8f, -rr * 0.3f), p + sf::Vector2f(rr, rr * 0.4f)}, sf::Color(74, 60, 52), sf::Color(30, 24, 20), 1.f));
                    draw(poly({p + sf::Vector2f(-rr * 0.6f, -rr * 0.4f), p + sf::Vector2f(0.f, -rr * 0.75f), p + sf::Vector2f(rr * 0.6f, -rr * 0.25f),
                               p + sf::Vector2f(0.f, -rr * 0.1f)}, sf::Color(26, 20, 18)));
                }
                break;
            case Theme::Hell:     // cracked black stone
                for (int i = 0; i < 9; ++i) {
                    const sf::Vector2f p = edgePt(20.f);
                    draw(rect({TILE - 2.f, TILE - 2.f}, sf::Color(0, 0, 0, 70), {std::floor(p.x / TILE) * TILE + TILE / 2.f, std::floor(p.y / TILE) * TILE + TILE / 2.f}));
                    crack(p, 4, 10.f, sf::Color(15, 8, 8), 1.6f);
                    crack(p, 3, 7.f, sf::Color(140, 50, 20, 120), 0.8f);
                }
                break;
            case Theme::Throne: { // a carved border runs round the floor
                const sf::Color gold(150, 120, 70, 120);
                draw(rect({FLOOR_R - FLOOR_L - 16.f, FLOOR_B - FLOOR_T - 16.f}, NONE, {WIN_W / 2.f, (FLOOR_T + FLOOR_B) / 2.f}, 0.f, gold, 1.5f));
                draw(rect({FLOOR_R - FLOOR_L - 24.f, FLOOR_B - FLOOR_T - 24.f}, NONE, {WIN_W / 2.f, (FLOOR_T + FLOOR_B) / 2.f}, 0.f, sf::Color(0, 0, 0, 60), 1.f));
                for (float x = FLOOR_L + 40.f; x < FLOOR_R - 30.f; x += 40.f)
                    for (float y : {FLOOR_T + 8.f, FLOOR_B - 8.f})
                        draw(poly({{x, y - 4.f}, {x + 4.f, y}, {x, y + 4.f}, {x - 4.f, y}}, gold));
                break;
            }
            default: break;
        }
    }
    void zoneWalls() {
        switch (theme) {
            case Theme::Moss:     // moss creeping down the top wall, damp streaks
                for (float x = FLOOR_L + 10.f; x < FLOOR_R - 10.f; x += RF(26.f, 48.f)) {
                    bool nearTorch = false;
                    for (float tx : TORCH_X) nearTorch = nearTorch || std::fabs(x - tx) < 16.f;
                    if (nearTorch) continue;
                    const float len = RF(6.f, 20.f);
                    draw(rect({RF(5.f, 12.f), len}, sf::Color(55, 105, 45, 150), {x, TILE - len / 2.f + 2.f}));
                    draw(rect({1.5f, len * 0.7f}, sf::Color(25, 45, 30, 120), {x + RF(-3.f, 3.f), TILE - len * 0.35f}));
                }
                break;
            case Theme::Bones:    // burial niches cut into the top wall, each with its skull
                for (float x : wallSpots(64.f, 26.f, type == NodeType::Boss || type == NodeType::Treasure || type == NodeType::Passage ? CENTRE.x : -1000.f, 46.f)) {
                    const sf::Vector2f c(x, 22.f);
                    draw(rect({22.f, 18.f}, sf::Color(14, 12, 12), c + sf::Vector2f(0.f, 3.f), 0.f, shade(th.wall, -40), 1.5f));
                    draw(circ(11.f, sf::Color(14, 12, 12), c + sf::Vector2f(0.f, -5.f), shade(th.wall, -40), 1.5f, {1.f, 0.6f}));
                    draw(rect({22.f, 8.f}, sf::Color(14, 12, 12), c + sf::Vector2f(0.f, -1.f)));
                    if (R(0, 3) > 0) {
                        const sf::Vector2f k = c + sf::Vector2f(RF(-3.f, 3.f), 5.f);
                        draw(circ(5.f, sf::Color(190, 184, 165), k, sf::Color(90, 86, 76), 0.8f));
                        draw(circ(1.3f, sf::Color(20, 18, 18), k + sf::Vector2f(-1.8f, -0.5f)));
                        draw(circ(1.3f, sf::Color(20, 18, 18), k + sf::Vector2f(1.8f, -0.5f)));
                    } else {
                        draw(rect({14.f, 2.2f}, sf::Color(180, 174, 156), c + sf::Vector2f(0.f, 9.f), 8.f));
                    }
                    draw(rect({26.f, 3.f}, shade(th.wall, 20), c + sf::Vector2f(0.f, 13.5f)));
                }
                break;
            case Theme::Swamp:    // roots worming through the bricks
                for (int i = 0; i < 5; ++i) {
                    sf::Vector2f a(RF(FLOOR_L, FLOOR_R), 0.f);
                    if (nearTorch(a.x, 20.f)) continue;
                    for (int k = 0; k < 5; ++k) {
                        const sf::Vector2f b = a + sf::Vector2f(RF(-8.f, 8.f), RF(6.f, 9.f));
                        draw(seg(a, b, 3.f, sf::Color(58, 44, 30)));
                        a = b;
                    }
                }
                break;
            case Theme::Hall:     // thick wooden posts and a lintel along the top wall
                draw(rect({FLOOR_R - FLOOR_L + 2.f * TILE, 7.f}, sf::Color(86, 58, 34), {WIN_W / 2.f, 5.f}, 0.f, sf::Color(40, 26, 14), 1.5f));
                for (float x : wallSpots(130.f, 28.f)) {
                    draw(rect({14.f, TILE + 6.f}, sf::Color(96, 64, 38), {x, TILE / 2.f + 3.f}, 0.f, sf::Color(42, 28, 16), 1.5f));
                    draw(seg({x - 3.f, 8.f}, {x - 3.f, TILE}, 0.8f, sf::Color(70, 46, 28)));
                    draw(circ(1.6f, sf::Color(60, 60, 66), {x, 14.f}));
                    draw(circ(1.6f, sf::Color(60, 60, 66), {x, TILE - 4.f}));
                }
                break;
            case Theme::Throne:   // purple banners with gold trim
                for (float x : {FLOOR_L + 200.f, FLOOR_R - 160.f}) {
                    draw(rect({26.f, 3.f}, sf::Color(170, 135, 70), {x, 4.f}));
                    draw(poly({{x - 11.f, 5.f}, {x + 11.f, 5.f}, {x + 11.f, 46.f}, {x, 54.f}, {x - 11.f, 46.f}}, sf::Color(84, 34, 104), sf::Color(190, 150, 70), 1.2f));
                    draw(poly({{x, 20.f}, {x + 5.f, 27.f}, {x, 34.f}, {x - 5.f, 27.f}}, sf::Color(200, 160, 80)));
                }
                break;
            default: break;
        }
    }

    // ---- the room type's own furniture ----
    void roomFloor() {
        const sf::Color wood = shade(sf::Color(96, 66, 40), theme == Theme::Hell || theme == Theme::Lair ? -25 : 0);
        switch (type) {
            case NodeType::Shop: {   // the merchant's corner: crates, sacks, a small rug
                draw(rect({96.f, 46.f}, sf::Color(92, 34, 30, 140), CENTRE + sf::Vector2f(0.f, 10.f), 0.f, sf::Color(150, 115, 60, 110), 1.5f));
                draw(rect({86.f, 36.f}, NONE, CENTRE + sf::Vector2f(0.f, 10.f), 0.f, sf::Color(130, 95, 50, 90), 1.f));
                crate(CENTRE + sf::Vector2f(-92.f, -62.f), 22.f, wood);
                crate(CENTRE + sf::Vector2f(-70.f, -66.f), 16.f, shade(wood, -10));
                crate(CENTRE + sf::Vector2f(94.f, -60.f), 20.f, shade(wood, 8));
                sack(CENTRE + sf::Vector2f(78.f, 70.f), sf::Color(165, 140, 100));
                sack(CENTRE + sf::Vector2f(96.f, 74.f), sf::Color(150, 128, 92));
                for (int k = 0; k < 3; ++k)                                     // a barrel
                    draw(circ(10.f - k * 3.f, k == 0 ? wood : NONE, CENTRE + sf::Vector2f(-88.f, 70.f), sf::Color(60, 60, 66), 1.5f));
                break;
            }
            case NodeType::Rest: {   // a warm refuge: low log benches, bedrolls, the smith's corner
                for (float dy : {-48.f, 50.f}) {
                    const sf::Vector2f c = CENTRE + sf::Vector2f(0.f, dy);
                    draw(rect({58.f, 12.f}, sf::Color(0, 0, 0, 60), c + sf::Vector2f(2.f, 4.f)));
                    draw(rect({56.f, 11.f}, sf::Color(104, 70, 42), c, 0.f, sf::Color(52, 34, 20), 1.5f));
                    for (float ex : {-28.f, 28.f}) draw(circ(5.5f, sf::Color(150, 112, 70), c + sf::Vector2f(ex, 0.f), sf::Color(70, 46, 26), 1.f, {0.5f, 1.f}));
                    draw(seg(c + sf::Vector2f(-20.f, -2.f), c + sf::Vector2f(16.f, -2.f), 1.f, sf::Color(70, 46, 26)));
                }
                for (float dx : {-96.f, 92.f}) {                                // bedrolls: a blanket and its rolled end
                    const sf::Vector2f c = CENTRE + sf::Vector2f(dx, theme == Theme::Forge ? 34.f : 66.f);   // off the forge's channels
                    const float tilt = dx < 0.f ? 10.f : -10.f;
                    draw(rect({16.f, 30.f}, sf::Color(88, 62, 50), c, tilt, sf::Color(46, 30, 24), 1.f));
                    draw(rect({16.f, 3.f}, sf::Color(120, 90, 70), c + sf::Vector2f(0.f, 2.f), tilt));
                    draw(circ(8.f, sf::Color(104, 74, 58), c + sf::Vector2f(dx < 0.f ? 2.5f : -2.5f, -15.f), sf::Color(46, 30, 24), 1.f, {1.f, 0.55f}));
                }
                // the blacksmith's corner (up and to the right): sooty stone, coal, an anvil, a quench bucket
                const sf::Vector2f s(FLOOR_R - 70.f, FLOOR_T + 36.f);
                for (int k = 0; k < 4; ++k) draw(circ(RF(18.f, 30.f), sf::Color(10, 8, 8, 70), s + sf::Vector2f(RF(-26.f, 26.f), RF(-10.f, 14.f)), NONE, 0.f, {1.f, 0.6f}));
                for (int k = 0; k < 14; ++k) {
                    const sf::Vector2f p = s + sf::Vector2f(-34.f + RF(-8.f, 8.f), RF(-4.f, 10.f));
                    draw(circ(RF(2.f, 3.6f), sf::Color(28, 26, 26), p, sf::Color(12, 12, 12), 0.8f));
                    if (R(0, 4) == 0) draw(circ(0.9f, sf::Color(150, 50, 25), p + sf::Vector2f(0.5f, -0.5f)));   // a dull ember, not a flame
                }
                draw(rect({26.f, 8.f}, sf::Color(58, 58, 66), s + sf::Vector2f(8.f, 0.f), 0.f, sf::Color(24, 24, 28), 1.5f));
                draw(rect({12.f, 9.f}, sf::Color(46, 46, 54), s + sf::Vector2f(8.f, 8.f)));
                draw(poly({s + sf::Vector2f(21.f, -4.f), s + sf::Vector2f(30.f, 0.f), s + sf::Vector2f(21.f, 4.f)}, sf::Color(58, 58, 66)));
                draw(circ(7.f, sf::Color(70, 60, 50), s + sf::Vector2f(38.f, 18.f), sf::Color(40, 40, 46), 1.5f));
                draw(circ(5.f, sf::Color(40, 60, 70), s + sf::Vector2f(38.f, 18.f)));
                draw(seg(s + sf::Vector2f(-6.f, 18.f), s + sf::Vector2f(14.f, 24.f), 2.f, sf::Color(90, 90, 96)));    // tongs
                draw(seg(s + sf::Vector2f(-6.f, 20.f), s + sf::Vector2f(14.f, 21.f), 2.f, sf::Color(90, 90, 96)));
                break;
            }
            case NodeType::Elite: {   // broken pillars beside the way, and a reinforced threshold at the exit
                const sf::Color st = stoneOf();
                for (float x : {FLOOR_L + 170.f, FLOOR_R - 210.f})
                    for (float y : {FLOOR_T + 50.f, FLOOR_B - 46.f}) {
                        const sf::Vector2f c(x + RF(-10.f, 10.f), y);
                        draw(circ(17.f, sf::Color(0, 0, 0, 80), c + sf::Vector2f(3.f, 6.f), NONE, 0.f, {1.f, 0.5f}));
                        draw(circ(15.f, shade(st, -10), c, shade(st, -55), 1.5f));
                        draw(circ(11.f, NONE, c, shade(st, 15), 1.f));
                        draw(poly({c + sf::Vector2f(-12.f, -2.f), c + sf::Vector2f(-4.f, -11.f), c + sf::Vector2f(3.f, -4.f), c + sf::Vector2f(10.f, -9.f),
                                   c + sf::Vector2f(8.f, 3.f), c + sf::Vector2f(-6.f, 6.f)}, shade(st, 18), shade(st, -40), 0.8f));   // the broken top
                        crack(c + sf::Vector2f(-4.f, 2.f), 2, 6.f, shade(st, -60));
                        rubble(c + sf::Vector2f(RF(-6.f, 6.f), 16.f), 5, st);
                        const float a = RF(0.f, 360.f) * PI / 180.f;                    // a fallen drum of the column
                        draw(rect({22.f, 12.f}, shade(st, -5), c + sf::Vector2f(std::cos(a) * 30.f, 22.f * (y < CENTRE.y ? 0.5f : -0.5f)), RF(-30.f, 30.f), shade(st, -50), 1.f));
                    }
                const float tx = FLOOR_R - 18.f;                                      // iron plate before the exit
                draw(rect({30.f, 50.f}, sf::Color(62, 62, 68), {tx, CENTRE.y}, 0.f, sf::Color(28, 28, 32), 2.f));
                for (float dy : {-18.f, 0.f, 18.f}) draw(rect({30.f, 2.f}, sf::Color(40, 40, 46), {tx, CENTRE.y + dy}));
                for (float dx : {-11.f, 11.f}) for (float dy : {-21.f, -9.f, 9.f, 21.f}) draw(circ(1.5f, sf::Color(120, 120, 128), {tx + dx, CENTRE.y + dy}));
                for (int k = 0; k < 3; ++k)                                           // claw scratches by the threshold
                    draw(seg({tx - 40.f + k * 5.f, CENTRE.y - 34.f}, {tx - 26.f + k * 5.f, CENTRE.y - 26.f}, 1.f, sf::Color(0, 0, 0, 90)));
                break;
            }
            case NodeType::Treasure: {   // a niche round the chest: a raised dais and a low half-wall behind it
                const sf::Color st = shade(stoneOf(), 12);
                draw(rect({74.f, 44.f}, sf::Color(0, 0, 0, 80), CENTRE + sf::Vector2f(3.f, 6.f)));
                draw(rect({72.f, 42.f}, shade(st, -8), CENTRE + sf::Vector2f(0.f, 4.f), 0.f, shade(st, -55), 1.5f));
                draw(rect({60.f, 32.f}, shade(st, 6), CENTRE + sf::Vector2f(0.f, 1.f), 0.f, shade(st, -30), 1.f));
                draw(rect({72.f, 4.f}, shade(st, -35), CENTRE + sf::Vector2f(0.f, 24.f)));       // the step's edge
                for (int k = 0; k <= 8; ++k) {                                         // half-wall of stones behind
                    const float a = PI * (1.f + k / 8.f);
                    const sf::Vector2f b = CENTRE + sf::Vector2f(std::cos(a) * 52.f, std::sin(a) * 40.f - 2.f);
                    draw(rect({15.f, 11.f}, shade(st, R(-14, 4)), b, a * 180.f / PI + 90.f, shade(st, -60), 1.f));
                }
                for (float dx : {-52.f, 52.f}) {                                       // two short posts
                    draw(circ(7.f, shade(st, 10), CENTRE + sf::Vector2f(dx, -4.f), shade(st, -60), 1.2f));
                    draw(circ(3.f, shade(st, 30), CENTRE + sf::Vector2f(dx, -5.f)));
                }
                for (int k = 0; k < 9; ++k)                                            // a few spilled coins
                    draw(circ(2.f, sf::Color(230, 190, 70), CENTRE + sf::Vector2f(RF(-34.f, 34.f), RF(20.f, 30.f)), sf::Color(130, 95, 30), 0.6f));
                break;
            }
            case NodeType::Boss: {   // the centre stays empty; claw marks, chains and old stains round the edges
                for (float x : {BOSS_SPOT.x - 130.f, BOSS_SPOT.x + 130.f}) {          // chains fixed to the top wall
                    if (theme == Theme::Throne) break;                                  // (the throne room has its pillars there)
                    sf::Vector2f a(x, FLOOR_T);
                    for (int k = 0; k < 6; ++k) {
                        const sf::Vector2f b = a + sf::Vector2f(k % 2 ? 2.f : -2.f, 6.f);
                        draw(circ(3.f, NONE, a + sf::Vector2f(0.f, 3.f), sf::Color(90, 90, 98), 1.4f, {k % 2 ? 0.5f : 1.f, 1.f}));
                        a = b;
                    }
                    draw(circ(6.f, NONE, a + sf::Vector2f(0.f, 6.f), sf::Color(80, 80, 88), 2.f));
                }
                for (int i = 0; i < 4; ++i) {                                          // deep claw marks
                    const sf::Vector2f p = edgePt(26.f);
                    const float a = RF(-40.f, 40.f) * PI / 180.f;
                    for (int k = -1; k <= 1; ++k) {
                        const sf::Vector2f o(k * 6.f, 0.f);
                        draw(seg(p + o, p + o + sf::Vector2f(std::sin(a) * 30.f, std::cos(a) * 18.f), 2.f, sf::Color(0, 0, 0, 110)));
                        draw(seg(p + o + sf::Vector2f(1.f, 0.f), p + o + sf::Vector2f(std::sin(a) * 30.f + 1.f, std::cos(a) * 18.f), 0.8f, sf::Color(255, 255, 255, 25)));
                    }
                }
                for (int i = 0; i < 3; ++i) stain(edgePt(24.f), RF(14.f, 24.f), sf::Color(60, 10, 10, 60));
                for (float x : {FLOOR_L + 40.f, FLOOR_R - 40.f})                    // cracked slabs in the corners
                    for (float y : {FLOOR_T + 30.f, FLOOR_B - 30.f}) crack({x, y}, 5, 12.f, sf::Color(0, 0, 0, 120), 1.4f);
                break;
            }
            case NodeType::Altar: {   // ritual marks round the altar and cracked slabs
                const ArtProp variant = altarArtForTheme(theme);
                const sf::Color ink = variant == ART_ALTAR_CRYPT ? sf::Color(170, 200, 225, 80)
                                    : variant == ART_ALTAR_COURT ? sf::Color(215, 170, 80, 90) : sf::Color(140, 80, 200, 85);
                const sf::Color glyph = variant == ART_ALTAR_COURT ? sf::Color(230, 90, 70, 120) : shade(ink, 40);
                for (int k = 0; k < 24; ++k) {                                         // a broken ring, drawn in short strokes
                    if (k % 6 == 5) continue;
                    const float a0 = k * 2.f * PI / 24.f, a1 = (k + 0.8f) * 2.f * PI / 24.f;
                    draw(seg(CENTRE + sf::Vector2f(std::cos(a0) * 78.f, std::sin(a0) * 42.f + 6.f),
                             CENTRE + sf::Vector2f(std::cos(a1) * 78.f, std::sin(a1) * 42.f + 6.f), 1.5f, ink));
                }
                for (int k = 0; k < 6; ++k) {                                          // marks round the ring
                    const float a = k * 2.f * PI / 6.f + 0.3f;
                    const sf::Vector2f g = CENTRE + sf::Vector2f(std::cos(a) * 66.f, std::sin(a) * 34.f + 6.f);
                    draw(seg(g + sf::Vector2f(-3.f, -3.f), g + sf::Vector2f(3.f, 3.f), 1.f, glyph));
                    draw(seg(g + sf::Vector2f(3.f, -3.f), g + sf::Vector2f(0.f, 4.f), 1.f, glyph));
                }
                for (int k = 0; k < 7; ++k) {                                          // cracks running out from under the altar
                    const float a = RF(0.f, 2.f * PI);
                    crack(CENTRE + sf::Vector2f(std::cos(a) * 26.f, std::sin(a) * 14.f + 8.f), 4, 10.f, sf::Color(0, 0, 0, 110), 1.3f);
                }
                break;
            }
            case NodeType::Cursed: {   // what is left of a ritual: candle stubs, wax, dried stains, chalk (no altar yet)
                for (int i = 0; i < 7; ++i) {
                    const sf::Vector2f p = edgePt(12.f);
                    draw(circ(5.f, sf::Color(215, 205, 180, 120), p + sf::Vector2f(0.f, 4.f), NONE, 0.f, {1.f, 0.5f}));
                    draw(rect({4.f, RF(4.f, 8.f)}, sf::Color(222, 214, 192), p, R(0, 3) == 0 ? 70.f : 0.f, sf::Color(120, 110, 90), 0.6f));
                    draw(rect({1.f, 2.f}, sf::Color(20, 18, 18), p + sf::Vector2f(0.f, -4.f)));   // a dead wick
                }
                for (int i = 0; i < 4; ++i) stain(edgePt(18.f), RF(10.f, 18.f), sf::Color(70, 20, 80, 55));
                for (int i = 0; i < 6; ++i) {
                    const sf::Vector2f p = edgePt(14.f);
                    const float a = RF(0.f, 2.f * PI);
                    for (int k = 0; k < 3; ++k) {
                        const float b0 = a + k * 0.25f, b1 = a + (k + 0.8f) * 0.25f;
                        draw(seg(p + sf::Vector2f(std::cos(b0), std::sin(b0) * 0.6f) * 22.f, p + sf::Vector2f(std::cos(b1), std::sin(b1) * 0.6f) * 22.f, 1.2f, sf::Color(200, 190, 210, 70)));
                    }
                }
                break;
            }
            case NodeType::Passage: {   // footprints that leave the way and stop at the top wall
                const sf::Vector2f from(CENTRE.x - 70.f, CENTRE.y - 8.f), to(CENTRE.x + 40.f, FLOOR_T + 10.f);
                for (int k = 0; k < 9; ++k) {
                    const float t = k / 8.f;
                    const sf::Vector2f p = from + (to - from) * t + sf::Vector2f(0.f, (k % 2 ? 3.f : -3.f));
                    draw(circ(2.6f, sf::Color(215, 205, 180, 45), p, NONE, 0.f, {1.f, 1.5f}));   // prints in the dust
                    draw(circ(1.2f, sf::Color(215, 205, 180, 45), p + sf::Vector2f(0.f, -5.f)));
                }
                for (int k = 0; k < 4; ++k)                                            // a faint draught of dust
                    draw(seg(to + sf::Vector2f(-12.f + k * 8.f, 6.f), to + sf::Vector2f(-16.f + k * 8.f, 20.f), 1.f, sf::Color(220, 210, 190, 30)));
                break;
            }
            case NodeType::Mystery: {   // a strange corner: a ring of small standing stones round a spiral mark
                const sf::Vector2f c(FLOOR_R - 70.f, FLOOR_B - 46.f);
                const sf::Color glow(90, 220, 200, 140);
                for (int k = 0; k < 40; ++k) {
                    const float a0 = k * 0.35f, a1 = (k + 1) * 0.35f;
                    draw(seg(c + sf::Vector2f(std::cos(a0), std::sin(a0) * 0.6f) * (2.f + a0 * 1.6f),
                             c + sf::Vector2f(std::cos(a1), std::sin(a1) * 0.6f) * (2.f + a1 * 1.6f), 1.2f, glow));
                }
                for (int k = 0; k < 6; ++k) {
                    const float a = k * 2.f * PI / 6.f + 0.2f;
                    const sf::Vector2f p = c + sf::Vector2f(std::cos(a) * 34.f, std::sin(a) * 20.f);
                    const sf::Color st = shade(stoneOf(), R(-10, 10));
                    draw(circ(4.f, sf::Color(0, 0, 0, 70), p + sf::Vector2f(1.f, 5.f), NONE, 0.f, {1.f, 0.5f}));
                    draw(rect({7.f, 11.f}, st, p, RF(-8.f, 8.f), shade(st, -55), 1.f));
                    draw(rect({3.f, 1.5f}, glow, p + sf::Vector2f(0.f, -1.f)));
                }
                const sf::Vector2f s(FLOOR_L + 70.f, FLOOR_T + 34.f);                // a toppled statue
                const sf::Color st = shade(stoneOf(), 20);
                draw(rect({30.f, 12.f}, st, s, 12.f, shade(st, -55), 1.f));
                draw(circ(6.f, st, s + sf::Vector2f(20.f, 5.f), shade(st, -55), 1.f));
                rubble(s + sf::Vector2f(-6.f, 10.f), 4, st);
                break;
            }
            default: break;
        }
    }
    void roomWalls() {
        switch (type) {
            case NodeType::Shop: {   // shelves of jars against the top wall, and a lamp
                for (float x : {CENTRE.x - 18.f, CENTRE.x + 70.f}) {
                    const sf::Vector2f c(x, TILE - 6.f);
                    draw(rect({50.f, 4.f}, sf::Color(90, 62, 38), c, 0.f, sf::Color(40, 26, 16), 1.f));
                    draw(rect({50.f, 4.f}, sf::Color(90, 62, 38), c + sf::Vector2f(0.f, -16.f), 0.f, sf::Color(40, 26, 16), 1.f));
                    for (int row = 0; row < 2; ++row)
                        for (int k = 0; k < 5; ++k) {
                            const sf::Color jar = k % 3 == 0 ? sf::Color(170, 60, 60) : k % 3 == 1 ? sf::Color(70, 120, 170) : sf::Color(190, 170, 90);
                            const sf::Vector2f j = c + sf::Vector2f(-20.f + k * 10.f, -6.f - row * 16.f);
                            draw(rect({6.f, 7.f}, shade(jar, -20 * row), j, 0.f, shade(jar, -60), 0.8f));
                            draw(rect({4.f, 2.f}, sf::Color(220, 210, 190, 120), j + sf::Vector2f(0.f, -4.f)));
                        }
                }
                const sf::Vector2f lamp(CENTRE.x + 26.f, TILE * 0.5f);
                draw(seg(lamp + sf::Vector2f(0.f, -20.f), lamp, 1.2f, sf::Color(50, 45, 40)));
                draw(rect({9.f, 12.f}, sf::Color(255, 200, 110), lamp + sf::Vector2f(0.f, 6.f), 0.f, sf::Color(70, 55, 35), 1.5f));
                draw(rect({11.f, 3.f}, sf::Color(70, 55, 35), lamp + sf::Vector2f(0.f, -1.f)));
                lights.push_back(Light{lamp + sf::Vector2f(0.f, 10.f), 60.f, sf::Color(120, 85, 35)});
                break;
            }
            case NodeType::Rest: {   // the smith's tools hanging on the top wall, soot above his corner
                const float x = FLOOR_R - 150.f;   // between two torches
                gradientRect(bg, {x - 30.f, 4.f, 80.f, TILE - 4.f}, sf::Color(0, 0, 0, 0), sf::Color(0, 0, 0, 90));
                draw(seg({x, 12.f}, {x, 32.f}, 2.5f, sf::Color(100, 75, 50)));                // hammer
                draw(rect({12.f, 6.f}, sf::Color(85, 85, 92), {x, 12.f}, 0.f, sf::Color(30, 30, 34), 1.f));
                draw(seg({x + 14.f, 10.f}, {x + 12.f, 34.f}, 1.8f, sf::Color(95, 95, 100)));    // tongs
                draw(seg({x + 18.f, 10.f}, {x + 20.f, 34.f}, 1.8f, sf::Color(95, 95, 100)));
                draw(circ(1.6f, sf::Color(60, 60, 64), {x + 16.f, 11.f}));
                break;
            }
            case NodeType::Elite:     // iron bands on the wall round the exit
                for (float y : {DOOR_Y * TILE - 10.f, DOOR_Y * TILE + TILE + 10.f}) {
                    draw(rect({TILE * 1.f, 8.f}, sf::Color(66, 66, 72), {FLOOR_R + TILE / 2.f, y}, 0.f, sf::Color(26, 26, 30), 1.5f));
                    for (float dx : {-12.f, 0.f, 12.f}) draw(circ(1.6f, sf::Color(130, 130, 138), {FLOOR_R + TILE / 2.f + dx, y}));
                }
                break;
            case NodeType::Boss: {    // a great arch in the top wall behind the boss, and a heavy frame round the exit
                const float x = BOSS_SPOT.x;
                const sf::Color st = shade(th.wall, 18);
                draw(rect({64.f, 34.f}, sf::Color(8, 6, 8), {x, 23.f}));
                draw(circ(32.f, sf::Color(8, 6, 8), {x, 10.f}, NONE, 0.f, {1.f, 0.4f}));
                for (int k = 0; k <= 8; ++k) {                                          // the arch stones
                    const float a = PI * (1.f + k / 8.f);
                    draw(rect({12.f, 9.f}, shade(st, k == 4 ? 25 : R(-10, 6)), {x + std::cos(a) * 38.f, 14.f + std::sin(a) * 14.f}, a * 180.f / PI + 90.f, shade(st, -60), 1.f));
                }
                for (float dx : {-38.f, 38.f}) draw(rect({10.f, 28.f}, st, {x + dx, 27.f}, 0.f, shade(st, -60), 1.f));
                for (float dx = -26.f; dx <= 26.f; dx += 8.7f)                         // a raised portcullis
                    draw(poly({{x + dx - 2.f, 2.f}, {x + dx + 2.f, 2.f}, {x + dx + 2.f, 10.f}, {x + dx, 14.f}, {x + dx - 2.f, 10.f}}, sf::Color(70, 70, 78)));
                draw(rect({56.f, 2.5f}, sf::Color(70, 70, 78), {x, 4.f}));
                for (float y : {DOOR_Y * TILE - 8.f, DOOR_Y * TILE + TILE + 8.f})      // the exit's frame
                    draw(rect({TILE + 4.f, 14.f}, st, {FLOOR_R + TILE / 2.f, y}, 0.f, shade(st, -60), 1.5f));
                break;
            }
            case NodeType::Passage: { // a hidden door's outline in the top wall: only a thin seam and a loose brick
                const float x = CENTRE.x + 40.f;
                const sf::Color seam(0, 0, 0, 170);
                draw(seg({x - 13.f, TILE}, {x - 13.f, 8.f}, 1.f, seam));
                draw(seg({x + 13.f, TILE}, {x + 13.f, 8.f}, 1.f, seam));
                draw(seg({x - 13.f, 8.f}, {x + 13.f, 8.f}, 1.f, seam));
                draw(rect({9.f, 8.f}, shade(th.wall, 18), {x + 5.f, 25.f}, 0.f, sf::Color(0, 0, 0, 120), 0.8f));
                break;
            }
            default: break;
        }
    }
};

}   // namespace decor
