# Codex task: make the Tamer (Domador) the first playable secret hero

Read `CLAUDE.md` first, then `docs/DESIGN_SECRET_HEROES_AND_BAR.md` (the agreed design) and `docs/ROOMS.md` only
if you touch rooms. Work in a NEW branch `codex/domador` made from the current `main`. Do not push to `main`, do
not open a PR, do not replace `release/DelveOrDefend-windows.zip`. Do not run anything against real saves: every
test and screenshot uses a throwaway `XDG_DATA_HOME` (`$(mktemp -d)`).

## What exists already
- The 7 secret heroes are blue silhouettes in a gallery (`HS_SECRET`, `src/heroes_menu.hpp`, picture
  `secret_<id>_locked`). They are **not playable**: the text says "These heroes are not playable yet".
- Full Tamer art is stored but NOT embedded: `art/source/secret_heroes/tamer/` has 7 combat poses
  (`hero_tamer_idle/attack/skill/hurt/focus/guard/defeated.png`), 6 walk frames (`walk_tamer_0..5.png`), the call
  effect `fx_tamer_pet_call.png`, and the Taller projects `Domador-Combate.sprites.json` / `Domador-Caminata.sprites.json`.
- Pets: `art/source/secret_heroes/tamer/pets/pet_<slime|bat|skeleton|lizard>_<attack|hurt|defeated>.png` and the
  `_awake_` versions of the same (3 poses each; the idle comes from the normal monster art).
- Planned unlock (from the design doc): beat a Demon King campaign without losing a defender, OR kill 100 Slimes
  (`profile.bestiary` already counts kills).

## Decisions I need you to confirm or propose (put them in the first report, do not guess silently)
1. **Skills** (2, like every class). My proposal, change it if it plays badly: *Tame* (low-HP monster joins you; a
   chance on any hit under 25% HP; no chance on bosses) and *Pack Command* (every pet attacks now, once per 4 rounds).
2. **Attributes, perk tree (3 tiers x 2 choices), awakened skills and awakened perks** like the other 12 heroes
   (`CLASSES`, `PERKS`, `AWAKEN_SKILLS`, `AWAKE_PERKS`, `BUILD_TIPS`, `BUILD_GUIDES`, `AWAKE_BUILDS`).
3. **Pets**: at most 2 tamed monsters (Slime, Bat, Skeleton, Lizard and their awakened versions). The design says the
   2 slots are shared with mercenaries: define exactly what happens when you have 1 pet and hire 1 mercenary, and
   when you tame with the party full (replace? refuse?). A fallen pet stands up when you rest; a potion revives one
   (the design says the merchant sells the potion; if that is too big, say so and propose the smallest version).
4. Pets level with the tamer and use the normal battle loop the way mercenaries do (`mercsAct`, `damageMerc`,
   `pickFoeAim`, guard and potion targets in `src/mercenary.hpp`). Reuse that code; do not copy it.

## Scope (in this order, each step its own commit and its own test)
**Step 0, inventory (no code):** list every place that depends on `CLASS_COUNT` or on the 12 classes: profile
arrays and bitmasks (`classWins`, `awakened`, `skin`, `mercPoints`, `mercTalks`, `mercGear`, `upgrades`,
`awakeUpgrades`, `1u << CLASS_COUNT` masks), achievements, bestiary/records pages, awakening and upgrade shops,
skins, mercenary pool, Demon King invaders (`CLASSES` is used by them), music/sound maps, motion styles. Say for
each what changes. The safest plan is probably to **append** the Tamer as class index 12 and grow every array
with a zero default, so old saves load unchanged; check that every `1u <<` mask has room, and decide whether the
Tamer may be a mercenary (I think not) or a Demon King invader (I think not; keep the invaders on the 12).
**Step 1, the class:** a playable Tamer without pets yet (stats, 2 simple skills, perks, awakening, walk and combat
art loaded lazily like the other classes: `Art::loadHeroMotion`, freed on the menu), reachable only when unlocked.
**Step 2, pets:** taming, the 2 slots, pet attacks and animation, pet HP and guard against big hits, being picked as
a target, potion and rest, save/load (`mercs`-style run line with old-save defaults), awakened pets.
**Step 3, the gallery:** the Tamer card in the Secret Heroes screen becomes selectable when unlocked and starts a
run; the other 6 stay silhouettes with the current text. Costume (skins) are out of scope.

