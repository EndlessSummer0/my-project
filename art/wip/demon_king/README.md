# Demon King (work in progress, not in the game)

Made with the Taller de Sprites v4 kit. Nothing here is used by the game yet.

- `build_recipe.py` writes `demon_king.personaje.json`, the editable recipe (open it in the
  Taller v4 HTML under "Crear personaje", or render it with the kit's `taller.cjs`).
- `finish.py` is an optional painting pass (soft light, texture, pixel grain).
- `test_attack/`: the first test pose, as rendered by the engine and after the finish, plus a
  side-by-side with the Queen, Demon and Skeleton at in-game size.

Only the attack pose is designed so far; special, hurt and defeat wait for approval of the attack.

## Taller v5.6.1 version

- `build_recipe.py` also writes `demon_king.v2.personaje.json` (format v2: the same shapes with
  materials, light and outline variation).
- v5 has no command-line renderer, so `render_v5.js` runs the kit's own engine inside the HTML in a
  headless browser with internet blocked:
  `node render_v5.js Taller_de_Sprites_v5_6_1.html demon_king.v2.personaje.json OUT_DIR`
- `test_attack_v5/`: the attack pose from the v5 engine, with the finish, and the side-by-side.
