"""Adds the part 3 pictures (art/source/part3/: blacksmith, Mystery map icon,
7 mini-bosses) to art/game/ and art/game/manifest.txt. Safe to run again: it
replaces its own manifest lines. Asset preparation only; the game is all C++.
Run from the project folder: python3 art/tools/add_part3.py
"""
import os, numpy as np
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
SRC = os.path.join(HERE, '..', 'source', 'part3') + '/'
OUT = os.path.join(HERE, '..', 'game') + '/'
MAN = OUT + 'manifest.txt'

def resize(im, s):
    if abs(s - 1) < 1e-3: return im
    a = np.array(im).astype(np.float32); al = a[:, :, 3:4] / 255.
    a[:, :, :3] *= al   # premultiplied, so the see-through edges stay clean
    p = Image.fromarray(np.clip(a, 0, 255).astype(np.uint8))
    p = p.resize((max(1, round(im.size[0] * s)), max(1, round(im.size[1] * s))), Image.LANCZOS)
    b = np.array(p).astype(np.float32); al = b[:, :, 3:4] / 255.
    b[:, :, :3] = np.where(al > 0, b[:, :, :3] / np.maximum(al, 1e-3), 0)
    return Image.fromarray(np.clip(b, 0, 255).astype(np.uint8))

def load(name, max_h):
    im = Image.open(SRC + name + '.png').convert('RGBA')
    im = im.crop(im.getchannel('A').point(lambda v: 255 if v > 8 else 0).getbbox())
    return resize(im, min(1.0, max_h / im.size[1]))

lines = {}
def save(name, im, ax, ay, upp, foot):
    im.quantize(256, method=Image.FASTOCTREE, dither=Image.NONE).save(OUT + name + '.png', optimize=True)
    lines[name] = f'{name} {ax:.1f} {ay:.1f} {upp:.5f} {foot:.1f}'

# mini-bosses: height in game units (normal monsters are 20-52), feet height.
# Painted facing left, kept that way (the game shows them as painted).
# Kept a little smaller than the Red Dragon (52) and the Demon Queen (50).
MINI = {'slime_king': (34, 17), 'bone_lord': (48, 18), 'swamp_matriarch': (46, 18), 'lich': (50, 14),
        'ogre_chief': (50, 18), 'forge_titan': (50, 18), 'pit_lord': (48, 18)}
for n, (units, foot) in MINI.items():
    im = load('mon_' + n, 300)
    save('mon_' + n, im, im.size[0] / 2, im.size[1], units / im.size[1], foot)

im = load('prop_blacksmith', 300)
save('prop_blacksmith', im, im.size[0] / 2, im.size[1], 44 / im.size[1], 18)
# Optional "hammer down" frame: made as wide as the normal one (the hammer moves
# but the dwarf, anvil and bucket stay), feet on the same line.
if os.path.exists(SRC + 'prop_blacksmith_hit.png'):
    units_w = im.size[0] * 44 / im.size[1]
    hit = load('prop_blacksmith_hit', 1000)
    hit = resize(hit, im.size[0] / hit.size[0])
    save('prop_blacksmith_hit', hit, hit.size[0] / 2, hit.size[1], units_w / hit.size[0], 18)

im = load('map_mystery', 117)
save('map_mystery', im, im.size[0] / 2, im.size[1] / 2, 1.0 / max(im.size), 0)

old = [l for l in open(MAN).read().splitlines() if l.split(' ')[0] not in lines]
open(MAN, 'w').write('\n'.join(old + list(lines.values())) + '\n')
print('added', len(lines), 'pictures')
