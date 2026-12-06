# Codex task: Demon King mode, part 7

Paste everything below the line into Codex.

---

You are working on **Dungeon of the Demon Queen** (C++17 + SFML 2.6.1).

**Start from the branch `claude/clever-turing-8kgrzp`** (it has your parts 1-6 merged, plus fixes). Make your own branch from it.

Read `CLAUDE.md` and the "Rules for every task" section at the top of `docs/CODEX_TASKS.md` first. Parts 1-6 are in `docs/CODEX_DEMON_KING.md` and `_2.md` to `_6.md`; the mode lives in `src/demonking.hpp` and `src/king_data.hpp`.

## Goal

Part 7 gives the Demon King more ways to play (three new perk paths), a place to look up every monster and hero met in the mode (a bestiary with filters), and a reason to come back each day (a Daily Demon King challenge).

Everything in Story, Endless and Daily must stay exactly as it is.

## Build now

1. **Three new King paths: Death, Blood and Chaos**
   - Right now the King picks one of 3 paths (War, Darkness, Dominion; `KING_PATHS`, `KING_PERKS[path][tier]`) at levels 3, 6 and 9. Add **Death**, **Blood** and **Chaos**, so each tier offers 6 choices.
   - Ideas (keep the numbers about as strong as the existing perks):
     - **Death**: a defeated defender has a chance to rise again once per invasion at 30% HP; tier 2 and 3 raise the chance or the HP. A small Skeleton touch is fine (for example, an Undead family bonus counts 1 extra Undead).
     - **Blood**: defenders heal a part of the damage they deal; tier 2 and 3 raise it. The Demon Queen gets the same in the Throne.
     - **Chaos**: at the start of each invasion one random room gets a random bonus (shown in the preview); tier 2 and 3 make it stronger or give 2 rooms. Use the invasion seed, so the same campaign gives the same result.
   - The perk screen shows all 6 paths per tier without overlapping, in all 4 languages. Each perk shows exactly what it does before the player picks.
   - The new effects must work with parties (part 6), Skip and speed (part 5), and Command mode.
   - **Old saves**: perks saved as 0-2 still mean War, Darkness, Dominion. New paths use 3-5. The save must still load in the code from part 6 without crashing (an unknown path there may simply do nothing).

2. **Demon King bestiary with filters**
   - A new screen from the dungeon screen. It lists every monster the player can recruit or evolve into (including the mini-boss evolutions and the Demon Queen) and every hero class met as an invader.
   - Each entry shows the picture (already loaded ones only, or load it when shown and free it after, as the lower-resource-use rules say), name, family and family colour, base stats, recruit price, what it evolves into, and the player's own numbers from this mode: monsters recruited, kills, deaths; heroes met, defeated, fled.
   - Never seen entries show as "???" with a dark shape, like the main bestiary.
   - **Filters**: All / Monsters / Heroes, and for monsters a family filter (Beasts, Undead, Brutes, Arcane, Fiends). Sorting: by name, by price, by kills. Pages if the list does not fit.
   - The numbers are saved across campaigns in the profile (new keys), so a lost campaign does not erase them. Old profiles load with zeros.
   - Keep it separate from the Heroes mode bestiary (`profile.bestiary`); do not change that one.

3. **Daily Demon King**
   - A new button in the Demon King menu: **Daily Demon King**. Like the Heroes Daily (`dailySeed`), the seed comes from the local date, so every player gets the same challenge that day.
   - The daily sets: the start dungeon, starting DP, a fixed list of 3 monsters to recruit from at the start, one rule (Roguelike), and a fixed invasion list. It lasts **10 invasions**.
   - Score: invasions survived, heroes defeated, DP left and King level, shown as one number on the end screen, with the best daily score and tries for today (new profile keys, like `dailyBest` / `dailyTries`).
   - The daily has its own save slot (new file or new keys), so it never overwrites the player's normal campaign.
   - One try per day counts for the best score; the player may play again, but only the first try is the "official" score (show which one it was).

4. **Saves, text, tests, build**
   - New data in `demonking.txt` / the profile with new keys. **Part 1-6 saves must still load.**
   - All new text goes through `T()` / `F()`, with Spanish, Portuguese and French in `TR_TABLE` (4 languages). Check that the longest language still fits.
   - All buttons go through `layoutWidgets()` / `activate()`, so mouse, keyboard and controller work.
   - Add checks to `tests/game_checks.cpp`:
     - Each new perk does what its text says, at each tier, also in a party battle and with Skip.
     - Old perk values 0-2 load as War, Darkness, Dominion.
     - The Chaos room bonus is the same for the same seed.
     - Bestiary: counts go up when they should, "???" for unseen, every filter and sort gives the right list, numbers survive a lost campaign.
     - Daily: the same date gives the same dungeon, monsters and invasions; it ends after 10; the best score and tries are saved; it never touches the normal campaign save.
     - The part 5 balance check still gives about the same numbers with each new path picked (print them).
     - Part 1-6 saves load.
   - The tests must still print `Game checks passed`, also when built with `-fsanitize=address,undefined`.
   - **Look at every new or changed screen before you finish** (take screenshots with `tools/screenshot_test.cpp` as a guide):
     - the perk screen with 6 paths
     - the bestiary with each filter, and an unseen entry
     - the Daily Demon King start screen and end screen
     - a Chaos room bonus in the preview

     Check that no text overlaps, every label shows the right data, and buttons fit in all 4 languages.
   - **Rebuild the Windows exe from the new code** (see "Windows exe" in `CLAUDE.md`). Put it in `release/DungeonOfTheDemonQueen-windows.zip` with `README.txt` (CRLF). Check that the exe's date is newer than your last code change before you commit. Update the Demon King section of `release/README.txt`.

## Rules

- All game code stays in C++, in the same single translation unit. Keep the mode's code in `src/demonking.hpp` / `src/king_data.hpp` and keep changes to the shared files small.
- Low memory and a smooth frame rate matter to the user:
  - no new textures
  - no allocations every frame
  - the bestiary loads pictures only when shown and frees them when leaving
  - every list has a size limit
- Use only existing pictures. No new sprites; effects are done in code.
- **Do not add features that are not on this list.** If you think something else is needed, write it in your final message as a suggestion instead.
- Do not say something works if it isn't finished. At the end, give a short list: what's done, what isn't, and what you'd do next.

## Not yet (later tasks)

- The Demon King's own picture and the King fighting first in the Throne (waiting for `demon_king.png`)
- The new monster families (waiting for the art in `art/ART_PROMPTS_4.md`)
