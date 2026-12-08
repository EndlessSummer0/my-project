"""Prepare the clean awakened enemy poses already checked into the repository."""
import json
from PIL import Image
from add_awakened import SOURCE, ART
from add_items import update_manifest

game = ART / "game"
manifest = {fields[0]: fields[1:] for line in (game / "manifest.txt").read_text().splitlines()
            if (fields := line.split())}
lines = {}
for folder in sorted((SOURCE / "cut").glob("mon_*")):
    meta = json.loads((folder / "pivot.json").read_text())
    assert meta["facing"] == "left", folder
    ref = folder.name
    _, normal_y, upp, foot = map(float, manifest[ref])
    pivot = meta["pivot"]
    with Image.open(folder / "idle.png") as idle:
        top = idle.convert("RGBA").getchannel("A").point(lambda a: 255 if a > 96 else 0).getbbox()[1]
    # Keep a shared transform across poses and preserve the authored floor anchor.
    scale = normal_y / max(1, pivot["y"] - top)
    for pose in ("attack", "special", "hurt", "defeated", "idle"):
        image = Image.open(folder / (pose + ".png")).convert("RGBA")
        bounds = image.getchannel("A").getbbox()
        image = image.crop(bounds).convert("RGBa")
        image = image.resize(tuple(max(1, round(v * scale)) for v in image.size),
                             Image.Resampling.LANCZOS).convert("RGBA")
        key = "awake_" + ref + "_" + pose
        image.quantize(256, method=Image.Quantize.FASTOCTREE, dither=Image.Dither.NONE).save(
            game / (key + ".png"), optimize=True)
        x, y = (pivot["x"] - bounds[0]) * scale, (pivot["y"] - bounds[1]) * scale
        lines[key] = f"{key} {x:.2f} {y:.2f} {upp:.5f} {foot:.1f}"
update_manifest(lines)
print(f"Prepared {len(lines)} awakened enemy frames")
