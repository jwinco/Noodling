#!/usr/bin/env python3
"""Turns a kid's pet pictures into watch sprites (Kids Puck updates 20, 21).

    python3 tools/pet_sprites.py lady      # Bjorn's cat, from bjorn/
    python3 tools/pet_sprites.py timber    # the family's dog Timber, from timber/
    python3 tools/pet_sprites.py woodies   # the family's cat Woodies, from woodies/

Run from kids-puck/. Reads the pet's sheets (never changed), cuts each pose
out of its black background and writes
firmware/src/patterns/<pet>/<Pet>Sprites.cpp/.h. Needs Pillow and numpy.
Set PET_PREVIEW=<folder> to also write each cut-out and the rig maps.

The sprites are stored small (patterns/SheetSprite.h): each has its own
255-colour palette (one byte a pixel) and only the stretch of each row
between its first and last visible pixel. The two sitting pictures of each
pet have a rig, like Paws's (tools/paws_sprites.py): soft weight maps for
the head and one other part (ears, jaw, tail) so the watch can bend the
picture smoothly. The action poses are shown whole, dissolving between.

Timber is mostly black, on a black screen, so his cut-outs get a faint
rim of light round the edge and his darkest fur is lifted a little.
"""
from collections import deque
import os
import sys
import numpy as np
from PIL import Image, ImageFilter

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)


def sheet(*path):
    return Image.open(os.path.join(ROOT, *path)).convert("RGB")


_CELLS = {}


def cell_box(im, i, m=6):
    """Update 37: the box round drawing i (left to right, top to bottom) of
    a sheet of six laid out 3 across and 2 down. The drawing is the big
    patch of picture whose middle is in that cell, plus the small bits
    (bubbles, a ball) whose middles are too; a drawing may reach past its
    cell's edge. Specks under 150 pixels are left out."""
    from scipy import ndimage
    key = id(im)
    if key not in _CELLS:
        w, h = im.size
        on = ndimage.binary_closing(np.asarray(im).astype(int).max(axis=2) > 30, iterations=4)
        lab, n = ndimage.label(on)
        sizes = ndimage.sum(on, lab, range(1, n + 1))
        boxes = [[] for _ in range(6)]
        for j, sl in enumerate(ndimage.find_objects(lab)):
            if sizes[j] < 150:
                continue
            cx, cy = (sl[1].start + sl[1].stop) / 2, (sl[0].start + sl[0].stop) / 2
            c = min(2, int(cx * 3 / w)) + 3 * min(1, int(cy * 2 / h))
            boxes[c].append((sl[1].start, sl[0].start, sl[1].stop, sl[0].stop))
        _CELLS[key] = [(max(0, min(b[0] for b in bs) - m), max(0, min(b[1] for b in bs) - m),
                        min(w, max(b[2] for b in bs) + m), min(h, max(b[3] for b in bs) + m)) for bs in boxes]
    return _CELLS[key][i]


def grow(b, m=6):
    return (b[0] - m, b[1] - m, b[2] + m, b[3] + m)


def ramp(v, zero, one):
    t = np.clip((v - zero) / (one - zero), 0.0, 1.0)
    return t * t * (3 - 2 * t)


def ell(x, y, cx, cy, rx, ry):
    d = np.sqrt(((x - cx) / rx) ** 2 + ((y - cy) / ry) ** 2)
    return ramp(d, 1.0, 0.6)


PART_NAMES = ["earL", "earR", "jaw", "tail", "wingL", "wingR"]


def cut_out(im, dark_below=26):
    """RGBA with the black background (reached from the edges) see-through."""
    a = np.asarray(im).astype(int)
    h, w, _ = a.shape
    dark = a.max(axis=2) < dark_below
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


def make_rig(rig, h, w, scale):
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


