# Delve or Defend

*(formerly Dungeon of the Demon Queen)*

A 2D dungeon game in C++ with [SFML](https://www.sfml-dev.org/), with two ways to play:

- **Heroes Mode (Delve):** pick a hero, choose your path through a dungeon of rooms and fight
  turn-based battles against groups of monsters, mini-bosses, the Red Dragon and the Demon Queen.
- **Demon King Mode (Defend):** be the villain. Build a dungeon, recruit monsters and defend
  the Demon Queen's throne against waves of hero parties for a 30-invasion campaign.

The project is still growing and keeps improving.

## Download (Windows)

**[Download Delve or Defend for Windows (ZIP)](release/DelveOrDefend-windows.zip)**

Unzip it and double-click `DelveOrDefend.exe`. It starts in full screen with no black bars
(press **F11** or **Alt+Enter** for a window). It is a single file: SFML, the sound library,
the font and all the art are built in, so no DLLs or extra files are needed.

Saves are kept in `%APPDATA%\DungeonOfTheDemonQueen` (the old folder name, so older saves carry over).

## What's new

- **New name:** Delve or Defend.
- **Demon King campaigns** end with a victory screen after invasion 30. You can keep playing,
  start a new campaign or go back to the menu. There are **3 save slots**: a new campaign
  never deletes an old one, and you can delete a slot yourself.
- **Combat sounds** for every hero (sword, bow, axe, daggers, mace, katana, spear, fists, hammer,
  bone magic), every element, every monster family and a call of its own for every boss and
  mini-boss. The campfire crackles, the smith's hammer rings, and Demon King invasions have
  a horn, a room-lost toll and a throne alarm.
- **New music:** exploring, cursed altars, a warm theme for rests and shops, the Demon Queen
  (fiercer in her second phase), and a Demon King theme that grows from planning to invasion
  to the throne fight, without ever restarting. After a battle, the exploring music carries on.
- **Mercenaries and the Bar:** at campfires (Heroes Mode, Normal and above) you can hire another
  hero for gold. Win a run with one to open the Bar: one room where the mercenaries you know
  sit, a bartender (man or woman) with rumours, a drink to buy and a chat, talks that grow with
  affinity, and a stash for items you carry into the next run.
- **Skins:** the Grand Hall costume for all 12 heroes, and a new look for 16 monsters and bosses
  (cosmetic, unlocked by wins or kills, on or off on the Skins screen).
- **Secret Heroes gallery:** seven new heroes are shown as silhouettes; they are not playable yet.
- **Demon King:** eight defenders can awaken (the Bat evolves into the Vampire Lord), and Hard
  campaigns can use Infinite Escalation.
- **Redesigned rooms:** every zone has its own look and every room type its own furniture
  (shelves at the merchant, benches and the smith's corner at the campfire, a niche for
  treasure, a great arch for bosses, ritual marks for cursed altars), with the way between
  the doors always clear. Before/after pictures: [`docs/room_shots/`](docs/room_shots/).

## Heroes Mode

- **12 heroes.** Swordsman, Archer and Berserker are open from the start. Win Story on Normal
  to unlock Mage, Rogue and Paladin; on Hard for Samurai, Lancer and Spellblade; and on Hard
  Curse 5 or Infinite Escalation for Martial Artist, Necromancer and Runesmith.
  Each hero has 2 skills (ready from the third turn of a fight), a perk tree and attribute
  points to spend every level.
- **Modes:** Story (mini-bosses, the Red Dragon and the Demon Queen, who calls the Demon King
  at half health), Endless, and a **Daily challenge** where everyone gets the same dungeon and
  hero that day.
- **Difficulties:** Easy, Normal, Hard, **Hard Curse 1-10** (each adds a rule and +15% score)
  and Infinite Escalation. Each opens with a Story win on the one before.
- **Choose your path** on the map: battles, elites, cursed elites, merchants, campfires with a
  blacksmith, treasure (beware Mimics), mystery rooms, cursed altars with bargains, and bosses.
- **Every enemy shows its next move.** Defend against heavy hits, kill healers first, freeze
  or stun to cancel attacks. Elements (Fire, Frost, Poison, Arcane, Holy, Dark) have weaknesses
  and resistances.
- **Gear** in four rarities, relics, potions, ethers and bombs.
- **Hero Awakening:** curse wins earn blessing points to awaken heroes (stronger stats, awakened
  skills and perks, golden glow) and to buy permanent upgrades.
- **Curse balance and Veteran Trial:** new Hard Story runs start with 2 unspent attribute points
  on Curse 5-10; lower curses and other modes keep 4. Veteran Trial is optional for awakened heroes
  from Curse 3. Enemies gain strength after the Dragon, rising with depth and curse tier. Its
  awakened Slime King raises a temporary 20% HP ward at half health, and the
  awakened Lich telegraphs a one-action weakening hex on its first Phase. Existing saves keep their rules.
- **Records:** 60 achievements, high scores, a bestiary with tactics, and build guides for
  every hero (normal and awakened).

## Demon King Mode

- Spend Dungeon Points to build rooms (combat, traps, regeneration, curse, treasure) on a
  12-room grid with branching paths, and recruit monsters to defend them.
- Heroes invade in parties of up to 3, in several groups per invasion later on, each with
  its own personality. Some flee and come back with a bounty.
- **Command** each defender's move yourself, or **Watch** the AI fight (1x/2x/4x speed).
- Defenders level up and evolve into mini-bosses; the Demon King gains perks on six paths.
  Loot goes to a Vault, families give room bonuses, and events offer choices between invasions.
- The Demon Queen rules the throne with the Demon King at her side.
- Defeat rules (Roguelike, Roguelite, Persistent), a Final Assault at invasion 30, and a
  Daily Demon King.

### Controls

| | Keyboard / mouse | Controller (Xbox layout) |
|---|---|---|
| Move | WASD / ZQSD / arrows, or click the floor | Left stick or d-pad |
| Choose / confirm | Mouse, arrows + Enter | D-pad + **A** |
| Back / pause | Esc | **B** / Start |
| Battle actions | 1 - 6 | D-pad + **A** |
| Change target | Tab, Q, E or click a monster | **LB / RB** |
| Potion (exploring) / Defend (battle) | H / 4 | **X** |
| Character sheet / Items (battle) | C or I / 5 | **Y** |
| Character sheet tabs | click the tab | **LB / RB** |
| Drop an item | Delete / right-click | |
| Mute / full screen | M / F11 or Alt+Enter | |

PlayStation controllers work on Windows through Steam or DS4Windows (they then act like an Xbox controller).


## Files

| File | What it is |
|------|------------|
| `dungeon_sfml.cpp` | Program start. It includes everything in `src/` (one file to compile) |
| `src/util.hpp` | Constants, maths, text and drawing helpers |
| `src/lang.hpp`, `src/lang_table.hpp` | Languages (English, Español, Português, Français) |
| `src/data.hpp` | Heroes, skills, perks, monsters, items, rooms, relics, achievements |
| `src/game.hpp` | The `Game` struct and the main loop |
| `src/world.hpp`, `src/room_decor.hpp` | Window, rooms and their decoration, map, exploration, shop, campfire |
| `src/battle.hpp` | Turn-based group battles, skills and enemy AI |
| `src/screens.hpp`, `src/heroes_menu.hpp` | Input and drawing for every screen, the Heroes Mode menus |
| `src/demonking.hpp`, `src/king_data.hpp` | Demon King Mode |
| `src/persist.hpp` | Settings, profile and saves |
| `src/audio.hpp`, `src/sfx_synth.hpp`, `src/sfx_bank.hpp`, `src/sound_map.hpp`, `src/music_synth.hpp` | Sound effects and music, all made in code |
| `src/art.hpp`, `src/sprites.hpp`, `src/motion.hpp` | Loading and animating the painted art |
| `art_data.hpp`, `font_data.hpp` | The art and font built into the program |
| `art/` | The art (`art/game/`), its source sheets, prompts and preparation scripts |
| `tests/`, `tools/` | Automated checks, playthrough, screenshot, audio and music tests (not in the player zip) |
| `docs/` | Notes: sounds and music (`AUDIO_TABLE.md`), rooms (`ROOMS.md`), Demon King plans and more |
| `release/` | The ready-to-play Windows zip |

Music and sound effects are composed and synthesized in the code; there are no audio files
or licensed sounds.

## Building on Windows (MinGW / g++)

1. Download **SFML 2.6** (the MinGW build that matches your g++) from https://www.sfml-dev.org/download.php
   and unzip it into a folder called `SFML` next to `dungeon_sfml.cpp` (keep the `src` folder there too).
2. Add MinGW to your PATH (PowerShell):
   ```powershell
   $env:Path = "C:\Program Files\CodeBlocks\MinGW\bin;" + $env:Path
   ```
3. Compile:
   ```powershell
   g++ -std=c++17 -O2 dungeon_sfml.cpp -o DelveOrDefend.exe -ISFML/include -LSFML/lib -lsfml-graphics -lsfml-window -lsfml-audio -lsfml-system
   ```
4. Copy these next to `DelveOrDefend.exe` before running it:
   - from `SFML/bin`: `sfml-graphics-2.dll`, `sfml-window-2.dll`, `sfml-system-2.dll`,
     `sfml-audio-2.dll`, `openal32.dll` (needed for sound)
   - from your MinGW `bin`: `libstdc++-6.dll`, `libgcc_s_seh-1.dll`, `libwinpthread-1.dll`

### Fewer DLLs: static build

The SFML download also contains static libraries (the ones ending in `-s`). Linking them makes an
exe that only needs `openal32.dll` next to it:

```powershell
g++ -std=c++17 -O2 -DSFML_STATIC dungeon_sfml.cpp -o DelveOrDefend.exe -ISFML/include -LSFML/lib -lsfml-graphics-s -lsfml-window-s -lsfml-audio-s -lsfml-system-s -lopenal32 -lFLAC -lvorbisenc -lvorbisfile -lvorbis -logg -lfreetype -lopengl32 -lwinmm -lgdi32 -static -mwindows
```

`-mwindows` hides the black console window. The exe in `release/` was built the same way,
but with OpenAL also compiled in statically, so it needs no DLLs at all.

## Building on Linux / macOS

```bash
g++ -std=c++17 -O2 dungeon_sfml.cpp -o dungeon -lsfml-graphics -lsfml-window -lsfml-audio -lsfml-system
./dungeon
```

The SFML library, `.dll` and `.exe` files are not stored in this repo (see `.gitignore`);
the Windows build is shipped as a zip in `release/`.
