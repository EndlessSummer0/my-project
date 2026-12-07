// art.hpp - the painted pictures (heroes, monsters, props, icons, effects,
// battle backgrounds). They are built into the program from art_data.hpp
// (made by tools/embed_art.cpp). Without them the game falls back to the
// shapes in sprites.hpp, so it always runs.
#pragma once
#include <string_view>
#include "data.hpp"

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

enum ArtIcon {
    ICON_SWORD, ICON_BOW, ICON_AXE, ICON_STAFF, ICON_DAGGERS, ICON_MACE,
    ICON_ARMOR_LIGHT, ICON_ARMOR_HEAVY, ICON_RING, ICON_POTION, ICON_ETHER, ICON_BOMB,
    ICON_SATCHEL, ICON_COINBAG, ICON_DRAGONSCALE, ICON_CROWN, ICON_HEART, ICON_CHARM, ICON_WARPAINT, ICON_TOOTH, ICON_SCROLL,
    ICON_COUNT
};
enum ArtFx { FXA_ARROW, FXA_VENOM, FXA_FIREBALL, FXA_ICE, FXA_ORB, FXA_DAGGER, FXA_EXPLOSION, FXA_SMOKE, FXA_SHIELD, FXA_RING, FXA_COUNT };
enum ArtProp { ART_MERCHANT, ART_CAMPFIRE, ART_CHEST, ART_CHEST_OPEN, ART_CURSED_ALTAR, ART_BLACKSMITH, ART_PROP_COUNT };

constexpr int HERO_FRAMES = 7;
constexpr int WALK_FRAMES = 6;
constexpr int POSE_INBETWEENS = 4;
enum HeroFrame { HF_IDLE, HF_ATTACK, HF_SKILL, HF_HURT, HF_FOCUS, HF_GUARD, HF_DEFEATED };
// Painted monster battle poses (mon_<kind>_attack ...), for the 12 base monsters.
// They face left, towards the hero, and are shown as painted.
enum MonsterPose { MP_NONE = -1, MP_ATTACK, MP_SPECIAL, MP_HURT, MP_DEFEATED, MP_IDLE, MP_COUNT };   // MP_IDLE: only the Magma form
// Each enemy kind has its own pose set. The Magma form has an extra set.
constexpr int MAGMA_POSES = ENEMY_KINDS, POSED_MONSTERS = ENEMY_KINDS + 1;
int monsterPoseSlot(EnemyKind k, bool alt = false) {
    return k == EnemyKind::Dragon && alt ? MAGMA_POSES : static_cast<int>(k);
}

struct Art {
    static constexpr const char* HERO_NAMES[] = {"swordsman", "archer", "berserker", "mage", "rogue", "paladin", "samurai", "lancer", "spellblade",
                                                "martial_artist", "necromancer", "runesmith"};
    static constexpr int PAINTED_HERO_COUNT = sizeof(HERO_NAMES) / sizeof(HERO_NAMES[0]);

    ArtPic hero[PAINTED_HERO_COUNT][HERO_FRAMES];
    ArtPic walk[PAINTED_HERO_COUNT][WALK_FRAMES];
    ArtPic step[PAINTED_HERO_COUNT][WALK_FRAMES];
    ArtPic transition[PAINTED_HERO_COUNT][HERO_FRAMES - 1][POSE_INBETWEENS];
    ArtPic monster[ENEMY_KINDS];   // mini-bosses without their own picture use their base monster's
    ArtPic monPose[POSED_MONSTERS][MP_COUNT];   // only the kinds in the current battle are loaded
    unsigned posesLoaded = 0;                   // bit per monster kind
    ArtPic prop[ART_PROP_COUNT];
    static constexpr int SMITH_FRAMES = 22;   // Blacksmith hammer animation (smith_0..21)
    ArtPic smith[SMITH_FRAMES];
    ArtPic icon[ICON_COUNT];
    ArtPic node[NODE_TYPES];
    ArtPic fx[FXA_COUNT];
    ArtPic bg[THEME_COUNT];
    sf::Shader flashShader;
    bool shaderOk = false;
    bool loaded = false;
    int motionClass = -1;
    std::array<int, 3> motionClasses{{-1, -1, -1}};
    bool smithLoaded = false;
    int bgLoaded = -1;   // only the current area's background is kept in memory
    static constexpr const char* BG_NAMES[THEME_COUNT] = {"cellar", "catacombs", "swamp", "crypt", "ogrehall", "forge", "lair", "hell", "throne"};
    bool enabled = true;          // "Classic art" option turns it off

