# Performance, clarity and save report

## Test conditions (measured)

- Before: commit `5ae6209` (Codex's service art, as received). After: this branch with the new lobby, altar cards, Demon King clarity, awakened builds and the reload fix.
- Same benchmark source (`tools/render_benchmark.cpp`) built into both, `-O2`, same seeds and scenes.
- Machine: cloud container, Intel Xeon 2.1 GHz, 4 cores, 16 GB RAM.
- Rendering: **llvmpipe software rendering** (no GPU). Window 1412x918, VSync off, no frame cap.
- 3 runs of each build, before and after alternating, nothing else running. Numbers are the median of the 3.
- Software rendering is not the same as a PC with integrated graphics: there, texture upload and drawing run on the GPU, so the absolute numbers will differ. Only the before/after difference means something here.

## Before / after (median of 3 runs, frame times in ms)

| Scene | Before p50 / p95 / p99 | After p50 / p95 / p99 | RAM before / after | Textures (estimate) |
|---|---|---|---|---|
| Menu | 7.3 / 8.4 / 10.9 | 7.3 / 8.3 / 10.1 | 162 / 163 MB | 12.0 MiB |
| Exploring a room | 9.3 / 11.9 / 15.1 | 9.5 / 11.6 / 13.9 | 174 / 174 MB | 17.6 MiB |
| Room change (12 rooms) | 20.2 / 24.4 / 24.4 | 21.5 / 25.2 / 25.2 | 175 / 175 MB | 17.6 MiB |
| Campfire room | 10.4 / 13.2 / 14.1 | 9.6 / 11.9 / 13.3 | 178 / 179 MB | 20.2 MiB |
| Campfire cards (24-frame fire + smith) | 14.7 / 18.8 / 20.6 | 14.8 / 18.2 / 27.8 (3 runs: 17.6-32.6) | 186 / 185 MB | 25.1 MiB |
| Blacksmith | 12.9 / 16.3 / 19.0 | 13.4 / 16.7 / 17.4 | 187 / 186 MB | 25.1 MiB |
| Battle, 3 monsters | 14.0 / 16.6 / 21.6 | 14.6 / 16.7 / 19.9 | 194 / 193 MB | 25.5 MiB |
| Battle with effects | 15.4 / 18.5 / 20.8 | 15.0 / 18.4 / 21.5 | 194 / 193 MB | 25.5 MiB |
| Demon King invasion, Watch (3 groups) | 13.7 / 18.4 / 31.7 | 13.6 / 18.5 / 34.9 | 210-212 / 210-222 MB | 20.5 MiB |
| Demon King invasion, Command (3 groups) | 13.5 / 17.1 / 28.5 | 12.7 / 17.1 / 28.5 | 217 / 219 MB | 20.5 MiB |

Startup (to the first menu frame): 592 ms before, 652 ms after in the benchmark, but a separate 8+8 run startup test gave 520-940 ms for both builds with fully overlapping ranges. Almost all of it is loading the art, which did not change. **No real difference.**

Battle start, split up (median): start 20.8 / 18.0 ms, background painting 24.4 / 22.2 ms, first frame 25.9 / 21.6 ms, second frame 15.0 / 15.7 ms.

Per-layer cost, exploring: background 3.5 ms, lights 2.7-2.9 ms, HUD 2.3 ms, sprites 0.4 ms. Battle: stage 10.8 ms, HUD 3.0 ms. Same before and after.

Two rows need their spread: the campfire-cards p99 was 18.4-28.4 ms before and 17.6-32.6 ms after over the 3 runs (same range, so noise). The Demon King Watch RAM was 210/212/212 MB before and 222/222/210 MB after. One "after" run matched "before", the texture count is identical, and the long memory soak below ends 4.5 MB *lower* after, so this looks like heap layout, not new memory. It is worth a second look if a player reports RAM growth in long invasions.

### Cost of Codex's new campfire and blacksmith animations (measured)

The "before" build above already had them, so they were measured separately against commit `60ce2e3` (the service art just before the 24-frame cycles), 3 runs each, alternating, same conditions:

| Scene | Old still art p50 / p99 | 24-frame cycles p50 / p99 | RAM old / new | Textures (estimate) |
|---|---|---|---|---|
| Campfire room | 9.8 / 12.8 | 9.7 / 13.6 | 175-177 / 176-178 MB | 17.6 / 20.2 MiB |
| Campfire cards | 14.7 / 20.4 | 15.4 / 21.0 | 177-179 / 184-185 MB | 17.6 / 25.1 MiB |
| Blacksmith | 12.9 / 16.2 | 12.9 / 18.7 | 177-179 / 185-187 MB | 17.6 / 25.1 MiB |
| Exploring (after leaving) | 9.4 / 13.7 | 9.6 / 13.4 | 173-174 / 173-174 MB | 17.6 / 17.6 MiB |

So the two cycles cost about **7.5 MiB of textures (+7 MB RAM) and about 0.5 ms a frame, only while the campfire is open**; they are freed when you leave (exploring is back to 17.6 MiB). The 24 frames and pivots must stay, so this was kept as is. On a PC with integrated graphics that is about 7.5 MB of video memory for a few seconds.

### Memory over time (enter/exit cycles: hero select, battle, Demon King, 24 times)

- Before: grows while caches fill, then flat at 228,376 KiB from cycle 11.
- After: flat at 223,824 KiB from cycle 12 to 23.
- **No leak** in either build.

## What this means

- The new screens cost nothing measurable. Differences between the builds are within run-to-run noise (a few tenths of a ms at p50; p99 moves by several ms between runs of the *same* build).
- **No optimization was applied.** No scene showed a confirmed bottleneck that would also hold on a real GPU: the biggest costs under software rendering (background, lights, stage) are pixel filling, which a GPU does far faster. Changing them would risk the look with no proof of a gain.
- Music is made in code (6 tracks, about 4.4 MB) and sound effects about 1.2 MB, so streaming long music does not apply today.

### Measured vs estimated

- Measured: frame times, RAM (RSS), startup, battle start steps, memory soak.
- Estimated: texture MiB (width x height x 4 bytes, mipmaps +1/3).
- Not measurable here: GPU time and VRAM (no GPU).

## Still to check

- **On a PC with integrated graphics:** the first frame of a battle (monster poses and background are uploaded then), the campfire cards with both 24-frame animations, and long Demon King invasions with 3+ groups (the p99 spikes of about 30 ms). Turn on the frame counter or watch for hitches there.
- **New PNG/audio files from the user's zip:** the campfire and blacksmith sets in the zip are the same files Codex already added; their cost is measured above. No new audio files were supplied, so an audio comparison is **pending**.
- **Real-player playtest: pending.** No test players were available. Everything above is from bots.

## Save and continue tests (bots, `tools/playthrough_test.cpp`)

- "Close and reopen" here means: save, throw the whole game object away, make a new one in the same program and load the save. That checks everything the save files keep, but it is not a real restart of the exe.
- Hero mode: new Story run on Normal (Swordsman, seed 424242) played to the first boss (depth 6), 10 battles, boss beaten. At every new room and before every third battle it saved, threw the game away, started a fresh game and loaded the save. Compared each time: depth, HP, mana, gold, level and XP, kills, attribute points, potions and bag, equipment, room type and theme, monsters left and their HP, hero position. All matched.
- Demon King: Persistent campaign, a 4-group invasion in Watch. At every room and group change it saved, reopened, saw the new Continue / New campaign screen, chose Continue and compared group, room, invader, DP, King HP, every defender's HP, room and XP, and kills per room. All matched after the fix below. The invasion ran to the end and was won.
- Both parts also ran clean under AddressSanitizer + UndefinedBehaviorSanitizer, plus two 15,000-frame random-input runs (seeds 11 and 12): no errors.

### Bug found and fixed

`loadKing` capped each room's kill count at 3 (one hero group). With several hero groups per invasion (from invasion 6), reloading mid-invasion lost kills. The cap is now 6 groups x 3 heroes.

## Demon King clarity checked at 800x520 (ES, PT, FR; keyboard and mouse)

- Saved-campaign screen: Continue / New campaign, arrows + Enter + Esc work.
- Room menu: places used/free, the awakened rule, why a defender can't be placed.
- Recruit: DP left after buying and which room the defender goes to, or why you can't buy.
- Room level upgrade: "Level 1 to 2 · effect" next to the price (already there).
- Trap upgrade: now shows "damage per hero 16 > 28", and the button says "trap" in every language (in Spanish, Portuguese and French both upgrade buttons used to say just "Upgrade").
- Throne: King and Queen evolve/awaken show the cursed-point price and what it does.
- Gear: the stat changes ("HP +8  ATK +3 ...") show before Confirm.
- A mouse click on the trap upgrade at 800x520 bought it (30 DP paid).
