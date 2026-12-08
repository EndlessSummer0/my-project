// sound_map.hpp - which sound each hero, monster and boss uses. Monsters share sounds by family
// (what their body is made of: slime, bone, scales, stone, spirit...), because the same material
// should sound the same everywhere; every mini-boss and boss adds a call of its own on top.
#pragma once

// The sound of a hero's weapon starting its swing (or the spell leaving the hand).
inline Sfx heroSwingSfx(ClassType c) {
    switch (c) {
        case ClassType::Swordsman: case ClassType::Spellblade: return Sfx::SwordSwing;
        case ClassType::Archer: return Sfx::BowRelease;
        case ClassType::Berserker: return Sfx::AxeSwing;
        case ClassType::Mage: return Sfx::ArcaneCast;
        case ClassType::Rogue: return Sfx::DaggerSwish;
        case ClassType::Paladin: return Sfx::MaceSwing;
        case ClassType::Samurai: return Sfx::KatanaSlash;
        case ClassType::Lancer: return Sfx::SpearThrust;
        case ClassType::MartialArtist: return Sfx::FistWhoosh;
        case ClassType::Necromancer: return Sfx::BoneWhisper;
        case ClassType::Runesmith: return Sfx::HammerSwing;
        default: return Sfx::Swing;
    }
}

// The sound of the weapon landing.
inline Sfx heroWeaponHitSfx(ClassType c) {
    switch (c) {
        case ClassType::Swordsman: case ClassType::Spellblade: return Sfx::SwordHit;
        case ClassType::Archer: return Sfx::ArrowHit;
        case ClassType::Berserker: return Sfx::AxeHit;
        case ClassType::Rogue: return Sfx::DaggerHit;
        case ClassType::Paladin: return Sfx::MaceHit;
        case ClassType::Samurai: return Sfx::KatanaCut;
        case ClassType::Lancer: return Sfx::SpearHit;
        case ClassType::MartialArtist: return Sfx::FistHit;
        case ClassType::Runesmith: return Sfx::HammerHit;
        case ClassType::Mage: return Sfx::ArcaneHit;
        case ClassType::Necromancer: return Sfx::DarkHit;
        default: return Sfx::Hit;
    }
}

// Each element has its own impact, so a fireball, an ice shard and a holy blow never sound alike.
inline Sfx elementHitSfx(Elem el) {
    switch (el) {
        case E_FIRE: return Sfx::FireHit;
        case E_FROST: return Sfx::IceHit;
        case E_ARCANE: return Sfx::ArcaneHit;
        case E_HOLY: return Sfx::HolyHit;
        case E_DARK: return Sfx::DarkHit;
        case E_POISON: return Sfx::WetHurt;
        default: return Sfx::Count;
    }
}

// The main impact of a hero hit: spells by element, weapons by class.
inline Sfx heroImpactSfx(ClassType c, Elem el, bool magic) {
    if (magic) {
        const Sfx s = elementHitSfx(el);
        return s == Sfx::Count || el == E_POISON ? heroWeaponHitSfx(c) : s;
    }
    return heroWeaponHitSfx(c);
}

// A softer extra layer when a weapon carries an element (Paladin's holy mace, a fire blade).
inline Sfx heroElementLayerSfx(Elem el, bool magic) {
    if (magic || el == E_PHYS || el == E_POISON) return Sfx::Count;
    return elementHitSfx(el);
}

// How the hero sounds when hurt: plate and mail, cloth and leather, or the Berserker's bulk.
inline Sfx heroHurtSfx(ClassType c) {
    switch (c) {
        case ClassType::Swordsman: case ClassType::Paladin: case ClassType::Samurai:
        case ClassType::Lancer: case ClassType::Spellblade: case ClassType::Runesmith:
            return Sfx::HurtArmor;
        case ClassType::Berserker: return Sfx::HurtHeavy;
        default: return Sfx::HurtLight;
    }
}

// ---- Monster families ----
enum class FoeFamily { Wet, Bat, Bone, Scale, Totem, Spirit, Brute, Stone, Mimic, Blade, Demon };

