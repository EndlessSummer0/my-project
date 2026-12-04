# Tasks for Codex: Dungeon of the Demon Queen

Read `CLAUDE.md` first. It explains the files, how to build, and the rules below.

## Rules for every task

- **All game code stays in C++17 + SFML 2.6.1.** Everything is one translation unit: `dungeon_sfml.cpp` includes `src/persist.hpp`, which pulls in the rest.
- **Translations.** Every new on-screen text goes through `T("...")` or `F("... {0}", v)`. Add a matching line at the top of `TR_TABLE` in `src/lang_table.hpp` with Spanish, Portuguese and French. Keep the `{0}` placeholders. Check that the longest language still fits on screen.
- **Saves.**
  - Anything a run needs after a reload goes in `saveRun()` / `loadRun()` in `src/persist.hpp`. Add a new line with its own key.
  - Don't change the layout of existing lines; old saves must still load.
  - Rooms are built from seeded random numbers (`runSeed`, depth, node type), so a reloaded room looks the same. Use the same seeding for anything random inside a room.
  - If a room has a "used" state (like a campfire or altar), restore it in `restoreRoom()`.
- **Tests.** Add a `check...` function in `tests/game_checks.cpp` for each feature and call it from `main()`. The test program must still print `Game checks passed`. Also run it once built with `-fsanitize=address,undefined` (`ASAN_OPTIONS=detect_leaks=0`).
- **Performance.** The user cares about low memory and smooth frame rate.
  - No per-frame allocations in hot loops.
  - Never animate text outline thickness. It leaks font textures.
- **Windows build.** After the work, rebuild `release/DungeonOfTheDemonQueen-windows.zip`: one standalone exe plus `README.txt` with CRLF line endings. See "Windows exe" in `CLAUDE.md`. Don't skip this step.
- **Controls.** New buttons go in `layoutWidgets()` and `activate(id)` in `src/screens.hpp`, so the mouse, keyboard and controller all work.

---

## Task 1: A boss at the end of every area

**Why:** the only bosses are the Red Dragon (depth 6) and the Demon Queen (depth 12). The middle of a run needs more big moments.

**What to build:**

- A **mini-boss** on the depth just before each area changes, in Story mode only. Areas come from `DEPTHS[]` / `themeForDepth()` in `src/world.hpp`.
  - **Don't** replace the Dragon (6) or the Queen (12).
  - **Don't** put a mini-boss on depth 5 or 11. Those offer the rest/shop/altar before the real bosses.
  - Use the last depth of an area when it isn't 5, 6, 11 or 12. If an area has no free depth, skip it.
- Suggested mini-bosses, each a bigger, recoloured version of an existing monster (no new art needed):

  | Area | Mini-boss | Based on | Idea |
  |---|---|---|---|
  | Mossy Cellar | Slime King | Slime | Splits into 2 small slimes at 50% HP |
  | Bone Catacombs | Bone Lord | Skeleton | Raises a Skeleton every 3 turns |
  | Swamp Den | Swamp Matriarch | Lizard | Poisons on every hit; telegraphed big bite |
  | Haunted Crypt | Lich | Wraith | Phases every other turn; drains mana |
  | Ogre Hall | Ogre Chief | Ogre | Enrages at 50% HP (+30% attack) |
  | Golem Forge | Forge Titan | Golem | Hardens; weak spot opens after a Quake |
  | Hellgate | Pit Lord | Demon | Summons one Demon at 50% HP |

- **How to add them:**
  - Add new `EnemyKind` values after `Mimic` and update `ENEMY_KINDS`, `ENEMIES[]` and `BESTIARY_NOTES[]` in `src/data.hpp`.
    - The new Bestiary page in Records loops over `ENEMY_KINDS`, so each new kind needs a short funny note there, translated.
    - Profile saves store `bestiary` counts by index. Only append new kinds at the end.
  - Set `boss = true` so the boss is fought alone and the player can't flee.
  - **Drawing:** reuse the base monster's picture. In `drawEnemyArt` / `drawEnemySprite` (`src/sprites.hpp`), map the new kind to the base kind's picture, draw it about 1.5x bigger, and add a colour tint plus a glow.
  - **Map:** in `genOptions()` (`src/world.hpp`), offer only `NodeType::Boss` on those depths. The room code picks the boss from the depth, so keep the Dragon and Queen logic working.
  - **Reward:** one Epic item, gold, and +1 attribute point, similar to the Dragon's hoard in `finishBattle()` (`src/battle.hpp`).
  - **Curse levels:** the curse rule "Bosses have 25% more HP" (`cursed(CU_BOSS_HP)` in `makeEnemy`) uses `st.boss`, so it applies to the new bosses automatically.
