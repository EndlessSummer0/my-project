#include "common2.hpp"
#include <SFML/Graphics.hpp>
static const bool DO_TEXT = !std::getenv("NO_TEXT"), DO_FLASH = !std::getenv("NO_FLASH");
static const int DYN = std::getenv("DYN") ? std::atoi(std::getenv("DYN")) : 15;
int main() {
    const double t0 = nowMs();
    sf::RenderWindow win(sf::VideoMode(1412, 918), "p2", sf::Style::Titlebar);
    win.setVerticalSyncEnabled(false);
    sf::Font font; font.loadFromMemory(FONT_DATA, sizeof FONT_DATA);
    sf::Texture tex; const auto b = pickBlobs()[0]; tex.loadFromMemory(b->data, b->size);
    sf::Shader sh; sh.loadFromMemory("uniform sampler2D texture; uniform float flash; void main(){ vec4 c=texture2D(texture,gl_TexCoord[0].xy)*gl_Color; gl_FragColor=vec4(mix(c.rgb,vec3(1.0),flash),c.a);} ", sf::Shader::Fragment);
    sh.setUniform("texture", sf::Shader::CurrentTexture);
    const double startup = nowMs() - t0;
    std::vector<double> t; int px[2][3] = {};
    for (int f = 0; f < 700; ++f) {
        const double a = nowMs();
        sf::Event e; while (win.pollEvent(e)) {}
        win.clear(sf::Color(20, 20, 30));
        if (DO_TEXT) for (int k = 0; k < 60; ++k) {   // 60 strings, 15 change every frame, 3 sizes
            sf::Text s(line(k, f, k < DYN), font, k % 3 == 0 ? 28 : k % 3 == 1 ? 20 : 14);
            s.setPosition(20 + (k % 3) * 300.f, 20 + (k / 3) * 30.f); s.setFillColor(sf::Color::White); win.draw(s);
        }
        sf::RenderStates rs; rs.shader = &sh;
        if (DO_FLASH) for (int k = 0; k < 100; ++k) { sf::Sprite s(tex); s.setPosition(700 + (k % 10) * 60.f, 300 + (k / 10) * 60.f); sh.setUniform("flash", (k % 5) * 0.25f); win.draw(s, rs); }
        sf::Sprite one(tex); one.setPosition(200, 700); sh.setUniform("flash", 0.5f); win.draw(one, rs);
        win.display();
        if (f == 300) { sf::Image im = win.capture(); const auto sz = tex.getSize(); const auto c = im.getPixel(200 + sz.x / 2, 700 + sz.y / 2); px[0][0] = c.r; px[0][1] = c.g; px[0][2] = c.b; }
        if (f >= 100) t.push_back(nowMs() - a);
    }
    std::printf("SFML text+flash px(center, flash .5) = %d,%d,%d\n", px[0][0], px[0][1], px[0][2]);
    report("SFML", startup, 0, t, rssKiB(), 1);
}
