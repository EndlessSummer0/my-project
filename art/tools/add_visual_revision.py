"""Build revised character PNGs from the originals and the checked-in mapping."""
from pathlib import Path

import cv2
import numpy as np
from PIL import Image

ART = Path(__file__).resolve().parents[1]
SOURCE = ART / "source" / "revision_visual"
MANIFEST = ART / "game" / "manifest.txt"


def body(picture):
    _, _, stats, _ = cv2.connectedComponentsWithStats((picture[:, :, 3] > 128).astype(np.uint8))
    if len(stats) < 2:
        raise ValueError("No opaque sprite")
    return stats[1 + np.argmax(stats[1:, 4])][:4]


def prepare(source, ratio, mirror):
    with Image.open(source) as file:
        sprite = file.convert("RGBA")
    if sprite.getchannel("A").getextrema()[0] != 0:
        raise ValueError(f"Missing transparent background: {source}")
    if mirror:
        sprite = sprite.transpose(Image.Transpose.FLIP_LEFT_RIGHT)
    sprite = sprite.convert("RGBa").resize(
        tuple(max(1, round(d * ratio)) for d in sprite.size), Image.Resampling.LANCZOS
    ).convert("RGBA")
    pixels = np.array(sprite)
    x, y, width, height = body(pixels)
    torso = pixels[y + height // 3:y + height * 4 // 5, x:x + width, 3] > 128
    columns = np.nonzero(torso)[1]
    center = x + (np.median(columns) if len(columns) else width / 2)
    visible = sprite.getchannel("A").point(lambda alpha: 255 if alpha > 8 else 0).getbbox()
    if not visible:
        raise ValueError(source)
    cropped = sprite.crop(visible)
    padded = Image.new("RGBA", (cropped.width + 4, cropped.height + 4))
    padded.paste(cropped, (2, 2))
    return padded, center - visible[0] + 2, y + height - visible[1] + 2


def main():
    records = {}
    scales = {}
    walk_heights = {}
    heights = {}
    for line in (SOURCE / "mapping.tsv").read_text().splitlines():
        name, group, path, mirror, height, foot = line.split("\t")
        records[name] = (group, path, mirror == "1", float(foot))
        if name == group or name.startswith("walk_"):
            with Image.open(SOURCE / path) as image:
                body_height = body(np.array(image.convert("RGBA")))[3]
            if name == group:
                heights[group] = float(height) * 5
                scales[group] = heights[group] / body_height
            else:
                walk_heights.setdefault(group, []).append(body_height)
    lines = {}
    for name, (group, path, mirror, foot) in records.items():
        ratio = heights[group] / np.median(walk_heights[group]) if name.startswith("walk_") else scales[group]
        sprite, x, y = prepare(SOURCE / path, ratio, mirror)
        sprite.quantize(256, method=Image.Quantize.FASTOCTREE, dither=Image.Dither.NONE).save(
            MANIFEST.parent / f"{name}.png", optimize=True
        )
        lines[name] = f"{name} {x:.1f} {y:.1f} 0.20000 {foot:.1f}"
    previous = MANIFEST.read_text().splitlines()
    existing = {line.split()[0] for line in previous if line.split()}
    result = [lines.get(line.split()[0], line) if line.split() else line for line in previous]
    result.extend(line for name, line in lines.items() if name not in existing)
    MANIFEST.write_text("\n".join(result) + "\n")
    print(f"Prepared {len(lines)} sprites")


if __name__ == "__main__":
    main()
