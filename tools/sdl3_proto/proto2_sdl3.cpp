#include "common2.hpp"
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <SDL3_ttf/SDL_ttf.h>
static const bool DO_TEXT = !std::getenv("NO_TEXT"), DO_FLASH = !std::getenv("NO_FLASH");
static const int DYN = std::getenv("DYN") ? std::atoi(std::getenv("DYN")) : 15;
int main() {
    const double t0 = nowMs();
    SDL_Init(SDL_INIT_VIDEO); TTF_Init();
    SDL_Window* win = SDL_CreateWindow("p2", 1412, 918, 0);
    SDL_Renderer* r = SDL_CreateRenderer(win, "opengl"); SDL_SetRenderVSync(r, 0);
    TTF_Font* fonts[3]; const int sizes[3] = {28, 20, 14};
    for (int i = 0; i < 3; ++i) fonts[i] = TTF_OpenFontIO(SDL_IOFromConstMem(FONT_DATA, sizeof FONT_DATA), true, sizes[i]);
    TTF_TextEngine* eng = TTF_CreateRendererTextEngine(r);
    TTF_Text* texts[60];
    for (int k = 0; k < 60; ++k) texts[k] = TTF_CreateText(eng, fonts[k % 3], line(k, 0, k < DYN).c_str(), 0);
    const auto b = pickBlobs()[0];
    SDL_Surface* s = IMG_Load_IO(SDL_IOFromConstMem(b->data, b->size), true);
    SDL_Texture* tex = SDL_CreateTextureFromSurface(r, s);
    // White silhouette (same alpha, RGB 255) drawn with a custom blend: dst = white*(a*f) + dst*(1 - a*f) == mix(c, white, f)
    SDL_Surface* w = SDL_ConvertSurface(s, SDL_PIXELFORMAT_RGBA32);
    for (int y = 0; y < w->h; ++y) { Uint8* p = (Uint8*)w->pixels + y * w->pitch; for (int x = 0; x < w->w; ++x) { p[x * 4] = p[x * 4 + 1] = p[x * 4 + 2] = 255; } }
    SDL_Texture* sil = SDL_CreateTextureFromSurface(r, w);
    if (std::getenv("PLAIN_BLEND")) SDL_SetTextureBlendMode(sil, SDL_BLENDMODE_BLEND); else SDL_SetTextureBlendMode(sil, SDL_ComposeCustomBlendMode(SDL_BLENDFACTOR_SRC_ALPHA, SDL_BLENDFACTOR_ONE_MINUS_SRC_ALPHA, SDL_BLENDOPERATION_ADD,
                                                          SDL_BLENDFACTOR_ZERO, SDL_BLENDFACTOR_ONE, SDL_BLENDOPERATION_ADD));
    const float tw = (float)s->w, th = (float)s->h;
    const double startup = nowMs() - t0;
    std::vector<double> t; int px[3] = {};
    for (int f = 0; f < 700; ++f) {
        const double a = nowMs();
        SDL_Event e; while (SDL_PollEvent(&e)) {}
        SDL_SetRenderDrawColor(r, 20, 20, 30, 255); SDL_RenderClear(r);
        if (DO_TEXT) for (int k = 0; k < 60; ++k) {
            if (k < DYN) TTF_SetTextString(texts[k], line(k, f, true).c_str(), 0);
            TTF_DrawRendererText(texts[k], 20 + (k % 3) * 300.f, 20 + (k / 3) * 30.f);
        }
        if (DO_FLASH) for (int k = 0; k < 100; ++k) {
            SDL_FRect d{700 + (k % 10) * 60.f, 300 + (k / 10) * 60.f, tw, th};
            SDL_RenderTexture(r, tex, nullptr, &d);
            const float fl = (k % 5) * 0.25f;
            if (fl > 0 && !std::getenv("NO_SIL")) { SDL_SetTextureAlphaModFloat(sil, fl); SDL_RenderTexture(r, sil, nullptr, &d); }
        }
        SDL_FRect d{200, 700, tw, th}; SDL_RenderTexture(r, tex, nullptr, &d);
        SDL_SetTextureAlphaModFloat(sil, 0.5f); SDL_RenderTexture(r, sil, nullptr, &d);
        if (f == 300) { SDL_Rect q{200 + (int)tw / 2, 700 + (int)th / 2, 1, 1}; SDL_Surface* rd = SDL_RenderReadPixels(r, &q);
            SDL_ReadSurfacePixel(rd, 0, 0, (Uint8*)&px[0], (Uint8*)&px[1], (Uint8*)&px[2], nullptr); SDL_DestroySurface(rd); }
        SDL_RenderPresent(r);
        if (f >= 100) t.push_back(nowMs() - a);
    }
    std::printf("SDL3 text+flash px(center, flash .5) = %d,%d,%d\n", px[0] & 255, px[1] & 255, px[2] & 255);
    report("SDL3", startup, 0, t, rssKiB(), 1);
}
