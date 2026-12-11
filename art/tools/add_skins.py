"""Prepare the hero skin pictures for the game: Gran Salon (art/source/skins/gran_salon/<hero>/, tag `gs`) and
Frost (art/source/skins/hielo/<hero>/, tag `fr`).

Each hero gets 7 pose pictures `hero_<hero>_<tag>_<pose>` and 6 walk pictures `walk_<hero>_<tag>_<n>`.
One scale per hero (the skin's idle head-to-feet height is matched to the classic idle), so poses
do not grow or shrink. Heroes listed in SKIP are kept as sources but not embedded yet.
"""
import re
from pathlib import Path
from PIL import Image
from add_items import ART, update_manifest

SKINS = (("gran_salon", "gs", True), ("hielo", "fr", False))   # (folder, picture tag, uses the PIVOT overrides)
POSES = ("idle", "attack", "skill", "hurt", "focus", "guard", "defeated")
SKIP = set()                                # heroes kept as sources only (none now)
PIVOT = {"lancer": (154, 253), "necromancer": (154, 253), "runesmith": (154, 253)}
DEFAULT_PIVOT = (128, 231)


def find(folder, prefix):
    hits = sorted(p for p in folder.glob(prefix + "*.png"))
    if len(hits) != 1:
        raise ValueError(f"Expected one file for {folder.name}/{prefix}, found {len(hits)}")
    return hits[0]


def build(folder_name, tag, overrides):
    SOURCE = ART / "source" / "skins" / folder_name
    game = ART / "game"
    entries = {l.split()[0]: l.split()[1:] for l in (game / "manifest.txt").read_text().splitlines() if l.split()}
    for old in game.glob(f"*_{tag}_*.png"):
        old.unlink()
    lines = {}
    for folder in sorted(p for p in SOURCE.iterdir() if p.is_dir()):
        hero = folder.name
        if hero in SKIP:
            continue
        px, py = PIVOT.get(hero, DEFAULT_PIVOT) if overrides else DEFAULT_PIVOT
        idle = Image.open(find(folder, f"hero_{hero}_idle_")).convert("RGBA")
        top = idle.getchannel("A").point(lambda a: 255 if a > 96 else 0).getbbox()[1]
        base_y = float(entries[f"hero_{hero}_idle"][1])
        upp = float(entries[f"hero_{hero}_idle"][2])
        scale = base_y / max(1, py - top)
        jobs = [(f"hero_{hero}_{tag}_{pose}", find(folder, f"hero_{hero}_{pose}_")) for pose in POSES]
        jobs += [(f"walk_{hero}_{tag}_{n}", find(folder, f"walk_{hero}_{n}_")) for n in range(6)]
        for name, path in jobs:
            image = Image.open(path).convert("RGBA")
            bounds = image.getchannel("A").getbbox()
            image = image.crop(bounds).convert("RGBa")
            image = image.resize(tuple(max(1, round(v * scale)) for v in image.size), Image.Resampling.LANCZOS).convert("RGBA")
            image.quantize(256, method=Image.Quantize.FASTOCTREE, dither=Image.Dither.NONE).save(game / f"{name}.png", optimize=True)
            x = (px - bounds[0]) * scale
            y = (py - bounds[1]) * scale
            lines[name] = f"{name} {x:.2f} {y:.2f} {upp:.5f} 17"
        print(f"{tag} {hero}: scale {scale:.3f}")
    update_manifest(lines)
    print(f"Prepared {len(lines)} {folder_name} skin textures")


def main():
    for folder, tag, overrides in SKINS:
        build(folder, tag, overrides)


if __name__ == "__main__":
    main()
