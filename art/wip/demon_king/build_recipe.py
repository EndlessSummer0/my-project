"""Writes demon_king.personaje.json, the editable recipe for the Taller de Sprites v4 engine.
Work in progress, not used by the game. Facing LEFT like the other monster poses.
Run: python3 art/wip/demon_king/build_recipe.py
"""
import json
import math
import os

HERE = os.path.dirname(os.path.abspath(__file__))
W, H = 384, 384
HIP = (250, 246)          # hip centre in canvas pixels
FOOT = (250, 360)         # ground pivot

OUT = 'ink'               # outline colour
LINE = 7

pal = {
    # colours taken from the Demon Queen's sprite so the two read as a pair
    'ink': '#240416',
    'skin': '#c9afd2', 'skin2': '#7a5a8c', 'skinlit': '#efe0f4',
    'hair': '#4b1d41', 'hair2': '#1c0618',
    'horn': '#5c2a58', 'horn2': '#1e0a1c', 'hornlit': '#8f5486',
    'steel': '#6c244d', 'steel2': '#2c0a28', 'steellit': '#97456f', 'steelhi': '#d79ab4',
    'gold': '#f7cc62', 'gold2': '#b0671e', 'goldhi': '#fff2b8',
    'red': '#aa2b67', 'red2': '#4b0d30', 'redlit': '#d4588a',
    'eye': '#ff3a5a', 'eyeglow': '#ff3a6a66', 'core': '#ffe0ea',
    'gem': '#ff2f63', 'gem2': '#7a0a2e',
    'blade': '#5e3a62', 'blade2': '#22101f', 'rune': '#ff4a7a', 'runeglow': '#ff3a6a55',
    'smear': '#ff4a8ab0', 'smear2': '#ff9ac000', 'smearcore': '#ffe0f0f0', 'smearcore2': '#ffb0d000',
    'leather': '#4b1d41', 'leather2': '#1c0618',
    'shade': '#0a061033',
}


def poly(points, fill, to=None, stroke=None, line=None):
    s = {'kind': 'poly', 'points': [[round(x, 1), round(y, 1)] for x, y in points], 'fill': fill}
    if to:
        s['to'] = to
    if stroke:
        s['stroke'] = stroke
        s['line'] = line or LINE
    return s


def ell(cx, cy, rx, ry, fill, to=None, stroke=None, line=None):
    s = {'kind': 'ellipse', 'box': [cx, cy, rx, ry], 'fill': fill}
    if to:
        s['to'] = to
    if stroke:
        s['stroke'] = stroke
        s['line'] = line or LINE
    return s


def outlined(points, fill, to=None):
    return poly(points, fill, to, OUT, LINE)


def tri(x, y, w, h, fill, to=None, lean=0.0):
    """Spike pointing up from base centre (x, y)."""
    return poly([(x - w / 2, y), (x + lean, y - h), (x + w / 2, y)], fill, to, OUT, 5)


def scaled(shapes, k):
    out = []
    for sh in shapes:
        sh = dict(sh)
        if sh['kind'] == 'poly':
            sh['points'] = [[round(x * k, 1), round(y * k, 1)] for x, y in sh['points']]
        else:
            cx, cy, rx, ry = sh['box']
            sh['box'] = [round(cx * k, 1), round(cy * k, 1), round(rx * k, 1), round(ry * k, 1)]
        out.append(sh)
    return out


parts = []


K = 0.88   # whole-figure size, scaled around the feet


def part(pid, layer, at, shapes, parent=None):
    if parent:
        at = (at[0] * K, at[1] * K)
    else:
        at = (FOOT[0] + (at[0] - FOOT[0]) * K, FOOT[1] + (at[1] - FOOT[1]) * K)
    p = {'id': pid, 'layer': layer, 'at': [round(at[0], 1), round(at[1], 1)], 'shapes': scaled(shapes, K)}
    if parent:
        p['parent'] = parent
    parts.append(p)


