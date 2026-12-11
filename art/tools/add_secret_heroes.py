"""Prepare the secret hero pictures the game shows for now: `secret_<id>_idle` and `secret_<id>_locked` (the gallery).

Sources are in art/source/secret_heroes/<id>/ (256x256 RGBA, pivot (128,231); the full combat/walk sets and the Tamer's pets
are kept there for when those heroes become playable). The unlock silhouette is the blue flat picture of the idle.
"""
from pathlib import Path
from PIL import Image
from add_items import ART, update_manifest

SOURCE = ART / "source" / "secret_heroes"
IDS = ("dual", "tamer", "shadow_duelist", "alchemist", "bard", "gambler", "fallen")
PIVOT = (128, 231)


def main():
    game = ART / "game"
    for old in game.glob("secret_*.png"):
        old.unlink()
    lines = {}
    for hid in IDS:
        for kind in ("idle", "locked"):
            image = Image.open(SOURCE / hid / f"hero_{hid}_{kind}.png").convert("RGBA")
            assert image.size == (256, 256), (hid, kind, image.size)
            bounds = image.getchannel("A").point(lambda a: 255 if a > 8 else 0).getbbox()
            image = image.crop(bounds)
            name = f"secret_{hid}_{kind}"
            image.quantize(256, method=Image.Quantize.FASTOCTREE, dither=Image.Dither.NONE).save(game / f"{name}.png", optimize=True)
            lines[name] = f"{name} {PIVOT[0] - bounds[0]:.1f} {PIVOT[1] - bounds[1] + 1:.1f} 0.20000 17"
    update_manifest(lines)
    print(f"Prepared {len(lines)} secret hero pictures")


if __name__ == "__main__":
    main()
