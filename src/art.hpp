// art.hpp - the painted pictures (heroes, monsters, props, icons, effects,
// battle backgrounds). They are built into the program from art_data.hpp
// (made by tools/embed_art.cpp). Without them the game falls back to the
// shapes in sprites.hpp, so it always runs.
#pragma once
#include <map>
#include <string_view>
#include "data.hpp"
#include "service_motion_data.hpp"

#if defined(__has_include)
#  if __has_include("../art_data.hpp")
#    include "../art_data.hpp"
#    define DUNGEON_EMBED_ART
#  endif
#endif

// One picture. Sizes are in game units: the picture is scaled by upp (units per
// pixel), its anchor pixel lands on the local point (0, foot).
struct ArtPic {
    sf::Texture tex;
    sf::Vector2f anchor;
    float upp = 1.f, foot = 0.f;
    bool ok = false;
};

struct ServiceMotion {
    std::array<ArtPic, 24> frames;
    bool attempted = false;
    bool ready = false;
};

int serviceFrame(float seconds, const std::array<int, 24>& ends) {
    const auto ms = std::fmod(std::max(0.0, static_cast<double>(seconds)) * 1000.0, ends.back());
    return static_cast<int>(std::upper_bound(ends.begin(), ends.end(), ms) - ends.begin());
}

enum ArtIcon {
    ICON_SWORD, ICON_BOW, ICON_AXE, ICON_STAFF, ICON_DAGGERS, ICON_MACE,
    ICON_ARMOR_LIGHT, ICON_ARMOR_HEAVY, ICON_RING, ICON_POTION, ICON_ETHER, ICON_BOMB,
    ICON_SATCHEL, ICON_COINBAG, ICON_DRAGONSCALE, ICON_CROWN, ICON_HEART, ICON_CHARM, ICON_WARPAINT, ICON_TOOTH, ICON_SCROLL,
    ICON_KATANA, ICON_LANCE, ICON_SPELLSWORD, ICON_GAUNTLETS, ICON_BONE_WAND, ICON_RUNE_HAMMER, ICON_SIGIL,
    ICON_COUNT
};
enum ArtFx { FXA_ARROW, FXA_VENOM, FXA_FIREBALL, FXA_ICE, FXA_ORB, FXA_DAGGER, FXA_EXPLOSION, FXA_SMOKE, FXA_SHIELD, FXA_RING, FXA_COUNT };
enum ArtProp { ART_MERCHANT, ART_CAMPFIRE, ART_CHEST, ART_CHEST_OPEN, ART_CURSED_ALTAR, ART_BLACKSMITH, ART_ALTAR_CRYPT, ART_ALTAR_COURT, ART_PROP_COUNT };

constexpr int HERO_FRAMES = 7;
constexpr int WALK_FRAMES = 6;
constexpr int POSE_INBETWEENS = 4;
enum HeroFrame { HF_IDLE, HF_ATTACK, HF_SKILL, HF_HURT, HF_FOCUS, HF_GUARD, HF_DEFEATED };
// Painted monster battle poses (mon_<kind>_attack ...), for the 12 base monsters.
// They face left, towards the hero, and are shown as painted.
enum AwakenedFrame { AW_IDLE, AW_ATTACK, AW_SKILL, AW_SKILL2, AW_GUARD, AW_HURT, AW_DEFEATED, AW_COUNT };
enum MonsterPose { MP_NONE = -1, MP_ATTACK, MP_SPECIAL, MP_HURT, MP_DEFEATED, MP_IDLE, MP_FX, MP_COUNT };   // MP_IDLE: only the Magma form
// MP_FX: the painted effect of the monster's attack (mon_<kind>_fx), shown on the hero.
// Each enemy kind has its own pose set. The Magma form has an extra set.
constexpr int MAGMA_POSES = ENEMY_KINDS, POSED_MONSTERS = ENEMY_KINDS + 1;
int monsterPoseSlot(EnemyKind k, bool alt = false) {
    return k == EnemyKind::Dragon && alt ? MAGMA_POSES : static_cast<int>(k);
}

