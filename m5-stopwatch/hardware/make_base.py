"""The Party Puck's magnet base, and the backer that goes inside clothing.

Run:  pip install manifold3d trimesh  then  python3 make_base.py
Writes party-puck-base.stl and party-puck-backer.stl next to this file.

Measurements are from M5Stack's size drawing of the StopWatch (C152):
51.95 mm across, 15.5 mm thick, two 2.2 mm screw holes 40 mm apart on
the back, a raised speaker grille near the top of the back. Nothing here
has been printed yet: print one, try the fit, and change the numbers
below (FIT_CLEARANCE first) if it is too tight or loose.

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
SPEAKER_POCKET = 1.6   # how deep the floor is hollowed under the grille

# --- What you might change --------------------------------------------
FIT_CLEARANCE = 0.35   # gap all round between the watch and the lip
LIP_HEIGHT = 3.0       # how far the lip comes up the watch's side (the
                       # buttons and USB-C sit higher, so they stay free)
WALL = 1.8             # lip thickness
PLATE = 4.0            # floor thickness under the watch
MAGNET_D = 10.0        # disc magnets, 10 mm across...
MAGNET_T = 3.0         # ...and 3 mm thick (N52 or N42)
MAGNET_GAP = 0.25      # extra room in each pocket for glue
# Four magnets, clear of the screws and the speaker opening.
MAGNETS = [(-10.5, 4.0), (10.5, 4.0), (-10.5, -11.0), (10.5, -11.0)]
SCREW_HOLE = 2.4       # M2 screws through the floor into the watch
SCREW_HEAD = 4.2       # counterbore for the screw heads, from underneath
BACKER_D = 46.0        # the disc that goes inside the clothing
BACKER_T = 4.0

SEG = 160


def cyl(d, h, z=0.0, x=0.0, y=0.0):
    return m3d.Manifold.cylinder(h, d / 2, d / 2, SEG).translate((x, y, z))


def speaker_pocket(depth, z):
    """Room under the watch's raised speaker grille (a rounded triangle
    near the top of its back)."""
    w = SPEAKER_W
    pts = [(0, SPEAKER_FROM - 2), (w / 2 + 1.5, 23.8), (-w / 2 - 1.5, 23.8)]
    poly = m3d.CrossSection([pts]).offset(1.2, m3d.JoinType.Round)
    return m3d.Manifold.extrude(poly, depth).translate((0, 0, z))


def sound_slots():
    """Slots through the floor under the speaker, so it isn't muffled."""
    slots = None
    for y, half in ((15.0, 2.2), (18.0, 4.0), (21.0, 5.8)):
        s = m3d.Manifold.cube((2 * half, 1.6, PLATE + 2)).translate((-half, y - 0.8, -PLATE - 1))
        slots = s if slots is None else slots + s
    return slots


def base():
    outer_d = WATCH_D + 2 * (FIT_CLEARANCE + WALL)
    inner_d = WATCH_D + 2 * FIT_CLEARANCE
    body = cyl(outer_d, PLATE + LIP_HEIGHT, z=-PLATE)
    body -= cyl(inner_d, LIP_HEIGHT + 1, z=0)
    # A small chamfer-like softening on the bottom edge.
    body -= (cyl(outer_d + 4, 0.8, z=-PLATE - 0.01) - m3d.Manifold.cylinder(
        0.8, outer_d / 2 - 0.8, outer_d / 2, SEG).translate((0, 0, -PLATE)))
    body -= speaker_pocket(SPEAKER_POCKET + 0.01, -SPEAKER_POCKET)
    body -= sound_slots()
    for sx in (-SCREW_X, SCREW_X):
        body -= cyl(SCREW_HOLE, PLATE + 2, z=-PLATE - 1, x=sx)
        body -= cyl(SCREW_HEAD, 2.0, z=-PLATE - 0.01, x=sx)
    for (mx, my) in MAGNETS:
        body -= cyl(MAGNET_D + 2 * MAGNET_GAP, MAGNET_T + 0.1, z=-PLATE - 0.01, x=mx, y=my)
    # Thumb notch at the bottom (by the USB-C) to lever the watch out.
    body -= m3d.Manifold.cube((12, 6, LIP_HEIGHT + 1)).translate((-6, -outer_d / 2 - 1, 0.6))
    # Lanyard slot through the lip at the top-right, for a safety cord.
    a = math.radians(60)
    r = outer_d / 2 - WALL / 2 - FIT_CLEARANCE / 2
    slot = m3d.Manifold.cube((6, WALL + 3, 1.8), center=True).rotate((0, 0, 60 - 90))
    body -= slot.translate((r * math.cos(a), r * math.sin(a), 1.6))
    return body


def backer():
    """Goes inside the shirt or jacket; its magnets pull the base through
    the cloth. Mirror image of the base's magnet layout."""
    body = cyl(BACKER_D, BACKER_T, z=0)
    body -= (cyl(BACKER_D + 4, 0.8, z=BACKER_T - 0.79) - m3d.Manifold.cylinder(
        0.8, BACKER_D / 2, BACKER_D / 2 - 0.8, SEG).translate((0, 0, BACKER_T - 0.8)))
    for (mx, my) in MAGNETS:
        body -= cyl(MAGNET_D + 2 * MAGNET_GAP, MAGNET_T + 0.1, z=-0.01, x=-mx, y=my)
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
