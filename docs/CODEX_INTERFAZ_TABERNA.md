# Codex task: beginner-friendly interface pass + tavern level backgrounds

Read `CLAUDE.md` first, then `docs/REVISION_INTERFAZ.md` (screen-by-screen review with screenshots in
`docs/ui_review/`, plus the beginner-friendly section with sources). Branch from `claude/optimizacion-pr36`
into a NEW branch `codex/interfaz-principiantes`. Do not push to `main`, do not open a PR, do not replace
`release/DelveOrDefend-windows.zip`. The candidate zip is `release/DelveOrDefend-windows-candidato.zip`.

## Hard rules
- C++17 only for game code. Python only for art tools.
- Nothing new may draw from the game `rng` (use no randomness, or `audio.cue()` for sound). Fixed Demon King
  battles are seeded; `bash`-style checks must still print the same balance lines (Loot depth 120, bonus 25:
  5.041% legendary), "Game checks passed", and identical results before/after.
- Every new string needs ES / PT / FR in `TR_TABLE` (`src/lang_table.hpp`). PT and FR are longer: check them in
  screenshots (`tools/ui_shots.cpp` makes 30 screens; use a throwaway `XDG_DATA_HOME`).
- New profile or settings lines need old-save defaults. Never touch real saves.
- Keep the 800x520 game space and keyboard / mouse / controller input working. Do not rename the save folder.
- Low memory and smooth fps matter: no big new textures; load lazily (`g_art.lazyPic`).
- Report honestly what you measured and what you did not (the Windows exe has never been run on Windows).

## Part A: fix the 3 real bugs first (small, safe)
1. The TIP box overlaps the title on Character, Shop and Campfire. Move it or hide it on full-screen panels.
2. Records: achievement cards are clipped and the Bestiary / Back buttons overlap the last card.
3. Mercenary screen: the tiny affinity text collides with the Back button.

## Part B: beginner-friendly pass (do each as a separate commit)
1. **Main call to action.** On the front menu and Heroes hub, "Start Campaign" is the biggest, brightest button.
   Exit / Options are smaller. Same Back-button position on every screen.
2. **Keyword tooltips.** Underline game words (Stun, Weak, Burn, Poison, Stamina, Mana, Shield, Crit, Rune...) in
   skill, perk and item text. Hover (mouse) / focus (controller) shows a one-line meaning. One shared glossary
   table, 4 languages.
3. **First-time tips with a highlight ring** on the real button, once each (`profile.seenTips`, respects
   `settings.contextTips`): first battle, first shop, first campfire, first perk, first skill unlock.
   Skippable, one point per tip. Locked skill buttons already say "wait N"; add the reason on hover
   (skills unlock on the third turn).
4. **Difficulty step** (`HS_DIFF`): mark Normal "Recommended for new players" and add a one-line plain summary on
   each choice (what changes). Do not change any difficulty rule.
5. **Locked things say how to unlock** (classes, skins, secret heroes, difficulty steps), with a lock icon.
6. **Text size and contrast.** Raise the smallest explanatory text and lighten grey-on-brown lines. Use one shared
   constant; check every screen in EN, ES, PT, FR for overflow (`drawWrappedFit`).
7. **Icons** for lock, heart, coin, star (small, reuse existing icons if there are some; new art stays tiny).
Do not redesign the whole menu or add a painted menu background (needs art, not part of this task).

## Part C: tavern level backgrounds (optional art, may not exist yet)
The user may generate `bar_bg_l2.png` and `bar_bg_l4.png` (richer main bar; prompt in
`art/ART_PROMPTS_TAVERN_BACKROOM.md`, section 3, same layout as `bar_bg`).
- Import with the existing art tools (`art/tools/add_tavern_v4.py` style; manifest line, `Art::slot()` entry,
  rebuild `art_data.hpp`). Check size first: `art_data.hpp` is about 84 MB and GitHub's hard limit is 100 MB.
- In the bar draw code (`src/mercenary.hpp`, `drawBarRoom`) pick the background from `profile.barLevel`:
  level 1 = `bg_bar`, 2-3 = `bar_bg_l2`, 4 = `bar_bg_l4`. Use `lazyPic`, fall back to the plain bar if the
  picture is missing, so the game works without the new art. Seats, door and trophy banner stay in the same
  places; check them in `tools/bar_shots.cpp`.
- If the files do not exist, skip Part C and say so.

## Done when
- Checks pass with identical balance lines; the playthrough test passes with save/reload.
- New 4-language screenshots of the changed screens, before/after, with PT and FR overflow checked.
- A short report: what changed, what was measured, what is untested (Windows run, controller, phone).
- Update `CLAUDE.md` with a short bullet for the new tooltip / tip system. Rebuild the candidate zip only if
  asked.