struct Art {
    static constexpr const char* HERO_NAMES[] = {"swordsman", "archer", "berserker", "mage", "rogue", "paladin", "samurai", "lancer", "spellblade",
                                                "martial_artist", "necromancer", "runesmith"};
    static constexpr int PAINTED_HERO_COUNT = sizeof(HERO_NAMES) / sizeof(HERO_NAMES[0]);
    // The Gran Salon skin is embedded for all 12 heroes.
    static constexpr bool skinArtReady(int cls) { return cls >= 0 && cls < PAINTED_HERO_COUNT; }

    std::array<ArtPic, AW_COUNT> awakened;
    int awakenedClass = -1;
    // Cosmetic hero skin (Gran Salon): one class at a time, loaded only while that hero is shown.
    std::array<ArtPic, HERO_FRAMES> skinPose;
    std::array<ArtPic, WALK_FRAMES> skinWalk;
    int skinClass = -1;
    bool skinOn(ClassType c) const { return on() && skinClass == static_cast<int>(c) && skinPose[HF_IDLE].ok; }
    ArtPic hero[PAINTED_HERO_COUNT][HERO_FRAMES];
    ArtPic walk[PAINTED_HERO_COUNT][WALK_FRAMES];
    ArtPic step[PAINTED_HERO_COUNT][WALK_FRAMES];
    ArtPic transition[PAINTED_HERO_COUNT][HERO_FRAMES - 1][POSE_INBETWEENS];
    static constexpr const char* MON_NAMES[ENEMY_KINDS] = {"slime", "bat", "skeleton", "lizard", "shaman", "wraith",
                                                 "ogre", "golem", "dragon", "demon", "queen", "mimic",
                                                 "slime_king", "bone_lord", "swamp_matriarch", "lich",
                                                 "ogre_chief", "forge_titan", "pit_lord",
                                                 "vampire_lord", "goblin_elder", "mimic_king", "demon_king"};
    ArtPic enemyAwakened[POSED_MONSTERS][MP_COUNT];
    unsigned awakeEnemyIdle = 0, awakeEnemyCombat = 0;
#ifdef DUNGEON_EMBED_ART
    const ArtBlob* awakeEnemyIndex[POSED_MONSTERS][MP_COUNT]{};
#endif
    ArtPic monster[ENEMY_KINDS];   // mini-bosses without their own picture use their base monster's
    ArtPic monPose[POSED_MONSTERS][MP_COUNT];   // only the kinds in the current battle are loaded
    unsigned posesLoaded = 0;                   // bit per monster kind
    unsigned posesSkinned = 0;                  // which of those were loaded as skin pictures
    // Monster and boss skins (cosmetic): kinds with painted skin art, and the ones switched on now.
    static constexpr const char* SKIN_MON[] = {"slime", "bat", "skeleton", "lizard", "golem", "dragon", "demon", "queen", "mimic",
                                               "slime_king", "bone_lord", "swamp_matriarch", "lich", "ogre_chief", "goblin_elder", "mimic_king"};
    static constexpr unsigned skinArtMask() {
        unsigned mask = 0;
        for (const char* name : SKIN_MON)
            for (int i = 0; i < ENEMY_KINDS; ++i) {
                const std::string_view a = name, b = MON_NAMES[i];
                if (a == b) mask |= 1u << i;
            }
        return mask;
    }
    static constexpr bool monsterSkinArt(EnemyKind k) { return (skinArtMask() >> static_cast<int>(k) & 1u) != 0; }
    unsigned monSkinMask = 0;                   // bit per kind; set by setMonsterSkins()
    ArtPic monSkinIdle[ENEMY_KINDS];            // the skin's idle picture, only for the switched-on kinds
    ArtPic prop[ART_PROP_COUNT];
    static constexpr int SMITH_FRAMES = 22;   // Blacksmith hammer animation (smith_0..21)
    ArtPic smith[SMITH_FRAMES];
    ServiceMotion fireMotion, smithMotion;
    ArtPic icon[ICON_COUNT];
    ArtPic node[NODE_TYPES];
    ArtPic fx[FXA_COUNT];
    ArtPic bg[THEME_COUNT];
    ArtPic badgeEscalation;   // Infinite Escalation badge (small)
    ArtPic portrait;          // one hero portrait at a time (256x256), loaded when a menu shows it
    int portraitKey = -1;
    sf::Shader flashShader;
    bool shaderOk = false;
    bool loaded = false;
    int previewWalk = -1;
#ifdef DUNGEON_EMBED_ART
    static constexpr int MOTION_PICS = HERO_FRAMES - 1 + WALK_FRAMES * 2 + (HERO_FRAMES - 1) * POSE_INBETWEENS;
    struct MotionAsset {
        const ArtBlob* blob = nullptr;
        ArtPic* destination = nullptr;
    };
    std::array<std::array<MotionAsset, MOTION_PICS>, PAINTED_HERO_COUNT> motionIndex{};
#endif
    std::array<int, 3> motionClasses{{-1, -1, -1}};
    bool smithLoaded = false;
    int bgLoaded = -1;   // only the current area's background is kept in memory
    static constexpr const char* BG_NAMES[THEME_COUNT] = {"cellar", "catacombs", "swamp", "crypt", "ogrehall", "forge", "lair", "hell", "throne"};
    bool enabled = true;          // "Classic art" option turns it off

