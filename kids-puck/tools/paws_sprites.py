#!/usr/bin/env python3
"""Turns Artemis's Paws concept pictures into watch sprites (Kids Puck update 16).

    python3 tools/paws_sprites.py

Run from kids-puck/. Reads artemis/paws-growth.png and artemis/paws-bedtime.png
(never changed), cuts each drawing out of its black background, splits the
wings off the flying picture so they can flap, shrinks each to watch size and
writes firmware/src/patterns/paws/PawsSprites.cpp/.h: RGB565 pixels in the
canvas's byte order, 0 for see-through. Needs Pillow and numpy.

The sitting baby and grown-up also get a rig (the owner, after the first
try: "you're using the paws art too literally ... make it smoother"): soft
weight maps saying how much each spot belongs to the head, an ear, the jaw,
the tail or a wing, so the watch can bend the picture smoothly (a head tilt,
an ear twitch, chewing, a tail swish, flapping) with no cut lines.
"""
from collections import deque
import os
import numpy as np
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
OUT = os.path.join(ROOT, "firmware", "src", "patterns", "paws")

growth = Image.open(os.path.join(ROOT, "artemis", "paws-growth.png")).convert("RGB")
bedtime = Image.open(os.path.join(ROOT, "artemis", "paws-bedtime.png")).convert("RGB")

# name: (sheet, crop box, height on the watch in pixels as stored, anchors in
# crop pixels: eyes (x, y, r) and mouth (x, y); None where not used)
PICTURES = {
    "egg": (growth, (139, 150, 487, 480), 210, None, None),
    "baby": (growth, (739, 143, 1121, 471), 200, [(124, 122, 20, 22), (213, 121, 24, 22)], (165, 165)),
    "kitten": (growth, (97, 672, 535, 1156), 250, None, None),
    "adult": (growth, (612, 566, 1237, 1154), 280, [(263, 140, 26, 20), (341, 152, 19, 18)], (310, 180)),
    "fly": (bedtime, (28, 23, 929, 780), 250, None, None),
    "curl": (bedtime, (956, 277, 1743, 799), 220, None, None),
}


def cut_out(im):
    """RGBA with the black background (reached from the edges) see-through."""
    a = np.asarray(im).astype(int)
    h, w, _ = a.shape
    dark = a.max(axis=2) < 30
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


def wing_masks(name, rgba):
    """The wing pixels, split off so they can flap: [(mask, pivot), ...]."""
    h, w, _ = rgba.shape
    ys, xs = np.mgrid[0:h, 0:w]
    r, g, b, al = (rgba[..., i].astype(int) for i in range(4))
    lum = (r * 3 + g * 6 + b) / 10
    feather = (al > 0) & (lum < 115) & (r - b < 70)
    if name == "fly":
        near = feather & (xs < 570) & ((ys < 400) | ((xs < 330) & (ys < 430))) & ~((xs > 520) & (ys > 230))
        far = feather & (xs > 630) & ((ys < 212) | ((xs > 785) & (ys < 260)))
        return [(near, (520, 400)), (far, (700, 250))]
    return []


def shrink(rgba, scale):
    im = Image.fromarray(rgba, "RGBA").convert("RGBa")
    size = (max(1, round(im.width * scale)), max(1, round(im.height * scale)))
    small = np.asarray(im.resize(size, Image.LANCZOS)).astype(int)  # premultiplied: edges go dark, as on black
    return small


def to565(small):
    r, g, b, a = (small[..., i] for i in range(4))
    v = ((r >> 3) << 11) | ((g >> 2) << 5) | (b >> 3)
    v = np.where(v == 0, 0x0020, v)  # real black stays visible
    v = np.where(a < 128, 0, v)
    v = ((v & 0xFF) << 8) | (v >> 8)  # the canvas keeps its two bytes swapped
    return v.astype(np.uint16)


def bbox(mask):
    ys, xs = np.where(mask)
    return xs.min(), ys.min(), xs.max() + 1, ys.max() + 1


