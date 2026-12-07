"""Prepare the six service sprites from their supplied pivots and scales."""
import json
from PIL import Image
from add_items import ART, update_manifest

source = ART / "source" / "services"
manifest = json.loads((source / "Manifest_Props.json").read_text())
lines = {}
for sprite in manifest["sprites"]:
    filename = sprite["archivo"]
    name = filename.removesuffix(".png")
    with Image.open(source / filename) as original:
        image = original.convert("RGBA")
    if image.size != tuple(manifest["tamano"]):
        raise ValueError(f"Unexpected dimensions: {filename}")
    bounds = image.getchannel("A").getbbox()
    if bounds is None:
        raise ValueError(f"Empty sprite: {filename}")
    image.crop(bounds).quantize(256, method=Image.Quantize.FASTOCTREE, dither=Image.Dither.NONE).save(
        ART / "game" / filename, optimize=True)
    x, y = sprite["pivote"]
    lines[name] = f"{name} {x - bounds[0]} {y - bounds[1]} {sprite['unidadesPorPixel']:.5f} {sprite['footY']}"
update_manifest(lines)
print(f"Prepared {len(lines)} service sprites")
