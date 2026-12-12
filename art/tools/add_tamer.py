"""Prepare the playable Tamer and its four pet animation sets.

Safe to rerun: this script replaces only the manifest rows and PNGs it owns.
Run from the repository root with Pillow installed.
"""
from pathlib import Path
from PIL import Image
from add_items import ART, update_manifest

SRC = ART / "source" / "secret_heroes" / "tamer"
OUT = ART / "game"
HERO_PIVOT = (128, 231)
PET_PIVOT = (160, 272)
HERO_UPP, HERO_FOOT = 0.2, 17.0
PET_UPP, PET_FOOT = 1 / 7, 18.0


def prepare(source: Path, name: str, pivot: tuple[int, int], upp: float, foot: float, lines: dict[str, str]):
    image = Image.open(source).convert("RGBA")
    bounds = image.getchannel("A").point(lambda alpha: 255 if alpha > 8 else 0).getbbox()
    if bounds is None:
        raise ValueError(f"empty image: {source}")
    image = image.crop(bounds)
    anchor_x, anchor_y = pivot[0] - bounds[0], pivot[1] - bounds[1]
    image = image.quantize(256, method=Image.Quantize.FASTOCTREE, dither=Image.Dither.NONE)
    image.save(OUT / f"{name}.png", optimize=True)
    lines[name] = f"{name} {anchor_x:.1f} {anchor_y:.1f} {upp:.5f} {foot:.1f}"


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    lines: dict[str, str] = {}
    for pose in ("idle", "attack", "skill", "hurt", "focus", "guard", "defeated"):
        key = f"hero_tamer_{pose}"
        prepare(SRC / f"{key}.png", key, HERO_PIVOT, HERO_UPP, HERO_FOOT, lines)
    for frame in range(6):
        key = f"walk_tamer_{frame}"
        prepare(SRC / f"{key}.png", key, HERO_PIVOT, HERO_UPP, HERO_FOOT, lines)
    prepare(SRC / "fx_tamer_pet_call.png", "fx_tamer_pet_call", (32, 44), 1.0, 0.0, lines)
    for pet in ("slime", "bat", "skeleton", "lizard"):
        for awakened in (False, True):
            prefix = f"pet_{pet}{'_awake' if awakened else ''}_"
            for pose in ("attack", "hurt", "defeated"):
                key = prefix + pose
                prepare(SRC / "pets" / f"{key}.png", key, PET_PIVOT, PET_UPP, PET_FOOT, lines)
    update_manifest(lines)
    print(f"Prepared {len(lines)} Tamer and pet pictures")


if __name__ == "__main__":
    main()