## Hard rules
- Nothing new may use the game `rng` unless a pet is actually in the party (normal runs and the fixed Demon King
  battles must stay identical). Sound uses `audio.cue()` / `cueLater()`, never `audio.play()`.
- All game code in C++17. Python only for art prep (`art/tools/`); add `art/tools/add_tamer.py` to import the art
  into `art/game/` + `manifest.txt`, then rebuild with `tools/embed_art.cpp` (it now writes `art_data_N.hpp` parts;
  keep each part under 30 MB; the total is about 84 MB, so import only what the game uses, keep sources outside).
- Load Tamer and pet pictures only while they are needed (current class and the pets in the fight); free them on
  the menu. Report memory before and after with `tools/render_benchmark.cpp`.
- Every new text in EN, ES, PT and FR (`TR_TABLE`); PT and FR are longer, so check screenshots of the perk screen,
  the skills tab, the awakening screen and the Records pages. Perk and skill names must fit their buttons.
- Old saves and profiles load with the Tamer locked and no pets; a run save without pet lines loads as before.
- The Windows exe must stay one standalone file, fullscreen, no DLLs. Rebuild the candidate zip only when asked.

## Done when
- `tests/game_checks.cpp` has new checks (class data, unlock rule, taming rules, the 2-slot rules with mercenaries,
  save/reload with pets, old-save defaults) and prints "Game checks passed" with the same balance and Loot lines as
  before. `tools/playthrough_test.cpp` still passes, plus a Tamer run to the first boss with a pet, saving and
  reloading at every room.
- Screenshots (4 languages) of: gallery with the Tamer unlocked, hero screen, battle with 2 pets, taming, perk screen.

## Codex implementation report (2026-12-12)

Implemented on `codex/domador`, based on `main` at `b41a8408bc1d5cd80b65049b961cc37753d553a7`.

- Appended Tamer at class index 12. The original 12 remain the mercenary and Demon King pools; profile arrays for class progression grow with zero defaults, while mercenary arrays and King records remain on the original 12. The secret unlock is a new optional profile key, so an old profile stays locked unless it already meets the Slime route.
- Added the Tamer class data, skills, perks, awakening, build descriptions, walk/combat motion and a Secret Heroes gallery entry. The other six secret heroes remain unavailable. Tamer is not part of the skin selector.
- Added up to two pets shared with mercenary slots. Active Tame requires an eligible weakened common monster and a free slot; passive Tame uses a private deterministic hash rather than the game RNG. Pets reuse the mercenary combat, guarding, targeting, potion and rest paths. Their save data is in an optional `pets` line; old `mercs` data remains readable and unchanged.
- Added `art/tools/add_tamer.py` and 38 generated runtime pictures. Re-running the script kept the manifest hash unchanged. Rebuilt the split embedded art (`1307` pictures, `23,919,123` source bytes).
- Added focused `checkTamer` coverage for unlocks, eligible/ineligible targets, shared slots, passive RNG isolation, recovery, persistence and translations. Added Spanish, Portuguese and French strings.

Checks: `tests/game_checks.cpp` and `tools/playthrough_test.cpp` both compiled successfully with C++17/SFML 2.6.1. Runtime checks could not start: both terminate before tests with `Failed to open X11 display`; this environment has no X server/virtual display. Therefore the test suite did **not** print `Game checks passed`, the scripted Tamer playthrough and requested screenshots were not run, and Windows/controller/audio checks remain unverified. No player ZIP was built or replaced. The separate `docs/CODEX_HEROES_SECRETOS.md` task remains gated on this branch being merged, per its instructions.
- A short report: what changed, what was measured, what is untested (Windows run, controller, phone, audio by ear),
  and the questions you want me to answer.