def lady_config():
    """Bjorn's Lady. Update 20 drew her from the realistic sheets; since
    update 21 she is the owner's stylized Lady (softer, simpler fur, bigger
    green eyes): lady-growth-stylized.png and sheet 5 stylized. The older
    realistic sheets stay in bjorn/ but are no longer used."""
    def sheet_(n):
        return sheet("bjorn", n)

    growth = sheet_("lady-growth-stylized.png")
    cuddle = sheet_("poses/sheet-5-bedtime-and-affection-stylized.png")
    ADULT, KITTEN = 280.0 / 622.0, 200.0 / 399.0
    CUDDLE = 252.0 / 450.0

    PICTURES = {
        # (The rug: since update 26, tools/reveal_sprites.py.)
        "kitten": (growth, grow((772, 40, 1081, 427)), KITTEN),
        "adult": (growth, grow((711, 502, 1161, 1112)), ADULT),
        "kBedHop": (cuddle, grow((26, 193, 412, 543)), 0.6),
        "kBedSleep": (cuddle, grow((447, 273, 823, 542)), 0.6),
        "kiss": (cuddle, grow((858, 72, 1226, 542)), CUDDLE),
        "nibble": (cuddle, grow((45, 680, 351, 1118)), CUDDLE),
        "curl": (cuddle, grow((431, 838, 805, 1089)), CUDDLE),
        "rub": (cuddle, grow((842, 664, 1246, 1114)), CUDDLE),
    }
    # Update 37: the owner's four more stylized sheets (care, play, jumping,
    # kitten), so each pose has its own picture. Each sheet is scaled so its
    # sitting cat comes out as tall as "adult" (280) or "kitten".
    def sized(img, sit_cell, tall):
        b = cell_box(img, sit_cell)
        return tall / (b[3] - b[1])
    care, play = sheet_("poses/sheet-1-care-stylized.png"), sheet_("poses/sheet-2-play-stylized.png")
    jump, kit = sheet_("poses/sheet-3-jumping-stylized.png"), sheet_("poses/sheet-4-kitten-stylized.png")
    kitten_h = (427 - 40 + 12) * KITTEN
    for img, sit_cell, tall, names in (
            (care, 2, 280.0, ["eat", "drink", "content", "yawn", "ask", "groom"]),
            (play, 5, 280.0, ["leap", "pounce", "catch", "batL", "batR", "meow"]),
            (jump, 5, 280.0, ["crouch", "spring", "land", "walk", "stretch", "sitSide"]),
            (kit, 5, kitten_h, ["kWalk", "kMilk", "kYarn", "kJump", "kCurl", "kHappy"])):
        k = sized(img, sit_cell, tall)
        for i, n in enumerate(names):
            if n == "sitSide":
                continue  # the plain sit is "adult"
            PICTURES[n] = (img, cell_box(img, i), k)

    # Faces, in crop pixels: eyes (x, y, rx, ry) and the mouth.
    FACES = {
        "kitten": ([(102, 127, 16, 16), (172, 145, 18, 17)], (125, 180)),
        "adult": ([(110, 113, 15, 15), (175, 125, 17, 16)], (125, 170)),
    }
    # Rigs, in crop pixels: the neck pivot, a head weight map, and parts
    # (1 left ear, 2 right ear, 3 jaw, 4 tail) each turning about a pivot.
    RIGS = {
        "kitten": {
            "neck": (150, 205),
            "head": lambda x, y: ramp(y, 212, 188) * ramp(x, 40, 60) * ramp(x, 270, 250),
            "parts": {
                "earL": (lambda x, y: ell(x, y, 95, 45, 30, 45), (105, 80)),
                "earR": (lambda x, y: ell(x, y, 240, 80, 30, 40), (225, 105)),
                "jaw": (lambda x, y: ell(x, y, 125, 184, 18, 8), (125, 178)),
                "tail": (lambda x, y: (x > 268) * (y > 290) * 1.0, (275, 340)),
            },
        },
        "adult": {
            "neck": (160, 215),
            "head": lambda x, y: ramp(y, 222, 195) * ramp(x, 45, 65) * ramp(x, 290, 270),
            "parts": {
                "earL": (lambda x, y: ell(x, y, 100, 50, 30, 42), (110, 85)),
                "earR": (lambda x, y: ell(x, y, 240, 80, 30, 42), (225, 110)),
                "jaw": (lambda x, y: ell(x, y, 125, 174, 18, 8), (125, 168)),
                "tail": (lambda x, y: (x > 300) * (y > 500) * 1.0, (300, 560)),
            },
        },
    }
    return dict(name="lady", who="Bjorn's Lady", pictures=PICTURES, faces=FACES, rigs=RIGS, dark_below=26, rim=None)