    bool on() const { return loaded && enabled; }
    const ArtPic* heroPic(ClassType c, int f) const {
        if (static_cast<int>(c) >= PAINTED_HERO_COUNT) return nullptr;
        const ArtPic& p = hero[static_cast<int>(c)][f];
        return on() && p.ok ? &p : nullptr;
    }
    const ArtPic* walkPic(ClassType c, int f) const {
        if (static_cast<int>(c) >= PAINTED_HERO_COUNT) return nullptr;
        const ArtPic& p = walk[static_cast<int>(c)][f];
        return on() && p.ok ? &p : nullptr;
    }
    const ArtPic* stepPic(ClassType c, int f) const {
        if (static_cast<int>(c) >= PAINTED_HERO_COUNT) return nullptr;
        const ArtPic& p = step[static_cast<int>(c)][f];
        return on() && p.ok ? &p : nullptr;
    }
    const ArtPic* transitionPic(ClassType c, int pose, int f) const {
        if (static_cast<int>(c) >= PAINTED_HERO_COUNT) return nullptr;
        const ArtPic& p = transition[static_cast<int>(c)][pose - 1][f];
        return on() && p.ok ? &p : nullptr;
    }
    bool ownMonsterPic(EnemyKind k) const { return on() && monster[static_cast<int>(k)].ok; }
    const ArtPic* monsterPic(EnemyKind k) const {
        if (ownMonsterPic(k)) return &monster[static_cast<int>(k)];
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

    // Finds where a picture with this name belongs.
    ArtPic* slot(std::string_view n) {
        static const char* const POSE[HERO_FRAMES] = {"idle", "attack", "skill", "hurt", "focus", "guard", "defeated"};
        static const char* const MON[ENEMY_KINDS] = {"slime", "bat", "skeleton", "lizard", "shaman", "wraith",
                                                     "ogre", "golem", "dragon", "demon", "queen", "mimic",
                                                     "slime_king", "bone_lord", "swamp_matriarch", "lich",
                                                     "ogre_chief", "forge_titan", "pit_lord",
                                                     "vampire_lord", "goblin_elder", "mimic_king", "demon_king"};
        static const char* const PROP[ART_PROP_COUNT] = {"merchant", "campfire", "chest", "chest_open", "altar", "blacksmith"};
        static const char* const ICON[ICON_COUNT] = {"sword", "bow", "axe", "staff", "daggers", "mace", "armor_light", "armor_heavy",
                                                     "ring", "potion", "ether", "bomb", "satchel", "coinbag", "dragonscale", "crown",
                                                     "heart", "charm", "warpaint", "tooth", "scroll"};
        static const char* const NODE[NODE_TYPES] = {"fight", "elite", "shop", "rest", "treasure", "boss", "altar", "cursed", "passage", "mystery"};
        static const char* const FX[FXA_COUNT] = {"arrow", "venom_arrow", "fireball", "ice", "orb", "dagger", "explosion", "smoke", "shield", "ring"};
        const bool heroFrame = n.rfind("hero_", 0) == 0;
        const bool walkFrame = n.rfind("walk_", 0) == 0;
        const bool stepFrame = n.rfind("step_", 0) == 0;
        const bool transitionFrame = n.rfind("pose_", 0) == 0;
        if (heroFrame || walkFrame || stepFrame || transitionFrame) {
            const std::string_view stem = n.substr(5);
            for (int c = 0; c < PAINTED_HERO_COUNT; ++c) {
                const std::string_view cls = HERO_NAMES[c];
                if (stem.size() <= cls.size() || stem.substr(0, cls.size()) != cls || stem[cls.size()] != '_') continue;
                const auto suffix = stem.substr(cls.size() + 1);
                if (heroFrame)
                    for (int f = 0; f < HERO_FRAMES; ++f)
                        if (suffix == POSE[f]) return &hero[c][f];
                if ((walkFrame || stepFrame) && suffix.size() == 1 && suffix[0] >= '0' && suffix[0] < '0' + WALK_FRAMES)
                    return walkFrame ? &walk[c][suffix[0] - '0'] : &step[c][suffix[0] - '0'];
                if (transitionFrame && suffix.size() >= 3 && suffix[suffix.size() - 2] == '_' &&
                    suffix.back() >= '0' && suffix.back() < '0' + POSE_INBETWEENS)
                    for (int f = HF_ATTACK; f < HERO_FRAMES; ++f)
                        if (suffix.substr(0, suffix.size() - 2) == POSE[f])
                            return &transition[c][f - 1][suffix.back() - '0'];
            }
            return nullptr;
        }
        if (n.rfind("mon_", 0) == 0) {
            const auto stem = n.substr(4);
            for (int i = 0; i < POSED_MONSTERS; ++i) {
                const std::string_view kind = i == MAGMA_POSES ? "dragon_magma" : MON[i];
                if (stem == kind && i != MAGMA_POSES) return &monster[i];
                if (stem.size() <= kind.size() || stem.substr(0, kind.size()) != kind || stem[kind.size()] != '_') continue;
                const auto suffix = stem.substr(kind.size() + 1);
                for (int f = 0; f < MP_COUNT; ++f)
                    if (suffix == MON_POSE[f]) return &monPose[i][f];
            }
            return nullptr;
        }
        for (int i = 0; i < ART_PROP_COUNT; ++i) if (n == std::string("prop_") + PROP[i]) return &prop[i];
        for (int i = 0; i < SMITH_FRAMES; ++i) if (n == "smith_" + std::to_string(i)) return &smith[i];
        for (int i = 0; i < ICON_COUNT; ++i) if (n == std::string("icon_") + ICON[i]) return &icon[i];
        for (int i = 0; i < NODE_TYPES; ++i) if (n == std::string("map_") + NODE[i]) return &node[i];
        for (int i = 0; i < FXA_COUNT; ++i) if (n == std::string("fx_") + FX[i]) return &fx[i];
        for (int i = 0; i < THEME_COUNT; ++i) if (n == std::string("bg_") + BG_NAMES[i]) return &bg[i];
        return nullptr;
    }

#ifdef DUNGEON_EMBED_ART
    bool loadPic(const ArtBlob& blob) {
        ArtPic* pic = slot(blob.name);
        if (!pic || !pic->tex.loadFromMemory(blob.data, blob.size)) return false;
        pic->anchor = {blob.ax, blob.ay};
        pic->upp = blob.upp;
        pic->foot = blob.foot;
        pic->tex.setSmooth(true);
        if (std::string_view(blob.name).rfind("bg_", 0) != 0) pic->tex.generateMipmap();
        pic->ok = true;
        return true;
    }
#endif
    static constexpr const char* MON_POSE[MP_COUNT] = {"attack", "special", "hurt", "defeated", "idle"};
    static bool monsterPoseName(std::string_view name) {
        if (name.rfind("mon_", 0) != 0) return false;
        for (const char* pose : MON_POSE) {
            const std::string_view tail = pose;
            if (name.size() > tail.size() + 1 && name.substr(name.size() - tail.size()) == tail &&
                name[name.size() - tail.size() - 1] == '_') return true;
        }
        return false;
    }
    // Loads the battle poses of these monster kinds (bit per kind) and frees the others.
    void loadMonsterPoses(unsigned kinds) {
        if (!on()) kinds = 0;
        for (int i = 0; i < POSED_MONSTERS; ++i)
            if ((posesLoaded >> i & 1u) && !(kinds >> i & 1u))
                for (auto& pic : monPose[i]) pic = ArtPic{};
#ifdef DUNGEON_EMBED_ART
        const unsigned fresh = kinds & ~posesLoaded;
        if (fresh)
            for (const auto& blob : ART_BLOBS) {
                if (!monsterPoseName(blob.name)) continue;
                ArtPic* pic = slot(blob.name);
                for (int id = 0; id < POSED_MONSTERS; ++id)
                    if (fresh >> id & 1u)
                        for (const auto& frame : monPose[id])
                            if (&frame == pic) loadPic(blob);
            }
#endif
        posesLoaded = kinds;
    }

    // Pictures only the class being played needs (its action poses, the
    // in-between frames and the extra walk steps). The menu needs only the idle
    // and walk pictures of every class, so the rest is loaded per run.
    static bool classOnly(std::string_view name) {
        if (name.rfind("step_", 0) == 0 || name.rfind("pose_", 0) == 0) return true;
        return name.rfind("hero_", 0) == 0 && name.substr(name.size() - 5) != "_idle";
    }

    void unloadHeroMotion() {
        for (int id : motionClasses) {
            if (id < 0) continue;
            for (int f = HF_ATTACK; f < HERO_FRAMES; ++f) hero[id][f] = ArtPic{};
            for (auto& pic : step[id]) pic = ArtPic{};
            for (auto& pose : transition[id])
                for (auto& pic : pose) pic = ArtPic{};
        }
        motionClasses.fill(-1);
        motionClass = -1;
    }

    void unloadBackground() {
        if (bgLoaded < 0) return;
        bg[bgLoaded] = ArtPic{};
        bgLoaded = -1;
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
        unloadHeroMotion();
        for (int id : requested) if (id >= 0) loadMotionClass(id);
        motionClasses = requested;
        motionClass = requested[0];
    }

    void loadMotionClass(int id) {
#ifdef DUNGEON_EMBED_ART
        const auto suffix = std::string(HERO_NAMES[id]) + "_";
        const std::string prefixes[] = {"hero_" + suffix, "step_" + suffix, "pose_" + suffix};
        for (const auto& blob : ART_BLOBS) {
            const std::string_view name = blob.name;
            if (!classOnly(name)) continue;
            for (const auto& prefix : prefixes)
                if (name.rfind(prefix, 0) == 0) { loadPic(blob); break; }
        }
#else
        (void)id;
#endif
    }

    void load() {
        int count = 0;
#ifdef DUNGEON_EMBED_ART
        for (const auto& blob : ART_BLOBS) {
            const std::string_view name = blob.name;
            if (!classOnly(name) && name.rfind("bg_", 0) != 0 && name.rfind("smith_", 0) != 0 && !monsterPoseName(name))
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
        if (it.kind == W_LANCE || it.kind == W_BONE_WAND) return ICON_STAFF;
        if (it.kind == W_RUNE_HAMMER) return ICON_MACE;
        if (it.kind == W_FISTS) return ICON_ARMOR_LIGHT;
        if (it.kind == W_KATANA || it.kind == W_SPELLSWORD) return ICON_SWORD;
        return ICON_SWORD + std::clamp(it.kind, 0, static_cast<int>(W_MACE));
    }
    if (it.slot == SLOT_ARMOR) return it.kind ? ICON_ARMOR_HEAVY : ICON_ARMOR_LIGHT;
    return ICON_RING;
}

// Icon picture for a relic (index into RELICS), or -1.
int relicIcon(int r) {
    static const int R[RELIC_COUNT] = {-1, ICON_SATCHEL, ICON_COINBAG, ICON_DRAGONSCALE, ICON_CROWN, ICON_HEART, ICON_CHARM, ICON_WARPAINT, ICON_TOOTH, ICON_CROWN};
    return r >= 0 && r < RELIC_COUNT ? R[r] : -1;
}
