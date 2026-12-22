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

## Firmware: what to bring over and where it is

Paths are under `kids-puck/firmware/` unless they say otherwise. "Tested"
means there is a unit test in `kids-puck/firmware/test/` to copy along.

| # | What | Why for the Party Puck | Copy from |
|---|---|---|---|
| 1 | **Built-in touch fix** | The owner's two watches measured nearly the same touch error. The Party Puck's `TouchFix.cpp` has no baseline, so every watch starts uncorrected until someone runs Touch check. | `src/app/TouchFix.cpp`: `kBaseline = {0.8483f, 27.47f, 0.8786f, 12.90f}` (watch only, `#ifdef ARDUINO`), `touchfix::baseline()`, and "Undo the touch fix" going back to it. The numbers are the average of puck 1 (0.8376, 29.03, 0.8709, 12.65) and puck 2 (0.8590, 25.90, 0.8862, 13.14). Kids Puck update 18 and 25 in its CLAUDE.md. Don't re-measure. |
| 2 | **Turns itself off when unused** | Battery. The Party Puck stays on until the battery dies. | `lib/fx_core/src/fx/autooff.h` (tested, `test/test_autooff`), `App::runAutoOff`, `drawAutoOff` and the dimming line in `App::runPower` (`src/app/App.cpp`), "offBy" 3 on the welcome. What keeps it on is listed in `runAutoOff`. For the Party Puck, also keep it on while a light show hears music (a pin on a dancer is always moving anyway, so it rarely fires at a show) and make the default "off" or long (ask the owner). Kids Puck update 27. |
| 3 | **Turn off and on with the top buttons** | The power button is hard to reach behind Justin's backer. | `App.cpp`: `kOffHold` (4 s), `drawTurningOff`, `offHeld_`, `kNoOffBeforeMs` (no turning off in the first 15 s), `bothUpSinceStart_`; `platform::powerOff()` in `src/platform/device/platform_device.cpp` (EXT1 wake on GPIO2 and GPIO1, the PM1 LED off, speaker, mic, IMU off). The Party Puck's both-buttons hold is the help call: the Kids Puck made help fire on release between 2 and 4 s and power off past 4 s (update 13), then removed help (update 14). Keep help and use the 2 to 4 s split. Kids Puck updates 13, 15, 16. Read update 15 first: an early version restarted every second; the guarded version is the one to copy. |
| 4 | **"Last restart" and "Last time: turned off by ..." on the welcome** | Finding out why a watch restarted without a computer. | The start-up block around `kOffByKey` in `App.cpp` (`"Last restart: "`, the "offBy" setting (1 both buttons, 2 Settings, 3 by itself). Party Puck already has `platform::resetReason()`. Kids Puck update 15. |
| 5 | **Quiet screens draw fewer frames** | Battery: the clock and menus redraw 60 times a second for nothing. | `Pattern::calmFrameMs()` (default 16) in `src/patterns/Pattern.h`; the `stillFor_` block near the end of `App::update` in `App.cpp`; Clock 50 ms, menus `kCalmFrameMs` 50 ms. Kids Puck update 19. |
| 6 | **Battery test** | The owner can measure what drains the battery. Real numbers already exist (below). | `fx/battest.h` (tested), `src/patterns/BatteryTestPattern.*`, `Pattern::brightnessOverride()`, `platform::batteryMilliVolts()` (device and sim), phone `battery` reply. Kids Puck update 19. Results from two real watches are in Kids Puck update 25: with the screen mostly dark, about 15 %/h with the radio off (both watches agreed), 2.5 to 3.8 h at full brightness. Use those; don't repeat the test unless something changes. |
| 7 | **Speed check** | Says whether lag is drawing or sound, from the watch, with no computer. | `fx/slow.h` (`noteSlow`, `slowLine`), the `noteSlow` calls in `App.cpp` and `Sound.cpp`, phone reply `speed=`. Kids Puck update 26. |
| 8 | **Sounds made on the second core** | Gizmoth's sounds are made in the frame that plays them. A long one freezes the screen. | `src/app/Sound.cpp` (`sound::play`, `prepare`, `service`), `platform::runInBackground` (device and sim). The Party Puck makes sound with `fx/chirp.h` and plays it with `platform::playSound`; keep chirp's sounds, borrow only the background making and the "play when ready" queue. Kids Puck updates 12 and 26. One change at a time (ground rules). |
| 9 | **Gizmoth pets meeting** (in the root CLAUDE.md's "not built yet") | Already built and tested on the Kids Puck as pet visits. | `fx/petlink.h` (tested, `test_petlink`: beacon, visits, bump, stickers, dance, sleep, sheep, play together), `Party`'s pet code, the "visits" part at the bottom of `src/patterns/DustyPattern.cpp` (`runVisits`, `visitTouch`, `placeForVisit`, `drawNest`, `drawOtherPet`). Simulator: `STOPWATCH_SIBLING`, `STOPWATCH_SIBLING_EVENTS`. Kids Puck updates 8, 9, 17, 20. Gizmoth's drawing differs (it is Dusty's grown-up original); drop the Paws, Lady, Timber and Woodies drawing. |
| 10 | **Gizmoth's daily "good morning"** | Cute, and small. | `wakeScene`/"wakeDay" block in `DustyPattern::render` (search "wakeScene"). Kids Puck update 27. |
| 11 | **Picture caching** | Anything drawn the same every frame (hearts, icons) can be drawn once into PSRAM and stamped. Made Valentine's 25 times faster. | `cachedHeart` in `src/patterns/holiday/HolidayArt.cpp` (10 PSRAM `M5Canvas` slots keyed by size and colour, black as see-through) and `dustyprops::pictureCached`. Use the same idea in any slow Party Puck show the speed log points at. |
| 12 | **Vibration** | The root CLAUDE.md says the owner is deciding. The Kids Puck already drives it. | `fx/buzz.h` (tested), `src/app/Buzz.*`, `platform::vibrate` (`M5.Power.setVibration`, strength 150 of 255). Kids Puck update 10. Only if the owner says yes; untested on a watch. |
| 13 | **Clock pages: digital clock and calendar** | Swipe from the clock. | `src/patterns/ClockPages.*` (`DigitalClockPattern`, `CalendarPattern`), `App::clockSwipe` and `swipeArmed_`, `drawClockDots`, the sim `W` swipe in `platform_sim.cpp`. The calendar marks holidays from `fx/holiday.h` (tested): bring that too, or drop the marks. Kids Puck update 27. Needs new Party Puck pattern numbers, a `crewPatternId()` row each, and the Clock group. |
| 14 | **Fish Tank** | A beat-reactive show that tips with the watch. | `fx/fishtank.h` (tested), `src/patterns/FishTankPattern.*`. Kids Puck updates 11 and 16 (the tipping was fixed in 16). New pattern number and crew row. |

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
4. **Cards for the firmware items above**, when they are built: Speed
   check (item 7), Battery test (item 6), Show the touch fix and Undo the
   touch fix (item 1), Turns itself off (item 2).

The Party Puck page already has things the Kids Puck lacks (`sw.js` for
no-signal use, Add to Home screen); keep them.

## Already learned (don't rediscover)

- Bluetooth replies: notify each piece with its own copy, MTU - 3 bytes
  (done in Party Puck update 59; Kids Puck update 24 has the explanation).
- ESP Web Tools erases every watch without asking unless
  `new_install_prompt_erase` is `true` (done, 22 December 2026).
- Speaker and microphone share one I2S port, so a sound stops the mic and
  `pollInput` restarts it (both builds). Whether that switching causes lag
  on a real watch is still unmeasured: the Speed check (item 7) is how to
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
