# Dungeon of the Demon Queen

A small dungeon game written in C++ with [SFML](https://www.sfml-dev.org/). You compile only `dungeon_sfml.cpp`;
it includes the rest of the code from the `src/` folder.

This project is still in progress and will keep improving.

## Download (Windows)

The Part 7 Windows build included in this branch is in [`release/DungeonOfTheDemonQueen-windows.zip`](release/DungeonOfTheDemonQueen-windows.zip).
Unzip it and double-click `DungeonOfTheDemonQueen.exe`. It starts in full screen
(press **F11** or **Alt+Enter** to switch to a window). It is a single file: SFML, the sound library
(OpenAL) and the font are all built into it, so no DLLs are needed.

The separate local build `DungeonOfTheDemonQueen-defense28-preview-windows.zip` contains the Daily fixes, context tips and experimental Hard defense rules. To test the experiment, extract the ZIP and launch from PowerShell with `$env:DQ_HARD_DEFENSE = "28"; .\DungeonOfTheDemonQueen.exe`, then create a new Hard Demon King campaign in a disposable Windows account. The option is saved with that campaign. Use the main menu to reopen it and continue. The preview was cross-built on Linux. Opening, playing, saving, and continuing on native Windows require verification.

## How to play

- In the menu pick a **class**, a **difficulty** (Easy / Normal / Hard / Infinite Escalation), a **mode** and a starting **relic**:
  - **Story**: In new runs the map shows mini-bosses at depths **7** and **19**, the Red Dragon at **13**, and the Demon Queen at **25**. Older saves keep their route.
  - **Endless**: go as deep as you can for a high score. A boss waits every 6 depths and monsters keep getting stronger.
  - **Relics** are small starting bonuses. You unlock them with achievements.
- Start with **Swordsman, Archer, and Berserker**. Defeat the Demon Queen in **Story on Normal or higher** to unlock Mage, Rogue, and Paladin. Win **Story on Hard or higher** to unlock Samurai, Lancer, and Spellblade. Defeat the Demon Queen in **Story on Infinite Escalation** to unlock Martial Artist, Necromancer, and Runesmith. Unlocks are saved to your profile.
- Each class has two skills, a passive and **3 skill upgrades** to choose at levels 3, 6 and 9:
  - **Swordsman**: Power Strike (can stun) and Rally (heal and cure). Defend blocks 80%.
  - **Archer**: Volley (arrows at random foes) and Venom Arrow (poison). Dodges often.
  - **Berserker**: Frenzy (huge hit, costs HP) and War Cry (foes deal less damage). Rages at low HP.
  - **Mage**: Arcane Bolt, Fireball (burns, splashes) and Frost Lance (can freeze). Spells hit Magic Res, not Defense.
  - **Rogue**: Backstab (triple damage on stunned, frozen or poisoned foes) and Smoke Bomb. Attacks steal gold.
  - **Paladin**: Holy Smite (damage and healing) and Divine Shield. Holy attacks hurt undead and demons.
  - **Samurai**: Iaijutsu and Still Mind. Focus guarantees a critical hit, and physical criticals deal extra damage.
  - **Lancer**: Skewer and Sweeping Lance. Thrust through armor or sweep a group.
  - **Spellblade**: Arcane Edge and Runic Ward. Restore Mana with basic attacks and empower Arcane Edge while shielded.
  - **Martial Artist**: Attack to enter Tiger or defend to enter Crane. The stance changes Palm Strike and Flowing Counter.
  - **Necromancer**: Mark enemies to collect Bone charges, summon a skeleton, or sacrifice it for Bone Ward.
  - **Runesmith**: Build Strike and Guard runes with basic actions. Spend them to power Rune Break or Mirror Sigil.
- **Choose your path**: after each room you pick the next door on the map: Battle, **Elite** battle
  (tougher monsters with a trait, better loot), **Merchant**, **Campfire** (heal or train), **Treasure**
  (watch out for Mimics) or a **Boss**.
- **Class skills** become available on your third turn of each fight.
- **Story mini-bosses** guard area exits and award Epic gear and an attribute point. The Red Dragon and Demon Queen have their own boss rooms.
- **Mystery rooms** offer one of six encounters, from the gambling goblin to the mimic nest. A mystery door appears at depth 9 in Story and can appear in regular Endless routes.
- **Campfire blacksmiths** upgrade one equipped or bag item from Common to Rare or Rare to Epic. Upgrading improves its existing stats and uses that campfire.
- **Demon King** is a separate campaign. Select Demon King Mode on the title screen, then open the campaign. Direct defenders in Command or switch to Watch. Build traps, regeneration, curse, and treasure rooms, level and evolve defenders, and unlock King perks. The invasion preview shows the next party and its level. Invaders fight as a group when they arrive together. In Command, select a target before the defender’s action. The normal campaign and Daily Demon King use separate saves. Defeated invaders can drop gear for the 12-item Vault. Each defender can equip one item, and defenders of the same family earn room bonuses. Campaign events offer choices between invasions.
- **Cursed Altars** offer three rotating bargains from a pool of 18. Choose one or leave. Normal, Rare, Epic and Legendary tiers indicate how often new offers appear and can change the costs or rewards of existing bargains. A Legendary Dragon Covenant before depth 6 pits you against three Red Dragons for guaranteed Legendary gear. A Legendary Queen's Court before depth 12 adds a Shaman and Golem and unlocks the Court Sigil relic. Other bargains include delaying class skills for attribute points, fighting an elite reflection for Epic gear, and trading a relic's stat bonus for a boss blessing.
- **Group fights**: monsters often come in groups of 2 or 3. Click a monster or press **Tab / Q / E** to change target.
- **Every enemy shows its next move.** Defend against heavy attacks, kill healers first, freeze or stun a monster
  to cancel its attack.
- **Elements**: Fire, Frost, Poison, Arcane, Holy and Dark. The target panel shows what a monster is weak to (x1.5)
  and what it resists (x0.5).
- **Gear**: weapons, armor and rings in four rarities (Common, Rare, Epic, Legendary). Equip them on the
  character screen (**C**, tab Equipment). Sell what you don't need to the merchant.
- **Items in battle** (5): Potion (heal), Ether (restore Mana / Stamina) and Bomb (fire damage to every foe).
- New heroes start with **4 unspent attribute points** (Strength, Dexterity, Intelligence, Constitution) and gain **4 per level**.
- The game saves at the start of every room, and again (at the exact spot) when you quit to the menu or close the game. Choose **Continue** in the menu to carry on where you left.
- **Records**: 12 achievements and the high-score table.
- **Options**: language (English, Español, Português, Français), music volume, sound volume, battle speed,
  screen shake and full screen / window. Settings are saved.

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

All graphics are drawn with shapes and all sounds and music are generated by the code,
so no image or audio files are needed.

## Files

| File | What it is |
|------|------------|
| `dungeon_sfml.cpp` | Program start (`main`). It includes the files in `src/` |
| `src/util.hpp` | Constants, math, text and drawing helpers |
| `src/lang.hpp`, `src/lang_table.hpp` | Languages: `T("text")` / `F("text {0}", value)` and the translation table |
| `src/audio.hpp` | Generated sound effects and music |
| `src/data.hpp` | Classes, skills, upgrades, monsters, items, rooms, relics and achievements |
| `src/art.hpp` | Loads the painted pictures and draws them (heroes, monsters, props, icons, effects, battle backgrounds) |
| `src/sprites.hpp` | Animates the pictures; the older shape drawings are kept as a fallback |
| `src/game.hpp` | The `Game` struct (all game state) |
| `src/world.hpp` | Window, rooms, map, exploration, shop, campfire, treasure, character sheet |
| `src/battle.hpp` | Turn-based group battles, skills and enemy moves |
| `src/screens.hpp` | Input (keyboard, mouse, controller) and every screen's drawing |
| `src/persist.hpp` | Saving settings, profile (achievements, scores) and the current run |
| `font_data.hpp` | `font.otf` as a C++ byte array, so the font is built into the program |
| `tools/embed_font.cpp` | Small C++ tool that regenerates `font_data.hpp` from a font file |
| `font.otf` | Font used for in-game text (only needed if `font_data.hpp` is missing) |
| `art/game/` | The game's pictures as PNG files, plus `manifest.txt` (anchor point and size of each picture) |
| `art_data.hpp` | Every picture in `art/game/` as a C++ byte array, so the art is built into the program |
| `tools/embed_art.cpp` | Regenerates `art_data.hpp` after a picture changes: `g++ -std=c++17 tools/embed_art.cpp -o embed_art && ./embed_art art/game art_data.hpp` |
| `art/ART_PROMPTS*.md` | The prompts used to make the art |
| `release/` | Ready-to-play Windows build |
| `_command.txt` | My personal build notes |

The game writes `settings.cfg`, `profile.txt` and `savegame.txt` to `%APPDATA%\DungeonOfTheDemonQueen` on Windows
(`~/.local/share/DungeonOfTheDemonQueen` on Linux). The folder is shown at the bottom of the Options screen.
Files left next to the exe by older versions are still read, so old progress is kept.

## Building on Windows (MinGW / g++)

1. Download **SFML 2.6** (the MinGW build that matches your g++) from https://www.sfml-dev.org/download.php
   and unzip it into a folder called `SFML` next to `dungeon_sfml.cpp` (keep the `src` folder there too).
2. Add MinGW to your PATH (PowerShell):
   ```powershell
   $env:Path = "C:\Program Files\CodeBlocks\MinGW\bin;" + $env:Path
   ```
3. Compile:
   ```powershell
   g++ -std=c++17 -O2 dungeon_sfml.cpp -o Testdungeon.exe -ISFML/include -LSFML/lib -lsfml-graphics -lsfml-window -lsfml-audio -lsfml-system
   ```
4. Copy these next to `Testdungeon.exe` before running it:
   - from `SFML/bin`: `sfml-graphics-2.dll`, `sfml-window-2.dll`, `sfml-system-2.dll`,
     `sfml-audio-2.dll`, `openal32.dll` (needed for sound)
   - from your MinGW `bin`: `libstdc++-6.dll`, `libgcc_s_seh-1.dll`, `libwinpthread-1.dll`

### Fewer DLLs: static build

The SFML download also contains static libraries (the ones ending in `-s`). Linking them makes an
exe that only needs `openal32.dll` next to it:

```powershell
g++ -std=c++17 -O2 -DSFML_STATIC dungeon_sfml.cpp -o Dungeon.exe -ISFML/include -LSFML/lib -lsfml-graphics-s -lsfml-window-s -lsfml-audio-s -lsfml-system-s -lopenal32 -lFLAC -lvorbisenc -lvorbisfile -lvorbis -logg -lfreetype -lopengl32 -lwinmm -lgdi32 -static -mwindows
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
