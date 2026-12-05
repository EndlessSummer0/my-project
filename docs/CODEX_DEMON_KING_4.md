# Codex task: Demon King mode, part 4

Paste everything below the line into Codex.

---

You are working on **Dungeon of the Demon Queen** (C++17 + SFML 2.6.1).

**Start from the branch `claude/clever-turing-8kgrzp`** (it has your parts 1-3 and the lower-resource-use changes merged, plus a small fix). Make your own branch from it.

Read `CLAUDE.md` and the "Rules for every task" section at the top of `docs/CODEX_TASKS.md` first. Parts 1-3 are in `docs/CODEX_DEMON_KING.md`, `_2.md` and `_3.md`; the mode lives in `src/demonking.hpp` and `src/king_data.hpp`.

## Goal

Part 3 gave the dungeon real choices. Part 4 makes each campaign feel **different from the last one**: loot taken from heroes and gear for your monsters, random events between invasions, and bonuses for building rooms with monsters that belong together.

Everything in Story, Endless and Daily must stay exactly as it is.

## Build now

1. **Loot from heroes and gear for defenders**
   - A defeated hero sometimes drops one item from their gear (use the existing item types, rarities and rolls; higher threat means better drops). A hero who flees drops nothing.
   - Items go into a **Vault** (max 12 items; when it's full the player must sell or throw one away before taking a new one).
   - Each defender has **one gear slot**. Equipping an item gives the defender a small part of the item's stats (keep it modest: an Epic item must not make a Slime beat an Ogre). Show the stat change before confirming.
   - Gear stays on the defender when it evolves. When a defender is removed, its item goes back to the Vault.
   - Items can be sold for DP (Common 5, Rare 15, Epic 40, Legendary 100).
   - Use the existing item icons (`itemIcon()`) and item cards. No new pictures.

2. **Random events between invasions**
   - After the results screen, about 1 time in 3, an event appears with 2 or 3 choices. Use the invasion seed, so the same campaign gives the same events (tests stay repeatable).
   - At least 8 events, for example:
     - **Wandering merchant**: buy one item for DP.
     - **Deserters**: a monster asks to join for free, or you take a small DP fee instead.
     - **Plague**: all defenders start the next invasion at 80% HP, or pay DP to avoid it.
     - **Festival in the village**: the next invasion has 1 fewer hero, but gives less DP.
     - **Spy caught**: see the next 3 invasion previews, or sell the spy for DP.
     - **Cave-in**: one room can't be used next invasion, or pay DP to clear it now.
     - **Dark ritual**: the Demon King gains XP, but a random defender goes to "recovering".
     - **Treasure map**: the next Greedy hero is sure to come, with a bigger bounty.
   - Every choice shows exactly what it does before the player picks. No event can leave the player with no way to win (respect the Persistent-rule emergency budget).

3. **Family synergies**
   - Give each recruitable monster a family: **Beasts** (Bat, Lizard), **Undead** (Skeleton, Wraith), **Brutes** (Ogre, Golem), **Arcane** (Shaman, Slime), **Fiends** (Demon, Mimic, Dragon). Evolved monsters keep their base monster's family.
   - 2 or more defenders of the same family in one room give that room a small bonus, for example Undead +10% HP, Beasts +10% speed or evasion, Brutes +10% DEF, Arcane +10% magic damage, Fiends +10% ATK. 3 of the same family give a bit more.
   - Show the active synergy on the room card and in the room menu.

4. **Better history and small fixes**
   - The Invasion History shows only **one invasion per page**. Show **5 per page**, each as a compact line (heroes, path, result, DP, worst room), so the 20 entries fit in 4 pages.
   - The adventure menu lost the relic icon on the Relic button. Put it back.
   - The Results screen lists all 12 rooms, including empty plots and rooms where nothing happened. Show only rooms the heroes entered.
   - The empty-plot screen (build a room) is blank apart from the Build button. Show what building costs and what the new room will connect to.

5. **Saves, text, tests, build**
   - Add the new data to `demonking.txt` with new keys. **Part 1, 2 and 3 saves must still load** (no items, an empty Vault, no pending event).
   - All new text through `T()` / `F()` with Spanish, Portuguese and French in `TR_TABLE` (4 languages). Check that the longest language still fits.
   - All buttons through `layoutWidgets()` / `activate()`, so mouse, keyboard and controller work.
   - Add checks to `tests/game_checks.cpp`:
     - loot drops, the Vault limit of 12, equipping, unequipping and selling (DP paid once)
     - gear survives evolution and save/load
     - every event can be chosen, does what it says, and can't leave the campaign unwinnable
     - each family synergy is applied, and only in its own room
     - the history pages
     - part 1, 2 and 3 saves load
   - It must still print `Game checks passed`, also built with `-fsanitize=address,undefined`.
   - **Look at every new or changed screen before you finish** (take screenshots with `tools/screenshot_test.cpp` as a guide) and check that no text overlaps, every label shows the right data, and buttons fit in all 4 languages.
   - **Rebuild the Windows exe from the new code** (see "Windows exe" in `CLAUDE.md`) and put it in `release/DungeonOfTheDemonQueen-windows.zip` with `README.txt` (CRLF). Check that the exe's date is newer than your last code change before you commit. Update the Demon King section of `release/README.txt`.

## Rules

- All game code stays in C++, in the same single translation unit. Keep the mode's code in `src/demonking.hpp` / `src/king_data.hpp` and keep changes to the shared files small.
- Low memory and a smooth frame rate matter to the user: no new big textures, no allocations every frame, every list has a size limit, and keep your lower-resource-use changes working (pictures loaded only when needed).
- Use only existing pictures. No new sprites; movement is done in code. The user's new monster art (`art/ART_PROMPTS_4.md`) and `demon_king.png` will be added in a later task.
- Keep the battles one hero at a time, as now.
- If you build anything that is not in this list (like the new title menu and achievements last time), say so clearly at the end, so the user knows.
- Do not say something works if it isn't finished. At the end, give a short list: what's done, what isn't, and what you'd do next.

## Not yet (later tasks)

- The new monster families and the Demon King's own picture (waiting for the art)
- Parties fighting together in one battle (many against many)
- The rest of the Demon King specializations (Death, Blood, Chaos)
- A Demon King mode bestiary with filters
