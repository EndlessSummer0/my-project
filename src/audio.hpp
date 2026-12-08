// audio.hpp - sound effects and music, all synthesized in code at startup.
#pragma once
#include "util.hpp"
#include "sfx_synth.hpp"
#include <atomic>
#include <thread>

// ---------- Sound (synthesized at startup, no audio files needed) ----------
enum class Sfx {
    Click, Swing, Hit, Crit, Hurt, Dodge, Heal, LevelUp, EnemyDie, Door, Bubble,
    Fire, Charge, Smash, Shield, Roar, Flee, Pickup, Encounter, Victory, GameOver, Error,
    Frost, Zap, Flap, Screech, Coin, Holy, Smoke, Chomp, Unlock, Whoosh,
    // Hero weapons and spells (sfx_bank.hpp): a sound when the blow starts and one when it lands.
    SwordSwing, SwordHit, ShieldBash, AxeSwing, AxeHit, BowRelease, ArrowWhistle, ArrowHit, DaggerSwish, DaggerHit,
    MaceSwing, MaceHit, KatanaSlash, KatanaCut, SpearThrust, SpearHit, LanceSweep, RuneHum, FistWhoosh, FistHit,
    HammerSwing, HammerHit, BoneWhisper, BoneRise, MageCharge, ArcaneCast, ArcaneHit, FireLaunch, FireHit, IceHit,
    DarkHit, HolyHit, HolyChime, CritLayer, Whiff, BlockClank, HurtArmor, HurtLight, HurtHeavy, HeroFall,
    // Monster families: attack, hurt and death.
    WetAttack, WetHurt, WetDie, BatHurt, BatDie, BoneClack, BoneHurt, BoneDie, ClawRake, FleshHurt, BeastDie,
    TotemKnock, Chant, SpectralAttack, SpectralHurt, SpectralDie, ClubSwing, OgreHurt, HeavyDie, StoneSlam,
    StoneHurt, StoneDie, BladeCut, BossDie,
    // Boss and mini-boss signatures, so each can be told apart without looking.
    DragonInhale, MagmaPulse, QueenRage, KingHorn, MimicCreak, MimicKingCreak, BloodRitual, AnvilClang,
    SlimeKingCall, BoneLordCall, MatriarchCall, LichCall, WarHorn, PitGrowl, TotemDrum,
    // Rooms and Demon King alerts.
    FireCrackle, PactSeal, AltarHum, InvasionHorn, RoomFall, ThroneAlarm,
    Count
};

// How much a sound matters when many play at once: warnings beat hits, hits beat clicks.
int sfxPriority(Sfx s) {
    switch (s) {
        case Sfx::Charge: case Sfx::Roar: case Sfx::Encounter: case Sfx::Victory: case Sfx::GameOver: case Sfx::LevelUp:
        case Sfx::DragonInhale: case Sfx::MagmaPulse: case Sfx::QueenRage: case Sfx::KingHorn: case Sfx::MimicKingCreak:
        case Sfx::BloodRitual: case Sfx::SlimeKingCall: case Sfx::BoneLordCall: case Sfx::MatriarchCall: case Sfx::LichCall:
        case Sfx::WarHorn: case Sfx::PitGrowl: case Sfx::TotemDrum: case Sfx::InvasionHorn: case Sfx::RoomFall:
        case Sfx::ThroneAlarm: case Sfx::PactSeal: case Sfx::HeroFall: case Sfx::BossDie:
            return 3;
        case Sfx::Click: case Sfx::FireCrackle: case Sfx::AltarHum: case Sfx::ArrowWhistle: case Sfx::Coin: case Sfx::Pickup:
            return 0;
        case Sfx::Hit: case Sfx::Swing: case Sfx::Whiff: case Sfx::Dodge: case Sfx::CritLayer:
        case Sfx::WetHurt: case Sfx::BatHurt: case Sfx::BoneHurt: case Sfx::FleshHurt: case Sfx::SpectralHurt:
        case Sfx::OgreHurt: case Sfx::StoneHurt:
            return 1;
        default:
            return 2;
    }
}

enum Wave { Sine, Square, Saw, Noise, Triangle };

struct Note {
    float f0, f1, dur, vol;
    Wave wave;
};

using Layer = std::vector<Note>;

