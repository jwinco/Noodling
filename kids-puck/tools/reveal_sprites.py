#!/usr/bin/env python3
"""The first-time reveal pictures (Kids Puck update 26).

    python3 tools/reveal_sprites.py

Run from kids-puck/. Reads the owner's three four-frame reveal sheets (never
changed), in reading order: hidden at rest, hidden wiggling, peeking out,
coming out:

    bjorn/poses/hatching-reveal.png     Lady under her rug
    timber/poses/hatching-reveal.png    Timber in his box
    woodies/poses/hatching-reveal.png   Woodies in his box

Each frame is cut out of its quarter of the sheet (pet_sprites.cut_out) and
trimmed. Its anchor (k<Pet>Anchor) is the middle of the rug's or
box's bottom edge, found from the lowest rows of the picture, so the watch
can stand every frame on the same spot and the rug or box wiggles without
jumping. Writes firmware/src/patterns/reveal/RevealSprites.cpp/.h.
Set PET_PREVIEW=<folder> to also write the cut-outs.
"""
import os
import numpy as np
from PIL import Image

from pet_sprites import ROOT, cut_out, shrink, lift_and_rim, pack, sheet

PETS = [
    # name, sheet, scale, dark_below, rim
    ("lady", ("bjorn", "poses", "hatching-reveal.png"), 0.44, 26, None),
    ("timber", ("timber", "poses", "hatching-reveal.png"), 0.40, 8, (70, 62, 58)),
    ("woodies", ("woodies", "poses", "hatching-reveal.png"), 0.40, 8, (62, 62, 70)),
]


def frames(im):
    w, h = im.size
    hw, hh = w // 2, h // 2
    return [im.crop((0, 0, hw, hh)), im.crop((hw, 0, w, hh)), im.crop((0, hh, hw, h)), im.crop((hw, hh, w, h))]


def drop_specks(small):
    """Keep only the big pieces: a speck of the sheet left on its own would
    move the trim and the anchor."""
    from scipy import ndimage
    seen = small[..., 3] >= 128
    lab, n = ndimage.label(seen)
    if n <= 1:
        return small
    sizes = ndimage.sum(seen, lab, range(1, n + 1))
    keep = np.isin(lab, [i + 1 for i, z in enumerate(sizes) if z >= 0.02 * sizes.max()])
    out = small.copy()
    out[..., 3] = np.where(keep, out[..., 3], 0)
    for i in range(3):
        out[..., i] = np.where(keep, out[..., i], 0)
    return out


