# 1. What the best visualizers do

A study of the music visualizers people loved, and why. The other guides
turn this into rules for the watch.

## The ones that lasted

**MilkDrop** (Ryan Geiss, for Winamp, 2001). The best-loved visualizer
ever made; its presets still run today in projectM, Butterchurn (in web
browsers) and NestDrop (for planetarium domes). Each frame it takes the last
frame, warps it a little (zoom, turn, drift), fades it slightly, and draws
the sound's waveform over it. Geiss called it "iterative image-based
rendering ... a visual journey through sound". The feedback loop is the
secret: everything leaves soft trails, so motion looks liquid, not jumpy.

**Winamp AVS** (Advanced Visualization Studio). The same idea built from
stacked effects. Its authors' standard recipe was "render a trace, fade it,
blur it, transform it". A favourite trick: draw in white and fade blue
fastest, then green, so each trace cools from white through yellow and
orange to red before it goes black, like an ember.

**G-Force and WhiteCap** (Andy O'Meara, SoundSpectrum, since 1998, licensed
by iTunes and Windows Media Player at times). Built from four separate
parts: a WaveShape (what is drawn from the sound), a FlowField (how the
picture flows each frame), a ColorMap (the palette) and Scripts, each
changing on its own schedule. Because the parts change separately, it rarely
repeats itself, yet never changes everything at once.

**Magnetosphere** (Robert Hodgin, the iTunes visualizer from 2008). Glowing
particles pushed and pulled by attracting and repelling forces, in 3D, on
black. It looked expensive because of restraint: one idea, soft glow, deep
black, slow camera, and the music pushing the particles rather than
jerking the camera.

**WLED and Pixelblaze** (the LED world: costumes, totems, festival art).
Closest to the watch: a microphone in a noisy room. Their lessons are about
listening well: ignore background noise (WLED calls it squelch), follow the
volume automatically (AGC, with "Normal", "Vivid" and "Lazy" speeds), and
stay calm in silence instead of flickering.

**VJ software** (Resolume, Synesthesia, TouchDesigner). Built for clubs. Its
habits: smooth every sound value before using it, trigger big moments only
on real bass hits (a threshold, not every wobble), and always keep a calm
scene that still looks good if the sound drops out.

## What 9,795 favourite presets actually do

The "Cream of the Crop" pack is 9,795 MilkDrop presets chosen from the
community's best by ISOSCELES, now projectM's default set. Their code says
what the authors actually did, not just what they said:

| Finding | Share |
|---|---|
| Presets that fade the last frame slowly (decay 0.95 or more: trails) | 70% |
| Median decay | 0.98, Geiss's own recommended value |
| Presets that **don't** tie rotation to the sound at all | about 4 in 5 |
| Presets that animate rotation, and do it with time alone (slow sine waves) | 38% of those that animate it |
| Presets whose colours are driven by time rather than sound | about 2 in 3 of those that animate colour |
| Presets that use the *smoothed* sound values (`bass_att`) somewhere | 55% |
| Presets with explicit "is this a beat" logic | 25% |

So the favourites mostly **turn and drift on their own clock**, keep
**colour on a slow drift**, and let the sound push **size, zoom, brightness
and shape**. This matches what the owner noticed on the watch: spin that
speeds up with the sound is jarring.

## Principles they share

1. **Motion is continuous; the music modulates it.** The picture never
   stops and never lurches. Sound adds to a motion that is already there.
2. **Smooth the sound, then use it.** MilkDrop gives every level twice:
   raw (`bass`, "1 is normal; below ~0.7 is quiet; above ~1.3 is loud") and
   damped (`bass_att`, "damped in time and doesn't change so rapidly").
   Steady things (glow, size, sway) use the damped one; hits use the raw.
3. **Relative, not absolute, loudness.** MilkDrop's 1.0 means "as loud as
   lately", so a preset looks the same at any volume. WLED's AGC and our
   `BeatTracker` do the same.
4. **Fast attack, slower decay.** A hit appears at once and fades over a
   fraction of a second. LED libraries default to about 50 ms rising and
   200 ms falling; our beat pulse rises instantly and fades with a 0.18 s
   time constant.
5. **Trails and glow.** Soft persistence (decay, blur, bloom) is what makes
   these feel luminous rather than computer-drawn.
6. **One idea, done well.** The classics are a single strong idea per preset
   (a tunnel, a flower, a swarm) on black, not a collage.
7. **Change in layers, on different clocks.** Shape, flow and colour change
   separately and slowly; big changes land on the music's phrases.
8. **Blend, don't cut, unless it's the drop.** MilkDrop blends between
   presets along a cosine curve; hard cuts on the beat are a deliberate,
   occasional effect.
9. **Smooth frame rate beats detail.** Geiss: "There's nothing to spoil the
   mood like a preset popping up that chokes at 10 fps."
10. **Good in silence.** Every one of them still looks beautiful between
    songs. A visualizer that dies in a breakdown feels broken.

## Sources

Read in full:
- Ryan Geiss, *MilkDrop preset authoring guide* and *MilkDrop manual*
  ([geisswerks.com](https://www.geisswerks.com/milkdrop/milkdrop_preset_authoring.html);
  read from the copy in the Winamp source on GitHub).
- [projectM-visualizer/presets-cream-of-the-crop](https://github.com/projectM-visualizer/presets-cream-of-the-crop):
  all 9,795 presets measured with a script; the numbers above are from it.
- WLED, [Audio Reactive documentation](https://github.com/wled/WLED-Docs/blob/main/docs/advanced/audio-reactive.md).

From summaries of these (the sites themselves were out of reach):
- Steven Wittens on AVS, [acko.net/blog/avs](https://acko.net/blog/avs/), and the
  [AVS forum archive](https://visbot.github.io/AVS-Forums/).
- SoundSpectrum, [G-Force documentation](https://www.soundspectrum.com/g-force/Documentation).
- Robert Hodgin, [Magnetosphere](https://roberthodgin.com/project/magnetosphere).
- FastLED audio-reactive defaults ([fastled.io docs](https://fastled.io/docs/)).
- VJ smoothing and threshold advice ([HeavyM](https://www.heavym.net/how-to-sync-visuals-with-music-audio-reactive-projection-mapping-made-simple/)).
