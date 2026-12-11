"""Prepare the monster and boss skin pictures (art/source/monster_skins/<kind>/) for the game.

Each kind gets `mon_<kind>_skin` (idle, faces right) and `mon_<kind>_skin_<attack|special|hurt|defeated>` (face left).
The supplied pictures are 384x384 canvases at the game's own pixel scale (the idle height matches the classic idle),
with one shared feet pivot (192,334), so every picture is just cropped and anchored on that pivot.
The windup / recovery / charge frames of the 9-pose packages are not used yet (they stay in the user's zips).
"""
from pathlib import Path
from PIL import Image
from add_items import ART, update_manifest

SOURCE = ART / "source" / "monster_skins"
POSES = ("attack", "special", "hurt", "defeated")
PIVOT = (192, 334)
UPP = 0.2
FOOT = 18.0


def main():
    game = ART / "game"
    for old in game.glob("mon_*_skin*.png"):
        old.unlink()
    lines = {}
    for folder in sorted(p for p in SOURCE.iterdir() if p.is_dir()):
        kind = folder.name
        jobs = [(f"mon_{kind}_skin", folder / f"mon_{kind}_skin_idle.png")]
        jobs += [(f"mon_{kind}_skin_{pose}", folder / f"mon_{kind}_skin_{pose}.png") for pose in POSES]
        for name, path in jobs:
            image = Image.open(path).convert("RGBA")
            assert image.size == (384, 384), (path, image.size)
            bounds = image.getchannel("A").point(lambda a: 255 if a > 8 else 0).getbbox()
            image = image.crop(bounds)
            image.quantize(256, method=Image.Quantize.FASTOCTREE, dither=Image.Dither.NONE).save(game / f"{name}.png", optimize=True)
            lines[name] = f"{name} {PIVOT[0] - bounds[0]:.1f} {PIVOT[1] - bounds[1] + 1:.1f} {UPP:.5f} {FOOT}"
        print(kind)
    update_manifest(lines)
    print(f"Prepared {len(lines)} monster skin pictures")


if __name__ == "__main__":
    main()
