#!/usr/bin/env python3
"""Turns Lady's pictures into watch sprites (Kids Puck update 20).

    python3 tools/lady_sprites.py

Run from kids-puck/. Reads bjorn/lady-growth.png, bjorn/lady-bedtime.png and
the four sheets in bjorn/poses/ (never changed), cuts each pose out of its
black background and writes firmware/src/patterns/lady/LadySprites.cpp/.h.
Needs Pillow and numpy.

Lady has 30 poses, five times Paws's, so the sprites are stored small: each
has its own 255-colour palette (one byte a pixel; an orange cat needs few
colours) and only the stretch of each row between its first and last
visible pixel. That is about a third of Paws's two bytes a pixel.

Like Paws (tools/paws_sprites.py), the sitting kitten and grown-up have a
rig: soft weight maps for the head and one other part (ears, jaw, tail) so
the watch can bend the picture smoothly. The action poses are shown whole,
with soft fades between them.
"""
from collections import deque
import os
import numpy as np
from PIL import Image, ImageFilter

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
OUT = os.path.join(ROOT, "firmware", "src", "patterns", "lady")


def sheet(name):
    return Image.open(os.path.join(ROOT, "bjorn", name)).convert("RGB")


growth, bedtime = sheet("lady-growth.png"), sheet("lady-bedtime.png")
care, play = sheet("poses/sheet-1-care.png"), sheet("poses/sheet-2-play.png")
jump, kitten = sheet("poses/sheet-3-jumping.png"), sheet("poses/sheet-4-kitten.png")

# Each sheet's scale: its sitting cat comes out the same size as the
# grown-up's sitting picture (stored 280 px tall) or the kitten's (200).
ADULT, KITTEN = 280.0 / 600.0, 200.0 / 392.0
CARE, PLAY, JUMP = 280.0 / 506.0 * 0.86, 280.0 / 420.0 * 0.86, 280.0 / 331.0 * 0.78
KSHEET = 200.0 / 420.0

# name: (sheet, crop box, scale). Boxes found by tools on the black
# background (connected pieces, grouped by grid cell), a few pixels wider.
def grow(b, m=6):
    return (b[0] - m, b[1] - m, b[2] + m, b[3] + m)


PICTURES = {
    "rug": (growth, grow((31, 169, 613, 425)), 0.42),
    "kitten": (growth, grow((796, 36, 1078, 428)), KITTEN),
    "young": (growth, grow((72, 597, 577, 1092)), ADULT * 0.92),
    "adult": (growth, grow((727, 506, 1149, 1106)), ADULT),
    "bedJump": (bedtime, grow((31, 354, 601, 906)), 0.46),
    "bedSleep": (bedtime, grow((649, 408, 1235, 906)), 0.46),
    "eat": (care, grow((20, 162, 407, 537)), CARE),
    "drink": (care, grow((439, 160, 828, 537)), CARE),
    "purr": (care, grow((874, 27, 1218, 521)), CARE),
    "yawn": (care, grow((22, 657, 390, 1163)), CARE),
    "ask": (care, grow((443, 643, 825, 1164)), CARE),
    "groom": (care, grow((875, 699, 1236, 1164)), CARE),
    "leap": (play, grow((23, 60, 389, 515)), PLAY),
    "pounce": (play, grow((475, 124, 791, 564)), PLAY),
    "catch": (play, grow((866, 27, 1207, 574)), PLAY),
    "batL": (play, grow((25, 739, 407, 1090)), PLAY),
    "batR": (play, grow((440, 743, 834, 1092)), PLAY),
    "meow": (play, grow((923, 674, 1209, 1094)), PLAY),
    "crouch": (jump, grow((15, 281, 418, 502)), JUMP),
    "launch": (jump, grow((433, 151, 834, 501)), JUMP),
    "apex": (jump, grow((886, 122, 1245, 424)), JUMP),
    "land": (jump, grow((12, 793, 391, 1071)), JUMP),
    "stretch": (jump, grow((446, 744, 824, 1081)), JUMP),
    "rest": (jump, grow((923, 757, 1202, 1088)), JUMP),
    "kWalk": (kitten, grow((53, 62, 474, 461)), KSHEET),
    "kDrink": (kitten, grow((564, 143, 978, 466)), KSHEET),
    "kYarn": (kitten, grow((1056, 29, 1502, 483)), KSHEET),
    "kHop": (kitten, grow((68, 529, 459, 910)), KSHEET),
    "kSleep": (kitten, grow((565, 642, 968, 929)), KSHEET),
    "kKiss": (kitten, grow((1062, 536, 1459, 956)), KSHEET),
}

