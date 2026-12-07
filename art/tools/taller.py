"""Bridge between the game's pictures and the "Taller de Sprites" editor (an offline HTML
sprite editor). Asset preparation only; the game is all C++.

  export  Makes editor projects (.sprites.json) from the game's pictures, with every frame
          lined up on the feet and the pivot on the feet, ready to open with "Abrir proyecto".
            python3 art/tools/taller.py export paladin skill      one hero pose
            python3 art/tools/taller.py export paladin            all poses of one hero
            python3 art/tools/taller.py export slime              one monster (idle + 4 poses)
            python3 art/tools/taller.py export all                everything
          Projects go to art/taller/ (or --out DIR).

  import  Puts edited frames back into art/game/ and the manifest. Takes what the editor
          exports: the animation ZIP ("Exportar animación ZIP"), the atlas ZIP, or a saved
          project (.sprites.json). Only frames that changed are written.
            python3 art/tools/taller.py import paladin-skill-animacion.zip

          Afterwards rebuild art_data.hpp (see CLAUDE.md, "To change or add art").

The project name says which pictures the frames are, so keep it as exported:
  "hero <class> <pose>"  frames: idle, the in-betweens <pose>_0.._3, then the pose itself
  "monster <kind>"       frames: idle, attack, special, hurt, defeated
Each frame is saved back at its own picture's size, so the in-betweens stay small.
"""
import argparse
import base64
import io
import json
import os
import sys
import zipfile

import numpy as np
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
ART = os.path.join(HERE, '..', 'game')
MAN = os.path.join(ART, 'manifest.txt')
OUT = os.path.join(HERE, '..', 'taller')

HEROES = ['swordsman', 'archer', 'berserker', 'mage', 'rogue', 'paladin', 'samurai', 'lancer', 'spellblade',
          'martial_artist', 'necromancer', 'runesmith']
HERO_POSES = ['attack', 'skill', 'hurt', 'focus', 'guard', 'defeated']
MONSTERS = ['slime', 'bat', 'skeleton', 'lizard', 'shaman', 'wraith', 'ogre', 'golem', 'dragon', 'demon', 'queen', 'mimic']
MON_POSES = ['attack', 'special', 'hurt', 'defeated']
FRAME_MS = 90
MAX_SIDE = 1024


def read_manifest():
    lines = open(MAN).read().splitlines()
    m = {}
    for line in lines:
        p = line.split()
        if len(p) >= 5 and not line.startswith('#'):
            m[p[0]] = tuple(map(float, p[1:5]))
    return lines, m


def frame_names(project, manifest):
    """Game picture names, in frame order, for a project name like 'hero paladin skill'."""
    p = project.split()
    if len(p) == 3 and p[0] == 'hero' and p[1] in HEROES and p[2] in HERO_POSES:
        cls, pose = p[1], p[2]
        names = [f'hero_{cls}_idle'] + [f'pose_{cls}_{pose}_{i}' for i in range(4)] + [f'hero_{cls}_{pose}']
    elif len(p) == 2 and p[0] == 'monster' and p[1] in MONSTERS:
        names = [f'mon_{p[1]}'] + [f'mon_{p[1]}_{pose}' for pose in MON_POSES]
    else:
        sys.exit(f'Unknown project name "{project}". Keep the name the project was exported with, '
                 f'like "hero paladin skill" or "monster slime".')
    return [n for n in names if n in manifest]


def load_rgba(name):
    return np.array(Image.open(os.path.join(ART, name + '.png')).convert('RGBA'))


def resize(a, s):
    """Premultiplied resize, so see-through edges stay clean."""
    if abs(s - 1) < 1e-6:
        return a
    al = a[:, :, 3:4].astype(np.float32) / 255.
    pre = a.astype(np.float32)
    pre[:, :, :3] *= al
    size = (max(1, round(a.shape[1] * s)), max(1, round(a.shape[0] * s)))
    b = np.array(Image.fromarray(pre[:, :, :3].clip(0, 255).astype(np.uint8)).resize(size, Image.LANCZOS)).astype(np.float32)
    al2 = np.array(Image.fromarray(a[:, :, 3]).resize(size, Image.LANCZOS)).astype(np.float32)
    rgb = np.where(al2[:, :, None] > 0, b / np.maximum(al2[:, :, None] / 255., 1e-3), 0)
    return np.dstack([np.clip(rgb, 0, 255), al2]).round().astype(np.uint8)


