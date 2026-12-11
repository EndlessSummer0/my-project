"""Imports the tavern art of the V4 batch: the boss trophy plaques (one atlas, 3x4 of 128 px plus the Mimic King in a fifth row) and the bartenders'
laugh / offer-mug poses. The back-room props (dice table, training dummy, weapon rack) are imported as bar_prop_*; the pets stay in art/source/bar/tavern_v4/ for later.
Safe to run again. Run from the project folder: python3 art/tools/add_tavern_v4.py"""
import os
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
SRC = os.path.join(HERE, '..', 'source', 'bar', 'tavern_v4') + '/'
OUT = os.path.join(HERE, '..', 'game') + '/'
MAN = OUT + 'manifest.txt'
lines = {}
def put(name, img, ax, ay):
    img.save(OUT + name + '.png', optimize=True)
    lines[name] = '%s %.1f %.1f 1.00000 0.0' % (name, ax, ay)
    print(name, img.size, os.path.getsize(OUT + name + '.png'), 'bytes')
atlas = Image.open(SRC + 'trophies_atlas.png').convert('RGBA')
if atlas.height == 512:   # 13th plaque (Mimic King) goes in a fifth row, first column
    big = Image.new('RGBA', (384, 640), (0, 0, 0, 0)); big.alpha_composite(atlas, (0, 0))
    big.alpha_composite(Image.open(SRC + 'trophy_mimic_king.png').convert('RGBA'), (0, 512)); atlas = big
put('bar_trophies', atlas.quantize(256, method=Image.FASTOCTREE, dither=Image.NONE).convert('RGBA') if False else atlas, 0, 0)
for who in ('man', 'woman'):
    for pose in ('laugh', 'offer_mug'):
        put('bartender_%s_%s' % (who, pose), Image.open(SRC + 'bartender_%s_%s.png' % (who, pose)).convert('RGBA'), 128.0, 232.0)
for name, src in (('bar_prop_dice', 'bar_dice_card_table'), ('bar_prop_dummy', 'tavern_sparring_dummy'), ('bar_prop_rack', 'bar_upgrade_weapon_rack'), ('bar_prop_spar_rack', 'tavern_sparring_rack')):
    im = Image.open(SRC + src + '.png').convert('RGBA')
    box = im.getchannel('A').getbbox()
    put(name, im, im.width / 2.0, float(box[3]))   # anchor: middle of the feet (bottom edge of the drawing)
old = [l for l in open(MAN).read().splitlines() if l.split(' ')[0] not in lines]
open(MAN, 'w').write('\n'.join(old + list(lines.values())) + '\n')
