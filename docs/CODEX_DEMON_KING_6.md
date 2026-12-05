# Codex task: Demon King mode, part 6 (parties)

Paste everything below the line into Codex.

---

You are working on **Dungeon of the Demon Queen** (C++17 + SFML 2.6.1).

**Start from the branch `claude/clever-turing-8kgrzp`** (it has your parts 1-5 merged, plus fixes). Make your own branch from it.

Read `CLAUDE.md` and the "Rules for every task" section at the top of `docs/CODEX_TASKS.md` first. Parts 1-5 are in `docs/CODEX_DEMON_KING.md` and `_2.md` to `_5.md`; the mode lives in `src/demonking.hpp` and `src/king_data.hpp`.

## Goal

Until now the heroes of an invasion come **one at a time**. Part 6 makes them a **party**: they walk through the dungeon together and fight together, up to **3 heroes against up to 3 defenders** in one battle.

This part touches the battle code that Story, Endless and Daily also use, so it is only about parties. **Story, Endless and Daily must play exactly as before**, the same results for the same seed, and a test must prove it (see the tests below).

## Build now

1. **The party walks together**
   - The heroes of an invasion (1-3) move as one group on the map in `KingTravel`. Draw them in a small line, one after another.
   - The **leader** (the first hero, shown with a small crown or star in the preview) chooses the path with their personality, as now. The others follow.
   - Trap, Curse, Regeneration and Treasure rooms work on **every hero** in the party.
   - **Retreat**: a hero below 25% HP may flee alone (same personality rules as now). The rest of the party goes on. If the leader flees, the next hero becomes the leader.
   - If every hero has fled or been defeated, the invasion is won by the dungeon.

2. **Party battles**
   - Up to 3 heroes on the left, up to 3 defenders on the right (with the Demon Queen in the Throne as now).
   - **Turn order**: a fixed, simple order, decided once per round and shown on screen (a small row of portraits or icons at the top), for example ordered by SPD with the seed breaking ties. A defeated or fled fighter is skipped.
   - **Targets**:
     - Each hero picks a defender by personality (Hunter the lowest HP, Brave the strongest, Zealot the Queen if she is there, the others the defender with the highest threat).
     - Defenders pick a hero with the existing enemy AI, plus a target rule (for example the lowest HP hero, or the one who hit them last).
     - Every enemy intent now also shows **which hero** it will hit (a small marker over that hero).
   - Skills keep the effects they have now: a skill that buffs or heals the user still works on the user only. Do not change any skill numbers.
   - **Command mode**: the player picks each defender's move **and its target hero**, with mouse, keyboard and controller (arrows/D-pad cycle the targets, confirm picks).
   - Speed 1x/2x/4x and Skip (part 5) work with parties, and Skip still gives exactly the same result as watching.
   - Hit effects, damage numbers and projectiles go from the fighter who acts to the right target.
   - XP for defenders, DP, bounties and loot are given **once per hero** defeated. The history and the results screen list every hero.

3. **How to build it without breaking the other modes**
   - The battle code is built around a single `hero`. A simple way that keeps the shared code nearly unchanged: in Demon King mode, keep up to 3 hero records for the party, and **swap the acting or targeted hero into `hero`** for each action, then swap back. You may choose another way, but explain it in your final message.
   - All party code runs only when `kingActive` is true. Every change to `src/battle.hpp` / `src/screens.hpp` must be behind that check, or must provably change nothing for the other modes.

4. **Pictures and memory**
   - Right now `Art::loadHeroMotion` keeps the action poses of only one class (`motionClass`). A party needs the poses of up to **3 classes** at once. Change it to keep at most 3 classes in Demon King mode. Free them when the invasion ends and when leaving the mode. Story, Endless and Daily keep only one class, as now.
   - Measure the memory after loading a party of 3 different classes and report it in your final message. Load nothing else new.

5. **Balance**
   - A party is stronger than heroes coming one at a time. Adjust the threat and hero levels so the part 5 balance check gives about the same win rate and average invasions as before. Print both numbers in the test, before and after.

6. **Saves, text, tests, build**
   - A save made in the middle of an invasion keeps the whole party (each hero's HP, MP, status, fled or defeated) and the current battle's round. Use new keys in `demonking.txt`.
   - **Part 1-5 saves must still load**. An invasion that was saved in the middle in the old one-at-a-time way finishes as a party of the heroes still left.
   - All new text goes through `T()` / `F()`, with Spanish, Portuguese and French in `TR_TABLE` (4 languages). Check that the longest language still fits.
   - All buttons go through `layoutWidgets()` / `activate()`, so mouse, keyboard and controller work.
   - Add checks to `tests/game_checks.cpp`:
     - **Other modes unchanged**: play a few Story and Endless battles with fixed seeds and the AI. They must give the same result, turn count and final HP as the code before this part. Record the expected numbers from the old code first.
     - Party battles always finish, no defeated or fled fighter acts, and every target is alive.
     - Personality targets: each personality picks the expected defender in a fixed setup.
     - A hero who flees leaves the battle and the rest go on. The leader changes when the leader flees.
     - Rewards, bounties and loot are given once per hero.
     - Room effects hit every hero.
     - Skip gives the same result as watching for several party seeds.
     - A save in the middle of a party battle loads and finishes the same way.
     - At most 3 hero classes' poses are loaded, and they are freed after the invasion.
     - Part 1-5 saves load.
   - The tests must still print `Game checks passed`, also when built with `-fsanitize=address,undefined`.
   - **Look at every new or changed screen before you finish** (take screenshots with `tools/screenshot_test.cpp` as a guide):
     - a party walking on the map
     - a 3-against-3 battle
     - a 3-against-1 battle and a 1-against-3 battle
     - the target markers
     - Command mode choosing a target
     - the Throne fight with the Queen
     - the results screen with 3 heroes

     Check that no fighters, HP bars or text overlap, and that it all fits in all 4 languages.
   - **Rebuild the Windows exe from the new code** (see "Windows exe" in `CLAUDE.md`). Put it in `release/DungeonOfTheDemonQueen-windows.zip` with `README.txt` (CRLF). Check that the exe's date is newer than your last code change before you commit. Update the Demon King section of `release/README.txt`.

## Rules

- All game code stays in C++, in the same single translation unit. Keep the mode's code in `src/demonking.hpp` / `src/king_data.hpp` and keep changes to the shared files small.
- Low memory and a smooth frame rate matter to the user:
  - no new textures
  - no allocations every frame
  - AI and target choices are decided once per turn
  - every list has a size limit
- Use only existing pictures. No new sprites; movement is done in code.
- **Do not add features that are not on this list.** If you think something else is needed, write it in your final message as a suggestion instead.
- Do not say something works if it isn't finished. At the end, give a short list: what's done, what isn't, and what you'd do next.

## Not yet (later tasks)

- The rest of the Demon King paths (Death, Blood, Chaos), a Demon King bestiary with filters, and a Daily Demon King challenge
- The Demon King's own picture and the King fighting first in the Throne (waiting for `demon_king.png`)
- The new monster families (waiting for the art in `art/ART_PROMPTS_4.md`)
