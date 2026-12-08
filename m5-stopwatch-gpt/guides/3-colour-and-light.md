# 3. Colour and light

The watch has an AMOLED screen: black pixels are switched off, so black is
truly black and anything lit glows against it. Use that.

## Rules

1. **Black is the canvas, and it should be pure black.** Lit shapes on
   black look like light; lit shapes on grey look like a picture. Justin's
   first rave test (December 2026) showed more: on pure black (0, 0, 0) the
   watch's round edge disappears and the shapes seem to float on the
   clothing. Even a 5% tint gives the circle away. So start from pure
   black; let the background glow only briefly on a beat, then go back.
   Fill the whole round screen only when the circle is part of the picture
   (a peppermint, a belly, a gauge, a plate) or for a flash or crew cue.
   Black pixels also use no battery.
2. **A palette of 2 to 4 hues.** Pick them on purpose: neighbours on the
   colour wheel (pink, magenta, violet) for calm, or one colour and its
   opposite (violet and gold, teal and coral) for punch. Rainbows are for
   moments, not the resting state.
3. **Keep colours saturated, or keep them light.** Full colour or pale
   tints both glow. Dim, half-saturated colours go muddy: dim yellow looks
   brown, dim green looks olive. If yellow or green must be dark, swap it
   for amber or teal.
4. **Value carries the shape.** On a small screen, brightness differences
   matter more than hue differences. Make the main shape clearly brighter
   than what is behind it, and the background clearly darker than both.
5. **Glow is layered light.** Draw a soft shape as two or three layers:
   large and dim, medium, small and bright. A white or near-white core
   makes it feel hot. Every glowing thing in our patterns that looks good
   does this (moons, chakras, the orchid's heart).
6. **White is the accent.** Pure white is the brightest thing on the screen:
   use it for cores, sparks and the brightest beat flashes, not large areas.
7. **Warm in, cool out.** Hot colours near the centre and cool ones at the
   edge (or the reverse) give depth. AVS's ember trick: white, cooling to
   yellow, orange, red, then black.
8. **Drift slowly.** Let hues wander over a minute or more and step on
   phrases (guide 2). Fast hue cycling looks cheap.
9. **Leave headroom.** If the resting state is full brightness, the beat has
   nowhere to go. Rest at about 60 to 80%, peak at 100%.
10. **Check the dimmest setting too.** The owner can turn the watch down.
    Anything under about 15% brightness may vanish; keep the main shape
    above that at the resting level.

## Palettes that work on this screen

| Mood | Hues (`fx::hsv565` hue, 0 to 1) |
|---|---|
| Neon club | magenta 0.88, cyan 0.50, violet 0.78 |
| Fire | red 0.0, orange 0.06, amber 0.10, white core |
| Ocean aura | teal 0.47, blue 0.60, violet 0.75 |
| Sacred feminine | crimson 0.97, rose 0.93, plum 0.85, gold 0.12 |
| Moonlight | ice blue 0.58 pale, silver (low saturation), violet 0.72 |
| Forest (careful) | teal-green 0.40 kept bright, gold 0.12; never dim olive |
