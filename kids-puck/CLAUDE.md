# Kids Puck

A Christmas present the owner is making for their children, **Bjorn (4)**
and **Artemis (7)**: the Boise B14 Party Puck made for kids, one M5Stack
StopWatch each (ordered, not yet arrived, December 2026). `README.md` is the
owner's guide; `CHANGELOG.md` lists every update.

The root `CLAUDE.md` rules all apply (plain English, no em dashes, GIFs for
visual work, push only when asked, credit Justin Belcher, report storage
after every firmware change). On top of them:

## How it is laid out (owner's plan, 11 December 2026)

- `kids-puck/` is the **master folder**: what both watches share. It was
  started as a copy of `m5-stopwatch/firmware/` at Party Puck update 31.
- Dusty the moth is the **initial model** for the pet. Once the owner is
  happy with it, each child gets a creature of their own, in a separate
  folder (`kids-puck/bjorn/`, `kids-puck/artemis/`) with its own **loading
  page** (a web installer like `kids-puck/web/install/`, published at
  `kids/` by the workflow since update 2). The kids' folders are not built yet:
  ask what each child loves before designing their creature. No characters
  from shows or films (originals only; the repo is public).
- The copy is independent: never change `m5-stopwatch/` for the Kids Puck,
  and never merge either way automatically. Something good here (the sound)
  can be offered to the owner for the Party Puck.

## Rules for the kids' build

- **Nothing grown-up.** No Santa Rampage apps or adult shows, Mistletoe,
  dares, drinking or party references, Molly's yoni and spiritual shows,
  Living Art, Bardo, Gate B14, Eye. Rampage cues, Mistletoe and Spicy dares
  are forced off in `Party::setFeatureField`; `App::drawSwarmCue` drops
  Rampage cues. Their sources are deleted from this copy where nothing
  needed them (the Rampage show files remain for the kid-safe shows in
  them; Box, Krampus, Grinch Heart, Ho Ho Ho's and Leg Lamp are unlisted).
- **Pattern numbers match the Party Puck** (`allPatterns()` in
  `registry.cpp`), so the crew radio means the same on both; numbers not on
  this watch point at Orbits and are in no menu. Keep that when adding:
  new kid patterns go after 92.
- **Bjorn can't read.** Anything he uses needs pictures, colours and sound,
  not words (Dusty's care buttons are an apple, a drop, a note, a moon).
- Kind, never scary: matching eyes, smiles, no biting, no creepiness.
  Dusty's Party Puck "off" touches are switched off with `if (false &&`
  so the code still lines up with the original.
- Every new pattern still reacts to the beat, as on the Party Puck.
- Strong magnets are a swallowing danger for small children: suggest a
  wrist strap or lanyard, not the magnet base.

## Sound (new here)

- `fx/sound.h`: every sound made from scratch at 16 kHz (`renderSound`,
  `renderBabble`), tested in `test/test_sound`. Public-domain tunes only.
- `src/app/Sound.h`: `sound::play(fx::Sound::Giggle, pitch)` and
  `sound::say(text, pitch)`, one PSRAM buffer, one sound at a time.
- Platform: `soundPlay`, `soundBusy`, `soundStop`, `soundVolume`. On the
  watch it is M5Unified's `M5.Speaker` (M5Unified 0.2.29 knows this
  watch's speaker); mic and speaker share I2S port 0, so playing pauses the
  mic and `pollInput` restarts it when the sound ends. **Untested on a real
  watch.** Rendering a long song takes one long frame (unmeasured).
- Simulator: SDL output; `STOPWATCH_SOUND_OUT=<file.wav>` writes what played
  at its time, `STOPWATCH_SHOT_TIMES=<file>` each saved frame's time.
  `tools/record-video.sh <n> [seconds] [out]` makes an MP4 with sound and a
  GIF. The owner can't hear a GIF: give them the MP4 or MP3s for sound.
- Settings, Features: Sounds (key "sounds") and Loudness ("loud", 0 to 2).

## Dusty's layout (update 2, the owner: bigger, easy buttons, colour coded)

Body radius `0.37 R` (baby `0.88` of that), centred `0.1 R` above the
middle. Four buttons always showing, in an arc at `0.70 R` from the middle
(`kButtonAngle`), drawn `0.15 R` across, tappable to `0.26 R`; colours red
food, blue water, green play, purple sleep (`kButtonHue`), each with a ring
showing its need. Any other tap pets it; any tap cracks the egg.

## What it's given (update 3, the owner: "feed a carrot, have a carrot appear and crunch down")

`src/patterns/DustyProps.*` paints the props per pixel with signed
distances and keeps no state; `DustyPattern::runProp` and `drawProps` time
them (`prop_`, `propT_`): food bitten at 0.7, 1.3 and 1.9 s (a Munch each),
the glass drained with gulps at 1.0 and 1.7 s (its water level is found by
sampling, so the surface stays flat on the screen), "full" shakes the item,
the ball bounces while `singing_`, the quilt and night sky follow
`blanket_`, the sun `sunT_` after waking, hearts on Purr and Giggle. Food
numbers are the order of `kFoods` in `fx/critter.cpp`; add a drawing in
`paintFood` for any new food. Any care but Play and Purr ends `singing_`.

## Grown-ups page (update 3)

Settings, Grown-ups (`kGate` then `kGrownUps` in `App.cpp`): a random sum
of 6 to 9 times 6 to 9 with four answers, then `DustyPattern::describe`,
`nextStage`, `addDay`, `fillUp`, `newEgg`, which load the pet if Dusty
hasn't shown yet and save at once. For restoring the pet after a wipe.
Installing from the loading page keeps settings (NVS is not erased).

## Recording Dusty

The simulator very rarely (about one run in twenty) crashes as it quits
after a recording; the recording is already written. Not seen on the
watch, which never quits. Unexplained so far.

Any tap cracks the egg. The buttons' middles are about (101, 329) food,
(183, 388) water, (283, 388) play and (365, 329) sleep.
`STOPWATCH_CREW=off` keeps the pretend crew's pop-ups out of the picture,
and `STOPWATCH_NAME=Artemis` sets the name it greets. Screenshot mode runs
at about 64 frames a second of real time, so ask record-video.sh for about
a third more seconds than the script needs.

## Records

With each update: a new entry at the top of `CHANGELOG.md` (New, Changed,
Fixed; leave nothing out), bump `firmware/src/app/Version.h`, rebuild the
Windows zip (`tools/build-windows-sim.sh`) and the previews, and add a row
to the storage table in `README.md`.

## Storage log (`pio run -e stopwatch` in `firmware/`)

| Date | Change | RAM | Flash |
|---|---|---|---|
| 2026-12-11 | Update 1: the Kids Puck begins, sound, kids' Dusty | 22.9% | 27.8% |
| 2026-12-11 | Update 2: bigger Dusty, always-on colour buttons, loading page | 22.9% | 27.7% |
| 2026-12-11 | Update 3: pictures for food, water, play, bed; Grown-ups page | 22.9% | 28.1% |
