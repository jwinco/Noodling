# 2. Moving to the music

How to connect the sound to the picture so it feels musical, not twitchy.

## The one rule

**Things move at their own steady pace. The music changes how they look.**

Every pattern has a *base motion*: a spin, a drift, a flow inward or outward,
a slow breath. It runs on time, at a constant speed, whether or not there is
music. The sound then changes **brightness, size, colour, glow and shape**
on top of it. It does not change **speed**.

The owner found spin that surges with the beat jarring, and about 4 in 5 of
the best-loved MilkDrop presets agree: they never tie rotation to the sound
(see guide 1).

## What to connect to what

| Sound (`fx::BeatTracker`) | Feels like | Use it for | Don't use it for |
|---|---|---|---|
| `beat()` (one frame) | a hit | starting something: a burst, a ripple, a light chase step, a colour step | anything that has to look continuous |
| `pulse()` (1 on a beat, fades in about half a second) | a throb | brightness, size swell, glow, flash, line thickness, how far a petal opens | speed of spin or flow |
| `count()` | the bar, the phrase | changes every 8, 16 or 32 beats: new shape, palette, direction | changes every beat or two (too busy) |
| `phase()` (0 to 1 through each beat) | the groove | things that sway or bob in time, gently | hard jumps |
| `bass()` | weight | size and glow of big shapes | fast flicker |
| `mid()` | body | spread, width, secondary detail | |
| `high()` | sparkle | small twinkles, dew, stars, fine highlights | big shapes (hi-hats are constant and busy) |
| `energy()` | how intense the song is now | overall brightness, how much detail, a slight lift in pace (at most +30%) | |

## Rules

1. **Steady rotation.** Write `spin_ += dt * constant`, never
   `dt * (base + k * pulse)`. To change direction, ease round over a second
   or more (`SpiralVortexPattern` does this).
2. **Flows can lift, not lurch.** Inward and outward motion (tunnels,
   ripples) may speed up on a beat by **at most 1.5 times** its calm speed,
   or 30% with `energy()`. A 5 to 10 times surge reads as a jolt.
3. **Hits are fast in, slower out.** `pulse()` already rises at once and
   fades over about half a second. If you build your own envelope, rise in
   under 50 ms and fall over 150 to 500 ms. Let slow, big things fall
   slowly; small sparkles can fall fast.
4. **Swell a little.** Size changes of 5 to 15% read clearly on a small
   screen. More than 30% looks like the pattern is jumping.
5. **Brightness is the strongest beat signal.** Lift from about 60% to 100%
   on the beat rather than from black to full, so the pattern never goes
   dark between beats.
6. **One star per beat.** On each beat, let one or two things respond
   strongly; the rest stays calm. If everything flashes, nothing stands out.
7. **Colour drifts on time, steps on phrases.** A slow hue drift (a full
   turn of the colour wheel in a minute or more) plus a step every 8 or 16
   beats, eased in. Per-beat nudges add up fast: at 120 BPM, 0.03 a beat is
   a whole rainbow every 17 seconds. Keep them to about 0.01, or make the
   beat's colour change temporary (`hue + 0.05f * pulse`) so it springs
   back.
8. **No more than 3 flashes a second.** Full-screen flashes and
   light/dark inversions stay under 3 a second (the WCAG photosensitivity
   limit). At 120 to 140 BPM that means a flash every beat at most, never
   on off-beats or hi-hats too.
9. **Alive in quiet.** With no beat, `pulse()` is 0 and `phase()` sits
   still. The base motion and `energy()` must keep it beautiful alone.
   Fireworks fires a burst after a few quiet seconds; Kundalini keeps
   rising. Check every pattern in silence.
10. **Don't trust one frame.** Never jump on a raw level crossing a value;
    use `beat()` (it already has a minimum gap and a noise floor) or a
    smoothed level.

## Example

```cpp
beat_.update(frame.dt, frame.audio);
const float pulse = beat_.pulse();

// Base motion: steady, on time alone.
spin_ += frame.dt * 0.3f;
// A flow may lift a little with the music, never lurch.
flow_ += frame.dt * 0.8f * (1.0f + 0.3f * beat_.energy() + 0.5f * pulse);

// The beat changes how it looks.
const float size = radius * (0.80f + 0.10f * pulse + 0.05f * beat_.bass());
const float light = 0.6f + 0.4f * pulse;
if (beat_.beat()) hue_ += 0.01f;                          // a small nudge
const float palette = (beat_.count() / 16) % kPalettes;   // a step per phrase
```
