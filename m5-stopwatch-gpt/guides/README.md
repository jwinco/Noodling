# Design guides

What makes a music visualizer good to watch, learned from MilkDrop, Winamp
AVS, G-Force, the iTunes visualizer, WLED, VJ software and 9,795 of the
best-loved MilkDrop presets, turned into rules for the watch.

Every new pattern should follow these, and existing ones can be checked
against them.

| Guide | About |
|---|---|
| [1. What the best visualizers do](1-what-the-best-visualizers-do.md) | The research: the classics, what their code shows, shared principles, sources |
| [2. Moving to the music](2-moving-to-the-music.md) | What the beat, bass, highs and tempo should drive, and what they shouldn't |
| [3. Colour and light](3-colour-and-light.md) | Palettes, glow, black, brightness on the AMOLED screen |
| [4. Shape and space](4-shape-and-space.md) | Designing for a small round pin seen from a distance, and keeping it smooth |
| [5. Change over time](5-change-over-time.md) | Beat, phrase and drift; blending changes; staying alive in quiet |
| [6. Review of our patterns](6-review-of-our-patterns.md) | Patterns 9 to 25 checked against the guides, with suggested fixes |

## The checklist

Before a pattern is done, it should pass all of these:

1. **Steady motion.** Spin and drift run at a constant speed. Flows may lift
   at most 1.5 times on a beat. The beat never makes things lurch.
2. **The beat shows in looks.** Brightness, size (5 to 15%), glow, colour,
   flashes: one or two things respond strongly, the rest stays calm.
3. **Colour is calm.** A palette of 2 to 4 hues, a slow drift, small nudges
   per beat, bigger steps every 8 or 16 beats. No dim yellows or greens.
4. **No more than 3 flashes a second.** Full-screen flashes or inversions
   at most once a beat.
5. **Black space and a focal point.** Bright things on pure black, so the
   round edge vanishes and they float; the centre as the stage, bold lines
   (2 px or more), one clear idea. Fill the circle only when it is the
   picture.
6. **Three clocks.** Something on the beat, something every 8 to 32 beats,
   something drifting over a minute.
7. **Blended changes.** Phrase changes ease over about a second unless a
   hard cut is the point.
8. **Beautiful in silence.** Watch it with no music: still moving, still
   lovely.
9. **Smooth on the watch.** Few large fills; nothing that would stutter.
10. **Seen as a GIF.** Recorded with `tools/record-gif.sh` and looked at in
    motion before it is called finished.