def layout(names, manifest):
    """Shared canvas: px per unit (the sharpest frame's), size, and the pivot (feet) in pixels."""
    ppu = max(1 / manifest[n][2] for n in names)
    boxes = []
    for n in names:
        ax, ay, upp, foot = manifest[n]
        s = upp * ppu
        w, h = Image.open(os.path.join(ART, n + '.png')).size
        dy = (foot - 17) * ppu          # feet lower than usual (defeated poses lie on the floor)
        boxes.append((-ax * s, -ay * s + dy, (w - ax) * s, (h - ay) * s + dy))
    left = min(b[0] for b in boxes); top = min(b[1] for b in boxes)
    right = max(b[2] for b in boxes); bottom = max(b[3] for b in boxes)
    pad = 24
    w, h = int(np.ceil(right - left)) + 2 * pad, int(np.ceil(bottom - top)) + 2 * pad
    if max(w, h) > MAX_SIDE:
        sys.exit(f'Canvas {w}x{h} is bigger than the editor allows ({MAX_SIDE} px).')
    return ppu, (w, h), (round(pad - left), round(pad - top))


def place(name, manifest, ppu, size, pivot):
    ax, ay, upp, foot = manifest[name]
    s = upp * ppu
    a = resize(load_rgba(name), s)
    canvas = Image.new('RGBA', size)
    x = round(pivot[0] - ax * s)
    y = round(pivot[1] - ay * s + (foot - 17) * ppu)
    canvas.alpha_composite(Image.fromarray(a), (x, y)) if x >= 0 and y >= 0 else canvas.paste(Image.fromarray(a), (x, y))
    return np.array(canvas)


def data_url(a):
    buf = io.BytesIO()
    Image.fromarray(a).save(buf, 'PNG', optimize=True)
    return 'data:image/png;base64,' + base64.b64encode(buf.getvalue()).decode()


def export(project, out):
    _, manifest = read_manifest()
    names = frame_names(project, manifest)
    ppu, size, pivot = layout(names, manifest)
    frames = []
    for i, n in enumerate(names):
        frames.append({'ms': 160 if i in (0, len(names) - 1) else FRAME_MS, 'event': '',
                       'pngs': [data_url(place(n, manifest, ppu, size, pivot))], 'masks': [None], 'vectors': [[]]})
    data = {'format': 'taller-sprites-v3', 'name': project, 'width': size[0], 'height': size[1],
            'pivot': {'x': pivot[0], 'y': pivot[1]},
            'layers': [{'name': 'Capa 1', 'visible': True, 'locked': False, 'opacity': 100, 'blend': 'source-over',
                        'filter': 'none', 'amount': 50, 'maskMode': 'alpha'}],
            'frames': frames}
    os.makedirs(out, exist_ok=True)
    path = os.path.join(out, project.replace(' ', '-') + '.sprites.json')
    json.dump(data, open(path, 'w'))
    print(f'{path}: {len(frames)} frames ({", ".join(names)})')


def png(raw):
    return np.array(Image.open(io.BytesIO(raw)).convert('RGBA'))


def from_url(url):
    return png(base64.b64decode(url.split(',', 1)[1]))


def read_export(path):
    """(project name, pivot, [frame RGBA]) from an animation ZIP, an atlas ZIP or a project JSON."""
    if path.endswith('.zip'):
        z = zipfile.ZipFile(path)
        files = z.namelist()
        if 'animacion.json' in files:
            d = json.loads(z.read('animacion.json'))
            frames = [png(z.read(f['file'])) for f in d['frames']]
        elif 'atlas.json' in files:
            d = json.loads(z.read('atlas.json'))
            sheet = png(z.read(d['image']))
            frames = [sheet[f['y']:f['y'] + f['h'], f['x']:f['x'] + f['w']] for f in d['frames']]
        else:
            sys.exit('This ZIP is not an export from the editor (no animacion.json or atlas.json).')
    else:
        d = json.load(open(path))
        if d.get('format') not in ('taller-sprites-v2', 'taller-sprites-v3'):
            sys.exit('Not a Taller de Sprites project.')
        layers = d['layers']
        if any(l.get('blend', 'source-over') != 'source-over' or l.get('filter', 'none') != 'none' for l in layers) or \
                any(m for f in d['frames'] for m in (f.get('masks') or [])) or \
                any(v for f in d['frames'] for v in (f.get('vectors') or [])):
            sys.exit('This project uses blend modes, filters, masks or editable shapes. '
                     'Export it with "Exportar animación ZIP" and import the ZIP instead.')
        frames = []
        for f in d['frames']:
            img = Image.new('RGBA', (d['width'], d['height']))
            for layer, url in zip(layers, f['pngs']):
                if not layer.get('visible', True):
                    continue
                a = from_url(url)
                a[:, :, 3] = (a[:, :, 3].astype(np.float32) * layer.get('opacity', 100) / 100).astype(np.uint8)
                img.alpha_composite(Image.fromarray(a))
            frames.append(np.array(img))
    return d['name'], (d['pivot']['x'], d['pivot']['y']), frames