    bool on() const { return loaded && enabled; }
    const ArtPic* heroPic(ClassType c, int f) const {
        if (static_cast<int>(c) >= PAINTED_HERO_COUNT) return nullptr;
        if (skinOn(c)) return skinPose[f].ok ? &skinPose[f] : &skinPose[HF_IDLE];
        const ArtPic& p = hero[static_cast<int>(c)][f];
        return on() && p.ok ? &p : nullptr;
    }
    const ArtPic* awakenedPic(ClassType cls, AwakenedFrame frame) const {
        const auto& pic = awakened[frame];
        return on() && awakenedClass == static_cast<int>(cls) && pic.ok ? &pic : nullptr;
    }
    void loadAwakened(int id) {
        if (!enabled || id < 0 || id >= PAINTED_HERO_COUNT) id = -1;
        if (id == awakenedClass) return;
        for (auto& pic : awakened) if (pic.ok) pic = ArtPic{};
        awakenedClass = id;
#ifdef DUNGEON_EMBED_ART
        if (id < 0) return;
        static constexpr const char* names[AW_COUNT] = {
            "idle", "attack", "skill", "skill2", "guard", "hurt", "defeated"
        };
        const std::string prefix = std::string("hero_") + HERO_NAMES[id] + "_awake_";
        for (const auto& blob : ART_BLOBS) {
            const std::string_view name = blob.name;
            if (name.rfind(prefix, 0) != 0) continue;
            const auto suffix = name.substr(prefix.size());
            for (int f = 0; f < AW_COUNT; ++f)
                if (suffix == names[f]) {
                    loadPic(blob, &awakened[f]);
                    break;
                }
        }
#endif
    }
    void loadSkin(int id) {
        if (!enabled || id < 0 || id >= PAINTED_HERO_COUNT) id = -1;
        if (id == skinClass) return;
        for (auto& pic : skinPose) if (pic.ok) pic = ArtPic{};
        for (auto& pic : skinWalk) if (pic.ok) pic = ArtPic{};
        skinClass = id;
#ifdef DUNGEON_EMBED_ART
        if (id < 0) return;
        static constexpr const char* poses[HERO_FRAMES] = {"idle", "attack", "skill", "hurt", "focus", "guard", "defeated"};
        const std::string hero = std::string("hero_") + HERO_NAMES[id] + "_gs_";
        const std::string walkName = std::string("walk_") + HERO_NAMES[id] + "_gs_";
        for (const auto& blob : ART_BLOBS) {
            const std::string_view name = blob.name;
            if (name.rfind(hero, 0) == 0) {
                for (int f = 0; f < HERO_FRAMES; ++f)
                    if (name.substr(hero.size()) == poses[f]) { loadPic(blob, &skinPose[f]); break; }
            } else if (name.rfind(walkName, 0) == 0 && name.size() == walkName.size() + 1) {
                const int n = name.back() - '0';
                if (n >= 0 && n < WALK_FRAMES) loadPic(blob, &skinWalk[n]);
            }
        }
#endif
    }
    const ArtPic* walkPic(ClassType c, int f) const {
        if (static_cast<int>(c) >= PAINTED_HERO_COUNT) return nullptr;
        if (skinOn(c)) return skinWalk[f].ok ? &skinWalk[f] : nullptr;
        const ArtPic& p = walk[static_cast<int>(c)][f];
        return on() && p.ok ? &p : nullptr;
    }
    const ArtPic* stepPic(ClassType c, int f) const {
        if (static_cast<int>(c) >= PAINTED_HERO_COUNT || skinOn(c)) return nullptr;
        const ArtPic& p = step[static_cast<int>(c)][f];
        return on() && p.ok ? &p : nullptr;
    }
    const ArtPic* transitionPic(ClassType c, int pose, int f) const {
        if (static_cast<int>(c) >= PAINTED_HERO_COUNT || skinOn(c)) return nullptr;
        const ArtPic& p = transition[static_cast<int>(c)][pose - 1][f];
        return on() && p.ok ? &p : nullptr;
    }
    bool ownMonsterPic(EnemyKind k) const { return on() && monster[static_cast<int>(k)].ok; }
    const ArtPic* monsterPic(EnemyKind k) const {
        if (ownMonsterPic(k)) {
            const ArtPic& skin = monSkinIdle[static_cast<int>(k)];
            return skin.ok ? &skin : &monster[static_cast<int>(k)];
        }
        const ArtPic& p = monster[static_cast<int>(baseEnemy(k))];
        return on() && p.ok ? &p : nullptr;
    }
    const ArtPic* posePic(int slot, int pose) const {
        if (pose < 0 || pose >= MP_COUNT || slot < 0 || slot >= POSED_MONSTERS) return nullptr;
        const ArtPic& p = monPose[slot][pose];
        return on() && p.ok ? &p : nullptr;
    }
    const ArtPic* monsterPosePic(EnemyKind k, int pose) const { return posePic(monsterPoseSlot(k), pose); }
    // The Magma form can fall back to the Dragon's poses.
    const ArtPic* foePosePic(EnemyKind k, bool alt, int pose) const {
        if (const ArtPic* p = posePic(monsterPoseSlot(k, alt), pose)) return p;
        return k == EnemyKind::Dragon && alt && pose != MP_IDLE ? posePic(monsterPoseSlot(k), pose) : nullptr;
    }
    const ArtPic* smithPic(int i) const { return on() && smith[i].ok ? &smith[i] : nullptr; }
    const ArtPic* propPic(int i) const { return on() && prop[i].ok ? &prop[i] : nullptr; }
    const ArtPic* iconPic(int i) const { return on() && i >= 0 && i < ICON_COUNT && icon[i].ok ? &icon[i] : nullptr; }
    const ArtPic* nodePic(NodeType t) const { const ArtPic& p = node[static_cast<int>(t)]; return on() && p.ok ? &p : nullptr; }
    const ArtPic* fxPic(int i) const { return on() && fx[i].ok ? &fx[i] : nullptr; }
    // Backgrounds are big (1536x1024), so each is loaded the first time its area is
    // drawn and the previous area's one is freed.
    const ArtPic* bgPic(int theme) {
        if (!on() || theme < 0 || theme >= THEME_COUNT) return nullptr;
#ifdef DUNGEON_EMBED_ART
        if (bgLoaded != theme) {
            if (bgLoaded >= 0) bg[bgLoaded] = ArtPic{};
            bgLoaded = theme;
            const std::string want = std::string("bg_") + BG_NAMES[theme];
            for (const auto& blob : ART_BLOBS)
                if (want == blob.name) { loadPic(blob); break; }
        }
#endif
        return bg[theme].ok ? &bg[theme] : nullptr;
    }

