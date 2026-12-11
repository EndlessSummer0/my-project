# PR36 optimization: measured on this machine (Linux, llvmpipe, 1412x918, no VSync)

Base = d1a7c69, new = d1a7c69 + PR36 patch (commit 1f7e349). Same benchmark, same flags, two runs each,
raw output in `docs/bench_pr36/`. RAM = RSS in MiB (base run1/run2 -> new run1/run2). The second new run overlapped
with a Windows build on the same CPU, so its frame times are NOT usable (RSS and texture counts are).

| Scene | RAM base | RAM new | Textures MiB |
|---|---|---|---|
| Menu | 162.0 / 163.8 | 154.6 / 156.9 | 12.0 -> 6.1 |
| Exploration | 175.0 / 175.9 | 168.3 / 170.9 | 17.6 -> 12.1 |
| Campfire | 179.0 / 180.5 | 172.5 / 173.5 | 20.2 -> 15.9 |
| Blacksmith | 188.4 / 190.9 | 183.8 / 185.1 | 25.1 -> 20.8 |
| Battle | 195.2 / 197.6 | 190.7 / 191.7 | 25.5 -> 21.2 |
| Invasion Watch | 234.4 / 236.1 | 228.8 / 235.1 | 20.5 -> 16.8 |
| Invasion Command | 228.4 / 242.1 | 234.8 / 223.0 | 20.5 -> 16.8 |

* Menu to battle: about 4-8 MiB less RAM, 4-6 MiB fewer texture MiB. Invasion Command: no proven change (peak RSS 239.4/247.9 vs 240.5/240.1; run-to-run spread is about 10 MiB, larger than any difference).
* Frame time p50 (run 1): exploration 9.0 vs 9.1 ms, battle 13.2 vs 13.1, command 12.1 vs 12.5. No FPS gain shown.
* ZIP: 26,745,739 -> 25,303,574 bytes (-5.4%); EXE 33,117,531 -> 29,526,528.
* Not measured: Windows GPU time and VRAM, a real Windows run.
