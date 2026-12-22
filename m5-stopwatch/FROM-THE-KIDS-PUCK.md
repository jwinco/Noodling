# Prompt: what the Party Puck can take from the Kids Puck

Paste everything below the line into a new Claude session on this repo
(branch from `main`). It lists what the Kids Puck (`kids-puck/`) has
built, measured or fixed since it was copied from the Party Puck at
update 31, and where the finished code is. **Copy from those files; do
not work things out again.** The numbers in it were measured on the
owner's real watches or in the simulator and are written down so nobody
measures them twice.

---

You are working on the Boise B14 Party Puck (`m5-stopwatch/`, on `main`).
Read the root `CLAUDE.md` first (the owner's rules: plain English, no em
dashes, records for every update, storage report, Justin Belcher's
credit, never push or publish without asking). Then read
`kids-puck/CLAUDE.md`: it has a section per Kids Puck update with the
file and function names used below.

The Kids Puck started as a copy of the Party Puck at update 31 and has
since built, measured and fixed things the Party Puck can use. Your job
is to bring the useful ones over **by copying the Kids Puck's code**, not
by redesigning them.

## Ground rules

- **Never change anything in `kids-puck/`.** Copy files or functions
  into `m5-stopwatch/firmware/`; the two stay independent (root
  CLAUDE.md, "kids-puck").
- **Ask the owner which items to do before starting** (list them with
  one line each, using the table below). Then do them one update at a
  time, a few items per update, each with the full update records the
  root CLAUDE.md lists (changelog, guide page 2 of both guides,
  `Version.h`, the four `CLAUDE-*.md` files, storage for all four
  builds).
- Every new behaviour gets an on/off switch in Settings, Features (the
  owner's rule for the Party Puck). Where the Kids Puck puts a setting
  behind the parent PIN (`src/app/Parental`), the Party Puck uses
  `Party::setFeature` and a phone command in `fx/command.h` instead.
- Anything touching the speaker, microphone or beat: one change per
  update, and the owner tries it on a watch before the next (the update
  36 lesson in the root CLAUDE.md).
- Keep TAP free of Boise and B14 things, and keep new full-build-only
  globals inside `#ifndef TOTEM_VISUALIZERS_ONLY`.
- Kids Puck code is written for children (pictures, no reading needed).
  Keep the logic and take out the kid wording where it doesn't fit.
- `diff -r kids-puck/firmware/<path> m5-stopwatch/firmware/<path>` shows
  what changed in a shared file since the copy; most files still line up.

## Checks built in, in every full build (the owner wants these)

The owner: "The battery checker, tap calibrator and all of that should be
built in so they can be run from the party builds. I want them to be
available options." So in the **B14 friend build, Molly's edition and
TAP** (not the visualizers build, which has no Settings), make these
easy to find together, for example a **Settings, Checks** page (or rows
at the end of Settings; check the 24-row menu limit):

- **Touch check**: the Party Puck already has it (Settings, Touch check,
  pattern 132, update 56). Add the built-in starting fix (table item 1),
  the phone's "Show the touch fix" (`touch` command answering the fix
  line, Kids Puck update 18: `parental touch=t1,<sx>,<ox>,<sy>,<oy>|own=0|1`)
  and keep "Undo".
- **Battery test** (table item 5): a Settings row that starts it and shows
  the last result; the phone can read the result line.
- **Speed check** (table item 6): a Settings row showing the slowest
  moments since start in plain words, and the phone card with a line to
  copy and send.
- Keep the existing Settings, Battery (battery timer, update 53) next to
  them.

Each check is something you open, not something that runs by itself, so
it needs no feature switch; give it a row and a phone button.

## Firmware: what to bring over and where it is

Paths are under `kids-puck/firmware/` unless they say otherwise. "Tested"
means there is a unit test in `kids-puck/firmware/test/` to copy along.

