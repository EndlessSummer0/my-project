"""Packs seven bar menu icons (five hearts, chest, mug) from art/source/bar/bar_menu_icons.png into one small strip,
bar_icons (7 x 32 px), so the bar loads a single picture for them. Safe to run again.
Run from the project folder: python3 art/tools/add_bar_icons.py"""
import os
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
SRC = os.path.join(HERE, '..', 'source', 'bar', 'bar_menu_icons.png')
OUT = os.path.join(HERE, '..', 'game') + '/'
MAN = OUT + 'manifest.txt'
sheet = Image.open(SRC).convert('RGBA')
cw, ch = sheet.width // 5, sheet.height // 3          # 5 columns, 3 rows
cells = [(0, 0), (1, 0), (2, 0), (3, 0), (4, 0), (0, 1), (1, 1)]   # hearts 1-5, chest, mug
strip = Image.new('RGBA', (32 * len(cells), 32), (0, 0, 0, 0))
for i, (cx, cy) in enumerate(cells):
    cell = sheet.crop((cx * cw, cy * ch, (cx + 1) * cw, (cy + 1) * ch))
    box = cell.getbbox()
    cell = cell.crop(box) if box else cell
    cell.thumbnail((30, 30), Image.LANCZOS)
    strip.paste(cell, (i * 32 + (32 - cell.width) // 2, (32 - cell.height) // 2), cell)
strip.save(OUT + 'bar_icons.png', optimize=True)
line = 'bar_icons 0.0 0.0 1.00000 0.0'
old = [l for l in open(MAN).read().splitlines() if l.split(' ')[0] != 'bar_icons']
open(MAN, 'w').write('\n'.join(old + [line]) + '\n')
print('bar_icons', strip.size, os.path.getsize(OUT + 'bar_icons.png'), 'bytes')
