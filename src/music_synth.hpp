// music_synth.hpp - the newer music, composed in code: low strings, organ, choir, plucked strings,
// flute, brass, bells and drums. Every song is 8 bars on a 16-step grid; notes that ring past the
// end wrap to the start, so each loop is seamless. Songs that share a timeline (Explore and its
// altar version, the Queen's two phases, the Demon King's three intensities) have the same tempo
// and length, so the game can cross-fade between them at the same spot.
// All of it is original: written and synthesized here, no samples or recordings.
#pragma once

namespace music {

constexpr int SR = 22050;

// The hero theme: one note = {start step (0-127), length in steps, semitones above the key's root}.
// Bars 0-1 over the i chord, 2-3 over VI, 4-5 over iv, 6-7 over V.
struct ThemeNote { int at, len, semi; };
constexpr ThemeNote HERO_THEME[] = {
    {0, 6, 7}, {6, 2, 5}, {8, 4, 3}, {12, 4, 2},
    {16, 8, 0}, {24, 4, -5}, {28, 4, 0},
    {32, 4, 3}, {36, 4, 0}, {40, 4, -4}, {44, 4, 0},
    {48, 12, 3},
    {64, 6, 5}, {70, 2, 7}, {72, 4, 8}, {76, 4, 7},
    {80, 8, 5}, {88, 8, 0},
    {96, 6, 2}, {102, 2, 3}, {104, 4, 2}, {108, 4, -1},
    {112, 12, 2},
};

struct Song {
    std::vector<float> mix;
    int stepLen = 0, total = 0;
    float stepDur = 0.f;
    std::mt19937 r;
    Song(float bpm, unsigned seed) : r(seed) {
        stepDur = 60.f / bpm / 4.f;
        stepLen = static_cast<int>(stepDur * SR);
        total = stepLen * 128;
        mix.assign(static_cast<std::size_t>(total), 0.f);
    }
    float nz() { return std::uniform_real_distribution<float>(-1.f, 1.f)(r); }
    int at(int step) const { return ((step % 128) + 128) % 128 * stepLen; }
    void put(int i, float v) { mix[static_cast<std::size_t>(((i % total) + total) % total)] += v; }

    static float env(float t, float len, float atk, float rel) {
        const float a = atk > 0.f ? std::min(1.f, t / atk) : 1.f;
        const float r = rel > 0.f ? std::clamp((len - t) / rel, 0.f, 1.f) : 1.f;
        return a * r;
    }

    // Low strings: three detuned saws through a soft low-pass, with a slow bow and late vibrato.
    void strings(int start, float dur, float f, float vol, float atk = 0.35f, float bright = 5.f) {
        const int n = static_cast<int>((dur + 0.4f) * SR);
        double ph[3] = {0.0, 0.33, 0.67};
        const float det[3] = {0.996f, 1.f, 1.004f};
        float lp = 0.f;
        const float k = 1.f - std::exp(-2.f * PI * std::min(f * bright, 6000.f) / SR);
        for (int i = 0; i < n; ++i) {
            const float t = static_cast<float>(i) / SR;
            const float vib = 1.f + 0.004f * std::sin(2.f * PI * 5.f * t) * std::min(1.f, t / 0.6f);
            float s = 0.f;
            for (int v = 0; v < 3; ++v) {
                ph[v] += f * det[v] * vib / SR;
                ph[v] -= std::floor(ph[v]);
                s += 2.f * static_cast<float>(ph[v]) - 1.f;
            }
            lp += k * (s / 3.f - lp);
            put(start + i, lp * vol * env(t, dur + 0.4f, atk, 0.4f));
        }
    }

    // One cycle of a waveform made of harmonics, read back with linear interpolation. Organ and
    // choir notes are sums of exact harmonics, so one cycle holds the whole sound: much cheaper
    // than adding sines sample by sample.
    struct Cycle {
        static constexpr int N = 2048;
        std::array<float, N + 1> w{};
        float at(double ph) const {
            const double x = (ph - std::floor(ph)) * N;
            const int i = static_cast<int>(x);
            const float f = static_cast<float>(x - i);
            return w[static_cast<std::size_t>(i)] * (1.f - f) + w[static_cast<std::size_t>(i) + 1] * f;
        }
    };
    template <typename Gain>
    static Cycle makeCycle(int harmonics, Gain gain) {
        Cycle c;
        for (int i = 0; i <= Cycle::N; ++i) {
            const float x = 2.f * PI * static_cast<float>(i) / Cycle::N;
            float v = 0.f;
            for (int h = 1; h <= harmonics; ++h) v += gain(h) * std::sin(x * h);
            c.w[static_cast<std::size_t>(i)] = v;
        }
        return c;
    }

