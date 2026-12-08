// Saves a picture of each exploration room: every zone (theme) with every room type, so the room
// decorations can be compared before and after a change. Needs a display: DISPLAY=:92.
//   room_shots <out folder> [width height] [theme list, e.g. 0,4] [room list, e.g. 0,2,3]
// Theme numbers follow `enum class Theme`, room numbers `enum class NodeType`. Extra shots: an
// opened treasure chest (treasure_open) and a used altar (altar_used).
#include "../src/persist.hpp"
#include <memory>
#include <sstream>

static std::vector<int> listArg(const char* s, int count) {
    std::vector<int> out;
    if (!s) { for (int i = 0; i < count; ++i) out.push_back(i); return out; }
    std::stringstream ss(s);
    std::string item;
    while (std::getline(ss, item, ',')) out.push_back(std::atoi(item.c_str()));
    return out;
}

int main(int argc, char** argv) {
    if (argc < 2 || !loadFont()) { std::cerr << "usage: room_shots <out folder> [w h] [themes] [rooms]\n"; return 1; }
    const std::string out = argv[1];
    const unsigned w = argc > 3 ? static_cast<unsigned>(std::atoi(argv[2])) : 0u;
    const unsigned h = argc > 3 ? static_cast<unsigned>(std::atoi(argv[3])) : 0u;
    const std::vector<int> themes = listArg(argc > 4 ? argv[4] : nullptr, THEME_COUNT);
    const std::vector<int> rooms = listArg(argc > 5 ? argv[5] : nullptr, NODE_TYPES);
    auto gp = std::make_unique<Game>();
    Game& g = *gp;
    g.muted = true;
    if (w && h) { g.window.create(sf::VideoMode(w, h), "rooms", sf::Style::Default); g.updateView(); }
    g.mode = 0; g.difficulty = 1;
    g.newRun(ClassType::Swordsman);
    static const char* const THEME_FILE[THEME_COUNT] = {"cellar", "catacombs", "swamp", "crypt", "hall", "forge", "lair", "hell", "throne"};
    static const char* const ROOM_FILE[NODE_TYPES] = {"fight", "elite", "shop", "rest", "treasure", "boss", "altar", "cursed", "passage", "mystery"};
    auto snap = [&](const std::string& name) {
        for (int i = 0; i < 90 && (i < 20 || g.fade > 0.f); ++i) g.update(1.f / 60.f);   // past the fade-in
        g.draw();
        sf::Texture t;
        t.create(g.window.getSize().x, g.window.getSize().y);
        t.update(g.window);
        t.copyToImage().saveToFile(out + "/" + name + ".png");
        std::cout << name << "\n";
    };
    for (int th : themes) {
        for (int rm : rooms) {
            g.runSeed = 4242u;
            g.depth = 2 + th * 2;
            if (rm == static_cast<int>(NodeType::Boss)) g.depth = g.bossSpacing() * (1 + th % 4);   // a real boss depth
            g.theme = static_cast<Theme>(th);
            g.nodeType = static_cast<NodeType>(rm);
            g.loadRoom();
            g.state = State::Exploring;
            g.hero.pos = sf::Vector2f(2.5f * TILE, DOOR_Y * TILE + TILE / 2.f);
            g.hero.safeTimer = 0.f;
            const std::string base = std::string(THEME_FILE[th]) + "_" + ROOM_FILE[rm];
            snap(base);
            if (g.nodeType == NodeType::Treasure) {
                g.treasureOpened = true;
                for (Prop& p : g.props) p.used = true;
                snap(base + "_open");
            }
            if (g.nodeType == NodeType::Altar) {
                for (Prop& p : g.props) p.used = true;
                snap(base + "_used");
            }
        }
    }
}