L_BACK, L_BODY, L_FRONT, L_HEAD, L_FX = range(5)

# ---------------- cape (behind everything), hangs from the shoulders ----------------
cape_outer = [(-40, -2), (38, -6), (62, 22), (86, 70), (102, 124), (108, 156), (98, 172), (90, 160), (82, 180),
              (70, 162), (58, 182), (46, 164), (30, 178), (20, 156), (4, 164), (-6, 140), (-24, 104), (-38, 50)]
cape_lining = [(-26, 10), (30, 6), (52, 40), (74, 96), (84, 150), (70, 160), (56, 120), (38, 70), (6, 30)]
cape_folds = [
    poly([(40, 40), (52, 44), (74, 120), (88, 176), (80, 178), (62, 118)], 'red2', 'red2'),
    poly([(14, 60), (22, 62), (34, 130), (44, 180), (36, 182), (24, 128)], 'red2', 'red2'),
]
cape_light = [poly([(-30, 2), (-6, 0), (-10, 40), (-22, 90), (-30, 60)], 'redlit', 'red'),
              poly([(44, 6), (54, 18), (70, 60), (62, 62)], 'redlit', 'red')]
part('capa', L_BACK, (HIP[0] + 4, HIP[1] - 92),
     [outlined(cape_outer, 'red', 'red2'), poly(cape_lining, '#5f153a', 'red2')] + cape_folds + cape_light)

# ---------------- legs ----------------
def leg(dark):
    st, st2 = ('steel', 'steel2') if not dark else ('#4b1d41', '#1c0618')
    g, g2 = ('gold', 'gold2') if not dark else ('#b8913c', '#6a4012')
    return [
        outlined([(-18, -6), (18, -6), (14, 46), (-20, 46)], st, st2),                  # thigh plate
        outlined([(-22, 50), (8, 50), (-4, 86), (-32, 86)], st, st2),                   # greave
        poly([(-20, 54), (-12, 54), (-22, 82), (-28, 82)], 'steellit' if not dark else '#3e3650'),
        outlined([(-36, 82), (-2, 80), (2, 94), (-50, 96), (-56, 90), (-46, 84)], st, st2),  # sabaton
        ell(-6, 48, 13, 10, g, g2, OUT, 4),                                              # knee guard
        tri(-6, 42, 10, 14, g, g2),
    ]


def longer(shapes, k=1.2):
    out = []
    for sh in shapes:
        sh = dict(sh)
        if sh['kind'] == 'poly':
            sh['points'] = [[x, round(y * k, 1)] for x, y in sh['points']]
        else:
            cx, cy, rx, ry = sh['box']
            sh['box'] = [cx, round(cy * k, 1), rx, ry]
        out.append(sh)
    return out


part('pierna_tras', L_BACK, (HIP[0] + 22, HIP[1] - 8), longer(leg(True)))
part('pierna_del', L_BODY, (HIP[0] - 14, HIP[1] - 8), longer(leg(False)))

