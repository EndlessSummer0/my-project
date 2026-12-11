#include "common.hpp"
#include <SFML/Graphics.hpp>
int main() {
    const double t0 = nowMs();
    sf::RenderWindow win(sf::VideoMode(1412, 918), "proto", sf::Style::Titlebar);
    win.setVerticalSyncEnabled(false);
    std::vector<sf::Texture> tex;
    const auto blobs = pickBlobs();
    tex.resize(blobs.size());
    for (size_t i = 0; i < blobs.size(); ++i) { tex[i].loadFromMemory(blobs[i]->data, blobs[i]->size); tex[i].setSmooth(true); }
    const double startup = nowMs() - t0;
    std::vector<sf::Sprite> sp;
    for (size_t k = 0; k < 400; ++k) { sf::Sprite s(tex[k % tex.size()]); const auto sz = tex[k % tex.size()].getSize(); s.setOrigin(sz.x / 2.f, sz.y / 2.f); sp.push_back(s); }
    const long rssLoaded = rssKiB();
    std::vector<double> t;
    for (int f = 0; f < 700; ++f) {
        const double a = nowMs();
        sf::Event e; while (win.pollEvent(e)) {}
        win.clear(sf::Color(20, 20, 30));
        for (size_t k = 0; k < sp.size(); ++k) { sp[k].setPosition(60 + (k % 20) * 65.f, 60 + (k / 20) * 42.f + (f % 30)); sp[k].setScale(0.25f, 0.25f); sp[k].setRotation(f * 0.2f); win.draw(sp[k]); }
        win.display();
        if (f >= 100) t.push_back(nowMs() - a);
    }
    report("SFML", startup, rssLoaded, t, rssKiB(), (int)tex.size());
}