- **Tests:**
  - Each mini-boss spawns on its depth with a fixed seed.
  - It can't be fled from.
  - Winning gives the reward.
  - A save made in the boss room reloads into the same boss.

---

## Task 2: Mystery rooms ("?" events)

**Why:** short stories with choices make each run feel different, and they need no art.

**What to build:**

- A new `NodeType::Mystery`, appended at the end of the enum after `Cursed`.
  - Bump `NODE_TYPES` and add a `NODE_NAMES` / `NODE_DESCS` entry ("Mystery" / "Something strange. Make a choice.").
  - Show a "?" icon on the map, drawn with shapes or text. No picture is needed; `nodePic` returning null is fine.
  - Map weight: about 12, from depth 2 on, in `genOptions()`.
- In the room, a glowing sign or prop sits in the middle. Walking to it opens a new `State::Event` screen (see how `State::Altar` works).
  - The screen shows a title, 2–4 lines of story, and 2–3 choice buttons.
  - After a choice, show the result text and a "Continue" button. The room then counts as used.
- **Events.** Pick one per room from the room's seeded random numbers, so a reload shows the same event. Make 6–8 to start:
  1. **Trapped adventurer.** "Help" starts a small fight; winning gives a Rare item. "Leave" does nothing.
  2. **Strange fountain.** "Drink" gives a 60% chance to heal 50% HP, otherwise lose 15% max HP for the rest of this area. "Leave" does nothing.
  3. **Gambling goblin.** "Bet 30 gold" gives a 50% chance to win 80 gold. "Bet everything" is double or nothing. "Walk away" does nothing.
  4. **Old shrine.** "Pray" gives +1 to a random attribute. "Smash it" gives 60 gold and starts the next fight with a curse (−10% attack for that fight).
  5. **Lost merchant.** Swap your worst item for a random item of the next rarity up.
  6. **Mimic nest.** Three chests. One is a Mimic (fight), one has gold, one has a potion.
- Put the event data in a table in `src/data.hpp` (title, text, choices). Keep the effects in one function in `src/world.hpp`.
- **Saving:** store the event id and whether it was used in the `room` line handling (`saveRun` / `restoreRoom`).
- **Tests:**
  - Every event can be opened and every choice applied without crashing.
  - Gold and HP never go below 0.
  - The same seed gives the same event after a reload.
  - The used state survives a reload.

---

## Task 3: Blacksmith at the campfire

**Why:** late in a run there is often nothing to spend gold on.

**What to build:**

- The campfire screen (`drawRest()` in `src/screens.hpp`, `restChoice()` in `src/world.hpp`) has two choices: rest and train. Add a third: **Blacksmith**.
- **Blacksmith** opens a list of the hero's equipped items and bag items.
  - Pick one to raise it **one rarity**: Common → Rare → Epic. Legendary can't be upgraded, and Epic → Legendary isn't allowed.
  - Price: about `itemValue(item) * 1.5`, rounded. Show the price on each row.
  - Use `cursedPrice()`, so the curse rule "Shop prices are 20% higher" also applies here.
- **Upgrading:**
  - Keep the item's slot, kind and name style.
  - Re-roll its stats with `genItem(slot, newRarity, depth, hero.cls)`, but keep the item kind. Or scale its existing stats by the rarity step; either is fine. It must never get worse.
  - Call the same code as equipping, so hero stats update.
- Using the Blacksmith **uses up the campfire**, like resting or training. One choice per campfire.
- The left/right or up/down keys and the controller must work in the list.
- **Tests:**
  - Upgrading takes the right gold.
  - Rarity goes up by one.
  - Legendary and Epic can't be upgraded.
  - Not enough gold plays the error sound and changes nothing.
  - The campfire is marked used and stays used after a reload.

---

## Already done (don't redo)

- **Tasks 1-3 above.** Story is now 17 depths: mini-boss 4, Dragon 8, mini-boss 12, Queen 16 (`areaGuardian`). Keep at least 3 normal rooms between any two boss fights.

- **Curse levels** (`CURSE_DESCS`, `cursed()`, `profile.curseUnlocked`).
- **Bestiary** (`profile.bestiary`, `drawBestiary()`).
- **Cursed Elite rooms.**
- **The run summary** on the end screen.
- **Daily challenge** (`MODE_DAILY`, `dailySeed()`, `dailyClass()`). New rooms and events must use the room seeding so Daily runs stay the same for everyone.