# Faces, in crop pixels: eyes (x, y, rx, ry) and the mouth.
FACES = {
    "kitten": ([(91, 123, 12, 11), (153, 139, 12, 11)], (109, 176)),
    "adult": ([(97, 112, 12, 11), (163, 119, 12, 11)], (115, 160)),
}


def ramp(v, zero, one):
    t = np.clip((v - zero) / (one - zero), 0.0, 1.0)
    return t * t * (3 - 2 * t)


def ell(x, y, cx, cy, rx, ry):
    d = np.sqrt(((x - cx) / rx) ** 2 + ((y - cy) / ry) ** 2)
    return ramp(d, 1.0, 0.6)


# Rigs, in crop pixels (the boxes above, so 6 more than the grid pictures).
# Parts as Paws's: 1 left ear, 2 right ear, 3 jaw, 4 tail (no wings).
PART_NAMES = ["earL", "earR", "jaw", "tail", "wingL", "wingR"]
RIGS = {
    "kitten": {
        "neck": (116, 206),
        "head": lambda x, y: ramp(y, 212, 188) * ramp(x, 222, 206),
        "parts": {
            "earL": (lambda x, y: ell(x, y, 64, 46, 30, 40), (80, 82)),
            "earR": (lambda x, y: ell(x, y, 198, 74, 28, 34), (186, 100)),
            "jaw": (lambda x, y: ell(x, y, 109, 178, 18, 10), (109, 168)),
            "tail": (lambda x, y: (x > 212) * (y > 330) * 1.0, (212, 366)),
        },
    },
    "adult": {
        "neck": (121, 200),
        "head": lambda x, y: ramp(y, 205, 182) * ramp(x, 250, 232),
        "parts": {
            "earL": (lambda x, y: ell(x, y, 90, 38, 28, 36), (94, 68)),
            "earR": (lambda x, y: ell(x, y, 222, 50, 28, 34), (212, 76)),
            "jaw": (lambda x, y: ell(x, y, 115, 162, 18, 10), (115, 151)),
            "tail": (lambda x, y: np.maximum((x > 212) & (y > 512), (x > 338) & (y > 476)) * 1.0, (336, 546)),
        },
    },
}


def cut_out(im):
    """RGBA with the black background (reached from the edges) see-through."""
    a = np.asarray(im).astype(int)
    h, w, _ = a.shape
    dark = a.max(axis=2) < 26
    bg = np.zeros((h, w), bool)
    q = deque()
    for x in range(w):
        for y in (0, h - 1):
            if dark[y, x] and not bg[y, x]:
                bg[y, x] = True
                q.append((y, x))
    for y in range(h):
        for x in (0, w - 1):
            if dark[y, x] and not bg[y, x]:
                bg[y, x] = True
                q.append((y, x))
    while q:
        y, x = q.popleft()
        for dy, dx in ((1, 0), (-1, 0), (0, 1), (0, -1)):
            yy, xx = y + dy, x + dx
            if 0 <= yy < h and 0 <= xx < w and not bg[yy, xx] and dark[yy, xx]:
                bg[yy, xx] = True
                q.append((yy, xx))
    alpha = np.where(bg, 0, 255).astype(np.uint8)
    return np.dstack([a.astype(np.uint8), alpha])


def shrink(rgba, scale):
    im = Image.fromarray(rgba, "RGBA").convert("RGBa")
    size = (max(1, round(im.width * scale)), max(1, round(im.height * scale)))
    return np.asarray(im.resize(size, Image.LANCZOS)).astype(np.uint8)  # premultiplied: edges go dark