    // Pipe organ: drawbar harmonics (the lowest an octave down), a quick attack and a gentle tremolo.
    void organ(int start, float dur, float f, float vol, bool full = false) {
        // drawbars at 0.5, 1, 2, 3, 4, 6 and 8 times the note: harmonics 1, 2, 4, 6, 8, 12, 16 of f/2
        static const float soft[17] = {0, 0.5f, 1.f, 0, 0.55f, 0, 0.3f, 0, 0.25f, 0, 0, 0, 0, 0, 0, 0, 0};
        static const float loud[17] = {0, 0.8f, 1.f, 0, 0.8f, 0, 0.5f, 0, 0.45f, 0, 0, 0, 0.25f, 0, 0, 0, 0.18f};
        const float* g = full ? loud : soft;
        const float base = f * 0.5f;
        const Cycle cyc = makeCycle(16, [&](int h) { return base * h < 7000.f ? g[h] : 0.f; });
        const int n = static_cast<int>((dur + 0.12f) * SR);
        double ph = 0.0;
        for (int i = 0; i < n; ++i) {
            const float t = static_cast<float>(i) / SR;
            ph += base / SR;
            const float trem = 1.f + 0.06f * std::sin(2.f * PI * 6.2f * t);
            put(start + i, cyc.at(ph) * 0.3f * vol * trem * env(t, dur + 0.12f, 0.03f, 0.12f));
        }
    }

    // Choir "aah": harmonics shaped by the vowel's formants, two singers slightly apart, vibrato.
    void choir(int start, float dur, float f, float vol) {
        auto bump = [](float hz, float c, float w) { return std::exp(-(hz - c) * (hz - c) / (w * w)); };
        const Cycle cyc = makeCycle(16, [&](int h) {
            const float hz = f * h;
            if (hz >= 4500.f) return 0.f;
            return (bump(hz, 750.f, 260.f) + 0.7f * bump(hz, 1150.f, 300.f) + 0.25f * bump(hz, 2700.f, 450.f) + 0.12f) /
                   std::sqrt(static_cast<float>(h));
        });
        const int n = static_cast<int>((dur + 0.5f) * SR);
        double ph[2] = {0.0, 0.37};
        for (int i = 0; i < n; ++i) {
            const float t = static_cast<float>(i) / SR;
            float s = 0.f;
            for (int v = 0; v < 2; ++v) {
                ph[v] += f * (v ? 1.005f : 0.997f) * (1.f + 0.006f * std::sin(2.f * PI * (5.3f + v * 0.6f) * t + v)) / SR;
                s += cyc.at(ph[v]);
            }
            put(start + i, s * 0.12f * vol * env(t, dur + 0.5f, 0.4f, 0.5f));
        }
    }

    // A plucked string (Karplus-Strong): warm and short, like a lute by the fire.
    void pluck(int start, float f, float vol, float decay = 0.996f) {
        const int period = std::max(2, static_cast<int>(SR / f));
        std::vector<float> line(static_cast<std::size_t>(period));
        for (float& x : line) x = nz();
        const int n = static_cast<int>(1.6f * SR);
        for (int i = 0; i < n; ++i) {
            const std::size_t a = static_cast<std::size_t>(i % period), b = static_cast<std::size_t>((i + 1) % period);
            const float out = line[a];
            line[a] = decay * 0.5f * (line[a] + line[b]);
            put(start + i, out * vol * std::min(1.f, (1.6f - static_cast<float>(i) / SR) / 0.2f));
        }
    }

    // Flute or horn lead: triangle with an octave sine, breath and vibrato.
    void lead(int start, float dur, float f, float vol, bool brass = false) {
        const int n = static_cast<int>((dur + 0.15f) * SR);
        double ph = 0.0;
        float lp = 0.f;
        for (int i = 0; i < n; ++i) {
            const float t = static_cast<float>(i) / SR;
            const float vf = f * (1.f + 0.005f * std::sin(2.f * PI * 5.5f * t) * std::min(1.f, t / 0.3f));
            ph += vf / SR;
            ph -= std::floor(ph);
            const float x = static_cast<float>(ph);
            float s;
            if (brass) {   // a saw whose filter opens as the note swells
                const float k = 1.f - std::exp(-2.f * PI * std::min(6000.f, f * (1.5f + 5.f * std::min(1.f, t / 0.12f))) / SR);
                lp += k * ((2.f * x - 1.f) - lp);
                s = lp;
            } else {
                s = (4.f * std::fabs(x - 0.5f) - 1.f) + 0.25f * std::sin(4.f * PI * x) + 0.03f * nz();
            }
            put(start + i, s * vol * env(t, dur + 0.15f, brass ? 0.04f : 0.06f, 0.15f));
        }
    }