    // Hero portrait (normal or awakened). Only one is kept in memory; it is replaced when another is asked for.
    const ArtPic* portraitPic(int cls, bool awake) {
        if (!on() || cls < 0 || cls >= PAINTED_HERO_COUNT) return nullptr;
#ifdef DUNGEON_EMBED_ART
        const int key = cls * 2 + (awake ? 1 : 0);
        if (portraitKey != key) {
            portrait = ArtPic{};
            portraitKey = key;
            const std::string want = std::string("portrait_") + HERO_NAMES[cls] + (awake ? "_awake" : "");
            for (const auto& blob : ART_BLOBS)
                if (want == blob.name) { loadPic(blob, &portrait); break; }
        }
#endif
        return portrait.ok ? &portrait : nullptr;
    }
    void freePortrait() { portrait = ArtPic{}; portraitKey = -1; }

    // Pictures with no fixed slot (the bar, the seated and resting mercenaries, the bartender), loaded the first time they are
    // asked for and dropped together by freeLazy() (when you leave the bar). At most 16 are kept.
    std::map<std::string, ArtPic> lazy;
    const ArtPic* lazyPic(const std::string& name) {
        if (!on()) return nullptr;
#ifdef DUNGEON_EMBED_ART
        auto it = lazy.find(name);
        if (it == lazy.end()) {
            if (lazy.size() >= 16) lazy.clear();
            ArtPic pic;
            for (const auto& blob : ART_BLOBS)
                if (name == blob.name) { loadPic(blob, &pic); break; }
            it = lazy.emplace(name, std::move(pic)).first;
        }
        return it->second.ok ? &it->second : nullptr;
#else
        return nullptr;
#endif
    }
    void freeLazy() { lazy.clear(); }