def timber_config():
    """Timber, the family's dog (update 21). Boxes found on the black background."""
    def sheet_(n):
        return sheet("timber", n)

    growth, bedtime = sheet_("timber-growth.png"), sheet_("timber-bedtime.png")
    care, fetch = sheet_("poses/sheet-1-care.png"), sheet_("poses/sheet-2-fetch.png")
    rumpus, puppy = sheet_("poses/sheet-3-rumpus-and-howl.png"), sheet_("poses/sheet-4-puppy.png")
    motion = sheet_("poses/sheet-5-listening-howl-and-rumpus.png")  # the owner's motion keys
    MOTION = 280.0 / 496.0
    # The grown-up sitting picture is stored 280 px tall, the puppy's 200;
    # the other sheets are drawn at about the same size as those.
    ADULT, PUPPY = 280.0 / 510.0, 200.0 / 510.0
    PSHEET = PUPPY * 510.0 / 430.0

    PICTURES = {
        "puppy": (growth, grow((687, 29, 1051, 527)), PUPPY),
        "young": (growth, grow((29, 623, 506, 1190)), ADULT * 0.86),
        "stand": (growth, grow((616, 580, 1231, 1203)), ADULT * 0.86),
        "bedStand": (bedtime, grow((8, 309, 611, 920)), 0.46),
        "bedSleep": (bedtime, grow((643, 489, 1246, 914)), 0.46),
        "eat": (care, grow((31, 89, 407, 523)), ADULT),
        "drink": (care, grow((447, 87, 817, 525)), ADULT),
        "carrot": (care, grow((862, 167, 1243, 518)), ADULT),
        "snack": (care, grow((91, 656, 414, 1159)), ADULT),
        "adult": (motion, grow((48, 66, 343, 550)), MOTION),  # relaxed: the rigged sit
        "perk": (motion, grow((452, 58, 743, 550)), MOTION),  # ear bases up, tips floppy
        "tilt": (motion, grow((869, 41, 1163, 550)), MOTION),  # head over to his own left
        "run": (fetch, grow((27, 68, 395, 523)), ADULT),
        "chase": (fetch, grow((421, 138, 840, 491)), ADULT),
        "ballMouth": (fetch, grow((940, 59, 1180, 532)), ADULT),
        "disc": (fetch, grow((24, 641, 409, 1153)), ADULT),
        "stick": (fetch, grow((487, 677, 802, 1147)), ADULT),
        "stickDrop": (fetch, grow((884, 689, 1207, 1160)), ADULT),
        "couch": (rumpus, grow((15, 31, 423, 518)), ADULT),
        "bounce": (rumpus, grow((471, 55, 777, 488)), ADULT),
        "bow": (motion, grow((745, 632, 1212, 1150)), MOTION),  # the deeper play bow
        "pawsUp": (rumpus, grow((38, 554, 388, 1157)), ADULT),
        "hush": (motion, grow((40, 637, 328, 1149)), MOTION),  # the small lip curl
        "howl": (motion, grow((387, 632, 676, 1150)), MOTION),  # the round "ooo", muzzle up
        "pWalk": (puppy, grow((869, 141, 1195, 537)), PSHEET),
        "pBall": (puppy, grow((15, 697, 410, 1150)), PSHEET),
        "pHowl": (puppy, grow((467, 710, 745, 1123)), PSHEET),
        "pSleep": (puppy, grow((822, 834, 1238, 1109)), PSHEET),
    }
    FACES = {
        "puppy": ([(183, 95, 11, 10), (258, 85, 11, 10)], (237, 168)),
        "adult": ([(158, 72, 9, 8), (218, 70, 9, 8)], (190, 140)),
    }
    # Parts: 1 left ear, 2 right ear (as seen), 3 jaw, 4 tail. His floppy
    # ears turn about their bases, so a small turn lifts them (the perk).
    RIGS = {
        "puppy": {
            "neck": (205, 222),
            "head": lambda x, y: ramp(y, 228, 200) * ramp(x, 70, 90) * ramp(x, 345, 325),
            "parts": {
                "earL": (lambda x, y: ell(x, y, 105, 95, 40, 60), (130, 55)),
                "earR": (lambda x, y: ell(x, y, 305, 80, 38, 55), (282, 45)),
                "jaw": (lambda x, y: ell(x, y, 232, 180, 30, 14), (232, 168)),
                "tail": (lambda x, y: (x < 95) * (y > 405) * 1.0, (95, 440)),
            },
        },
        "adult": {
            "neck": (190, 178),
            "head": lambda x, y: ramp(y, 185, 160) * ramp(x, 70, 90) * ramp(x, 305, 285),
            "parts": {
                "earL": (lambda x, y: ell(x, y, 105, 85, 25, 45), (125, 40)),
                "earR": (lambda x, y: ell(x, y, 270, 80, 25, 45), (252, 38)),
                "jaw": (lambda x, y: ell(x, y, 190, 147, 24, 12), (190, 135)),
                "tail": (lambda x, y: (x < 80) * (y > 410) * 1.0, (80, 440)),
            },
        },
    }
    return dict(name="timber", who="the family's dog Timber", pictures=PICTURES, faces=FACES, rigs=RIGS,
                dark_below=8, rim=(70, 62, 58))