| # | What | Why for the Party Puck | Copy from |
|---|---|---|---|
| 1 | **Built-in touch fix** | The owner's two watches measured nearly the same touch error. The Party Puck's `TouchFix.cpp` has no baseline, so every watch starts uncorrected until someone runs Touch check. | `src/app/TouchFix.cpp`: `kBaseline = {0.8483f, 27.47f, 0.8786f, 12.90f}` (watch only, `#ifdef ARDUINO`), `touchfix::baseline()`, and "Undo the touch fix" going back to it. The numbers are the average of puck 1 (0.8376, 29.03, 0.8709, 12.65) and puck 2 (0.8590, 25.90, 0.8862, 13.14). Kids Puck update 18 and 25 in its CLAUDE.md. Don't re-measure. |
| 2 | **Turn off and on with the top buttons** | The power button is hard to reach behind Justin's backer. | `App.cpp`: `kOffHold` (4 s), `drawTurningOff`, `offHeld_`, `kNoOffBeforeMs` (no turning off in the first 15 s), `bothUpSinceStart_`; `platform::powerOff()` in `src/platform/device/platform_device.cpp` (EXT1 wake on GPIO2 and GPIO1, the PM1 LED off, speaker, mic, IMU off). The Party Puck's both-buttons hold is the help call: the Kids Puck made help fire on release between 2 and 4 s and power off past 4 s (update 13), then removed help (update 14). Keep help and use the 2 to 4 s split. Kids Puck updates 13, 15, 16. Read update 15 first: an early version restarted every second; the guarded version is the one to copy. |
| 3 | **"Last restart" and "Last time: turned off by ..." on the welcome** | Finding out why a watch restarted without a computer. | The start-up block around `kOffByKey` in `App.cpp` (`"Last restart: "`, the "offBy" setting (1 both buttons, 2 Settings; the Kids Puck also has 3, by itself, which the Party Puck does not need). Party Puck already has `platform::resetReason()`. Kids Puck update 15. |
| 4 | **Quiet screens draw fewer frames** | Battery: the clock and menus redraw 60 times a second for nothing. | `Pattern::calmFrameMs()` (default 16) in `src/patterns/Pattern.h`; the `stillFor_` block near the end of `App::update` in `App.cpp`; Clock 50 ms, menus `kCalmFrameMs` 50 ms. Kids Puck update 19. |
| 5 | **Battery test** | The owner can measure what drains the battery. Real numbers already exist (below). | `fx/battest.h` (tested), `src/patterns/BatteryTestPattern.*`, `Pattern::brightnessOverride()`, `platform::batteryMilliVolts()` (device and sim), phone `battery` reply. Kids Puck update 19. Results from two real watches are in Kids Puck update 25: with the screen mostly dark, about 15 %/h with the radio off (both watches agreed), 2.5 to 3.8 h at full brightness. Use those; don't repeat the test unless something changes. |
| 6 | **Speed check** | Says whether lag is drawing or sound, from the watch, with no computer. | `fx/slow.h` (`noteSlow`, `slowLine`), the `noteSlow` calls in `App.cpp` and `Sound.cpp`, phone reply `speed=`. Kids Puck update 26. |
| 7 | **Sounds made on the second core** | Gizmoth's sounds are made in the frame that plays them. A long one freezes the screen. | `src/app/Sound.cpp` (`sound::play`, `prepare`, `service`), `platform::runInBackground` (device and sim). The Party Puck makes sound with `fx/chirp.h` and plays it with `platform::playSound`; keep chirp's sounds, borrow only the background making and the "play when ready" queue. Kids Puck updates 12 and 26. One change at a time (ground rules). |
| 8 | **Gizmoth pets meeting** (in the root CLAUDE.md's "not built yet") | Already built and tested on the Kids Puck as pet visits. | `fx/petlink.h` (tested, `test_petlink`: beacon, visits, bump, stickers, dance, sleep, sheep, play together), `Party`'s pet code, the "visits" part at the bottom of `src/patterns/DustyPattern.cpp` (`runVisits`, `visitTouch`, `placeForVisit`, `drawNest`, `drawOtherPet`). Simulator: `STOPWATCH_SIBLING`, `STOPWATCH_SIBLING_EVENTS`. Kids Puck updates 8, 9, 17, 20. Gizmoth's drawing differs (it is Dusty's grown-up original); drop the Paws, Lady, Timber and Woodies drawing. |
| 9 | **Gizmoth's daily "good morning"** | Cute, and small. | `wakeScene`/"wakeDay" block in `DustyPattern::render` (search "wakeScene"). Kids Puck update 27. |
| 10 | **Picture caching** | Anything drawn the same every frame (hearts, icons) can be drawn once into PSRAM and stamped. Made Valentine's 25 times faster. | `cachedHeart` in `src/patterns/holiday/HolidayArt.cpp` (10 PSRAM `M5Canvas` slots keyed by size and colour, black as see-through) and `dustyprops::pictureCached`. Use the same idea in any slow Party Puck show the speed log points at. |
| 11 | **Vibration** | The root CLAUDE.md says the owner is deciding. The Kids Puck already drives it. | `fx/buzz.h` (tested), `src/app/Buzz.*`, `platform::vibrate` (`M5.Power.setVibration`, strength 150 of 255). Kids Puck update 10. Only if the owner says yes; untested on a watch. |
| 12 | **Clock pages: digital clock and calendar** | Swipe from the clock. | `src/patterns/ClockPages.*` (`DigitalClockPattern`, `CalendarPattern`), `App::clockSwipe` and `swipeArmed_`, `drawClockDots`, the sim `W` swipe in `platform_sim.cpp`. The calendar marks holidays from `fx/holiday.h` (tested): bring that too, or drop the marks. Kids Puck update 27. Needs new Party Puck pattern numbers, a `crewPatternId()` row each, and the Clock group. |
| 13 | **Fish Tank** | A beat-reactive show that tips with the watch. | `fx/fishtank.h` (tested), `src/patterns/FishTankPattern.*`. Kids Puck updates 11 and 16 (the tipping was fixed in 16). New pattern number and crew row. |

Already done on the Party Puck, so skip: the phone reply fix (its update
59), install pages asking before erasing, Gizmoth's buttons and props
(update 50), the touch smoothing and Touch check (update 56), fast charge
(it went the other way).

Not worth bringing: parental controls, the code pad, the picture home,
the learning games, Brush Teeth, the kids' pets and their pictures.

## Tools already built

- `kids-puck/tools/record-video.sh`: MP4 with the sound that played, plus
  a GIF. The Party Puck has one too; compare before copying.
- `STOPWATCH_BENCH=<file>` (per-pattern first, average and worst frame
  times; `platform::benchFrame`, `platform::micros`) in
  `kids-puck/firmware/src/platform/sim/`. Use it to find slow shows
  before and after a change.
- `STOPWATCH_SOUND_OUT=<file.wav>` and `STOPWATCH_SHOT_TIMES=<file>` in
  the simulator.
- `kids-puck/tools/pet_sprites.py` and `src/patterns/SheetSprite.h`: a
  sheet of pictures packed as a palette and only each row's visible run
  (793 KB to 287 KB for Paws). Worth trying on any big Party Puck picture
  that doesn't need to be a JPEG.

## Loading and smoothness: what the Kids Puck found

All measured in the simulator with `STOPWATCH_BENCH` (watch times
unmeasured). Apply where the Party Puck's speed log or bench points.

- **Measure first.** `STOPWATCH_BENCH=<file>` writes every pattern's
  first frame (including `begin()`, `beginUs_` in `App::selectPattern`),
  average and worst. The first frame is the "load time" people feel when
  they press a button. Copy `platform::benchFrame` and `micros` (table
  "Tools") before changing anything, and record before and after.
- **Never make a sound in the frame that plays it.** A song took a good
  part of a second to make, and the music button on visits "did
  nothing" because the watch froze making its song. The Kids Puck makes
  sounds on the second core (`platform::runInBackground`), keeps them
  (`sound::prepare`), and makes a screen's likely sounds ahead of time
  (`runVisits` prepares the pet screen's). Gizmoth's sounds in the Party
  Puck (`fx/chirp.h`, `DustyPattern::chirp`) are made on the spot: table
  item 7. Note `sound::warm()` (make every sound at start) is not called:
  it was one suspect in the Kids Puck's restart loop (update 15), so make
  them on demand in the background instead.
- **Draw it once, stamp it after.** Anything painted the same every frame
  (an icon, a heart, a picture, a book page) goes into a PSRAM `M5Canvas`
  once and is pushed with black as see-through:
  `dustyprops::pictureCached` (4 slots, 200 px max) and `cachedHeart` (10
  slots keyed by size and colour). Picture Words went to about a
  thirtieth of its frame time; Valentine's from 5.7 ms to 0.2 ms.
- **Per-pixel painting in 2 x 2 squares** (Dusty's fur and wings): about
  a quarter of the time, looks the same. The Party Puck already does this
  for Living Art and Holly (update 54); check Gizmoth's fur (root
  CLAUDE.md, C-002) uses it.
- **Quiet screens draw less** (table item 4): 20 frames a second on the
  clock and menus once nobody has touched it for a second, back to full
  speed on a touch.
- **Pictures as palette sprites, not JPEGs, where they are drawn often**:
  a JPEG is decoded when a show opens (`ArtPattern::begin`); the Kids
  Puck's pet sheets (`SheetSprite.h`, `tools/pet_sprites.py`) are drawn
  straight from flash with no decoding, and smaller. Only worth it for a
  show people say is slow to open.
- **Switching shows with a finger down**: `nameTap_.reset()` and
  `swipeArmed_` in `App::selectPattern` stop a finger that is already down
  from counting as a tap or swipe on the new screen (a "skipped" press).
- **Still unknown, and the likely last source of lag**: the speaker and
  microphone share one port, so every sound stops and restarts the mic
  (`pollInput`). The Speed check reports "Speaker begin/end" and "Mic
  end/start" times so a real watch can tell whether this matters. Don't
  change it until those numbers come back.

## The phone page (`m5-stopwatch/web/phone/index.html`)

Copy from `kids-puck/web/phone/index.html`:

1. **Busy and tick on buttons, and errors that stay** (Kids Puck update
   20): the `pressed` / `answered()` / `showError()` block and the click
   handler right after `send()`, plus the `.busy`, `.done` and `.err`
   styles. The button shows "..." until the watch answers, then a tick;
   no answer in 6 s says so; an error stays in that card until the next
   press.
2. **Fill every card on connect** (update 25): `loadAll()`. On the Party
   Puck that means asking for status and each list the cards show
   (birthdays, set times, timers, lock code, Bluetooth name) when it
   connects, so the page shows what the watch already has. The owner
   asked for this on the Kids Puck ("the website should load whatever
   settings were already there").
3. **The watch's version in the status line** (Kids Puck status `|ver=`
   and the page's version line, update 20): you can tell which update a
   watch has from the phone, and the page explains an "unknown command"
   as "This watch has an older update ... that cannot do this yet"
   (`watchVer` and `needs` in the Kids Puck page).
4. **Cards for the checks** (see "Checks built in" below): Speed check,
   Battery test (start it, read the result), Show the touch fix and Undo
   the touch fix. Copy the Kids Puck's cards ("Speed check", "Battery
   test", the touch fix buttons) and their reply handling; the Party Puck
   sends them as plain commands (no PIN).

The Party Puck page already has things the Kids Puck lacks (`sw.js` for
no-signal use, Add to Home screen); keep them.

## Already learned (don't rediscover)

- Bluetooth replies: notify each piece with its own copy, MTU - 3 bytes
  (done in Party Puck update 59; Kids Puck update 24 has the explanation).
- ESP Web Tools erases every watch without asking unless
  `new_install_prompt_erase` is `true` (done, 22 December 2026).
- Speaker and microphone share one I2S port, so a sound stops the mic and
  `pollInput` restarts it (both builds). Whether that switching causes lag
  on a real watch is still unmeasured: the Speed check is how to
  find out.
- `fx::TapDetector` fires when the finger touches down. For swipes, count
  a tap when the finger lifts (`App::clockSwipe`).
- Don't name anything `bit` in Arduino code (it's a macro).
- A static table of recipes or look-ups costs internal RAM; keep them in
  flash (`const` in the recipe) or as pattern members in PSRAM.
- The simulator very rarely crashes as it quits after a recording; the
  recording is already written.

## When done

Report to the owner in plain English what came over, what was left and
why, the storage for all four builds, and ask before pushing to `main`
(pushing to main publishes the install pages).
