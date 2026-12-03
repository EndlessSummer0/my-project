# Dungeon of the Demon Queen

A small dungeon game written in C++ with [SFML](https://www.sfml-dev.org/), all in a single file: `dungeon_sfml.cpp`.

This project is still in progress and will keep improving.

## Files

| File | What it is |
|------|------------|
| `dungeon_sfml.cpp` | The whole game |
| `font.otf` | Font used for in-game text |
| `_command.txt` | My personal build notes |
| `.vscode/` | VS Code settings |

## Building on Windows (MinGW / g++)

1. Download **SFML 2.6** (the MinGW build that matches your g++) from https://www.sfml-dev.org/download.php
   and unzip it into a folder called `SFML` next to `dungeon_sfml.cpp`.
2. Add MinGW to your PATH (PowerShell):
   ```powershell
   $env:Path = "C:\Program Files\CodeBlocks\MinGW\bin;" + $env:Path
   ```
3. Compile:
   ```powershell
   g++ -std=c++17 -O2 dungeon_sfml.cpp -o Testdungeon.exe -ISFML/include -LSFML/lib -lsfml-graphics -lsfml-window -lsfml-system
   ```
4. Copy these next to `Testdungeon.exe` before running it:
   - from `SFML/bin`: `sfml-graphics-2.dll`, `sfml-window-2.dll`, `sfml-system-2.dll`
   - from your MinGW `bin`: `libstdc++-6.dll`, `libgcc_s_seh-1.dll`, `libwinpthread-1.dll`
   - `font.otf`

## Building on Linux / macOS

```bash
g++ -std=c++17 -O2 dungeon_sfml.cpp -o dungeon -lsfml-graphics -lsfml-window -lsfml-system
./dungeon
```

The SFML library, `.dll` and `.exe` files are not stored in this repo (see `.gitignore`).