# ---------------- torso (anchor at hips; head and arms hang from it) ----------------
torso = [
    outlined([(-46, -88), (44, -90), (40, -60), (30, -30), (26, -4), (-26, -4), (-34, -32), (-44, -60)], 'steel', 'steel2'),
    poly([(-40, -84), (-8, -86), (-14, -60), (-30, -40), (-38, -60)], 'steellit', 'steel'),     # lit chest side
    poly([(-6, -86), (2, -86), (0, -40), (-4, -40)], 'gold', 'gold2'),                          # centre ridge
    poly([(-38, -92), (40, -94), (34, -82), (0, -76), (-34, -80)], 'gold', 'gold2', OUT, 4),     # collar
    poly([(-32, -36), (28, -38), (26, -28), (-30, -26)], 'gold', 'gold2', OUT, 4),               # rib band
    ell(-2, -60, 9, 10, 'gem', 'gem2', OUT, 4),                                                 # chest gem
    ell(-5, -64, 3, 3, 'core'),
    outlined([(-32, -8), (30, -8), (30, 6), (-32, 6)], 'leather', 'leather2'),                  # belt
    poly([(-10, -12), (2, -14), (8, -1), (-2, 10), (-12, 0)], 'gold', 'gold2', OUT, 4),           # buckle
    ell(-2, -1, 4, 4, 'gem', 'gem2'),
    # tabard hanging in front, torn ends
    outlined([(-16, 6), (12, 6), (14, 30), (8, 44), (3, 34), (-2, 48), (-7, 36), (-12, 44), (-17, 30)], 'red', 'red2'),
    # faulds (side plates)
    outlined([(-40, 4), (-20, 4), (-23, 28), (-42, 24)], 'steel', 'steel2'),
    outlined([(18, 4), (38, 4), (40, 24), (21, 28)], '#4b1d41', '#1c0618'),
    poly([(-41, 20), (-23, 24), (-23, 28), (-42, 24)], 'gold', 'gold2'),
    poly([(14, -84), (40, -88), (36, -60), (26, -32), (22, -8), (10, -8), (16, -40)], '#0c081266'),   # shadow side
    poly([(-30, -24), (24, -24), (22, -14), (-30, -14)], '#0c081255'),                              # under the rib band
    poly([(-36, -70), (-30, -74), (-24, -52), (-30, -48)], 'steelhi'),                              # glint
]
part('torso', L_BODY, HIP, torso)

# ---------------- back arm (behind the body) ----------------
arm_back = [
    outlined([(-11, 0), (11, 0), (9, 36), (-9, 36)], '#4b1d41', '#1c0618'),
    outlined([(-11, 36), (11, 36), (10, 62), (-10, 62)], '#4b1d41', '#1c0618'),
    poly([(-11, 38), (11, 38), (11, 44), (-11, 44)], '#b8913c', '#6a4012'),
    ell(0, 68, 11, 10, '#4b1d41', '#1c0618', OUT, LINE),
]
part('brazo_tras', L_BACK, (30, -80), arm_back, parent='torso')

# ---------------- front arm + sword (child of torso, anchor at the shoulder) ----------------
arm_front = [
    outlined([(-12, 0), (12, 0), (10, 36), (-10, 36)], 'steel', 'steel2'),
    ell(0, 38, 11, 9, 'gold', 'gold2', OUT, 4),
    outlined([(-12, 40), (12, 40), (11, 64), (-11, 64)], 'steel', 'steel2'),
    poly([(-12, 44), (12, 44), (12, 50), (-12, 50)], 'gold', 'gold2'),
    poly([(-10, 52), (-4, 52), (-5, 62), (-10, 62)], 'steellit'),
    ell(0, 70, 13, 11, 'steel', 'steel2', OUT, LINE),
]
part('brazo_del', L_FRONT, (-34, -80), arm_front, parent='torso')

BL = 150  # blade length from the crossguard
sword = [
    outlined([(-5, -30), (5, -30), (5, 14), (-5, 14)], 'leather', 'leather2'),                   # grip
    poly([(-8, -40), (8, -40), (6, -28), (-6, -28)], 'gold', 'gold2', OUT, 4),                    # pommel
    ell(0, -42, 6, 6, 'gem', 'gem2', OUT, 3),
    outlined([(-17, 18), (17, 18), (15, 18 + BL - 30), (0, 18 + BL), (-15, 18 + BL - 30)], 'blade', 'blade2'),
    poly([(-15, 22), (-10, 22), (-9, 18 + BL - 32), (0, 14 + BL), (-13, 18 + BL - 32)], 'steellit', 'steelhi'),
    poly([(-3, 34), (3, 34), (2, 18 + BL - 40), (-2, 18 + BL - 40)], 'rune', 'rune'),            # glowing fuller
    poly([(-6, 30), (6, 30), (5, 18 + BL - 36), (-5, 18 + BL - 36)], 'runeglow', 'runeglow'),
    poly([(-30, 10), (-18, 12), (18, 12), (30, 10), (26, 22), (18, 18), (-18, 18), (-26, 22)], 'gold', 'gold2', OUT, 4),
    ell(0, 15, 6, 5, 'gem', 'gem2', OUT, 3),
]
part('espada', L_FRONT, (0, 70), sword, parent='brazo_del')