    ArtPic* slot(std::string_view name);

#ifdef DUNGEON_EMBED_ART
    bool loadPic(const ArtBlob& blob, ArtPic* pic) {
        if (!pic || !pic->tex.loadFromMemory(blob.data, blob.size)) return false;
        pic->anchor = {blob.ax, blob.ay};
        pic->upp = blob.upp;
        pic->foot = blob.foot;
        pic->tex.setSmooth(true);
        if (std::string_view(blob.name).rfind("bg_", 0) != 0) pic->tex.generateMipmap();
        pic->ok = true;
        return true;
    }
    bool loadPic(const ArtBlob& blob) { return loadPic(blob, slot(blob.name)); }
#endif
    static constexpr const char* MON_POSE[MP_COUNT] = {"attack", "special", "hurt", "defeated", "idle", "fx"};
    static bool monsterPoseName(std::string_view name) {
        if (name.rfind("mon_", 0) != 0) return false;
        for (const char* pose : MON_POSE) {
            const std::string_view tail = pose;
            if (name.size() > tail.size() + 1 && name.substr(name.size() - tail.size()) == tail &&
                name[name.size() - tail.size() - 1] == '_') return true;
        }
        return false;
    }
    // Loads one picture by name into pic (pictures that have no fixed slot).
    bool loadNamed(const std::string& name, ArtPic* pic) {
#ifdef DUNGEON_EMBED_ART
        for (const auto& blob : ART_BLOBS)
            if (name == blob.name) return loadPic(blob, pic);
#else
        (void)name; (void)pic;
#endif
        return false;
    }
    // Switches the monster skins on or off (bit per kind). Idle pictures are loaded here; the battle poses follow in loadMonsterPoses.
    void setMonsterSkins(unsigned mask) {
        mask = on() ? (mask & skinArtMask()) : 0u;
        for (int i = 0; i < ENEMY_KINDS; ++i) {
            const bool want = mask >> i & 1u, have = monSkinIdle[i].ok;
            if (have && !want) monSkinIdle[i] = ArtPic{};
            else if (want && !have) {
                if (!loadNamed(std::string("mon_") + MON_NAMES[i] + "_skin", &monSkinIdle[i])) mask &= ~(1u << i);
            }
        }
        monSkinMask = mask;
    }
    // Loads the battle poses of these monster kinds (bit per kind) and frees the others.
    // A kind wearing a skin loads the skin's attack/special/hurt/defeated instead of the classic ones (same slots, same memory).
    void loadMonsterPoses(unsigned kinds) {
        if (!on()) kinds = 0;
        const unsigned skinned = kinds & monSkinMask;
        unsigned keep = posesLoaded;
        for (int i = 0; i < POSED_MONSTERS; ++i)
            if ((keep >> i & 1u) && (!(kinds >> i & 1u) || ((posesSkinned ^ skinned) >> i & 1u))) {
                for (auto& pic : monPose[i]) pic = ArtPic{};
                keep &= ~(1u << i);
            }
#ifdef DUNGEON_EMBED_ART
        const unsigned fresh = kinds & ~keep;
        if (fresh) {
            for (const auto& blob : ART_BLOBS) {
                if (!monsterPoseName(blob.name)) continue;
                ArtPic* pic = slot(blob.name);
                for (int id = 0; id < POSED_MONSTERS; ++id)
                    if (fresh >> id & 1u)
                        for (int pose = 0; pose < MP_COUNT; ++pose)
                            if (&monPose[id][pose] == pic && !((skinned >> id & 1u) && pose <= MP_DEFEATED)) loadPic(blob);
            }
            for (int id = 0; id < ENEMY_KINDS; ++id)
                if (fresh >> id & 1u && skinned >> id & 1u)
                    for (int pose = MP_ATTACK; pose <= MP_DEFEATED; ++pose)
                        if (!loadNamed(std::string("mon_") + MON_NAMES[id] + "_skin_" + MON_POSE[pose], &monPose[id][pose]))
                            for (const auto& blob : ART_BLOBS)   // a missing skin picture falls back to the classic one
                                if (std::string(blob.name) == std::string("mon_") + MON_NAMES[id] + "_" + MON_POSE[pose]) loadPic(blob);
        }
#endif
        posesLoaded = kinds;
        posesSkinned = skinned;
    }

