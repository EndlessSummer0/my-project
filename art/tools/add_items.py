"""Prepare the supplied item icons without changing other manifest entries."""
import argparse
from pathlib import Path
from zipfile import ZipFile
from PIL import Image

ART = Path(__file__).resolve().parents[1]


def update_manifest(lines):
    path = ART / "game" / "manifest.txt"
    old = path.read_text().splitlines()
    keys = {line.split()[0] for line in old if line.split()}
    updated = [lines.get(line.split()[0], line) if line.split() else line for line in old]
    updated.extend(line for key, line in sorted(lines.items()) if key not in keys)
    path.write_text("\n".join(updated) + "\n")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("archive", type=Path, nargs="?")
    args = parser.parse_args()
    source = ART / "source" / "items"
    source.mkdir(parents=True, exist_ok=True)
    if args.archive:
        with ZipFile(args.archive) as archive:
            for name in archive.namelist():
                if name.startswith("PNG_256/icon_") and name.endswith(".png"):
                    (source / Path(name).name).write_bytes(archive.read(name))

    lines = {}
    for path in sorted(source.glob("icon_*.png")):
        image = Image.open(path).convert("RGBA")
        bounds = image.getchannel("A").point(lambda alpha: 255 if alpha > 12 else 0).getbbox()
        if bounds is None:
            raise ValueError(f"Empty icon: {path}")
        image = image.crop(bounds).convert("RGBa")
        image.thumbnail((64, 64), Image.Resampling.LANCZOS)
        image = image.convert("RGBA")
        width, height = image.size
        image.quantize(256, method=Image.Quantize.FASTOCTREE, dither=Image.Dither.NONE).save(
            ART / "game" / path.name, optimize=True)
        lines[path.stem] = f"{path.stem} {width / 2:.1f} {height / 2:.1f} {1 / max(image.size):.6f} 0"
    update_manifest(lines)
    print(f"Prepared {len(lines)} item icons")


if __name__ == "__main__":
    main()
