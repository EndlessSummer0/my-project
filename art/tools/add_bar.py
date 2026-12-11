"""Adds the bar art (art/source/bar/) to art/game/ and the manifest: the bar background (JPEG),
the 12 seated and 12 campfire-rest mercenary poses, and the bartender (man and woman, 4 poses + portrait).
They have no slot in Art::slot(), so the game loads them one by one only while the bar or a campfire needs them.
Safe to run again. Asset preparation only. Run from the project folder: python3 art/tools/add_bar.py
"""
import os
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
SRC = os.path.join(HERE, '..', 'source', 'bar') + '/'
OUT = os.path.join(HERE, '..', 'game') + '/'
MAN = OUT + 'manifest.txt'
HEROES = ['swordsman', 'archer', 'berserker', 'mage', 'rogue', 'paladin', 'samurai', 'lancer', 'spellblade',
          'martial_artist', 'necromancer', 'runesmith']
lines = {}

def save(name, im, ax, ay, upp):
    im.quantize(256, method=Image.FASTOCTREE, dither=Image.NONE).save(OUT + name + '.png', optimize=True)
    lines[name] = f'{name} {ax:.1f} {ay:.1f} {upp:.5f} 0.0'

bg = Image.open(SRC + 'bar_bg.png').convert('RGB')   # the empty-floor bar (the first one, with tables, stays in the folder)
assert bg.size == (1536, 1024)
bg.save(OUT + 'bg_bar.jpg', quality=90)
lines['bg_bar'] = 'bg_bar 768.0 512.0 1.00000 0.0'
for h in HEROES:
    for kind, name in (('sit', 'bar_sit_'), ('rest', 'merc_rest_')):
        im = Image.open(SRC + f'merc_{kind}_{h}.png').convert('RGBA')
        assert im.size == (384, 384), (h, kind, im.size)
        save(name + h, im, 192, 336, 1.0)   # pivot is the floor point; the game picks the scale
for who in ('man', 'woman'):
    for pose in ('idle', 'pour', 'wave', 'polish'):
        im = Image.open(SRC + f'bartender_{who}_{pose}.png').convert('RGBA')
        assert im.size == (256, 256), (who, pose, im.size)
        save(f'bartender_{who}_{pose}', im, 128, 232, 1.0)
    im = Image.open(SRC + f'bartender_{who}_portrait.png').convert('RGBA')
    assert im.size == (512, 512)
    save(f'bartender_{who}_portrait', im.resize((256, 256), Image.LANCZOS), 128, 128, 1.0)

old = [l for l in open(MAN).read().splitlines() if l.split(' ')[0] not in lines]
open(MAN, 'w').write('\n'.join(old + list(lines.values())) + '\n')
print('added', len(lines), 'pictures')
