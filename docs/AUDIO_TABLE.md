# Combat and room sounds

All sounds are made in code when the game starts (`src/sfx_synth.hpp`, `src/sfx_bank.hpp`,
and the older ones in `src/audio.hpp`). There are no recordings, so every sound is original
to the game and needs no licence. Which sound belongs to whom is set in one file,
`src/sound_map.hpp`.

## How the sounds are wired

- **Old sounds stay on their old timing.** Every old `audio.play(...)` call still happens at the
  same moment and still takes one number from the game's random numbers. Only the sound it picks
  changed. Demon King battles are seeded, so this keeps every battle exactly the same.
  This was checked: the fixed Demon King test battle ends with the same numbers as before, and the
  balance and loot lines of the game checks are identical.
- **New layers use `audio.cue(...)`.** These are the crit snap, the monster's own swing, the
  monster's hurt sound, arrow whistles, boss calls, ambience and Demon King alerts. They use
  the sound system's own random numbers, so they can never change a battle.
- **Repeats are limited.** The same sound started again within 45 ms is dropped, and so is a
  4th copy at once. With all 16 voices busy, the least important one is replaced. Warnings,
  boss calls and Demon King alerts are "important" (they are never dropped for this). UI and
  ambience are the least important. Pitch varies by about ±5% and volume by up to −8% on the
  new cues, so frequent hits don't sound identical.
- **Boss calls have a gap.** A warning always sounds. An extra call on another special move
  waits at least 4 seconds, so the Lich and the Slime King, which use a special almost every
  turn, don't drown the fight.
- **Music and sound volume stay separate.** Sound effects check only the Sound volume; music
  only the Music volume.
