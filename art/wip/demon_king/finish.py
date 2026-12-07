"""Optional painting pass for a rendered pose, so the smooth engine shapes sit better next to the
game's painted pixel art: soft light from the top left, a darker lower right, a faint brush
texture, then the game's pixel grain (half resolution, fewer colours, hard pixels).
python3 art/wip/demon_king/finish.py in.png out.png
"""
import sys
import numpy as np
from PIL import Image, ImageFilter

src = Image.open(sys.argv[1]).convert('RGBA')
w, h = src.size
a = np.asarray(src).astype(np.float32)
alpha = a[:, :, 3:4] / 255.
ys, xs = np.nonzero(a[:, :, 3] > 0)
x0, x1, y0, y1 = xs.min(), xs.max(), ys.min(), ys.max()
gx = (np.arange(w)[None, :] - x0) / max(1, x1 - x0)
gy = (np.arange(h)[:, None] - y0) / max(1, y1 - y0)
light = 1.18 - 0.36 * (0.55 * gx + 0.45 * gy)                 # top-left light, lower-right shade
# soft inner glow: blurred alpha marks the middle of big shapes, edges stay darker (rounded volume)
inner = np.asarray(src.getchannel('A').filter(ImageFilter.GaussianBlur(6))).astype(np.float32) / 255.
volume = 0.88 + 0.16 * inner
rng = np.random.default_rng(7)
grain = np.asarray(Image.fromarray((rng.normal(128, 40, (h // 3 + 1, w // 3 + 1))).clip(0, 255).astype(np.uint8))
                   .resize((w, h), Image.BILINEAR)).astype(np.float32)
texture = 1 + (grain - 128) / 128 * 0.06
rgb = a[:, :, :3] * (light * volume * texture)[:, :, None]
out = np.dstack([rgb.clip(0, 255), a[:, :, 3]]).astype(np.uint8)
img = Image.fromarray(out)
small = img.resize((w // 2, h // 2), Image.BOX)
mask = small.getchannel('A').point(lambda v: 255 if v > 110 else 0)
base = Image.new('RGB', small.size)
base.paste(small.convert('RGB'), mask=mask)
q = base.quantize(64, method=Image.MEDIANCUT, dither=Image.NONE).convert('RGBA')
q.putalpha(mask)
q.resize((w, h), Image.NEAREST).save(sys.argv[2])
