// sfx_bank.hpp - the newer sound effects, made with SfxSynth at startup (about 2 MB in memory).
// Each hero weapon has a sound for the start of the blow and one for the hit; monster families
// share attack, hurt and death sounds, and every boss has a call of its own.
#pragma once

void Audio::initBank() {
    using S = SfxSynth;
    unsigned seed = 900;
    auto make = [&](Sfx id, float len, float peak, auto&& build) {
        S s(len, ++seed);
        build(s);
        loadSynth(id, s, peak);
    };

    // ---- Hero weapons ----
    make(Sfx::SwordSwing, 0.18f, 0.55f, [](S& s) { s.noise(0, 0.18f, 1.f, 1400, 4200, 0.7f, S::Band, 0.035f, 0.06f); });
    make(Sfx::SwordHit, 0.32f, 0.8f, [](S& s) {           // clear steel: a bright ring over a short body
        s.noise(0, 0.03f, 1.f, 3500, 3000, 0.5f, S::High, 0.0005f, 0.01f);
        s.metal(0, 0.3f, 1250, 0.45f, 0.16f, 1.1f);
        s.tone(0, 0.1f, 180, 90, 0.5f, S::Sine, 0.001f, 0.04f);
    });
    make(Sfx::ShieldBash, 0.18f, 0.8f, [](S& s) {         // dry knock of wood and iron, little ring
        s.noise(0, 0.08f, 1.f, 900, 500, 0.6f, S::Low, 0.0005f, 0.025f);
        s.tone(0, 0.12f, 150, 70, 0.6f, S::Tri, 0.001f, 0.04f);
        s.metal(0, 0.08f, 420, 0.18f, 0.03f, 0.7f);
    });
    make(Sfx::AxeSwing, 0.24f, 0.6f, [](S& s) { s.noise(0, 0.24f, 1.f, 550, 1700, 0.8f, S::Band, 0.06f, 0.09f); });
    make(Sfx::AxeHit, 0.34f, 0.85f, [](S& s) {            // heavier than the sword: more body, less ring
        s.noise(0, 0.12f, 1.f, 1800, 500, 0.6f, S::Low, 0.0005f, 0.045f);
        s.tone(0, 0.28f, 115, 42, 0.9f, S::Sine, 0.001f, 0.09f);
        s.metal(0, 0.2f, 700, 0.2f, 0.07f, 0.8f);
    });
    make(Sfx::BowRelease, 0.2f, 0.6f, [](S& s) {          // the string snaps back
        s.noise(0, 0.02f, 0.6f, 2500, 2500, 0.5f, S::High, 0.0005f, 0.006f);
        s.tone(0, 0.18f, 196, 186, 0.6f, S::Tri, 0.001f, 0.06f);
        s.tone(0, 0.14f, 392, 380, 0.25f, S::Sine, 0.001f, 0.04f);
    });
    make(Sfx::ArrowWhistle, 0.26f, 0.35f, [](S& s) {
        s.noise(0, 0.26f, 1.f, 3200, 2200, 0.12f, S::Band, 0.06f, 0.2f);
        s.tone(0, 0.26f, 2600, 2000, 0.12f, S::Sine, 0.06f, 0.2f);
    });
    make(Sfx::ArrowHit, 0.14f, 0.75f, [](S& s) {          // thunk into the target
        s.noise(0, 0.05f, 1.f, 2500, 900, 0.5f, S::Low, 0.0005f, 0.015f);
        s.tone(0, 0.08f, 320, 120, 0.5f, S::Sine, 0.0005f, 0.03f);
        s.tone(0, 0.05f, 640, 600, 0.2f, S::Tri, 0.0005f, 0.015f);
    });
    make(Sfx::DaggerSwish, 0.09f, 0.45f, [](S& s) { s.noise(0, 0.09f, 1.f, 3500, 6500, 0.6f, S::Band, 0.01f, 0.03f); });
    make(Sfx::DaggerHit, 0.12f, 0.65f, [](S& s) {         // short and precise
        s.noise(0, 0.04f, 1.f, 4500, 4000, 0.5f, S::High, 0.0005f, 0.012f);
        s.metal(0, 0.1f, 2600, 0.22f, 0.04f, 1.f);
        s.tone(0, 0.05f, 220, 120, 0.3f, S::Sine, 0.0005f, 0.02f);
    });
    make(Sfx::MaceSwing, 0.2f, 0.55f, [](S& s) { s.noise(0, 0.2f, 1.f, 800, 1500, 0.8f, S::Band, 0.05f, 0.07f); });
    make(Sfx::MaceHit, 0.36f, 0.9f, [](S& s) {            // blunt: deep thud with a dull ring
        s.tone(0, 0.3f, 92, 48, 1.f, S::Sine, 0.001f, 0.09f);
        s.noise(0, 0.1f, 0.9f, 1200, 400, 0.6f, S::Low, 0.0005f, 0.035f);
        s.metal(0, 0.3f, 520, 0.22f, 0.13f, 0.6f);
    });
    make(Sfx::KatanaSlash, 0.3f, 0.55f, [](S& s) {        // a clean cut that sings a little
        s.noise(0, 0.12f, 1.f, 2500, 7500, 0.5f, S::Band, 0.015f, 0.035f);
        s.metal(0.02f, 0.28f, 3200, 0.1f, 0.2f, 0.8f);
    });
    make(Sfx::KatanaCut, 0.2f, 0.75f, [](S& s) {
        s.noise(0, 0.06f, 1.f, 3200, 2800, 0.5f, S::High, 0.0005f, 0.018f);
        s.metal(0, 0.18f, 1800, 0.2f, 0.1f, 1.f);
        s.tone(0, 0.06f, 160, 80, 0.3f, S::Sine, 0.0005f, 0.02f);
    });
    make(Sfx::SpearThrust, 0.1f, 0.5f, [](S& s) { s.noise(0, 0.1f, 1.f, 1300, 2600, 0.6f, S::Band, 0.02f, 0.025f); });
    make(Sfx::SpearHit, 0.14f, 0.75f, [](S& s) {          // straight and short, a point going in
        s.tone(0, 0.08f, 260, 110, 0.55f, S::Sine, 0.0005f, 0.03f);
        s.noise(0, 0.05f, 1.f, 2600, 1200, 0.5f, S::Low, 0.0005f, 0.015f);
        s.metal(0, 0.08f, 1500, 0.14f, 0.04f, 0.8f);
    });
    make(Sfx::LanceSweep, 0.36f, 0.6f, [](S& s) { s.noise(0, 0.36f, 1.f, 600, 3600, 0.7f, S::Band, 0.09f, 0.14f); });
    make(Sfx::RuneHum, 0.55f, 0.4f, [](S& s) {            // runic resonance: a soft fifth with a shimmer
        s.tone(0, 0.55f, 330, 330, 0.5f, S::Sine, 0.04f, 0.3f, 0.006f, 5.f);
        s.tone(0, 0.55f, 495, 497, 0.35f, S::Sine, 0.06f, 0.28f, 0.006f, 5.5f);
        s.tone(0, 0.55f, 990, 992, 0.12f, S::Tri, 0.08f, 0.2f);
    });
    make(Sfx::FistWhoosh, 0.11f, 0.45f, [](S& s) { s.noise(0, 0.11f, 1.f, 900, 2000, 0.7f, S::Band, 0.02f, 0.04f); });
    make(Sfx::FistHit, 0.14f, 0.85f, [](S& s) {           // dry body blow, no metal at all
        s.tone(0, 0.12f, 125, 55, 1.f, S::Sine, 0.0005f, 0.045f);
        s.noise(0, 0.05f, 0.8f, 700, 300, 0.6f, S::Low, 0.0005f, 0.014f);
    });
    make(Sfx::HammerSwing, 0.22f, 0.55f, [](S& s) { s.noise(0, 0.22f, 1.f, 500, 1300, 0.8f, S::Band, 0.06f, 0.08f); });
    make(Sfx::HammerHit, 0.4f, 0.9f, [](S& s) {           // heavy contact with an anvil ring
        s.tone(0, 0.24f, 100, 50, 0.9f, S::Sine, 0.0005f, 0.08f);
        s.noise(0, 0.08f, 0.8f, 1500, 600, 0.6f, S::Low, 0.0005f, 0.025f);
        s.metal(0, 0.38f, 900, 0.3f, 0.17f, 0.9f);
    });

    // ---- Spells ----
    make(Sfx::BoneWhisper, 0.55f, 0.45f, [](S& s) {       // bone and a low whisper
        s.noise(0, 0.55f, 1.f, 700, 450, 0.3f, S::Band, 0.12f, 0.25f);
        s.tone(0, 0.5f, 72, 66, 0.25f, S::Saw, 0.1f, 0.25f);
        s.crackle(0.05f, 0.3f, 6, 0.6f, 1500, 3000);
    });
    make(Sfx::BoneRise, 0.8f, 0.6f, [](S& s) {            // summoning: earth rumble, bones clicking together
        s.noise(0, 0.8f, 0.6f, 300, 200, 0.4f, S::Low, 0.2f, 0.4f);
        s.tone(0, 0.7f, 55, 92, 0.35f, S::Saw, 0.25f, 0.35f);
        s.crackle(0.15f, 0.55f, 16, 0.9f, 1200, 3500);
    });
    make(Sfx::MageCharge, 0.32f, 0.4f, [](S& s) {         // gathering power before the spell leaves
        s.tone(0, 0.32f, 220, 880, 0.5f, S::Sine, 0.22f, 0.3f);
        s.tone(0, 0.32f, 330, 1320, 0.25f, S::Sine, 0.22f, 0.3f);
        s.noise(0, 0.32f, 0.3f, 800, 4000, 0.5f, S::Band, 0.22f, 0.3f);
    });
    make(Sfx::ArcaneCast, 0.22f, 0.5f, [](S& s) {
        s.tone(0, 0.2f, 600, 1300, 0.5f, S::Sine, 0.005f, 0.09f);
        s.tone(0, 0.2f, 900, 1900, 0.25f, S::Sine, 0.005f, 0.07f);
        s.noise(0, 0.1f, 0.2f, 4000, 4000, 0.5f, S::Band, 0.002f, 0.04f);
    });
    make(Sfx::ArcaneHit, 0.2f, 0.6f, [](S& s) {
        s.tone(0, 0.18f, 1300, 320, 0.6f, S::Sine, 0.001f, 0.06f);
        s.noise(0, 0.1f, 0.4f, 2200, 1500, 0.5f, S::Band, 0.001f, 0.03f);
    });
    make(Sfx::FireLaunch, 0.38f, 0.65f, [](S& s) {        // whoomp as the fire leaves the hand
        s.noise(0, 0.38f, 1.f, 700, 3000, 0.6f, S::Low, 0.03f, 0.18f);
        s.tone(0, 0.3f, 130, 80, 0.3f, S::Saw, 0.02f, 0.12f);
    });
    make(Sfx::FireHit, 0.45f, 0.85f, [](S& s) {           // burst of flame, embers crackle after
        s.noise(0, 0.36f, 1.f, 2600, 600, 0.6f, S::Low, 0.001f, 0.14f);
        s.tone(0, 0.3f, 85, 40, 0.7f, S::Sine, 0.001f, 0.1f);
        s.crackle(0.08f, 0.35f, 10, 0.5f, 2000, 5000);
    });
    make(Sfx::IceHit, 0.3f, 0.7f, [](S& s) {              // glassy shatter
        s.noise(0, 0.15f, 0.7f, 5000, 6000, 0.5f, S::High, 0.0005f, 0.05f);
        s.metal(0, 0.28f, 2600, 0.3f, 0.1f, 1.2f);
        s.tone(0.02f, 0.15f, 2093, 2093, 0.15f, S::Tri, 0.001f, 0.05f);
        s.tone(0.05f, 0.15f, 2637, 2637, 0.15f, S::Tri, 0.001f, 0.05f);
    });
    make(Sfx::DarkHit, 0.32f, 0.75f, [](S& s) {
        s.tone(0, 0.28f, 150, 55, 0.45f, S::Saw, 0.001f, 0.1f);
        s.noise(0, 0.22f, 0.7f, 600, 250, 0.5f, S::Low, 0.001f, 0.08f);
        s.tone(0, 0.2f, 300, 100, 0.3f, S::Sine, 0.001f, 0.07f);
    });
    make(Sfx::HolyHit, 0.4f, 0.75f, [](S& s) {
        s.tone(0, 0.12f, 120, 70, 0.6f, S::Sine, 0.0005f, 0.04f);
        s.bell(0, 0.4f, 880, 0.25f, 0.18f);
        s.noise(0, 0.15f, 0.15f, 6000, 6000, 0.5f, S::High, 0.001f, 0.05f);
    });
    make(Sfx::HolyChime, 0.9f, 0.5f, [](S& s) {           // luminous resonance for shields and healing
        s.bell(0.f, 0.9f, 523.f, 0.3f, 0.35f);
        s.bell(0.07f, 0.8f, 659.f, 0.25f, 0.32f);
        s.bell(0.14f, 0.75f, 784.f, 0.22f, 0.3f);
        s.noise(0, 0.6f, 0.08f, 7000, 7000, 0.5f, S::High, 0.05f, 0.25f);
    });
    make(Sfx::CritLayer, 0.09f, 0.45f, [](S& s) {         // a short sharp snap on top of the hit, not a second hit
        s.noise(0, 0.05f, 1.f, 6500, 6500, 0.5f, S::High, 0.0003f, 0.012f);
        s.tone(0, 0.07f, 2200, 800, 0.35f, S::Square, 0.0003f, 0.02f);
    });
    make(Sfx::Whiff, 0.14f, 0.35f, [](S& s) { s.noise(0, 0.14f, 1.f, 1800, 900, 0.6f, S::Band, 0.025f, 0.05f); });
    make(Sfx::BlockClank, 0.2f, 0.65f, [](S& s) {         // stopped: a clank, no thud of a wound
        s.metal(0, 0.2f, 800, 0.35f, 0.08f, 1.f);
        s.noise(0, 0.04f, 0.6f, 2600, 2600, 0.5f, S::Band, 0.0005f, 0.012f);
    });
    make(Sfx::HurtArmor, 0.24f, 0.7f, [](S& s) {          // plate or mail takes the blow
        s.metal(0, 0.2f, 600, 0.3f, 0.08f, 0.9f);
        s.tone(0, 0.14f, 160, 80, 0.55f, S::Sine, 0.0005f, 0.05f);
        s.noise(0, 0.08f, 0.5f, 1500, 700, 0.5f, S::Low, 0.0005f, 0.025f);
        s.crackle(0.02f, 0.12f, 4, 0.3f, 3000, 5000);
    });
    make(Sfx::HurtLight, 0.16f, 0.75f, [](S& s) {         // cloth or leather
        s.noise(0, 0.1f, 1.f, 900, 400, 0.6f, S::Low, 0.0005f, 0.035f);
        s.tone(0, 0.12f, 145, 70, 0.6f, S::Sine, 0.0005f, 0.04f);
    });
    make(Sfx::HurtHeavy, 0.24f, 0.8f, [](S& s) {
        s.tone(0, 0.2f, 100, 45, 0.9f, S::Sine, 0.0005f, 0.07f);
        s.noise(0, 0.1f, 0.7f, 1200, 500, 0.6f, S::Low, 0.0005f, 0.03f);
        s.tone(0, 0.16f, 112, 80, 0.18f, S::Saw, 0.01f, 0.06f);
    });
    make(Sfx::HeroFall, 0.8f, 0.8f, [](S& s) {            // the hero drops, gear clatters
        s.tone(0, 0.6f, 80, 34, 0.8f, S::Sine, 0.001f, 0.18f);
        s.noise(0, 0.45f, 0.6f, 600, 250, 0.5f, S::Low, 0.001f, 0.15f);
        s.metal(0.12f, 0.5f, 420, 0.14f, 0.2f, 0.7f);
        s.crackle(0.15f, 0.35f, 6, 0.3f, 2000, 4000);
    });

    // ---- Monster families ----
    make(Sfx::WetAttack, 0.24f, 0.65f, [](S& s) {         // slime: wet slap
        s.noise(0, 0.18f, 1.f, 650, 280, 0.5f, S::Low, 0.003f, 0.06f);
        s.tone(0, 0.18f, 320, 110, 0.5f, S::Sine, 0.005f, 0.07f);
    });
    make(Sfx::WetHurt, 0.16f, 0.55f, [](S& s) {
        s.tone(0, 0.14f, 520, 210, 0.5f, S::Sine, 0.002f, 0.05f);
        s.noise(0, 0.1f, 0.5f, 800, 400, 0.5f, S::Low, 0.001f, 0.03f);
    });
    make(Sfx::WetDie, 0.55f, 0.7f, [](S& s) {
        s.tone(0, 0.45f, 420, 60, 0.6f, S::Sine, 0.002f, 0.16f);
        s.noise(0, 0.4f, 0.8f, 500, 200, 0.5f, S::Low, 0.001f, 0.12f);
        for (int k = 0; k < 4; ++k) s.tone(0.1f + 0.08f * k, 0.07f, 600.f + 140.f * k, 900.f + 140.f * k, 0.18f, S::Sine, 0.002f, 0.02f);
    });
    make(Sfx::BatHurt, 0.08f, 0.4f, [](S& s) { s.tone(0, 0.07f, 3000, 2200, 0.4f, S::Square, 0.001f, 0.025f); });
    make(Sfx::BatDie, 0.36f, 0.45f, [](S& s) {
        s.tone(0, 0.26f, 2700, 900, 0.35f, S::Square, 0.001f, 0.1f);
        s.noise(0.08f, 0.07f, 0.6f, 600, 200, 0.5f, S::Band, 0.003f, 0.025f);
        s.noise(0.2f, 0.07f, 0.4f, 600, 200, 0.5f, S::Band, 0.003f, 0.025f);
    });
    make(Sfx::BoneClack, 0.16f, 0.6f, [](S& s) {          // skeleton: bone on bone
        s.tone(0, 0.05f, 950, 880, 0.5f, S::Tri, 0.0003f, 0.015f);
        s.tone(0.05f, 0.05f, 1250, 1180, 0.4f, S::Tri, 0.0003f, 0.015f);
        s.noise(0, 0.08f, 0.5f, 3000, 3000, 0.5f, S::Band, 0.0005f, 0.02f);
    });
    make(Sfx::BoneHurt, 0.16f, 0.5f, [](S& s) { s.crackle(0, 0.12f, 5, 1.f, 900, 2400); });
    make(Sfx::BoneDie, 0.7f, 0.65f, [](S& s) {            // a heap of bones
        s.crackle(0, 0.6f, 22, 1.f, 800, 3000);
        s.tone(0.35f, 0.3f, 90, 50, 0.5f, S::Sine, 0.001f, 0.08f);
    });
    make(Sfx::ClawRake, 0.22f, 0.6f, [](S& s) {           // lizard, demon: claws drawn across
        for (int k = 0; k < 3; ++k) s.noise(0.04f * k, 0.07f, 0.9f, 2600, 1800, 0.4f, S::Band, 0.003f, 0.02f);
        s.noise(0, 0.2f, 0.25f, 5000, 5000, 0.5f, S::High, 0.02f, 0.08f);
    });
    make(Sfx::FleshHurt, 0.14f, 0.6f, [](S& s) {
        s.noise(0, 0.08f, 1.f, 700, 300, 0.6f, S::Low, 0.0005f, 0.025f);
        s.tone(0, 0.1f, 180, 90, 0.5f, S::Sine, 0.0005f, 0.035f);
    });
    make(Sfx::BeastDie, 0.6f, 0.7f, [](S& s) {            // a fading growl and a fall
        s.tone(0, 0.5f, 210, 60, 0.4f, S::Saw, 0.01f, 0.16f, 0.03f, 18.f);
        s.noise(0, 0.5f, 0.5f, 600, 200, 0.5f, S::Low, 0.01f, 0.15f);
        s.tone(0.35f, 0.25f, 80, 40, 0.6f, S::Sine, 0.001f, 0.07f);
    });
    make(Sfx::TotemKnock, 0.18f, 0.6f, [](S& s) {         // shaman: wooden staff knock
        s.tone(0, 0.12f, 190, 170, 0.6f, S::Tri, 0.0005f, 0.035f);
        s.tone(0, 0.1f, 95, 85, 0.5f, S::Sine, 0.0005f, 0.04f);
        s.noise(0, 0.03f, 0.4f, 1800, 1800, 0.5f, S::Band, 0.0005f, 0.008f);
    });
    make(Sfx::Chant, 0.6f, 0.35f, [](S& s) {              // eerie two-note murmur
        s.tone(0, 0.6f, 220, 220, 0.3f, S::Square, 0.08f, 0.3f, 0.01f, 4.f);
        s.tone(0, 0.6f, 233, 233, 0.25f, S::Square, 0.08f, 0.3f, 0.01f, 4.5f);
        s.noise(0, 0.6f, 0.2f, 900, 900, 0.3f, S::Band, 0.1f, 0.3f);
    });
    make(Sfx::SpectralAttack, 0.45f, 0.5f, [](S& s) {     // wraith: a cold rush of air
        s.noise(0, 0.45f, 1.f, 700, 3200, 0.4f, S::Band, 0.14f, 0.2f);
        s.tone(0, 0.45f, 420, 620, 0.25f, S::Sine, 0.14f, 0.2f, 0.02f, 7.f);
    });
    make(Sfx::SpectralHurt, 0.24f, 0.4f, [](S& s) {
        s.tone(0, 0.22f, 720, 480, 0.35f, S::Sine, 0.005f, 0.08f, 0.02f, 9.f);
        s.noise(0, 0.15f, 0.3f, 4500, 4500, 0.5f, S::High, 0.005f, 0.05f);
    });
    make(Sfx::SpectralDie, 0.9f, 0.55f, [](S& s) {        // a wail that fades away
        s.noise(0, 0.9f, 0.8f, 2200, 300, 0.3f, S::Band, 0.05f, 0.35f);
        s.tone(0, 0.85f, 640, 150, 0.35f, S::Sine, 0.05f, 0.35f, 0.03f, 6.f);
    });
    make(Sfx::ClubSwing, 0.28f, 0.6f, [](S& s) { s.noise(0, 0.28f, 1.f, 300, 850, 0.8f, S::Band, 0.08f, 0.1f); });
    make(Sfx::OgreHurt, 0.24f, 0.7f, [](S& s) {
        s.tone(0, 0.2f, 120, 85, 0.35f, S::Saw, 0.01f, 0.07f);
        s.tone(0, 0.15f, 90, 45, 0.7f, S::Sine, 0.0005f, 0.05f);
    });
    make(Sfx::HeavyDie, 0.8f, 0.85f, [](S& s) {           // a big body hits the floor
        s.tone(0.05f, 0.7f, 64, 26, 1.f, S::Sine, 0.001f, 0.2f);
        s.noise(0.05f, 0.5f, 0.7f, 400, 150, 0.5f, S::Low, 0.001f, 0.15f);
        s.tone(0, 0.3f, 130, 80, 0.25f, S::Saw, 0.02f, 0.1f);
    });
    make(Sfx::StoneSlam, 0.45f, 0.85f, [](S& s) {         // golem: stone grinding then a slam
        s.tone(0, 0.4f, 62, 38, 0.9f, S::Sine, 0.002f, 0.14f);
        s.noise(0, 0.35f, 0.8f, 500, 250, 0.5f, S::Low, 0.002f, 0.12f);
        s.crackle(0.02f, 0.3f, 10, 0.5f, 1200, 3000);
    });
    make(Sfx::StoneHurt, 0.2f, 0.6f, [](S& s) {
        s.noise(0, 0.05f, 0.8f, 1500, 1500, 0.5f, S::Band, 0.0005f, 0.015f);
        s.crackle(0.01f, 0.15f, 7, 0.6f, 1500, 4000);
    });
    make(Sfx::StoneDie, 1.f, 0.8f, [](S& s) {             // crumbles to rubble
        s.crackle(0, 0.9f, 34, 0.9f, 800, 3500);
        s.noise(0, 0.9f, 0.6f, 350, 150, 0.5f, S::Low, 0.02f, 0.35f);
        s.tone(0.1f, 0.6f, 55, 30, 0.6f, S::Sine, 0.01f, 0.2f);
    });
    make(Sfx::BladeCut, 0.2f, 0.6f, [](S& s) {            // the Vampire Lord's thin blade
        s.noise(0, 0.08f, 1.f, 3000, 7000, 0.5f, S::Band, 0.01f, 0.025f);
        s.metal(0.03f, 0.16f, 2200, 0.15f, 0.08f, 1.f);
    });
    make(Sfx::BossDie, 1.4f, 0.9f, [](S& s) {             // long fall and rumble
        s.tone(0, 1.2f, 70, 24, 1.f, S::Sine, 0.002f, 0.4f);
        s.noise(0, 1.2f, 0.7f, 600, 120, 0.5f, S::Low, 0.01f, 0.45f);
        s.tone(0, 0.8f, 140, 70, 0.25f, S::Saw, 0.05f, 0.3f);
        s.crackle(0.2f, 0.9f, 16, 0.4f, 1000, 3000);
    });

    // ---- Boss calls ----
    make(Sfx::DragonInhale, 0.8f, 0.6f, [](S& s) {        // a deep breath drawn in before the fire
        s.noise(0, 0.8f, 1.f, 350, 1700, 0.5f, S::Band, 0.6f, 0.4f);
        s.tone(0, 0.8f, 70, 95, 0.3f, S::Saw, 0.6f, 0.4f);
    });
    make(Sfx::MagmaPulse, 1.1f, 0.85f, [](S& s) {         // low pulse as the Dragon turns to magma
        s.tone(0, 1.1f, 44, 44, 0.8f, S::Sine, 0.02f, 0.45f);
        s.tone(0, 1.1f, 46.5f, 46.5f, 0.6f, S::Sine, 0.02f, 0.45f);
        s.noise(0, 1.f, 0.5f, 250, 120, 0.5f, S::Low, 0.05f, 0.4f);
        s.crackle(0.1f, 0.8f, 14, 0.35f, 1500, 4000);
    });
    make(Sfx::QueenRage, 1.3f, 0.6f, [](S& s) {           // dissonant choir swell
        for (float f : {220.f, 233.f, 330.f, 349.f})
            s.tone(0, 1.3f, f, f * 1.01f, 0.25f, S::Saw, 0.45f, 0.5f, 0.008f, 5.f);
        s.noise(0, 1.2f, 0.25f, 1200, 1200, 0.3f, S::Band, 0.45f, 0.4f);
    });
    make(Sfx::KingHorn, 1.3f, 0.7f, [](S& s) {            // the Demon King's horn and war drum
        s.tone(0, 1.2f, 73, 73, 0.55f, S::Saw, 0.12f, 0.6f, 0.01f, 5.f);
        s.tone(0, 1.2f, 110, 110, 0.35f, S::Saw, 0.12f, 0.6f, 0.01f, 5.f);
        s.tone(0, 0.5f, 55, 30, 0.9f, S::Sine, 0.001f, 0.18f);
    });
    make(Sfx::MimicCreak, 0.24f, 0.5f, [](S& s) { s.tone(0, 0.22f, 170, 270, 0.4f, S::Square, 0.01f, 0.1f, 0.06f, 40.f); });
    make(Sfx::MimicKingCreak, 0.55f, 0.6f, [](S& s) {     // the Mimic King's double creak
        s.tone(0, 0.2f, 160, 260, 0.45f, S::Square, 0.01f, 0.09f, 0.07f, 38.f);
        s.tone(0.26f, 0.24f, 140, 280, 0.45f, S::Square, 0.01f, 0.1f, 0.07f, 34.f);
        s.metal(0.22f, 0.3f, 380, 0.15f, 0.12f, 0.7f);
    });
    make(Sfx::BloodRitual, 1.f, 0.6f, [](S& s) {          // ritual bell of the Blood Feast
        s.bell(0, 1.f, 330.f, 0.4f, 0.45f);
        s.tone(0, 1.f, 110, 110, 0.25f, S::Sine, 0.1f, 0.5f);
        s.noise(0.1f, 0.7f, 0.2f, 1500, 800, 0.4f, S::Band, 0.25f, 0.3f);
    });
    make(Sfx::AnvilClang, 0.6f, 0.7f, [](S& s) {          // the smith's hammer (and the Forge Titan)
        s.metal(0, 0.6f, 1100, 0.45f, 0.28f, 1.1f);
        s.metal(0, 0.5f, 2700, 0.15f, 0.15f, 1.f);
        s.tone(0, 0.06f, 180, 100, 0.3f, S::Sine, 0.0005f, 0.02f);
    });
    make(Sfx::SlimeKingCall, 0.8f, 0.7f, [](S& s) {       // a huge wet bloop chord
        s.tone(0, 0.7f, 160, 55, 0.6f, S::Sine, 0.01f, 0.25f);
        s.tone(0, 0.7f, 240, 82, 0.4f, S::Sine, 0.01f, 0.25f);
        s.noise(0, 0.6f, 0.5f, 400, 180, 0.5f, S::Low, 0.01f, 0.2f);
    });
    make(Sfx::BoneLordCall, 1.f, 0.7f, [](S& s) {         // bones crash and a low bell tolls
        s.crackle(0, 0.4f, 18, 1.f, 900, 3000);
        s.bell(0.1f, 0.9f, 147.f, 0.4f, 0.4f);
    });
    make(Sfx::MatriarchCall, 0.8f, 0.6f, [](S& s) {       // swamp hiss and a croak
        s.noise(0, 0.5f, 0.6f, 5000, 5000, 0.5f, S::High, 0.05f, 0.2f);
        s.tone(0.35f, 0.4f, 95, 70, 0.6f, S::Saw, 0.01f, 0.12f, 0.08f, 22.f);
    });
    make(Sfx::LichCall, 1.2f, 0.55f, [](S& s) {           // cold choir chord
        for (float f : {196.f, 233.f, 294.f}) s.tone(0, 1.2f, f, f, 0.25f, S::Tri, 0.3f, 0.5f, 0.01f, 5.f);
        s.noise(0, 1.1f, 0.3f, 3000, 900, 0.3f, S::Band, 0.3f, 0.4f);
    });
    make(Sfx::WarHorn, 1.f, 0.65f, [](S& s) {             // the Ogre Chief's war horn
        s.tone(0, 0.95f, 98, 92, 0.5f, S::Saw, 0.08f, 0.45f, 0.008f, 4.f);
        s.tone(0, 0.95f, 147, 138, 0.3f, S::Saw, 0.08f, 0.45f, 0.008f, 4.f);
    });
    make(Sfx::PitGrowl, 1.f, 0.7f, [](S& s) {             // infernal growl from below
        s.tone(0, 0.9f, 70, 48, 0.5f, S::Saw, 0.05f, 0.35f, 0.05f, 25.f);
        s.noise(0, 0.9f, 0.5f, 500, 250, 0.5f, S::Low, 0.05f, 0.35f);
        s.crackle(0.1f, 0.6f, 8, 0.3f, 1500, 3500);
    });
    make(Sfx::TotemDrum, 0.6f, 0.8f, [](S& s) {           // the Goblin Elder's totem drum, twice
        for (float t : {0.f, 0.22f}) {
            s.tone(t, 0.3f, 95, 55, 0.9f, S::Sine, 0.001f, 0.08f);
            s.noise(t, 0.06f, 0.5f, 900, 500, 0.5f, S::Low, 0.0005f, 0.02f);
        }
    });

    // ---- Rooms and Demon King ----
    make(Sfx::FireCrackle, 0.3f, 0.3f, [](S& s) { s.crackle(0, 0.25f, 5, 1.f, 1500, 5000); });
    make(Sfx::PactSeal, 1.3f, 0.65f, [](S& s) {           // a pact is sealed: dark chord over a drawn breath
        s.noise(0, 0.6f, 0.4f, 600, 2400, 0.4f, S::Band, 0.5f, 0.12f);
        for (float f : {110.f, 131.f, 156.f}) s.tone(0.45f, 0.85f, f, f, 0.3f, S::Saw, 0.01f, 0.4f, 0.005f, 3.f);
        s.tone(0.45f, 0.6f, 55, 40, 0.6f, S::Sine, 0.001f, 0.2f);
    });
    make(Sfx::AltarHum, 0.8f, 0.4f, [](S& s) {
        s.tone(0, 0.8f, 82, 82, 0.5f, S::Sine, 0.2f, 0.4f, 0.01f, 3.f);
        s.tone(0, 0.8f, 123, 123, 0.25f, S::Tri, 0.25f, 0.35f);
    });
    make(Sfx::InvasionHorn, 1.4f, 0.7f, [](S& s) {        // heroes are coming
        s.tone(0, 0.55f, 147, 147, 0.5f, S::Saw, 0.06f, 0.3f, 0.006f, 4.f);
        s.tone(0.6f, 0.8f, 196, 190, 0.5f, S::Saw, 0.06f, 0.4f, 0.006f, 4.f);
        s.tone(0, 0.4f, 55, 32, 0.8f, S::Sine, 0.001f, 0.12f);
    });
    make(Sfx::RoomFall, 1.1f, 0.7f, [](S& s) {            // a room is lost: rubble and a low toll
        s.crackle(0, 0.5f, 16, 0.7f, 800, 2800);
        s.noise(0, 0.5f, 0.5f, 400, 150, 0.5f, S::Low, 0.01f, 0.18f);
        s.bell(0.15f, 0.95f, 110.f, 0.4f, 0.4f);
    });
    make(Sfx::ThroneAlarm, 1.3f, 0.75f, [](S& s) {        // invaders at the throne: an organ stab
        for (float f : {98.f, 147.f, 196.f, 233.f, 294.f}) s.tone(0, 1.2f, f, f, 0.22f, S::Saw, 0.02f, 0.5f);
        s.tone(0, 0.6f, 49, 30, 0.8f, S::Sine, 0.001f, 0.2f);
    });
}
