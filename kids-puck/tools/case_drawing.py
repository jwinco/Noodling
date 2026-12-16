"""Draws the measured drawing of the Party Puck's printed case (the base
and the magnet cup) for the Kids Puck guide, from the numbers in
m5-stopwatch/hardware/make_base.py (Party Puck project; the print files are
there). Also writes a QR code to the print files.

Run from kids-puck/:  pip install segno  then  python3 tools/case_drawing.py
Writes guide-source/img/case/case-drawing.svg and case-qr.svg.
"""
import math
from pathlib import Path

import segno

# The numbers from make_base.py (keep them in step if it changes).
WATCH_D, FIT, WALL = 51.95, 0.35, 1.8
MAGNET_D, MAGNET_T, GAP = 50.8, 3.175, 0.25
LIP, FLOOR, SKIN, SCREW_X = 3.0, 2.4, 1.2, 20.0
OUTER = WATCH_D + 2 * (FIT + WALL)
INNER = WATCH_D + 2 * FIT
POCKET_D = MAGNET_D + 2 * GAP
POCKET_T = MAGNET_T + 0.1
BASE_H = FLOOR + POCKET_T + LIP
CUP_H = SKIN + POCKET_T

S = 5.2                      # pixels per mm
INK, PART, CUT, MAG, NOTE = "#1d1d2b", "#ffd0ea", "#c2187a", "#9aa7b8", "#0f6f86"
out = []


def mm(v):
    return f"{v:.1f}".rstrip("0").rstrip(".") + " mm"


def text(x, y, s, size=11, anchor="middle", color=INK, weight="normal"):
    out.append(f'<text x="{x:.1f}" y="{y:.1f}" font-size="{size}" text-anchor="{anchor}" '
               f'fill="{color}" font-weight="{weight}">{s}</text>')


def line(x1, y1, x2, y2, color=INK, w=1, dash=None):
    d = f' stroke-dasharray="{dash}"' if dash else ""
    out.append(f'<line x1="{x1:.1f}" y1="{y1:.1f}" x2="{x2:.1f}" y2="{y2:.1f}" stroke="{color}" stroke-width="{w}"{d}/>')


def arrow_dim(x1, y1, x2, y2, label, off=0, side=1):
    """A dimension line with arrow heads and a label beside it."""
    line(x1, y1, x2, y2, NOTE, 1)
    for (ax, ay, bx, by) in ((x1, y1, x2, y2), (x2, y2, x1, y1)):
        a = math.atan2(by - ay, bx - ax)
        for s in (0.4, -0.4):
            line(ax, ay, ax + 7 * math.cos(a + s), ay + 7 * math.sin(a + s), NOTE, 1)
    mx, my = (x1 + x2) / 2, (y1 + y2) / 2
    if abs(y1 - y2) < 1:
        text(mx, my - 5 + off, label, 11, color=NOTE)
    else:
        text(mx + 8 * side, my + 4, label, 11, "start" if side > 0 else "end", NOTE)


def rect(x, y, w, h, fill, stroke=INK):
    out.append(f'<rect x="{x:.1f}" y="{y:.1f}" width="{w:.1f}" height="{h:.1f}" fill="{fill}" stroke="{stroke}" stroke-width="1.2"/>')


# --- Top view of the base ----------------------------------------------
cx, cy = 175, 215
R, r = OUTER / 2 * S, INNER / 2 * S
text(cx, 28, "The base, from above", 14, weight="bold")
out.append(f'<circle cx="{cx}" cy="{cy}" r="{R:.1f}" fill="{PART}" stroke="{INK}" stroke-width="1.5"/>')
out.append(f'<circle cx="{cx}" cy="{cy}" r="{r:.1f}" fill="#fff" stroke="{INK}" stroke-width="1.2"/>')
# the magnet underneath and the screw holes (hidden: dashed)
out.append(f'<circle cx="{cx}" cy="{cy}" r="{POCKET_D/2*S:.1f}" fill="none" stroke="{MAG}" stroke-width="1" stroke-dasharray="5 4"/>')
for sx in (-SCREW_X, SCREW_X):
    out.append(f'<circle cx="{cx+sx*S:.1f}" cy="{cy}" r="{1.2*S:.1f}" fill="#fff" stroke="{INK}"/>')
    out.append(f'<circle cx="{cx+sx*S:.1f}" cy="{cy}" r="{2.1*S:.1f}" fill="none" stroke="{MAG}" stroke-dasharray="3 3"/>')
# sound slot at the top, thumb notch at the bottom, cord slot top right
rect(cx - 5 * S, cy - R - 1, 10 * S, R - r + 2, "#fff")
rect(cx - 6 * S, cy + r - 1, 12 * S, R - r + 2, "#fff")
a = math.radians(60)
out.append(f'<g transform="translate({cx + (R + r) / 2 * math.cos(a):.1f},{cy - (R + r) / 2 * math.sin(a):.1f}) rotate(-30)">'
           f'<rect x="{-3*S:.1f}" y="{-(R-r)/2-1:.1f}" width="{6*S:.1f}" height="{R-r+2:.1f}" fill="#fff" stroke="{INK}"/></g>')
