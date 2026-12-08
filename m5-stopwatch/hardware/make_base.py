"""The Party Puck's magnet base, and the cup for the magnet that goes inside
clothing.

The magnets are the ones Zaven (who came up with this setup) recommended
and Justin Belcher bought: N45 neodymium discs, 2 inches across and 1/8
inch thick (50.8 x 3.175 mm), from supermagnetstore.com. One sits under the
watch in the base; the other goes inside the shirt or jacket in its own
cup. Two of them pull together hard enough to hold through clothing.

Run:  pip install manifold3d trimesh  then  python3 make_base.py
Writes party-puck-base.stl and party-puck-backer.stl next to this file.

The watch's measurements are from M5Stack's size drawing of the StopWatch
(C152): 51.95 mm across, 15.5 mm thick, two 2.2 mm screw holes 40 mm apart
on the back, a raised speaker grille near the top of the back. Nothing here
has been printed yet: print one, try the fit, and change the numbers below
(FIT_CLEARANCE and MAGNET_GAP first) if it is too tight or loose.

Coordinates: the watch's back sits on z = 0, its screen faces +z, and +y
is the top of the watch (the edge with the A and B buttons).
"""
import math
from pathlib import Path

import manifold3d as m3d
import trimesh

# --- The watch (from M5Stack's drawing) -------------------------------
WATCH_D = 51.95        # outside diameter
SCREW_X = 20.0         # the back's two screws, 40 mm apart, either side
SPEAKER_W = 15.0       # the raised speaker grille, near the top
SPEAKER_FROM = 11.0    # how far from the middle it starts (towards the top)

# --- The magnet --------------------------------------------------------
MAGNET_D = 50.8        # 2 inches
MAGNET_T = 3.175       # 1/8 inch
MAGNET_GAP = 0.25      # extra room all round the magnet, for glue

# --- What you might change --------------------------------------------
FIT_CLEARANCE = 0.35   # gap all round between the watch and the lip
LIP_HEIGHT = 3.0       # how far the lip comes up the watch's side (the
                       # buttons and USB-C sit higher, so they stay free)
FLOOR = 2.4            # between the watch and the magnet
SPEAKER_POCKET = 1.6   # how deep the floor is hollowed under the grille
SCREW_HOLE = 2.4       # optional M2 screws through the floor into the watch
SCREW_HEAD = 4.2       # their heads sit in counterbores under the floor...
SCREW_HEAD_DEPTH = 1.4 # ...so the magnet covers them
BACKER_SKIN = 1.2      # the backer cup's back, against your body

SEG = 200
WALL = 1.8             # side wall
OUTER_D = WATCH_D + 2 * (FIT_CLEARANCE + WALL)
POCKET_D = MAGNET_D + 2 * MAGNET_GAP
POCKET_T = MAGNET_T + 0.1


def cyl(d, h, z=0.0, x=0.0, y=0.0):
    return m3d.Manifold.cylinder(h, d / 2, d / 2, SEG).translate((x, y, z))


def soften_edge(body, d, z, up):
    """Takes a 0.8 mm bevel off a round edge at height z."""
    if up:   # the top edge
        ring = cyl(d + 4, 0.8, z=z - 0.8) - m3d.Manifold.cylinder(0.8, d / 2, d / 2 - 0.8, SEG).translate((0, 0, z - 0.8))
    else:    # the bottom edge
        ring = cyl(d + 4, 0.8, z=z) - m3d.Manifold.cylinder(0.8, d / 2 - 0.8, d / 2, SEG).translate((0, 0, z))
    return body - ring


def speaker_pocket(depth, z):
    """Room under the watch's raised speaker grille (a rounded triangle
    near the top of its back)."""
    w = SPEAKER_W
    pts = [(0, SPEAKER_FROM - 2), (w / 2 + 1.5, 23.8), (-w / 2 - 1.5, 23.8)]
    poly = m3d.CrossSection([pts]).offset(1.2, m3d.JoinType.Round)
    return m3d.Manifold.extrude(poly, depth).translate((0, 0, z))


def base():
    bottom = -(FLOOR + POCKET_T)
    body = cyl(OUTER_D, -bottom + LIP_HEIGHT, z=bottom)
    body = soften_edge(body, OUTER_D, bottom, up=False)
    # The watch sits in the top...
    body -= cyl(WATCH_D + 2 * FIT_CLEARANCE, LIP_HEIGHT + 1, z=0)
    # ...the magnet in the bottom, open underneath so it faces the cloth.
    body -= cyl(POCKET_D, POCKET_T + 0.01, z=bottom - 0.01)
    # The magnet would cover the speaker, so the room under the grille
    # opens out through the side wall at the top: the sound goes out there.
    body -= speaker_pocket(SPEAKER_POCKET + 0.01, -SPEAKER_POCKET)
    body -= m3d.Manifold.cube((10, 8, SPEAKER_POCKET + 0.01)).translate((-5, 21, -SPEAKER_POCKET))
    # Optional screws: put them in before gluing the magnet.
    for sx in (-SCREW_X, SCREW_X):
        body -= cyl(SCREW_HOLE, FLOOR + 1, z=-FLOOR - 0.5, x=sx)
        body -= cyl(SCREW_HEAD, SCREW_HEAD_DEPTH + 0.01, z=-FLOOR - 0.01, x=sx)
    # Thumb notch at the bottom (by the USB-C) to lever the watch out.
    body -= m3d.Manifold.cube((12, 6, LIP_HEIGHT + 1)).translate((-6, -OUTER_D / 2 - 1, 0.6))
    # Slot through the lip at the top right, for a safety cord.
    a = math.radians(60)
    r = OUTER_D / 2 - WALL / 2 - FIT_CLEARANCE / 2
    slot = m3d.Manifold.cube((6, WALL + 3, 1.8), center=True).rotate((0, 0, 60 - 90))
    body -= slot.translate((r * math.cos(a), r * math.sin(a), 1.6))
    return body


def backer():
    """A shallow cup for the second magnet, worn inside the clothing: the
    magnet's face is open towards the cloth, and the cup covers its back
    and its edge, which are cold and sharp against skin."""
    h = BACKER_SKIN + POCKET_T
    body = cyl(OUTER_D, h, z=0)
    body = soften_edge(body, OUTER_D, 0, up=False)
    body -= cyl(POCKET_D, POCKET_T + 0.01, z=BACKER_SKIN)
    # A notch in the rim to push the magnet out if it needs to come out.
    body -= m3d.Manifold.cube((8, 4, POCKET_T + 0.01)).translate((-4, OUTER_D / 2 - 3.2, BACKER_SKIN))
    return body


def save(manifold, path):
    mesh = manifold.to_mesh()
    t = trimesh.Trimesh(vertices=mesh.vert_properties[:, :3], faces=mesh.tri_verts)
    t.export(path)
    lo, hi = t.bounds
    print(f"{path.name}: {hi[0]-lo[0]:.1f} x {hi[1]-lo[1]:.1f} x {hi[2]-lo[2]:.1f} mm, "
          f"{t.volume/1000:.1f} cm3, watertight={t.is_watertight}")


if __name__ == "__main__":
    here = Path(__file__).resolve().parent
    save(base(), here / "party-puck-base.stl")
    save(backer(), here / "party-puck-backer.stl")
