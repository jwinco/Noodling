# The Kids Puck

A Christmas present for Bjorn (4) and Artemis (7): the Boise B14 Party Puck
([`../m5-stopwatch/`](../m5-stopwatch)), made for children, on the same
M5Stack StopWatch. It is a copy of everything the Party Puck has built up
to its update 31, with the grown-up parts taken out, sound added, and a pet
moth to look after.

This folder is the **master**: everything both kids' watches share. When
Dusty is how you want it, each child gets a creature of their own in a
folder of their own (`bjorn/` and `artemis/`, coming next), each with its
own page for loading it onto their watch.

None of it has run on a real watch yet: the watches are on the way.

## Put it on a watch

1. On a computer, open **Chrome or Edge** and go to
   **jwinco.github.io/Noodling/kids/**
2. Turn the watch on and plug it in with a USB-C cable that carries data.
3. Click **Install the Kids Puck**, pick the watch from the list (it may
   be called "USB JTAG/serial debug unit"), click **Connect**, then
   **Install**. If it asks about erasing, say no.
4. Wait about a minute. It restarts on "Hello, friend!", then the clock.

To set the child's name, open Games, then Name Plinko, and tap the screen
to type it. Dusty uses it to say hello.

## Try it now on the Windows PC

1. Download [`windows-simulator/Kids-Puck-Simulator-Windows.zip`](windows-simulator/Kids-Puck-Simulator-Windows.zip).
2. Right-click it, choose **Extract All**, then open the folder it makes.
3. Double-click **Start with drum loop**. Turn your sound up.
4. Click the clock, press the Right arrow once to get to **Dusty**, then
   hold the Right arrow (or click Dusty) to open it, and once more to open
   Dusty itself.

With Dusty:

| Do this | It does this |
|---|---|
| Click anywhere, five times | The egg cracks, hatches, and Dusty says hello to the watch's owner by name |
| Drag back and forth over it | It purrs and blushes |
| Click it, or anywhere that isn't a button | It purrs, or giggles "that tickles!" |
| Click the red apple | It eats (a strawberry, a cookie, a moonbeam...) |
| Click the blue water drop | It drinks: glug glug glug |
| Click the green music note | It sings Jingle Bells or Twinkle Twinkle and dances |
| Click the purple moon | It hums a lullaby, falls asleep and snores; the moon turns into a sun to wake it |
| Press S (shake) | It gets dizzy: swirly eyes, "whoa! wheee!" |
| Play music near it | It dances |
| Leave it in quiet | It dozes off |

The four buttons are always there. The ring round each one shows how full
that need is; a button bounces and its ring flashes when Dusty needs it.
Taps don't have to be exact. Every so often Dusty says what it's thinking,
out loud in its own babble.

## See and hear it here

- [Dusty's first day, with sound](previews/dusty/dusty-first-day.mp4): the
  egg hatching, stroking, a tickle, food, water, Jingle Bells, a shake and
  bedtime. The [same as a GIF](previews/dusty/dusty-first-day.gif), silent,
  and [Dusty grown up](previews/dusty/dusty-grown-up.gif), with wings.
  Update 1's are in [previews/dusty/update-1/](previews/dusty/update-1/).
- [Every sound](previews/sounds/): each sound and song as an MP3, and
  [all of them in a row](previews/sounds/every-sound-in-a-row.mp3).
  [Babble](previews/sounds/babble-hello-bjorn-hello-artemis.mp3) is it
  saying "hello Bjorn! hello Artemis! do you want to play?".
- [The welcome](previews/menus/welcome.gif) and [the home menu](previews/menus/home-menu.gif).

## What's on it

The watch starts on the clock. A tap opens the home menu:

| Group | What's in it |
|---|---|
| **Dusty** | The pet moth |
| **Games** | Marble Maze (tilt to roll), Tumble (shake the snow globe of squares), Bounce Sesh (counts jumps), Dance Score, Hot Potato (between the two kids' watches), Name Plinko |
| **Christmas** | Snow Globe, Light Strand, Disco Ornament, Candy Cane, Yule Log, Ugly Sweater, Santa's Belly, Reindeer Stampede, Unwrap, New Year countdown |
| **Dance Party** | The light shows that dance to music, and Justin's originals |
| **Pretty Lights** | Rose Bloom, Triple Moon, Healing Aura, Golden Spiral, Fireflies, Bees, Mood Ring |
| **Silly** | Banana and Hot Dog |
| **Bedtime** | Flashlight (a night light) and Breathe |
| **Grown-ups** | Timers, Stopwatch, If Lost |
| **Settings** | Brightness, and under Features: **Sounds** on or off, and **Loudness** (quiet, medium, loud) |

The secret Mega Banana is still there (B B A A B A on the clock).

Left out, because they are for grown-ups: the Santa Rampage apps and the
naughtier Christmas shows, Mistletoe, the dares, Molly's shows, Living Art,
Gate B14 and Eye, set times, the flight tracker, the ear guard and the
other party tools. Cues sent by a grown-up's Party Puck nearby never show
on a Kids Puck.

## About the sound

The watch has a small 1-watt speaker. Every sound is made on the watch
itself from scratch, like a tiny synthesizer, so nothing is recorded or
copied and the sounds take almost no room. The songs are old ones that
belong to everyone. Expect it to sound like a phone on speaker, only
smaller: chirps and voices clear, music a bit thin.

The speaker and the microphone share one sound chip, so while Dusty makes a
sound it isn't listening; the light shows don't make sounds, so they are
not affected.

Recorded voice messages from you (or Santa) can come next: record them on
your phone and send them over.

## Ideas for next

- Bjorn's and Artemis's own creatures, each in its own folder with its own
  loading page. Tell me what each of them loves right now.
- Messages from you that play on Christmas morning, and a surprise a day.
- The two pets visiting each other when the watches are close.
- Games made for each age: bubble popping and colour copying for Bjorn,
  harder levels for Artemis.

## Storage

From `pio run -e stopwatch` in `firmware/`:

| Update | RAM | Flash |
|---|---|---|
| 1 (11 December 2026) | 22.9% | 27.8% |
| 2 (11 December 2026) | 22.9% | 27.7% |

## For builders

- `firmware/` is a copy of `../m5-stopwatch/firmware/` at the Party Puck's
  update 31, which is Justin Belcher's Stopwatch firmware
  ([github.com/jkbelcher/Stopwatch](https://github.com/jkbelcher/Stopwatch),
  MIT) with the Party Puck added. Build and test it as his notes say:
  `pio run -e stopwatch`, `pio run -e sim`, `pio test -e test`.
- New here: `lib/fx_core/src/fx/sound.h` (the sounds, tested in
  `test/test_sound`), `src/app/Sound.h` (playing them), the speaker in
  `src/platform/` (`soundPlay` and friends; `platform_sim_sound.cpp` in the
  simulator), and the kids' Dusty in `src/patterns/DustyPattern.cpp`.
- `tools/record-video.sh <pattern> [seconds] [out]` records a video with
  sound and a GIF; `tools/record-gif.sh` a GIF only;
  `tools/build-windows-sim.sh` the Windows simulator;
  `tools/make-sound-samples.cpp` the MP3s' sounds (as WAV files).
- `web/install/index.html` is the loading page. The workflow
  `.github/workflows/m5-stopwatch.yml` (job "Kids Puck") builds the firmware
  and publishes the page at `kids/` on the Party Puck's website, from `main`.
- `CHANGELOG.md` lists every update.

## Credits

Built on **Justin Belcher**'s Stopwatch firmware and simulator
([github.com/jkbelcher/Stopwatch](https://github.com/jkbelcher/Stopwatch),
MIT): the app, the simulator, the Orbits, Plasma, Disco Ball, VU Meter,
Analog VU, Star Field, Name Plinko, Tumble and Marble Maze patterns, and the
tools. Everything else comes from the Party Puck
([`../m5-stopwatch/README.md`](../m5-stopwatch/README.md) has its full
credits).
