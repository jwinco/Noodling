import sys, numpy as np
d = sys.argv[1]; out_path = sys.argv[2]
v = np.load(d + '/v.npy'); f = np.load(d + '/f.npy'); tr = v[f]
def slice_(axis, val):
    s = tr[:, :, axis] - val; segs = []
    m = ~((s > 0).all(1) | (s < 0).all(1))
    for t, sd in zip(tr[m], s[m]):
        pts = []
        for i in range(3):
            a, b = t[i], t[(i + 1) % 3]; sa, sb = sd[i], sd[(i + 1) % 3]
            if (sa > 0) != (sb > 0) and sa != sb: pts.append(a + (b - a) * sa / (sa - sb))
        if len(pts) == 2: segs.append(pts)
    return np.array(segs)
INK, NOTE, PART = "#1d1d2b", "#0f6f86", "#e6dcff"
o = []
def T(x, y, s, size=11, anchor="middle", color=INK, weight="normal"):
    o.append(f'<text x="{x:.1f}" y="{y:.1f}" font-size="{size}" text-anchor="{anchor}" fill="{color}" font-weight="{weight}">{s}</text>')
def L(x1, y1, x2, y2, c=NOTE, w=1, dash=None):
    dd = f' stroke-dasharray="{dash}"' if dash else ''
    o.append(f'<line x1="{x1:.1f}" y1="{y1:.1f}" x2="{x2:.1f}" y2="{y2:.1f}" stroke="{c}" stroke-width="{w}"{dd}/>')
def dim(x1, y1, x2, y2, label, side=1, off=-5):
    L(x1, y1, x2, y2)
    import math
    for ax, ay, bx, by in ((x1, y1, x2, y2), (x2, y2, x1, y1)):
        a = math.atan2(by - ay, bx - ax)
        for s in (.4, -.4): L(ax, ay, ax + 7 * math.cos(a + s), ay + 7 * math.sin(a + s))
    if abs(y1 - y2) < 1: T((x1 + x2) / 2, y1 + off, label, 11, color=NOTE)
    else: T(x1 + 8 * side, (y1 + y2) / 2 + 4, label, 11, "start" if side > 0 else "end", NOTE)
def segs_path(segs, px, py, color=INK, w=1.2, dash=None):
    dd = f' stroke-dasharray="{dash}"' if dash else ''
    p = "".join(f"M{px(a):.2f} {py(a):.2f}L{px(b):.2f} {py(b):.2f}" for a, b in segs)
    o.append(f'<path d="{p}" fill="none" stroke="{color}" stroke-width="{w}"{dd} stroke-linecap="round"/>')

S = 3.6
from collections import defaultdict
def loops(segs, tol=1e-3):
    pts = segs.reshape(-1, 3); key = [tuple(k) for k in np.round(pts / tol).astype(np.int64)]
    ids = {}; [ids.setdefault(k, len(ids)) for k in key]
    idx = np.array([ids[k] for k in key]).reshape(-1, 2); parent = list(range(len(ids)))
    def find(a):
        while parent[a] != a: parent[a] = parent[parent[a]]; a = parent[a]
        return a
    for a, b in idx: parent[find(a)] = find(b)
    g = defaultdict(list)
    for (a, b), sg in zip(idx, segs): g[find(a)].append(sg)
    return [np.array(x) for x in g.values()]
def leader(lx, ly, tx, ty, label, anchor="end"):
    L(lx + (4 if anchor == "end" else -4), ly - 4, tx, ty, NOTE, 0.8)
    o.append(f'<circle cx="{tx:.1f}" cy="{ty:.1f}" r="2" fill="{NOTE}"/>')
    T(lx, ly, label, 10.5, anchor, NOTE)

