// Animation poses are sampled independently of the display refresh rate.
#pragma once
#include "data.hpp"

enum class Pose { Idle, Swing, Heavy, Shoot, Cast, Block, Stab, Hurt };
enum class Intent { Attack, Heavy, Heal, Shield, Poison, Fire, Curse, Drain, Phase, Flurry, Sunder, Pact, Fly };

constexpr int MOTION_FRAMES = 12;

struct MotionFrame {
    float x = 0.f, y = 0.f, angle = 0.f, stretch = 0.f, gesture = 0.f;
};

using MotionCycle = std::array<MotionFrame, MOTION_FRAMES>;

struct MotionStyle {
    float impact, reach, lift, turn, stretch;
    int strikes = 1;
};

float motionEase(float x) { x = clamp01(x); return x * x * (3.f - 2.f * x); }

MotionCycle makeMotion(MotionStyle style) {
    MotionCycle frames{};
    const int contact = std::clamp(static_cast<int>(std::round(style.impact * (MOTION_FRAMES - 1))), 1, MOTION_FRAMES - 2);
    for (int i = 0; i < MOTION_FRAMES; ++i) {
        const float p = static_cast<float>(i) / (MOTION_FRAMES - 1);
        const float envelope = i <= contact ? motionEase(static_cast<float>(i) / contact)
                                            : motionEase(static_cast<float>(MOTION_FRAMES - 1 - i) / (MOTION_FRAMES - 1 - contact));
        const float windup = i < contact ? std::sin(p / (static_cast<float>(contact) / (MOTION_FRAMES - 1)) * PI) : 0.f;
        const float beat = style.strikes == 1 ? envelope :
            envelope * (0.55f + 0.45f * std::cos((p - style.impact) * style.strikes * 2.f * PI));
        frames[i] = {style.reach * (beat - 0.22f * windup),
                     -style.lift * envelope + 0.5f * windup,
                     style.turn * (beat - 0.68f * windup),
                     style.stretch * (beat - 0.35f * windup), envelope};
    }
    return frames;
}

MotionFrame sampleMotion(const MotionCycle& cycle, float progress) {
    const float frame = clamp01(progress) * (MOTION_FRAMES - 1);
    const int f = std::min(static_cast<int>(frame), MOTION_FRAMES - 2);
    const float t = frame - f;
    const auto& a = cycle[f];
    const auto& b = cycle[f + 1];
    auto mix = [t](float x, float y) { return x + (y - x) * t; };
    return {mix(a.x, b.x), mix(a.y, b.y), mix(a.angle, b.angle), mix(a.stretch, b.stretch), mix(a.gesture, b.gesture)};
}

const MotionCycle& heroSkillMotion(ClassType cls, int skill) {
    // The first value places the visible contact, shot release, or support gesture.
    static const MotionStyle styles[CLASS_COUNT][2] = {
        {{.40f, 5.f, 1.f, 15.f, .08f}, {.42f, 0.f, 3.f, -3.f, -.05f}}, // Swordsman
        {{.30f, 1.f, 2.f, -4.f, -.05f, 3}, {.27f, 2.f, 1.f, -7.f, .04f}}, // Archer
        {{.40f, 7.f, 3.f, 19.f, .13f}, {.40f, -2.f, 2.f, -8.f, -.12f}}, // Berserker
        {{.27f, 3.f, 3.f, 5.f, -.07f}, {.27f, 4.f, 5.f, -5.f, -.11f}}, // Mage
        {{.50f, 10.f, 0.f, 5.f, .14f}, {.37f, -5.f, -4.f, -9.f, .09f}}, // Rogue
        {{.55f, 4.f, 5.f, 13.f, .05f}, {.42f, 0.f, 4.f, -5.f, -.08f}}, // Paladin
        {{.48f, 8.f, 1.f, 13.f, .13f}, {.45f, -1.f, 1.f, -3.f, -.07f}}, // Samurai
        {{.50f, 10.f, 1.f, 6.f, .12f}, {.50f, 6.f, 2.f, 18.f, .08f}}, // Lancer
        {{.50f, 7.f, 2.f, 16.f, .05f}, {.42f, -2.f, 5.f, -5.f, -.07f}}, // Spellblade
        {{.50f, 10.f, 1.f, 9.f, .10f}, {.40f, -4.f, -2.f, -11.f, .03f}}, // Martial Artist
        {{.46f, 2.f, 4.f, -8.f, -.09f}, {.42f, -2.f, 1.f, -4.f, .07f}}, // Necromancer
        {{.50f, 7.f, 4.f, 21.f, .12f}, {.42f, 1.f, -2.f, -6.f, .10f}}, // Runesmith
        {{.38f, 4.f, 3.f, 7.f, .03f}, {.36f, 1.f, 2.f, -4.f, -.02f}}, // Tamer
    };
    static const auto cycles = [] {
        std::array<std::array<MotionCycle, 2>, CLASS_COUNT> clips{};
        for (int i = 0; i < CLASS_COUNT; ++i)
            for (int j = 0; j < 2; ++j) clips[i][j] = makeMotion(styles[i][j]);
        return clips;
    }();
    return cycles[static_cast<int>(cls)][skill];
}

