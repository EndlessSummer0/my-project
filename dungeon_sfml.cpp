// Delve or Defend (formerly Dungeon of the Demon Queen) - a small dungeon crawler with turn-based battles.
// Build: g++ -std=c++17 -O2 dungeon_sfml.cpp -o Testdungeon.exe -ISFML/include -LSFML/lib
//        -lsfml-graphics -lsfml-window -lsfml-audio -lsfml-system
// The game code is split into the headers in src/ (see README.md).
#include "src/persist.hpp"

int main() {
    if (!loadFont()) {
        std::cerr << "Could not load a font.\n";
        return 1;
    }
    Game game;
    game.run();
    return 0;
}
