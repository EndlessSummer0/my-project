# Item icons: art prompts

The full version (setup prompt, per-icon prompt and every item line with its file name) is the Word file
`docs/Item_Art_Prompts.docx` (made by a `docx` npm script, like `docs/Awakened_Art_Prompts.docx`).

Goal: redraw the item icons in the same style as the heroes (chibi look, clean dark-brown outlines, soft
painted shading, light from the top left) instead of the older chunky pixel style.

- Style pictures to attach: `art/game/hero_swordsman_idle.png` and `art/game/icon_potion.png`.
- PNG, transparent background, one centred object, no text, no frames, no shadow.
- Redo the 21 existing `icon_*.png` pictures.
- New pictures (the game borrows another icon today): `icon_katana`, `icon_lance`, `icon_spellsword`,
  `icon_gauntlets`, `icon_bone_wand`, `icon_rune_hammer` (weapons) and `icon_sigil` (Court Sigil relic).
  When they arrive they need new `ICON_*` entries and names in `Art::slot()` (`src/art.hpp`), and
  `itemIcon()` / `relicIcon()` must point the weapon kinds and the relic at them.
- Keep the old icons until the user approves the new ones.
