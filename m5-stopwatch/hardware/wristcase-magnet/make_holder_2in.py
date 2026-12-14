"""Magnet holder for one 2 in x 1/8 in (50.8 x 3.175 mm) disc magnet, made
from the "M5Stack StopWatch wrist watch case" on Printables (model 1931426):
strap lugs off, a ring below it whose pocket holds the magnet against the
case's bottom ledge (open underneath, so the magnet faces the cloth), and a
vent for the speaker. Print it pocket down with supports from the build plate.
Usage: python3 make_holder_2in.py <wristcase.stl> <out.stl>"""
import sys, numpy as np, trimesh, manifold3d as m3d

SEG = 240
MAGNET_D, MAGNET_T, MAGNET_GAP = 50.8, 3.175, 0.25
POCKET_D = MAGNET_D + 2 * MAGNET_GAP       # 51.3
POCKET_T = MAGNET_T + 0.1                  # 3.275
OUTER_R = 28.33                            # the case's own outside

src = trimesh.load(sys.argv[1])
case = m3d.Manifold(m3d.Mesh(vert_properties=np.asarray(src.vertices, np.float32),
                             tri_verts=np.asarray(src.faces, np.uint32)))

def cyl(r, h, z=0.0, r2=None):
    return m3d.Manifold.cylinder(h, r, r if r2 is None else r2, SEG).translate((0, 0, z))

# 1. Strap lugs off: they stick out past the round case at the two sides
#    (+y and -y); two flat cuts take them away.
for sign in (1, -1):
    case -= m3d.Manifold.cube((80, 20, 40)).translate((-40, 28.2 if sign > 0 else -48.2, -10))
# ...and their roots, which bulge out of the circle: trim to a circle a hair
# (0.05 mm) inside the case's own outside, so no slivers are left.
TRIM_R = OUTER_R - 0.25
# Only where the lugs were (|y| > 17, below z 10): elsewhere the cut would
# graze the case's rounded top edge and leave hair-thin scraps.
lug_zone = m3d.Manifold.cube((80, 40, 13)).translate((-40, 17, -3)) + m3d.Manifold.cube((80, 40, 13)).translate((-40, -57, -3))
case -= lug_zone - cyl(TRIM_R, 30, z=-5)

# 2. A ring under it holding the magnet against the bottom ledge, open
#    underneath so the magnet faces the cloth. A small bevel on the outer edge.
LEDGE_R = 22.0                             # inner edge of the case's bottom ledge
ring = cyl(TRIM_R, POCKET_T + 0.55, z=-POCKET_T) - cyl(POCKET_D / 2, POCKET_T, z=-POCKET_T - 0.01)
ring -= cyl(LEDGE_R, 10, z=-5)            # keep the middle open, as the case is
ring -= (cyl(OUTER_R + 2, 0.8, z=-POCKET_T) - cyl(OUTER_R - 0.8, 0.8, z=-POCKET_T, r2=OUTER_R))
body = case + ring

# 3. Speaker vent: the grille is near the top of the watch's back (+x here).
#    A channel through the bottom ledge there gives the grille room and lets
#    the sound out through the side, since the magnet covers the back.
vent = m3d.Manifold.cube((14, 18, 1.9)).translate((17.0, -9, -0.01))
body -= vent

# 4. A notch at the bottom edge (by the USB-C, -x) to push the magnet out.
body -= m3d.Manifold.cube((5, 8, 1.2)).translate((-OUTER_R - 1, -4, -POCKET_T - 0.01))

print("status", body.status(), "parts", len(body.decompose()), "genus", body.genus())
mesh = body.to_mesh()
t = trimesh.Trimesh(vertices=np.asarray(mesh.vert_properties[:, :3], np.float64), faces=mesh.tri_verts, process=False)
t.export(sys.argv[2])
r = trimesh.load(sys.argv[2])
print(f"{sys.argv[2]}: watertight {r.is_watertight}, bodies {len(r.split(only_watertight=False))}, "
      f"{r.extents[0]:.1f} x {r.extents[1]:.1f} x {r.extents[2]:.2f} mm, {r.volume/1000:.1f} cm3")