// Renders layers of notes (each layer plays its notes one after another) and mixes them.
std::vector<sf::Int16> synth(const std::vector<Layer>& layers) {
    constexpr unsigned SR = 44100;
    std::vector<float> mix;
    std::mt19937 nrng(1234);
    std::uniform_real_distribution<float> nd(-1.f, 1.f);

    for (const Layer& layer : layers) {
        std::size_t idx = 0;
        for (const Note& n : layer) {
            const int len = static_cast<int>(n.dur * SR);
            double phase = 0.0, holdPhase = 1.0;
            float hold = 0.f;
            for (int i = 0; i < len; ++i, ++idx) {
                const float t = static_cast<float>(i) / SR;
                const float p = static_cast<float>(i) / len;
                const float f = n.f0 + (n.f1 - n.f0) * p;
                phase += f / SR;
                const float ph = static_cast<float>(phase - std::floor(phase));
                float s = 0.f;
                switch (n.wave) {
                    case Sine:     s = std::sin(2.f * PI * ph); break;
                    case Square:   s = ph < 0.5f ? 1.f : -1.f; break;
                    case Saw:      s = 2.f * ph - 1.f; break;
                    case Triangle: s = 4.f * std::fabs(ph - 0.5f) - 1.f; break;
                    case Noise:
                        holdPhase += f / SR;
                        if (holdPhase >= 1.0) { holdPhase -= std::floor(holdPhase); hold = nd(nrng); }
                        s = hold;
                        break;
                }
                const float env = std::min(1.f, t / 0.004f) * (1.f - p) * (1.f - p);
                if (idx >= mix.size()) mix.resize(idx + 1, 0.f);
                mix[idx] += s * env * n.vol;
            }
        }
    }
    std::vector<sf::Int16> out(mix.size());
    for (std::size_t i = 0; i < mix.size(); ++i)
        out[i] = static_cast<sf::Int16>(std::clamp(mix[i] * 0.45f, -1.f, 1.f) * 32767.f);
    return out;
}


// ---------- Music ----------
// A tiny step sequencer: every track is 8 bars of 16 steps with a chord progression,
// bass, arpeggio, pad, an optional melody and drums. Notes that ring past the end of
// the loop wrap around to the start, so every track loops seamlessly.
enum class Track { None, Menu, Explore, Battle, Boss, Calm, ExploreAltar, Queen, QueenRage, KingPrep, KingInvasion, KingThrone, Count };

// Tracks in the same group share tempo and length: switching between them keeps the spot.
inline int trackGroup(Track t) {
    switch (t) {
        case Track::Explore: case Track::ExploreAltar: return 1;
        case Track::Queen: case Track::QueenRage: return 2;
        case Track::KingPrep: case Track::KingInvasion: case Track::KingThrone: return 3;
        default: return 0;
    }
}

struct TrackSpec {
    float bpm;
    float root;                 // frequency of the key's root (bass octave)
    int chords[8];              // chord root per bar, in semitones above the root
    bool minor[8];              // minor or major triad per bar
    int bassPattern;            // 0 = whole notes, 1 = eighths, 2 = gallop
    int arp;                    // 0 = none, 1 = slow, 2 = 16ths
    int drums;                  // 0 = none, 1 = light, 2 = driving, 3 = heavy
    float melody;               // melody volume (0 = none)
    float pad;                  // pad volume
    unsigned seed;
};

float semi(float f, int s) { return f * std::pow(2.f, s / 12.f); }

