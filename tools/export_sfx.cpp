// Usage: export_sfx <folder>. Writes every sound effect to a WAV file so levels, peaks and lengths can be checked.
#include "../src/persist.hpp"
#include <memory>
// Names of the sounds, in the order of enum class Sfx (src/audio.hpp). Update when adding sounds.
static const char* SFX_N[] = {"Click","Swing","Hit","Crit","Hurt","Dodge","Heal","LevelUp","EnemyDie","Door","Bubble","Fire","Charge","Smash","Shield","Roar","Flee","Pickup","Encounter","Victory","GameOver","Error","Frost","Zap","Flap","Screech","Coin","Holy","Smoke","Chomp","Unlock","Whoosh","SwordSwing","SwordHit","ShieldBash","AxeSwing","AxeHit","BowRelease","ArrowWhistle","ArrowHit","DaggerSwish","DaggerHit","MaceSwing","MaceHit","KatanaSlash","KatanaCut","SpearThrust","SpearHit","LanceSweep","RuneHum","FistWhoosh","FistHit","HammerSwing","HammerHit","BoneWhisper","BoneRise","MageCharge","ArcaneCast","ArcaneHit","FireLaunch","FireHit","IceHit","DarkHit","HolyHit","HolyChime","CritLayer","Whiff","BlockClank","HurtArmor","HurtLight","HurtHeavy","HeroFall","WetAttack","WetHurt","WetDie","BatHurt","BatDie","BoneClack","BoneHurt","BoneDie","ClawRake","FleshHurt","BeastDie","TotemKnock","Chant","SpectralAttack","SpectralHurt","SpectralDie","ClubSwing","OgreHurt","HeavyDie","StoneSlam","StoneHurt","StoneDie","BladeCut","BossDie","DragonInhale","MagmaPulse","QueenRage","KingHorn","MimicCreak","MimicKingCreak","BloodRitual","AnvilClang","SlimeKingCall","BoneLordCall","MatriarchCall","LichCall","WarHorn","PitGrowl","TotemDrum","FireCrackle","PactSeal","AltarHum","InvasionHorn","RoomFall","ThroneAlarm"};
static_assert(std::size(SFX_N) == static_cast<std::size_t>(Sfx::Count), "update SFX_N");
int main(int argc, char** argv) {
    static Audio a;
    sf::Clock c;
    a.init();
    std::cout << "init ms " << c.getElapsedTime().asMilliseconds() << "\n"; c.restart(); a.finishBank(); std::cout << "bank wait ms " << c.getElapsedTime().asMilliseconds() << "\n";
    size_t total = 0;
    for (int i = 0; i < (int)Sfx::Count; ++i) {
        total += a.buffers[i].getSampleCount() * 2;
        a.buffers[i].saveToFile(std::string(argv[1]) + "/" + SFX_N[i] + ".wav");
    }
    std::cout << "sfx bytes " << total << "\n";
}