text(cx, cy - R - 12, "sound slot (10 mm), between A and B", 10, color=NOTE)
text(cx, cy + R + 22, "thumb notch (12 mm), by the USB-C", 10, color=NOTE)
text(cx + R * 0.62 + 8, cy - R * 0.98, "cord slot 6 x 1.8 mm", 10, "start", NOTE)
text(cx - R * 0.74 - 12, cy - R * 0.70, "A", 14, weight="bold", color="#c59a00")
text(cx + R * 0.74 + 12, cy - R * 0.70, "B", 14, weight="bold", color="#2c6bd6")
text(cx, cy - 34, "the watch sits here,", 10, color="#666")
text(cx, cy - 21, "screen up", 10, color="#666")
text(cx + SCREW_X * S, cy + 26, "M2 screw", 9, color="#666")
text(cx - SCREW_X * S, cy + 26, "M2 screw", 9, color="#666")
arrow_dim(cx - R, cy + 52, cx + R, cy + 52, f"outside {mm(OUTER)}", 0)
arrow_dim(cx - r, cy + 80, cx + r, cy + 80, f"inside {mm(INNER)}", 0)
arrow_dim(cx - SCREW_X * S, cy + 4, cx + SCREW_X * S, cy + 4, "40 mm", -2)
text(cx, cy + R + 40, "dashed: underneath (the magnet and the screw heads)", 9, color="#777")

# --- Cross-sections -------------------------------------------------------
X0, W = 420, OUTER * S
x1 = X0 + (W - POCKET_D * S) / 2


def leader(lx, ly, px, py, label):
    """A label on the left with a thin line to the layer it names."""
    line(lx + 4, ly - 4, px, py, NOTE, 0.8)
    out.append(f'<circle cx="{px:.1f}" cy="{py:.1f}" r="2" fill="{NOTE}"/>')
    text(lx, ly, label, 11, "end", NOTE)


def section(y0, h, title, parts, dims):
    text(X0 + W / 2, y0 - h * S - 26, title, 14, weight="bold")
    for p in parts:
        rect(*p)
    for d in dims:
        arrow_dim(*d)


# Base: y grows down, so the bottom of the part is at yb.
yb = 160
z = lambda v: yb - v * S
section(yb, BASE_H, "The base, cut through the middle", [
    (X0, z(FLOOR + POCKET_T), W, FLOOR * S, PART),                     # floor
    (X0, z(BASE_H), WALL * S, LIP * S, PART),                          # lip left
    (X0 + W - WALL * S, z(BASE_H), WALL * S, LIP * S, PART),           # lip right
    (X0, z(POCKET_T), (W - POCKET_D * S) / 2, POCKET_T * S, PART),     # rim left
    (x1 + POCKET_D * S, z(POCKET_T), (W - POCKET_D * S) / 2, POCKET_T * S, PART),
    (x1 + 2, z(MAGNET_T), POCKET_D * S - 4, MAGNET_T * S, MAG, MAG),   # magnet
], [
    (X0 + W + 14, yb, X0 + W + 14, z(BASE_H), f"{mm(BASE_H)} tall"),
])
leader(X0 - 24, z(BASE_H) - 18, X0 + 4, z(FLOOR + POCKET_T + LIP / 2), f"lip {mm(LIP)} high")
leader(X0 - 24, z(BASE_H) + 8, X0 + 20, z(POCKET_T + FLOOR / 2), f"floor {mm(FLOOR)}")
leader(X0 - 24, z(BASE_H) + 34, X0 + 30, z(MAGNET_T / 2), f"hollow {mm(POCKET_T)}")
text(X0 + W / 2, z(MAGNET_T / 2) + 4, "magnet, open underneath", 10, color="#fff")
text(X0 + W / 2, z(BASE_H) + 12, "watch", 10, color="#666")
arrow_dim(x1, yb + 18, x1 + POCKET_D * S, yb + 18, f"magnet hollow {mm(POCKET_D)} across", 28)
text(X0 + W / 2, yb + 62, f"side wall {mm(WALL)}, gap round the watch 0.35 mm", 10, color="#666")

# Cup
yb = 330
z = lambda v: yb - v * S
section(yb, CUP_H, "The cup, worn inside the clothes", [
    (X0, z(SKIN), W, SKIN * S, PART),
    (X0, z(CUP_H), (W - POCKET_D * S) / 2, POCKET_T * S, PART),
    (x1 + POCKET_D * S, z(CUP_H), (W - POCKET_D * S) / 2, POCKET_T * S, PART),
    (x1 + 2, z(SKIN + MAGNET_T), POCKET_D * S - 4, MAGNET_T * S, MAG, MAG),
], [
    (X0 + W + 14, yb, X0 + W + 14, z(CUP_H), f"{mm(CUP_H)} tall"),
])
leader(X0 - 24, yb + 16, X0 + 12, z(SKIN / 2), f"back {mm(SKIN)}")
text(X0 + W / 2, z(SKIN + MAGNET_T / 2) + 4, "magnet, open towards the cloth", 10, color="#fff")
text(X0 + W / 2, yb + 18, "against the body", 10, color="#666")

# Key
ky = 372
rect(420, ky, 14, 10, PART); text(440, ky + 9, "printed part", 10, "start")
rect(530, ky, 14, 10, MAG, MAG); text(550, ky + 9, "2 in magnet (N45, 1/8 in thick)", 10, "start")
text(420, ky + 30, "Sizes from make_base.py. Not printed or fitted yet:", 10, "start", "#777")
text(420, ky + 44, "expect to adjust the fit once (FIT_CLEARANCE).", 10, "start", "#777")

svg = (f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 825 425" font-family="DejaVu Sans, Arial, sans-serif">'
       + "".join(out) + "</svg>")
here = Path(__file__).resolve().parent.parent / "guide-source" / "img" / "case"
here.mkdir(parents=True, exist_ok=True)
(here / "case-drawing.svg").write_text(svg)
segno.make("https://github.com/jwinco/Noodling/tree/main/m5-stopwatch/hardware", error="m").save(
    str(here / "case-qr.svg"), scale=4, border=1)
print("wrote", here / "case-drawing.svg", "and case-qr.svg")
