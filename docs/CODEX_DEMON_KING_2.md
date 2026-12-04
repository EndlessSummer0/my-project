# Codex task: Demon King mode, part 2

Paste everything below the line into Codex.

---

You are working on **Dungeon of the Demon Queen** (C++17 + SFML 2.6.1).

**Start from the branch `claude/clever-turing-8kgrzp`** (it has your Demon King part 1 merged, plus newer fixes). Make your own branch from it.

Read `CLAUDE.md` and the "Rules for every task" section at the top of `docs/CODEX_TASKS.md` first. The part 1 task is in `docs/CODEX_DEMON_KING.md`; the mode lives in `src/demonking.hpp` and `src/king_data.hpp`.

## Goal

Part 1 works, but the player only watches. Part 2 makes the player **play**, and gives a reason to keep going: defenders that grow, a Demon King that levels up, stronger invaders with a preview, and a choice of how losing works.

Keep the 5-room line dungeon. Branching dungeons come later. Everything in Story, Endless and Daily must stay exactly as it is.

## Build now

1. **Manual control (the most important part)**
   - Add a campaign setting "Control": **Watch** (part 1 behaviour, AI on both sides) or **Command** (the default for new campaigns).
   - In **Command** the player picks the actions of their defenders in battle:
     - Each defender's turn shows its attack and its special move (use the monster's existing abilities and intents), and the player chooses one, plus a target when it needs one.
     - The invading hero stays AI-controlled.
     - Reuse the existing battle screen, buttons and controller/keyboard input as much as possible, so the screen looks like a normal battle seen from the other side.
   - The speed button still works. The player can switch between Watch and Command at the start of any turn.
   - Both sides follow the same rules as now (no free extra turns, same damage).

2. **Defender levels and evolutions**
   - Each defender has its own **XP and level** (max 5), earned from fighting and from killing invaders. Show them on the defender list.
   - Each level gives a little more HP and ATK (keep it modest; a level-5 Slime must not beat a fresh Ogre).
   - **Evolutions** at level 5 for a DP cost, using monsters that already have art:
     - Slime → Slime King
     - Skeleton → Bone Lord
     - Lizard → Swamp Matriarch
     - Wraith → Lich
     - Ogre → Ogre Chief
     - Golem → Forge Titan
     - Demon → Pit Lord
   - Show the stat change and the cost before the player confirms. The unit keeps its ID, level history and room after it evolves. Evolved units stay level 5.

3. **The Demon King grows**
   - The Demon King earns XP from every won defense and has levels (max 10). Each level gives a little HP and ATK.
   - At levels 3, 6 and 9 the player picks one of 3 **specialization** perks (one choice per tier, saved):
     - **War**: more ATK, a heavy strike
     - **Darkness**: curses and magic damage
     - **Dominion**: buffs the defenders in the Throne room
   - Keep it small: 3 perks per specialization (one per tier), 9 in total. Show what each does before choosing.
   - In Command mode the Demon King is controlled by the player too.

4. **Threat and next-invasion preview**
   - A **Threat** level rises with won defenses: Unknown → Local threat → Feared → National threat → World calamity. Show it on the dungeon screen.
   - Higher threat brings stronger invaders: higher level, better gear (use the existing item rolls), sometimes 2 heroes who arrive together as a party, one after the other in the same room. Grow invader **skill**, not only HP: higher threat heroes use potions and their skills more cleverly.
   - Before each invasion, show a **preview**: class, level and party size of the next invaders. Then the player can prepare.
   - Rewards grow with threat, but repeated easy wins must not be the best way to farm DP.

5. **Two new room types**
   - **Curse room** (35 DP): the invader gets a curse that lasts for the rest of the invasion (−15% ATK or −15% DEF, picked at random each time). It has no defenders.
   - **Treasure room** (50 DP): the invader stops to loot it, which heals the defenders of the next room by 30%. If the invader is beaten in the next room, the player gets bonus DP. It has no defenders.
   - Make sure no layout makes the invasion impossible to lose or impossible to win (for example, no unbeatable trap chains: the dungeon must always have at least one Combat room or the Throne with a defender, and traps must not kill a full-HP hero alone).

6. **How losing works** (picked when a new campaign is created, can't be changed later in that campaign)
   - **Roguelike**: losing ends the campaign (part 1 behaviour).
   - **Roguelite**: losing ends the campaign, but a **permanent bonus** carries over to new campaigns: +10 starting DP per 3 defenses won in your best campaign, max +100. Show clearly what is kept.
   - **Persistent**: losing costs 30% of your DP (never below 0) and every defender goes to "recovering", but the campaign goes on with the same dungeon and threat level −1. Make sure the player can never get stuck with no way to win (if DP and defenders are too low, give a small emergency budget).
   - Ask for confirmation before anything that deletes a campaign.

7. **Saves, text, tests, build**
   - Add the new data to `demonking.txt`. Add new lines with their own keys; part 1 saves must still load (missing values get sensible defaults: Command control, Roguelike, level 1).
   - All new text through `T()` / `F()` with Spanish, Portuguese and French in `TR_TABLE` (4 languages).
   - All buttons through `layoutWidgets()` / `activate()`, so mouse, keyboard and controller work.
   - Add checks to `tests/game_checks.cpp`: Command mode can win and lose, XP and evolution, the Demon King level and perk choices, the threat level, each defeat rule (with save/load), the new rooms, and loading a part 1 save. It must still print `Game checks passed`, also built with `-fsanitize=address,undefined`.
   - **Rebuild the Windows exe from the new code** (see "Windows exe" in `CLAUDE.md`) and put it in `release/DungeonOfTheDemonQueen-windows.zip` with `README.txt` (CRLF). Last time an old exe was committed by mistake: check the date and size of the exe inside the zip before you commit. Add a short Demon King section to `release/README.txt`.

## Rules

- All game code stays in C++, in the same single translation unit. Keep the mode's code in `src/demonking.hpp` / `src/king_data.hpp` and keep changes to the shared files small.
- Low memory and a smooth frame rate matter to the user: no new big textures, no allocations every frame, AI decides once per turn.
- Use only existing pictures. No new sprites and no 12-frame animations; movement is done in code. The user's new monster art (`art/ART_PROMPTS_4.md`) will be added in a later task.
- Do not say something works if it isn't finished. At the end, give a short list: what's done, what isn't, and what you'd do next.

## Not yet (later tasks)

- Branching dungeons and a drag-and-drop editor
- The new monster families (waiting for the art)
- Heroes who come back and remember
- Loot for monsters, random events
- The rest of the Demon King specializations (Death, Blood, Chaos)
