"""Adds the tavern room pictures from art/source/bar/rooms/ to art/game/ and the manifest:
the back room background (`bg_bar_back`), the main bar for tavern levels 2 and 4 (`bg_bar_l2`, `bg_bar_l4`; level 1 and 3
keep `bg_bar`, level 3 uses the level 2 picture) as JPEG, and the door piece for the main bar's wall (`bar_door_back`, PNG).
Backgrounds are named `bg_*` so they get no mipmaps. They have no slot in Art::slot(): the game loads one at a time
(`lazyPic`) only while the room is open. Safe to run again. Run from the project folder: python3 art/tools/add_bar_rooms.py
"""
import os
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
SRC = os.path.join(HERE, '..', 'source', 'bar', 'rooms') + '/'
OUT = os.path.join(HERE, '..', 'game') + '/'
MAN = OUT + 'manifest.txt'

lines = {}
for src, name in (('bar_back_bg.png', 'bg_bar_back'), ('bar_bg_l2.png', 'bg_bar_l2'), ('bar_bg_l4.png', 'bg_bar_l4')):
    im = Image.open(SRC + src).convert('RGB')
    assert im.size == (1536, 1024), (src, im.size)
    im.save(OUT + name + '.jpg', quality=90)
    lines[name] = f'{name} 768.0 512.0 1.00000 0.0'
door = Image.open(SRC + 'bar_door_back.png').convert('RGBA')
assert door.size == (192, 256), door.size
door.quantize(256, method=Image.Quantize.FASTOCTREE, dither=Image.Dither.NONE).save(OUT + 'bar_door_back.png', optimize=True)
lines['bar_door_back'] = 'bar_door_back 96.0 248.0 1.00000 0.0'
old = [l for l in open(MAN).read().splitlines() if l.split(' ')[0] not in lines]
open(MAN, 'w').write('\n'.join(old + list(lines.values())) + '\n')
print('Prepared', ', '.join(lines))
