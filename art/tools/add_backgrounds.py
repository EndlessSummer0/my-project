"""Adds the big battle backgrounds from art/source/backgrounds/ (bg_<area>.webp or .png,
1536x1024 from ChatGPT, prompts in art/Art_Prompts_Backgrounds_Monsters_Rooms.pdf).

Each one is saved as art/game/bg_<area>.jpg (quality 92) and its small old
bg_<area>.png is removed. The manifest lines stay as they are. Files ending in
_alt are other versions that are kept but not used.
Run from the project folder: python3 art/tools/add_backgrounds.py
"""
import os
from PIL import Image

SRC, OUT = 'art/source/backgrounds', 'art/game'
AREAS = ['cellar', 'catacombs', 'swamp', 'crypt', 'ogrehall', 'forge', 'lair', 'hell', 'throne']

for area in AREAS:
    src = next((os.path.join(SRC, f'bg_{area}.{e}') for e in ('png', 'webp')
                if os.path.exists(os.path.join(SRC, f'bg_{area}.{e}'))), None)
    if not src:
        print(f'{area}: no new picture, keeping the old one')
        continue
    im = Image.open(src).convert('RGB')
    if im.size != (1536, 1024):
        im = im.resize((1536, 1024), Image.LANCZOS)
    im.save(os.path.join(OUT, f'bg_{area}.jpg'), quality=92, optimize=True)
    old = os.path.join(OUT, f'bg_{area}.png')
    if os.path.exists(old):
        os.remove(old)
    print(f'{area}: {os.path.getsize(os.path.join(OUT, f"bg_{area}.jpg")) // 1024} KB')