    void bell(int start, float f, float vol) {
        static const float ratio[] = {1.f, 2.f, 2.76f, 4.07f};
        static const float g[] = {1.f, 0.5f, 0.35f, 0.2f};
        const int n = static_cast<int>(2.5f * SR);
        for (int i = 0; i < n; ++i) {
            const float t = static_cast<float>(i) / SR;
            float s = 0.f;
            for (int h = 0; h < 4; ++h) s += g[h] * std::sin(2.f * PI * f * ratio[h] * t) * std::exp(-t * (1.2f + h));
            put(start + i, s * vol * std::min(1.f, t / 0.002f) * std::min(1.f, (2.5f - t) / 0.2f));
        }
    }

    // Drums: a gliding sine body with a noise skin.
    void drum(int start, float f0, float f1, float len, float vol, float noiseAmt, float noiseCut) {
        const int n = static_cast<int>(len * SR);
        float lp = 0.f;
        const float k = 1.f - std::exp(-2.f * PI * noiseCut / SR);
        double ph = 0.0;
        for (int i = 0; i < n; ++i) {
            const float t = static_cast<float>(i) / SR, p = t / len;
            ph += (f0 + (f1 - f0) * std::min(1.f, p * 3.f)) / SR;
            lp += k * (nz() - lp);
            const float e = std::exp(-t * 7.f / len) * std::min(1.f, t / 0.002f);
            put(start + i, (std::sin(2.f * PI * static_cast<float>(ph - std::floor(ph))) + noiseAmt * lp * 3.f) * vol * e);
        }
    }
    void hat(int start, float vol) {
        const int n = static_cast<int>(0.05f * SR);
        float prev = 0.f;
        for (int i = 0; i < n; ++i) {
            const float x = nz(), hp = x - prev;
            prev = x;
            put(start + i, hp * vol * std::exp(-static_cast<float>(i) / SR * 90.f));
        }
    }