    const ArtPic* enemyAwakenedPic(EnemyKind k, bool alt, int pose) const {
        if (pose < 0 || pose >= MP_COUNT) return nullptr;
        const auto& picture = enemyAwakened[monsterPoseSlot(k, alt)][pose];
        return on() && picture.ok ? &picture : nullptr;
    }

    void loadAwakenedEnemies(unsigned idle, unsigned combat) {
        if (!on()) idle = combat = 0;
        if (idle == awakeEnemyIdle && combat == awakeEnemyCombat) return;
        for (int id = 0; id < POSED_MONSTERS; ++id) {
            for (int pose = 0; pose < MP_COUNT; ++pose) {
                const unsigned mask = pose == MP_IDLE ? idle : combat;
                auto& picture = enemyAwakened[id][pose];
                if (!(mask & (1u << id))) {
                    if (picture.ok) picture = ArtPic{};
                }
#ifdef DUNGEON_EMBED_ART
                else if (!picture.ok && awakeEnemyIndex[id][pose])
                    loadPic(*awakeEnemyIndex[id][pose], &picture);
#endif
            }
        }
        awakeEnemyIdle = idle;
        awakeEnemyCombat = combat;
    }

    static bool classOnly(std::string_view name) {
        if (name.rfind("walk_", 0) == 0 || name.rfind("step_", 0) == 0 || name.rfind("pose_", 0) == 0) return true;
        return name.rfind("hero_", 0) == 0 && name.substr(name.size() - 5) != "_idle";
    }

    bool hasMotionClass(int id) const {
        return std::find(motionClasses.begin(), motionClasses.end(), id) != motionClasses.end();
    }

    void unloadMotionClass(int id) {
        for (int f = HF_ATTACK; f < HERO_FRAMES; ++f) hero[id][f] = ArtPic{};
        for (auto& pic : step[id]) pic = ArtPic{};
        for (auto& pose : transition[id])
            for (auto& pic : pose) pic = ArtPic{};
        if (id != previewWalk)
            for (auto& pic : walk[id]) pic = ArtPic{};
    }

    void unloadHeroMotion() {
        for (int id : motionClasses)
            if (id >= 0) unloadMotionClass(id);
        motionClasses.fill(-1);
    }

    void previewHeroWalk(int id) {
        if (id < 0 || id >= PAINTED_HERO_COUNT) id = -1;
        if (id == previewWalk) return;
        if (previewWalk >= 0 && !hasMotionClass(previewWalk))
            for (auto& pic : walk[previewWalk]) pic = ArtPic{};
        previewWalk = id;
#ifdef DUNGEON_EMBED_ART
        if (id >= 0 && !hasMotionClass(id))
            for (const auto& asset : motionIndex[id]) {
                if (!asset.blob) break;
                if (std::string_view(asset.blob->name).rfind("walk_", 0) == 0 && !asset.destination->ok)
                    loadPic(*asset.blob, asset.destination);
            }
#endif
    }

    void unloadBackground() {
        if (bgLoaded < 0) return;
        bg[bgLoaded] = ArtPic{};
        bgLoaded = -1;
    }

