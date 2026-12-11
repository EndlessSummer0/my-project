# Codex task: evaluate and (only if it pays off) migrate Delve or Defend from SFML 2.6.1 to SDL3

Read `CLAUDE.md` first, then `docs/PRUEBA_SDL3.md` (our measured prototype) and `docs/OPTIMIZACION_PR36.md`.

## Context and honest starting point

- The game is C++17, one translation unit, about 1,900 `sf::` uses in `dungeon_sfml.cpp` and `src/*.hpp`.
- A small prototype (`tools/sdl3_proto/`, SDL 3.2.31 + SDL_image + SDL_ttf) showed: text and plain sprites are as fast as SFML (p50 within noise); the white hit flash costs 2x only because SDL3's 2D renderer has **no custom shaders**, so each flashed sprite is drawn twice (a white silhouette texture with a custom blend mode); the flash colour matches SFML within 1-2/255; RSS is about 15 MiB higher; startup is slower. All of it on Linux software rendering. **No Windows GPU data exists.**
- The migration is **not** justified by speed. **The user's real goal is to publish the game on phones (Android first, iOS later).** SFML 2.6 has only a limited Android/iOS port; SDL3 supports both as a first-class target, so this is the reason for the port. Desktop (Windows/Steam) must keep working from the same code.
- If after Stage 1 you find the phone goal cannot be met in a reasonable way, stop and write that in `docs/SDL3_RESULTADO.md`. That is a valid result.

## Hard rules

1. Work on a new branch `codex/sdl3-port` made from `claude/optimizacion-pr36`. Do not push to `main`. Do not touch `release/DelveOrDefend-windows.zip` (the public zip). Do not open a PR unless asked.
2. The SFML build must keep working the whole time (`dungeon_sfml.cpp`). The port is behind a switch (for example `-DDQ_BACKEND_SDL3`) until it passes every check. Delete nothing from the SFML path.
3. No gameplay change: the game `rng` stream, balance, saves, prices, art, animation timing and sounds stay exactly as they are. New code never draws from `rng`.
4. The Windows exe must stay **one standalone file**: static link, only system DLLs, fullscreen with no black bars, same save folder `DungeonOfTheDemonQueen`. The exe has never been run on Windows by us, so say so in every report.
5. All game code stays C++. Python is only for art and packaging.
6. New strings need ES/PT/FR in `TR_TABLE`. Player zip contains only the exe and `README.txt` (CRLF). Tests and tools stay in the repo.
7. Use throwaway profiles (`XDG_DATA_HOME=$(mktemp -d)`), never real saves.
8. Reply to the user in short, plain English or Spanish, and say what was measured and what was not.

## Stage 0: inventory (no code changes)

List every SFML dependency by area, with file and count: window/events/gamepad, `sf::RenderTexture` (9 uses: `wallTex`, `bgTex`, `lightTex`, bar cache in `world.hpp`), `sf::Shader` (white flash in `src/art.hpp`), text/fonts (embedded font, `textWidth` cache, the glyph-cache leak rule in `CLAUDE.md`), sprites and views (800x520 game units scaled to any screen), audio (`sf::SoundBuffer`, `sf::Sound`, streaming music, the offline synth in `src/sfx_*.hpp`, `src/music_synth.hpp`), clipboard/time/threads. For each, name the SDL3 replacement and the risk. Write it to `docs/SDL3_INVENTARIO.md`.

## Stage 1: thin backend layer on the SFML side

Add a small wrapper (`src/gfx.hpp`) that the game calls instead of `sf::` for drawing, text, textures, render targets, views and input events. First implement it **on top of SFML** and prove all checks are identical. This stage alone has value (cleaner code) and is safe. Commit it separately.

## Stage 2: SDL3 implementation of the layer

