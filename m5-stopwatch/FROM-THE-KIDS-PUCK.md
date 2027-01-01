# Prompt: what the Party Puck can take from the Kids Puck

Paste everything below the line into a new Claude session on this repo
(branch from `main`). It lists what the Kids Puck (`kids-puck/`) has
built, measured or fixed since it was copied from the Party Puck at
update 31, and where the finished code is. **Copy from those files; do
not work things out again.** The numbers in it were measured on the
owner's real watches or in the simulator and are written down so nobody
measures them twice.

**Who keeps this file** (the owner, 23 December 2026: "I want you to be
able to update the from the kids file"): the Kids Puck's chat writes and
updates it, with every Kids Puck update. It is the one file outside
`kids-puck/` that chat may change. The Party Puck's chat reads it and
does not edit it.

**What the owner asked to be in it:**
- "add your fixes to the webpage and instructions to make the crash log
  accessible and all of the stuff accessible on the webpage for running
  diagnostics. I want that added to your text file so I can tell the
  party puck how to do it": see "Running diagnostics".
- "make sure all the edits we've done on here are on there for reference
  so party puck can harvest whatever is helpful": see "Every Kids Puck
  update, one line each" and "Everything the Kids Puck did in updates 28
  to 33".
- "make sure all of the crash report stuff is in there as well as
  whatever website fixes you made to allow it to read the puck": see
  "Crash reports: every piece" and "The phone page: what lets it read the
  puck".
- "The battery checker, tap calibrator and all of that should be built in
  so they can be run from the party builds": see "System checks".
- No guilt for kids (update 33) and "It's called a puck for my project
  not watch" (update 33): ask the owner whether the Party Puck follows
  them too.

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

## Already done and pushed (don't redo)

On `main` as of 23 December 2026 (and Kids Puck updates 28 to 31):

- **Party Puck update 59**: Bluetooth replies to the phone are sent whole
  (`phoneWrite` in `src/platform/device/platform_device_party.cpp`: each
  piece notified with its own copy, MTU - 3 bytes up to 180, retried every
  5 ms up to 0.5 s). Changelog, both guides' page 2, `Version.h` and the
  `CLAUDE-*.md` files are done for it. The next Party Puck update is **60**.
- **Install pages ask before erasing**: all five install lists have
  `new_install_prompt_erase: true` (checked live on GitHub Pages). Leave
  "Erase device" unticked to keep a watch's settings.
- **Kids Puck update 27** (bedtime routine, clock pages, buttons, code on
  the clock, faster Valentine's, dim screen lock): Kids Puck only, for
  reference.

On the work branch `claude/admiring-dijkstra-1d3mux` (not yet on `main`;
`git fetch origin claude/admiring-dijkstra-1d3mux` and read with `git show
FETCH_HEAD:<path>`):

- **This prompt** (`m5-stopwatch/FROM-THE-KIDS-PUCK.md`).
- **Party Puck update 61** (on `main`) already took table items 1, 2 and 3
  below: the built-in touch fix, top buttons to sleep and "Last restart".
  Skip them.
- **Party Puck update 65** (on `main`) took Kids Puck update 29: the Watch
  log, the phone's Show, Download and Forget, `STOPWATCH_CRASH`, the sleep
  fix, and buzzes. **Still to take from the Kids Puck**, all in the
  sections below: the second trail copy in ordinary memory (`ramTrail`,
  update 31, because the first real report had an empty trail); the
  background task at idle priority and `wsin()` (update 31, the watchdog
  crash: needed as soon as anything is made in the background); the Speed
  page in the log and the Speed check row (31); the phone's **Copy**
  button and `freshLog` (Download and Copy read a fresh log and speed
  check first) (31); the "Checking the puck" card (33); the `needs` table
  that explains "unknown command" from an older update (20, 31); a
  `coredump` partition check.
- **Kids Puck update 28: Settings grouped by topic**, the same idea as the
  layout below, already built and working in the Kids Puck simulator.
  **Copy its structure** rather than designing one: `SettingItem`,
  `SettingPage`, the `kPages` table (title, the row's second line, colour,
  items), `pagesFit()` static_assert, `rowOf()`, and the rewritten
  `App::fillSettings`, `menuPicked` and `menuBack` (one `kSettings` menu
  kind with `settingsPage_` saying which page; a row whose item is
  `kItPage + n` opens page n; hold A goes back to the row you came from),
  all in `kids-puck/firmware/src/app/App.cpp`, plus `settingsPage_` in
  `App.h`. The Party Puck has more pages and its own rows (Beat, Gizmoth,
  Molly's and TAP's), but the mechanism is the same. The Kids Puck's
  pages are Screen, Sound, Pet, Safety, Battery and power, Connections,
  Extras, System checks; it deliberately has **no crew page** (the owner
  doesn't want crew things on the kids' watches), so don't copy that
  omission: the Party Puck keeps its Crew page.

## Every Kids Puck update, one line each

The full notes are in `kids-puck/CLAUDE.md` (a section per update) and
`kids-puck/CHANGELOG.md`.

| Update | What changed |
|---|---|
| 1 | The Kids Puck begins as a copy of Party Puck update 31: sound made from scratch (`fx/sound.h`), a kids' Dusty. |
| 2 | Bigger Dusty, four always-showing colour-coded care buttons, the loading page. |
| 3 | Pictures for food, water, play and bed (`DustyProps`); a grown-ups page. |
| 4 | Parental controls (`fx/parental.h`, phone page), picture home menu, Learn games, kids' clock face, bottle and diaper. |
| 5 | The pet grows up over two weeks; tricks, games, milestones, a surprise a day, a memory book (`fx/dustylife.h`). |
| 6 | Easier taps on the real watch (`fx/touchfix.h` smoothing), Touch check, Banana off. |
| 7 | Settings code 1983, Sleepy Sheep, Flashlight bubble, Hot Dog off. |
| 8 | Pet visits between two pucks (`fx/petlink.h`); the Party Puck's radio fixes. |
| 9 | Dance, goodnight and sheep together; rested pets nap. |
| 10 | Gentle buzzes (`fx/buzz.h`), side socket power off. |
| 11 | Brush Teeth, Fish Tank, battery on the clock. |
| 12 | Kids-only clean-up, speed (picture cache, 2 x 2 fur), six Party Puck shows, name on the clock, Turn off. |
| 13 | Top-button power, fast charge, backgrounds and colours, bedtime, naming the pet. |
| 14 | No help button. |
| 15 | Restart rescue ("Last restart" on the start screen), child's name from the phone. |
| 16 | Paws (Artemis's pet, rigged pictures), level water in Fish Tank, "yes" sounds, LED off asleep. |
| 17 | Play together on visits, disco party, egg swipes, 16 kids' backgrounds. |
| 18 | Read a puck's touch fix from the phone, built-in touch fix. |
| 19 | Radio only when needed, calm screens at 20 frames a second, Battery test. |
| 20 | Lady (Bjorn's pet), roomier visits, two meows, phone page errors and busy ticks. |
| 21 | Timber (the family dog), stylized Lady, woof, ruff, howl. |
| 22 | Woodies (the family cat), Paws packed smaller, backgrounds trimmed. |
| 23 | Holidays and Countdown apps, birthdays and countdown dates, the time in words. |
| 24 | Phone replies sent whole (the fix the Party Puck took as its update 59). |
| 25 | Both pucks' touch fixes averaged in, first real battery numbers, phone page fills every card on connect. |
| 26 | Rug and box reveals, "name your pet?" question, sounds made on the second core, Speed check. |
| 27 | Bedtime routine, clock pages, turns itself off when unused, good morning scene, code on the clock, faster Valentine's. |
| 28 to 45 | In the table below. |

## Everything the Kids Puck did in updates 28 to 45 (for reference)

Kids Puck updates 28 to 31 are on `main` (published 23 December 2026);
32 and 33 are on the work branch until the owner says publish. Each has a
full section in `kids-puck/CLAUDE.md` and an entry in
`kids-puck/CHANGELOG.md`. Take what helps; paths are under
`kids-puck/firmware/` unless they say otherwise.

| Kids Puck update | What | Where the code is | Worth it for the Party Puck? |
|---|---|---|---|
| 28 | Settings grouped by topic (`kPages` table) | `src/app/App.cpp`, `settingsPage_` in `App.h` | Already copied (Party Puck update 60). |
| 28 | Updates page made from the changelog | `kids-puck/tools/make-updates-page.py`, the website job step "Make the Kids Puck's Updates page" | The Party Puck has its own already. |
| 29 | **Watch log**: a trail of the last 24 events that survives a crash, plus the crash dump's summary, saved as "crashLog" after a crash, freeze or brownout | `lib/fx_core/src/fx/trail.h` (tested, `test_trail`), `platform::trail()`, `lastTrail()`, `crashDump()` in `src/platform/device/platform_device.cpp`, the save in `App::beginWelcome`, `src/patterns/WatchLogPattern.*` | **Yes, first.** It is how the update 30 crash was found and fixed. See "Running diagnostics" below. |
| 29 | Speaker stays on 600 ms between sounds instead of switching back to the mic each time | `serviceSpeaker`, `kSpeakerLingerMs` in `platform_device.cpp`; `soundStop` only stops | Maybe: one sound change per update, owner tries it. |
| 29 | Turning off: waits at most 3 s for the buttons to be let go, keeps the RTC power domain on so the wake buttons' pull-ups hold | `sleepUntilButton` in `platform_device.cpp` | Yes if the Party Puck's top-button sleep misbehaves. |
| 30 | **One big program area**: 13.9 MB app, 2 MB spare, settings area (NVS) and otadata exactly where they were, so installs keep settings | `partitions-kids.csv`, `board_build.partitions` in `platformio.ini` | **Yes** when Flash nears full (the Party Puck is at 68% in Molly's edition). Keep nvs at 0x9000 0x5000 and otadata at 0xE000 0x2000 or every watch loses its settings. Kids Puck went from 83.0% to 37.4%. |
| 31 | **The watchdog crash**: sounds made in the background at priority 1 on core 0 starved the idle task, the task watchdog fired after 5 s ("froze (watchdog)") | `runInBackground` in `platform_device.cpp` now uses `tskIDLE_PRIORITY` | **Yes**, the moment the Party Puck makes anything in the background (item 7 above). Without it a long sound freezes the watch. |
| 31 | Faster sound maths: angles wrapped to 0..2 pi before `std::sin` (the watch's sinf gets very slow on big angles) | `wsin()` in `lib/fx_core/src/fx/sound.cpp` | Check `fx/chirp.h`: if it calls `std::sin` on a growing phase, wrap it the same way. |
| 31 | Watch log trail kept twice (RTC memory and normal noinit RAM), RAM copy read first | `rtcTrail`, `ramTrail` in `platform_device.cpp` | Yes, with the Watch log. Costs 1 KB of fast RAM. |
| 31 | **System checks page**: version, Watch log, Speed check, battery now, Battery test, Touch check, About in one place | `kItVersion`, `kItWatchLog`, `kItSpeed` in `App.cpp`'s `kPages`; `WatchLogPattern::openOn(page)` | **Yes** (the owner asked for checks in one place). |
| 31 | Speed page on the watch (slowest frame, drawing, sound making, speaker and mic switching) | page 2 of `WatchLogPattern`, `fx::slowStats()` in `fx/slow.h` | Yes, with item 6 above. |
| 31 | Phone page: Watch log card with Show, Download, Copy, Forget | `kids-puck/web/phone/index.html`: `freshLog`, `logThen`, `saveLog`, the Copy handler | **Yes.** See below. |
| 32 | Written time with a capital on each word ("Six Forty-Five") | `timeInWords` in `fx/learn.cpp` | Only if the Party Puck's clock spells the time. |
| 33 | **No guilt** (the owner's rule for the kids): the pet never sulks, pleads, says it missed you or asks you to stay; time away never leaves it in need; no buzz when a need runs low | `critterFeral` in `fx/critter.cpp` always false, the line lists there, the floor of 0.45 in `DustyPattern::begin`, `(void)newlyLow` | Ask the owner: Gizmoth's "feral" sulking is a deliberate grown-up joke, but they may want the same rule. |
| 33 | Phone page: "Checking the puck" card saying which check to use for what | `kids-puck/web/phone/index.html` | Yes, with the cards below. |
| 34 | **Kind Words** (the owner asked for "confidence and self love building", with pictures): 52 lines, each with its own moving picture and **the owner's own recorded voice**, "My turn" cards with a star to tap, four lines each for Artemis and Bjorn by the child's name; no scores or streaks | `fx/kindwords.*` (lines, shuffled deck, tested), `src/patterns/kind/` (`KindWordsPattern`, `KindPictures`, `KindVoice.cpp`), pattern 114, home bubble "Kind Words" (sun) | The way to **play a real recording**, if the Party Puck ever wants one: `fx/adpcm.*` (IMA ADPCM, 4 bits a sample, tested), `sound::playVoice` in `src/app/Sound.cpp` (unpacks into its own PSRAM buffer, then `platform::soundPlay`), `kids-puck/tools/voice_to_header.py` (ffmpeg, loudness evened, packed into a .cpp). 52 clips of about 1.6 s are 854 KB. The lines themselves are for the kids. |
| 35 | The clock's time in words drawn over the hands, edged in black: on the hour the minute hand hid the apostrophe of "O'Clock" | `ClockPattern.cpp` (`wordsOnTop`) | Only if the Party Puck's clock puts words under its hands. |
| 36 | **Quick button presses never lost**: A and B checked every 5 ms by a timer with a small debounce, every press counted, a press that came and went between two frames reported for one frame (before, the buttons were read once a frame, so a quick double press on a slow screen was missed) | `watchPresses`, `buttonNow` in `platform_device.cpp`; `fx/presslatch.h` (tested) | **Yes**, if double presses or quick clicks are ever missed on slow shows. Also: a double press of A goes back a level in menus (`aPending_` in `App.cpp`'s Menu case). The child's own Settings page with the code only for Grown-ups is a kids' thing. |
| 37 | **Bedtime in each pet's pictures, Lady's new poses**: four new bedtime sheets (bath, toothbrush, towel, story, yawn, asleep) and four more stylized Lady sheets cut by one tool; each sheet scaled so its plain sit is as tall as the pet's own sitting picture, so every pose comes out the same size; a towel step and a book moment added; a one-frame glitch at the story's start fixed (the step was advanced twice in one frame) | `tools/pet_sprites.py` (`cell_box` finds each drawing in a 3 x 2 sheet, even past its cell; `bed_config`), `src/patterns/bed/BedSprites.*`, `routinePose`/`drawBedPose` in `RoutinePaint.inc`, `ladySprite` in `LadyPaint.inc` | Only the idea: scaling every pose sheet by its sitting picture keeps a pet's size steady (useful for Gizmoth's props or any picture sheet). The pictures are the kids' pets, so no. |
| 38 | **Clock pages over a picture background drew over the last frame** (they skip filling the screen when a picture is chosen, but App drew the picture only behind the Clock); the clock hid the name and battery until the time was set; the log says once per start whether the clock chip kept the time | `App.cpp` (`drawBackdrop` for 110, 111), `ClockPattern.cpp` (`drawWhoAndBattery`), `clockNow` in `platform_device_party.cpp` | **Check**: any Party Puck screen that skips `fillScreen` when `theme.painted` needs App to draw the background behind it, or it shows leftovers. The clock-chip log line is worth having. |
| 39 | **The radio in the Puck log**: radio on/off/would not start, the first packet heard and its strength, friend close or gone, and once a minute sent/heard counts, signal, and send refusals, dropped and unreadable packets and the channel when any is off | `Party::logRadio`, `platform::crewStats` (counts in `platform_device_party.cpp`) | **Worth copying** for the crew radio: when two pucks don't see each other, one log from each says whether it's sending, receiving or distance. Keep it to one line a minute; the trail holds 24. |
| 40 | **Fire** for Bjorn: a candle and a lighter, the flame pointing up against gravity all the way round (upside down too) like the Fish Tank's water, tap to blow out (smoke) and tap to light (match or sparks), lit and dark bodies painted once and mixed | `fx/flame.h` (`FlameTilt`, tested), `patterns/fire/FirePattern`, sounds `Puff` and `Flick` | **Idea only**: `FlameTilt` is a better flame lean than `fx::Sway` (which stops at 0.9 rad); the Party Puck's Lighter app (50) and Candle could use it. Kids' look and taps are the Kids Puck's own. |
| Phone page (25 Dec) | **Connecting tries again**: "GATT Server is disconnected. Cannot retrieve services" on Windows Chrome; `connect()` now retries up to 5 times and says to close the page on other phones or remove the puck from Windows Bluetooth | `web/phone/index.html` (`connect`) | **Worth copying**: the Party Puck's phone page has the same one-shot connect. |
| 41 | Faster fire (painted once on the second core, glow table, one-multiply colour mix, per-frame flame tables), A twice works on slow screens (window paused while A is down; 0.45 s), hold A out of button-capturing apps, the code off the child's Settings, the clock's seconds dot no longer jumps back | `App.cpp` (A double press), `platform_device.cpp` (`runInBackground` passes each job with its task), `ClockPattern.cpp` (seconds counted from the second's change) | **Worth copying**: the `runInBackground` shared-slot race and the seconds dot (`timeMs % 1000` out of phase with the clock) look the same in the Party Puck. |
| 42 | 21 more Kind Words in Molly's voice (73 in all), three new pictures (sun, universe, island), clips up to 12 s | `fx/kindwords.cpp`, `voice/kind-words/53-73`, `KindPictures.cpp` | Kids only. |
| 43 | **Off at 3% to keep the time**: the StopWatch's clock chip has only a 10 uF capacitor as backup, so a flat battery loses the time. At 3% or less for 20 s, not charging, a 10 s "Charge me!" picture, then off; plugging in stops it; switch on by default | `fx/lowbatt.h` (tested), `App::runLowBattery`/`drawLowBattery`, key "lowOff" | **Worth considering**: Party Pucks lose the time the same way. Untested on a puck. |
| 44 | **New Year from the Party Puck, for kids**: update 72's cork pop and pictures copied, without the champagne glasses (still and toast animation) or the kiss (a hug turn instead). Also: the holiday "Happy New Year!" pop-up no longer covers the pop | `NewYearArt.h` without `kStill0`/`kGrid1_*`, `hugs()`, `Party` skips the New Year pop-up when the countdown is on | Nothing to take back: it came from the Party Puck, which has no holiday pop-up. |
| 45 | **The New Year pictures sheared on a real puck** (the owner's test before midnight): M5GFX's StopWatch panel is 480 x 480, so the canvas is 480 wide on a puck but 466 in the simulator, and `NewYearScenes.cpp` walked the canvas with a 466 row length, so every picture slanted into stripes (only the text was right). Fixed by copying into a 466 square centred in the canvas, row length `c.width()` | `NewYearScenes.cpp`: `at(c)`, `gW`; checked with the simulator's `kPanelSize` at 480 | **Urgent for the Party Puck**: its update 72 `NewYearScenes.cpp` is the same code, so its champagne pop and pictures will shear on every Party Puck tonight. Its update 66 Nutcracker and any other code using 466 as the canvas row length may too. |

## Running diagnostics (the owner wants this on the Party Puck too)

The owner, 23 December 2026: "It's called a puck for my project not
watch." The Kids Puck now says puck everywhere people read (Puck log,
This puck has, Checking the puck); ask the owner whether the Party Puck
should too.

What the owner does today on the Kids Puck, and what the Party Puck
should offer the same way (no PIN on the Party Puck: plain commands).

**On the watch**: Settings, System checks:
- "This puck has" shows the update number (check it first: a watch on
  an older update answers new commands with "unknown command").
- Puck log (was "Watch log"): tap to go through Now (what it has done since it started),
  Last crash (the saved crash: why, the dump's task and addresses, and the
  trail before it), and Speed (slowest moments).
- Speed check opens the same screen on its Speed page.
- Battery now, Battery test, Touch check.

**On the phone page** (connect over Bluetooth first):
1. Watch log card, **Show**: sends `speed`, then `log`; the watch answers
   `crashlog=<saved crash>` and `trail=<now>|ver=<update>|up=<seconds>`,
   and the page shows them with the speed lines.
2. **Download**: saves `kids-puck-log-<date>.txt` (on the Party Puck use
   its own name) with the crash, the trail and the speed check.
3. **Copy**: copies the same text (`navigator.clipboard`); where a phone
   doesn't allow it, the page says to press and hold the log text. Bluefy
   on iPhone can't always download, so Copy is the reliable one.
4. **Forget the crash** (`log clear`): clears the saved crash once dealt
   with.
5. Speed check card, Battery test card (start on the watch, read here),
   Touch card (Show the touch fix, Undo).
6. The "Checking the puck" card lists which of these to use for a
   crash, slowness, the battery and taps.

**Reading a crash** (for the session that gets the log): the `dump=` line
has `task`, `pc` and `calls` addresses. Build the exact commit of the
log's `ver=` (a `git worktree` of it works), then
`xtensa-esp32s3-elf-addr2line -pfiaC -e .pio/build/<env>/firmware.elf
<addresses>`. The Kids Puck's crash decoded to `sinf` in a sound being made
in the background, which is how the priority fix was found.

What to copy, in order: `fx/trail.h` and its test; `platform::trail`,
`lastTrail`, `crashDump` and the two noinit trail copies; the coredump
partition (the Party Puck's `default_16MB.csv` already has one, check it);
the "crashLog" save in `App::beginWelcome`; `WatchLogPattern`; the
System checks rows; the phone `log`, `log clear` and `speed` commands in
`fx/command.h`; the phone page's Watch log card and "Checking the puck"
card. Log on events, not every frame, and keep the buffers in PSRAM
(static ones cost the Kids Puck 3.4% of RAM).

## Crash reports: every piece, and where it is

Everything below is in `kids-puck/firmware/` and has run on the owner's
real pucks (it caught the update 30 crash). Copy it as a set.

**1. Why it restarted** (`platform::resetReason()` in
`src/platform/device/platform_device.cpp`): `esp_reset_reason()` in words:
"power on", "restart", "crash" (panic), "froze (watchdog)" (task, interrupt
or other watchdog), "low power (brownout)", "woke from sleep", "USB reset",
"unknown". `App::beginWelcome` shows it on the start screen as "Last
restart: ..." (orange for crash, froze or low power) and adds
`start: <reason>` to the trail.

**2. The trail** (`lib/fx_core/src/fx/trail.h` and `.cpp`, tested in
`test/test_trail`): 24 lines of up to 36 characters, each with its time in
ms, oldest dropped first, a magic number (`kTrailMagic`, "KPT1") so a garbage copy after
power-off is ignored (`trailValid`), and a start counter (`boots`). Functions:
`trailAdd`, `trailClear`, `trailFormat` (lines as `seconds text;...`).
- On the puck it is kept **twice**, every line written to both:
  `RTC_NOINIT_ATTR fx::Trail rtcTrail` and `__NOINIT_ATTR fx::Trail
  ramTrail` (the first crash report came back with an empty trail, so the
  second copy, in ordinary memory a restart leaves alone, was added;
  1 KB of fast RAM). Both survive a crash or watchdog restart, not a
  power-off.
- `startTrail()` runs once, on first use: reads the RAM copy if valid and
  not empty, else the RTC copy, into a PSRAM string (`lastTrail()`), then
  clears both for this run. `platform::begin` calls `lastTrail()` first
  thing so nothing new is added before it is read.
- `platform::trail(fmt, ...)` adds a line (main core only, on events,
  never every frame). `trailNow()` formats this run's trail.
- What the Kids Puck logs (search `platform::trail(`, 20 calls): `start:
  <reason>`; `open <pattern>` (and "(auto)" when not by hand); `long frame
  <ms>`; every 20 s `ok, <n> KB fast free` (a heartbeat: the last "ok"
  shows roughly when it died, and falling memory shows a leak); `sound <n>
  x<pitch>` and `make sound <n> x<pitch>` (pitch x 1000); `speaker on`,
  `speaker off`, `mic off`, `mic on`; `bath pop <n>`; the turn-off steps
  (`both buttons: off when let go`, `turning off (buttons)`, `off: start`,
  `off: speaker`, `off: mic`, `off: motion`, `off: power chip`, `off:
  buttons a b after ms`, `off: sleeping`). For the Party Puck add show
  changes, crew and phone events, and Gizmoth's actions in the same way.

**3. The crash dump** (`crashDump()`, same file): the ESP32's own crash
record in the `coredump` partition (ELF format; the Arduino ESP32 core
writes it on a crash by default, nothing to switch on). At start,
`esp_core_dump_image_check()`, then `esp_core_dump_get_summary()` gives
the task name, pc, exception cause and address, and up to 16 return
addresses, written as `task <name> pc <hex> cause <n> addr <hex> calls
<hex> ...` (" (cut)" if the stack was corrupted). Then
`esp_core_dump_image_erase()`, so each crash shows once. The summary is
malloc'd briefly in normal RAM and freed. **Needs a `coredump` partition**:
the Kids Puck's is `coredump, data, coredump, 0xFF0000, 0x10000` in
`partitions-kids.csv`; check the Party Puck's table has one before relying
on it.

**4. Saving the report** (`App::beginWelcome` in `src/app/App.cpp`): if
the reason is crash, froze or low power, or a dump was found, it counts
"crashes" (a saved number) and saves text "crashLog"
(`WatchLogPattern::kCrashKey`) as `ver=<update>|why=<reason>|crashes so
far=<n>|dump=<summary or none>|before it:;<the last run's trail>`, in a
2300-byte PSRAM buffer, and shows "Saved: Settings, System checks, Puck
log". Only the newest crash is kept. It is in normal settings storage, so
it survives power-off and installs that don't erase.

**5. On the puck** (`src/patterns/WatchLogPattern.*`, pattern 113, crew
36): three pages, tap for the next, drag to scroll: Now (this run's
trail), Last crash (the saved report, or "No crash saved"), Speed
(`fx::slowStats()`). `WatchLogPattern::openOn(page)` picks the page the
next open shows (System checks' Speed check row opens page 2). The
System checks row says "A crash is saved - tap to read" when there is one.

**6. To the phone** (`src/app/Parental.cpp`, the `log` and `speed`
commands; the Party Puck would take them as plain commands in
`fx/command.h`, no PIN):
- `log` answers two lines: `parental crashlog=<saved report or empty>`,
  then `parental trail=<this run's trail>|ver=<update>|up=<seconds since
  start>` (2600-byte PSRAM buffers, kept).
- `log clear` empties the saved report and answers `parental crashlog=`.
- `speed` answers `parental speed=<name>:<worst>/<newest>/<times over
  50 ms>,...` for frame, draw, make, spkOn, spkOff, micOff, micOn.
- Long lines only arrive whole because of the Bluetooth fix (Party Puck
  update 59).

**7. Reading a crash**: build the exact commit the log's `ver=` names (a
`git worktree add` of it), then `xtensa-esp32s3-elf-addr2line -pfiaC -e
.pio/build/<env>/firmware.elf <pc> <calls...>`. The toolchain is in
`~/.platformio/packages/toolchain-xtensa-esp-elf/bin/`.

**8. In the simulator**: `STOPWATCH_CRASH=<dump text>` pretends the last
run crashed, to check the screens and the phone page (screenshots don't
keep settings, so the saved report only shows in a normal run).

## The phone page: what lets it read the puck

All in `kids-puck/web/phone/index.html` (and the puck side where named).
Each one fixed a real "the page can't read the puck" problem.

1. **Replies arrive whole** (Kids Puck update 24, already the Party
   Puck's update 59): on the puck, `phoneWrite` notifies each piece with
   its own copy (`notify(data, n)`), pieces of MTU - 3 up to 180 bytes,
   retried every 5 ms up to 0.5 s when Bluetooth's buffers are full.
   Before it, a long reply collapsed into a few pieces and the page said
   "No answer from the watch".
2. **Joining pieces into lines**: the page adds every notification to
   `incoming` and cuts it at each newline (the `characteristicvaluechanged`
   handler in `connect()`), so a 2 KB log line read in many pieces is
   handled once, whole. Sending goes the other way in 20-byte writes
   through one queue (`send()`), so two buttons pressed quickly can't mix
   their bytes.
3. **Read everything on connect** (update 25): `loadAll()` asks for
   status and each list as soon as it connects (and again on Use PIN), so
   every card shows what the puck already has.
4. **Which update the puck has** (update 20): the status line ends
   `|ver=<n>`; the page keeps it (`watchVer`) and shows "This puck has
   Kids Puck update N". `needs` lists the update each button needs
   (`logShow: 29`, `speedShow: 26`, ...); when the puck answers "Unknown
   command" to one, the page says the puck has an older update and to
   install the latest, instead of a bare error. (This is what explained
   the owner's "unknown parent command": that puck was on an older update.)
5. **Busy, tick and errors that stay** (update 20): `pressed`,
   `answered()`, `showError()`: a button shows "..." until the puck
   answers, then a tick; no answer in 6 s says so; an error stays in that
   card until the next press.
6. **Wrong PIN explained** (update 25, Kids Puck only, the Party Puck has
   no PIN).
7. **Puck log card** (updates 29 and 31): **Show** sends `log`; the
   `parental crashlog=` and `parental trail=` handlers fill `watchLog` and
   `showLog()` writes it as readable text (`logText()`: date, version and
   time since start, the last crash with its parts on separate lines,
   this run's trail, the speed check). **Download** and **Copy** call
   `freshLog(then)`: send `speed`, then `log` 300 ms later, and run `then`
   when the trail line arrives (`logThen`), so the file is never stale.
   Download makes `kids-puck-log-<date-time>.txt` with a Blob link;
   Copy uses `navigator.clipboard.writeText`, and if the browser refuses
   (Bluefy on iPhone sometimes) says to press and hold the log text.
   **Forget the crash** asks first, then sends `log clear`.
8. **Speed check card**: turns the `parental speed=` line into plain
   words (Slowest screen, Slowest drawing, Making a sound, Speaker on and
   off, Microphone off and back on).
9. **"Checking the puck" card** (update 33): which card to use for a
   crash, slowness, battery, touch, and where to see the update.
10. **Install pages ask before erasing** (`new_install_prompt_erase:
    true`, already on the Party Puck): leave "Erase device" unticked and
    the saved crash report and settings survive an install.

## Ground rules

- **Two separate projects** (the owner, 22 December 2026: "Those are 2
  separate projects I don't want mixed. Sometimes peeked at for ideas but
  no co-work."). The Kids Puck has its own session
  (the one that wrote this prompt), which works only in `kids-puck/` and
  never changes `m5-stopwatch/`. You are the Party Puck's session: work
  only in `m5-stopwatch/`. You
  may read the Kids Puck for ideas and, with the owner's yes, copy code
  from it; never send work, fixes or suggestions into it yourself.
- **Never change anything in `kids-puck/`.** Copy files or functions
  into `m5-stopwatch/firmware/`; the two stay independent (root
  CLAUDE.md, "kids-puck").
- **Ask the owner which items to do before starting** (list them with
  one line each, using the table below). Then do them one update at a
  time, a few items per update, each with the full update records the
  root CLAUDE.md lists (changelog, guide page 2 of both guides,
  `Version.h`, the four `CLAUDE-*.md` files, storage for all four
  builds).
- Every new behaviour gets an on/off switch on its topic's Settings page
  (see "Settings: the new layout"; the owner's rule for the Party Puck). Where the Kids Puck puts a setting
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

## The Party Puck's look comes first

The owner: the Party Puck is worn pinned on, "continuously showing whatever
screen you put it on as like a living accessory", so it must be smooth
but never "tiling out or slowing down or looking off". The Kids Puck is
a toy looked at up close for a few seconds at a time; the Party Puck is
jewellery that runs all night. Speed-ups that were fine on the Kids Puck
can be wrong here. So:

- **A speed-up that changes the look is not a speed-up.** For every
  change to a light show, record the same seconds before and after
  (`tools/record-gif.sh` at full size, plus a full-size still from
  `tools/shot.sh` of a busy frame) and compare them side by side. Any
  visible blocks, steps, banding, flicker, colour shift or stutter: undo
  it. Show the owner the before-and-after GIF and ask before keeping it.
- **2 x 2 squares**: never on a light show or Living Art painting that
  isn't already that way. The Kids Puck used them on a furry pet, where
  soft fur hides the blocks. Sharp edges, thin lines, text, photos
  (`ArtRecipe::sharp`) and slow gradients show the steps on this screen.
  Where the Party Puck already uses them (Living Art since update 31,
  Holly since 54) leave them as they are.
- **Fewer frames when nobody touches it**: only for screens where nothing
  moves on its own between seconds (menus, Settings, the plain clock
  face). **Never for a light show or anything animated**, even when
  nobody is touching the watch: that is the normal state at a show.
  Light shows stay at the full frame rate. If the Clock has moving parts
  (Easter eggs, the seconds), check it doesn't step.
- **Drawn-once pictures** must come out pixel for pixel the same as
  drawing them live. The Kids Puck's `cachedHeart` rounds the heart's
  size to steps of 3 or 4 px to reuse its slots; a heart that swells on
  the beat would then grow in visible jumps. Only cache things that keep
  one size (or cache each size exactly), never anything that eases,
  pulses or turns smoothly.
- **Palette sprites** (255 colours a picture) band on glows and soft
  gradients. Keep JPEG paintings for Living Art; palette sprites only
  for flat or cartoon pictures.
- **Sounds in the background** don't change the look; they remove a
  freeze. That one is safe for the look (but see the sound rules above).
- **Slow to open beats ugly while running**: a show that takes a moment
  to open but then runs smoothly is fine; a show that stutters while
  worn is not. Spend effort on the frame rate while running first.
- Check frame rate on the watch where possible: the USB log prints frames
  a second every 5 s, and the Speed check (below) reports the slowest
  frames. The simulator's numbers are far faster than the watch's.

## Settings: the new layout (do this first, in its own update)

Why: Settings has grown one row at a time into 17 rows, and **Features is
full**: in Molly's edition it has 24 switches, `MenuScreen::kMaxItems`, so
not one more switch fits (her `kFeatBell` filled it). Every item in this
prompt needs a switch or a row. Switches are also hard to find in one
long list. So, before adding anything, regroup Settings by topic, each
page holding its own switches, and drop the single Features page.

The settings themselves don't change: same saved keys ("fNewYr",
"beatSens", ...), same `Party::setFeature` calls, same phone commands,
same defaults. Only where each row is shown moves. The submenu machinery
already exists (`MenuKind` `kBeatMenu`, `kPetMenu`, hold A goes back one
level); add a `MenuKind` per page the same way.

**Settings** (top level, 10 rows, in this order):

| Row | Opens | What's in it |
|---|---|---|
| Brightness | the brightness screen, as now | |
| Screen | page | Theme, Background, Colours (Molly only), Clock 12/24-hour, Name on clock, Start with, Show in menu (its page as now); later: Clock pages (item 12) |
| Sound and beat | page | Beat sensitivity, Deep bass mic, Keep time (today's Beat page, moved in), Pet sounds, Meditation bell (Molly only), Ear warnings; later: Vibration (item 11) |
| Crew | page | Silent (no pop-ups or cues), Crew sync, Crew messages, Swarm cues, Follow the leader, DJ booth, Seasonal/Rampage cues (`PUCK_CUES_WORD`), New Year countdown; later: Gizmoth visits (item 8) |
| Safety | page | Help button, Fall alert, Lost screen, Lost lock, Party mode auto-lock, Water reminder |
| Battery and power | page | Battery (the battery timer line, as today's Battery row), Battery saver, Fast charge, Port power, Turn off; later: Top buttons turn off (item 2) |
| Connections | page | Bluetooth, Wi-Fi |
| Gizmoth | page | Stage, Fill up, New egg (as now) |
| Extras | page | Easter eggs, Flashlight shortcut, Mistletoe, Spicy dares (every full build: TAP's Seasonal group has Mistletoe and the dares too) |
| System checks | page | Touch check, Battery test, Speed check, About (with "Last restart" and "Last time: turned off by" from item 3) |

Notes for whoever builds it:

- Brightness stays first: it's the one people change at a show. System checks
  go last, as the owner asked for Settings last in update 52.
- Each page's first line can say what it's for in a few words, like the
  rows' second lines today.
- Count each page against the 24-row limit and add a `static_assert` per
  page as Features has now. Molly's Sound and beat page is the fullest
  (7); none comes near 24, so every page has room to grow.
- TAP: keep its words (`PUCK_CUES_WORD`, "watch"), no Boise rows.
- After moving rows, check every phone command still lands on the right
  setting (they don't go through the menu, so they should), and that a
  watch updated from 59 keeps every switch as it was (the keys are
  unchanged, so it should; check it in the simulator with a few
  `STOPWATCH_SETTING_<key>=<n>`).
- Update `STOPWATCH_SCREEN=settings` previews and the guides' Settings
  pages and pictures (both guides; `guide-source/README.md`), and record a
  GIF of a walk through every page for the owner before publishing.
- Each new item from the table below goes onto its page as written above,
  not onto a new list.

## System checks, built into every full build (the owner wants these)

The owner: "The battery checker, tap calibrator and all of that should be
built in so they can be run from the party builds. I want them to be
available options." So in the **B14 friend build, Molly's edition and
TAP** (not the visualizers build, which has no Settings), they go in the
**System checks** page of the new Settings layout (next section):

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
| 4 | **Quiet screens draw fewer frames** | Battery: menus and Settings redraw 60 times a second for nothing. Never light shows (see "The Party Puck's look comes first"). | `Pattern::calmFrameMs()` (default 16) in `src/patterns/Pattern.h`; the `stillFor_` block near the end of `App::update` in `App.cpp`; Kids Puck: Clock 50 ms, menus `kCalmFrameMs` 50 ms (update 19). Party Puck: menus and Settings only; leave every show and the Clock at full speed unless the owner agrees after a before-and-after GIF. |
| 5 | **Battery test** | The owner can measure what drains the battery. Real numbers already exist (below). | `fx/battest.h` (tested), `src/patterns/BatteryTestPattern.*`, `Pattern::brightnessOverride()`, `platform::batteryMilliVolts()` (device and sim), phone `battery` reply. Kids Puck update 19. Results from two real watches are in Kids Puck update 25: with the screen mostly dark, about 15 %/h with the radio off (both watches agreed), 2.5 to 3.8 h at full brightness. Use those; don't repeat the test unless something changes. |
| 6 | **Speed check** | Says whether lag is drawing or sound, from the watch, with no computer. | `fx/slow.h` (`noteSlow`, `slowLine`), the `noteSlow` calls in `App.cpp` and `Sound.cpp`, phone reply `speed=`. Kids Puck update 26. |
| 7 | **Sounds made on the second core** | Gizmoth's sounds are made in the frame that plays them. A long one freezes the screen. | `src/app/Sound.cpp` (`sound::play`, `prepare`, `service`), `platform::runInBackground` (device and sim). The Party Puck makes sound with `fx/chirp.h` and plays it with `platform::playSound`; keep chirp's sounds, borrow only the background making and the "play when ready" queue. Kids Puck updates 12 and 26. One change at a time (ground rules). |
| 8 | **Gizmoth pets meeting** (in the root CLAUDE.md's "not built yet") | Already built and tested on the Kids Puck as pet visits. | `fx/petlink.h` (tested, `test_petlink`: beacon, visits, bump, stickers, dance, sleep, sheep, play together), `Party`'s pet code, the "visits" part at the bottom of `src/patterns/DustyPattern.cpp` (`runVisits`, `visitTouch`, `placeForVisit`, `drawNest`, `drawOtherPet`). Simulator: `STOPWATCH_SIBLING`, `STOPWATCH_SIBLING_EVENTS`. Kids Puck updates 8, 9, 17, 20. Gizmoth's drawing differs (it is Dusty's grown-up original); drop the Paws, Lady, Timber and Woodies drawing. |
| 9 | **Gizmoth's daily "good morning"** | Cute, and small. | `wakeScene`/"wakeDay" block in `DustyPattern::render` (search "wakeScene"). Kids Puck update 27. |
| 10 | **Picture caching** | Anything drawn the same every frame (hearts, icons) can be drawn once into PSRAM and stamped. Made Valentine's 25 times faster. | `cachedHeart` in `src/patterns/holiday/HolidayArt.cpp` (10 PSRAM `M5Canvas` slots keyed by size and colour, black as see-through) and `dustyprops::pictureCached`. Use the same idea in any slow Party Puck show the speed log points at, only for things drawn at one fixed size (see "The Party Puck's look comes first": the heart cache rounds sizes). |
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
  a quarter of the time, and on soft fur it looks the same. Only for
  Gizmoth's fur if its frame rate needs it (root CLAUDE.md, C-002), with
  the before-and-after check above. Not for light shows (see "The Party
  Puck's look comes first").
- **Quiet screens draw less** (table item 4): 20 frames a second on the
  menus and Settings once nobody has touched it for a second, back to
  full speed on a touch. Not on light shows (see above).
- **Pictures as palette sprites, not JPEGs, where they are drawn often** (flat or cartoon pictures only; glows band):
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
4. **Cards for the checks** (see "System checks" below): Speed check,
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
