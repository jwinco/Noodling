# M5Stack StopWatch: beat-reactive totem

Light-show patterns for the [M5Stack StopWatch](https://shop.m5stack.com/products/m5stack-stopwatch-dev-kit-esp32-s3),
worn as a totem pin at shows. Every new pattern here pulses to the kick drum.

Built on Justin Belcher's [Stopwatch firmware](https://github.com/jkbelcher/Stopwatch)
(MIT licence), which brings the desktop simulator, the one-command flasher and
the first nine patterns.

## What's where

| Folder | What it's for |
|---|---|
| [`firmware/`](firmware) | The code that goes on the watch: Justin's project with the beat patterns added. Builds and flashes as one piece. |
| [`previews/`](previews) | Animations of every pattern, to see them without the watch. |
| [`research/`](research) | Notes on other people's StopWatch builds. |
| [`tools/`](tools) | `record-gif.sh`, which records a pattern from the simulator as a GIF. |

`firmware/` keeps Justin's full commit history. His work ends at commit
"Add two marble maze levels". Everything after that is new here, so his
original code can always be recovered.

## Patterns

The buttons step through them in this order. The number is the one used by
`record-gif.sh` and `STOPWATCH_PATTERN`.

### Beat-reactive (new)

All seven listen to the microphone and find the kick drum. Between drops
they keep moving at a calmer pace.

| # | Pattern | On the beat |
|---|---|---|
| 9 | [Warp Tunnel](previews/beat-reactive/9-warp-tunnel.gif) | Neon rings rush outward; surges and flashes on each kick, changes ring shape every 8 beats |
| 10 | [Mandala](previews/beat-reactive/10-mandala.gif) | Three rings of petals swell and kick round; the petal count changes every 8 beats |
| 11 | [Acid Rings](previews/beat-reactive/11-acid-rings.gif) | Oil-wheel ripples punch outward and swap light and dark |
| 12 | [Beat Fireworks](previews/beat-reactive/12-fireworks.gif) | A burst on every kick, a double ring every 4th; hi-hats twinkle |
| 13 | [Spiral Vortex](previews/beat-reactive/13-spiral-vortex.gif) | The spin kicks and a wave of light runs out the arms; reverses every 16 beats |
| 14 | [Laser Fan](previews/beat-reactive/14-laser-fan.gif) | Laser beams flash white; the rig changes every 4 beats |
| 15 | [Sacred Geometry](previews/beat-reactive/15-sacred-geometry.gif) | Flower of Life and star breathe; colours flip and a dot chases round |

They share one beat detector, `firmware/lib/fx_core/src/fx/beat.h`, which
also gives each pattern the bass, mid and high levels and the tempo.

### Justin's originals

| # | Pattern | Driven by |
|---|---|---|
| 0 | [Orbits](previews/justin-original/0-orbits.gif) | Time |
| 1 | [Plasma](previews/justin-original/1-plasma.gif) | Time |
| 2 | [Disco Ball](previews/justin-original/2-disco-ball.gif) | Touch (spin it) |
| 3 | [VU Meter](previews/justin-original/3-vu-meter.gif) | Sound |
| 4 | [Analog VU](previews/justin-original/4-analog-vu.gif) | Sound |
| 5 | [Star Field](previews/justin-original/5-star-field.gif) | Sound (some stars swell with the bass) |
| 6 | [Name Plinko](previews/justin-original/6-name-plinko.gif) | Your name, typed on the watch |
| 7 | [Tumble](previews/justin-original/7-tumble.gif) | Motion (tilt and shake) |
| 8 | [Marble Maze](previews/justin-original/8-marble-maze.gif) | Motion (a tilt maze game) |

## Getting it on the watch

Plug the watch into a Mac or Linux computer with a USB-C cable that carries
data, then:

```bash
git clone https://github.com/jwinco/Noodling.git
cd Noodling/m5-stopwatch/firmware
./flash.sh
```

The first run downloads its own tools (about 700 MB), so it takes a few
minutes. If the watch isn't found, press its power button once. If that
doesn't help, hold the power button until the green light blinks.
`firmware/README.md` covers the rest, including the desktop simulator.

Before the first flash, consider backing up the factory firmware. See the
first entry in [research/other-builds.md](research/other-builds.md).

## Making more

With Claude Code, open `firmware/` and use the `/new-pattern` skill with a
description, such as "a pattern that strobes on the beat". Then record it:

```bash
tools/record-gif.sh 16
```

The patterns have only been run in the simulator, not on a watch yet. Things
to check on the real watch: that beats are caught in a loud room, and that
every pattern runs smoothly (Acid Rings does the most work per frame).
