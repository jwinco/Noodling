# 4. Shape and space

The watch is a round screen about 4.5 cm across, pinned to a totem and seen
by people a metre or more away, often moving, in the dark. Design for that.

## Rules

1. **Design for the circle.** Radial forms (mandalas, tunnels, flowers,
   rings, spirals) fit naturally. Anything in the corners of the square
   canvas is cut off by the round screen; keep important things within
   the circle, with a little margin from the rim.
2. **The centre is the stage.** The eye goes to the middle of a round
   screen. Put the focal point there (a core, a bindu, a heart, a sun), or
   make the motion lead to it.
3. **Bold over fine.** From a metre away, a 1-pixel line vanishes. Lines of
   2 to 4 pixels and shapes at least 10 to 15 pixels across read clearly.
   Fine detail can be texture, not the main idea.
4. **One idea per pattern.** A single strong subject (a flower, a tunnel, a
   yantra) beats a collage. If it can't be described in one line, it is too
   busy for a pin.
5. **Fewer, larger elements.** About 5 to 30 main shapes is the sweet spot.
   Hundreds of tiny things turn to noise on a small screen, and cost
   frames.
6. **Leave black space.** Empty space is what makes the lit parts glow and
   gives the beat somewhere to expand into. Fill no more than about half the
   circle with bright colour at rest.
7. **Symmetry is calm; breaking it is interest.** 4, 6, 8 or 12-fold
   symmetry looks deliberate and mystical. A slow drift or a single moving
   accent keeps it from looking static.
8. **Layers make depth.** Back to front: a dim background, a mid layer
   moving one way, a bright foreground moving the other or more slowly.
   Turning layers in opposite directions (Sri Yantra's lotus rings) is a
   cheap, beautiful depth trick.
9. **Organic edges for Molly's patterns.** Petals, almonds and curves
   (`shapes.h`: `fillPetal`, `fillLotus`, `fillAlmond`) over hard polygons.
   Hard geometry suits the show patterns.

## Keeping it smooth on the watch

The app caps at about 60 frames a second, and the watch draws far more
slowly than a computer. A smooth simple pattern beats a detailed one that
stutters.

- Big filled areas cost the most. Every full-screen fill, large filled
  circle or row-by-row shape adds up; Acid Rings, Healing Aura and Inner
  Portal are the heaviest and the first to check on the real watch.
- Work out things that are the same for every shape once per frame, not
  inside the loop (Geiss's rule for MilkDrop presets too).
- No memory allocation per frame (`firmware/CLAUDE.md`).
- If a pattern stutters on the watch, draw fewer layers or smaller fills
  before removing the idea.
