"""The cup for the second 2 in magnet, worn inside the clothing, to match
make_holder_2in.py: the same magnet pocket
(51.3 mm across, 3.3 mm deep) and the same outside size and bevel as the
holder's magnet ring, so the two line up face to face through the cloth.
Usage: python3 make_cup_2in.py <out.stl>"""
import sys, numpy as np, trimesh, manifold3d as m3d
SEG = 240
MAGNET_D, MAGNET_T, MAGNET_GAP = 50.8, 3.175, 0.25
POCKET_D = MAGNET_D + 2 * MAGNET_GAP       # 51.3, as in the holder
POCKET_T = MAGNET_T + 0.1                  # 3.275, as in the holder
OUTER_R = 28.33 - 0.25                     # the holder ring's outside (TRIM_R)
SKIN = 1.2                                 # the back, against your body
def cyl(r, h, z=0.0, r2=None):
    return m3d.Manifold.cylinder(h, r, r if r2 is None else r2, SEG).translate((0, 0, z))
h = SKIN + POCKET_T
body = cyl(OUTER_R, h)
# Soft bevel on the body side (z = 0), like the holder's bottom edge.
body -= cyl(OUTER_R + 2, 0.8) - cyl(OUTER_R - 0.8, 0.8, r2=OUTER_R)
body -= cyl(POCKET_D / 2, POCKET_T + 0.01, z=SKIN)
# Bevel the rim on the cloth side too, so it doesn't snag.
body -= cyl(OUTER_R + 2, 0.6, z=h - 0.6) - cyl(OUTER_R, 0.6, z=h - 0.6, r2=OUTER_R - 0.6)
# Notch in the rim to push the magnet out.
body -= m3d.Manifold.cube((8, 5, POCKET_T + 0.01)).translate((-4, POCKET_D / 2 - 1.5, SKIN))
m = body.to_mesh()
t = trimesh.Trimesh(vertices=np.asarray(m.vert_properties[:, :3], np.float64), faces=m.tri_verts, process=False)
t.export(sys.argv[1])
r = trimesh.load(sys.argv[1])
print("backer: watertight", r.is_watertight, "bodies", len(r.split(only_watertight=False)),
      "size", np.round(r.extents, 2), "volume %.2f cm3" % (r.volume / 1000))