# Rigs, in crop pixels. Parts: 1 left ear, 2 right ear, 3 jaw, 4 tail, 5 left
# wing, 6 right wing. Each region is a shape (not the drawing's pixels), so
# the bend is smooth across the picture and the space round it.
PART_NAMES = ["earL", "earR", "jaw", "tail", "wingL", "wingR"]
RIGS = {
    "baby": {
        "neck": (165, 195),
        "head": lambda x, y: ramp(y, 200, 172) * ramp(x, 300, 285),
        "parts": {
            "earL": (lambda x, y: ell(x, y, 80, 38, 48, 52), (98, 85)),
            "earR": (lambda x, y: ell(x, y, 228, 35, 48, 48), (212, 80)),
            "jaw": (lambda x, y: ell(x, y, 165, 170, 32, 18), (165, 150)),
            "tail": (lambda x, y: np.maximum((x > 300) & (y < 205), x > 322) * (y > 95) * ramp(y, 300, 230),
                     (318, 300)),
            "wingL": (lambda x, y: ramp(x, 118, 98) * (y > 160) * (y < 305), (118, 215)),
            "wingR": (lambda x, y: ramp(x, 232, 250) * (x < 322) * ((x < 300) | (y > 205)) * (y > 165) * (y < 290),
                      (232, 215)),
        },
    },
    "adult": {
        "neck": (310, 268),
        "head": lambda x, y: ramp(y, 272, 232) * ramp(x, 168, 190) * ramp(x, 448, 425),
        "parts": {
            "earL": (lambda x, y: ell(x, y, 228, 62, 48, 66), (250, 125)),
            "earR": (lambda x, y: ell(x, y, 378, 68, 48, 66), (362, 128)),
            "jaw": (lambda x, y: ell(x, y, 308, 186, 34, 14), (308, 170)),
            "tail": (lambda x, y: np.maximum((x > 392) & (y > 445), (x > 335) & (y > 505)) * 1.0, (395, 470)),
            "wingL": (lambda x, y: ramp(x, 192, 172) * ramp(y, 452, 430), (205, 255)),
            "wingR": (lambda x, y: ramp(x, 412, 432) * ramp(y, 445, 425), (415, 255)),
        },
    },
}


def ramp(v, zero, one):
    """0 at `zero`, 1 at `one`, smooth between."""
    t = np.clip((v - zero) / (one - zero), 0.0, 1.0)
    return t * t * (3 - 2 * t)


def ell(x, y, cx, cy, rx, ry):
    d = np.sqrt(((x - cx) / rx) ** 2 + ((y - cy) / ry) ** 2)
    return ramp(d, 1.0, 0.6)


def blur(field, radius):
    im = Image.fromarray((np.clip(field, 0, 1) * 255).astype(np.uint8), "L")
    from PIL import ImageFilter
    return np.asarray(im.filter(ImageFilter.GaussianBlur(radius))).astype(float) / 255.0


def make_rig(name, h, w, scale):
    """Two maps at half the stored size: head weight (0-255), and the one other
    part each spot belongs to most (part << 5 | weight 0-31)."""
    rig = RIGS[name]
    mh, mw = (round(h * scale) + 1) // 2, (round(w * scale) + 1) // 2
    ys, xs = np.mgrid[0:mh, 0:mw].astype(float)
    x, y = (xs + 0.5) * 2 / scale, (ys + 0.5) * 2 / scale  # back to crop pixels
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


rigs = {}
sprites = []  # (c name, w, h, values, x, y, pivot x, pivot y)
anchors = {}
for name, (sheet, box, height, eyes, mouth) in PICTURES.items():
    rgba = cut_out(sheet.crop(box))
    scale = height / rgba.shape[0]
    wings = wing_masks(name, rgba)
    body = rgba.copy()
    for i, (mask, pivot) in enumerate(wings):
        part = np.zeros_like(rgba)
        part[mask] = rgba[mask]
        body[mask, 3] = 0
        x0, y0, x1, y1 = bbox(mask)
        small = shrink(part[y0:y1, x0:x1], scale)
        sprites.append((f"{name}Wing{i}", small.shape[1], small.shape[0], to565(small),
                        round(x0 * scale), round(y0 * scale), round(pivot[0] * scale), round(pivot[1] * scale)))
    small = shrink(body, scale)
    sprites.append((name, small.shape[1], small.shape[0], to565(small), 0, 0, 0, 0))
    anchors[name] = (scale, eyes, mouth)
    if name in RIGS:
        rigs[name] = (scale,) + make_rig(name, rgba.shape[0], rgba.shape[1], scale)

os.makedirs(OUT, exist_ok=True)
with open(os.path.join(OUT, "PawsSprites.h"), "w") as f:
    f.write("#pragma once\n// Made by kids-puck/tools/paws_sprites.py from Artemis's Paws pictures: don't edit.\n\n")
    f.write("#include <cstdint>\n\nnamespace paws {\n\n")
    f.write("// RGB565 in the canvas's byte order, 0 see-through. x, y: where it sits in its\n"
            "// whole picture (wings); px, py: the point a wing turns about, in that picture.\n")
    f.write("struct Sprite {\n  uint16_t w, h;\n  const uint16_t* pixels;\n  int16_t x, y, px, py;\n};\n\n")
    f.write("struct Face {\n  float eyeX[2], eyeY[2], eyeRX[2], eyeRY[2];\n  float mouthX, mouthY;\n};\n\n")
    f.write("// How the picture bends (see paws_sprites.py). Maps are mw x mh, half the\n"
            "// sprite's size: head weight 0-255, and part (1 earL, 2 earR, 3 jaw, 4 tail,\n"
            "// 5 wingL, 6 wingR) << 5 | its weight 0-31. Pivots in sprite pixels.\n")
    f.write("constexpr int kRigParts = 6;\n")
    f.write("struct Rig {\n  uint16_t mw, mh;\n  const uint8_t* head;\n  const uint8_t* part;\n"
            "  float neckX, neckY;\n  float pivX[kRigParts], pivY[kRigParts];\n};\n\n")
    for s in sprites:
        f.write(f"extern const Sprite k{s[0][0].upper() + s[0][1:]};\n")
    for name, (scale, eyes, mouth) in anchors.items():
        if eyes:
            f.write(f"extern const Face k{name[0].upper() + name[1:]}Face;\n")
    for name in rigs:
        f.write(f"extern const Rig k{name[0].upper() + name[1:]}Rig;\n")
    f.write("\n}  // namespace paws\n")