const MotionCycle& enemySkillMotion(EnemyKind kind, Intent intent) {
    // Values are in the sprite's local space, where forward is positive X.
    static const MotionStyle styles[] = {
        {.32f, 7.f, 1.f, 10.f, .10f},      // Attack
        {.36f, 8.f, 5.f, 19.f, .13f},      // Heavy
        {.35f, -1.f, 3.f, -6.f, -.07f},    // Heal
        {.29f, 1.f, -2.f, -5.f, .11f},     // Shield
        {.32f, 8.f, 2.f, 8.f, .15f},       // Poison
        {.60f, 4.f, 3.f, 7.f, -.07f},      // Fire
        {.32f, 0.f, 5.f, -9.f, -.09f},     // Curse
        {.39f, 5.f, 2.f, -8.f, .08f},      // Drain
        {.36f, -4.f, 5.f, -8.f, -.13f},    // Phase
        {.40f, 8.f, 2.f, 12.f, .08f, 3},   // Flurry
        {.32f, 8.f, -1.f, 19.f, .11f},     // Sunder
        {.38f, -2.f, 4.f, 9.f, -.11f},     // Pact
        {.47f, -2.f, 11.f, -9.f, -.05f},   // Fly/Ascend
    };
    static_assert(std::size(styles) == static_cast<std::size_t>(Intent::Fly) + 1);
    static const float weight[] = {0.85f, 1.1f, 0.85f, 1.15f, 0.8f, 0.85f, 1.15f, 1.35f, 1.f, 1.05f, 0.8f, 1.2f};
    static_assert(std::size(weight) == BASE_ENEMY_KINDS);
    static const auto cycles = [] {
        std::array<std::array<MotionCycle, std::size(styles)>, BASE_ENEMY_KINDS> clips{};
        for (int i = 0; i < BASE_ENEMY_KINDS; ++i) {
            const auto k = static_cast<EnemyKind>(i);
            for (std::size_t j = 0; j < std::size(styles); ++j) {
                auto style = styles[j];
                const auto action = static_cast<Intent>(j);
                if (action == Intent::Attack && ENEMIES[i].magicBasic) style = {.60f, 2.f, 4.f, -7.f, -.08f};
                if (action == Intent::Heavy && (k == EnemyKind::Dragon || k == EnemyKind::Queen))
                    style = k == EnemyKind::Dragon ? MotionStyle{.60f, 7.f, 4.f, 9.f, -.14f}
                                                   : MotionStyle{.60f, 2.f, 7.f, -8.f, -.08f};
                if (action == Intent::Heavy && k == EnemyKind::Golem) style = {.34f, 0.f, 10.f, 11.f, .18f};
                if (action == Intent::Heavy && k == EnemyKind::Mimic) style = {.34f, 7.f, 5.f, 7.f, -.22f};
                if (action == Intent::Sunder && k == EnemyKind::Slime) style = {.34f, 4.f, 0.f, 0.f, .26f};
                if (action == Intent::Drain && (k == EnemyKind::Bat || k == EnemyKind::Mimic)) style.reach = 10.f;
                style.reach *= weight[i];
                style.turn *= weight[i];
                clips[i][j] = makeMotion(style);
            }
        }
        return clips;
    }();
    return cycles[static_cast<int>(baseEnemy(kind))][static_cast<int>(intent)];
}