std::vector<sf::Int16> synthTrack(const TrackSpec& sp) {
    constexpr int SR = 22050;
    const float stepDur = 60.f / sp.bpm / 4.f;               // 16th note
    const int stepLen = static_cast<int>(stepDur * SR);
    const int total = stepLen * 16 * 8;
    std::vector<float> mix(total, 0.f);
    std::mt19937 r(sp.seed);
    std::uniform_real_distribution<float> nd(-1.f, 1.f);

    // adds one note; wave 0 sine, 1 square, 2 saw, 3 triangle, 4 noise
    auto note = [&](int start, float dur, float f0, float f1, float vol, int wave, float attack, float decay) {
        const int len = static_cast<int>(dur * SR);
        double ph = 0.0;
        float hold = 0.f, holdPh = 1.f;
        for (int i = 0; i < len; ++i) {
            const float t = static_cast<float>(i) / SR;
            const float p = static_cast<float>(i) / len;
            const float f = f0 + (f1 - f0) * p;
            ph += f / SR;
            const float x = static_cast<float>(ph - std::floor(ph));
            float s = 0.f;
            switch (wave) {
                case 0: s = std::sin(2.f * PI * x); break;
                case 1: s = x < 0.5f ? 0.6f : -0.6f; break;
                case 2: s = (2.f * x - 1.f) * 0.6f; break;
                case 3: s = 4.f * std::fabs(x - 0.5f) - 1.f; break;
                default:
                    holdPh += f / SR;
                    if (holdPh >= 1.f) { holdPh -= std::floor(holdPh); hold = nd(r); }
                    s = hold;
            }
            const float env = std::min(1.f, t / attack) * std::exp(-t / decay) * std::min(1.f, (1.f - p) * 20.f);
            mix[(start + i) % total] += s * env * vol;
        }
    };

    // a fixed motif, varied per bar, gives the melody some shape
    const int scaleMinor[7] = {0, 2, 3, 5, 7, 8, 10}, scaleMajor[7] = {0, 2, 4, 5, 7, 9, 11};
    int motif[16];
    for (int& m : motif) m = std::uniform_int_distribution<int>(-1, 6)(r);

    for (int bar = 0; bar < 8; ++bar) {
        const float chordRoot = semi(sp.root, sp.chords[bar]);
        const int third = sp.minor[bar] ? 3 : 4;
        const float tones[3] = {chordRoot, semi(chordRoot, third), semi(chordRoot, 7)};
        const int barStart = bar * 16 * stepLen;
        // pad: the chord held for the whole bar, two octaves up
        if (sp.pad > 0.f)
            for (float tn : tones) {
                note(barStart, stepDur * 16.f, tn * 2.f, tn * 2.f, sp.pad, 3, 0.25f, 3.f);
                note(barStart, stepDur * 16.f, tn * 2.01f, tn * 2.01f, sp.pad * 0.5f, 0, 0.3f, 3.f);
            }
        for (int step = 0; step < 16; ++step) {
            const int at = barStart + step * stepLen;
            // bass
            if ((sp.bassPattern == 0 && step == 0) || (sp.bassPattern == 1 && step % 2 == 0) ||
                (sp.bassPattern == 2 && (step % 4 == 0 || step % 4 == 3)))
                note(at, stepDur * (sp.bassPattern == 0 ? 14.f : 1.8f), chordRoot, chordRoot,
                     sp.bassPattern == 0 ? 0.32f : 0.26f, sp.bassPattern == 0 ? 3 : 1, 0.005f, sp.bassPattern == 0 ? 1.5f : 0.18f);
            // arpeggio
            if ((sp.arp == 1 && step % 4 == 0) || sp.arp == 2) {
                const float f = tones[(step / (sp.arp == 1 ? 4 : 1)) % 3] * (step % 8 < 4 ? 4.f : 2.f);
                note(at, stepDur * 2.f, f, f, sp.arp == 2 ? 0.05f : 0.08f, sp.arp == 2 ? 1 : 3, 0.004f, 0.12f);
            }
            // melody on eighths, following the motif in the current scale
            if (sp.melody > 0.f && step % 2 == 0 && motif[(step / 2 + bar) % 16] >= 0 && (bar % 4 != 3 || step < 8)) {
                const int deg = ((std::max(0, motif[(step / 2 + bar * 3) % 16]) + sp.chords[bar] / 2) % 7 + 7) % 7;
                const int semis = (sp.minor[0] ? scaleMinor : scaleMajor)[deg];
                const float f = semi(sp.root * 4.f, semis);
                note(at, stepDur * 2.5f, f, f, sp.melody, 3, 0.01f, 0.35f);
                note(at, stepDur * 2.5f, f * 2.f, f * 2.f, sp.melody * 0.25f, 0, 0.01f, 0.3f);
            }
            // drums
            if (sp.drums > 0) {
                const bool kick = step % 8 == 0 || (sp.drums >= 2 && step % 8 == 6) || (sp.drums == 3 && step % 4 == 0);
                const bool snare = sp.drums >= 2 && step % 8 == 4;
                const bool hat = sp.drums >= 2 ? step % 2 == 0 : step % 4 == 2;
                if (kick)  note(at, 0.22f, 120.f, 40.f, 0.55f, 0, 0.002f, 0.12f);
                if (snare) note(at, 0.18f, 3000.f, 1500.f, 0.22f, 4, 0.002f, 0.07f);
                if (hat)   note(at, 0.05f, 9000.f, 9000.f, sp.drums == 1 ? 0.04f : 0.06f, 4, 0.001f, 0.02f);
            }
        }
    }
    float peak = 0.01f;
    for (float v : mix) peak = std::max(peak, std::fabs(v));
    const float g = 0.85f / peak;
    std::vector<sf::Int16> out(total);
    for (int i = 0; i < total; ++i) out[i] = static_cast<sf::Int16>(std::clamp(mix[i] * g, -1.f, 1.f) * 32767.f);
    return out;
}

