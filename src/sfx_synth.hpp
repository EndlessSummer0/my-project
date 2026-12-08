// sfx_synth.hpp - a small offline synthesizer for the newer sound effects: filtered noise,
// gliding tones, inharmonic metal and crackle, mixed into one short buffer at startup.
// Everything is made in code (no recordings), so the sounds are original to the game.
#pragma once
#include "util.hpp"

struct SfxSynth {
    static constexpr int SR = 44100;
    enum Shape { Sine, Tri, Saw, Square };
    enum Filter { Low, Band, High };
    std::vector<float> buf;
    std::mt19937 r;

    SfxSynth(float seconds, unsigned seed) : buf(static_cast<std::size_t>(seconds * SR) + 1, 0.f), r(seed) {}
    float nz() { return std::uniform_real_distribution<float>(-1.f, 1.f)(r); }

    // Attack, then an exponential decay, with a short fade at the very end so nothing clicks.
    static float env(float t, float dur, float atk, float dec) {
        const float a = atk > 0.f ? std::min(1.f, t / atk) : 1.f;
        const float d = t > atk ? std::exp(-(t - atk) / std::max(0.001f, dec)) : 1.f;
        const float tail = std::min(1.f, (dur - t) / 0.005f);
        return a * d * std::max(0.f, tail);
    }
    void add(float t0, int i, float v) {
        const std::size_t at = static_cast<std::size_t>(t0 * SR) + static_cast<std::size_t>(i);
        if (at < buf.size()) buf[at] += v;
    }

    // A tone gliding from f0 to f1 (exponential glide), optional vibrato.
    void tone(float t0, float dur, float f0, float f1, float vol, Shape s, float atk, float dec, float vib = 0.f, float vibHz = 6.f) {
        const int n = static_cast<int>(dur * SR);
        if (n <= 0) return;
        const double glide = std::pow(static_cast<double>(f1) / f0, 1.0 / n);   // the exponential glide, one step per sample
        const double vibStep = 2.0 * PI * vibHz / SR;
        double ph = 0.0, f = f0;
        const std::size_t base = static_cast<std::size_t>(t0 * SR);
        const int stop = static_cast<int>(std::min<std::size_t>(n, buf.size() > base ? buf.size() - base : 0));
        for (int i = 0; i < stop; ++i) {
            const float t = static_cast<float>(i) / SR;
            const double fi = vib > 0.f ? f * (1.0 + vib * std::sin(vibStep * i)) : f;
            f *= glide;
            ph += fi / SR;
            ph -= std::floor(ph);
            const float x = static_cast<float>(ph);
            float v = 0.f;
            switch (s) {
                case Sine: v = std::sin(2.f * PI * x); break;
                case Tri: v = 4.f * std::fabs(x - 0.5f) - 1.f; break;
                case Saw: v = 2.f * x - 1.f; break;
                case Square: v = x < 0.5f ? 1.f : -1.f; break;
            }
            buf[base + i] += v * vol * env(t, dur, atk, dec);
        }
    }

    // Noise through a state-variable filter whose cutoff sweeps from c0 to c1 (Hz).
    void noise(float t0, float dur, float vol, float c0, float c1, float q, Filter mode, float atk, float dec) {
        const int n = static_cast<int>(dur * SR);
        if (n <= 0) return;
        const double sweep = std::pow(static_cast<double>(c1) / c0, 1.0 / n);
        double c = c0;
        float low = 0.f, band = 0.f, f = 0.f;
        const std::size_t base = static_cast<std::size_t>(t0 * SR);
        const int stop = static_cast<int>(std::min<std::size_t>(n, buf.size() > base ? buf.size() - base : 0));
        for (int i = 0; i < stop; ++i) {
            if ((i & 15) == 0) f = 2.f * std::sin(PI * static_cast<float>(std::min(c, SR * 0.22)) / SR);   // cutoff, updated every 16 samples
            c *= sweep;
            const float t = static_cast<float>(i) / SR;
            const float x = nz();
            low += f * band;
            const float high = x - low - q * band;
            band += f * high;
            const float v = mode == Low ? low : mode == Band ? band : high;
            buf[base + i] += v * vol * env(t, dur, atk, dec);
        }
    }

    // Inharmonic partials of a struck bar or blade: rings like metal.
    void metal(float t0, float dur, float f, float vol, float dec, float bright = 1.f) {
        static const float ratios[] = {1.f, 2.756f, 5.404f, 8.933f, 13.34f};
        for (int k = 0; k < 5; ++k) {
            const float g = vol * std::pow(0.55f * bright, static_cast<float>(k));
            tone(t0, dur, f * ratios[k], f * ratios[k] * 0.998f, g, Sine, 0.001f, dec / (1.f + 0.6f * k));
        }
    }

    // A bell: harmonic partials with a slow decay.
    void bell(float t0, float dur, float f, float vol, float dec) {
        static const float ratios[] = {1.f, 2.f, 2.4f, 3.f, 4.2f};
        static const float gains[] = {1.f, 0.6f, 0.35f, 0.25f, 0.15f};
        for (int k = 0; k < 5; ++k) tone(t0, dur, f * ratios[k], f * ratios[k], vol * gains[k], Sine, 0.002f, dec / (1.f + 0.4f * k));
    }

    // Short random clicks (bones, embers, grit): each click is a tiny filtered pop.
    void crackle(float t0, float dur, int clicks, float vol, float lo, float hi) {
        for (int k = 0; k < clicks; ++k) {
            const float at = t0 + (nz() * 0.5f + 0.5f) * dur;
            const float c = lo + (nz() * 0.5f + 0.5f) * (hi - lo);
            noise(at, 0.012f + 0.01f * (nz() * 0.5f + 0.5f), vol * (0.6f + 0.4f * (nz() * 0.5f + 0.5f)), c, c, 0.4f, Band, 0.0005f, 0.004f);
        }
    }

    // Normalizes to a target peak and gently soft-clips, then converts to 16-bit.
    std::vector<sf::Int16> finish(float peak) const {
        float m = 0.0001f;
        for (float v : buf) m = std::max(m, std::fabs(v));
        const float g = peak / m;
        const std::size_t fade = std::min<std::size_t>(buf.size(), SR / 100);   // the last 10 ms fade to silence: no click
        std::vector<sf::Int16> out(buf.size());
        for (std::size_t i = 0; i < buf.size(); ++i) {
            const std::size_t left = buf.size() - 1 - i;
            const float end = left < fade ? static_cast<float>(left) / fade : 1.f;
            out[i] = static_cast<sf::Int16>(std::tanh(buf[i] * g * 1.1f) / std::tanh(1.1f) * 32000.f * end);
        }
        return out;
    }
};
