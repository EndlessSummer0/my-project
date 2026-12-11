"""Adds the 12 hero portraits (normal and awakened, art/source/portraits/, 512x512)
and the Infinite Escalation badge (art/source/badges/) to art/game/ and the
manifest. Portraits are shrunk to 256x256 and loaded one at a time by the game.
Safe to run again. Asset preparation only. Run from the project folder:
python3 art/tools/add_portraits.py
"""
import os
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
SRC = os.path.join(HERE, '..', 'source') + '/'
OUT = os.path.join(HERE, '..', 'game') + '/'
MAN = OUT + 'manifest.txt'
HEROES = ['swordsman', 'archer', 'berserker', 'mage', 'rogue', 'paladin', 'samurai', 'lancer', 'spellblade',
          'martial_artist', 'necromancer', 'runesmith']
lines = {}

def save(name, im, upp):
    im.quantize(256, method=Image.FASTOCTREE, dither=Image.NONE).save(OUT + name + '.png', optimize=True)
    lines[name] = f'{name} {im.size[0] / 2:.1f} {im.size[1] / 2:.1f} {upp:.5f} 0.0'

for h in HEROES:
    for suffix in ('', '_awake'):
        im = Image.open(SRC + 'portraits/portrait_' + h + suffix + '.png').convert('RGBA')
        assert im.size == (512, 512), (h, im.size)
        save('portrait_' + h + suffix, im.resize((256, 256), Image.LANCZOS), 1 / 256.)   # 1 unit = whole picture
im = Image.open(SRC + 'badges/icon_infinite_escalation.png').convert('RGBA')
save('badge_escalation', im, 1 / 128.)

old = [l for l in open(MAN).read().splitlines() if l.split(' ')[0] not in lines]
open(MAN, 'w').write('\n'.join(old + list(lines.values())) + '\n')
print('added', len(lines), 'pictures')