#include "music_synth.hpp"

struct Audio {
    std::array<sf::SoundBuffer, static_cast<std::size_t>(Sfx::Count)> buffers;
    std::array<sf::Sound, 16> voices;
    std::array<Sfx, 16> voiceSfx{};
    std::array<float, 16> voiceStart{};
    std::array<float, static_cast<std::size_t>(Sfx::Count)> lastStart{};
    std::size_t nextVoice = 0;
    std::mt19937 arng{20261208u};       // the audio's own random numbers: never the game's
    float now = 0.f;                          // seconds, counted by update() (game frames, not the wall clock)
    std::array<float, 16> voiceEnd{};         // when each voice's sound ends, on the same count
    // Tests can point this at a list to see which sounds fire and when (time, sound, legacy draw).
    std::vector<std::tuple<float, Sfx, bool>>* log = nullptr;
    std::array<sf::SoundBuffer, static_cast<std::size_t>(Track::Count)> trackBufs;
    std::array<float, static_cast<std::size_t>(Track::Count)> trackGain{};
    sf::Sound music[2];             // two players so tracks can cross-fade
    float musicFade[2] = {0.f, 0.f};
    float fadeRate = 1.2f;          // cross-fade speed (volume per second)
    std::array<float, 4> groupSpot{};   // where each track group was left, to resume there
    // Music made on a background thread: Menu is made at once, the rest arrives a moment later.
    std::thread musicThread;
    std::atomic<bool> musicDone{false};
    std::vector<std::tuple<Track, std::vector<sf::Int16>, float>> musicData;
    Track musicTrack[2] = {Track::None, Track::None};
    int cur = 0;
    float musicVolume = 0.6f;       // 0..1, from the options
    float sfxVolume = 0.8f;

    // The newer sounds are made on a background thread at startup (about 0.1 s of work), so the
    // game opens no later than before; the menu does not use them. The finished samples are
    // handed to SFML on the main thread, in update().
    std::thread bankThread;
    std::atomic<bool> bankDone{false};
    std::vector<std::pair<Sfx, std::vector<sf::Int16>>> bankData;
    void loadSynth(Sfx s, const SfxSynth& syn, float peak) { bankData.emplace_back(s, syn.finish(peak)); }
    void initBank();   // sfx_bank.hpp; touches only bankData
    void finishBank() {
        if (!bankThread.joinable()) return;
        bankThread.join();
        for (auto& [id, data] : bankData)
            buffers[static_cast<std::size_t>(id)].loadFromSamples(data.data(), data.size(), 1, SfxSynth::SR);
        bankData.clear();
        bankData.shrink_to_fit();
    }
    Audio() = default;
    Audio(const Audio&) = delete;
    Audio& operator=(const Audio&) = delete;

    void load(Sfx s, const std::vector<Layer>& layers) {
        const std::vector<sf::Int16> data = synth(layers);
        buffers[static_cast<std::size_t>(s)].loadFromSamples(data.data(), data.size(), 1, 44100);
    }

