# Codex task: Demon King mode, part 3

Paste everything below the line into Codex.

---

You are working on **Dungeon of the Demon Queen** (C++17 + SFML 2.6.1).

**Start from the branch `claude/clever-turing-8kgrzp`** (it has your parts 1 and 2 merged, plus fixes and the new painted battle backgrounds). Make your own branch from it.

Read `CLAUDE.md` and the "Rules for every task" section at the top of `docs/CODEX_TASKS.md` first. Parts 1 and 2 are in `docs/CODEX_DEMON_KING.md` and `docs/CODEX_DEMON_KING_2.md`; the mode lives in `src/demonking.hpp` and `src/king_data.hpp`.

## Goal

The player can now command defenders and grow them. Part 3 gives the dungeon **real choices**: rooms that branch, heroes with different personalities who pick different paths, heroes who escape and come back, and a history of past invasions.

Everything in Story, Endless and Daily must stay exactly as it is.

## Build now

1. **Branching dungeon**
   - Replace the fixed 5-room line with a small map of rooms, laid out on a grid (about 4 columns x 3 rows, so at most 12 rooms). The Entrance is on the left, the Throne on the right.
   - Rooms connect to their neighbours. Between invasions the player can **build a new room** next to an existing one (DP cost grows with the number of rooms), **remove** a room, and **change its type** like now.
   - Start a new campaign with the same 5 rooms in a line as now, so the early game stays the same.
   - Check every layout before it is saved:
     - the Entrance must reach the Throne
     - every room must be reachable
     - removing a room that would cut the path is not allowed, with a clear message
   - Paths may split and join again. Heroes never walk back into a room they have already cleared, so they can't loop forever.
   - The editor works with mouse, keyboard and controller: arrow keys/D-pad move a cursor over the grid, and a button opens the room menu (build, type, defenders, remove). Drag and drop is not needed.
   - Show the connections as lines between rooms, and the cost of every action.
   - The invasion screen (`KingTravel`) shows the hero moving across the map along the path they choose.

2. **Hero personalities**
   - Each invader gets one personality, shown in the invasion preview: **Brave** (picks the room with the most defenders), **Greedy** (goes for Treasure rooms), **Cautious** (avoids Trap and Curse rooms and uses potions earlier), **Hunter** (goes for the weakest defenders, i.e. the lowest total HP), **Zealot** (heads straight for the Throne by the shortest path).
   - At each split the hero picks a room by personality, with a little randomness from the invasion seed (the same seed always gives the same choice, so tests are repeatable).
   - **Retreat**: a hero who drops below 25% HP outside the Throne room may flee instead of going on (Cautious more often, Brave and Zealot never). A fled hero counts as a won defense but gives less DP than a defeated one.

3. **Returning heroes with memory**
   - A hero who **flees** or **beats the Demon King** gets a name (from a small list per class, translated where needed) and is remembered.
   - Remembered heroes can come back in a later invasion, 1-2 levels higher, marked "Returning" in the preview.
   - They remember the room that hurt them most: they avoid that room if they can, or come back with a counter (for example a Cautious archer who fled from a Trap room avoids traps; a hero beaten by a Curse room brings 1 extra potion).
   - Keep at most **8** remembered heroes. Drop the oldest first.
   - A remembered hero who is finally defeated gives a **bounty** (bonus DP shown on the results screen) and is removed from the list.

4. **Invasion history**
   - A new screen from the dungeon screen: the last **20** invasions, newest first. Each line shows: invasion number, heroes (class, level, name if remembered, personality), the path they took, result (defeated, fled, won), DP earned, and which room did the most damage.
   - Cap the list at 20 entries in memory and in the save.

5. **Small fixes from part 2**
   - The Demon King's battles happen in the Throne room with the Throne background; other rooms use the Crypt background. Give each room type its own area background instead, using the existing ones (for example: Combat = Cellar or Catacombs, Trap = Forge, Curse = Crypt, Treasure = Dragon's Lair, Regeneration = Swamp, Throne = Throne of Ash). Only the current area's background is loaded (`Art::bgPic`), so this costs no extra memory. Keep it that way.
   - The defenders screen (`KingManage`) shows the unit list in the middle of an empty screen. Show the selected unit's picture, level, XP to next level, HP, ATK and room on the left side.

6. **Saves, text, tests, build**
   - Add the new data to `demonking.txt` with new keys. **Part 1 and part 2 saves must still load**: an old 5-room line becomes the same 5 rooms in a row on the grid, with no remembered heroes and an empty history.
   - All new text through `T()` / `F()` with Spanish, Portuguese and French in `TR_TABLE` (4 languages). Check that the longest language still fits on buttons and cards.
   - All buttons through `layoutWidgets()` / `activate()`, so mouse, keyboard and controller work.
   - Add checks to `tests/game_checks.cpp`:
     - layout checks (a disconnected room is refused, removing a needed room is refused)
     - each personality picks the expected room on a fixed layout
     - a hero never enters the same room twice, and every invasion finishes
     - retreat happens and gives less DP
     - a remembered hero comes back and the bounty is paid once
     - the history keeps only 20 entries
     - part 1 and part 2 saves load
   - It must still print `Game checks passed`, also built with `-fsanitize=address,undefined`.
   - **Look at every new screen before you finish** (render it, or take a screenshot with `tools/screenshot_test.cpp` as a guide) and check that no text overlaps and that every label shows the right data. In part 2 the perk screen showed the War perks under all three path names, and the tests did not catch it.
   - **Rebuild the Windows exe from the new code** (see "Windows exe" in `CLAUDE.md`) and put it in `release/DungeonOfTheDemonQueen-windows.zip` with `README.txt` (CRLF). Both times so far the committed exe was built from older code: check that the exe's date is newer than your last code change before you commit. Update the Demon King section of `release/README.txt`.

## Rules

- All game code stays in C++, in the same single translation unit. Keep the mode's code in `src/demonking.hpp` / `src/king_data.hpp` and keep changes to the shared files small.
- Low memory and a smooth frame rate matter to the user: no new big textures, no allocations every frame, path choices and AI decided once per room or turn, and every list has a size limit.
- Use only existing pictures. No new sprites and no 12-frame animations; movement is done in code. The user's new monster art (`art/ART_PROMPTS_4.md`) will be added in a later task.
- Keep the battles one hero at a time, as now.
- Do not say something works if it isn't finished. At the end, give a short list: what's done, what isn't, and what you'd do next.

## Not yet (later tasks)

- Loot from heroes, and equipment for defenders
- Random events between invasions
- Monster family synergies, and a Demon King mode bestiary with filters
- The new monster families (waiting for the art)
- Parties fighting together in one battle (many against many)
- The rest of the Demon King specializations (Death, Blood, Chaos)