# big spiked pauldron over the front shoulder (stays on the torso)
pauldron = [
    tri(-18, -12, 11, 16, 'steel', 'steel2', -9),
    tri(-4, -18, 11, 18, 'steel', 'steel2', -7),
    outlined([(-28, -6), (-16, -20), (10, -24), (26, -12), (22, 12), (-24, 14)], 'steel', 'steel2'),
    poly([(-24, -4), (-12, -16), (4, -18), (-6, -6), (-18, 6)], 'steellit', 'steel'),
    poly([(-26, 8), (22, 6), (22, 12), (-24, 14)], 'gold', 'gold2'),
]
part('hombrera', L_HEAD, (-36, -78), pauldron, parent='torso')

# ---------------- head (child of torso, anchor at the neck) ----------------
def bez(p0, p1, p2, p3, u):
    a = (1 - u) ** 3; b = 3 * u * (1 - u) ** 2; c = 3 * u * u * (1 - u); d = u ** 3
    return (a * p0[0] + b * p1[0] + c * p2[0] + d * p3[0], a * p0[1] + b * p1[1] + c * p2[1] + d * p3[1])


def horn(dx, scale, dark):
    """A thick horn that rises from the temple, bends out and sweeps back into a hook."""
    p0, p1, p2, p3 = (-14, -58), (-50, -96), (-34, -150), (22, -152)
    n, left, right, mids = 16, [], [], []
    for i in range(n + 1):
        u = i / n
        x, y = bez(p0, p1, p2, p3, u)
        x2, y2 = bez(p0, p1, p2, p3, min(1, u + 0.01))
        x1, y1 = bez(p0, p1, p2, p3, max(0, u - 0.01))
        tx, ty = x2 - x1, y2 - y1
        L = math.hypot(tx, ty) or 1
        nx, ny = -ty / L, tx / L
        w = 13 * (1 - u) ** 0.9 + 0.8
        f = lambda X, Y: (dx + X * scale, Y * scale + 58 * (scale - 1) * -1 * 0)
        left.append(f(x + nx * w, y + ny * w)); right.append(f(x - nx * w, y - ny * w)); mids.append((u, f(x, y), (nx, ny), w))
    c1, c2 = ('horn', 'horn2') if not dark else ('#2e2534', 'horn2')
    shapes = [outlined(left + right[::-1], c1, c2)]
    for u, (x, y), (nx, ny), w in mids[2:12:3]:                      # growth ridges
        shapes.append(poly([(x + nx * w * scale * 0.9, y + ny * w * scale * 0.9), (x - nx * w * scale * 0.9, y - ny * w * scale * 0.9),
                            (x - nx * w * scale * 0.9 + 3, y - ny * w * scale * 0.9 + 4), (x + nx * w * scale * 0.9 + 3, y + ny * w * scale * 0.9 + 4)],
                           'hornlit' if not dark else '#463a4e'))
    return shapes


head = []
head += horn(34, 0.78, True)                                                                  # far horn
head.append(outlined([(-14, -66), (24, -62), (50, -36), (60, 6), (44, 2), (36, 30), (22, 6), (10, -14)],
                     'hair', 'hair2'))                                                         # mane
