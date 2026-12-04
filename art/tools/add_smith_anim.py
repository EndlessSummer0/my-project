"""Cuts the Blacksmith hammer animation (art/source/part3/blacksmith_anim_sheet.webp,
6x4 grid of 24 frames on a flat grey background with "01".."24" labels) into
art/game/smith_<n>.png and adds them to art/game/manifest.txt. Every frame uses
the same crop box and anchor, so the dwarf and anvil never jump. Near-duplicate
frames are dropped (the game holds the previous frame instead).
Asset preparation only; the game is all C++. Run from the project folder.
"""
import os, sys, numpy as np
from PIL import Image
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
HERE = os.path.dirname(os.path.abspath(__file__))
SRC = os.path.join(HERE, '..', 'source', 'part3', 'blacksmith_anim_sheet.webp')
OUT = os.path.join(HERE, '..', 'game') + '/'
MAN = OUT + 'manifest.txt'
CW, CH, CROP_H = 256, 284, 258          # cell size; the label sits below CROP_H
BG = np.array([38, 38, 42])
TARGET_H = 190                          # pixels tall after scaling (shown ~170 px at 1080p)
UNITS_H = 44                            # same height in game units as prop_blacksmith

sheet = np.array(Image.open(SRC).convert('RGB')).astype(np.int16)

def cut(i):
    r, c = divmod(i, 6)
    cell = sheet[r * CH:r * CH + CROP_H, c * CW:(c + 1) * CW]
    near = np.abs(cell - BG).sum(2) < 30
    # background = near-grey pixels connected to the cell border (grown step by step)
    bgm = np.zeros_like(near)
    bgm[0, :] = near[0, :]; bgm[-1, :] = near[-1, :]; bgm[:, 0] = near[:, 0]; bgm[:, -1] = near[:, -1]
    while True:
        g = bgm.copy()
        g[1:] |= bgm[:-1]; g[:-1] |= bgm[1:]; g[:, 1:] |= bgm[:, :-1]; g[:, :-1] |= bgm[:, 1:]
        g &= near
        if (g == bgm).all(): break
        bgm = g
    # enclosed pockets of exactly the background grey (gaps between arm and body) too
    pocket = np.abs(cell - BG).sum(2) < 7
    a = np.where(bgm | pocket, 0, 255).astype(np.uint8)
    # soften the cut edge: background-like pixels next to the sprite get half alpha
    rgba = np.dstack([cell.astype(np.uint8), a])
    return rgba

frames = [cut(i) for i in range(24)]
# line up every frame with frame 1 using the bottom part (anvil, bucket, feet)
ref = frames[0][150:, :, 3] > 0
shifts = []
for f in frames:
    best = (1e9, 0, 0)
    for dy in range(-6, 7):
        for dx in range(-6, 7):
            m = np.roll(np.roll(f[:, :, 3] > 0, dy, 0), dx, 1)[150:]
            best = min(best, ((m ^ ref).sum(), dy, dx))
    shifts.append(best[1:])
print('shifts', shifts)
frames = [np.roll(np.roll(f, dy, 0), dx, 1) for f, (dy, dx) in zip(frames, shifts)]
alpha = np.zeros(frames[0].shape[:2], bool)
for f in frames: alpha |= f[:, :, 3] > 0
ys, xs = np.where(alpha)
y0, y1, x0, x1 = ys.min(), ys.max() + 1, xs.min(), xs.max() + 1
s = TARGET_H / (y1 - y0)
W, H = round((x1 - x0) * s), TARGET_H

def resize(rgba):
    a = rgba.astype(np.float32); al = a[:, :, 3:4] / 255.
    a[:, :, :3] *= al
    p = Image.fromarray(np.clip(a, 0, 255).astype(np.uint8)).resize((W, H), Image.LANCZOS)
    b = np.array(p).astype(np.float32); al = b[:, :, 3:4] / 255.
    b[:, :, :3] = np.where(al > 0, b[:, :, :3] / np.maximum(al, 1e-3), 0)
    return Image.fromarray(np.clip(b, 0, 255).astype(np.uint8))

imgs = [resize(f[y0:y1, x0:x1]) for f in frames]
# drop near-duplicates of the previous kept frame
keep = [0]
for i in range(1, 24):
    diff = np.abs(np.array(imgs[i]).astype(int) - np.array(imgs[keep[-1]]).astype(int)).mean()
    if diff > 1.2: keep.append(i)
print('kept frames', [k + 1 for k in keep])
lines = {}
for n in range(24):
    p = OUT + f'smith_{n}.png'
    if os.path.exists(p): os.remove(p)
for n, i in enumerate(keep):
    name = f'smith_{n}'
    imgs[i].quantize(256, method=Image.FASTOCTREE, dither=Image.NONE).save(OUT + name + '.png', optimize=True)
    lines[name] = f'{name} {W / 2:.1f} {H:.1f} {UNITS_H / H:.5f} 18.0'
# the game plays the 24 source steps; this table says which kept frame shows on each step
open(OUT + 'smith_steps.txt', 'w').write(' '.join(str(max(n for n, k in enumerate(keep) if k <= i)) for i in range(24)) + '\n')
old = [l for l in open(MAN).read().splitlines() if not l.startswith('smith_')]
open(MAN, 'w').write('\n'.join(old + list(lines.values())) + '\n')
print('added', len(lines), 'frames', W, 'x', H)