    // Music sets: only the playing mode's songs stay in memory. 1 = Heroes Mode (and the menu's
    // first minutes), 2 = Demon King mode. The menu theme is always loaded.
    int musicSet = 0, musicBuilding = 0, musicWanted = 0;
    static bool inMusicSet(Track t, int set) {
        switch (t) {
            case Track::Menu: case Track::None: case Track::Count: return true;
            case Track::KingPrep: case Track::KingInvasion: case Track::KingThrone: return set == 2;
            default: return set == 1;
        }
    }
    void useMusicSet(int set) {
        musicWanted = set;
        if (musicThread.joinable() || set == musicSet) return;   // busy: started again when it is done
        musicBuilding = set;
        musicDone = false;
        musicThread = std::thread([this, set] { composeMusic(set); musicDone = true; });
    }
    void finishMusic() {
        if (!musicThread.joinable()) return;
        musicThread.join();
        for (auto& [t, data, gain] : musicData) {
            trackBufs[static_cast<std::size_t>(t)].loadFromSamples(data.data(), data.size(), 1, 22050);
            trackGain[static_cast<std::size_t>(t)] = gain;
        }
        musicData.clear();
        musicData.shrink_to_fit();
        musicSet = musicBuilding;
        for (int i = 1; i < static_cast<int>(Track::Count); ++i) {   // free the other mode's songs
            const Track t = static_cast<Track>(i);
            const bool playing = (t == musicTrack[0] && music[0].getStatus() == sf::Sound::Playing) ||
                                 (t == musicTrack[1] && music[1].getStatus() == sf::Sound::Playing);
            if (!inMusicSet(t, musicSet) && !playing && trackBufs[static_cast<std::size_t>(i)].getSampleCount() > 0)
                trackBufs[static_cast<std::size_t>(i)] = sf::SoundBuffer();
        }
        const Track wanted = musicTrack[cur];   // asked for before it was ready: start it now
        if (wanted != Track::None && music[cur].getStatus() != sf::Sound::Playing &&
            trackBufs[static_cast<std::size_t>(wanted)].getSampleCount() > 0) {
            const float pitch = music[cur].getPitch();
            musicTrack[cur] = Track::None;
            playTrack(wanted, pitch);
        }
        if (musicWanted != musicSet) useMusicSet(musicWanted);
    }
    void composeMusic(int set) {   // background thread: touches only musicData
        if (set == 2) {
            musicData.emplace_back(Track::KingPrep, music::king(0), 0.38f);
            musicData.emplace_back(Track::KingInvasion, music::king(1), 0.68f);
            musicData.emplace_back(Track::KingThrone, music::king(2), 0.8f);
            return;
        }
        const float C = 65.41f, E = 41.2f;
        musicData.emplace_back(Track::Explore, music::explore(false), 0.6f);
        musicData.emplace_back(Track::Calm, music::calm(), 0.62f);
        musicData.emplace_back(Track::Battle, synthTrack({132.f, E, {0, 10, 8, 10, 0, 10, 8, 7}, {true, false, false, false, true, false, false, true},
                                                          1, 2, 2, 0.09f, 0.03f, 37}), 0.75f);
        musicData.emplace_back(Track::ExploreAltar, music::explore(true), 0.64f);
        musicData.emplace_back(Track::Boss, synthTrack({148.f, C, {0, 1, 0, 10, 0, 1, 3, 1}, {true, false, true, false, true, false, false, false},
                                                        2, 2, 3, 0.10f, 0.04f, 51}), 0.8f);
        musicData.emplace_back(Track::Queen, music::queen(false), 0.7f);
        musicData.emplace_back(Track::QueenRage, music::queen(true), 0.9f);
    }
    ~Audio() {
        if (bankThread.joinable()) bankThread.join();
        if (musicThread.joinable()) musicThread.join();
    }

    void loadTrack(Track t, const TrackSpec& spec, float gain) {
        const std::vector<sf::Int16> d = synthTrack(spec);
        trackBufs[static_cast<std::size_t>(t)].loadFromSamples(d.data(), d.size(), 1, 22050);
        trackGain[static_cast<std::size_t>(t)] = gain;
    }