def woodies_config():
    """Woodies, the family's black cat (update 22; woodies/WOODIES.md).
    Stylized like Lady, black on black like Timber, so his cut-outs get the
    same lift and a charcoal rim. Frames that must hold the body still (the
    slow blink, the meows, the blep, the box) are cut with windows of the same
    size, lined up on the body so only the face changes."""
    def sheet_(n):
        return sheet("woodies", n)

    growth, bedtime = sheet_("woodies-growth.png"), sheet_("woodies-bedtime.png")
    care, blink = sheet_("poses/sheet-1-care.png"), sheet_("poses/sheet-2-slow-blink-and-meow.png")
    lounge, kit = sheet_("poses/sheet-3-lounging-and-affection.png"), sheet_("poses/sheet-4-kitten.png")
    blep = sheet_("poses/sheet-5-relaxed-blep.png")
    ADULT, KITTEN = 280.0 / 541.0, 200.0 / 417.0
    KSHEET = KITTEN * 405.0 / 440.0  # the kitten sheet draws him a little bigger
    BED = 0.4
    PICTURES = {
        # (The box he arrived in: since update 26, tools/reveal_sprites.py.)
        # The growth sheet: kitten (rigged), juvenile, grown-up.
        "kitten": (growth, grow((803, 27, 1058, 432)), KITTEN),
        "young": (growth, grow((83, 542, 563, 1098)), ADULT * 0.82),
        "grand": (growth, grow((734, 477, 1166, 1142)), ADULT * 0.82),
        "kWalk": (kit, grow((47, 737, 414, 1119)), KSHEET),
        "kMeow": (kit, grow((490, 683, 732, 1123)), KSHEET),
        "kSleep": (kit, grow((846, 855, 1229, 1120)), KSHEET),
        # Sheet 2: the rigged sit, and the slow blink and meows on the same body.
        "adult": (blink, (58, 36, 392, 577), ADULT),
        "half": (blink, (476, 36, 810, 577), ADULT),
        "closed": (blink, (894, 36, 1228, 577), ADULT),
        "meowA": (blink, (476, 663, 810, 1204), ADULT),
        "meowB": (blink, (894, 663, 1228, 1204), ADULT),
        # Sheet 1: canned food, the bathroom faucet, grooming.
        "eat": (care, grow((36, 94, 420, 541)), ADULT),
        "eatClose": (care, grow((469, 96, 792, 549)), ADULT),
        "lick": (care, grow((901, 48, 1189, 550)), ADULT),
        "faucet": (care, grow((22, 637, 409, 1187)), ADULT),
        "faucetDrink": (care, grow((438, 758, 837, 1183)), ADULT),
        "groom": (care, grow((945, 647, 1228, 1157)), ADULT),
        # Sheet 3: the couch back in the sun, stretch, cheek rub, toy tap.
        "climb": (lounge, (16, 141, 422, 560), ADULT),
        "lie": (lounge, (439, 155, 824, 560), ADULT),
        "nap": (lounge, (841, 224, 1239, 560), ADULT),
        "stretch": (lounge, grow((22, 665, 427, 1094)), ADULT),
        "rub": (lounge, grow((472, 633, 816, 1085)), ADULT),
        "toy": (lounge, grow((842, 675, 1239, 1102)), ADULT),
        # Sheet 5: the relaxed blep, three keys on one still body.
        "relax": (blep, (15, 359, 420, 870), ADULT * 0.95),
        "blep": (blep, (414, 358, 819, 869), ADULT * 0.95),
        "blepBlink": (blep, (822, 359, 1227, 870), ADULT * 0.95),
        # Bedtime: onto the pillow, then curled up (pillows sized to match).
        "bedStand": (bedtime, grow((63, 64, 852, 828)), BED),
        "bedSleep": (bedtime, grow((924, 336, 1731, 829)), BED * 692.0 / 792.0),
    }
    FACES = {
        "kitten": ([(50, 142, 13, 14), (116, 159, 19, 15)], (69, 195)),
        "adult": ([(74, 128, 13, 11), (146, 136, 18, 15)], (100, 171)),
    }
    RIGS = {
        "kitten": {
            "neck": (95, 235),
            "head": lambda x, y: ramp(y, 252, 215),
            "parts": {
                "earL": (lambda x, y: ell(x, y, 62, 50, 25, 45), (65, 92)),
                "earR": (lambda x, y: ell(x, y, 190, 80, 30, 40), (165, 108)),
                "jaw": (lambda x, y: ell(x, y, 69, 199, 18, 9), (69, 192)),
                "tail": (lambda x, y: (x > 175) * (y > 345) * 1.0, (175, 372)),
            },
        },
        "adult": {
            "neck": (115, 205),
            "head": lambda x, y: ramp(y, 222, 190),
            "parts": {
                "earL": (lambda x, y: ell(x, y, 82, 48, 24, 44), (90, 86)),
                "earR": (lambda x, y: ell(x, y, 195, 55, 28, 40), (180, 88)),
                "jaw": (lambda x, y: ell(x, y, 100, 175, 22, 10), (100, 167)),
                "tail": (lambda x, y: (x > 270) * (y > 430) * 1.0, (270, 470)),
            },
        },
    }
    # The couch, a sink and a leg reach the edge of their pictures: fade them into the black.
    return dict(name="woodies", who="the family's cat Woodies", pictures=PICTURES, faces=FACES, rigs=RIGS,
                dark_below=8, rim=(62, 62, 70), fade={"climb", "lie", "nap", "faucet", "rub"},
                pink={"blep", "blepBlink"})  # the tongue tip, brighter so it shows at watch size


