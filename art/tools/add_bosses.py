"""Adds the 5 new bosses (art/source/bosses/: Demon King, Vampire Lord, Great Goblin
Shaman, Mimic King and the Red Dragon's Magma form) to art/game/ and
art/game/manifest.txt. Safe to run again: it replaces only its own lines.
Asset preparation only; the game is all C++.

Each character's 5 pictures share one scale (they were painted on the same
384x384 grid), so the poses keep the idle picture's size.
  mon_<name>            idle (the Magma form is mon_dragon_magma_idle)
  mon_<name>_attack / _special / _hurt / _defeated

All face left like the other monster poses, except the Magma idle, which faces
right like mon_dragon (the game flips it).

Run from the project folder: python3 art/tools/add_bosses.py
"""
import os
import cv2
import numpy as np
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
SRC = os.path.join(HERE, '..', 'source', 'bosses') + '/'
OUT = os.path.join(HERE, '..', 'game') + '/'
MAN = OUT + 'manifest.txt'
MON_PX = 7.0
FOOT = 18.0

# name: (folder, idle height in game units, [idle, attack, special, hurt, defeated] files, mirror)
BOSSES = {
    'demon_king': ('01_Rey_Demonio', 52.0, ['01_Rey_Demonio_Espera', '02_Rey_Demonio_Ataque_v2', '03_Rey_Demonio_Corona',
                                            '04_Rey_Demonio_Herido', '05_Rey_Demonio_Derrotado'], set()),
    'vampire_lord': ('02_Senor_Vampiro', 48.0, ['01_Senor_Vampiro_Espera', '02_Senor_Vampiro_Ataque_v2', '03_Vampiro_Festin',
                                                '04_Senor_Vampiro_Herido', '05_Senor_Vampiro_Derrotado'], set()),
    'goblin_elder': ('03_Chaman_Goblin', 46.0, ['01_Chaman_Goblin_Espera', '02_Chaman_Goblin_Ataque_v2', '03_Chaman_Mal_de_Ojo',
                                                '04_Chaman_Goblin_Herido', '05_Chaman_Goblin_Derrotado'], set()),
    'mimic_king': ('04_Rey_Mimico', 36.0, ['01_Rey_Mimico_Espera', '02_Rey_Mimico_Ataque_v2', '03_Mimico_Caparazon',
                                           '04_Rey_Mimico_Herido', '05_Rey_Mimico_Derrotado'], set()),
    # Painted facing right: the poses are mirrored to face left, the idle stays like mon_dragon.
    'dragon_magma': ('05_Dragon_Magma', 50.0, ['01_Dragon_Rojo_Fase_Magma', '02_Dragon_Barrenazo', '03_Dragon_Aliento',
                                               '04_Dragon_Magma_Herido', '05_Dragon_Magma_Derrotado'],
                     {'attack', 'special', 'hurt', 'defeated'}),
}
def body(a):
    """Box (x, y, w, h) of the biggest solid piece: the figure without loose effects."""
    m = (a[:, :, 3] > 128).astype(np.uint8)
    n, _, st, _ = cv2.connectedComponentsWithStats(m, 8)
    i = 1 + int(np.argmax(st[1:, 4]))
    return st[i][:4]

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


POSES = ['idle', 'attack', 'special', 'hurt', 'defeated']

lines = {}


def save(name, a, ax, ay, upp, foot):
    ys, xs = np.nonzero(a[:, :, 3] > 8)          # crop the empty canvas around the figure
    x0, y0 = xs.min(), ys.min()
    a = a[y0:ys.max() + 1, x0:xs.max() + 1]
    ax, ay = ax - x0, ay - y0
    pad = 2
    a = np.pad(a, ((pad, pad), (pad, pad), (0, 0)))
    Image.fromarray(a).quantize(256, method=Image.FASTOCTREE, dither=Image.NONE).save(OUT + name + '.png', optimize=True)
    lines[name] = f'{name} {ax + pad:.1f} {ay + pad:.1f} {upp:.5f} {foot:.1f}'


for name, (folder, height, files, mirror) in BOSSES.items():
    pics = [np.array(Image.open(f'{SRC}{folder}/{f}.png').convert('RGBA')) for f in files]
    scale = height * MON_PX / body(pics[0])[3]
    for pose, a in zip(POSES, pics):
        if pose in mirror:
            a = a[:, ::-1].copy()
        a = resize(a, scale)
        ax, ay = anchor(a, pose == 'defeated')
        game = f'mon_{name}' if pose == 'idle' and name != 'dragon_magma' else f'mon_{name}_{pose}'
        save(game, a, ax, ay, 1 / MON_PX, FOOT)

keep = [l for l in open(MAN).read().splitlines() if l.split(' ')[0] not in lines]
open(MAN, 'w').write('\n'.join(keep + list(lines.values())) + '\n')
print('added', len(lines), 'pictures')