def save_picture(name, a, anchor, upp, foot):
    ys, xs = np.nonzero(a[:, :, 3] > 2)
    if len(xs) == 0:
        sys.exit(f'Frame for {name} is empty.')
    left, top = max(0, xs.min() - 2), max(0, ys.min() - 2)
    right, bottom = min(a.shape[1], xs.max() + 3), min(a.shape[0], ys.max() + 3)
    crop = a[top:bottom, left:right]
    Image.fromarray(crop).quantize(256, method=Image.FASTOCTREE, dither=Image.NONE).save(
        os.path.join(ART, name + '.png'), optimize=True)
    return f'{name} {anchor[0] - left:.1f} {anchor[1] - top:.1f} {upp:.5f} {foot:.1f}'


def do_import(path, force):
    project, pivot, frames = read_export(path)
    lines, manifest = read_manifest()
    names = frame_names(project, manifest)
    if len(frames) != len(names):
        sys.exit(f'"{project}" should have {len(names)} frames ({", ".join(names)}), but the file has {len(frames)}. '
                 f'Keep the frame count: the game shows exactly these pictures.')
    ppu, size, old_pivot = layout(names, manifest)
    new = {}
    for n, a in zip(names, frames):
        if a.shape[:2] != (size[1], size[0]):
            sys.exit(f'Canvas size changed ({a.shape[1]}x{a.shape[0]}, expected {size[0]}x{size[1]}). Keep the size.')
        if not force:
            old = place(n, manifest, ppu, size, old_pivot)
            # Only treat it as changed if the pivot moved or real pixels changed.
            # Compared with see-through colours weighted by their alpha: browsers change the colour of
            # nearly invisible pixels when they save a PNG.
            def pre(x):
                x = x.astype(np.float32)
                return np.dstack([x[:, :, :3] * x[:, :, 3:4] / 255., x[:, :, 3]])
            diff = np.abs(pre(old) - pre(a))
            if tuple(pivot) == tuple(old_pivot) and (diff.max(axis=2) > 24).sum() < 20:
                continue
        _, _, upp, foot = manifest[n]
        s = 1 / (upp * ppu)          # back to this picture's own size
        small = resize(a, s)
        anchor = (pivot[0] * s, (pivot[1] - (foot - 17) * ppu) * s)
        new[n] = save_picture(n, small, anchor, upp, foot)
        print('updated', n)
    if not new:
        print('Nothing changed.')
        return
    lines = [l for l in lines if l.split(' ')[0] not in new] + list(new.values())
    open(MAN, 'w').write('\n'.join(lines) + '\n')
    print(f'{len(new)} pictures updated. Now rebuild art_data.hpp.')


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest='cmd', required=True)
    e = sub.add_parser('export')
    e.add_argument('who', help='a hero class, a monster kind, or "all"')
    e.add_argument('pose', nargs='?', help='hero pose: ' + ', '.join(HERO_POSES))
    e.add_argument('--out', default=OUT)
    i = sub.add_parser('import')
    i.add_argument('file')
    i.add_argument('--force', action='store_true', help='write every frame, even unchanged ones')
    a = ap.parse_args()
    if a.cmd == 'import':
        do_import(a.file, a.force)
        return
    if a.who == 'all':
        projects = [f'hero {c} {p}' for c in HEROES for p in HERO_POSES] + [f'monster {m}' for m in MONSTERS]
    elif a.who in HEROES:
        projects = [f'hero {a.who} {p}' for p in ([a.pose] if a.pose else HERO_POSES)]
    elif a.who in MONSTERS:
        projects = [f'monster {a.who}']
    else:
        sys.exit('Unknown hero or monster: ' + a.who)
    for p in projects:
        export(p, a.out)


if __name__ == '__main__':
    main()
