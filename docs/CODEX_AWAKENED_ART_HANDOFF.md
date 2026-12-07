# Item icons and awakened hero art

Base: `0aebace` from `claude/clever-turing-8kgrzp`. Work branch: `codex/arte-despertado`.

- 28 item icons installed, including the six class weapons and the Court Sigil. Each new slot keeps its previous icon as a fallback.
- All 12 awakened heroes have seven painted gameplay poses each. The same animation timing selects the painted attack, either skill, guard and hurt, and Game Over uses the defeated pose. Walking uses the existing walk cycle. The seven textures are loaded for the current awakened class only.
- The attached animation volumes contain 24-frame previews with some effects composited into the character. The game uses their clean painted key poses from the Taller projects and plays its existing effects at the existing gameplay timings. The 24-frame exports are reference material for this integration.
- All 24 awakened enemies and boss variants are prepared as clean seven-pose reference sets under `art/source/awakened/cut/`. None are embedded because the game does not yet have an awakened state for enemies. The duplicate Monsters 1 volume is the same file and was imported once.
- The selection and Awakening menus retain their existing previews and golden glow. There are no new combat rules or save keys.

## Regeneration

Run `python3 art/tools/add_items.py` and `python3 art/tools/add_awakened.py` from the repository using Pillow. They can also take the original ZIPs as arguments to regenerate the checked-in source poses. Use `--contact /tmp/awakened.jpg` to render all the clean poses. Then run the project's `tools/embed_art.cpp` to rebuild `art_data.hpp`.

## Verification

- Regenerating from checked-in sources produced a byte-identical `art_data.hpp`.
- The normal suite printed `Game checks passed`. It checks all 28 icon textures, weapon/relic routing, all seven poses for every awakened class and release of the awakened textures. The base RGBA sizes of a single loaded set range from 0.71 to 1.00 MiB before mipmaps and driver overhead.
- The Linux game launched from a clean folder. With disposable saves, the in-game captures cover Swordsman and Mage idle, attack, skill and hurt, Mage defeat on Game Over, the Court Sigil, Samurai and Necromancer equipment and the merchant. The visual check sampled key frames and did not certify full-motion playback for every class.
- The Windows ZIP contains the standalone executable and a CRLF README. CRC and system-only DLL imports were verified. Launching the executable on Windows remains unverified.
- The suite compiled with `-fsanitize=address,undefined` also printed `Game checks passed` under Xvfb. It used isolated saves and the project's `ASAN_OPTIONS=detect_leaks=0` setting.