    void init() {
        load(Sfx::Click,     {{{1300, 900, 0.04f, 0.3f, Square}}});
        load(Sfx::Error,     {{{220, 180, 0.08f, 0.3f, Square}, {180, 150, 0.1f, 0.3f, Square}}});
        load(Sfx::Swing,     {{{3500, 700, 0.13f, 0.5f, Noise}}});
        load(Sfx::Hit,       {{{2200, 300, 0.12f, 0.7f, Noise}}, {{190, 55, 0.16f, 0.9f, Sine}}});
        load(Sfx::Crit,      {{{4500, 400, 0.22f, 0.7f, Noise}}, {{420, 90, 0.2f, 0.3f, Square}},
                              {{130, 40, 0.3f, 1.f, Sine}}});
        load(Sfx::Hurt,      {{{320, 110, 0.18f, 0.35f, Square}}, {{900, 200, 0.15f, 0.45f, Noise}}});
        load(Sfx::Dodge,     {{{500, 4200, 0.16f, 0.35f, Noise}}});
        load(Sfx::Heal,      {{{523, 523, 0.08f, 0.5f, Triangle}, {659, 659, 0.08f, 0.5f, Triangle},
                               {784, 784, 0.08f, 0.5f, Triangle}, {1046, 1046, 0.25f, 0.5f, Triangle}}});
        load(Sfx::LevelUp,   {{{523, 523, 0.07f, 0.25f, Square}, {659, 659, 0.07f, 0.25f, Square},
                               {784, 784, 0.07f, 0.25f, Square}, {1046, 1046, 0.07f, 0.25f, Square},
                               {1318, 1318, 0.07f, 0.25f, Square}, {1568, 1568, 0.4f, 0.25f, Square}},
                              {{262, 262, 0.35f, 0.4f, Triangle}, {392, 392, 0.5f, 0.4f, Triangle}}});
        load(Sfx::EnemyDie,  {{{420, 55, 0.4f, 0.3f, Square}}, {{1500, 100, 0.4f, 0.45f, Noise}}});
        load(Sfx::Door,      {{{95, 60, 0.6f, 0.45f, Saw}}, {{300, 90, 0.6f, 0.25f, Noise}},
                              {{0, 0, 0.45f, 0.f, Sine}, {392, 392, 0.12f, 0.3f, Triangle}, {523, 523, 0.3f, 0.3f, Triangle}}});
        load(Sfx::Bubble,    {{{700, 300, 0.1f, 0.4f, Sine}, {650, 250, 0.1f, 0.4f, Sine}, {800, 350, 0.12f, 0.35f, Sine}}});
        load(Sfx::Fire,      {{{1200, 3200, 0.4f, 0.5f, Noise}}, {{160, 70, 0.4f, 0.35f, Saw}}});
        load(Sfx::Charge,    {{{80, 320, 0.65f, 0.35f, Saw}}, {{200, 900, 0.65f, 0.15f, Noise}}});
        load(Sfx::Smash,     {{{95, 28, 0.45f, 1.f, Sine}}, {{900, 90, 0.35f, 0.85f, Noise}}});
        load(Sfx::Shield,    {{{820, 800, 0.28f, 0.35f, Triangle}}, {{1230, 1200, 0.28f, 0.2f, Sine}}});
        load(Sfx::Roar,      {{{115, 65, 0.8f, 0.45f, Saw}}, {{420, 140, 0.8f, 0.35f, Noise}},
                              {{58, 45, 0.8f, 0.5f, Square}}});
        load(Sfx::Flee,      {{{600, 1200, 0.12f, 0.25f, Square}, {800, 1700, 0.12f, 0.2f, Square}}});
        load(Sfx::Pickup,    {{{988, 988, 0.06f, 0.3f, Square}, {1319, 1319, 0.18f, 0.3f, Square}}});
        load(Sfx::Encounter, {{{220, 440, 0.1f, 0.3f, Square}, {330, 660, 0.1f, 0.3f, Square},
                               {440, 880, 0.18f, 0.3f, Square}}, {{2000, 200, 0.3f, 0.3f, Noise}}});
        load(Sfx::Victory,   {{{523, 523, 0.15f, 0.4f, Triangle}, {659, 659, 0.15f, 0.4f, Triangle},
                               {784, 784, 0.15f, 0.4f, Triangle}, {1046, 1046, 0.7f, 0.45f, Triangle}},
                              {{262, 262, 0.45f, 0.3f, Square}, {392, 392, 0.75f, 0.25f, Square}}});
        load(Sfx::GameOver,  {{{392, 392, 0.3f, 0.4f, Triangle}, {370, 370, 0.3f, 0.4f, Triangle},
                               {349, 349, 0.3f, 0.4f, Triangle}, {330, 320, 0.9f, 0.45f, Triangle}},
                              {{98, 98, 1.2f, 0.4f, Saw}, {82, 80, 0.8f, 0.4f, Saw}}});
        load(Sfx::Frost,     {{{3000, 5200, 0.3f, 0.35f, Noise}}, {{1568, 1568, 0.05f, 0.25f, Triangle},
                              {2093, 2093, 0.05f, 0.25f, Triangle}, {2637, 2637, 0.2f, 0.25f, Triangle}}});
        load(Sfx::Zap,       {{{1800, 300, 0.18f, 0.3f, Square}}, {{900, 2400, 0.12f, 0.25f, Saw}}});
        load(Sfx::Flap,      {{{600, 200, 0.07f, 0.4f, Noise}, {0, 0, 0.05f, 0.f, Sine}, {600, 200, 0.07f, 0.4f, Noise}}});
        load(Sfx::Screech,   {{{1400, 2600, 0.25f, 0.25f, Saw}}, {{1500, 2800, 0.25f, 0.2f, Square}}});
        load(Sfx::Coin,      {{{1976, 1976, 0.05f, 0.3f, Square}, {2637, 2637, 0.2f, 0.3f, Square}}});
        load(Sfx::Holy,      {{{523, 523, 0.5f, 0.3f, Sine}}, {{659, 659, 0.5f, 0.25f, Sine}},
                              {{784, 790, 0.5f, 0.25f, Sine}}, {{3000, 6000, 0.4f, 0.12f, Noise}}});
        load(Sfx::Smoke,     {{{1800, 400, 0.5f, 0.45f, Noise}}, {{90, 50, 0.2f, 0.6f, Sine}}});
        load(Sfx::Chomp,     {{{300, 80, 0.12f, 0.6f, Square}, {250, 60, 0.15f, 0.6f, Square}}, {{1500, 300, 0.25f, 0.4f, Noise}}});
        load(Sfx::Unlock,    {{{784, 784, 0.08f, 0.3f, Triangle}, {988, 988, 0.08f, 0.3f, Triangle},
                               {1175, 1175, 0.08f, 0.3f, Triangle}, {1568, 1568, 0.35f, 0.3f, Triangle}},
                              {{1568, 1568, 0.24f, 0.f, Sine}, {2093, 2093, 0.3f, 0.15f, Sine}}});
        load(Sfx::Whoosh,    {{{300, 2500, 0.2f, 0.35f, Noise}}});
        if (!bankThread.joinable() && !bankDone) bankThread = std::thread([this] { initBank(); bankDone = true; });

        const float A = 55.f;
        loadTrack(Track::Menu,    {78.f, A, {0, 8, 3, 10, 0, 8, 5, 7}, {true, false, false, false, true, false, true, true},
                                   0, 1, 0, 0.10f, 0.05f, 11}, 0.8f);
        useMusicSet(1);
        for (sf::Sound& m : music) m.setLoop(true);
    }