def pack(small):
    """Palette (255 colours, RGB565 in the canvas's byte order), and rows:
    start in the data, first x, length; index 0 is see-through."""
    h, w, _ = small.shape
    seen = small[..., 3] >= 128
    rgb = Image.fromarray(np.ascontiguousarray(small[..., :3]), "RGB")
    q = rgb.quantize(colors=255, method=Image.Quantize.MEDIANCUT, dither=Image.Dither.NONE)
    pal = np.array(q.getpalette()[: 255 * 3]).reshape(-1, 3)
    idx = np.asarray(q).astype(int) + 1
    idx = np.where(seen, idx, 0)
    r, g, b = pal[:, 0], pal[:, 1], pal[:, 2]
    v = ((r >> 3) << 11) | ((g >> 2) << 5) | (b >> 3)
    v = np.where(v == 0, 0x0020, v)  # real black stays visible
    v = ((v & 0xFF) << 8) | (v >> 8)
    palette = [0] + [int(c) for c in v] + [0] * (255 - len(v))
    data, rows = [], []
    for y in range(h):
        xs = np.where(idx[y] > 0)[0]
        if len(xs) == 0:
            rows.append((len(data), 0, 0))
            continue
        x0, x1 = int(xs.min()), int(xs.max()) + 1
        rows.append((len(data), x0, x1 - x0))
        data.extend(int(i) for i in idx[y, x0:x1])
    return palette, data, rows


def blur(field, radius):
    im = Image.fromarray((np.clip(field, 0, 1) * 255).astype(np.uint8), "L")
    return np.asarray(im.filter(ImageFilter.GaussianBlur(radius))).astype(float) / 255.0


def make_rig(name, h, w, scale):
    rig = RIGS[name]
    mh, mw = (round(h * scale) + 1) // 2, (round(w * scale) + 1) // 2
    ys, xs = np.mgrid[0:mh, 0:mw].astype(float)
    x, y = (xs + 0.5) * 2 / scale, (ys + 0.5) * 2 / scale
    head = blur(rig["head"](x, y) * 1.0, 3)
    best = np.zeros((mh, mw)); which = np.zeros((mh, mw), int)
    for i, pname in enumerate(PART_NAMES):
        if pname not in rig["parts"]:
            continue
        f, _ = rig["parts"][pname]
        wgt = blur(f(x, y) * 1.0, 3)
        better = wgt > best
        best = np.where(better, wgt, best)
        which = np.where(better, i + 1, which)
    part = np.where(best > 0.02, (which << 5) | np.round(best * 31).astype(int), 0)
    pivots = [rig["parts"].get(p, (None, (0, 0)))[1] for p in PART_NAMES]
    return mw, mh, np.round(head * 255).astype(np.uint8), part.astype(np.uint8), rig["neck"], pivots


def cname(n):
    return n[0].upper() + n[1:]


sprites, rigs, faces = [], {}, {}
for name, (src, box, scale) in PICTURES.items():
    rgba = cut_out(src.crop(box))
    small = shrink(rgba, scale)
    palette, data, rows = pack(small)
    sprites.append((name, small.shape[1], small.shape[0], palette, data, rows))
    if name in FACES:
        faces[name] = (scale, FACES[name])
    if name in RIGS:
        rigs[name] = (scale,) + make_rig(name, rgba.shape[0], rgba.shape[1], scale)
    if os.environ.get("LADY_PREVIEW"):
        Image.fromarray(small, "RGBa").convert("RGBA").save(os.path.join(os.environ["LADY_PREVIEW"], name + ".png"))

os.makedirs(OUT, exist_ok=True)
with open(os.path.join(OUT, "LadySprites.h"), "w") as f:
    f.write("#pragma once\n// Made by kids-puck/tools/lady_sprites.py from Bjorn's Lady pictures: don't edit.\n\n")
    f.write("#include <cstdint>\n\n#include \"patterns/paws/PawsSprites.h\"\n\nnamespace lady {\n\n")
    f.write("// A picture in 255 colours: palette[0] is see-through; each row keeps only\n"
            "// rowLen[y] pixels from rowX0[y], starting at rowAt[y] in data.\n")
    f.write("struct Sprite {\n  uint16_t w, h;\n  const uint16_t* palette;\n  const uint8_t* data;\n"
            "  const uint32_t* rowAt;\n  const uint16_t* rowX0;\n  const uint16_t* rowLen;\n  int16_t x, y;\n};\n\n")
    f.write("// The colour of one pixel, in the canvas's byte order, 0 if see-through.\n")
    f.write("inline uint16_t pick(const Sprite& s, int x, int y) {\n"
            "  if (static_cast<unsigned>(y) >= s.h) return 0;\n"
            "  const int dx = x - s.rowX0[y];\n"
            "  if (static_cast<unsigned>(dx) >= s.rowLen[y]) return 0;\n"
            "  return s.palette[s.data[s.rowAt[y] + dx]];\n}\n\n")
    for s in sprites:
        f.write(f"extern const Sprite k{cname(s[0])};\n")
    for n in faces:
        f.write(f"extern const paws::Face k{cname(n)}Face;\n")
    for n in rigs:
        f.write(f"extern const paws::Rig k{cname(n)}Rig;\n")
    f.write("\n}  // namespace lady\n")
