# M5Stack StopWatch: beat-reactive totem

Light-show patterns for the [M5Stack StopWatch](https://shop.m5stack.com/products/m5stack-stopwatch-dev-kit-esp32-s3),
worn as a totem pin at shows. Every new pattern here pulses to the kick drum.

Built on Justin Belcher's [Stopwatch firmware](https://github.com/jkbelcher/Stopwatch)
(MIT licence). Everything here stands on his work; see [Credits](#credits).

## What's where

| Folder | What it's for |
|---|---|
| [`firmware/`](firmware) | The code that goes on the watch: Justin's project with the beat patterns added. Builds and flashes as one piece. |
| [`FRIENDS.md`](FRIENDS.md) | **The guide for friends**: getting it on their watch, and how to use the crew, set times, Boise and ear guard features. |
| [`web/`](web) | The friends' website: the one-click installer and the phone remote. |
| [`windows-simulator/`](windows-simulator) | The simulator as a ready-to-run Windows program. |
| [`previews/`](previews) | Animations of every pattern, to see them without the watch. |
| [`guides/`](guides) | **Design guides**: what makes visualizers good to watch, rules for new patterns, and a review of ours. |
| [`research/`](research) | Notes on other people's StopWatch builds, and the script that measured 9,795 MilkDrop presets for the guides. |
| [`tools/`](tools) | `record-gif.sh` records a pattern from the simulator as a GIF; `build-windows-sim.sh` rebuilds the Windows simulator. |

`firmware/` keeps Justin's full commit history. His work ends at commit
"Add two marble maze levels". Everything after that is new here, so his
original code can always be recovered.

## Try it on a Windows PC

The simulator shows the watch face in a window on your computer, so you can
try every pattern without the watch. Nothing to install:

1. Open [`windows-simulator/Stopwatch-Simulator-Windows.zip`](windows-simulator/Stopwatch-Simulator-Windows.zip)
   and click the download button (the arrow pointing down, top right of the file).
2. In your Downloads folder, right-click the zip, choose **Extract All**, then
   **Extract**. It won't run from inside the zip.
3. Open the **Stopwatch Simulator** folder and double-click **Start with drum
   loop**. If Windows says it protected your PC, click **More info**, then
   **Run anyway**.

| Key | Does |
|---|---|
| Right arrow | Next pattern (button B on the watch) |
| Left arrow | Previous pattern (button A) |
| Click or drag on the face | Touch |

Each time you switch, the bottom of the face shows the pattern's number,
name and file for a few seconds, such as "23 Sacred Yoni" and
`SacredYoniPattern.cpp`. To change a pattern, ask Claude for it by name or
file. The watch itself never shows this.

**Start with drum loop** plays a built-in drum beat. **Stopwatch Simulator**
listens to the microphone instead. The beat patterns react to the thump of a
kick drum, not to voices or claps, so play dance music with real bass near
the mic. To check the mic itself, go to VU Meter (press Right 3 times) and
talk: its bars move with any sound. If they don't, turn on Settings >
Privacy > Microphone > "Allow desktop apps to access your microphone".

On a Mac, run the simulator from `firmware/` instead: see
[`firmware/README.md`](firmware/README.md).

## Patterns, by what they're for

The buttons step through them by number. The number is also the one used by
`record-gif.sh` and `STOPWATCH_PATTERN`. Rotation is always steady: the beat
changes colour, size, brightness and flashes, never the spin speed, which was
jarring.

### At the show: light patterns for the totem

All of these listen to the microphone and find the kick drum. Between drops
they keep moving at a calmer pace. They share one beat detector,
`firmware/lib/fx_core/src/fx/beat.h`, which also gives each pattern the bass,
mid and high levels and the tempo.

| # | Pattern | On the beat |
|---|---|---|
| 9 | [Warp Tunnel](previews/beat-reactive/9-warp-tunnel.gif) | Neon rings rush outward; they flash and lift a little on each kick, and every 8 beats a new ring shape sweeps out from the far end |
| 10 | [Mandala](previews/beat-reactive/10-mandala.gif) | Three rings of petals turn steadily and swell on each kick; every 8 beats they cross-fade to a new petal count |
| 11 | [Acid Rings](previews/beat-reactive/11-acid-rings.gif) | Oil-wheel ripples brighten on each kick, swap light and dark every 4 beats, and wash into a new palette every 16 |
| 12 | [Beat Fireworks](previews/beat-reactive/12-fireworks.gif) | A burst on every kick, a double ring every 4th; hi-hats twinkle |
| 13 | [Spiral Vortex](previews/beat-reactive/13-spiral-vortex.gif) | A steady spin; a wave of light runs out the arms on each kick. Eases round to spin the other way every 16 beats |
| 14 | [Laser Fan](previews/beat-reactive/14-laser-fan.gif) | Laser beams flash white; the rig changes every 8 beats and the palette every 16 |
| 15 | [Sacred Geometry](previews/beat-reactive/15-sacred-geometry.gif) | Flower of Life and star breathe; the star flips colour and a dot chases round, and every 8 beats the flower washes to its opposite colours |

Just for fun:

| # | Pattern | What it does |
|---|---|---|
| 26 | [The Burn](previews/just-for-fun/26-the-burn.gif) | A neon stick figure on the playa under the stars. Each beat feeds the fire; after about 48 beats the flames take it, fireworks go off, and it starts again. Inspired by Burning Man, not a copy of its logo. |
| 27 | [Banana](previews/just-for-fun/27-banana.gif) | A banana bouncing on a turning pink sunburst. Each beat peels it a little more; once peeled, a fresh one pops in. |
| 28 | [Hot Dog](previews/just-for-fun/28-hot-dog.gif) | A hot dog hopping inside a ring of picnic checks, with little ones orbiting. Each beat adds topping; every 16 beats a new one: mustard, ketchup, relish, everything. |
| 30 | [Eye](previews/just-for-fun/30-eye.gif) | An eye whose iris is a spectrum analyser: fibres light out from the pupil as far as their band of the music is loud, bass to treble and back round the ring. The iris turns slowly and changes colour every 16 beats; the pupil opens wide on each kick, and the eye blinks every 32 beats. |

### For Molly

Nature, the sacred feminine and energy work. These pulse to the music too,
but more gently, and keep flowing in quiet music.

| # | Pattern | What it does |
|---|---|---|
| 16 | [Rose Bloom](previews/for-molly/16-rose-bloom.gif) | A rosebud unfurls into a full rose, rests, lets its petals drift away, and a new bud in another colour begins. Each beat warms it and opens it a little further. |
| 17 | [Triple Moon](previews/for-molly/17-triple-moon.gif) | The Triple Goddess: waxing, full and waning moons in a starry sky. Ripples of moonlight on the beat; a new tint eases in every 8 beats. |
| 18 | [Kundalini](previews/for-molly/18-kundalini.gif) | The seven chakras up the spine, with the two serpent channels. Energy rises a chakra each beat and bursts from the crown. |
| 19 | [Healing Aura](previews/for-molly/19-healing-aura.gif) | A breathing aura in teal, blue, violet and rose. **Touch it** and the light gathers under your finger. |
| 20 | [Akashic Records](previews/for-molly/20-akashic-records.gif) | Rings of golden runes around a star; on each beat a rune flares and sends its light to the centre. |
| 21 | [Golden Spiral](previews/for-molly/21-golden-spiral.gif) | Seeds in a sunflower's Fibonacci spiral, with a wave of light on each beat. Fades into lavender, wild rose and meadow every 16 beats. |
| 22 | [Orchid](previews/for-molly/22-orchid.gif) | An orchid seen face on, its frilled lip and soft inner folds opening on each beat, with a glowing heart. Fades to a new colour every 16 beats. |
| 23 | [Sacred Yoni](previews/for-molly/23-sacred-yoni.gif) | The vesica piscis: two golden circles, and in their overlap nested folds from deep crimson to glowing pink, resting in a lotus. Each beat sends a wave in through the folds and golden rays out. |
| 24 | [Inner Portal](previews/for-molly/24-inner-portal.gif) | Endless soft folds flowing inward to a glowing centre, drifting between crimson, rose and violet, framed by two rings of lotus petals turning opposite ways, with golden sparkles drifting in. The folds and petals glow brighter and the heart widens on each beat. |
| 25 | [Sri Yantra](previews/for-molly/25-sri-yantra.gif) | The Sri Yantra, the tantric emblem of the Goddess: nine interlocking triangles in a ring of lotus petals. A triangle lights on each beat while the lotus turns slowly. |

The Rose Bloom preview is 32 seconds long, the time one rose takes, at a lower
frame rate. Healing Aura's touch can't show in a preview.

### Your crew

For friends who all have these watches. Everyone in a crew types the same
crew code on the phone page (it starts as B14). The watches talk to each other
directly by radio, so this works with no Wi-Fi or phone signal. How far it
reaches in a crowd hasn't been measured yet; expect tens of metres, less
through bodies and pockets.

| # | Pattern | What it does |
|---|---|---|
| 31 | [Crew](previews/party-tools/31-crew.gif) | **Find my crew**: a radar showing friends' names, closer to the middle the closer they are (it can tell how near, not which way). Tap **Call crew** at the top and every crew watch flashes "(your name) is looking for the crew!" Tap **Sync** at the bottom to turn **crew sync** on: then when anyone changes pattern, every crew watch with sync on changes too. The rings pulse on the beat. |

### Look after yourself

| # | Pattern | What it does |
|---|---|---|
| 32 | [Ear Guard](previews/party-tools/32-ear-guard.gif) | How loud it is, and how much of tonight's safe sound dose you've used (85 dB for 8 hours, half the time for every 3 dB louder). Blue is fine, amber loud, red damaging. Once calibrated on the phone page, any pattern shows an "earplugs?" warning at each half dose and when it stays above 105 dB. |
| 33 | [Dance Score](previews/party-tools/33-dance-score.gif) | Counts how hard you've danced since the watch was turned on, from its motion sensor, whatever pattern is showing. The ring fills with how hard you're dancing right now, sparks fly on the beat, and it rates you from "chilling" to "LEGEND". |

### Festival info

| # | Pattern | What it does |
|---|---|---|
| 34 | [Set Times](previews/party-tools/34-set-times.gif) | The time, who's on now and who's up next on each stage, with a countdown ring that fills over the last hour before the next set and glows on the beat. Paste the schedule in on the phone page. |

### Boise

The inside joke: partying at gate B14 in Boise airport.

| # | Pattern | What it does |
|---|---|---|
| 29 | [Gate B14](previews/just-for-fun/29-gate-b14.gif) | Every time you pick it, a plane lands in Boise at dusk. Then the gate B14 sign becomes the party: bulbs chase and flash on the beat, B14 glows, lasers sweep, confetti falls. New colours every 16 beats. |
| 35 | [Boise Arrivals](previews/party-tools/35-boise-arrivals.gif) | An arrivals board following a friend's flight into Boise, live: how far, how high, how long, with a little plane creeping toward BOI. The gate is, of course, B14. When it touches down, the Gate B14 landing intro and party start. Needs Wi-Fi (your phone's hotspot) and the flight number, both set on the phone page. With no flight set, it follows whichever plane is landing in Boise next. |

Flight positions come from [adsb.lol](https://adsb.lol), a free community
feed of the radio beacons planes send out. The preview uses a pretend flight.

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

## The phone remote

A web page that talks to the watch over Bluetooth: next and previous pattern,
pick one from a list, brightness, your name, your crew code, crew sync, call
the crew, set times, the clock, the Boise flight and Wi-Fi, and the ear
guard's calibration. It's [`web/phone/index.html`](web/phone/index.html), and
it will be online with the installer (see [the guide for friends](FRIENDS.md)).
On an iPhone it has to be opened in the free **Bluefy** app, because Safari
doesn't let web pages use Bluetooth.

## Getting it on the watch

**Easiest, once the website is on:** the one-click installer in Chrome or
Edge on a computer. See [the guide for friends](FRIENDS.md).

Use a USB-C cable that carries data (some only charge).

**On Windows** (not yet tried): install [Visual Studio Code](https://code.visualstudio.com)
and its **PlatformIO IDE** extension. In VS Code, click **File > Open Folder**
and open `m5-stopwatch/firmware` from a copy of this repository (on the
repository's GitHub page, **Code > Download ZIP**, then Extract All). Plug in
the watch, click the PlatformIO ant icon on the left, then under
**stopwatch** click **Upload**. The first build downloads the watch's tools
and takes several minutes.

**On a Mac or Linux**, in a terminal:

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

## Credits

**Justin Belcher** ([jkbelcher](https://github.com/jkbelcher)) wrote the
firmware this is built on, and the patterns here would not exist without it:

- the app that runs the patterns, the buttons, brightness and name screens
- the desktop simulator, its screenshots and its drum loop
- `flash.sh`, which flashes a watch with nothing installed
- the sound analysis (FFT, auto gain, level meters) that the beat detector
  is built on, and the motion sensor handling
- the physics and game engines, the unit tests and the build checks
- the `/new-pattern` skill and the notes that let Claude write patterns
- the first nine patterns

His code is MIT licensed; [`firmware/LICENSE`](firmware/LICENSE) keeps his
copyright notice, and `firmware/` keeps his commit history.

Added in this fork: the beat detector (`fx::BeatTracker`), patterns 9 to 35,
the crew radio, phone remote, ear guard, dance meter, set times and flight
tracker (`src/app/Party.cpp` and `lib/fx_core/src/fx/crew`, `party`, `command`
and `flight`), the friends' website in `web/`,
the petal and fold helpers in `shapes.h`, the easing helpers in `easing.h`,
the design guides, the frame-sequence options and the pattern
caption in the simulator, `tools/record-gif.sh`, the previews, and the Windows build of his
simulator (`tools/build-windows-sim.sh`). SDL (libsdl.org, zlib licence)
draws the Windows simulator's window. NimBLE-Arduino (h2zero, Apache 2.0
licence) runs the watch's Bluetooth. ESP Web Tools (Nabu Casa, Apache 2.0)
runs the installer page. Flight positions: adsb.lol (ODbL).

## Making more

Follow the [design guides](guides) and their checklist: they say what to tie
to the beat and what to leave steady, how to use colour on this screen, and
how to keep a pattern interesting for minutes at a time.

Every pattern is a pair of files in
[`firmware/src/patterns/`](firmware/src/patterns), such as
`SacredYoniPattern.h` and `SacredYoniPattern.cpp`, and
[`registry.cpp`](firmware/src/patterns/registry.cpp) in the same folder is
the list of which ones are on the watch, in button order. Patterns are small
programs, not pictures, so a new one has to be built in before it shows up.
To add, change, reorder or remove one, ask Claude, then get the rebuilt
Windows simulator.

With Claude Code, open `firmware/` and use the `/new-pattern` skill with a
description, such as "a pattern that strobes on the beat". Then record it:

```bash
tools/record-gif.sh 16
```

After adding or changing a pattern, rebuild the Windows simulator so the zip
includes it (on Linux, with the MinGW-w64 compiler installed):

```bash
tools/build-windows-sim.sh
```

The patterns have only been run in the simulator, not on a watch yet. Things
to check on the real watch: that beats are caught in a loud room, and that
every pattern runs smoothly (Acid Rings does the most work per frame).
