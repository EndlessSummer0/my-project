# Codex task: Demon King mode, part 5

Paste everything below the line into Codex.

---

You are working on **Dungeon of the Demon Queen** (C++17 + SFML 2.6.1).

**Start from the branch `claude/clever-turing-8kgrzp`** (it has your parts 1-4 merged, plus fixes). Make your own branch from it.

Read `CLAUDE.md` and the "Rules for every task" section at the top of `docs/CODEX_TASKS.md` first. Parts 1-4 are in `docs/CODEX_DEMON_KING.md`, `_2.md`, `_3.md` and `_4.md`; the mode lives in `src/demonking.hpp` and `src/king_data.hpp`.

## Goal

Part 5 gives the Throne room its ruler, gives a campaign a real ending, gives the player something to spend DP on late in a campaign, and makes long campaigns quicker to play.

Everything in Story, Endless and Daily must stay exactly as it is.

## Build now

1. **The Demon Queen on her throne**
   - Right now the Throne fight uses the Queen picture tinted blue as a stand-in for the Demon King, and the Throne room on the map is empty.
   - Until the Demon King's own picture arrives, the Throne's ruler is the **Demon Queen**:
     - Use the normal Queen picture with **no blue tint**, named "Demon Queen" in battle and on the cards.
     - The player is still the Demon King (the one who commands the dungeon). Keep "Demon King" for the King's level, XP and perks.
   - **On the dungeon map**: draw the Queen small on the Throne room card, sitting or standing, with her idle breathing. Show a thin HP bar under her. When her HP is 0 she is not drawn (or is drawn dark, with "Recovering").
   - **In the Throne battle**: she fights in the Throne room as the last defender: if a hero beats every other defender there, the hero must also beat her. She has her own HP, saved between invasions like now (use the existing `kingHp` value, so old saves keep working), and it grows with the King's level. Keep her existing second form (the red "enraged" aura) and her moves.
   - **Get ready for the King**: write it so a second ruler can be added later. The Demon King fights first, then the Queen. Do this without changing the save format again. **Do not build the King fight now**: there is no picture for him yet.
   - The Queen picture is already loaded for the other modes. Load nothing new.

2. **Fixes to part 4** (only where part 4 does not already do this)
   - **Gear when a defender falls**: a defender who goes to "recovering" keeps its item. When the campaign is lost:
     - Roguelike: the Vault and all gear are lost.
     - Roguelite: items go back to the Vault.
     - Persistent: nothing is lost.
     - Show this on the defeat screen.
   - **Events**:
     - The same event never comes twice in a row.
     - An event that can't work right now is not picked. For example, Deserters with no free place for the monster, Cave-in with only one path to the Throne, or Treasure map with no Treasure room.
   - **Selling**: an item worn by a defender must be unequipped first. Ask "Sell for X DP?" before selling a Rare or better item.
   - **Loot**: only gear (weapons, armour, accessories) can drop, never potions or other consumables.

3. **Faster invasions**
   - In the invasion screen, add **Speed: 1x / 2x / 4x** (saved in `demonking.txt`) and a **Skip** button. Skip goes straight to the result of the current battle, then of the whole invasion.
   - Skip must give **exactly the same result** as watching (same seed, same AI choices). Run the battle turns without drawing them.
   - In Command mode Skip only skips to the next turn where the player must choose.
   - Add a hard turn limit so a skipped battle can never loop forever.

4. **A campaign ending**
   - A campaign is won by surviving **30 invasions** (show "Invasion 12 / 30" on the dungeon screen).
   - Invasion 30 is the **Final Assault**: 3 heroes at the top threat level, and the last one is a **Hero Champion**: an existing hero class, 3 levels higher, with a gold name and a small stat bonus. It is shown in the preview with a warning.
   - Winning shows a **Victory screen** with a campaign summary: invasions won, heroes defeated, heroes who fled, DP earned, best defender (most kills), best room (most damage), items found, King level. Give a new medal for it.
   - After the victory the player can keep playing (the streak continues, invasions get harder), or go back to the menu.
   - Old saves of a campaign past invasion 30 do not end at once: their Final Assault is the next invasion.

