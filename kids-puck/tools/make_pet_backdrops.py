#!/usr/bin/env python3
"""Pet backgrounds (Kids Puck update 22): one picture of each pet, cut from
its own sheet (never changed) and set in the middle of a black square, for
the clock and menus. Run from kids-puck/; writes art/updated/pets/<pet>.png.
Then make each a header: python3 tools/art_to_header.py art/updated/pets/<pet>.png kid_pet_<pet> 85

Dusty has no drawing sheet (the watch paints him), so his is a simulator
picture of the grown-up moth with the buttons hidden,
art/updated/pets/dusty-from-the-simulator.png.
"""
import os
import sys

import numpy as np
from PIL import Image, ImageFilter

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from pet_sprites import cut_out, grow  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = os.path.join(ROOT, "art", "updated", "pets")
SIZE = 1254
# pet: (sheet, crop box, share of the square's height, dark_below, lift)
# lift > 0 brightens the shadows (gamma) and puts a soft charcoal glow
# behind the pet, so a black pet still shows dimmed behind the clock.
PETS = {
    "paws": ("artemis/paws-growth.png", (612, 566, 1237, 1154), 0.68, 26, 0.0),
    "lady": ("bjorn/lady-growth-stylized.png", grow((711, 502, 1161, 1112)), 0.72, 26, 0.0),
    "timber": ("timber/poses/sheet-5-listening-howl-and-rumpus.png", grow((48, 66, 343, 550)), 0.72, 8, 0.5),
    "woodies": ("woodies/woodies-growth.png", grow((734, 477, 1166, 1142)), 0.74, 8, 0.6),
    "dusty": ("art/updated/pets/dusty-from-the-simulator.png", (110, 30, 356, 340), 0.7, 6, 0.45),
}

for pet, (src, box, share, dark, lift) in PETS.items():
    im = Image.open(os.path.join(ROOT, src)).convert("RGB").crop(box)
    rgba = cut_out(im, dark)
    if lift > 0:
        f = rgba[..., :3].astype(float) / 255.0
        rgba[..., :3] = np.clip(255.0 * f ** (1.0 - lift), 0, 255).astype(np.uint8)
    pic = Image.fromarray(rgba, "RGBA")
    h = int(SIZE * share)
    w = int(pic.width * h / pic.height)
    pic = pic.resize((w, h), Image.LANCZOS)
    out = Image.new("RGBA", (SIZE, SIZE), (0, 0, 0, 255))
    at = ((SIZE - w) // 2, (SIZE - h) // 2 + int(SIZE * 0.02))
    if lift > 0:
        mask = Image.new("L", (SIZE, SIZE), 0)
        mask.paste(pic.getchannel("A"), at)
        mask = mask.filter(ImageFilter.MaxFilter(9)).filter(ImageFilter.GaussianBlur(28))
        glow = Image.new("RGBA", (SIZE, SIZE), (70, 70, 84, 255))
        glow.putalpha(mask.point(lambda v: int(v * 0.8)))
        out.alpha_composite(glow)
    out.alpha_composite(pic, at)
    out.convert("RGB").save(os.path.join(OUT, pet + ".png"))
    print(pet, w, h)
