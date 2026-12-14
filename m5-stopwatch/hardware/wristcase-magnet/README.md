# Magnet holder from the wrist case (December 2026)

A magnet mount for the Party Puck made from the **"M5Stack StopWatch wrist
watch case"** on Printables
([model 1931426](https://www.printables.com/model/1931426-m5stack-stopwatch-wrist-watch-case)).
All credit for the case itself (the snap-in cage, the button and USB-C
openings) goes to its maker on Printables. Its licence has not been checked
yet; check it there before selling or reposting these. Its original file is
not copied here: download it from that page to run the scripts.

What was changed: the strap lugs are cut off, a magnet floor or ring is added
underneath, and a channel through the bottom ledge lets the speaker's sound
out the side (the magnet covers the speaker grille).

The watch goes in the holder; the cup holds the second magnet inside your
clothing, and the fabric is pinched between the two magnets.

![Holder and cup, 1.26 in magnets](renders/holder-and-cup-32mm-turn.gif)

## Which to print

| Files | Magnets | Per Puck | Notes |
|---|---|---|---|
| `puck-holder-32mm-1-magnet.stl` + `puck-cup-32mm-1-magnet.stl` | 1.26 in x 1/8 in N52 (32 x 3.2 mm) | 2 | **Start here.** About $2.50 a Puck |
| `puck-holder-32mm-2-stacked.stl` + `puck-cup-32mm-2-stacked.stl` | the same, two stacked each side | 4 | Holds better through thick clothes; 3 mm taller |
| `puck-holder-2in.stl` + `puck-cup-2in.stl` | 2 in x 1/8 in N45 or N52 (50.8 x 3.2 mm) | 2 | Strongest, about $22 a Puck |

The 1.26 in magnets: "BY JMY Super Strong Neodymium Disc Magnets, N52,
1.26 inch x 1/8 inch (20)" on Amazon, $24.99 for 20 (December 2026). The 2 in
ones: K&J Magnetics DY02 (N42), Magnet4Sale N52 2x1/8", or supermagnetstore's
N45 (the ones Justin bought for the first base).

`Puck-magnet-holder-32mm.zip` has the four 1.26 in files, a short how-to and
the assembly picture, for sending to someone.

## Printing

- **1.26 in versions:** both parts flat side down, no supports. The holder's
  pocket opens upwards, towards the watch; 0.6 mm of plastic sits between the
  magnet and your clothes.
- **2 in version:** the holder prints with its pocket face down and needs
  supports from the build plate (a 3.5 mm ledge hangs over the pocket). The
  cup prints back down, no supports.
- PLA or PETG, the settings you'd use for the original case.

## Putting it together

1. Glue the first magnet into the holder (two-part epoxy or superglue gel).
2. Let the second magnet snap onto it through a piece of cloth, and mark the
   face that points away from the first.
3. Glue it into the cup with the mark facing down into the pocket. Glued in
   the other way round, the two halves push apart.
4. Snap the watch into the holder from the top.

The small hole in the middle of each 1.26 in pocket is for pushing a magnet
out with a pen.

Pocket sizes: 32.5 mm across and 3.3 mm deep per magnet (1.26 in), 51.3 mm
across and 3.3 mm deep (2 in).

## Making the files again

Needs Python with `trimesh` and `manifold3d` (and `numpy`), plus the original
case STL from Printables:

```
python3 make_holder_32mm.py stopwatch_wristcase_elegant.stl .
python3 make_holder_2in.py stopwatch_wristcase_elegant.stl puck-holder-2in.stl
python3 make_cup_2in.py puck-cup-2in.stl
```

In the case file the watch's top edge (and its speaker grille) points
along +x; that is where the vent is cut.

## Pictures

- `renders/how-it-stacks-32mm.png`: watch, holder, clothing, cup.
- `renders/holder-32mm-from-above.png`: the 1.26 in holder's magnet floor.
- `renders/holder-2in-turn.gif`, `holder-2in-exploded.png`,
  `holder-and-cup-2in.png`: the 2 in version.