    const ArtPic* servicePic(ServiceMotion& clip, const char* prefix, const std::array<int, 24>& ends, float time) {
#ifdef DUNGEON_EMBED_ART
        if (!on()) return nullptr;
        if (!clip.attempted) {
            clip.attempted = true;
            const std::string_view stem = prefix;
            for (const auto& blob : ART_BLOBS) {
                const std::string_view name = blob.name;
                if (name.rfind(stem, 0) != 0) continue;
                const auto suffix = name.substr(stem.size());
                if (suffix.empty() || suffix.size() > 2 || suffix[0] < '0' || suffix[0] > '9' ||
                    (suffix.size() == 2 && (suffix[1] < '0' || suffix[1] > '9'))) continue;
                const unsigned index = suffix.size() == 1 ? suffix[0] - '0' : 10 * (suffix[0] - '0') + suffix[1] - '0';
                if (index < clip.frames.size()) loadPic(blob, &clip.frames[index]);
            }
            clip.ready = std::all_of(clip.frames.begin(), clip.frames.end(), [](const ArtPic& pic) { return pic.ok; });
            if (!clip.ready) for (auto& pic : clip.frames) if (pic.ok) pic = ArtPic{};
        }
        if (clip.ready) return &clip.frames[serviceFrame(time, ends)];
#else
        (void)clip; (void)prefix; (void)ends; (void)time;
#endif
        return nullptr;
    }

    void unloadServiceMotion(ServiceMotion& clip) {
        if (!clip.attempted) return;
        for (auto& pic : clip.frames) if (pic.ok) pic = ArtPic{};
        clip.ready = clip.attempted = false;
    }

    void loadSmith() {
#ifdef DUNGEON_EMBED_ART
        if (!on() || smithLoaded) return;
        for (const auto& blob : ART_BLOBS)
            if (std::string_view(blob.name).rfind("smith_", 0) == 0) loadPic(blob);
        smithLoaded = true;
#endif
    }

    void unloadSmith() {
        if (!smithLoaded) return;
        for (auto& pic : smith) pic = ArtPic{};
        smithLoaded = false;
    }

    void loadHeroMotion(ClassType cls) { loadPartyMotion({cls}, 1); }

    void loadPartyMotion(const std::array<ClassType, 3>& classes, int count) {
        std::array<int, 3> requested{{-1, -1, -1}};
        int size = 0;
        for (int i = 0; i < count; ++i) {
            const int id = static_cast<int>(classes[i]);
            if (id < 0 || id >= PAINTED_HERO_COUNT) continue;
            if (std::find(requested.begin(), requested.end(), id) == requested.end()) requested[size++] = id;
        }
        if (requested == motionClasses) return;
        for (int id : motionClasses)
            if (id >= 0 && std::find(requested.begin(), requested.end(), id) == requested.end())
                unloadMotionClass(id);
#ifdef DUNGEON_EMBED_ART
        for (int id : requested) {
            if (id < 0 || hasMotionClass(id)) continue;
            for (const auto& asset : motionIndex[id]) {
                if (!asset.blob) break;
                if (!asset.destination->ok) loadPic(*asset.blob, asset.destination);
            }
        }
#endif
        motionClasses = requested;
    }

    void load() {
        int count = 0;
#ifdef DUNGEON_EMBED_ART
        std::array<int, PAINTED_HERO_COUNT> next{};
        for (const auto& blob : ART_BLOBS) {
            const std::string_view name = blob.name;
            if (name.rfind("awake_mon_", 0) == 0) {
                const auto stem = name.substr(10);
                for (int id = 0; id < POSED_MONSTERS; ++id) {
                    const std::string_view kind = id == MAGMA_POSES ? "dragon_magma_idle" : MON_NAMES[id];
                    if (stem.size() <= kind.size() || stem.substr(0, kind.size()) != kind ||
                        stem[kind.size()] != '_') continue;
                    for (int pose = 0; pose < MP_COUNT; ++pose)
                        if (stem.substr(kind.size() + 1) == MON_POSE[pose])
                            awakeEnemyIndex[id][pose] = &blob;
                }
            } else if (classOnly(name)) {
                const auto stem = name.substr(5);
                for (int id = 0; id < PAINTED_HERO_COUNT; ++id) {
                    const std::string_view cls = HERO_NAMES[id];
                    if (stem.size() <= cls.size() || stem.substr(0, cls.size()) != cls || stem[cls.size()] != '_') continue;
                    ArtPic* destination = slot(name);
                    if (destination && next[id] < MOTION_PICS)
                        motionIndex[id][next[id]++] = {&blob, destination};
                    break;
                }
            } else if (name.rfind("bg_", 0) != 0 && name.rfind("smith_", 0) != 0 &&
                       name.rfind("firemotion_", 0) != 0 && name.rfind("smithmotion_", 0) != 0 && !monsterPoseName(name))
                count += loadPic(blob);
        }
#endif
        loaded = count > 0;
        if (sf::Shader::isAvailable()) {
            const char* frag =
                "uniform sampler2D texture; uniform float flash;"
                "void main() {"
                "  vec4 c = texture2D(texture, gl_TexCoord[0].xy) * gl_Color;"
                "  gl_FragColor = vec4(mix(c.rgb, vec3(1.0), flash), c.a);"
                "}";
            shaderOk = flashShader.loadFromMemory(frag, sf::Shader::Fragment);
            if (shaderOk) flashShader.setUniform("texture", sf::Shader::CurrentTexture);
        }
    }
};
#include "art_index.hpp"