inline FoeFamily foeFamily(EnemyKind k) {
    switch (k) {
        case EnemyKind::Slime: case EnemyKind::SlimeKing: return FoeFamily::Wet;
        case EnemyKind::Bat: return FoeFamily::Bat;
        case EnemyKind::Skeleton: case EnemyKind::BoneLord: return FoeFamily::Bone;
        case EnemyKind::Lizard: case EnemyKind::Matriarch: case EnemyKind::Dragon: return FoeFamily::Scale;
        case EnemyKind::Shaman: case EnemyKind::GoblinElder: return FoeFamily::Totem;
        case EnemyKind::Wraith: case EnemyKind::Lich: return FoeFamily::Spirit;
        case EnemyKind::Ogre: case EnemyKind::OgreChief: return FoeFamily::Brute;
        case EnemyKind::Golem: case EnemyKind::ForgeTitan: return FoeFamily::Stone;
        case EnemyKind::Mimic: case EnemyKind::MimicKing: return FoeFamily::Mimic;
        case EnemyKind::VampireLord: return FoeFamily::Blade;
        default: return FoeFamily::Demon;   // Demon, Pit Lord, Demon Queen, Demon King
    }
}

inline bool bigFoe(EnemyKind k) {
    return miniBoss(k) || k == EnemyKind::Dragon || k == EnemyKind::Queen;
}

// The sound of a monster's own melee swing (played as it lunges, before the hit lands).
inline Sfx foeAttackSfx(EnemyKind k) {
    switch (foeFamily(k)) {
        case FoeFamily::Wet: return Sfx::WetAttack;
        case FoeFamily::Bat: return Sfx::Count;     // the bat already has its wing flap
        case FoeFamily::Bone: return Sfx::BoneClack;
        case FoeFamily::Totem: return Sfx::TotemKnock;
        case FoeFamily::Spirit: return Sfx::SpectralAttack;
        case FoeFamily::Brute: return Sfx::ClubSwing;
        case FoeFamily::Stone: return Sfx::StoneSlam;
        case FoeFamily::Mimic: return Sfx::MimicCreak;
        case FoeFamily::Blade: return Sfx::BladeCut;
        default: return Sfx::ClawRake;
    }
}

inline Sfx foeHurtSfx(EnemyKind k) {
    switch (foeFamily(k)) {
        case FoeFamily::Wet: return Sfx::WetHurt;
        case FoeFamily::Bat: return Sfx::BatHurt;
        case FoeFamily::Bone: case FoeFamily::Mimic: return Sfx::BoneHurt;
        case FoeFamily::Spirit: return Sfx::SpectralHurt;
        case FoeFamily::Brute: return Sfx::OgreHurt;
        case FoeFamily::Stone: return Sfx::StoneHurt;
        default: return Sfx::FleshHurt;
    }
}

inline Sfx foeDieSfx(EnemyKind k) {
    if (k == EnemyKind::Dragon || k == EnemyKind::Queen || k == EnemyKind::DemonKing || k == EnemyKind::VampireLord)
        return Sfx::BossDie;
    switch (foeFamily(k)) {
        case FoeFamily::Wet: return Sfx::WetDie;
        case FoeFamily::Bat: return Sfx::BatDie;
        case FoeFamily::Bone: return Sfx::BoneDie;
        case FoeFamily::Spirit: return Sfx::SpectralDie;
        case FoeFamily::Stone: return Sfx::StoneDie;
        case FoeFamily::Brute: case FoeFamily::Mimic: return Sfx::HeavyDie;
        default: return miniBoss(k) ? Sfx::HeavyDie : Sfx::BeastDie;
    }
}

// Each mini-boss and boss has its own call, heard when it warns of its big move or changes form.
inline Sfx bossSignatureSfx(EnemyKind k) {
    switch (k) {
        case EnemyKind::SlimeKing: return Sfx::SlimeKingCall;
        case EnemyKind::BoneLord: return Sfx::BoneLordCall;
        case EnemyKind::Matriarch: return Sfx::MatriarchCall;
        case EnemyKind::Lich: return Sfx::LichCall;
        case EnemyKind::OgreChief: return Sfx::WarHorn;
        case EnemyKind::ForgeTitan: return Sfx::AnvilClang;
        case EnemyKind::PitLord: return Sfx::PitGrowl;
        case EnemyKind::VampireLord: return Sfx::BloodRitual;
        case EnemyKind::GoblinElder: return Sfx::TotemDrum;
        case EnemyKind::MimicKing: return Sfx::MimicKingCreak;
        case EnemyKind::DemonKing: return Sfx::KingHorn;
        case EnemyKind::Queen: return Sfx::QueenRage;
        case EnemyKind::Dragon: return Sfx::DragonInhale;
        default: return Sfx::Count;
    }
}