5. **Room upgrades**
   - Each room except the Entrance can be upgraded from level 1 to level 3 for DP, from the room menu. The cost and the exact effect are shown before buying. For example:
     - Combat: defenders in it +5% / +10% HP
     - Trap: +25% / +50% trap damage
     - Curse: the curse lasts 1 / 2 turns longer
     - Regeneration: +10% / +20% healing
     - Treasure: +25% / +50% DP from the room
     - Throne: the Queen +10% / +20% HP
   - Changing a room's type or removing it resets its level and gives back half of what the upgrades cost.
   - Show the level as 1-3 small pips on the room card.

6. **Small things**
   - **A help page** in the dungeon screen ("?" button). It is one screen, kept short, and explains DP, rooms and paths, defenders and evolutions, the Vault and gear, families, events, the defeat rules and the 30-invasion goal.
   - **A family colour** on each monster in the recruit and defenders screens: a small coloured dot or label, the same colour as the room-card synergy text.
   - **A balance check** in `tests/game_checks.cpp`: on each King difficulty, the AI plays a campaign with a fixed seed and a simple build-and-recruit plan. The test must show that the campaign can be won and that it does not end in the first few invasions. Print the win rate and the average invasions survived.

7. **Saves, text, tests, build**
   - New data goes into `demonking.txt` with new keys. **Part 1-4 saves must still load**: rooms at level 1, speed 1x, the invasion counter taken from the saved invasion number, and the Queen at her saved HP.
   - All new text goes through `T()` / `F()`, with Spanish, Portuguese and French in `TR_TABLE` (4 languages). Check that the longest language still fits.
   - All buttons go through `layoutWidgets()` / `activate()`, so mouse, keyboard and controller work.
   - Add checks to `tests/game_checks.cpp`:
     - The Throne fight has the Queen with no tint, named "Demon Queen". Her HP is saved, grows with the King's level, and the hero loses the invasion when she wins.
     - Gear rules on defeat for each of the 3 rules. No event twice in a row. Impossible events are never picked. Worn items can't be sold.
     - Skip gives the same result as a normal battle, for several seeds. Every skipped battle finishes.
     - The campaign ends at 30 with the Champion. A save past 30 gets the Final Assault next.
     - Room upgrades: cost, effect, and the refund when the type is changed or the room removed.
     - The balance check above.
     - Part 1-4 saves load.
   - The tests must still print `Game checks passed`, also when built with `-fsanitize=address,undefined`.
   - **Look at every new or changed screen before you finish** (take screenshots with `tools/screenshot_test.cpp` as a guide):
     - the map with the Queen on the Throne card
     - the Throne battle
     - the help page
     - the Victory screen
     - the room menu with upgrades
     - the speed and Skip buttons

     Check that no text overlaps, every label shows the right data, and buttons fit in all 4 languages.
   - **Rebuild the Windows exe from the new code** (see "Windows exe" in `CLAUDE.md`). Put it in `release/DungeonOfTheDemonQueen-windows.zip` with `README.txt` (CRLF). Check that the exe's date is newer than your last code change before you commit. Update the Demon King section of `release/README.txt`.

## Rules

- All game code stays in C++, in the same single translation unit. Keep the mode's code in `src/demonking.hpp` / `src/king_data.hpp` and keep changes to the shared files small.
- Low memory and a smooth frame rate matter to the user:
  - no new textures
  - no allocations every frame
  - every list has a size limit
  - keep the lower-resource-use changes working (pictures are loaded only when needed)
- Use only existing pictures. No new sprites; movement is done in code.
- Keep the battles one hero at a time, as now.
- **Do not add features that are not on this list.** If you think something else is needed, write it in your final message as a suggestion instead.
- Do not say something works if it isn't finished. At the end, give a short list: what's done, what isn't, and what you'd do next.

## Not yet (later tasks)

- The Demon King's own picture, and the King fighting first in the Throne (waiting for `demon_king.png`)
- The new monster families (waiting for the art in `art/ART_PROMPTS_4.md`)
- Parties fighting together in one battle (many against many), which gets its own part
- The rest of the Demon King paths (Death, Blood, Chaos)
- A Demon King bestiary with filters
- A Daily Demon King challenge