ox, oy = 215, 125
px = lambda p: ox + p[0] * S; py = lambda p: oy - p[1] * S
T(ox, 24, "From the front", 14, weight="bold")
lo = loops(slice_(2, 3.5)); big = max(lo, key=lambda g: np.ptp(g.reshape(-1, 3)[:, 0]))
segs_path(big, px, py, w=1.6)
cr = slice_(2, 15); keep = np.array([((sg[:, 1] > -27).all() and (np.abs(sg[:, 0]) < 27.3).all() and (np.hypot(sg[:, 0], sg[:, 1]) < 27.5).all()) for sg in cr])
segs_path(cr[keep], px, py, w=1.2)
small = [g for g in loops(slice_(2, 2.5)) if np.ptp(g.reshape(-1, 3)[:, 0]) < 10]
for g in small: segs_path(g, px, py, "#8a8fa0", 0.9, "3 2")
ch = [g for g in loops(slice_(2, 0.5)) if 10 < np.ptp(g.reshape(-1, 3)[:, 0]) < 20]
for g in ch: segs_path(g, px, py, "#8a8fa0", 0.9, "4 3")
xmin, xmax = v[:, 0].min(), v[:, 0].max(); ymin, ymax = v[:, 1].min(), v[:, 1].max()
dim(px((xmin, 0)), py((0, ymin)) + 22, px((xmax, 0)), py((0, ymin)) + 22, f"{xmax - xmin:.1f} mm wide", off=17)
dim(px((xmin, 0)) - 18, py((0, ymax)), px((xmin, 0)) - 18, py((0, ymin)), f"{ymax - ymin:.0f} mm", side=-1)
T(ox, py((0, 3.5)), "the watch: 53 mm", 9.5, color=NOTE)
T(ox, py((0, 0)) + 6, "across, 15 mm deep", 9.5, color=NOTE)
leader(px((xmax, 0)) + 26, py((0, -66)), px((0, -76)), py((0, -76)), "the cord comes", "start")
T(px((xmax, 0)) + 26, py((0, -66)) + 13, "out here", 10.5, "start", NOTE)
leader(px((xmax, 0)) + 26, py((0, 22)), px((12.5, 15.6)), py((0, 15.6)), "4 pockets 6.2 mm across,", "start")
T(px((xmax, 0)) + 26, py((0, 22)) + 13, "3 mm deep, 25 mm apart", 10.5, "start", NOTE)
T(px((xmax, 0)) + 26, py((0, 22)) + 26, "(small disc magnets?)", 10, "start", "#777")
leader(px((xmax, 0)) + 26, py((0, -6)), px((21.1, 0)), py((0, 0)), "2 holes for the watch's", "start")
T(px((xmax, 0)) + 26, py((0, -6)) + 13, "M2 screws, 40 mm apart", 10.5, "start", NOTE)
leader(px((xmax, 0)) + 26, py((0, -45)), px((8, -45)), py((0, -45)), "channel inside the", "start")
T(px((xmax, 0)) + 26, py((0, -45)) + 13, "handle, open at the", 10.5, "start", NOTE)
T(px((xmax, 0)) + 26, py((0, -45)) + 26, "back, 16 mm wide", 10.5, "start", NOTE)
T(ox, py((0, ymin)) + 58, "Top: the A and B buttons. Dashed: hidden in the back.", 9.5, color="#777")

sx0, sy0 = 470, 345
qx = lambda p: sx0 + (ymax - p[1]) * S; qy = lambda p: sy0 - p[2] * S
W2 = (ymax - ymin) * S
T(sx0 + W2 / 2, 235, "Cut down the middle, from the side", 14, weight="bold")
segs_path(slice_(0, 0.0), qx, qy, w=1.5)
zmax = v[:, 2].max()
dim(sx0 + W2 + 14, qy((0, 0, 0)), sx0 + W2 + 14, qy((0, 0, zmax)), f"{zmax:.0f} mm")
T(qx((0, 0, 0)), qy((0, 0, 9)), "watch", 10, color="#666")
T(qx((0, -55, 0)), qy((0, 0, 19)) - 8, "handle", 10, color="#666")
T(qx((0, 0, 0)), sy0 + 18, "back under the watch, 4 mm", 10, color=NOTE)
T(qx((0, -55, 0)), sy0 + 18, "channel", 10, color=NOTE)
T(sx0, sy0 + 40, "watch end on the left, handle end on the right", 9.5, "start", "#777")
T(sx0, 430, "Measured from yetzt's file", 10, "start", "#777")
T(sx0, 444, "(CounterClock M5 Case v2), about 50 cm³ of plastic.", 10, "start", "#777")
svg = f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 905 455" font-family="DejaVu Sans, Arial, sans-serif">' + "".join(o) + '</svg>'
open(out_path, 'w').write(svg)
