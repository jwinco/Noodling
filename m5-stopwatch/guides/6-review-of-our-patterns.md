# 6. Review of our patterns

Patterns 9 to 25 checked against guides 2 to 5 in December 2026, after
rotation was made steady. Justin's patterns 0 to 8 aren't beat patterns and
aren't reviewed here.

Numbers come from the code: a "surge" of 5 times means that, with music at
an average level, the speed on a beat reaches about 5 times the speed
between beats.

## Fix first: speed surges (the same jolt as the old spin)

| # | Pattern | Now | Suggested |
|---|---|---|---|
| 11 | Acid Rings | Ripples rush outward at about 7 times their speed between beats. Light and dark swap on **every** beat across the whole screen. | Cap the surge at 1.5 times and let the beat brighten and thicken the rings instead. Swap light and dark every 4 or 8 beats: at 180 BPM every beat is 3 full-screen flashes a second, the photosensitivity limit. |
| 24 | Inner Portal | The inward flow surges to about 5 times its speed between beats. | Cap at 1.5 times; let the beat brighten the folds and widen the heart instead. |
| 9 | Warp Tunnel | The forward rush surges to about 4 times its speed between beats. | Cap at 1.5 to 2 times (a tunnel can take a bit more); the flash and the core glow already show the beat. |
| 19 | Healing Aura | The floating motes speed up about 3 times on a beat. | Steady motes; let them brighten on the beat. |

## Next: colour churn

Big colour jumps on every beat spin through the rainbow every few seconds.
Guide 2, rule 7: drift slowly, nudge at most 0.05 per beat, step on phrases.

| # | Pattern | Now | Suggested |
|---|---|---|---|
| 14 | Laser Fan | Hue jumps 0.21 per beat (the whole rainbow every 5 beats). The rig changes every 4 beats. | 0.03 per beat plus a palette step every 16. Change the rig every 8 or 16 beats. |
| 15 | Sacred Geometry | All colours flip to their opposite on every beat. | Keep the flip for the star or the chase only, or flip the whole thing every 8 beats. |
| 11 | Acid Rings | 0.17 per beat. | 0.03 per beat, a step every 16. |
| 9 | Warp Tunnel | 0.13 per beat. | 0.04 per beat; the ring shape change every 8 beats can carry a colour step. |
| 10 | Mandala | 0.09 per beat. | 0.04 per beat. |
| 13 | Spiral Vortex | 0.07 per beat. | 0.04 per beat. |

## Polish: blend the phrase changes

These change on a good schedule (every 8 or 16 beats) but cut instantly.
Easing over about a second (guide 5) would make them feel smoother.

| # | Pattern | What cuts |
|---|---|---|
| 22 | Orchid | Bloom colours every 16 beats |
| 21 | Golden Spiral | Flower palette every 16 beats |
| 17 | Triple Moon | Tint every 8 beats |
| 10 | Mandala | Petal count every 8 beats (fade the old ring out as the new one grows) |
| 9 | Warp Tunnel | Ring shape every 8 beats (new rings could start the new shape at the far end only) |

Also: Kundalini's flow runs up to 3 times faster in loud parts. It changes
smoothly with `energy()`, so it's not a jolt, but guide 2 suggests at most
30% more.

## Already good

| # | Pattern | Why it works |
|---|---|---|
| 12 | Beat Fireworks | A burst per beat, an extra ring every 4th, sparkle on the hi-hats, and its own bursts in quiet parts. |
| 16 | Rose Bloom | A life cycle on the slow clock, the beat nudging it open, steady turn. |
| 17 | Triple Moon | Calm base, ripples on the beat, glow layers. |
| 18 | Kundalini | One clear beat action (energy climbs a chakra), keeps rising in quiet. |
| 20 | Akashic Records | Steady rings, one rune flares per beat with a beam to the centre. |
| 21 | Golden Spiral | A wave of light per beat across a steady spiral. |
| 23 | Sacred Yoni | A wave in, rays out, steady lotus. |
| 25 | Sri Yantra | One triangle lights per beat; layers turning opposite ways. |

## Still to check on the real watch

- Frame rate of the heavy fills: Acid Rings, Healing Aura, Inner Portal.
- Whether beats are caught in a loud club (the detector was tuned on the
  simulator's drum loop).
- How everything looks at the lowest brightness setting.
