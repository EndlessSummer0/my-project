#pragma once

// Finds where a picture with this name belongs.
ArtPic* Art::slot(std::string_view n) {
    static const char* const POSE[HERO_FRAMES] = {"idle", "attack", "skill", "hurt", "focus", "guard", "defeated"};
    static const char* const MON[ENEMY_KINDS] = {"slime", "bat", "skeleton", "lizard", "shaman", "wraith",
                                                 "ogre", "golem", "dragon", "demon", "queen", "mimic",
                                                 "slime_king", "bone_lord", "swamp_matriarch", "lich",
                                                 "ogre_chief", "forge_titan", "pit_lord",
                                                 "vampire_lord", "goblin_elder", "mimic_king", "demon_king"};
    static const char* const PROP[ART_PROP_COUNT] = {"merchant", "campfire", "chest", "chest_open", "altar", "blacksmith"};
    static const char* const ICON[ICON_COUNT] = {"sword", "bow", "axe", "staff", "daggers", "mace", "armor_light", "armor_heavy",
                                                 "ring", "potion", "ether", "bomb", "satchel", "coinbag", "dragonscale", "crown",
                                                 "heart", "charm", "warpaint", "tooth", "scroll",
                                                 "katana", "lance", "spellsword", "gauntlets", "bone_wand", "rune_hammer", "sigil"};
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