def lift_and_rim(small, rim):
    """For a dark pet on a black screen: lift the darkest fur a little and add
    a soft rim of light two pixels wide round the outside."""
    out = small.astype(float)
    a = out[..., 3] / 255.0
    lum = (out[..., 0] * 3 + out[..., 1] * 6 + out[..., 2]) / 10
    lift = np.clip((60.0 - lum) / 60.0, 0, 1) * 18.0 * a
    for i in range(3):
        out[..., i] += lift
    seen = (small[..., 3] >= 128).astype(np.uint8) * 255
    m = Image.fromarray(seen, "L")
    near = np.asarray(m.filter(ImageFilter.MaxFilter(5))).astype(float) / 255.0
    soft = np.asarray(m.filter(ImageFilter.GaussianBlur(2.0))).astype(float) / 255.0
    ring = (near > 0) & (seen == 0)
    k = np.clip(soft * 2.2, 0, 1)
    for i in range(3):
        out[..., i] = np.where(ring, rim[i] * k, out[..., i])
    out[..., 3] = np.where(ring & (k > 0.15), 255, out[..., 3])
    return np.clip(out, 0, 255).astype(np.uint8)


def fade_edges(small, share=0.12):
    """Darken toward any side where the picture runs into its crop's edge,
    so a cut-off couch fades into the black screen."""
    h, w, _ = small.shape
    out = small.astype(float)
    seen = small[..., 3] >= 128
    ys, xs = np.mgrid[0:h, 0:w]
    k = np.ones((h, w))
    for touch, d, n in ((seen[:, 3].mean() > 0.15, xs, w), (seen[:, -4].mean() > 0.15, w - 1 - xs, w),
                        (seen[-4, :].mean() > 0.3, h - 1 - ys, h), (seen[3, :].mean() > 0.04, ys, h)):
        if touch:
            k *= np.clip(d / (share * n), 0, 1) ** 0.8
    for i in range(3):
        out[..., i] *= k
    out[..., 3] = np.where(k < 0.04, 0, out[..., 3])
    return np.clip(out, 0, 255).astype(np.uint8)