    // The sounds the game always had. Each call takes exactly one number from the game's random
    // numbers (for the pitch), as it always did, so seeded Demon King battles play out the same.
    // Which sound is chosen at a call site may change; the draw stays.
    void play(Sfx s, float volume = 85.f, float pitchVar = 0.06f) {
        if (sfxVolume <= 0.f) return;
        const float pitch = 1.f + randFloat(-pitchVar, pitchVar);
        start(s, volume, pitch, true);
    }

    // Newer sounds and extra layers: they use the audio's own random numbers, so adding them never
    // changes a battle.
    void cue(Sfx s, float volume = 80.f, float pitchVar = 0.05f) {
        if (sfxVolume <= 0.f || s == Sfx::Count) return;
        const float pitch = 1.f + std::uniform_real_distribution<float>(-pitchVar, pitchVar)(arng);
        start(s, volume * (1.f + std::uniform_real_distribution<float>(-0.08f, 0.f)(arng)), pitch, false);
    }

    // Starts a sound on a free voice. The same sound started again within 45 ms, or a fourth copy at
    // once, is dropped (many foes acting together); with every voice busy, the least important
    // voice is taken, and a sound less important than everything playing is dropped.
    void start(Sfx s, float volume, float pitch, bool legacy) {
        const std::size_t si = static_cast<std::size_t>(s);
        const int prio = sfxPriority(s);
        int copies = 0;
        for (std::size_t i = 0; i < voices.size(); ++i)
            if (voiceSfx[i] == s && voiceEnd[i] > now) ++copies;
        if (prio < 3 && ((lastStart[si] > 0.f && now - lastStart[si] < 0.045f) || copies >= 3)) return;
        std::size_t pick = voices.size();
        for (std::size_t i = 0; i < voices.size() && pick == voices.size(); ++i)
            if (voiceEnd[i] <= now) pick = i;
        if (pick == voices.size()) {
            int lowest = prio + 1;
            for (std::size_t i = 0; i < voices.size(); ++i) {
                const int p = sfxPriority(voiceSfx[i]);
                if (p < lowest || (p == lowest && pick < voices.size() && voiceStart[i] < voiceStart[pick])) { lowest = p; pick = i; }
            }
            if (pick == voices.size() || lowest > prio) return;
        }
        lastStart[si] = now;
        voiceSfx[pick] = s;
        voiceStart[pick] = now;
        voiceEnd[pick] = now + buffers[si].getDuration().asSeconds() / std::max(0.5f, pitch);
        sf::Sound& voice = voices[pick];
        voice.setBuffer(buffers[si]);
        voice.setVolume(std::min(100.f, volume * sfxVolume));
        voice.setPitch(pitch);
        voice.play();
        if (log) log->emplace_back(now, s, legacy);
    }

