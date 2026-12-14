"""Magnet holder and backer cup for 1.26 in x 1/8 in (32 x 3.175 mm) disc
magnets, made from the 'elegant' wrist case (Printables model 1931426):
strap lugs off, a plate under it with a pocket for the magnet(s), and a
speaker vent. STACK = 1 or 2 magnets per side.
Usage: python3 make_holder_32mm.py <wristcase.stl> <out-folder>"""
import sys, numpy as np, trimesh, manifold3d as m3d
from pathlib import Path

SEG = 240
MAG_D, MAG_T, GAP = 32.0, 3.175, 0.25
POCKET_D = MAG_D + 2 * GAP                 # 32.5
OUTER_R = 28.33                            # the case's own outside
TRIM_R = OUTER_R - 0.25
SKIN = 0.6                                 # plastic between magnet and cloth (holder)
CUP_SKIN = 1.2                             # cup's back, against the body
CUP_WALL = 2.0
PUSH_HOLE = 3.0                            # poke the magnet out with a pen

def cyl(r, h, z=0.0, r2=None):
    return m3d.Manifold.cylinder(h, r, r if r2 is None else r2, SEG).translate((0, 0, z))

def bevel_bottom(body, r, z, d=0.8):
    return body - (cyl(r + 2, d, z=z) - cyl(r - d, d, z=z, r2=r))

def bevel_top(body, r, z, d=0.6):
    return body - (cyl(r + 2, d, z=z - d) - cyl(r, d, z=z - d, r2=r - d))

def trimmed_case(path):
    src = trimesh.load(path)
    case = m3d.Manifold(m3d.Mesh(vert_properties=np.asarray(src.vertices, np.float32),
                                 tri_verts=np.asarray(src.faces, np.uint32)))
    for y in (28.2, -48.2):                # strap lugs off
        case -= m3d.Manifold.cube((80, 20, 40)).translate((-40, y, -10))
    lug_zone = (m3d.Manifold.cube((80, 40, 13)).translate((-40, 17, -3)) +
                m3d.Manifold.cube((80, 40, 13)).translate((-40, -57, -3)))
    return case - (lug_zone - cyl(TRIM_R, 30, z=-5))   # lug roots, only there

def holder(case, stack):
    pocket_t = stack * MAG_T + 0.1
    plate_t = SKIN + pocket_t
    plate = cyl(TRIM_R, plate_t, z=-plate_t)
    plate = bevel_bottom(plate, TRIM_R, -plate_t)
    # Pocket opens upwards (towards the watch), so it prints without supports;
    # 0.6 mm of plastic between magnet and cloth.
    plate -= cyl(POCKET_D / 2, pocket_t + 0.01, z=-pocket_t)
    plate -= cyl(PUSH_HOLE / 2, plate_t + 1, z=-plate_t - 0.5)
    body = case + plate
    # Speaker vent through the bottom ledge at +x (the watch's top edge):
    # sound goes from the grille into the 2 mm gap and out the side.
    body -= m3d.Manifold.cube((14, 18, 1.9)).translate((17.0, -9, 0.0))
    return body

def cup(stack):
    pocket_t = stack * MAG_T + 0.1
    r = POCKET_D / 2 + CUP_WALL
    h = CUP_SKIN + pocket_t
    body = cyl(r, h)
    body = bevel_bottom(body, r, 0)
    body = bevel_top(body, r, h)
    body -= cyl(POCKET_D / 2, pocket_t + 0.01, z=CUP_SKIN)
    body -= cyl(PUSH_HOLE / 2, h + 1, z=-0.5)
    return body

def save(man, path):
    m = man.to_mesh()
    t = trimesh.Trimesh(vertices=np.asarray(m.vert_properties[:, :3], np.float64), faces=m.tri_verts, process=False)
    t.export(path)
    r = trimesh.load(path)
    print(f"{path.name}: watertight {r.is_watertight}, bodies {len(r.split(only_watertight=False))}, "
          f"{r.extents[0]:.1f} x {r.extents[1]:.1f} x {r.extents[2]:.2f} mm, {r.volume/1000:.1f} cm3")

if __name__ == "__main__":
    out = Path(sys.argv[2]); out.mkdir(exist_ok=True)
    case = trimmed_case(sys.argv[1])
    for stack, name in ((1, "1-magnet"), (2, "2-stacked")):
        save(holder(case, stack), out / f"puck-holder-32mm-{name}.stl")
        save(cup(stack), out / f"puck-cup-32mm-{name}.stl")
