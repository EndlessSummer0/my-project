# Item icons and awakened hero art

Base: `0aebace` from `claude/clever-turing-8kgrzp`. Work branch: `codex/arte-despertado`.

- 28 item icons installed, including the six class weapons and the Court Sigil. Each new slot keeps its previous icon as a fallback.
- All 12 awakened heroes have seven painted gameplay poses each. The same animation timing selects the painted attack, either skill, guard and hurt, and Game Over uses the defeated pose. Walking uses the existing walk cycle. The seven textures are loaded for the current awakened class only.
- The attached animation volumes contain 24-frame previews with some effects composited into the character. The game uses their clean painted key poses from the Taller projects and plays its existing effects at the existing gameplay timings. The 24-frame exports are reference material for this integration.
- All 24 awakened enemies and boss variants are prepared as clean seven-pose reference sets under `art/source/awakened/cut/`. None are embedded because the game does not yet have an awakened state for enemies. The duplicate Monsters 1 volume is the same file and was imported once.
- The selection and Awakening menus retain their existing previews and golden glow. There are no new combat rules or save keys.

## Regeneration

Run `python3 art/tools/add_items.py` and `python3 art/tools/add_awakened.py` from the repository using Pillow. They can also take the original ZIPs as arguments to regenerate the checked-in source poses. Use `--contact /tmp/awakened.jpg` to render all the clean poses. Then run the project's `tools/embed_art.cpp` to rebuild `art_data.hpp`.
