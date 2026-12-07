"""Extract clean painted poses from the animation archives and embed hero poses."""
import argparse
import base64
from io import BytesIO
import json
from pathlib import Path
from zipfile import ZipFile
from PIL import Image, ImageDraw
from add_items import ART, update_manifest

SOURCE = ART / "source" / "awakened"
HERO = ("idle", "walk", "attack", "skill", "skill2", "guard", "hurt", "defeated")
ENEMY = ("idle", "walk", "attack", "special", "guard", "hurt", "defeated")


def extract(archive_paths):
    for path in archive_paths:
        with ZipFile(path) as archive:
            for name in archive.namelist():
                if not name.endswith("/Taller_Poses_y_FX.sprites.json"):
                    continue
                folder = name.rsplit("/", 1)[0]
                idle = json.loads(archive.read(folder + "/01_reposo/animacion.json"))
                ident = idle["id"]
                is_hero = ident.startswith("hero_")
                ident = ident.removesuffix("_idle") if is_hero else ident
                target = SOURCE / "cut" / ident
                target.mkdir(parents=True, exist_ok=True)
                project = json.loads(archive.read(name))
                slots = HERO if is_hero else ENEMY
                if len(project["frames"]) != len(slots):
                    raise ValueError(f"Unexpected pose count: {ident}")
                for slot, frame in zip(slots, project["frames"]):
                    raw = base64.b64decode(frame["pngs"][0].split(",", 1)[1])
                    Image.open(BytesIO(raw)).verify()
                    (target / f"{slot}.png").write_bytes(raw)
                (target / "pivot.json").write_text(json.dumps({
                    "pivot": project["pivot"], "facing": idle["facing"]
                }, indent=2) + "\n")


def prepare_heroes():
    game = ART / "game"
    entries = {line.split()[0]: line.split()[1:] for line in
               (game / "manifest.txt").read_text().splitlines() if line.split()}
    lines = {}
    for folder in sorted((SOURCE / "cut").glob("hero_*")):
        metadata = json.loads((folder / "pivot.json").read_text())
        pivot = metadata["pivot"]
        idle = Image.open(folder / "idle.png").convert("RGBA")
        if metadata["facing"] != "right":
            raise ValueError(f"Unexpected hero orientation: {folder}")
        y_top = idle.getchannel("A").point(lambda alpha: 255 if alpha > 96 else 0).getbbox()[1]
        _, normal_y, upp, _ = map(float, entries[folder.name + "_idle"])
        scale = normal_y / max(1, pivot["y"] - y_top)
        for slot in HERO:
            if slot == "walk":
                continue  # The normal twelve-frame walking cycle remains active.
            image = Image.open(folder / f"{slot}.png").convert("RGBA")
            bounds = image.getchannel("A").getbbox()
            image = image.crop(bounds).convert("RGBa")
            image = image.resize(tuple(max(1, round(v * scale)) for v in image.size),
                                 Image.Resampling.LANCZOS).convert("RGBA")
            name = f"{folder.name}_awake_{slot}"
            image.quantize(256, method=Image.Quantize.FASTOCTREE, dither=Image.Dither.NONE).save(
                game / f"{name}.png", optimize=True)
            x = (pivot["x"] - bounds[0]) * scale
            y = (pivot["y"] - bounds[1]) * scale
            lines[name] = f"{name} {x:.2f} {y:.2f} {upp:.5f} 17"
    update_manifest(lines)
    print(f"Prepared {len(lines)} awakened hero textures")


def contact(path):
    folders = sorted((SOURCE / "cut").glob("*/idle.png"))
    sheet = Image.new("RGB", (8 * 136, len(folders) * 110), "#302931")
    labels = ImageDraw.Draw(sheet)
    for y, idle in enumerate(folders):
        folder = idle.parent
        labels.text((5, y * 110), folder.name, fill="white")
        for x, slot in enumerate(HERO if folder.name.startswith("hero_") else ENEMY):
            frame = Image.open(folder / f"{slot}.png").convert("RGBA")
            frame.thumbnail((132, 92))
            sheet.paste(frame, (x * 136 + 2, y * 110 + 16), frame)
    sheet.save(path)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("archives", nargs="*", type=Path)
    parser.add_argument("--contact", type=Path)
    args = parser.parse_args()
    extract(args.archives)
    prepare_heroes()
    if args.contact:
        contact(args.contact)