    // Switches to another music track, cross-fading (about a second by default). A track of the
    // same group starts at the spot the old one had reached, so the change is heard as a layer
    // coming in or out, not as a new song; going back to a group resumes where it was left.
    void playTrack(Track t, float pitch = 1.f, float fadeSeconds = 0.85f) {
        if (musicTrack[cur] == t) { music[cur].setPitch(pitch); return; }
        const Track old = musicTrack[cur];
        const std::size_t ti = static_cast<std::size_t>(t);
        float spot = 0.f;
        if (old != Track::None && trackGroup(old) != 0 && music[cur].getStatus() == sf::Sound::Playing) {
            spot = music[cur].getPlayingOffset().asSeconds();
            groupSpot[static_cast<std::size_t>(trackGroup(old))] = spot;
        }
        if (trackGroup(t) == 0) spot = 0.f;
        else if (trackGroup(t) != trackGroup(old)) spot = groupSpot[static_cast<std::size_t>(trackGroup(t))];
        fadeRate = 1.f / std::max(0.1f, fadeSeconds);
        cur = 1 - cur;
        music[cur].stop();
        musicTrack[cur] = t;
        musicFade[cur] = 0.f;
        music[cur].setPitch(pitch);
        if (t != Track::None && trackBufs[ti].getSampleCount() > 0) {
            music[cur].setBuffer(trackBufs[ti]);
            music[cur].setVolume(0.f);
            const float len = trackBufs[ti].getDuration().asSeconds();
            music[cur].play();   // the spot is set once playing: some OpenAL versions drop it on a stopped source
            music[cur].setPlayingOffset(sf::seconds(len > 0.f ? std::fmod(spot, len) : 0.f));
        }
    }

    void update(float dt) {
        now += dt;
        if (bankDone && bankThread.joinable()) finishBank();
        if (musicDone && musicThread.joinable()) finishMusic();
        for (int i = 0; i < 2; ++i) {
            const float target = i == cur ? 1.f : 0.f;
            musicFade[i] += std::clamp(target - musicFade[i], -dt * fadeRate, dt * fadeRate);
            if (musicTrack[i] == Track::None) continue;
            const float v = 100.f * musicVolume * musicFade[i] * trackGain[static_cast<std::size_t>(musicTrack[i])];
            music[i].setVolume(v);
            if (i != cur && musicFade[i] <= 0.f && music[i].getStatus() == sf::Sound::Playing) {
                music[i].stop();
                const std::size_t ti = static_cast<std::size_t>(musicTrack[i]);
                if (!inMusicSet(musicTrack[i], musicSet) && musicTrack[i] != musicTrack[cur]) trackBufs[ti] = sf::SoundBuffer();   // the other mode's song, faded out
            }
        }
    }

    void stopAllSfx() { for (sf::Sound& v : voices) v.stop(); }
};

#include "sfx_bank.hpp"