with open(os.path.join(OUT, "LadySprites.cpp"), "w") as f:
    f.write("// Made by kids-puck/tools/lady_sprites.py from Bjorn's Lady pictures: don't edit.\n")
    f.write('#include "patterns/lady/LadySprites.h"\n\nnamespace lady {\nnamespace {\n')

    def arr(ctype, label, vals, per=32):
        f.write(f"const {ctype} {label}[{max(1, len(vals))}] = {{\n")
        for i in range(0, len(vals), per):
            f.write(",".join(str(int(v)) for v in vals[i:i + per]) + ",\n")
        if not vals:
            f.write("0\n")
        f.write("};\n")

    for name, w, h, palette, data, rows in sprites:
        arr("uint16_t", f"k{name}Pal", palette, 16)
        arr("uint8_t", f"k{name}Data", data)
        arr("uint32_t", f"k{name}At", [r[0] for r in rows], 16)
        arr("uint16_t", f"k{name}X0", [r[1] for r in rows])
        arr("uint16_t", f"k{name}Len", [r[2] for r in rows])
    for name, (scale, mw, mh, head, part, neck, pivots) in rigs.items():
        arr("uint8_t", f"k{name}HeadMap", list(head.flatten()))
        arr("uint8_t", f"k{name}PartMap", list(part.flatten()))
    f.write("}  // namespace\n\n")
    for name, w, h, *_ in sprites:
        f.write(f"const Sprite k{cname(name)} = {{{w}, {h}, k{name}Pal, k{name}Data, k{name}At, k{name}X0, "
                f"k{name}Len, 0, 0}};\n")
    for name, (scale, (eyes, mouth)) in faces.items():
        e = [(x * scale, y * scale, rx * scale, ry * scale) for x, y, rx, ry in eyes]
        f.write(f"const paws::Face k{cname(name)}Face = {{{{{e[0][0]:.1f}f, {e[1][0]:.1f}f}}, "
                f"{{{e[0][1]:.1f}f, {e[1][1]:.1f}f}}, {{{e[0][2]:.1f}f, {e[1][2]:.1f}f}}, "
                f"{{{e[0][3]:.1f}f, {e[1][3]:.1f}f}}, {mouth[0] * scale:.1f}f, {mouth[1] * scale:.1f}f}};\n")
    for name, (scale, mw, mh, head, part, neck, pivots) in rigs.items():
        px = ", ".join(f"{p[0] * scale:.1f}f" for p in pivots)
        py = ", ".join(f"{p[1] * scale:.1f}f" for p in pivots)
        f.write(f"const paws::Rig k{cname(name)}Rig = {{{mw}, {mh}, k{name}HeadMap, k{name}PartMap, "
                f"{neck[0] * scale:.1f}f, {neck[1] * scale:.1f}f, {{{px}}}, {{{py}}}}};\n")
    f.write("\n}  // namespace lady\n")

total = sum(len(s[4]) + 512 + len(s[5]) * 8 for s in sprites)
rigBytes = sum(2 * r[1] * r[2] for r in rigs.values())
print(f"{len(sprites)} sprites, {total // 1024} KB; rigs {rigBytes // 1024} KB")
for name, w, h, palette, data, rows in sprites:
    print(f"  {name}: {w} x {h}, {len(data) // 1024} KB")
if os.environ.get("LADY_PREVIEW"):
    for name, (scale, mw, mh, head, part, neck, pivots) in rigs.items():
        hue = np.array([[0, 0, 0], [255, 80, 80], [255, 160, 60], [80, 255, 80], [80, 200, 255], [0, 0, 0], [0, 0, 0]])
        img = (head[..., None] / 255.0) * np.array([70, 70, 70]) + hue[part >> 5] * ((part & 31)[..., None] / 31.0)
        Image.fromarray(np.clip(img, 0, 255).astype(np.uint8)).resize((mw * 4, mh * 4), Image.NEAREST).save(
            os.path.join(os.environ["LADY_PREVIEW"], f"rig-{name}.png"))