    std::vector<sf::Int16> finish(float peak = 0.85f) const {
        float m = 0.01f;
        for (float v : mix) m = std::max(m, std::fabs(v));
        const float g = peak / m;
        std::vector<sf::Int16> out(mix.size());
        for (std::size_t i = 0; i < mix.size(); ++i) out[i] = static_cast<sf::Int16>(std::tanh(mix[i] * g * 1.2f) / std::tanh(1.2f) * 31000.f);
        return out;
    }
};

inline float hz(float root, int semis) { return root * std::pow(2.f, semis / 12.f); }

// Chords as {root semitone, minor?} for the 8 bars.
struct Chord { int root; bool minor; };
constexpr Chord HERO_CHORDS[8] = {{0, true}, {0, true}, {-4, false}, {-4, false}, {5, true}, {5, true}, {7, false}, {7, false}};

inline void heroMelody(Song& s, float root, float vol, int octaveShift, bool brass, int fromBar = 0, int toBar = 8, int transpose = 0) {
    for (const ThemeNote& n : HERO_THEME) {
        if (n.at < fromBar * 16 || n.at >= toBar * 16) continue;
        s.lead(s.at(n.at), n.len * s.stepDur * 0.92f, hz(root, n.semi + transpose) * static_cast<float>(1 << octaveShift), vol, brass);
    }
}

// ---- Hero mode ----
// Exploration: low strings and a slow heartbeat pulse under the hero theme on a flute.
// With `altar`, an unsettling layer joins: a trembling half-step cluster up high, a low tritone
// choir and a distant bell. Same tempo and length, so the game can switch at the same spot.
inline std::vector<sf::Int16> explore(bool altar) {
    Song s(66.f, 23);
    const float D2 = 73.42f, D4 = 293.66f;
    for (int bar = 0; bar < 8; ++bar) {
        const Chord c = HERO_CHORDS[bar];
        const int b = bar * 16;
        const float dur = 16 * s.stepDur;
        s.strings(s.at(b), dur, hz(D2, c.root), 0.22f, 0.5f, 4.f);
        s.strings(s.at(b), dur, hz(D2, c.root + 7), 0.13f, 0.6f, 4.f);
        s.strings(s.at(b), dur, hz(D2 * 2.f, c.root + (c.minor ? 3 : 4)), 0.09f, 0.7f, 5.f);
        s.drum(s.at(b), 62.f, 42.f, 0.35f, 0.32f, 0.05f, 300.f);        // the slow pulse: lub...
        s.drum(s.at(b + 3), 58.f, 40.f, 0.3f, 0.2f, 0.05f, 300.f);      // ...dub
        s.drum(s.at(b + 8), 62.f, 42.f, 0.35f, 0.22f, 0.05f, 300.f);
        for (int k = 0; k < 4; ++k) {                                    // a quiet harp walking the chord
            const int tone = k % 3 == 0 ? 0 : k % 3 == 1 ? (c.minor ? 3 : 4) : 7;
            s.pluck(s.at(b + 4 * k + 2), hz(D2 * 4.f, c.root + tone), 0.05f, 0.994f);
        }
    }
    heroMelody(s, D4, 0.11f, 0, false);
    if (altar) {
        for (int bar = 0; bar < 8; bar += 2) {
            const int b = bar * 16;
            for (int k = 0; k < 24; ++k) {                               // trembling cluster: A5 against Bb5
                const float f = hz(D4 * 2.f, (k % 2) ? 8 : 7);
                s.lead(s.at(b + k), s.stepDur * 0.9f, f, 0.025f * std::sin(PI * k / 24.f));
            }
        }
        s.choir(s.at(0), 30 * s.stepDur, hz(D2 * 2.f, 0), 0.5f);
        s.choir(s.at(0), 30 * s.stepDur, hz(D2 * 2.f, 6), 0.35f);         // the tritone
        s.choir(s.at(64), 30 * s.stepDur, hz(D2 * 2.f, -1), 0.45f);
        s.choir(s.at(64), 30 * s.stepDur, hz(D2 * 2.f, 5), 0.3f);
        s.bell(s.at(40), hz(D4, 6), 0.06f);
        s.bell(s.at(104), hz(D4, 1), 0.06f);
    }
    return s.finish(altar ? 0.85f : 0.8f);
}

// Rest, shop and map: the hero theme in F major, warm, with a lute and soft strings.
inline std::vector<sf::Int16> calm() {
    Song s(80.f, 67);
    const float F2 = 87.31f, F4 = 349.23f;
    constexpr Chord warm[8] = {{0, false}, {9, true}, {5, false}, {7, false}, {0, false}, {9, true}, {5, false}, {7, false}};
    for (int bar = 0; bar < 8; ++bar) {
        const Chord c = warm[bar];
        const int b = bar * 16, third = c.minor ? 3 : 4;
        s.strings(s.at(b), 16 * s.stepDur, hz(F2 * 2.f, c.root), 0.1f, 0.6f, 3.f);
        s.strings(s.at(b), 16 * s.stepDur, hz(F2 * 2.f, c.root + third), 0.07f, 0.7f, 3.f);
        s.pluck(s.at(b), hz(F2, c.root), 0.2f, 0.997f);
        s.pluck(s.at(b + 8), hz(F2, c.root + 7), 0.14f, 0.997f);
        static const int arp[8] = {0, 7, 12, 16, 12, 7, 12, 19};
        for (int k = 0; k < 8; ++k) {
            const int semis = arp[k] == 16 ? 12 + third : arp[k] == 19 ? 19 : arp[k];
            s.pluck(s.at(b + 2 * k), hz(F2 * 2.f, c.root + semis), 0.085f, 0.995f);
        }
    }
    // the hero theme, made major and gentle: the same shape, a rest from the dungeon
    for (const ThemeNote& n : HERO_THEME) {
        static const int toMajor[] = {0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 1, 0};   // minor 3rd, 6th, 7th up
        const int pc = ((n.semi % 12) + 12) % 12;
        if (n.at % 32 >= 24) continue;                                      // leave space every 2 bars
        s.lead(s.at(n.at), n.len * s.stepDur * 0.9f, hz(F4, n.semi + toMajor[pc]), 0.07f);
    }
    return s.finish(0.75f);
}

// The Demon Queen: the hero theme turned against the hero, on organ and brass over driving
// strings. Phase 2 adds the choir, heavier drums and the theme an octave higher.
inline std::vector<sf::Int16> queen(bool rage) {
    Song s(132.f, 91);
    const float D2 = 73.42f, D3 = 146.83f;
    for (int bar = 0; bar < 8; ++bar) {
        const Chord c = HERO_CHORDS[bar];
        const int b = bar * 16, third = c.minor ? 3 : 4;
        for (int t : {0, 7, third + 12}) s.organ(s.at(b), 16 * s.stepDur * 0.98f, hz(D3, c.root + t), 0.32f, rage);
        for (int k = 0; k < 16; k += 2)                                    // string ostinato
            s.strings(s.at(b + k), s.stepDur * 1.6f, hz(D2, c.root + ((k / 2) % 4 == 3 ? 7 : 0)), 0.2f, 0.01f, 6.f);
        s.drum(s.at(b), 90.f, 80.f, 0.7f, 0.5f, 0.15f, 400.f);            // timpani
        s.drum(s.at(b + 8), 90.f, 80.f, 0.5f, rage ? 0.45f : 0.3f, 0.15f, 400.f);
        if (rage) {
            for (int k = 0; k < 16; k += 4) s.drum(s.at(b + k), 110.f, 45.f, 0.25f, 0.5f, 0.05f, 300.f);
            for (int k : {4, 12}) s.drum(s.at(b + k), 220.f, 160.f, 0.18f, 0.25f, 0.9f, 3500.f);
            for (int k = 0; k < 16; k += 2) s.hat(s.at(b + k), 0.05f);
            for (int t : {0, third, 7}) s.choir(s.at(b), 16 * s.stepDur, hz(D3, c.root + t), 0.55f);
        } else {
            s.drum(s.at(b + 12), 140.f, 70.f, 0.3f, 0.3f, 0.3f, 900.f);
        }
    }
    heroMelody(s, D3 * 2.f, rage ? 0.12f : 0.14f, rage ? 1 : 0, true);
    return s.finish(0.85f);
}

// ---- Demon King mode: one theme, three intensities on the same timeline ----
// 0 = preparing the dungeon (low organ, a quiet pulse), 1 = invasion (drums and a fragment of the
// heroes' theme as the invaders advance), 2 = the throne (full organ, choir, heavy drums).
inline std::vector<sf::Int16> king(int level) {
    Song s(92.f, 131);
    const float C2 = 65.41f, C3 = 130.81f;
    constexpr Chord dark[8] = {{0, true}, {-4, false}, {5, true}, {7, false}, {0, true}, {-4, false}, {-7, false}, {7, false}};
    for (int bar = 0; bar < 8; ++bar) {
        const Chord c = dark[bar];
        const int b = bar * 16, third = c.minor ? 3 : 4;
        const float dur = 16 * s.stepDur * 0.98f;
        s.organ(s.at(b), dur, hz(C2, c.root), level == 2 ? 0.45f : 0.4f, level == 2);
        s.organ(s.at(b), dur, hz(C3, c.root + third), level == 2 ? 0.32f : 0.22f, level == 2);
        s.organ(s.at(b), dur, hz(C3, c.root + 7), level == 2 ? 0.32f : 0.22f, level == 2);
        s.drum(s.at(b), 55.f, 38.f, 0.4f, 0.3f, 0.04f, 250.f);           // the pulse
        if (level == 0) {
            s.hat(s.at(b + 8), 0.02f);
            if (bar % 4 == 1) s.bell(s.at(b + 6), hz(C3 * 2.f, c.root + 7), 0.05f);
            continue;
        }
        for (int k : {4, 12}) s.drum(s.at(b + k), 200.f, 150.f, 0.16f, 0.18f, 0.9f, 3000.f);   // snare
        for (int k : {6, 10, 14}) s.drum(s.at(b + k), 150.f, 90.f, 0.25f, 0.25f, 0.2f, 700.f); // toms
        for (int k = 0; k < 16; k += 2) s.hat(s.at(b + k), 0.035f);
        if (level == 2) {
            s.drum(s.at(b), 95.f, 85.f, 0.8f, 0.55f, 0.15f, 400.f);                  // timpani
            s.drum(s.at(b + 8), 110.f, 45.f, 0.25f, 0.5f, 0.05f, 300.f);
            for (int t : {0, third, 7}) s.choir(s.at(b), 16 * s.stepDur, hz(C3, c.root + t), 0.6f);
            s.organ(s.at(b), dur, hz(C3 * 2.f, c.root), 0.25f, true);
        }
    }
    // the heroes' theme, moved to C minor: its first two bars, as the invaders march in
    if (level >= 1) {
        for (int pass = 0; pass < 2; ++pass)
            for (const ThemeNote& n : HERO_THEME) {
                if (n.at >= 32) continue;
                s.lead(s.at(n.at + 32 + 64 * pass), n.len * s.stepDur * 0.9f, hz(C3 * 2.f, n.semi), level == 2 ? 0.09f : 0.11f, true);
            }
    }
    return s.finish(0.85f);
}

}   // namespace music
