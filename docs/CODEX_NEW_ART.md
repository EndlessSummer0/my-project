# Codex task: add the new art (item icons and awakened heroes)

Work on branch `claude/clever-turing-8kgrzp`. Read `CLAUDE.md` first: it explains how the art, the
manifest and `art_data.hpp` work. All game code stays in C++. Python is only for preparing pictures
(`art/tools/`). Don't change how battles play.

## Where the pictures are

The user made them with ChatGPT from these prompt files:

- `docs/Item_Art_Prompts.docx` (short copy: `art/ART_PROMPTS_ITEMS.md`): 28 item icons.
- `docs/Awakened_Art_Prompts.docx` (short copy: `art/ART_PROMPTS_AWAKENED.md`): awakened heroes
  and awakened monsters, 5 poses each.

The user puts the finished files here (create the folders if needed):

- `art/source/items/icon_<name>.png`: one item per picture, transparent background.
- `art/source/awakened/hero_<class>_awake.png`: one sheet per hero, 5 poses in a row
  (idle, attack, skill, hurt, defeated), facing right.
- `art/source/awakened/mon_<kind>_awake.png`: one sheet per monster, 5 poses in a row
  (idle, attack, special, hurt, defeated), facing left.

Use only the files that are there. If a picture is missing, the game must keep its current
picture for that slot. List the missing files at the end of your report.

## 1. Item icons

1. Write `art/tools/add_items.py`, in the same style as `add_part3.py`:
   - cut out each picture (trim the transparent edges, remove stray specks);
   - scale it so the longest side is about 64 px, like the current icons;
   - colour-reduce it to a 256-colour PNG;
   - write it to `art/game/`;
   - replace only its own `icon_*` lines in `art/game/manifest.txt`. Centre the anchor, set
     `unitsPerPixel` so that the longest side = 1.0, and set `footY` to 0, like the current icon lines.
2. 21 icons are redos of pictures the game already has (the same file name). They just replace the
   old ones.
3. 7 icons are new: `icon_katana`, `icon_lance`, `icon_spellsword`, `icon_gauntlets`,
   `icon_bone_wand`, `icon_rune_hammer`, `icon_sigil`. For each one:
   - add an `ICON_*` value at the end of the icon enum in `src/art.hpp` (before `ICON_COUNT`);
   - add its name in `Art::slot()`;
   - in `itemIcon()`: `W_KATANA` → katana, `W_LANCE` → lance, `W_SPELLSWORD` → spellsword,
     `W_FISTS` → gauntlets, `W_BONE_WAND` → bone wand, `W_RUNE_HAMMER` → rune hammer. Each
     falls back to the icon it uses today when the new picture is missing (`iconPic` returns
     nullptr);
   - in `relicIcon()`: Court Sigil (the last relic) → `ICON_SIGIL`, with the crown as the fallback.
4. Check every place that shows icons: the shop, item cards, the character sheet's equipment
   tab, the treasure and loot screens, the Blacksmith, the Demon King Vault, the consumable
   buttons in battle, and the relic on the hero screen. The icons must be sharp and centred, and
   all must be about the same size.

## 2. Awakened heroes

Today an awakened hero uses the normal pictures plus a golden glow drawn in code
(`g_heroAwakened`, `src/sprites.hpp` around line 840).

1. Write `art/tools/add_awakened.py`:
   - cut each sheet into its 5 poses;
   - line each pose up with the hero's normal picture for that pose (`hero_<cls>_idle`, the
     attack / skill / hurt pictures and `HF_DEFEATED`): the same feet height (`footY` 17), the
     same units per pixel, and the head at the same size. Use `HERO_UNITS` / `SIZE_FIX` in
     `art/tools/add_poses.py` as the guide;
   - write `hero_<cls>_awake_<pose>.png` plus the manifest lines;
   - check a contact sheet with `art/tools/contact.py` that puts each normal pose next to its
     awakened pose.
2. In `src/art.hpp`, add an awakened frame set per class, loaded **only for the class being
   played and only when `hero.awakened` is on** (like `Art::loadHeroMotion`), and freed when the
   class changes or on the menu. The user cares about low memory use.
3. In `drawHeroArt`, when `g_heroAwakened` is on and the awakened picture for that pose exists,
   draw it instead of the normal one. Keep a much softer glow, or none if the painted aura is
   enough. Poses with no awakened picture (focus, guard, the in-betweens, walking) keep the
   normal picture with the current glow. Don't make in-betweens for the awakened set.
4. The hero cards on the menu and the Hero Awakening screen may show the awakened idle picture
   for awakened heroes. Load those idle pictures only while those screens are open.

## 3. Awakened monsters

Nothing in the game uses awakened monsters yet. Prepare them, but don't load them:

- Make `add_awakened.py` also cut the monster sheets into `art/source/awakened/cut/` and print a
  contact sheet. Monster poses face left, like `mon_<kind>_attack` today.
- Don't add them to `art/game/` or `art_data.hpp` yet, so the exe doesn't grow for pictures it
  never shows. Write in your report that they are ready and waiting for a feature that uses them.

## 4. Build and checks

1. Rebuild `art_data.hpp`:
   ```bash
   g++ -std=c++17 -O2 tools/embed_art.cpp -o /tmp/embed_art
   ```
   ```bash
   /tmp/embed_art art/game art_data.hpp
   ```
2. Build the game on Linux, run `tests/game_checks.cpp` (it must print "Game checks passed"), and
   run the address and undefined-behaviour sanitizer test from `CLAUDE.md`.
3. Take screenshots with a throwaway save folder (`XDG_DATA_HOME=$(mktemp -d)`), never real saves:
   - the shop with several weapons;
   - the Samurai and Necromancer equipment tabs (new weapon icons);
   - the relic on the hero screen with Court Sigil;
   - an awakened Swordsman and Mage in battle doing idle, attack, skill and hurt;
   - the Game Over screen for an awakened hero (defeated picture).
4. Check memory: play an awakened run, go back to the menu, and start a normal run with another
   class. Memory must go back down.
5. Rebuild the Windows exe and `release/DungeonOfTheDemonQueen-windows.zip` (one exe plus
   `README.txt` with CRLF line endings, see `CLAUDE.md`). The pictures are built into the exe, so
   no new files go in the zip.
6. Update `CLAUDE.md` (the art sections) and add a line to `release/README.txt` if players will see
   a difference. Commit and push to `claude/clever-turing-8kgrzp`. Don't open a PR.

## Don't

- Don't delete or overwrite the old icons and hero pictures in `art/source/`. Keep them so the
  user can compare.
- Don't run `art/tools/build.py` (it is out of date and wipes `art/game/`).
- Don't change pictures the user didn't send.
- Don't add random rolls to battles: `checkAdventureBattleBaseline` needs normal battles to stay
  exactly the same.
