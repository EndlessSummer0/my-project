# Codex task: Demon King mode, first playable version

Paste everything below the line into Codex.

---

You are working on **Dungeon of the Demon Queen**, a C++17 + SFML 2.6.1 dungeon crawler.

**Start from the branch `claude/clever-turing-8kgrzp`**, not `main`. It has the newest code (mini-bosses, Mystery rooms, Blacksmith, Daily, Bestiary, curse levels, the newest art). Make your own branch from it.

Read `CLAUDE.md` first: it explains every file, how to build, how the art works and how to test. Then read the "Rules for every task" section at the top of `docs/CODEX_TASKS.md`. Those rules apply here too: translations, saves, tests, performance, controls and the Windows zip.

## Goal

Add a new game mode, **Demon King**: the player is the Demon King and defends a dungeon against invading heroes. The original adventure modes (Story, Endless, Daily), their saves and their balance must stay exactly as they are.

This is the **first, small, playable version**, to find out if the mode is fun. Build only what is listed under "Build now". The list under "Not yet" is for later tasks. Don't build those parts, but keep the code simple to extend toward them (data tables, stable IDs).

## Build now

1. **Menu and campaign**
   - A new "Demon King" entry on the main menu, so the mode is a new `mode` value next to `MODE_DAILY` in `src/data.hpp`.
   - Starting it creates a campaign with a starting budget of **Dungeon Points (DP)**.
   - One campaign save, in its own file (for example `demonking.txt`, next to `savegame.txt`), written the same safe way: a `.tmp` file, then rename. It must never touch the adventure save or the profile layout.

2. **The dungeon**
   - A simple dungeon: a chain of **5 room slots** from the Entrance to the **Throne room**.
   - Keep it a line, with no branching yet.
   - Room types for now:
     - **Combat**: up to 3 defenders.
     - **Trap**: deals damage to the invaders as they pass. It has a cost and can be upgraded once.
     - **Regeneration**: defenders in the next room start with +20% HP.
     - **Throne**: the Demon King plus up to 2 defenders.
   - Between invasions the player can change a room's type and choose which defenders stand in each room. Show the cost of every change. Editing is locked during an invasion.

3. **Recruiting**
   - A recruit screen that sells the **existing monsters only**, using the existing `EnemyKind` stats and art (Slime, Bat, Skeleton, Lizard, Shaman, Wraith, Ogre, Golem, Mimic, plus the Dragon and the Demon as expensive late picks).
   - Prices go in one data table, scaled by strength. Starting guide: Slime 10 DP, Skeleton 25, Ogre 75, Dragon 750. Tune them so the first defense is winnable with the starting budget.
   - Never allow a negative DP balance or a double purchase.
   - Each recruited monster is its own unit with a stable ID and its own current HP.

4. **Invasions**
   - Press "Start invasion": a party of heroes walks through the rooms in order.
   - Heroes use the **existing 12 classes** with their existing art, stats and skills.
   - The party has **1 hero at first**, and grows to 2 and then 3 as the player wins more defenses. The heroes' level grows the same way.
   - Every Combat room is a battle with the **existing battle system**. For this version, the player watches: both sides are controlled by the AI, with a speed-up button.
     - Heroes are on the left. Defenders are on the right, using the existing enemy drawing (and facing the way they do now).
     - If the battle code only supports one hero, extend it carefully to up to 3 heroes, or fight the party one hero at a time, whichever is safer for the existing modes. Explain which you chose.
   - Hero HP and status carry over from room to room. They are not reset between rooms.
   - The **Demon King** fights in the Throne room. Give him stats in a data table. For his picture, use the Demon Queen's art with a different tint for now. The real art (`demon_king.png`) will come later from the user.
   - **The defense is won** if every hero is defeated. It is **lost** if the heroes beat the Demon King.

5. **Results and economy**
   - The results screen shows each room's kills, the DP earned and how it was calculated.
   - DP is awarded **exactly once** per invasion, including after save/load.
   - Defeated defenders are not lost forever. They are "recovering" for the next invasion, or you can pay a small DP cost to heal them right away.
   - **Losing** for now: the campaign ends and the menu offers a new campaign. Record the number of defenses won as a high score in the profile, as a new line, without changing the existing lines.

6. **Screens, controls and text**
   - New screens: Dungeon (rooms and their defenders), Recruit, Invasion (battles), Results.
   - All buttons go through `layoutWidgets()` / `activate()`, so mouse, keyboard and controller all work.
   - All text goes through `T()` / `F()`, with **Spanish, Portuguese and French** added to `TR_TABLE`. The game has 4 languages, not 2.

7. **Tests**
   - Add checks to `tests/game_checks.cpp`:
     - a campaign is created
     - recruiting is blocked without DP
     - DP is awarded once
     - the save goes through a save/load round trip
     - an invasion with 1, 2 and 3 heroes finishes (no endless battle)
     - the old adventure saves still load
   - It must still print `Game checks passed`, also when built with `-fsanitize=address,undefined`.
   - Rebuild `release/DungeonOfTheDemonQueen-windows.zip` (one standalone exe + `README.txt` with CRLF).

## Rules

- **All game code stays in C++.** Same single translation unit. Put the mode in a new file such as `src/demonking.hpp`, and keep changes to the existing files small.
- **Performance matters** to the user: low memory and a smooth frame rate.
  - No new big textures.
  - No allocations every frame.
  - AI decides once per turn, not every frame.
  - Logs and history must have a size limit.
- **Art:**
  - Use only existing pictures.
  - Do not invent new sprites, and do not make placeholder pictures that look finished.
  - The user is making new monster art with ChatGPT (`art/ART_PROMPTS_4.md`). That art will be added in a later task.
  - **Do not** add 12-frame animations. Movement is done in code, like the existing monsters and the Blacksmith.
- Do not claim something works if it is not finished. At the end, write a short list:
  - what is done
  - what you could not do
  - what you would do next

## Not yet (later tasks; don't build now)

- Branching dungeons and the room editor with drag and drop
- New monster families and evolutions
- Returning heroes with memory
- Monster equipment and loot
- Random events and reputation levels
- Demon King skill trees
- The Roguelite and Persistent defeat rules
- Manual and strategic control of the defenders
- New art