def brighter_pink(small):
    """Lift the pink of a small tongue so it reads on a small screen."""
    out = small.astype(float)
    r, g, b = out[..., 0], out[..., 1], out[..., 2]
    pink = (r > g + 35) & (r > b + 15) & (small[..., 3] >= 128)
    for i, gain in enumerate((1.45, 1.25, 1.3)):
        out[..., i] = np.where(pink, out[..., i] * gain + 12, out[..., i])
    return np.clip(out, 0, 255).astype(np.uint8)


def build(cfg):
    pet, Pet = cfg["name"], cname(cfg["name"])
    out_dir = os.path.join(ROOT, "firmware", "src", "patterns", pet)
    preview = os.environ.get("PET_PREVIEW")
    sprites, rigs, faces = [], {}, {}
    for name, (src, box, scale, *more) in cfg["pictures"].items():
        opts = more[0] if more else cfg
        rgba = cut_out(src.crop(box), opts["dark_below"])
        small = shrink(rgba, scale)
        if opts["rim"]:
            small = lift_and_rim(small, opts["rim"])
        if name in cfg.get("fade", ()):
            small = fade_edges(small)
        if name in cfg.get("pink", ()):
            small = brighter_pink(small)
        palette, data, rows = pack(small)
        sprites.append((name, small.shape[1], small.shape[0], palette, data, rows))
        if name in cfg["faces"]:
            faces[name] = (scale, cfg["faces"][name])
        if name in cfg["rigs"]:
            rigs[name] = (scale,) + make_rig(cfg["rigs"][name], rgba.shape[0], rgba.shape[1], scale)
        if preview:
            Image.fromarray(small, "RGBa").convert("RGBA").save(os.path.join(preview, name + ".png"))
    made = f"// Made by kids-puck/tools/pet_sprites.py from {cfg['who']}'s pictures: don't edit.\n"
    os.makedirs(out_dir, exist_ok=True)
    with open(os.path.join(out_dir, f"{Pet}Sprites.h"), "w") as f:
        f.write("#pragma once\n" + made + "\n")
        f.write('#include "patterns/SheetSprite.h"\n#include "patterns/paws/PawsSprites.h"\n\n')
        f.write(f"namespace {pet} {{\n\nusing Sprite = sheet::Sprite;\n\n")
        for s in sprites:
            f.write(f"extern const Sprite k{cname(s[0])};\n")
        for n in faces:
            f.write(f"extern const paws::Face k{cname(n)}Face;\n")
        for n in rigs:
            f.write(f"extern const paws::Rig k{cname(n)}Rig;\n")
        f.write(f"\n}}  // namespace {pet}\n")
    with open(os.path.join(out_dir, f"{Pet}Sprites.cpp"), "w") as f:
        f.write(made)
        f.write(f'#include "patterns/{pet}/{Pet}Sprites.h"\n\nnamespace {pet} {{\nnamespace {{\n')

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
        f.write(f"\n}}  // namespace {pet}\n")
    total = sum(len(s[4]) + 512 + len(s[5]) * 8 for s in sprites)
    rig_bytes = sum(2 * r[1] * r[2] for r in rigs.values())
    print(f"{pet}: {len(sprites)} sprites, {total // 1024} KB; rigs {rig_bytes // 1024} KB")
    for name, w, h, palette, data, rows in sprites:
        print(f"  {name}: {w} x {h}, {len(data) // 1024} KB")
    if preview:
        hue = np.array([[0, 0, 0], [255, 80, 80], [255, 160, 60], [80, 255, 80], [80, 200, 255], [0, 0, 0], [0, 0, 0]])
        for name, (scale, mw, mh, head, part, neck, pivots) in rigs.items():
            img = (head[..., None] / 255.0) * np.array([70, 70, 70]) + hue[part >> 5] * ((part & 31)[..., None] / 31.0)
            Image.fromarray(np.clip(img, 0, 255).astype(np.uint8)).resize((mw * 4, mh * 4), Image.NEAREST).save(
                os.path.join(preview, f"rig-{name}.png"))