def base_width(rgba):
    """How wide the rug or box is along its bottom: the widest row of the
    lowest eighth of the picture."""
    s = rgba[..., 3] >= 128
    rows = np.where(s.any(axis=1))[0]
    lo, hi = rows.min(), rows.max() + 1
    band = s[hi - max(4, (hi - lo) // 8):hi]
    return max(int(r.sum()) for r in band)


def trim_and_anchor(small):
    small = drop_specks(small)
    seen = small[..., 3] >= 128
    ys, xs = np.where(seen)
    y0, y1, x0, x1 = ys.min(), ys.max() + 1, xs.min(), xs.max() + 1
    m = 2
    y0, x0 = max(0, y0 - m), max(0, x0 - m)
    y1, x1 = min(small.shape[0], y1 + m), min(small.shape[1], x1 + m)
    out = small[y0:y1, x0:x1]
    s = out[..., 3] >= 128
    rows = np.where(s.any(axis=1))[0]
    bottom = rows.max() + 1
    # The bottom edge's middle: the lowest quarter of the picture, which is
    # the rug's fringe or the box's base in every frame.
    band = s[max(0, bottom - max(4, (bottom - rows.min()) // 4)):bottom]
    bx = np.where(band.any(axis=0))[0]
    ax = (bx.min() + bx.max() + 1) / 2.0
    return out, int(round(ax)), int(bottom)


def main():
    out_dir = os.path.join(ROOT, "firmware", "src", "patterns", "reveal")
    preview = os.environ.get("PET_PREVIEW")
    sprites = []
    for name, path, scale, dark, rim in PETS:
        # The sheets don't always draw the rug or box at one size: each frame
        # is scaled so its base is as wide as the first frame's.
        cuts = [drop_specks(cut_out(fr, dark)) for fr in frames(sheet(*path))]
        widths = [base_width(c) for c in cuts]
        for i, cut in enumerate(cuts):
            small = shrink(cut, scale * widths[0] / widths[i])
            if rim:
                small = lift_and_rim(small, rim)
            small, ax, ay = trim_and_anchor(small)
            palette, data, rows = pack(small)
            label = f"{name}{i}"
            sprites.append((label, small.shape[1], small.shape[0], palette, data, rows, ax, ay))
            if preview:
                Image.fromarray(np.ascontiguousarray(small), "RGBa").convert("RGBA").save(
                    os.path.join(preview, f"reveal-{label}.png"))
    made = "// Made by kids-puck/tools/reveal_sprites.py from the owner's reveal sheets: don't edit.\n"
    os.makedirs(out_dir, exist_ok=True)
    with open(os.path.join(out_dir, "RevealSprites.h"), "w") as f:
        f.write("#pragma once\n" + made + "\n#include \"patterns/SheetSprite.h\"\n\nnamespace reveal {\n\n")
        f.write("// Four frames each: hidden at rest, hidden wiggling, peeking, coming out.\n")
        f.write("// Anchor: the middle of the rug's or box's bottom edge, x then y, in sprite pixels.\n")
        for pet in ("lady", "timber", "woodies"):
            f.write(f"extern const sheet::Sprite k{pet[0].upper() + pet[1:]}[4];\n")
            f.write(f"extern const int16_t k{pet[0].upper() + pet[1:]}Anchor[4][2];\n")
        f.write("\n}  // namespace reveal\n")
    with open(os.path.join(out_dir, "RevealSprites.cpp"), "w") as f:
        f.write(made + '#include "patterns/reveal/RevealSprites.h"\n\nnamespace reveal {\nnamespace {\n')

        def arr(ctype, label, vals, per=32):
            f.write(f"const {ctype} {label}[{max(1, len(vals))}] = {{\n")
            for i in range(0, len(vals), per):
                f.write(",".join(str(int(v)) for v in vals[i:i + per]) + ",\n")
            f.write("};\n")

        for label, w, h, palette, data, rows, ax, ay in sprites:
            arr("uint16_t", f"k{label}Pal", palette, 16)
            arr("uint8_t", f"k{label}Data", data)
            arr("uint32_t", f"k{label}At", [r[0] for r in rows], 16)
            arr("uint16_t", f"k{label}X0", [r[1] for r in rows])
            arr("uint16_t", f"k{label}Len", [r[2] for r in rows])
        f.write("}  // namespace\n\n")
        for pet in ("lady", "timber", "woodies"):
            f.write(f"const sheet::Sprite k{pet[0].upper() + pet[1:]}[4] = {{\n")
            for label, w, h, palette, data, rows, ax, ay in sprites:
                if label.startswith(pet):
                    f.write(f"    {{{w}, {h}, k{label}Pal, k{label}Data, k{label}At, k{label}X0, k{label}Len, 0, 0}},\n")
            f.write("};\n")
            anchors = ", ".join(f"{{{ax}, {ay}}}" for label, w, h, palette, data, rows, ax, ay in sprites
                                if label.startswith(pet))
            f.write(f"const int16_t k{pet[0].upper() + pet[1:]}Anchor[4][2] = {{{anchors}}};\n")
        f.write("\n}  // namespace reveal\n")
    total = 0
    for label, w, h, palette, data, rows, ax, ay in sprites:
        size = len(data) + 512 + len(rows) * 8
        total += size
        print(f"  {label}: {w} x {h}, anchor ({ax}, {ay}), {size // 1024} KB")
    print(f"reveal: {len(sprites)} sprites, {total // 1024} KB")


if __name__ == "__main__":
    main()
