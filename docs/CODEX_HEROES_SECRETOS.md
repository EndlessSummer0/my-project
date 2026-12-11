# Codex task: make the other six secret heroes playable (after the Tamer)

Read `CLAUDE.md`, then `docs/DESIGN_SECRET_HEROES_AND_BAR.md` (the agreed design) and `docs/CODEX_DOMADOR.md`.
**Do this only after the Tamer branch (`codex/domador`) is merged**: the Tamer opens the way (class index 12, arrays
grown with zero defaults, lazy art, gallery selection). Reuse what it built; do not redo it. If it is not merged yet,
stop and say so. Work in a NEW branch `codex/heroes-secretos` from the current `main`. Do not push to `main`, do not
open a PR, do not replace `release/DelveOrDefend-windows.zip`. Every test and screenshot uses a throwaway
`XDG_DATA_HOME` (`$(mktemp -d)`); never touch real saves.

## The six heroes (append in this order: class index 13..18)
Art for all six is stored, not embedded, in `art/source/secret_heroes/<id>/` (7 combat poses `hero_<id>_*.png`, 6 walk
frames `walk_<id>_0..5.png`, `fx_*.png`, Taller projects). The unlock rules come from the design doc.

| # | Hero (folder) | Idea | Unlock (profile data that exists or is cheap to add) |
|---|---|---|---|
| 13 | Dual Swordsman (`dual`) | two swords, fast hits, spin arc | win a run with the Swordsman using only basic attacks |
| 14 | Shadow Duelist (`shadow_duelist`) | parry and counter | win a run without taking damage in 3 fights |
| 15 | Alchemist (`alchemist`) | throws potions with random effects | use 50 consumables in one run |
| 16 | Bard (`bard`) | songs buff the hero and weaken enemies | finish a run without using any skill |
| 17 | Gambler (`gambler`) | every attack is a coin flip | open 5 chests in one run |
| 18 | Fallen Hero (`fallen`) | an awakened Demon King's champion | win a Demon King campaign on Hard |

Run-based unlocks need counters in the run and a profile bit; add them with old-save defaults and show the rule
under each locked silhouette in the gallery (the text already exists in the design doc, translate it).

## Decisions I need you to propose in the first report (do not guess silently)
For each hero, give me before coding: attributes, 2 skills (each with an awakened version), the 3x2 perk tree and
the 3x2 awakened perks, plus a `BUILD_TIPS` / `BUILD_GUIDES` / `AWAKE_BUILDS` line. My starting sketches, change
anything that plays badly:
- **Dual Swordsman:** basic attack hits twice at ~60% each (crits roll per hit); skills *Crossing Cut* (both swords,
  big hit) and *Whirl* (spin arc, all enemies, `fx_dual_spin_arc`). Glass cannon: low DEF.
- **Shadow Duelist:** *Parry* stance (next enemy hit is cancelled and answered with a counter; wasted if the enemy
  does not attack) and *Riposte Flurry*; a damage-free fight builds a bonus. Careful with Heavy intents and bosses.
- **Alchemist:** *Throw Flask* picks a flask from a fixed table (fire, frost, acid, heal-ally, shield...) using a
  hash of seed+round+turn, **never the game `rng`**, so a run stays reproducible; a visible preview of the next
  flask is welcome. Second skill: *Transmute* (turn a consumable into another).
- **Bard:** *Battle Song* (buff hero and mercenaries for 3 rounds) and *Dirge* (enemies' ATK down); basic attacks
  are weak. Decide how mercenaries and the Bard interact (songs cover them: yes, I want that).
- **Gambler:** *Coin Toss* basic attack (heads x1.8, tails x0.4 or a miss) and *All In* (spend gold or HP for a big
  swing). Coin flips use their own generator, deterministic from seed + round, not `rng`; show the odds in the
  tooltip. Stay out of anything that pays real gold at random beyond the run's own gold.
- **Fallen Hero:** the strongest and most expensive to unlock; dark/holy skills that cost HP (*Blood Oath*, *Last
  Stand*); awakened version cannot be too far above the others. Needs a balance pass against Hard Curse.
Mercenaries: none of the six should be offered as mercenary (keep the pool at the original 12) unless you find it
trivial and safe; say what you chose. Demon King invaders stay the original 12 (`CLASSES` is shared).

## Steps (each its own commit and its own test; stop and report after step 0 and after each hero if something is off)
**Step 0, inventory (no code):** what the Tamer branch already generalised (arrays, masks, loaders, gallery,
achievements, records, awakening/upgrade shops, skins list, sound and motion maps) and what is still hard-coded to
12 or 13 classes. Check `1u <<` and `1ull <<` masks have room for 19 classes. List the per-hero work as a table.
**Step 1, framework:** make adding a class a data-only change as far as possible (one table row + art + texts), and
the gallery cards selectable from the unlock bit. Add the run counters for the unlocks.
**Steps 2-7, one hero each**, in the order of the table, each with: class data, art import (`art/tools/add_secret_<id>.py`
that fills `art/game/` + `manifest.txt` for only the poses/walk/fx the game uses), skills and awakened versions,
perks, awakening, build pages, 4-language texts, sound mapping through `sound_map.hpp` (`audio.cue()` only),
motion/pose mapping, tests, screenshots.
**Step 8, the costumes** stay out of scope. Mercenary/tavern changes for the new heroes are out of scope.

## Hard rules
- Nothing new may draw from the game `rng` in a run that does not play a secret hero; normal runs and the fixed
  Demon King battles must stay identical (CHECKS_SAME on the Loot and balance lines of `tests/game_checks.cpp`).
- C++17 for game code; Python only for art prep. Rebuild art with `tools/embed_art.cpp` (it writes the
  `art_data_N.hpp` parts, each under 30 MB; total is already ~84 MB and the exe/zip grow with it). Import only what
  the game draws; keep sources outside the embed. Report the size change per hero.
- Load a secret hero's pictures only while that hero is the current class (`Art::loadHeroMotion`), free them on the
  menu. Measure memory before and after with `tools/render_benchmark.cpp`.
- All new text in EN, ES, PT, FR (`TR_TABLE`); PT and FR are longer, so check screenshots of the perk screen, the
  skills tab, the awakening screen, the gallery and the Records pages. Names must fit their buttons.
- Old saves and profiles load with all six locked. The save folder name `DungeonOfTheDemonQueen` does not change.
- Do not edit the 12 original classes' balance. If a shared system must change, say why in the report.
- One standalone exe, fullscreen, no DLLs. Rebuild the candidate Windows zip only when I ask.

## Done when
- `tests/game_checks.cpp` covers, per hero: class data, unlock rule, skills (and awakened), perks, a save/reload
  round trip, and old-save defaults; it prints "Game checks passed" with unchanged balance and Loot lines.
- `tools/playthrough_test.cpp` still passes, and a run with each secret hero reaches the first boss, saving and
  reloading at every room. A paired-seed comparison (same seeds, Normal and Hard) shows no secret hero wins far above
  or below the original 12; list win rates and what you changed.
- Screenshots in 4 languages: gallery with each hero unlocked, hero screen, a battle, the perk screen.
- A short report: what changed, what was measured, what is untested (Windows run, controller, audio by ear), and
  the questions you want me to answer.