def bed_config():
    """Update 37: the four pets' bedtime routine sheets (bath, toothbrush,
    towel, story, yawn, asleep), one set of sprites for all of them in
    patterns/bed/. Each sheet is scaled so its yawn (a sit) is 280 tall, as
    tall as each pet's own sitting picture, so the watch draws them at the
    pet's own size. Timber and Woodies are dark: lifted and rimmed."""
    pets = [("lady", ("bjorn", "poses/sheet-6-bedtime-routine-stylized.png"), dict(dark_below=26, rim=None)),
            ("paws", ("artemis", "poses/sheet-6-bedtime-routine.png"), dict(dark_below=26, rim=None)),
            ("timber", ("timber", "poses/sheet-6-bedtime-routine.png"), dict(dark_below=8, rim=(70, 62, 58))),
            ("woodies", ("woodies", "poses/sheet-6-bedtime-routine.png"), dict(dark_below=8, rim=(62, 62, 70)))]
    PICTURES = {}
    for pet, path, opts in pets:
        img = sheet(*path)
        yawn = cell_box(img, 4)
        k = 280.0 / (yawn[3] - yawn[1])
        for i, n in enumerate(["Bath", "Brush", "Towel", "Story", "Yawn", "Sleep"]):
            PICTURES[pet + n] = (img, cell_box(img, i), k, opts)
    return dict(name="bed", who="the pets' bedtime", pictures=PICTURES, faces={}, rigs={}, dark_below=26, rim=None)


PETS = {"bed": bed_config, "lady": lady_config, "timber": timber_config, "woodies": woodies_config}

if __name__ == "__main__":
    if len(sys.argv) != 2 or sys.argv[1] not in PETS:
        sys.exit("usage: tools/pet_sprites.py " + "|".join(PETS))
    build(PETS[sys.argv[1]]())