head.append(outlined([(16, -42), (44, -56), (26, -26)], 'skin', 'skin2'))                        # ear
head.append(ell(-6, -34, 28, 31, 'skin', 'skin2', OUT, LINE))                                    # face
head.append(poly([(10, -50), (22, -30), (18, -10), (4, -4), (12, -26)], 'skin2', 'skin2'))       # cheek shadow
head.append(poly([(-30, -46), (-18, -58), (-8, -60), (-22, -48)], 'skinlit', 'skin'))           # forehead light
head.append(poly([(-34, -22), (-20, -2), (-4, -4), (-12, -22)], 'skin2', 'skin2'))               # jaw shadow
# eyes and brows
head.append(poly([(-34, -38), (-16, -36), (-16, -32), (-30, -32)], 'eye', 'eye'))
head.append(poly([(-8, -37), (2, -38), (2, -33), (-6, -33)], 'eye', 'eye'))
head.append(poly([(-38, -44), (-14, -40), (-14, -36), (-34, -39)], 'ink'))
head.append(poly([(-10, -42), (4, -44), (4, -40), (-8, -38)], 'ink'))
# grim mouth with fangs
head.append(poly([(-30, -16), (-10, -14), (-12, -10), (-28, -12)], 'ink'))
head.append(poly([(-26, -15), (-22, -15), (-24, -8)], '#f2ead8'))
head.append(poly([(-16, -14), (-12, -14), (-14, -8)], '#f2ead8'))
head += horn(0, 0.9, False)                                                                   # near horn
# spiked crown
head.append(poly([(-36, -54), (24, -62), (26, -48), (-34, -42)], 'gold', 'gold2', OUT, 4))
for x, h, lean in [(-30, 18, -2), (-16, 26, -1), (-1, 30, 0), (14, 22, 1)]:
    y = -54 + (x + 36) * (-8 / 60)
    head.append(tri(x, y + 2, 11, h, 'gold', 'gold2', lean))
head.append(ell(-4, -52, 5, 4, 'gem', 'gem2', OUT, 3))
head.append(poly([(-34, -50), (22, -58), (22, -55), (-34, -47)], 'goldhi'))
part('cabeza', L_HEAD, (-8, -90), scaled(head, 1.28), parent='torso')

# ---------------- effects ----------------
def crescent(cx, cy, r_out, r_in, a0, a1, steps=22):
    out, inn = [], []
    for i in range(steps + 1):
        u = i / steps
        a = math.radians(a0 + (a1 - a0) * u)
        thick = math.sin(math.pi * u) ** 0.8
        ri = r_out - (r_out - r_in) * thick
        out.append((cx + r_out * math.cos(a), cy + r_out * math.sin(a)))
        inn.append((cx + ri * math.cos(a), cy + ri * math.sin(a)))
    return out + inn[::-1]


smear = [poly(crescent(0, 0, 176, 146, -100, -222), 'smear', 'smear2'),
         poly(crescent(0, 0, 175, 164, -112, -216), 'smearcore', 'smearcore2')]
part('estela', L_FX, (212, 196), smear)
part('brillo_ojos', L_FX, (0, 0), scaled([ell(-26, -35, 12, 7, 'eyeglow')], 1.28), parent='cabeza')

# ---------------- poses: [dx, dy, angle, scaleX, scaleY, opacity] ----------------
hidden = {'estela': [0, 0, 0, 1, 1, 0]}
strike = {'torso': [-10, 6, -12, 1, 1, 1], 'pierna_del': [-10, -4, 24, 1, 1, 1], 'pierna_tras': [10, -2, -22, 1, 1, 1],
          'brazo_del': [0, 0, 62, 1, 1, 1], 'brazo_tras': [0, 0, 70, 1, 1, 1], 'espada': [0, 0, -8, 1, 1, 1],
          'capa': [6, 0, 14, 1.08, 1, 1], 'cabeza': [0, 0, 6, 1, 1, 1], 'estela': [0, 0, 0, 1, 1, 1]}
windup = {'torso': [6, 0, 8, 1, 1, 1], 'brazo_del': [0, 0, -150, 1, 1, 1], 'brazo_tras': [0, 0, -140, 1, 1, 1],
          'capa': [0, 0, -4, 1, 1, 1], 'estela': [0, 0, 0, 1, 1, 0]}