Art g_art;

// Draws a picture in local units: its anchor at (pos.x, pos.y + foot), scaled by s
// (negative sx mirrors it). Honours g_flash / g_alpha like the shape helpers.
void drawPic(sf::RenderTarget& t, const ArtPic& p, RS rs, sf::Vector2f pos = {0.f, 0.f}, float sx = 1.f, float sy = 1.f,
             sf::Color col = sf::Color::White, float rot = 0.f) {
    sf::Sprite sp(p.tex);
    sp.setOrigin(p.anchor);
    sp.setPosition(pos.x, pos.y + p.foot);
    sp.setRotation(rot);
    sp.setScale(p.upp * sx, p.upp * sy);
    col.a = u8(col.a * g_alpha);
    sp.setColor(col);
    const float fl = clamp01(g_flash);
    if (fl > 0.f && g_art.shaderOk) {
        g_art.flashShader.setUniform("flash", fl);
        rs.shader = &g_art.flashShader;
        t.draw(sp, rs);
        return;
    }
    t.draw(sp, rs);
    if (fl > 0.f) {   // no shaders: brighten with a second, added copy
        sp.setColor(sf::Color(255, 255, 255, u8(255 * fl * g_alpha)));
        rs.blendMode = sf::BlendAdd;
        t.draw(sp, rs);
    }
}

// Draws an icon centred on c, its longest side `size` units long.
void drawIcon(sf::RenderTarget& t, const ArtPic& p, sf::Vector2f c, float size, sf::Color col = sf::Color::White, float rot = 0.f) {
    sf::Sprite sp(p.tex);
    sp.setOrigin(p.anchor);
    sp.setPosition(c);
    sp.setRotation(rot);
    sp.setScale(p.upp * size, p.upp * size);
    col.a = u8(col.a * g_alpha);
    sp.setColor(col);
    t.draw(sp);
}

// Icon picture for an item, or -1.
int itemIcon(const Item& it) {
    if (!it.valid()) return -1;
    if (it.slot == SLOT_WEAPON) {
        switch (it.kind) {
            case W_LANCE: return g_art.iconPic(ICON_LANCE) ? ICON_LANCE : ICON_STAFF;
            case W_BONE_WAND: return g_art.iconPic(ICON_BONE_WAND) ? ICON_BONE_WAND : ICON_STAFF;
            case W_RUNE_HAMMER: return g_art.iconPic(ICON_RUNE_HAMMER) ? ICON_RUNE_HAMMER : ICON_MACE;
            case W_FISTS: return g_art.iconPic(ICON_GAUNTLETS) ? ICON_GAUNTLETS : ICON_ARMOR_LIGHT;
            case W_KATANA: return g_art.iconPic(ICON_KATANA) ? ICON_KATANA : ICON_SWORD;
            case W_SPELLSWORD: return g_art.iconPic(ICON_SPELLSWORD) ? ICON_SPELLSWORD : ICON_SWORD;
        }
        return ICON_SWORD + std::clamp(it.kind, 0, static_cast<int>(W_MACE));
    }
    if (it.slot == SLOT_ARMOR) return it.kind ? ICON_ARMOR_HEAVY : ICON_ARMOR_LIGHT;
    return ICON_RING;
}

// Icon picture for a relic (index into RELICS), or -1.
int relicIcon(int r) {
    static const int R[RELIC_COUNT] = {-1, ICON_SATCHEL, ICON_COINBAG, ICON_DRAGONSCALE, ICON_CROWN, ICON_HEART, ICON_CHARM, ICON_WARPAINT, ICON_TOOTH, ICON_CROWN};
    if (r == RELIC_COUNT - 1 && g_art.iconPic(ICON_SIGIL)) return ICON_SIGIL;
    return r >= 0 && r < RELIC_COUNT ? R[r] : -1;
}
