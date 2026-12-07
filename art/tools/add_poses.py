"""Adds the static battle poses (art/source/poses/: attack, special, hurt and
defeated for the 12 heroes and the 12 monsters) to art/game/ and
art/game/manifest.txt. Safe to run again: it replaces only its own lines.
Asset preparation only; the game is all C++.

Heroes:   hero_<cls>_attack / _skill / _hurt replace the old pictures, and
          hero_<cls>_defeated is new. Run tools/inbetween_heroes.py afterwards
          to remake the in-between frames from them.
Monsters: mon_<kind>_attack / _special / _hurt / _defeated, all turned to face
          left (towards the hero), so the game shows them as painted.

Run from the project folder: python3 art/tools/add_poses.py
"""
import os
import numpy as np
import cv2
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
SRC = os.path.join(HERE, '..', 'source', 'poses') + '/'
OUT = os.path.join(HERE, '..', 'game') + '/'
MAN = OUT + 'manifest.txt'

HEROES = ['swordsman', 'archer', 'berserker', 'mage', 'rogue', 'paladin', 'samurai', 'lancer', 'spellblade',
          'martial_artist', 'necromancer', 'runesmith']
MONSTERS = ['slime', 'bat', 'skeleton', 'lizard', 'shaman', 'wraith', 'ogre', 'golem', 'dragon', 'demon', 'queen', 'mimic']
HERO_PX = 6.5      # pixels per game unit, like the old hero pictures (upp 0.15385)
MON_PX = 7.0
# Source poses painted facing right; they are mirrored so every monster pose faces left.
MIRROR = {('skeleton', 'special'), ('lizard', 'attack'), ('lizard', 'special'), ('lizard', 'defeated'),
          ('dragon', 'attack'), ('dragon', 'special'), ('dragon', 'hurt'), ('dragon', 'defeated'),
          ('queen', 'attack'), ('queen', 'special'), ('mimic', 'attack'), ('mimic', 'special')}
# Game units per source pixel for each hero, measured once by matching the new hurt pose to
# the old hurt and idle pictures (the old hurt pictures are replaced, so it is fixed here).
HERO_UNITS = {'swordsman': 0.09983, 'archer': 0.0993, 'berserker': 0.10027, 'mage': 0.10332, 'rogue': 0.10407,
              'paladin': 0.09719, 'samurai': 0.10411, 'lancer': 0.10215, 'spellblade': 0.09217,
              'martial_artist': 0.10345, 'necromancer': 0.09545, 'runesmith': 0.10694}
# Hand-tuned size fixes per (name, pose), so heads keep the idle picture's size.
SIZE_FIX = {('swordsman', 'attack'): 0.9, ('swordsman', 'special'): 0.8,
            ('samurai', 'attack'): 0.88, ('samurai', 'special'): 0.88, ('samurai', 'hurt'): 0.92, ('samurai', 'defeated'): 0.92,
            ('mage', 'attack'): 0.9, ('mage', 'special'): 0.9, ('spellblade', 'attack'): 0.95,
            ('martial_artist', 'attack'): 0.9, ('martial_artist', 'special'): 0.92, ('martial_artist', 'hurt'): 0.92,
            ('martial_artist', 'defeated'): 0.92, ('runesmith', 'attack'): 0.88, ('runesmith', 'hurt'): 0.92,
            ('runesmith', 'defeated'): 0.92,
            'skeleton': 1.12, 'ogre': 1.08, 'mimic': 1.2}

manifest = {}
for line in open(MAN).read().splitlines():
    p = line.split()
    try:
        manifest[p[0]] = tuple(map(float, p[1:5]))
    except (ValueError, IndexError):
        pass


def rgba(path):
    return np.array(Image.open(path).convert('RGBA'))


def body(a):
    """Box (x, y, w, h) of the biggest solid piece: the figure without loose effects."""
    m = (a[:, :, 3] > 128).astype(np.uint8)
    n, _, st, _ = cv2.connectedComponentsWithStats(m, 8)
    i = 1 + int(np.argmax(st[1:, 4]))
    return st[i][:4]


def old_height(name):
    """Height of an existing picture's figure, in game units."""
    x, y, w, h = body(rgba(OUT + name + '.png'))
    return h * manifest[name][2]


def resize(a, s):
    al = a[:, :, 3:4].astype(np.float32) / 255.
    pre = a.astype(np.float32)
    pre[:, :, :3] *= al                      # premultiplied, so the see-through edges stay clean
    size = (max(1, round(a.shape[1] * s)), max(1, round(a.shape[0] * s)))
    b = cv2.resize(pre, size, interpolation=cv2.INTER_AREA)
    al = b[:, :, 3:4] / 255.
    b[:, :, :3] = np.where(al > 0, b[:, :, :3] / np.maximum(al, 1e-3), 0)
    return np.clip(np.rint(b), 0, 255).astype(np.uint8)


def anchor(a, lying):
    """Anchor pixel: under the middle of the body, at the lowest solid row."""
    x, y, w, h = body(a)
    if lying:
        return x + w / 2, y + h
    solid = a[y:y + h, x:x + w, 3] > 128
    band = solid[int(h * 0.35):int(h * 0.8)]     # torso and hips, where effects rarely reach
    cols = np.nonzero(band)[1]
    cx = x + (float(np.median(cols)) if len(cols) else w / 2)
    return cx, y + h


lines = {}


def save(name, a, ax, ay, upp, foot):
    pad = 2
    a = np.pad(a, ((pad, pad), (pad, pad), (0, 0)))
    Image.fromarray(a).quantize(256, method=Image.FASTOCTREE, dither=Image.NONE).save(OUT + name + '.png', optimize=True)
    lines[name] = f'{name} {ax + pad:.1f} {ay + pad:.1f} {upp:.5f} {foot:.1f}'


def src(who, pose):
    a = rgba(f'{SRC}{who}_{pose}.webp')
    return a


for cls in HEROES:
    who = 'hero_' + cls
    hurt = src(who, 'hurt')
    for pose, game in (('attack', 'attack'), ('special', 'skill'), ('hurt', 'hurt'), ('defeated', 'defeated')):
        a = src(who, pose) if pose != 'hurt' else hurt
        units = HERO_UNITS[cls] * SIZE_FIX.get((cls, pose), 1.0)
        a = resize(a, units * HERO_PX)
        ax, ay = anchor(a, pose == 'defeated')
        save(f'hero_{cls}_{game}', a, ax, ay, 1 / HERO_PX, 18.5 if pose == 'defeated' else 17.0)

for kind in MONSTERS:
    who = 'mon_' + kind
    idle_h = old_height(who)
    foot = manifest[who][3]
    poses = {p: src(who, p) for p in ('attack', 'special', 'hurt', 'defeated')}
    # The tallest standing pose matches the idle picture.
    tallest = max(body(poses[p])[3] for p in ('attack', 'special', 'hurt'))
    for pose, a in poses.items():
        units = idle_h / tallest * SIZE_FIX.get((kind, pose), SIZE_FIX.get(kind, 1.0))
        if (kind, pose) in MIRROR:
            a = a[:, ::-1].copy()
        a = resize(a, units * MON_PX)
        ax, ay = anchor(a, pose == 'defeated')
        save(f'{who}_{pose}', a, ax, ay, 1 / MON_PX, 18.0 if pose == 'defeated' else foot)

keep = [l for l in open(MAN).read().splitlines() if l.split(' ')[0] not in lines]
open(MAN, 'w').write('\n'.join(keep + list(lines.values())) + '\n')
print('added', len(lines), 'pictures')
