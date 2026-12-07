# 5. Change over time

A pattern is seen for minutes at a time at a show. It needs to hold
attention without ever lurching.

## Rules

1. **Three clocks.** Give each pattern something that changes on each of
   these, and let each part change on its own clock (G-Force's trick: the
   shape, the flow and the colours change separately, so it rarely repeats
   and never changes everything at once):
   - **the beat** (under a second): a throb, a flash, a ripple;
   - **the phrase** (8 to 32 beats, 4 to 15 seconds): a new palette, shape,
     petal count, or direction;
   - **the drift** (a minute or more): slow hue wander, slow turn, a
     life cycle (Rose Bloom's bud, bloom and fall).
2. **Phrases are 8, 16 or 32 beats.** Dance music is built in blocks of 8
   bars of 4 beats. Changes on multiples of 8 beats land with the music's
   own changes; changes every 2 or 4 beats feel restless. Use
   `beat_.count() / 16` and similar.
3. **Blend changes when you can.** Fade or ease from one state to the next
   over a second or two (MilkDrop blends between presets along a cosine
   curve). A hard cut on the beat is a deliberate effect: keep it to big
   moments, not every few beats.
4. **Never fully static.** Even in silence something drifts slowly. A
   frozen frame looks like the watch has crashed.
5. **Never fully repeating.** Use slightly different speeds for different
   parts (0.30 and 0.17, not 0.3 and 0.3) so the combination drifts and
   rarely returns to the same picture.
6. **Life cycles are powerful.** A pattern that grows, peaks and renews
   (bud to bloom to petals falling) holds attention far longer than a loop.
7. **Random, but seeded and gentle.** A little randomness (where a firework
   lands, which star twinkles) keeps it alive. Use the pattern's own small
   random generator, never per-frame memory allocation, and never random
   jumps in the main shape.

## Easing

To ease toward a target, close a fixed share of the gap each second:

```cpp
// Reaches about 63% of the way in `seconds`, 95% in three times that.
value += (target - value) * (1.0f - std::exp(-frame.dt / seconds));
```

`SpiralVortexPattern` uses this to turn round over about 1.5 seconds
instead of flipping.
