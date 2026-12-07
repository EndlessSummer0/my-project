"""Bake anchored RGBA in-betweens into the game's PNG manifest.

Requires numpy, Pillow, and opencv-python-headless for asset generation only.
Run from the repository root, optionally with a single class name.
"""
import argparse
from pathlib import Path

import cv2
import numpy as np
from PIL import Image


CLASSES = ("swordsman", "archer", "berserker", "mage", "rogue", "paladin", "samurai", "lancer", "spellblade", "martial_artist", "necromancer", "runesmith")
ART = Path("art/game")
# Frames are made at the painted pictures' own size (6.5 px per game unit), so the
# figure does not go soft between the sharp key pictures. The motion is matched at
# 4 px per unit (MATCH), where the flow is steadier, and scaled up for the warp.
PIXELS_PER_UNIT = 6.5
MATCH = 4 / PIXELS_PER_UNIT
ANCHOR = (208, 431)
SIZE = (520, 468)
MATCH_SIZE = (round(SIZE[0] * MATCH), round(SIZE[1] * MATCH))
GRID = np.dstack(np.meshgrid(np.arange(SIZE[0]), np.arange(SIZE[1]))).astype(np.float32)
FLOW = cv2.DISOpticalFlow_create(cv2.DISOPTICAL_FLOW_PRESET_MEDIUM)


def read_pose(name, manifest):
    x, y, units, foot = manifest[name]
    pixels = cv2.imread(str(ART / (name + ".png")), cv2.IMREAD_UNCHANGED)
    rgba = pixels.astype(np.float32) / 255
    rgba[:, :, :3] *= rgba[:, :, 3:4]
    scale = units * PIXELS_PER_UNIT
    transform = np.float32([[scale, 0, ANCHOR[0] - x * scale],
                            [0, scale, ANCHOR[1] - y * scale + (foot - 17) * PIXELS_PER_UNIT]])
    return cv2.warpAffine(rgba, transform, SIZE, flags=cv2.INTER_LINEAR)


def motion(a, b):
    def gray(pose):
        # Keep silhouettes visible to the matching pass, even for dark clothing.
        # Half see-through glow and light rays are left out of the matching, so the
        # figure is not stretched towards them (it made the Paladin's head swell).
        solid = (pose[:, :, 3] > 0.5).astype(np.float32)
        return ((cv2.cvtColor(pose[:, :, :3], cv2.COLOR_BGR2GRAY) * 150
                 + pose[:, :, 3] * 105) * solid).astype(np.uint8)

    small = lambda img: cv2.resize(img, MATCH_SIZE, interpolation=cv2.INTER_AREA)
    first, second = gray(small(a)), gray(small(b))

    def full(flow):
        return cv2.resize(flow, SIZE, interpolation=cv2.INTER_LINEAR) / MATCH
    return full(FLOW.calc(first, second, None)), full(FLOW.calc(second, first, None))


def inbetween(a, b, forward, backward, progress, single=False):
    first = cv2.remap(a, GRID - forward * progress, None, cv2.INTER_LINEAR)
    second = cv2.remap(b, GRID - backward * (1 - progress), None, cv2.INTER_LINEAR)
    if single:
        # One drawing, bent towards the other: no faint second outline ("ghost").
        result = (first if progress < 0.5 else second).copy()
        alpha = result[:, :, 3:4]
        result[:, :, :3] /= np.maximum(alpha, 1 / 255)
        return np.clip(np.rint(result * 255), 0, 255).astype(np.uint8)
    # Blend matched surfaces. Prefer the nearer drawing where silhouettes
    # disagree so displaced weapons and feet don't leave a second outline.
    a_alpha, b_alpha = first[:, :, 3:4], second[:, :, 3:4]
    blend = progress * 0.45 if progress < 0.5 else 0.55 + progress * 0.45
    weight = np.full(a_alpha.shape, blend, np.float32)
    weight[(a_alpha < 0.12) | (b_alpha < 0.12)] = float(progress >= 0.5)
    result = first * (1 - weight) + second * weight
    alpha = result[:, :, 3:4]
    result[:, :, :3] /= np.maximum(alpha, 1 / 255)
    return np.clip(np.rint(result * 255), 0, 255).astype(np.uint8)


def save(name, img):
    y, x = np.where(img[:, :, 3] > 2)
    left, top = max(0, x.min() - 2), max(0, y.min() - 2)
    right, bottom = x.max() + 3, y.max() + 3
    pixels = cv2.cvtColor(img[top:bottom, left:right], cv2.COLOR_BGRA2RGBA)
    picture = Image.fromarray(pixels).quantize(colors=256, method=Image.Quantize.FASTOCTREE)
    picture.save(ART / (name + ".png"), optimize=True)
    return f"{name} {ANCHOR[0] - left} {ANCHOR[1] - top} {1 / PIXELS_PER_UNIT:g} 17.0"


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("classes", nargs="*", metavar="CLASS")
    parser.add_argument("--poses", nargs="+", default=None,
                        help="only remake these poses' in-betweens (and leave the walk steps alone)")
    args = parser.parse_args()
    classes = args.classes or CLASSES
    if any(cls not in CLASSES for cls in classes):
        parser.error(f"Choose from {', '.join(CLASSES)}")
    path = ART / "manifest.txt"
    lines = path.read_text().splitlines()
    manifest = {}
    for line in lines:
        if line and not line.startswith("#"):
            name, *values = line.split()
            manifest[name] = tuple(map(float, values))
    generated = []
    for cls in classes:
        poses = args.poses or ("attack", "skill", "hurt", "focus", "guard")
        drop = tuple(f"pose_{cls}_{pose}_" for pose in poses) + (() if args.poses else (f"step_{cls}_",))
        lines = [line for line in lines if not line.startswith(drop)]
        if not args.poses:
            walk = [read_pose(f"walk_{cls}_{i}", manifest) for i in range(6)]
            for i, a in enumerate(walk):
                b = walk[(i + 1) % len(walk)]
                generated.append(save(f"step_{cls}_{i}", inbetween(a, b, *motion(a, b), 0.5)))
        idle = read_pose(f"hero_{cls}_idle", manifest)
        for pose in poses:
            name = f"hero_{cls}_{pose}"
            if name not in manifest:
                continue
            action = read_pose(name, manifest)
            forward, backward = motion(idle, action)
            for i, progress in enumerate((0.2, 0.4, 0.65, 0.85)):
                generated.append(save(f"pose_{cls}_{pose}_{i}",
                                      inbetween(idle, action, forward, backward, progress, True)))
    path.write_text("\n".join(lines + generated) + "\n")


if __name__ == "__main__":
    main()
