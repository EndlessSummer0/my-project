#include "common.hpp"
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
int main() {
    const double t0 = nowMs();
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window* win = SDL_CreateWindow("proto", 1412, 918, 0);
    SDL_Renderer* r = SDL_CreateRenderer(win, "opengl");
    SDL_SetRenderVSync(r, 0);
    std::vector<SDL_Texture*> tex; std::vector<std::pair<float, float>> sz;
    for (auto* b : pickBlobs()) {
        SDL_Surface* s = IMG_Load_IO(SDL_IOFromConstMem(b->data, b->size), true);
        SDL_Texture* t = SDL_CreateTextureFromSurface(r, s);
        SDL_SetTextureScaleMode(t, SDL_SCALEMODE_LINEAR);
        sz.push_back({(float)s->w, (float)s->h}); SDL_DestroySurface(s); tex.push_back(t);
    }
    const double startup = nowMs() - t0;
    const long rssLoaded = rssKiB();
    std::vector<double> t;
    for (int f = 0; f < 700; ++f) {
        const double a = nowMs();
        SDL_Event e; while (SDL_PollEvent(&e)) {}
        SDL_SetRenderDrawColor(r, 20, 20, 30, 255); SDL_RenderClear(r);
        for (size_t k = 0; k < 400; ++k) {
            const size_t i = k % tex.size(); const float w = sz[i].first * 0.25f, h = sz[i].second * 0.25f;
            SDL_FRect d{60 + (k % 20) * 65.f - w / 2, 60 + (k / 20) * 42.f + (f % 30) - h / 2, w, h};
            SDL_RenderTextureRotated(r, tex[i], nullptr, &d, f * 0.2, nullptr, SDL_FLIP_NONE);
        }
        SDL_RenderPresent(r);
        if (f >= 100) t.push_back(nowMs() - a);
    }
    report("SDL3", startup, rssLoaded, t, rssKiB(), (int)tex.size());
}
