# Delve or Defend (formerly Dungeon of the Demon Queen): handoff notes

Read this first when continuing work in a new chat. (Claude Code loads `CLAUDE.md` automatically.)

## What the game is

- A 2D dungeon crawler in **C++17 + SFML 2.6.1**.
- **Exploring**: you walk around a top-down room. Touching a monster group starts a battle.
- **Battles**: turn based, side view, up to 3 monsters at a time. Every enemy shows its next move ("intents").
- **12 classes**: Swordsman, Archer, Berserker (start unlocked); Mage, Rogue, Paladin (win Story on Normal+); Samurai, Lancer, Spellblade (Hard+); Martial Artist, Necromancer, Runesmith (a Story win on Hard, Curse 5 = `LATE_CLASS_CURSE`, or on Infinite Escalation, which opens only after a Hard Curse 10 win). Unlocks use `profile.bestStoryWin`.
  - Each has 2 skills. Skills unlock on the third player turn of a fight (`FIRST_SKILL_TURN`). Locked skill buttons show "wait N" (turns left), not the turn number.
  - After every level-up the player gets attribute points to spend.
  - Each class has a perk tree.
- **12 monsters**: Slime, Bat, Skeleton, Lizard, Shaman, Wraith, Ogre, Golem, Dragon, Demon, Queen, Mimic. Elite monsters exist too.
- **Story mode** (changed by Codex in part 7): new runs have a boss every 6 depths (`BOSS_SPACING` 6): mini-boss 6, Red Dragon 12, mini-boss 18, Demon Queen 24, so 5 normal rooms sit between bosses. Saves made before keep the old 4-depth route (`legacyHeroRoute`, run save key `heroRoute`); use `bossSpacing()`, `dragonDepth()`, `queenDepth()` and `lateGuardianDepth()`, never fixed numbers. The 17-entry `DEPTHS` table is stretched over the longer run with `storyPoolDepth()`, and monster strength still follows the old 12-depth curve. Heroes start with 4 attribute points and get 4 per level. Endless keeps a boss every `bossSpacing()` depths after the Queen.
- **New bosses (Claude, from the user's `docs/Jefes_Ficha_V3.pdf` and 25 poses in `art/source/bosses/`)**: `EnemyKind` gained `VampireLord, GoblinElder, MimicKing, DemonKing` (appended, `ENEMY_KINDS` 23; bases Skeleton, Shaman, Mimic, Demon). Pools in `areaGuardian`: Great Goblin Shaman joins the early pool; Vampire Lord and Mimic King the late one; on the late depth the Shaman always comes as a follower (`spawnMobs`, `guardianPartner()`). Fixed AI patterns in `chooseBossIntent`. Vampire: Blood Feast (Drain, cd 5) starts Blade Shadow (`Enemy::shadowHits` = 3 hero actions, counted in `battleAction`): any crit on him deals 0 and shows "CRIT DODGED" (`heroHit`, returns 0 so on-hit effects skip). Against a Rogue it also sets `hero.critCurseTurns` 3: crit chance x0.75 and no opening bonus. The Rogue's opening Stab and Shadowstep give +`ROGUE_OPENING_CRIT` 30% crit chance (no sure crit, as the user asked). Red Dragon at 50%: Magma form (heals 20%, +20% ATK/DEF/RES, no more flying dodge; moves Slag Drill / Magma Breath). Demon Queen at 50% HP or less: `demonKingArrives` checks after the party acts and at round end, independent of Ascend. The King restores her to full HP and halves damage she takes while he lives. He waits for a free place if the court is full. Demon King mode: the King stands next to the Queen on the throne (60% of her HP, 85% ATK, full HP each throne fight, kingBattleIds 0) and has his own bestiary row. `kingRecords` from 19-kind profiles are migrated on load. Art: `art/tools/add_bosses.py` writes `mon_<name>` + `_attack/_special/_hurt/_defeated` (`vampire_lord`, `goblin_elder`, `mimic_king`, `demon_king`) and `mon_dragon_magma_idle` + poses. Pose sets are indexed by enemy kind, plus `MAGMA_POSES` (`MP_IDLE` only for that extra set); draw code asks `g_art.foePosePic(kind, alt, pose)`. `monsterActionPose(intent, kind)` maps the Vampire's feast to his special picture and the Mimic King's / Demon King's warned blows to their attack pictures.
- **Endless mode.** Difficulties: Easy, Normal, Hard, Infinite Escalation (enemies scale with kills).
- **The run**: a map of rooms where you choose your path (battle, elite, merchant, campfire, treasure, boss, cursed altar, cursed elites).
  - **Cursed Elites** (`NodeType::Cursed`, depth 4+, rare): every monster is elite and +30% HP / +15% ATK (`curseEnemy`). Clearing the room gives a Legendary item and opens a Cursed Altar (`openCursedAltar`, also rebuilt on reload).
- **Curse levels** (Hard + Story only, `CURSE_DESCS`, `MAX_CURSE` 10): winning Story on Hard at curse N unlocks N+1 (`profile.curseUnlocked`). The Difficulty button steps Hard → Hard, Curse 1 → ... Each level adds one rule on top of the lower ones (`cursed(rule)`), and the score gets +15% per level. Saved as `curse` in the profile and run save; `scoreCurse` holds each high score's level.
- **Hero builds**: the fourth page of Records (`recPage` 3, `drawBuildTips`, `BUILD_TIPS` in `screens.hpp`): for each class, the attributes to raise (`ATTR_SHORT`) and a short tip. Tips must fit 4 lines in all 4 languages; check with a screenshot.
- **Bestiary**: a second page of Records (`recPage`, `drawBestiary`). `profile.bestiary` counts kills per `EnemyKind` (saved as `bestiary`). Monsters never killed show as "???". Only append new kinds at the end.
- **Daily challenge** (`MODE_DAILY` = mode 2): Story rules on Normal, no relic, no curse. The seed (`dailySeed`) and hero (`dailyClass`, any of the 12, even locked) come from the local date, so everyone gets the same run that day. `profile.dailyDay/dailyBest/dailyTries` (profile line `daily`), run save line `daily`. `returnToMenu` puts back the player's own difficulty and relic. No server: players compare end-screen scores.
- **Heroes Mode menu** (Claude, `src/heroes_menu.hpp`, included at the end of `screens.hpp`): `heroStep` = `HS_HUB` (Start Campaign, Continue, Hero Awakening, Achievements, Options, Records, Main Menu, Exit) → `HS_MODE` (Story/Infinite/Daily; Daily skips the next step) → `HS_DIFF` (14 choices via `diffChoice()`: Easy, Normal, Hard, Hard Curse 1-10, Escalation; `difficultyOpen` chains them: each needs a Story win on the one before; Escalation needs `curseCleared >= 10`, but stays open for old profiles with `bestStoryWin >= 3` or `ACH_ESCALATION`) → `HS_HERO` (2x6 cards, panel with Awakened toggle, relic, Start Run; Secret Heroes / Skins buttons only show "Coming soon!" until the user explains them). `HS_AWAKEN` / `HS_UPGRADE` are the awakening and upgrade shops. Widget ids `W_HH_*` 3020-3093.
- **Blessing points / Awakening / Upgrades**: a Story win on Hard with curse c ≥ 1 gives `blessingReward(score, c)` (`profile.blessing`, `blessingEarned`, `curseCleared`). `AWAKEN_COST` 300 sets a bit in `profile.awakened`; an awakened hero (`hero.awakened`, run save line `awakened`) gets +`AWAKEN_ATTR_BONUS` 3 to each attribute, `AWAKEN_DAMAGE` x1.2 and skill cooldowns −1 (min 1), plus a golden glow (`g_heroAwakened`). Each skill also has an awakened version (`aw` in `useSkill`, texts in `AWAKEN_SKILLS[cls][2]`, shown on the awakening screen and the hero tip): e.g. Power Strike always stuns, Fireball burns everyone, Iaijutsu cuts twice. Only `aw` paths add RNG calls, so normal battles stay the same. At levels 3/6/9 an awakened hero picks the normal perk, then one of 2 awakened perks (`AWAKE_PERKS[cls][tier][2]`, choice in `hero.aperk`, run save line `aperk`; `perkAwake` marks the second pick on the perk screen; an old save with none picked opens the choice from `updateExploring`). Option 0 is a stat perk, option 1 changes play; 21 kinds `AwakePerk` (stats, regen, start shield, lifesteal, skills +15%, one skill +30%, one skill cooldown −1, skills cost 30% less, +30% under 30% HP, first hit +50%, basic attacks +25%, thorns 20%, heal 8% on kills, crits +30%, skills a turn sooner). Hooks: `deriveStats`, round regen, `startBattle`, `heroHit`, `damageHero` (thorns), `onFoeDeath`, `firstSkillTurn()`, and `skillCost(i)` / `skillCooldown(i)`, which every cost/cooldown read must use. No RNG. Shown on the perk screen and the Skills tab. `profile.upgrades` / `awakeUpgrades` (max `UPGRADE_MAX` 5 / `AWAKEN_UPGRADE_MAX` 10 per attribute, `upgradeCost`) are added in `newRun` to `hero.attr`, never to `CLASSES` (Demon King invaders use that table). None of this applies in Daily or Demon King mode. Art prompts for real awakened pictures (heroes and all 23 monsters + Magma form, 5 poses each): `docs/Awakened_Art_Prompts.docx` (made with the docx npm package); `art/ART_PROMPTS_AWAKENED.md` (also Demon King ideas, not built).
- **Achievements**: `ACH_COUNT` 60 (`static_assert`), `profile.ach` and `kingMedals` are 64-bit (`1ull <<`). 12 class-boss ones (`killAchievements`), per-difficulty wins, curse 1/3/5/7/10, new bosses, awakening and more. 24 `KING_MEDALS`. Medals screen shows 6 per page (`medalPage`). Records: `REC_PAGES` 9 (4 bestiary pages with `BESTIARY_TACTICS`, 2 build pages with `BUILD_GUIDES`, 2 awakened build pages with `AWAKE_BUILDS` / `drawAwakeBuilds`: attributes, the suggested awakened perk per tier and a guide; 6 cards each); long texts use `drawWrappedFit`.
- **Monster attack effects**: `mon_<kind>_fx` pictures (`art/tools/add_attack_fx.py`, from `art/source/revision_visual/`), loaded with the poses as `MP_FX`; `foePictureFx` shows them (`FxKind::Picture`), with no RNG so battles stay the same.
- **Codex tasks** (`docs/CODEX_TASKS.md`), done by Codex:
  - **Mini-bosses** (`EnemyKind` after Mimic, `miniBoss()`): Story/Daily has one on depth 4 (Slime King, Bone Lord, Swamp Matriarch or Lich) and depth 12 (Ogre Chief, Forge Titan or Pit Lord), picked by `areaGuardian(depth, runSeed)`. Each pool is tuned to the same strength. Each has its own painting (`mon_slime_king` ... `mon_pit_lord`, painted facing left and shown as painted); without one, `drawEnemyArt` falls back to the base monster, 1.42x bigger and tinted.
  - **Mystery rooms** (`NodeType::Mystery`, `State::Mystery`, `MYSTERIES`); depth 11 always offers one in Story.
  - **Blacksmith** at the campfire (`State::Blacksmith`, `smithUpgrade`). Picture `prop_blacksmith` (`drawBlacksmithArt`) on the campfire's third card and the Blacksmith screen. He swings the hammer with the user's painted animation `smith_0`..`smith_21` (24 steps at 15 fps, made by `art/tools/add_smith_anim.py` from `art/source/part3/blacksmith_anim_sheet.webp`, about 3 MB of textures); without those frames the still picture strikes in code (squash, blade flash, sparks). The Mystery map icon is `map_mystery`.
- **Demon King mode** (`MODE_DEMON_KING` = mode 3, by Codex from `docs/CODEX_DEMON_KING.md`): the player defends a 5-room dungeon (Combat/Trap/Regeneration/Throne) with recruited monsters, paid with Dungeon Points; invaders (1-3 heroes, one at a time) fight with the normal battle system, AI on both sides. Part 2 (`docs/CODEX_DEMON_KING_2.md`, Codex) added Command control (the player picks each defender's move; Watch = AI), defender XP/levels and evolutions into the mini-bosses, King levels with War/Darkness/Dominion perks at 3/6/9 (`KING_PERKS[path][tier]`), threat levels with an invasion preview, Curse and Treasure rooms, and the Roguelike/Roguelite/Persistent defeat rules (`KingRule`). Part 3 (`_3.md`) added a 12-room grid with branching paths (`king.built` bitmask, `kingLayoutValid`), hero personalities (`kingPickRoom`), retreats, returning heroes (`king.memory`, max 8) with bounties, and Invasion History (max 20). Codex also added a title screen with Heroes Mode / Demon King Mode (`frontMenu`), 5 new adventure achievements, Demon King medals (`profile.kingMedals`, `KING_MEDALS`) and a King difficulty. Its lower-resource-use change frees the Blacksmith frames outside the campfire, the background and hero poses on the menu, redraws the light map at 30 fps at quarter size, and caps at 60 fps (30 when the window is not focused) when VSync is off or the screen is faster than 85 Hz. Parts 4-7 are done by Codex: loot and a Vault, events and family synergies (`_4.md`); the Demon Queen on the throne, a 30-invasion campaign with a Final Assault, room upgrades, Skip and 1x/2x/4x speed (`_5.md`); heroes as a party, up to 3 against 3 (`_6.md`, `king.grouped`, `partyFighters`, swapped into `hero`); Death/Blood/Chaos paths, a Demon King bestiary (`profile.kingRecords`) and a Daily Demon King (`_7.md`, own save `demonking-daily.txt`). Codex's notes: `docs/CODEX_PART_7_HANDOFF.md` and `docs/CODEX_DEFENSE_28_HANDOFF.md` (an opt-in Hard balance test turned on with the `DQ_HARD_DEFENSE=28` setting; first-time tips, `settings.contextTips`). Only the art part is left (the Demon King picture and the new monster families). Later (Claude): an invasion sends several hero groups one after another (`kingGroupsFor`: 2 from invasion 6, 3 from 12, 4 from 20, 5 from 28, 6 in the final; Daily keeps 1). `king.group` (run save line `kingGroup`), `nextKingGroup` starts the next group from the entrance; defenders get `KING_GROUP_REST` 50% HP back and fallen ones stand up. Only group 0 has the returning hero and the Final Assault champion (`kingChampion`). Regeneration heals each hero 40% on the first visit (`KING_REGEN_HEAL`) and still buffs the next room's defenders; invader potions heal 20% (`KING_POTION_HEAL`, defense28 keeps 12%) and party heroes spend the turn drinking (`kingStartPotions`). Bench with the smart plan: Easy 14/16, Normal 8/16, Hard 1/16 (before 16/12/14); with the Demon King beside the Queen on the throne it is Easy 16/16, Normal 12/16, Hard 3/16. Code in `src/demonking.hpp` and `src/king_data.hpp`; `kingActive` routes input, drawing and update to it. Own save file `demonking.txt`; best streak is the profile line `demonKingBest`. The Demon Queen rules the throne; the painted Demon King (`mon_demon_king`) now fights at her side (see New bosses).
- **Mercenaries and the bar (Claude, Heroes Mode only)**: `src/merc_data.hpp` (data, affinity table, all talk texts in 4 languages), `src/mercenary.hpp` (logic and screens). At a campfire, `mercOffer()` (seed + depth hash, never `rng`; 40% of fires) offers one of the other 11 heroes; `hireMerc()` costs `50 + 10*depth` gold, up to `MERC_MAX` 2, only in Story/Infinite on Normal or above (`mercEnabled()`). `Game::mercs[]` (`Merc`: class, hp, down, cd) are saved in the run line `mercs`; stats come from `mercStats()` (class table + level, plus affinity bonuses). In battle `mercsAct()` runs after the hero's action (basic hit, a skill every 3rd round), and `damageHero` hands 30% of enemy hits to a living mercenary (`damageMerc`); both only touch `rng` when a mercenary is alive, so normal runs are unchanged. Resting stands them up (`mercsRest`). `finishRun(true)` calls `mercsWin()`: +2 affinity each and the first time `profile.barUnlocked` opens "The Bar" (`HS_BAR`, `drawTavern`). Affinity has 5 levels (`MERC_LEVEL_POINTS`); each opens a talk, reading a new talk gives +1 point. Profile lines `mercPoints`, `mercTalks`, `mercMet`, `bar`. Placeholder art (the heroes' idle pictures); the stash, gear upgrade and awakening at level 5 are not built yet. Design and next steps: `docs/DESIGN_SECRET_HEROES_AND_BAR.md`. Test: `checkMercenaries` in `tests/game_checks.cpp`.
- **Game Over** shows the hero's painted defeated picture (`HF_DEFEATED`). Exploration rooms have torches only on the top wall.
- **Run summary** on the Game Over / Victory screen: `hero.stats` (`RunStats`: time, damage dealt/taken, biggest hit, gold, potions, rooms, best item). Saved in the `stats` and `bestItem` lines.
- **Extras**: relics, achievements, an Options screen, and saving.
- **Options**: language (EN/ES/PT/FR), music and sound volume, battle speed, screen shake, fullscreen.
- **Input**: keyboard, mouse and controller.

- **Demon King save slots and lobby (Claude)**: 3 slots, `KING_SLOT_FILES` (`demonking.txt` = slot 1, so old saves appear there; `demonking-2.txt`, `demonking-3.txt`); `kingSlot`, `kingFileName()`, `isKingSaveFile` (safe rename in `writeFile`). `openKing()` reads summaries with `readKingSlots()` (never touches `king`) and shows `State::KingStart` if any slot is used: slot cards `W_KING_SLOT`+i (open with `openKingSlot`, or start a new campaign in an empty one), `W_KING_SLOT_DELETE`+i (press twice, `kingDeleteArm`; also removes a copy next to the exe), `W_KING_NEW_CAMPAIGN` (first free slot). `startKingInSlot(slot, inherit)` sets `kingNewSlot`; the slot switches only on the difficulty Confirm. Results `W_KING_NEW` (after a loss or the Final Assault victory) uses a free slot, else replaces the current one. A fallen Roguelite that passes its Vault to a campaign in another slot has its own Vault emptied on disk (no item copies). Victory screen: Main menu / New campaign / Keep playing. `continueKing()` resumes the invasion, Results or Dungeon. Room menu shows places used/free and why a defender can't go in; recruit shows DP left and the target room. `loadKing` caps per-room kills/fled at `KING_MAX_ROOM_KILLS` (6 groups x 3); the old cap of 3 lost kills on reload with several hero groups.
- **Altar cards** show You lose / You gain / Lasts (`lasts[]` in the altar drawing, from the real rules).
- **Release zip**: rebuilt from source commit 61a3d4f (Queen+King, Curse V4, tavern levels, interface). Not run on Windows yet.
- **Beginner interface (Codex)**: `src/ui_glossary.hpp` underlines localized terms in focused battle skill help, perk choices and item stats. The first-time highlights use additional bits in `profile.seenTips` and respect `settings.contextTips`. Highlights expire, disappear when you leave the panel, and do not consume an action. Reproduce the localized screenshots with `tools/ui_shots.cpp <output-directory> <language-index>` (0 EN, 1 ES, 2 PT, 3 FR), under Xvfb with a disposable `XDG_DATA_HOME`.
- **Tests**: `tools/playthrough_test.cpp` plays Story Normal to the first boss and a 4-group Demon King invasion, saving, rebuilding the `Game` and reloading at every room; prints "Playthrough passed". `tools/render_benchmark.cpp` (link `-lGL`) prints frame-time percentiles, RSS, an estimate of texture MiB and per-layer timings; `DQ_RENDER_SOAK=1` adds the enter/exit memory soak.

## Working with the user

- They play on **Windows**. Always ship a **Windows .exe** at `release/DelveOrDefend-windows.zip` (the game was renamed from Dungeon of the Demon Queen; the user shares this zip on Discord). The zip holds `DelveOrDefend.exe` and `README.txt` with CRLF line endings. The save folder keeps its old name `DungeonOfTheDemonQueen` so saves carry over; don't rename it.
- The exe must be **one standalone file**, with no DLLs. SFML, OpenAL, the font and all art are built in.
- It must run **fullscreen with no black bars**.
- **All game code stays in C++.** The Python scripts in `art/tools/` are only used to prepare the pictures.
- They write short, informal English. Reply in simple, plain English and avoid jargon.
- They make the art with **ChatGPT** from prompts I write. See `art/ART_PROMPTS.md` and `art/ART_PROMPTS_2.md`.
  - Ask for PNG files with a **transparent background, no text and no frames**.
  - **Pictures sent mid-turn are not saved to disk**, so ask them to send those again in a new message.
- Git:
  - Work on branch `claude/clever-turing-8kgrzp`.
  - Push there; nothing is merged to main yet.
  - Don't open a PR unless they ask.
- They care about **low memory use and smooth frame rate**.

## Files

| File | What it is |
|---|---|
| `dungeon_sfml.cpp` | Entry point. It includes `src/persist.hpp`, which pulls in all the other files (one translation unit). |
| `src/util.hpp` | Constants: TILE 40, MAP 20x9, WIN 800x520 game units, HUD_H 160, STAGE_SCALE 3. Also RNG, colours, shape and text helpers, `g_flash` / `g_alpha`, and the `textWidth` cache. |
| `src/lang.hpp`, `src/lang_table.hpp` | `T("text")` and `F("text {0}", v)`. New strings need a manual EN→ES/PT/FR entry in `TR_TABLE`. |
| `src/data.hpp` | Classes, skills, perks, items, monsters (`EnemyKind`), themes (`THEMES[9]`), node types, relics and achievements. |
| `src/art.hpp` | Loads the embedded pictures into `g_art` and provides `drawPic()` / `drawIcon()`. It has a white-flash shader, plus `itemIcon()` and `relicIcon()`. |
| `src/motion.hpp` | 12-key-pose motion curves for hero skills and enemy actions. |
| `src/sprites.hpp` | `drawEnemyArt` / `drawHeroArt` animate the pictures. The old shape drawings are kept as a fallback. |
| `src/game.hpp` | The `Game` struct and the main loop, including frame pacing (VSync probe, otherwise a 120 fps cap). |
| `src/world.hpp` | Window, rooms, map, exploration, shop, rest, treasure and character sheet. |
| `src/battle.hpp` | Battles, skills and enemy AI. |
| `src/screens.hpp` | Input and drawing for every screen. |
| `src/persist.hpp` | Settings, profile and the run save. |
| `font_data.hpp` | The embedded font (from `tools/embed_font.cpp`). |
| `art_data.hpp`, `art_data_1..3.hpp` | Embedded pictures. `art_data.hpp` is the small table plus `#include`s; the data is in `art_data_N.hpp` (each under 30 MB of text, because GitHub refuses files over 100 MB). Made by `tools/embed_art.cpp` from `art/game/` and the manifest, which also writes the parts. |
| `art/game/*.png` + `manifest.txt` | About 550 cut-out pictures (12 heroes with 6 poses, in-betweens and walk steps), colour-reduced to 256-colour PNG. Manifest columns: `name anchorX anchorY unitsPerPixel footY`. |
| `art/source/` | The original sheets from ChatGPT, plus the cleaned Mage and Paladin sheets. |
| `art/tools/` | Python (numpy + Pillow) asset scripts: `build.py`, `clean.py`, `contact.py`, `lib.py`. |
| `tests/game_checks.cpp` | Codex's automated checks (options, saves, loot, classes). Build like the game with `tests/game_checks.cpp` instead of `dungeon_sfml.cpp`, run with a display; prints "Game checks passed". |
| `tools/inbetween_heroes.py` | Makes the in-between hero frames (`pose_*`, `step_*`). |
| `tools/screenshot_test.cpp` | Test program that plays the game and saves screenshots (menu, explore, battle, attack, skill, map, shop). |
| `release/` | The Windows zip and its `README.txt`. |

### Save files

- **Windows**: `%APPDATA%\DungeonOfTheDemonQueen`. **Linux**: `~/.local/share/DungeonOfTheDemonQueen`.
- `settings.cfg`, `profile.txt`, `savegame.txt`.
- Files are written to a `.tmp` file first, then renamed over the old one.
- Files from older versions sitting next to the exe are still read.
- `saveRun()` runs when leaving to the menu, on Exit, and when the window closes. It stores the exact spot in the room (the `room` line); `restoreRoom()` puts it back.

## How the art works

- Every picture is drawn the way the old shapes were: around the origin, about 40 game units tall, **facing right**. The caller flips and scales it.
- Feet are at local y = 17 for heroes and about 18 for monsters (the `footY` column).
- **Heroes** have 7 battle frames: idle, attack, skill, hurt, focus, guard, defeated (`HF_DEFEATED`, shown when a battle is lost via `g_heroDefeated`), plus 4 in-between frames per pose except defeated (`pose_<cls>_<pose>_<n>`) and 6 extra walk steps (`step_`).
- **Static battle poses** (the user's part 8 art, `art/source/poses/*.webp`, added by `art/tools/add_poses.py`): attack, skill and hurt replaced the old hero pictures (sizes fixed per class in `HERO_UNITS` / `SIZE_FIX` so heads match the idle picture), then the in-betweens were remade with `python3 tools/inbetween_heroes.py --poses attack skill hurt` (the matching now ignores half see-through glow, which made the Paladin's head swell). The in-betweens are made at 6.5 px per unit like the key pictures (the motion is matched at 4 px per unit and scaled up), and each one is a single bent drawing with no cross-fade, so there are no ghost outlines. Monsters got `mon_<kind>_attack/_special/_hurt/_defeated`, all turned to face left and drawn as painted (`Art::monPose`, `drawEnemyArt(..., pose)`, `monsterActionPose`). They load per battle for the kinds in the fight (`loadMonsterPoses` in `startBattle`) and are freed on the menu. The visual revision adds dedicated pose sets for the mini-bosses.
- **Loading**: at startup only what the menu needs is loaded (idle + walk of every class, monsters, icons, etc.). `Art::loadHeroMotion(cls)` loads the playing class's action poses, in-betweens and steps and frees the previous class's (`Art::classOnly()` decides). Called from `newRun` and `loadRun`.
  - `heroPoseSkill` is set by `setPose(..., true)` inside `useSkill`. It picks the skill frame; basic attacks use the attack frame.
  - Walking uses 6 frames picked from `hero.walk`.
  - Idle breathes slightly.
- Toasts (tips) in battle slide in at the top left, under the turn banner, so they don't cover the enemy box or the monsters; long ones wrap onto two lines.
- **Monsters** move per kind: slime squish, bat and wraith float, everyone else breathes.
- **Second forms**: wraith phased (see-through), golem hardened (blue tint), dragon flying (lifted), queen enraged (red aura).
- **Battle background**: `bg_<theme>` covers the visible stage area. All 9 are the user's full-size 1536x1024 paintings (`art/source/backgrounds/`, added by `art/tools/add_backgrounds.py` as JPEG quality 92; `tools/embed_art.cpp` takes `.png` or `.jpg`). Only the current area's background is loaded (`Art::bgPic` loads it on first draw and frees the previous one, about 6 MB). Big ones are placed so the fighters' feet sit 78% down the picture, in the middle of the painted floor. Prompts: `art/Art_Prompts_Backgrounds_Monsters_Rooms.pdf`.
- **Where else art shows**:
  - Map node icons, shop and item-card icons, the consumable buttons in battle, and the relic icon in the menu.
  - Projectiles: arrow, venom arrow, fireball, ice, orb, dagger and bomb.
  - The Bubble effect (shield).

### To change or add art

1. Put the sheet in `art/source/` and adjust the cut positions in `art/tools/build.py`.
   - It finds pieces as connected shapes and assigns them by grid position or centre.
   - Heroes: 4 cells of 500 px across a 2000-wide sheet.
   - If a sheet has a white background or frames, clean it first with something like `clean.py`.
2. Run `python3 art/tools/build.py` from the project folder.
3. Check with `python3 art/tools/contact.py hero_ 5`, which writes a contact sheet into the current folder.
4. Rebuild `art_data.hpp`:
   ```bash
   g++ -std=c++17 -O2 tools/embed_art.cpp -o /tmp/embed_art
   ```
   ```bash
   /tmp/embed_art art/game art_data.hpp
   ```
5. A new picture name must also be added to `Art::slot()` in `src/art.hpp`.

Note: `build.py` is out of date (it wipes `art/game/` and doesn't know the later pictures), so don't run it as is. Later single pictures were added on their own: `art/tools/add_part3.py` handles the part 3 pictures in `art/source/part3/` (prompts in `art/ART_PROMPTS_3.md`) and only replaces its own manifest lines.

**Sprite editor bridge.** The user edits art in "Taller de Sprites v3", an offline HTML editor they sent (not in the repo). `python3 art/tools/taller.py export <hero|monster|all> [pose]` writes editor projects to `art/taller/` (git-ignored): `hero <cls> <pose>` = idle, the 4 in-betweens, the pose; `monster <kind>` = idle + 4 poses. All frames are lined up on the feet, with the pivot on the feet, at the sharpest frame's scale. `taller.py import <file>` takes the editor's animation ZIP, atlas ZIP or project JSON, uses the project name to know which pictures they are, and writes back only the changed frames, each at its own picture's size. The frame count must stay the same. Frame times and events are not used by the game yet. Then rebuild `art_data.hpp`.

## Building

### Linux (for testing)

Install SFML:
```bash
apt-get install -y libsfml-dev
```
Build (about 20 s, mostly because of `art_data.hpp`):
```bash
g++ -std=c++17 -O2 dungeon_sfml.cpp -o /tmp/dungeon -lsfml-graphics -lsfml-window -lsfml-audio -lsfml-system
```

### Screenshots with no display

Start a virtual display:
```bash
Xvfb :92 -screen 0 1920x1080x24 &
```
Build the screenshot test:
```bash
g++ -std=c++17 -O1 tools/screenshot_test.cpp -o /tmp/shot -lsfml-graphics -lsfml-window -lsfml-audio -lsfml-system
```
Run it. Arguments are `<class 0-5> [monster kind 0-11]`, and pictures go to `/tmp/shots/`, which must exist:
```bash
mkdir -p /tmp/shots && DISPLAY=:92 /tmp/shot 3 8
```
- `tools/screenshot_test.cpp` includes the game through an absolute path (`/home/user/my-project/dungeon_sfml.cpp`). Change it if the project is elsewhere.
- Rendering is in software (llvmpipe), so it's slow, and textures count as normal RAM there.

### Windows exe (cross-compiled on Linux)

1. Install the compiler:
   ```bash
   apt-get install -y mingw-w64 cmake
   ```
   Use the `-posix` compilers.
2. Make a toolchain file `tc.cmake` with: `CMAKE_SYSTEM_NAME Windows`, `x86_64-w64-mingw32-gcc-posix`, `x86_64-w64-mingw32-g++-posix`, `x86_64-w64-mingw32-windres`, and `CMAKE_FIND_ROOT_PATH /usr/x86_64-w64-mingw32`.
3. Build **OpenAL Soft 1.23.1** statically:
   ```bash
   cmake -DCMAKE_TOOLCHAIN_FILE=tc.cmake -DLIBTYPE=STATIC -DCMAKE_INSTALL_PREFIX=$P
   ```
   Then build and install it.
4. Build **SFML 2.6.1** statically: `-DBUILD_SHARED_LIBS=OFF`, the same toolchain, install to `$P`.
   - Copy SFML's `extlibs/libs-mingw/x64` libraries (FLAC, vorbis, ogg, freetype) into `$P/lib`.
   - Make sure the static OpenAL library is `$P/lib/libOpenAL32.a`.
5. Build the exe:
   ```bash
   P=/tmp/win/prefix
   x86_64-w64-mingw32-g++-posix -std=c++17 -O2 -DSFML_STATIC -DAL_LIBTYPE_STATIC dungeon_sfml.cpp -o DelveOrDefend.exe \
     -I$P/include -L$P/lib -lsfml-graphics-s -lsfml-window-s -lsfml-audio-s -lsfml-system-s $P/lib/libOpenAL32.a \
     -lFLAC -lvorbisenc -lvorbisfile -lvorbis -logg -lfreetype -lopengl32 -lwinmm -lgdi32 -lole32 -loleaut32 -luuid -lavrt -lshlwapi \
     -static -mwindows
   ```
6. Zip the exe with `release/README.txt` into `release/DelveOrDefend-windows.zip`. Keep CRLF line endings in `README.txt`.

Wine was broken in the old container, so the exe could not be run there. Test the same code on Linux instead.

### Checks used before shipping

- **After merging someone else's code, rebuild the Windows zip.** Codex does not rebuild it.
- The random-input test can only pick unlocked classes: set `profile.bestStoryWin = 3` in the test to cover all 12.

- **Memory errors**: build with `-fsanitize=address,undefined` and run a random-input test. It sends random keys and clicks, calls `update(1/60)` and `draw()`, and uses `startFromMenu`, `startBattle`, `basicAttack` and `useSkill`. It should report no errors.
- **Steady memory**: memory use must not grow over a long run. A font texture leak happened before: SFML caches glyphs per (character size, bold, outline thickness), so never animate the outline thickness.
- Test that save and restore work, including an opened Mimic and old saves with no `room` line.

## History (all done and pushed)

1. Improved the SFML game:
   - Windows exe, fullscreen with no black bars.
   - Mage class, more monsters, 9 rooms.
   - Attribute points, enemy intents, harder fights.
2. Added 15 features: perks, relics, achievements, endless mode, elites, controller support, languages, the options menu, and weapon and ability animations.
3. Fixed saves:
   - Saves the exact spot in the room.
   - Saves moved to APPDATA, because antivirus or Controlled Folder Access could block writing next to the exe.
   - Shows an error toast if saving fails.
4. Fixed a font memory leak (the animated title outline). Added frame pacing.
5. Added all the painted art: heroes, walk cycles, monsters, props, icons, effects and battle backgrounds.
6. Swapped in the new Mage and Paladin battle sheets that match their walk frames.
7. Codex (another AI the user also uses) added: combat/AI rework, 6 more classes with unlocks, in-between frames, enemy motion poses, Infinite Escalation (PRs 3-6 on GitHub; 3 and 4 merged to main, 5 and 6 open). I merged `codex/escalation-heroes` into this branch, loaded action poses per class (about 10 MB less graphics memory), and rebuilt the Windows zip, which Codex had not rebuilt.

## Ideas for next time (not started)

- An Options toggle "Classic art". `g_art.enabled` already exists; it needs a settings field, a widget and translations.
- Pictures for the exploration rooms (floor tiles, door, menu background), and hero portraits.
- Monster attack or hurt frames (right now the code animates them).

## Revised character art

- Run `python3 art/tools/add_visual_revision.py` with Pillow, NumPy and OpenCV available. The source map is `art/source/revision_visual/mapping.tsv`. It explicitly selects the input, orientation, related idle, height and ground anchor for each exported sprite. Then regenerate `art_data.hpp` with `tools/embed_art.cpp`.
- The revised monster idle pictures face right in the PNG and the battle renderer flips them toward the hero. Monster action poses face left in the PNG. Minis have their own lazily loaded pose sets. The supplied sprite sheets and alternate frames stay under `art/source/revision_visual/`.
- See `docs/CODEX_ARTE_OPTIMIZACION.md` for the imported assets, Linux measurements and Windows package checks.

Las pruebas y herramientas de Dungeon se conservan en GitHub para validar cambios y reproducir los builds, pero no se incluyen en el ZIP para jugadores. No borres pruebas, scripts ni fuentes necesarias para achicar el paquete. Lee los comentarios como contexto y verifica el comportamiento en el código y en el juego antes de eliminar nada. Usa los sprites corregidos como fuente y comprueba su orientación, agarres y efectos en movimiento. Si agregas un recurso que el juego lee al ejecutarse, inclúyelo en el ZIP y actualiza la lista de archivos.

## Awakened hero art and item icons

- `art/tools/add_items.py` imports the 28 supplied icons and rebuilds their PNGs and manifest entries. Six class weapons and the Court Sigil have their own artwork, with the previous icons available as fallbacks.
- `art/tools/add_awakened.py` extracts clean layers from the supplied Taller projects. It preserves their pivots and prepares seven gameplay poses for each awakened hero, including both skills. The existing game animations and effects still drive timing, movement and impacts. The player build only loads the awakened textures for the current awakened class and releases them on the menu.
- The clean monster and boss key poses in `art/source/awakened/cut/` are the sources for the awakened enemy importer below.

## Awakened enemies and throne progression

- `art/tools/add_awakened_enemies.py` prepares five clean poses for each of the 24 enemy forms, including Magma. Exploration loads idle art for the present enemy kinds. Combat adds action poses for the present opponents and retains both dragon forms in the same fight.
- `awakenedEncounter` uses a separate deterministic hash of seed, depth and room type for warnings and generation. Curse 9–10 awaken every enemy. Infinite Escalation starts the full rule at the second mini-boss, including on its Endless route.
- A normal Demon King campaign earns one cursed point per completed defense. The throne menu spends 4 points to evolve each ruler and 8 more to awaken them. Slime King, Lich and Forge Titan instead cost 75 DP after their final evolution with a limit of one awakened defender per room. The separate save keys preserve upgrades and party combat effects. Daily Demon King has no purchases or points.

## Service room art

`art/tools/add_services.py` prepares the six supplied sprites in `art/source/services/` from the original scale and pivot manifest. Crypt altars use the crypt variant. Hell and Throne altars use the court variant. Other altars and mystery props use obsidian, with the mystery question mark still drawn above the prop. The fogata and blacksmith use their new 24-frame cycles in gameplay. `art/tools/add_service_motion.py` prepares them and generates the cumulative frame timing from the supplied animation JSON. The cycles load only when used and carry their own embers and sparks. The map keeps its static campfire icon, and the previous smith art and cycle remain available as fallbacks.

## Combat and room sounds (Claude)

- `src/sfx_synth.hpp` (a small offline synth), `src/sfx_bank.hpp` (about 85 newer sounds, made on a background thread at startup and handed over in `Audio::update` via `finishBank`), `src/sound_map.hpp` (which sound each class, element, monster family and boss uses). Table and tests: `docs/AUDIO_TABLE.md`.
- **RNG rule:** old `audio.play()` calls keep exactly one draw from the game's `rng` at the same moment (only the chosen `Sfx` may change), because Demon King battles are seeded. Every new sound uses `audio.cue()` / `cueLater()`, which use the audio's own `arng`. After any audio change, the fixed Demon King battle must end the same and the checks' balance/Loot lines must not change.
- `Audio::start` limits repeats (same sound within 45 ms, 4th copy) and steals the least important voice (`sfxPriority`); it counts time with `audio.now` (game frames), so `tools/audio_probe.cpp` can fast-forward. `foeCall` gives boss calls a 4 s gap except warnings.
- Tools: `tools/audio_probe.cpp` (every class vs every monster, plus a Demon King invasion in Watch and Command; prints which sounds fired), `tools/export_sfx.cpp <folder>` (all sounds as WAV). Their `SFX_N` name list must follow `enum class Sfx` (a `static_assert` checks the count).
- **Music** (Claude): `src/music_synth.hpp` composes the newer songs in code (`Track` Explore, ExploreAltar, Calm, Queen, QueenRage, KingPrep, KingInvasion, KingThrone; Menu, Battle and Boss are the old `synthTrack` songs). `trackGroup` puts songs that share tempo and length together (1 Explore/Altar, 2 Queen/QueenRage, 3 the Demon King songs); `playTrack` cross-fades inside a group at the same spot and `groupSpot` resumes a group where it was left. Only one mode's songs are in memory: `useMusicSet(1|2)` makes them on `musicThread` and `finishMusic` frees the other set. Test: `tools/music_flow_test.cpp` ("Music flow passed"). Details in `docs/AUDIO_TABLE.md`.
- **Exploration rooms** (Claude): `src/room_decor.hpp` (`decor::Painter`, called from `buildBackground`) adds each zone's materials and each room type's furniture to the room's background picture; `decor::keepOut` keeps clutter off the door row, the centre service and the boss spot. It uses its own seeded generator, never `rng`. Only exploration changed, not `drawBattleStage`. Test pictures: `tools/room_shots.cpp`; notes and table: `docs/ROOMS.md`, pictures in `docs/room_shots/`.

## Delegation (models)

- **Sonnet is the main model; Opus is the advisor.** Sonnet owns code changes, tests and integration.
- Delegate simple, well-scoped work to the **`haiku-helper`** subagent (`.claude/agents/haiku-helper.md`; tools Read, Grep, Glob, Bash): locate files or references, compare perk names with their descriptions, inventory assets, summarize existing test logs, and run a simple command it is given (a test, a bench, a build). It returns evidence (paths, line numbers, quotes, command output), never edits source files, never uses git or the network, and answers `NEEDS HELP: <reason>` when it is blocked, so Sonnet can step in.
- Ask Opus for advice only on difficult design or balance decisions.

## Skins, Secret Heroes gallery, Taberna V3 (Claude)

- **Hero skins**: `Game::skinUnlocked` (win a run with that hero, `profile.classWins`; the same provisional rule for every costume), `profile.skin[cls]` (0 Classic, 1 Gran Salón `gs`, 2 Ice `fr`; `SKIN_COUNT`/`SKIN_NAMES`/`SKIN_TAGS` in `data.hpp`, `Art::loadSkin(cls, kind)` loads one costume of one hero at a time, `Art::skinKind`); the Ice costume (user's "Hielo" set, sources in `art/source/skins/hielo/<hero>/`, pictures `hero_<hero>_fr_<pose>` / `walk_<hero>_fr_<n>`) is embedded for all 12 heroes; screenshots with `tools/skin_shots.cpp`; `art/tools/add_skins.py` builds both costumes. Gran Salón for all 12 heroes now (the Swordsman's special patch is in `art/source/skins/gran_salon/swordsman/`, FX frames kept there, not embedded). `art/tools/add_skins.py`; `Art::skinArtReady(cls)` is true for every hero.
- **Monster and boss skins** (cosmetic): `art/tools/add_monster_skins.py` turns `art/source/monster_skins/<kind>/` (idle + attack/special/hurt/defeated, 384x384 canvases at game pixel scale, shared feet pivot (192,334)) into `mon_<kind>_skin` and `mon_<kind>_skin_<pose>`. 16 kinds: Slime, Bat, Skeleton, Lizard, Golem, Dragon, Demon, Queen, Mimic, Slime King, Bone Lord, Swamp Matriarch, Lich, Ogre Chief, Goblin Elder, Mimic King (`Art::SKIN_MON`, `skinArtMask()`). Still without skin art: Shaman, Wraith, Ogre, Forge Titan, Pit Lord, Vampire Lord, Demon King. The windup/recovery/charge frames of the 9-pose packages are NOT used (stay in the user's zips). `profile.monSkin` (profile line `monSkins`, bit per EnemyKind). `Game::monsterSkinMask()` (switched on + unlocked + painted) is passed to `Art::setMonsterSkins` every `draw()`: idle skins live in `monSkinIdle[]` (returned by `monsterPic` for kinds with their own picture); `loadMonsterPoses` loads the skin poses in place of the classic attack/special/hurt/defeated in the same `monPose` slots (classic `_fx` kept), so memory per battle does not grow. The Magma form and awakened art never use a skin. Never touches `rng`. **Unlock rule is provisional** (`Game::monsterSkinNeed`): 25 kills of a common monster, 3 of the Dragon, the Queen or any mini-boss/boss (`profile.bestiary`).
- **Skins screen** (`HS_SKINS`, `W_SK_*`, opened from the hero screen's Skins button): tab Heroes (12 cards, live costume preview, `Change costume`) and tab Monsters (16 cards, click toggles). `skinsTab/skinsSel`; `activeSkinClass()` loads the previewed hero's costume.
- **Secret Heroes gallery** (`HS_SECRET`, `W_SEC_CARD`): the 7 secret heroes (Dual Swordsman, Tamer, Shadow Duelist, Alchemist, Bard, Gambler, Fallen Hero) as blue silhouettes (`secret_<id>_locked`, `art/tools/add_secret_heroes.py`) with the planned unlock from `docs/DESIGN_SECRET_HEROES_AND_BAR.md`. **They are not playable yet**: a playable class needs `CLASS_COUNT` work (profile arrays, awakening, perks, mercenaries...). Their full sets (7 combat poses, 6 walk frames, FX) and the Tamer's pets are kept in `art/source/secret_heroes/` (pets in `tamer/pets/`) and are NOT embedded. Dual Swordsman uses the second sword design. Next: the Tamer.
- **Taberna V3**: new `bar_bg` (no tables, `art/source/bar/bar_bg.png`; the older one is `bar_bg_v2.png`, layout in `bar_layout_v3.json`). Seats `BAR_SEAT_PX` / `BAR_SEAT_PY` (feet points), sprites at `BAR_SIT_SCALE` 1.8 of the 1536x1024 picture. `bar_menu_icons.png` is imported as `bar_icons`; `bar_props.png` is not.
- **Tavern extras (Claude)**: the banner on the bar's back wall (`W_BAR_TROPHY` 3152, `barPlace` 3, `drawTrophies`) shows every boss and mini-boss with its kills (`profile.bestiary`). Door bell: `profile.barBell` (save line `barBell`) is set in `hireMerc` when the hero was asked for; entering the bar rings `HolyChime` (via `audio.cue`) and shows a note for 9 s (`barBellMsg`). `drawBarAmbience` darkens the room by local time (cosmetic; `DQ_BAR_HOUR` overrides it for screenshots) and makes the lamps glow. `bar_icons` is one 7-icon strip (hearts 1-5 = affinity, chest, mug; `art/tools/add_bar_icons.py`, `drawBarIcon`); merc names are drawn under their feet. Not built yet, waiting for the user: bounty board, training dummy, dice game. Blocked by unbuilt features: pet corner (Tamer), Bard stage, armorer (gear upgrade). `bar_props.png` (notice board, stage, door, lamp, barrel, crates) is kept in `art/source/bar/` but not embedded.
- `art_data.hpp` is split in parts (`art_data_1.hpp` ... , 28 MiB of text each); `tools/embed_art.cpp` makes them and removes leftovers. `tools/stage_windows_art.py` and `tools/repack_embedded_art.py` inline the parts first (same bytes as the old single file, checked). The total is about 84 MB, so adding pictures just adds a part, but keep unused sources outside it: the exe and zip grow with it.
- **Tavern levels, fund, back room (Claude)**: `profile.barLevel` 1-4 and `profile.barFund` (gold). At the end of a Story/Infinite run on Normal+ (not Daily) `finishRun` puts `BAR_FUND_PCT` 20% of the leftover gold into the fund; the end screen says so (`fundNotice`: "the rest went to travel costs and taxes"). The bartender's screen has "Upgrade tavern" (`BAR_LEVEL_COST` 300/700/1200). Level 2 opens the back room (door on the bar's back wall, `barPlace` 4) with the training dummy (+1 affinity point once per visit, up to 9 points = affinity 4), level 3 the dice table (bets 50/100/200 fund gold or 1 blessing point, 3 games per visit, own generator `static std::mt19937`, never `rng`), level 4 the armorer (`profile.mercGear` 0-3 per hero, 200/400/800 fund gold, +10% HP and attack per level in `mercStats`). Activities are `barPlace` 5 with `barAct`. Mercenary affinity now has 10 levels (`MERC_LEVELS`; levels 1-5 keep the old point thresholds): talks are `MERC_TALKS` 5 and open at levels 2/4/6/8/10 (`MERC_TALK_LEVEL`; a talk already read stays open). Props `bar_prop_dummy/dice/rack` come from `art/tools/add_tavern_v4.py`. The painted back room `bg_bar_back`, the door piece `bar_door_back` (192x256, drawn at `BAR_DOOR_RECT`) and the richer main bar for tavern levels 2-3 `bg_bar_l2` and 4 `bg_bar_l4` (level 1 keeps `bg_bar`) are in (`art/tools/add_bar_rooms.py`, sources in `art/source/bar/rooms/`; JPEG `bg_*` so no mipmaps, each loaded lazily only while its room is open). The three back-room spots are x 226/398/591 with feet at y about 388. If a picture is missing the old fallbacks still draw (dimmed bar, door from shapes). Screenshots: `tools/bar_shots.cpp`; interface review: `docs/REVISION_INTERFAZ.md`.
- **Mercenary tactics, potions, gifts, last-run talk (Claude)**: a mercenary can never be the hero being played (`mercOffer` and `hireMerc` both refuse `hero.cls` and duplicate classes). Enemies choose whom to hit with `pickFoeAim` (no `rng`; scoring by HP, killable, skirmisher kinds against soft classes, no repeat on the same target; ties go to the hero), set in `aimFoes()` at `startBattle` and `endRound`, stored in `Enemy::aim`/`lastAim`, shown as "-> Name" under the foe and in the foe panel. This replaced the old random `MERC_REDIRECT_PCT` redirect. A mercenary targeted by a `Heavy` intent, or by a hit worth half its HP or more, braces (`mercGuard[i]`, skips its attack that round, takes 40% damage, blue ring). Potions: in battle a picker (`potionPick`) lets you drink for yourself or a hurt mercenary (`mercPotionHeal` = 25 + maxHp/5); outside battle a potion heals the most hurt mercenary when the hero is at full HP. Bartender: `profile.lastRun*` (profile line `lastRun`) and `lastRunComment()` once after a run; gifts `barGift()` (`BAR_GIFT_COST` 40 fund gold, +2 affinity points, once per hero per visit, max 20 points). Tests in `checkMercenaries`; screenshots `tools/merc_ui_shots.cpp`, `tools/merc_duo_shots.cpp`, `tools/bar_gift_shots.cpp`. Codex prompt for the Tamer: `docs/CODEX_DOMADOR.md`. Not run on Windows; the balance effect of aim vs the old 30% redirect only touches runs with mercenaries and needs a playtest.

- **Tavern V4 art (Claude)**: `art/tools/add_tavern_v4.py` imports `bar_trophies` (atlas 3x4 of 128 px plaques, drawn in `drawTrophies` by `PLAQUE[kind]`; Mimic King is the 13th plaque in a fifth row) and the bartenders' `laugh` / `offer_mug` poses (`barPoseKind` 3 = laugh after a rumour, 4 = mug after buying a drink; shown in the room and on the bartender screen). Props kept in `art/source/bar/tavern_v4/`, not embedded yet: dice table, training dummy and rack, weapon rack (armorer), 4 sleeping pets. The Mimic King plaque (fifth atlas row) and the repainted woman laugh face are now in.