poses = {
    'ataque': {'ms': 760, 'still': 0.5, 'event': 0.5,
               'keys': [{'t': 0, 'parts': hidden}, {'t': 0.3, 'parts': windup}, {'t': 0.5, 'parts': strike},
                        {'t': 0.7, 'parts': strike}, {'t': 1, 'parts': hidden}]},
    # Placeholders until the attack pose is approved.
    'especial': {'ms': 760, 'still': 0.5, 'keys': [{'t': 0, 'parts': hidden}, {'t': 1, 'parts': hidden}]},
    'herido': {'ms': 760, 'still': 0.5, 'keys': [{'t': 0, 'parts': hidden}, {'t': 1, 'parts': hidden}]},
    'derrota': {'ms': 760, 'still': 1, 'keys': [{'t': 0, 'parts': hidden}, {'t': 1, 'parts': hidden}]},
}

# Gold rim on every armour plate and on the cape, like the Queen's trim: the same outline drawn
# again with a thin gold line on top of the dark one.
RIMMED = {'steel', '#4b1d41', 'red'}
for p in parts:
    out = []
    for sh in p['shapes']:
        out.append(sh)
        if sh.get('stroke') == OUT and sh['fill'] in RIMMED and sh['kind'] == 'poly':
            rim = dict(sh, stroke='gold', line=2.6)
            out.append(rim)
    p['shapes'] = out

recipe = {'format': 'taller-personaje-v1', 'id': 'demon-king', 'name': 'Demon King', 'width': W, 'height': H,
          'pivot': list(FOOT), 'layers': ['Back', 'Body', 'Front arm and sword', 'Shoulder and head', 'Effects'],
          'palette': pal, 'parts': parts, 'poses': poses}
json.dump(recipe, open(os.path.join(HERE, 'demon_king.personaje.json'), 'w'), indent=1)
print('parts', len(parts), 'shapes', sum(len(p['shapes']) for p in parts))

# ---------------- v2 recipe for Taller de Sprites v5.6.1: same shapes, with materials and light ----------------
MATERIAL = {}
for k in ('steel', 'steel2', 'steellit', 'steelhi', 'blade', 'blade2', '#4b1d41', '#1c0618', 'gold', 'gold2', 'goldhi'):
    MATERIAL[k] = 'metal'
for k in ('red', 'red2', 'redlit', '#5f153a', 'hair', 'hair2', 'leather', 'leather2'):
    MATERIAL[k] = 'tela'
for k in ('skin', 'skin2', 'skinlit', '#f2ead8'):
    MATERIAL[k] = 'piel'
for k in ('horn', 'horn2', 'hornlit', '#2e2534', '#463a4e'):
    MATERIAL[k] = 'cuerno'
for k in ('eye', 'eyeglow', 'core', 'gem', 'gem2', 'rune', 'runeglow', 'smear', 'smear2', 'smearcore', 'smearcore2'):
    MATERIAL[k] = 'luz'
GRAIN = {'metal': 0.7, 'tela': 0.75, 'piel': 0.5, 'cuerno': 0.8, 'luz': 0.0}

v2_parts = []
for p in parts:
    p = dict(p)
    shapes = []
    for i, sh in enumerate(p['shapes']):
        sh = dict(sh)
        m = MATERIAL.get(sh['fill'])
        if m:
            sh['material'] = {'kind': m, 'grain': GRAIN[m], 'scale': 1.0, 'relief': 1.0, 'seed': 101 + i * 17 + len(v2_parts) * 211}
        if sh.get('stroke'):
            sh['outline'] = 0.7
        shapes.append(sh)
    p['shapes'] = shapes
    v2_parts.append(p)
recipe_v2 = dict(recipe, format='taller-personaje-v2', light=[-0.62, -0.7], intensity=1.0, parts=v2_parts)
json.dump(recipe_v2, open(os.path.join(HERE, 'demon_king.v2.personaje.json'), 'w'), indent=1)