- The newer sounds are made on a background thread at startup (about 0.1-0.15 s of work). The
  game opens no later than before (the menu doesn't use them). Memory: sound effects went from
  about 1.2 MB to about 4.9 MB.

## Old sounds: what was kept, what was replaced

| Old sound | Now |
|---|---|
| Click, Error, Coin, Pickup, Door, Unlock, LevelUp, Victory, GameOver, Encounter | Kept as they were |
| Heal, Holy, Smoke, Bubble (heals, poison, curses), Frost (Phase, Frost Lance launch), Flap, Screech, Chomp | Kept |
| Shield | Kept for the Defend button and magic shields (Still Mind, Runic Ward, Bone Ward, Mirror Sigil, Counter) |
| Smash | Kept for monsters' heavy blows |
| Roar | Kept for Berserker skills, Undying, Pact, battle start with a boss, the Dragon/Queen change |
| Fire, Zap | Kept for monster spells leaving the hand (launch) |
| Charge | Kept as the warning of normal monsters; bosses now use their own call |
| Dodge | Kept when the **hero** dodges and when the Vampire Lord slips a crit |
| Hit, Crit, Hurt, EnemyDie, Swing | Replaced by class, element and family sounds. Still in the game as a backup (a class with no entry falls back to them) |

## Heroes

"Swing" plays as the blow starts, "Impact" when it lands (same moment as the damage number). A
crit adds **CritLayer**, a short snap on top of the impact, not a second hit. A miss plays
**Whiff** (air only, no impact). Each landed hit also plays the monster's hurt sound (see families).

| Hero | Action | Trigger (code) | Sounds | Tested |
|---|---|---|---|---|
| Swordsman | Basic, Power Strike | `basicAttack`, `useSkill` → `heroHit` | SwordSwing → SwordHit (clear steel ring) | yes, 23 foes |
| Swordsman | Rally | `useSkill` | Heal (old) | yes |
| Swordsman | Blocked hit while defending | `damageHero` | ShieldBash (dry knock of wood and iron) | yes |
| Archer | Basic, Volley (each arrow), Venom Arrow | `basicAttack`, `useSkill` | BowRelease (string) → ArrowWhistle (flight) → ArrowHit (thunk) | yes |
| Berserker | Basic | `basicAttack` | AxeSwing → AxeHit (heavy, little ring) | yes |
| Berserker | Frenzy / War Cry | `useSkill` | Roar (old) + AxeSwing / Roar | yes |
| Mage | Arcane Bolt | `basicAttack` | ArcaneCast → ArcaneHit | yes |
| Mage | Fireball | `useSkill` | MageCharge (charge) → FireLaunch (as it leaves) → FireHit (burst + embers) | yes |
| Mage | Frost Lance | `useSkill` | MageCharge → Frost (old, launch) → IceHit (glassy shatter) | yes |
| Rogue | Basic, Backstab | `basicAttack`, `useSkill` | DaggerSwish → DaggerHit (short, precise) | yes |
| Rogue | Smoke Bomb | `useSkill` | Smoke (old, discreet) | yes |
| Paladin | Basic | `basicAttack` | MaceSwing → MaceHit (deep thud) + HolyHit layer (light) | yes |
| Paladin | Holy Smite | `useSkill` | Holy (old) → HolyHit + MaceHit | yes |
| Paladin | Divine Shield | `useSkill` | Holy + HolyChime (luminous bells) | yes |
| Samurai | Basic, Iaijutsu | `basicAttack`, `useSkill` | KatanaSlash (clean cut that sings) → KatanaCut; awakened 2nd cut adds KatanaCut | yes |
| Lancer | Basic, Skewer | `basicAttack`, `useSkill` | SpearThrust (straight, short) → SpearHit | yes |
| Lancer | Sweeping Lance | `useSkill` | LanceSweep (long sweep, only here) → SpearHit | yes |
| Spellblade | Basic | `basicAttack` | SwordSwing → SwordHit | yes |
| Spellblade | Arcane Edge | `useSkill` | SwordSwing → RuneHum (runic resonance) → ArcaneHit + SwordHit | yes |
| Spellblade | Runic Ward | `useSkill` | Shield + RuneHum | yes |
| Martial Artist | Basic, Palm Strike | `basicAttack`, `useSkill` | FistWhoosh → FistHit (dry body blow, no metal) | yes |
| Necromancer | Grave Touch | `basicAttack` | BoneWhisper (bone + low whisper) → DarkHit | yes |
| Necromancer | Raise Skeleton | `useSkill` | BoneRise (rumble, bones clicking together: the summon) | yes |
| Runesmith | Basic | `basicAttack` | HammerSwing → HammerHit (heavy, anvil ring) | yes |
| Runesmith | Rune Break | `useSkill` | HammerSwing → RuneHum (runes break) → HammerHit | yes |
| Runesmith | Mirror Sigil | `useSkill` | Shield + RuneHum | yes |
| Any | Bomb | `useConsumable` | Smash + Fire (old, unchanged) | by code |

**Hero hurt** (`damageHero`, when damage is taken): HurtArmor (plate and mail: Swordsman,
Paladin, Samurai, Lancer, Spellblade, Runesmith), HurtLight (cloth and leather: Archer, Mage,
Rogue, Martial Artist, Necromancer), HurtHeavy (Berserker). A blocked hit plays BlockClank (or
the Swordsman's ShieldBash) and a quieter hurt. Falling to 0 HP adds **HeroFall**, also for each
invader in the Demon King mode.

Element impacts are shared on purpose: any fire spell lands with FireHit, any ice with IceHit,
so the player learns "that sound = fire". Weapon impacts are per class.

## Monster families

Monsters share sounds by what their body is made of, so the same material sounds the same
everywhere. "Swing" plays as the monster lunges (before the hit lands), separate from the hero's hurt sound.

| Family | Monsters | Swing (basic attack) | Hurt | Death |
|---|---|---|---|---|
| Wet | Slime, Slime King | WetAttack (slap) | WetHurt | WetDie (bubbles) |
| Bat | Cave Bat | Flap (old) | BatHurt (squeak) | BatDie |
| Bone | Skeleton, Bone Lord | BoneClack | BoneHurt | BoneDie (a heap of bones) |
| Scale | Lizard, Swamp Matriarch, Red Dragon | ClawRake | FleshHurt | BeastDie (Dragon: BossDie) |
| Totem | Goblin Shaman, Great Goblin Shaman | TotemKnock (wooden staff) | FleshHurt | BeastDie |
| Spirit | Wraith, Lich | SpectralAttack (cold air) | SpectralHurt | SpectralDie (fading wail) |
| Brute | Ogre, Ogre Chief | ClubSwing | OgreHurt | HeavyDie |
| Stone | Stone Golem, Forge Titan | StoneSlam | StoneHurt | StoneDie (rubble) |
| Mimic | Mimic, Mimic King | MimicCreak | BoneHurt (wood) | HeavyDie |
| Blade | Vampire Lord | BladeCut (thin blade) | FleshHurt | BossDie |
| Demon | Demon, Pit Lord, Demon Queen, Demon King | ClawRake | FleshHurt | BeastDie / HeavyDie (Pit Lord) / BossDie (Queen, King) |

Heavy blows still use Smash or Chomp (old) at the hit. Spells cast by monsters use Fire or Zap
(old) as they leave the hand, and the hero's hurt sound when they land: launch and impact are separate.

The Goblin Shaman casts with Zap and heals with Bubble. Its basic attack is magic, so no swing
sound plays for it (the probe shows no TotemKnock for it; the Great Goblin Shaman does have one).

## Boss and mini-boss calls

| Who | Call | When it plays (code) | Heard in probe |
|---|---|---|---|
| Red Dragon | DragonInhale (deep breath in) | warning of its fire breath (`chooseIntent`), before the breath | 584x |
| Red Dragon, Magma form | MagmaPulse (low pulse) + Roar | the change at 50% HP (`Intent::Fly`) | 12x |
| Demon Queen | QueenRage (dissonant choir swell) | her change at 50% HP, and her warned blow | 405x |
| Demon King | KingHorn (horn + war drum) | arriving at the Queen's call (`demonKingArrives`), Abyss Cleave warning | 570x |
| Vampire Lord | BloodRitual (ritual bell) | Blood Feast | 441x |
| Mimic King | MimicKingCreak (double creak) | Chest Bite warning, Golden Shell | 943x |
| Slime King | SlimeKingCall | its specials (4 s gap) | 600x |
| Bone Lord | BoneLordCall (bones + low toll) | heavy blow warning | 530x |
| Swamp Matriarch | MatriarchCall (hiss + croak) | heavy blow warning (**this warning had no sound before**) | 205x |
| Lich | LichCall (cold choir) | Phase / Life Drain (4 s gap) | 489x |
| Ogre Chief | WarHorn | heavy blow warning | 321x |
| Forge Titan | AnvilClang | heavy blow warning (**had no sound before**), Harden | 1026x |
| Pit Lord | PitGrowl | its specials (4 s gap) | 35x |
| Great Goblin Shaman | TotemDrum (two drum beats) | Evil Eye Totem | 126x |

Counts are over 12 battles per boss (one per hero class), with bosses given 6x HP so the fights last.

## Rooms and Demon King

| Where | Event | Sound | Tested |
|---|---|---|---|
| Campfire room | walking near the fire | FireCrackle, louder as the hero gets closer (gone ~9 tiles away) | by code |
| Campfire / Blacksmith screens | the smith's hammer meets the anvil | AnvilClang on frame 12 of 24 ("contacto" in the animation file, 637 ms of 1429 ms); quieter on the campfire card | by code |
| Cursed altar | opening it | AltarHum (was Charge) | by code |
| Cursed altar | accepting a pact | PactSeal (dark chord; was the Holy chime) | by code |
| Demon King | invasion starts | InvasionHorn | Watch 3x, Command 3x (start + 2 more groups) |
| Demon King | next hero group enters | InvasionHorn (softer) | included above |
| Demon King | a room's defenders are beaten | RoomFall | Watch 4x, Command 2x |
| Demon King | invaders really reach the throne | ThroneAlarm, once per arrival | Watch 2x, Command 1x |

## Tests done

- **`tools/audio_probe.cpp`** (needs a display): 276 battles (12 classes × 23 monster kinds)
  with the sound log on, plus a 3-group Demon King invasion in Watch and in Command. It prints
  which sound each action really started. Every row in the tables above marked "yes" or with a
  count was seen there.
- **`tools/export_sfx.cpp <folder>`** writes all 117 sounds as WAV. Checked with numpy: no
  clipped samples, DC offset under 0.01, peaks 0.10-0.92, and every sound ends at exact silence
  (a 10 ms fade at the end, so no clicks).
- Demon King fixed battle: same result as before the audio work. Game checks: passed, balance
  and loot lines identical.

## What was not heard or checked

- **Nobody listened to these sounds.** I can't hear audio here, so everything above was checked
  in code, by the event log and by measuring the WAV files, not by ear. A listening pass on a
  real PC is still needed, especially for loudness between sounds.
- The campfire crackle, smith clang and altar sounds were checked by reading the code, not by
  the probe.
- With Music at 0, the effects are unaffected by design (separate volume), but this was also
  checked by code only.
- No licensed or recorded audio was supplied, so none is used. To swap a sound for a recording
  later, load it into `buffers[Sfx::Name]` at the end of `Audio::finishBank()` (after the made
  sounds are handed over); the call sites don't change.