with open(os.path.join(OUT, "PawsSprites.cpp"), "w") as f:
    f.write("// Made by kids-puck/tools/paws_sprites.py from Artemis's Paws pictures: don't edit.\n")
    f.write('#include "patterns/paws/PawsSprites.h"\n\nnamespace paws {\nnamespace {\n')
    for s in sprites:
        vals = s[3].flatten()
        f.write(f"const uint16_t k{s[0]}Pixels[{len(vals)}] = {{\n")
        for i in range(0, len(vals), 24):
            f.write(",".join(str(int(v)) for v in vals[i:i + 24]) + ",\n")
        f.write("};\n")
    for name, (scale, mw, mh, head, part, neck, pivots) in rigs.items():
        for label, arr in (("Head", head), ("Part", part)):
            vals = arr.flatten()
            f.write(f"const uint8_t k{name}{label}Map[{len(vals)}] = {{\n")
            for i in range(0, len(vals), 32):
                f.write(",".join(str(int(v)) for v in vals[i:i + 32]) + ",\n")
            f.write("};\n")
    f.write("}  // namespace\n\n")
    for s in sprites:
        cname = s[0][0].upper() + s[0][1:]
        f.write(f"const Sprite k{cname} = {{{s[1]}, {s[2]}, k{s[0]}Pixels, {s[4]}, {s[5]}, {s[6]}, {s[7]}}};\n")
    for name, (scale, eyes, mouth) in anchors.items():
        if eyes:
            e = [(x * scale, y * scale, rx * scale, ry * scale) for x, y, rx, ry in eyes]
            f.write(f"const Face k{name[0].upper() + name[1:]}Face = {{{{{e[0][0]:.1f}f, {e[1][0]:.1f}f}}, "
                    f"{{{e[0][1]:.1f}f, {e[1][1]:.1f}f}}, {{{e[0][2]:.1f}f, {e[1][2]:.1f}f}}, "
                    f"{{{e[0][3]:.1f}f, {e[1][3]:.1f}f}}, "
                    f"{mouth[0] * scale:.1f}f, {mouth[1] * scale:.1f}f}};\n")
    for name, (scale, mw, mh, head, part, neck, pivots) in rigs.items():
        px = ", ".join(f"{p[0] * scale:.1f}f" for p in pivots)
        py = ", ".join(f"{p[1] * scale:.1f}f" for p in pivots)
        f.write(f"const Rig k{name[0].upper() + name[1:]}Rig = {{{mw}, {mh}, k{name}HeadMap, k{name}PartMap, "
                f"{neck[0] * scale:.1f}f, {neck[1] * scale:.1f}f, {{{px}}}, {{{py}}}}};\n")
    f.write("\n}  // namespace paws\n")
total = sum(s[1] * s[2] for s in sprites)
rigBytes = sum(2 * r[1] * r[2] for r in rigs.values())
print(f"{len(sprites)} sprites, {total} pixels, {total * 2 // 1024} KB; rigs {rigBytes // 1024} KB")
# Previews of the rigs, to check the regions by eye.
for name, (scale, mw, mh, head, part, neck, pivots) in rigs.items():
    hue = np.array([[0, 0, 0], [255, 80, 80], [255, 160, 60], [80, 255, 80], [80, 200, 255], [180, 80, 255],
                    [255, 80, 220]])
    img = np.zeros((mh, mw, 3))
    img += (head[..., None] / 255.0) * np.array([70, 70, 70])
    img += hue[part >> 5] * ((part & 31)[..., None] / 31.0)
    Image.fromarray(np.clip(img, 0, 255).astype(np.uint8)).resize((mw * 4, mh * 4), Image.NEAREST).save(
        os.environ.get("RIG_PREVIEW", "/tmp") + f"/rig-{name}.png")
for s in sprites:
    print(f"  {s[0]}: {s[1]} x {s[2]} at {s[4]},{s[5]} pivot {s[6]},{s[7]}")