- Window and renderer: fullscreen desktop mode with letterbox-free scaling; VSync probe like `game.hpp`; the 120 fps cap and 30 fps unfocused cap must still apply.
- Textures from the embedded PNG/JPEG blobs (`findArtBlob`), lazy loading and the existing between-frame eviction must stay. Keep decode and GPU upload separate; uploads stay on the render thread.
- Text with SDL_ttf from the embedded font (system FreeType, static). Keep the glyph/size cache bounded (never animate outline thickness).
- White flash: white-silhouette texture with `SDL_ComposeCustomBlendMode(SRC_ALPHA, ONE_MINUS_SRC_ALPHA, ADD, ZERO, ONE, ADD)` and `SDL_SetTextureAlphaModFloat`, as in `tools/sdl3_proto/proto2_sdl3.cpp`. Build silhouettes lazily and free them with their texture so memory does not grow.
- Render targets: `SDL_CreateTexture(..., SDL_TEXTUREACCESS_TARGET, ...)` for the light map and background; check the light map multiply blend looks the same.
- Audio: choose between SDL3 audio streams and keeping OpenAL Soft (LGPL, shipped as a loose DLL for Steam). Keep `audio.cue()` own-RNG rules, voice limits and priority exactly. State the choice and why.
- Input: keyboard, mouse and gamepad (`SDL_Gamepad`) must map to the same actions, with the same menu navigation.

## Acceptance (all must pass before anyone calls it done)

- `bash /tmp/verify2.sh`-style checks: `tests/game_checks.cpp` prints "Game checks passed", the balance/Loot lines are unchanged, and the fixed Demon King battle ends the same (CHECKS_SAME / DET_SAME) with **both** backends.
- `tests/art_residency.cpp`, `tools/playthrough_test.cpp` ("Playthrough passed", Story to the first boss and a 4-group Demon King invasion with save/reload) and `tools/music_flow_test.cpp` pass with the SDL3 backend.
- Pixel comparison of screenshots (menu, exploration, battle with flash, campfire, blacksmith, tavern with 4 mercenaries, Demon King, Command mode) between SFML and SDL3: report max and mean difference per scene; explain any difference over 2/255 and fix flash/light-map ones.
- `tools/render_benchmark.cpp` on both backends: frame p50/p95/p99, RSS, first-battle load, scene memory settling after revisits. No scene may be worse than SFML by more than 5% p95 or 10 MiB RSS without a written reason.
- ASan/UBSan build with the random-input test reports nothing.
- Windows cross-build (mingw-w64 posix, static) produces one exe with only system DLL imports; report exe and zip bytes against `release/DelveOrDefend-windows-candidato.zip` (25,303,574 bytes). Say clearly that it was not run on Windows.

## Stage 3: phone target (after Stage 2 passes on desktop)

Build an Android debug APK first (SDL3 Android project, NDK, arm64-v8a; no Play Store upload). Report what is missing for iOS (needs a Mac and Xcode, which we do not have here). Cover:

- **Touch controls:** tap to select, on-screen movement for exploration (virtual stick or tap-to-walk), large buttons for battle (min 48 dp), no hover-only UI. Keyboard and gamepad must keep working.
- **Screen:** the 800x520 game space on tall phones (notch/safe area, 19.5:9). Pick letterbox vs extra-wide margins using the existing wall texture, no stretching.
- **Memory:** phones kill apps that use too much. Measure RSS and GPU texture MiB on an Android emulator or device if one exists. The embedded art is about 82 MB: check APK/AAB size (Play base limit 200 MB) and consider asset packs. Lazy loading and eviction are mandatory; consider smaller texture sets for low-RAM phones. Say what was not measured.
- **Lifecycle:** pause/resume (app goes to background), autosave on pause (`saveRun`), audio stops and resumes, back button behaviour.
- **Saves:** per-platform writable path via `SDL_GetPrefPath`; same file formats; old PC saves must load.
- **Battery and heat:** keep the 30 fps unfocused rule, add a 30 fps option, avoid redrawing the light map every frame.
- **Store rules to list (do not act on them):** AI-art disclosure, privacy policy, age rating, audio/font/art licences, target API level. The user decides.

## Deliverables

`docs/SDL3_INVENTARIO.md`, `docs/SDL3_RESULTADO.md` (decision, tables, what is unverified), the commits per stage, and, only if Stage 2 passes, a candidate zip named `release/DelveOrDefend-windows-sdl3-candidato.zip`. Update `CLAUDE.md` in a short section. Stop and ask the user before replacing the public zip or merging. Phone work only produces a debug APK for testing; never upload to a store.
