# Claude edition: development log

Discoveries and lessons, newest first. The full list of changes is
[CHANGELOG.md](CHANGELOG.md); memory is [CLAUDE-MEMORY.md](CLAUDE-MEMORY.md).

## 2026-12-31 (update 74)
- The Kids Puck's chat found on a real puck that the canvas is 480 wide there and 466 in the simulator. Setting `kPanelSize` to 480 in `platform_sim.cpp` shows the Puck's view; the New Year scenes and the Nutcracker were the only code that assumed 466.

## 2026-12-31 (update 73)
- The owner's PDF numbers 66 to 68 were Dragon Piggy, Team Celeste and Piggy Badge; archived the same way as update 71.

## 2026-12-31 (update 72)
- ChatGPT can't keep separate pictures consistent enough to play as an
  animation, so we asked for one sheet of 16 frames, and for the cork pop
  as separate parts the Puck moves. The parts lined up once measured: the
  cork was drawn leaning 22 degrees (measured from its outline), the
  bottle 33 degrees. The owner spotted the cork drawn over the bottle's
  lip; drawing it first, under the bottle, makes it sit in the neck.

## 2026-12-31 (update 71)
- The owner reviewed a PDF of all 98 light shows (rendered from the
  simulator) and archived 25. The first Banana redraw had a face and a
  burlesque routine; the owner wanted it plainer and more suggestive, so
  it became a rise and peel that explodes into confetti. A `pow` of
  `sin(pi)` came out NaN (sin gave a hair below 0) and drew a line across
  the screen: clamp before `pow`.

## 2026-12-30 (update 70)
- Off at 3% copied from the Kids Puck. Both simulators held the pretend
  battery at 5% or more, so it could never be tried; ours now starts at
  `STOPWATCH_BATTERY` even below 5. Checked: at 2% the warning comes at
  20 s and it turns off 10 s later; with `STOPWATCH_CHARGING` from 24 s it
  stays on.

## 2026-12-24 (update 69)
- A check of everything first: every show in all four simulators (430
  runs, 150 frames each) with no crash, no missing picture and no warning
  in any log; the phone page's 30 commands all known to the Puck.
- Drawing the next frame while the last is sent was left out: many shows
  fade the last frame into the next on the same canvas, which two canvases
  taking turns would break. Redrawing only changed parts likewise (alerts,
  cues and the DJ overlay draw over the show). Measure with the Speed
  check on a real Puck before trying either.

## 2026-12-24 (update 68)
- Swapping words in HTML is safe only outside tags, style and script:
  `class="watch"` is a picture style in the guide. Checked with a
  browser count of both phone pages (Party Puck: no "watch"; TAP: no
  "Puck") and of both PDFs.

## 2026-12-24 (update 67)
- A `__NOINIT_ATTR` trail costs its full size in the RAM count (about
  1 KB here), unlike the RTC copy, which sits in RTC memory.
- The Kids Puck's watchdog freeze came from a background task at priority
  1 that never blocked. Ours (`runJobs`, Tumble) waits on a semaphore, so
  it lets the idle task run; nothing to change.
- Taking an update off page 2 can break TAP's guide: `tap-guide.js` swaps
  some pictures for TAP's and stops if one is missing (update 62's
  seasonal.png). Check the PDF's time after making it, not only its pages.
- The simulator showed the start choice working: with "lastApp" 135 it
  opens the Nutcracker, and with `STOPWATCH_CRASH` set it opens the Clock.

## 2026-12-23 (update 66)
- Playwright's Chromium runs WebGL 2 in the cloud container (SwiftShader:
  `--use-angle=swiftshader --enable-unsafe-swiftshader`), fast enough to
  raymarch a detailed scene at 932 x 932 in a few seconds. Good for
  lifelike pictures without photos.
- Eight M5Canvas objects cost about 2.8 KB of internal RAM (each object
  lives in internal RAM even with its pixels in PSRAM): one stacked sheet
  brought it back to 368 bytes.
- The nutcracker's look took several renders: the first beard hid the
  face, the hat was too tall, the jaw stuck out like a box, the skin washed
  out to white under a strong key light (ACES tone mapping), and the face
  was too small on a 1.75 inch screen until the bust was zoomed in.

## 2026-12-22 (update 65)
- Screenshot runs keep no saved text, so the Watch log's crash page said
  "No crash saved" in the simulator; the simulator now keeps that one key
  in memory for the run.
- The motor goes through the same power chip as everything else; M5Unified
  drives it, and the Kids Puck has buzzed with it since its update 10.

## 2026-12-22 (update 64)
- The visualizers build had no trouble with Devin's meter: it reads only
  sound, motion and touch, never `FrameInfo::party`, and `audioBlock` is fed
  in every build. Its dial art is what costs the flash (12.9% to 20.2%).

## 2026-12-22 (update 63)
- Checking a friend's update: compare each file with `git show
  FETCH_HEAD:<path> | cmp - <ours>`. For Devin's meter only the artwork had
  changed; the art array is made again with `tools/rgb565_to_cpp.py`, and
  its first values match his `.rgb565` byte for byte.
- Flash use did not move: the new dial is the same size as the old one.

## 2026-12-22 (update 62)
- A folder's children need its index as `parent`, and the index moves
  whenever a group is added above it. Writing a mark and fixing it up by
  name after the table is built keeps the Seasonal folder last without
  counting rows by hand in three builds.
- TAP's guide script matches text in guide.html, so moving pages and
  rewording rows means changing its selectors in the same edit; it throws
  when a text is missing, which caught every one.

## 2026-12-22 (update 61)
- The Kids Puck learned (its update 15) that going back to sleep at
  waking unless both buttons were held could loop if the pins read
  differently asleep; a looping watch is the worst outcome, so a top
  button simply wakes and starts it, and `bothUpSinceStart_` plus the
  15 s guard stop the waking press from sleeping it again.
- Help used to fire the moment 2 s passed. With a 4 s sleep on the same
  buttons it has to wait for the let-go, or every sleep would also call
  the crew. The ring says which one letting go will do.
- Simulator screenshots ignore saved settings, so the welcome's "Last
  time" line needed `STOPWATCH_SETTING_offBy=1` (copied from the Kids
  Puck) and `STOPWATCH_RESET` to show.
- Guide page 10 had run a line over since update 60 without anyone
  noticing: check every page's footer number in `pdftotext` output, not
  just page 2.

## 2026-12-22 (update 60)
- Molly's Features page had 24 switches, `MenuScreen::kMaxItems`: no room
  for another. The Kids Puck had already grouped its Settings by topic
  (its update 28, prompt `FROM-THE-KIDS-PUCK.md` on its work branch), so
  its table was copied: rows are items, not positions, which made the move
  a matter of listing them per page.
- `STOPWATCH_PRESS` holds last 0.9 s; a short press that starts while a
  hold is still down counts as both buttons. Space presses at least a
  second after a hold when scripting menu walks (4 s per page worked:
  B, HB at +0.6, HA at +2.6).
- The page lines on the top Settings page fit at about 30 characters in
  the side rows; longer ones are cut at the screen's edge.

## 2026-12-22 (website: Updates page)
- The owner asked for the update notes Justin suggested as a web page.
  `tools/make-updates-page.py` turns CHANGELOG.md into
  `web/updates/index.html` (not committed); the website job runs it on
  every publish. It reads only the Markdown the changelog uses (sections,
  lists, tables, bold, code, links). The latest three updates start open;
  `updates/#update-N` opens one. The installers' build box links there,
  except TAP's (plain box, no Party Puck history).

## 2026-12-22 (update 59)
- NimBLE's `NimBLECharacteristic::notify()` with no data only marks the
  value changed (`ble_gatts_chr_updated`); the host task sends it later,
  reading the value then. Several `setValue()` + `notify()` in a row send
  the last value a few times. `notify(data, len, connHandle)` makes its
  own mbuf and sends at once; it returns false when the 12 mbufs are in
  use, so retry. Found on the Kids Puck (its update 24).

## 2026-12-19 (update 58)
- M5Stack's StopWatch page: the charger's PROG pin is the M5PM1's GPIO3.
  Driven low it charges at 425 mA; floating (input, no pull) at 185 mA,
  the default, which a reset or power-off restores. M5Unified 0.2.29 knows
  the chip (`M5.Power.M5pm1`) but has no StopWatch charge-current call, so
  we set the pin ourselves. 425 mA on a 450 mAh cell is about 0.94C.
- The cell's own datasheet isn't published, so its rated charge current
  is unknown; that's why Fast charge stops at 80% and dims the screen.
- In the simulator, `STOPWATCH_BATTERY=40 STOPWATCH_CHARGING=2-25` with
  `fFast=1` in `.pio/sim-settings.txt` (a normal run, not screenshots)
  logs "charge current 425 mA" about 10 s after plugging in, brightness
  130 to 49 of 255, and back to 185 mA 10 s after unplugging.

## 2026-12-19 (update 57)
- `DjShow` ignores DJ commands that arrived before the show began, so
  `STOPWATCH_PHONE` scene commands (fed at start) do nothing in the sim.
  Use `STOPWATCH_CREW_EVENTS="cue:14:<cmd>@<sec>"` instead; screenshot mode
  runs about five times faster than real time, so the seconds don't line
  up with GIF time. The Turntable's three-scene picture is a still.
- `M5Canvas::pushRotateZoom`'s transparent colour must be given as
  `color888(...)` from the sprite itself; a plain 565 number was read as a
  different colour.
- The overlay leaves DJ shows alone (they act on commands themselves) and
  resets when the show changes, so a breakdown doesn't follow you into
  another show.
- A constant named `kTwoPi` in the Turntable clashed with another in scope;
  it is `kTurn` there.

## 2026-12-19 (hardware: Justin's backer)
- Our printed base and the wrist-case holder didn't print right (the
  owner). Justin Belcher designed a backer instead; the owner sent his
  Bambu Studio 3MF. Measured from the file: a 50.8 mm disc, 4.97 mm thick,
  a 32.2 mm pocket about 3.3 mm deep on the watch side, M2 clearance holes
  (2.2 mm) 40 mm apart with 4.6 mm counterbores on the outside starting
  about 2 mm up, so screws need about 2 mm more length. Printed tilted with
  supports in PLA.
- The pocket magnet sits right on the watch's four small back magnets, so
  its orientation is set by them; only the outside magnet gets turned to
  pull. The owner's words: make sure the magnets you attach don't push
  back on the one in the pocket.
- The exact Amazon page for the magnets isn't in the repo (amazon.com is
  not reachable from the cloud session); the README links a search for the
  BY JMY 20-pack's title until the owner sends the link. (Update 65: the
  owner sent it, amazon.com/dp/B093G7WYY9.)

## 2026-12-19 (update 56)
- The owner set the ear guard to 98 on the phone page and found it matched
  their phone's sound meter on a real watch: the first measured number for
  the microphone's level (the 120 default was a guess, 22 dB high).
- The Kids Puck's touch fix (its update 6) came across as a copy. Its cause
  is still unmeasured; ask the owner what the Touch check says ("bottom was
  N px off") on each watch.
- The visualizers build grew about 17 KB of flash with only the touch
  smoother and saved correction added; most likely `sscanf` with `%f`
  (reading the saved line) pulling in the float reader. Harmless at 12.9%.
- `guide-source/phone.js` opens `/home/user/noodling/...` (lower case),
  which isn't where the repo is in a cloud session; run a copy with the
  path fixed. The phone page has gained cards since its pictures were
  last taken, so retaking them all renumbers them against the guide; only
  the ear guard picture (`card17.png` in both folders) was replaced.
- In scripted touch runs the GIF drops repeated frames, so pick frames by
  time (`ffmpeg -ss`) rather than by number.

## 2026-12-18 (update 55)
- Devin found M5GFX 0.2.36 gives the StopWatch a 468 x 468 canvas on the
  watch (466 in the sim). Our per-pixel shows already use `canvas.width()`
  as the row stride, so they are fine; anything new must do the same.
- Assembler `.incbin` (Devin's way of linking art) depends on the compile
  directory, so the MinGW Windows build can't follow it; a generated array
  works everywhere and the linker drops it from the visualizers build.
- `STOPWATCH_DANCE` uses wall-clock time like `STOPWATCH_BOUNCE`; in GIF
  recordings MOVE still locks on (the bounce is 2 Hz, the demo beat ~96 BPM,
  so no in-time bonus is promised).

## 2026-12-17 (update 54)
- Slow starts (owner: Candle took about 10 s before the buttons worked):
  in the sim Holly's slowest frame was 11 ms and Candle's 7 ms, Liquid
  Light 7 ms, Warp Tunnel 3 ms. Per-pixel work that doesn't change frame to
  frame (Candle's wax) belongs in a cache repainted a slice at a time.
- Opening a painting ran `atan2` and `sqrt` on every pixel of the map. A
  polynomial arctangent is within 0.0001 degrees and much cheaper, and
  Around, Upward and Downward flows never need the distance.
- The sim's demo drum loop is about 96 BPM, not 120: 32 beats take about
  20 s. Time contact sheets of scene changes with that.
- `tap-guide.js`'s `find()` matches an element's text, not its HTML, so a
  key with `</b>` in it never matches.
- Repo size (Justin's point): the pack was 423 MB; history by type was
  zips about 3.9 GB uncompressed, GIFs 415 MB, PDFs 270 MB. Since update 54
  PDFs and zips are built by CI and posted on Releases, not committed.
  Old history still holds them; only a history rewrite would shrink it.
- `PARTY_PUCK_UPDATE` (a number, read by CI for the installer's build box)
  had stayed at 51 while `PARTY_PUCK_UPDATE_TEXT` moved on. Bump both.
- A cue that carries a local pattern number (Show) must never be mapped
  through `crewPatternId()`: it is our own command, only for our builds.

## 2026-12-17 (update 53)
- M5Unified's `setExtOutput` on the StopWatch clears the power chip's
  BOOST_EN bit. M5Stack's schematic: that boost feeds only the Grove port
  through a TPS22916 switch; the speaker amp (AW8737) runs from the battery
  rail, so turning it off doesn't silence the watch.
- M5Unified now drives the StopWatch's vibration motor itself (PWM on the
  M5IOE1 expander, `M5.Power.setVibration`), so the old "too risky" note
  about vibration may no longer hold. Not used yet; the owner is deciding.
- Firefly sync: pulling clocks toward the flash on every kick, with clocks
  running at half the beat, split them into two groups half a cycle apart.
  Flash once per given beat and pass every other kick instead.
- A static float table in a pattern's .cpp costs internal RAM; as a member
  it lives in PSRAM with the pattern (`made<>`). Liquid Light's sine table
  went from +1 KB internal to nothing.
- `STOPWATCH_CHARGING=<from>-<to>` pretends the sim is on the charger.

## 2026-12-16 (update 52)
- "Settings isn't last" was really the wrap-round: pressing A at the top
  of a menu jumped to the bottom row. Lists now stop at the ends.
- GIF frames can't prove where a menu went (shows animate, and press times
  drift from frame times), so `openMenu` logs "menu N, row N". Run
  `.pio/build/sim/program` with `STOPWATCH_PRESS` and grep the log.
- The home menu opens on row 1, not row 0: in press scripts the first B
  moves past the row you meant.

## 2026-12-16
- In the simulator, `FrameInfo::touch.x` isn't kept once the finger lifts,
  so a tap read on its release frame lands at x 0 (the far left). Molly's
  Meditate first read its taps that way and every middle tap stepped the
  length down. Remember where the finger was while it is down.
- Script time in `STOPWATCH_PRESS` runs ahead of the pattern's own
  `timeMs` in screenshot mode: a hold at 42 s came about 52 s into the GIF.
  Record longer than the script and check the last frames.
- Opaque glow circles over living art look like flat bands and hide the
  painting; a glowing ring at the edge reads better.

## 2026-12-14
- Magnet holder from the owner's wrist case (`hardware/wristcase-magnet/`).
  manifold3d said the solid was fine, yet the STL came back leaky: where a
  trim cylinder grazes the case's rounded top edge, vertices a few microns
  apart get welded on reload. Trimming only where the lugs were (|y| > 17,
  below z 10) fixed it. Always reload the STL and check watertight. Also
  caught a paper-thin floor left inside the ring by a bore that stopped at
  z 0: probe solid/empty at points, don't trust pictures alone.
- Two 1.26 in (32 mm) magnets don't fit side by side under a 52 mm watch;
  stacking two is the stronger option. Small magnets lose pull across a
  cloth gap faster than one big one.

## 2026-12-12
- Update 50: the Kids Puck session had already solved small-screen care
  buttons for children (bigger tap areas than the drawing, always shown,
  pictures not words). Lifting it was mostly copying and swapping the
  kids' foods for Gizmoth's party snacks; the props file has no state, so
  it dropped in. The timing in screenshot frames is about 55 a second, not
  48, so pick frames by 55 when checking a scripted run.
- Bluetooth names: NimBLE 2.6 puts the advertised name in the scan
  response when that is on, so names up to about 29 bytes fit beside the
  128-bit UART service. Phones cache names by address, so a rename can
  look like it didn't work until the phone's Bluetooth is toggled.
- The green blinking the owner saw with the screen off is the ESP32's
  download mode, entered by holding the power button (M5Stack's StopWatch
  docs: one press resets or turns on, a double-click turns off). Nothing
  in our firmware turned it off before; Settings, Turn off now tries
  M5Unified's power off, then deep sleep. Untried on a watch.

## 2026-12-11
- Phones and the installer: ESP Web Tools only shows a small "unsupported"
  line where the install button goes, so on a phone the page looked broken
  (the owner checked from theirs). `web/desktop-only.js` now puts a big
  notice there when `navigator.serial` is missing; the phone remote does
  the same when `navigator.bluetooth` is (Bluefy on iPhone).
- Update 49: a second guide made from the first, not copied. The TAP
  guide is the friends' guide with changes made in the page before it
  prints, each found by its text and stopping if missing, then a scan
  for words TAP shouldn't have. Text was easy; pictures were the real
  work: screenshots (home menu, clock sign, phone cards, a rendering)
  carry B14 too, and a text scan can't see them. Look at every page.
- Update 48: a build for another group means more than a title. The
  Party Puck's Boise identity sits in many places: the welcome, the menu
  title, Bluetooth name, crew code, clock eggs and fortunes, a word on a
  light show, phone alerts ("Puck"), the phone page and the installer.
  `Version.h` now holds the brand words, so a new build only sets them.
  The visualizers build is Boise-branded too, so TAP's page leaves it out.
- Update 47: why photos looked grainy. Two causes, measured on a zoomed
  face: the GIF previews (240 px, 48 colours) and the living art engine's
  2 x 2 squares. Painted art hides both; photos (hair, skin, sequins) show
  them. Fixes: `ArtRecipe::sharp`, photo-mode GIFs, and `calmSkin`, because
  pale skin landed in the brightest class and flashed white on the beat.
- Update 46: taking shows out without moving the others' numbers: the
  emptied slots point at a show that stays (as Molly's stand-ins do), and
  the crew table sends what the slot now shows.
- Update 45: the Dragon Piggy group was put last in `allCategories()` so the
  saved Show in menu bits needed no move (a new last bit reads as shown).
  The installer pages' build details come from CI at publish time, not from
  the firmware: `build-info.json` (UTC build time, update from `Version.h`,
  the newest changelog headings); the page shows the time in the viewer's
  own zone. Fire that fades by darkening goes brown in RGB565; the piggy's
  puffs keep their brightness and shrink away instead.
- Update 44: Molly's edition is `TOTEM_MOLLY` on top of the full build.
  To keep crew radio numbers and categories the same in every full build,
  the friends' pattern list keeps Molly's slots and points them at an
  existing show (a `MOLLY(hers, standIn)` macro in `allPatterns()`); her
  classes, paintings and buffers are then never referenced, so the linker
  drops them: the friends' build fell from 29.2% to 26.0% RAM (Bardo and
  Faultline's static buffers) and 51.8% to 49.0% flash. The phone list
  sends a stand-in's name blank (in no category and the same object as
  another number). Living art behind the menus shares the one painting
  buffer with the Living Art shows, so App reopens it (`backdropLoaded_`)
  after any other pattern is chosen. Scripted presses in the simulator are
  timed by the wall clock, and with art behind the menu the simulator runs
  slower, so the same press script lands differently in the two builds.
- Update 43: ChatGPT's atlases cut into 18 pieces (bounding box of pixels
  above 18 in each grid cell, scaled so the half-diagonal is 205 px, on
  black). The winter sheet's cells overlap a little at row edges; the two
  used (bauble, logs) were clean. 18 ArtPattern globals cost 4.4 KB of
  internal RAM; made through the registry's `made<>` they live in PSRAM.
- Update 42: why the Snowman Globe felt wrong next to Snow Globe Rave. In
  the Snowman's model every flake's speed was eased toward one shared swirl
  field, so neighbouring flakes travelled together in ribbons along its
  streamlines, and 6 px sand-like cells made 45-degree dunes. Snow Globe
  Rave gives each flake its own random knocks and drag. Now each flake has
  its own weight (follow rate 1.5 to 3.5 a second, sink 0.85 to 1.45 times),
  a flutter across "down", random knocks scaled by the water's energy, a
  gentler swirl with a smaller eddy term, 4 px cells and slumping half the
  time instead of an eighth. Six existing tests still pass unchanged.
- The first holiday shows (Holly, Candle) use a static 1 KB table at first:
  +1,064 B of internal RAM for one float array. Moved into the pattern
  object, which lives in PSRAM. Keep per-pattern tables as members.
- RGB565 glows ring badly at low levels; a 4 x 4 ordered dither in the
  pixel writer fixes it for the cost of one table read a pixel.
- Update 41: the owner confirmed the crew radio works between Molly's and
  John's watches with Bluetooth left on, so ESP-NOW and BLE coexist well
  enough here despite Espressif's warnings. First real crew feature tried:
  SHOUT. The strobe it starts (`PartyInfo::strobe`, 30 s) had no way to
  stop. Now any touch or button stops it in `App::update`; the button state
  machines are reset and the touch is ignored until lifted so the same
  press can't reach the app underneath (a tap on Find's SHOUT pill would
  otherwise shout straight back).
- Update 40: the crew radio's real bug. The update 39 radio check read
  awake, channel 1, sent = out, heard 0 on both watches: transmit
  confirmed, nothing at all arriving at the counter. The receive callback
  dropped anything over its 64-byte buffer before counting it, and the crew
  message is 94 bytes. Lessons: count a packet the moment it arrives,
  before any check; tie every buffer size to the message size with a
  static_assert; the simulator's pretend crew skipped the device receive
  path, so it couldn't catch this.
- Update 39: Settings, Beat. Rather than tune the beat from here again, the
  owner gets the knobs: `fx::beatTuning()` (a process-wide `BeatTuning`
  that every `BeatTracker` reads each update, so no pattern changed),
  `fx::beatThresholds()` (level 3 returns the update 35 numbers exactly;
  tested), a simple keep-time mode inside the old tracker, and
  `platform::setDeepBass()` for the codec filter, writing 0x64 back when
  turned off. Saved as "beatSens", "deepBass", "keepTime".
- Update 38: the update 36 beat rolled back. On the owner's watch it worked
  "horribly" where update 35's "worked pretty well". Put back update 35's
  `fx/beat.*`, its tests and `platform_device.cpp` (no codec 0x1C write).
  Justin's upstream has no beat tracker to copy. Lesson: the beat bench's
  speaker, microphone and codec models were guesses; the real watch's
  sound differs, and two changes at once leave no way to tell which hurt.
  Next time change one thing, give the owner a build, and ask.
- Update 38: the crew radio listens. The update 37 radio check on the
  owner's two watches (B14, channel 1) read sent 314 / 283, heard nothing,
  with Bluetooth on or off: transmit fine, receive dead. Cause: Arduino's
  STA_START event handler (`STA.cpp`) re-applies `esp_wifi_set_ps(WiFi.getSleep())`,
  which defaults to `WIFI_PS_MIN_MODEM` on the ESP32-S3, overriding the
  `esp_wifi_set_ps(WIFI_PS_NONE)` we made straight after `WiFi.mode()` (the
  event comes later, on another task). The sdkconfig has
  `CONFIG_ESP_WIFI_STA_DISCONNECTED_PM_ENABLE=y`, so the radio dozes even
  unconnected and ESP-NOW broadcasts arrive while it sleeps. Lesson: on
  Arduino core 3.x call `WiFi.setSleep(false)` before `WiFi.mode()`, wait
  for `WiFi.STA.started()`, and check `esp_wifi_get_ps` afterwards; with
  Bluetooth on, IDF refuses PS_NONE, so use `esp_now_set_wake_window`.
- Update 37: crew radio check. The owner's two watches with the same crew
  code didn't find each other. Traced the code from the phone page to the
  hash (trimmed on the page and on the watch, case folded in `crewHash`):
  sound. The radio is on whenever Crew messages is on (the default). Found
  one real radio bug: `wifiStop()` called `radioUpdate()` straight after
  `WiFi.disconnect()`, while `WiFi.status()` still said connected, so the
  channel was never set back to 1. Couldn't see more without a watch, so the
  Crew app now shows a radio check (sent, heard, heard from other codes,
  unreadable, channel) while no one is found: the next report from the owner
  says which half is broken.
- Update 36: a steadier beat. The owner's report: some beats hit, others
  skipped, and talking flashed the lights. Built a test bench (not in the
  repo: a C++ program that synthesises a kick sweep, ducked saw bass,
  claps, hats, chords, a rolling sub, close speech with plosives and a
  breakdown, then plays it through a model of the speaker and the watch's
  microphone, in frames of 25 to 42 ms, scoring kicks caught from 30 ms
  early to 100 ms late, over three runs). What it found:
  - The codec setting M5Unified uses on this watch (0x1C = 0x64, a 200 Hz
    high-pass) took a phone speaker and a quiet phone from caught to 0% with
    the old 40-90 Hz detector. Fix: write 0x6A after each capture start.
  - The old rule "within 6 dB of a peak that falls 3 dB/s" let one loud kick
    hide the next; "4 dB over a 0.5 s average" missed kicks on a rolling bass;
    and nothing remembered the rhythm.
  - Per-bin rises were too noisy; three bands (40-90, 90-160, 160-250 Hz)
    averaged worked best. The median or minimum of the three lost kicks
    when the codec cuts the lowest band.
  - Talking from silence gave 50 dB rises: capping each band's rise at 15 dB
    and subtracting the voice-range rise (weight 1.0) took just talking from
    21 false beats to 1.
  - A naive phase-locked loop wobbled by 80 ms; a least-squares fit over the
    last 8 beats (beat number against time) holds steady. Only the kick
    itself may move a point (a "refine" within 70 ms), or a weaker later
    rise drags the clock late (that bug cost 12 points on the phone case).
  - Early rises (a bass note leading in) played beats early: the window is
    -0.1 to +0.22 of a beat, -0.25 after a missed beat.
  - A rolling sub dips for a moment between notes; letting go only after
    0.8 s of quiet kept the lock. A slowly falling "loudest bass" (0.6 dB/s)
    keeps breakdown hiss from passing as kicks.
  - White hiss through the analyser gave 15 false beats in 10 s (few FFT
    bins per band flicker a lot). Tried and dropped: a "stands above the
    background" rule and a "bass heavier than mids" rule (both cost up to 80%
    of kicks with the codec cutting the bass). Kept: before the clock locks,
    only a 7 dB rise flashes. Now 1 or 2 stray flashes in 10 s of loud hiss
    (the old detector: 0 at low levels, 22 at loud).
  - `record-video.sh` now mixes the drum loop the patterns heard under each
    frame; in Warp Tunnel the picture follows the kick by one video frame.
- Update 35: Gizmoth's voice. Sixteen sounds made from note tables (glides,
  vibrato, a purr's pulsing, hiss), 16 kHz signed 8-bit, about 13 KB of
  flash in all; the gremlin version lowers the pitch a quarter and adds a
  37 Hz growl and hiss. M5Unified 0.2.29 already sets up the StopWatch's
  speaker (ES8311 codec, I2S port 0, amplifier on the IO expander), but it
  shares the clock pins with the microphone (port 1), so the speaker and
  the microphone take turns: `playSound` stops the capture, plays, and
  `pollInput` starts it again when the sound ends. The beat tracker then
  waits for the codec to settle, as after any microphone start. Two buffers
  in the pattern (PSRAM) so a new sound never writes over one playing. The
  simulator writes sounds in step with saved frames (`STOPWATCH_SOUND_OUT`)
  and `tools/record-video.sh` puts them in an MP4. Not heard on a watch yet.
- Update 34: Gizmoth's gremlin rules. Midnight is read from the watch's
  local clock (`PartyInfo::local`), so it only works once the clock is set
  from the phone; with no clock, feeding never makes a gremlin. A gremlin
  is never "full" so a midnight snack always lands. Its time left is kept
  in the save line and capped on load, so a bad save can't keep it a
  gremlin for days. Name kept close to, not the same as, the film's
  creature: no trademarked names in shared material.

## 2026-12-10
- Update 33: Snowman Globe. Snow in the water is kept flake by flake;
  settled snow on a 6 px grid of cells (3 flakes each) that slides like
  sand, plus a rare sideways slump on heaps so piles spread flatter than
  sand. Shake lifts cells with a chance proportional to the shake; the
  swirl's energy grows with it and fades over about 2.6 s. Flakes only
  stick once the swirl is weak, so they bounce off while it's stirred. A
  flake buried by a growing pile settles in the cell above or climbs out.
  Host CPU about the same as Justin's Plasma.
- Update 32: the owner wants the pet "cuter and more interactive", with a
  memory so it doesn't restart each time you leave. Pattern objects live as
  long as the app, so resuming is just not resetting in `begin()` when the
  last frame was under 10 minutes ago. Long-term memory is in the save line
  (`c2`: bond and counts; `c1` still loads). A tickle is four quick
  direction changes of a finger on the fur, each rub 6 px to 1.2 body radii,
  within half a second of each other.
- Update 31: the owner's full-build flash showed a black screen. Static
  internal RAM was 72% and Bluetooth (NimBLE, internal RAM only) started
  before anything was drawn. Patterns and the App now live in PSRAM via
  placement new (`made<T>()`, `platform::allocLarge`): 72.0% to 28.7%
  with no change inside Justin's classes.
- Justin's recipe for smooth shows: plain `fillCircle`, `fillRect`,
  `drawLine`, coarse cells (Plasma). The soft-edged M5GFX calls scan whole
  bounding boxes and blend edges. Swapping them (`fastdraw.h`) cut the Eye's
  work to about a seventh in a CPU-time measurement of the simulator.
  Lines 1.5 to 2 px wide need two parallel lines or they look thin.
- A welcome screen that reports each start step and saves the step it
  reached ("bootStep") turns a black screen into a message.

## 2026-12-09
- Update 29: crew pattern numbers mapped to the shared 0 to 81 (see
  CLAUDE-HANDOFF), and the visualizers-only build trimmed to its 31 shows
  (RAM 57.2% to 43.7%, flash 28.6% to 12.8%).
- Update 28: Dusty redrawn. The owner found the flat cartoon "a waste on
  these nice OLED displays" and asked for "cute but just off, more
  realistic". Painting per pixel straight into the canvas buffer (pixels are
  stored byte-swapped) gives fur, glossy eyes and glow that primitives can't.
  `fastAtan2` and byte tables keep it cheap; tables as `uint8_t` save 4.5 KB
  of internal RAM over floats. The simulator's `STOPWATCH_PRESS` gained a
  stroke (`S<x0>/<y0>/<x1>/<y1>`) to record petting.
- Update 27: first Dusty, drawn with M5GFX primitives. Rejected as too flat.
- Update 26: Living Art warps. Bending the per-pixel look-up (ripples,
  tentacle sway, slithering, flames, a rocking ring with a smoothstep twist
  zone) makes parts of a painting move. A whole-picture spin was rejected.
- Update 25: Living Art engine. JPEG decoded once into a shared PSRAM canvas;
  an 8-bit map gives each pixel a brightness class and a position along the
  painting's flow; a 256-entry light table per frame; additive sparks
  written straight into the buffer (drawing them with primitives left dark
  specks). The first build overflowed internal RAM by 2 KB; shared statics
  fixed it.

## 2026-12-09, update 30
- Reading ChatGPT's GPT-BUGS at `629f184` paid off: its GPT-010 (Features
  list longer than the menu's 16 rows) is in our copy too, and worse here:
  our home menu grew to 17 rows in update 25, so Settings dropped off it.
  368 passing tests and a render of every pattern did not catch it, because
  nothing checked list lengths. Compile-time checks now guard Settings and
  Features; the category count has a comment, since it is a vector.
- Its GPT-002 audit (crew reset path) showed update 29 missed one call
  site: the crew code change. Fixed. Rule: map at every place a pattern
  number enters `fx::Crew`, never inside `Party`'s own record, which the
  phone reads.
- Sim press scripts: with `STOPWATCH_SCREEN=home` and B presses 0.6 s apart
  from 1.6 s, n presses land on row n+1 (the first highlight step comes
  from opening). Useful for checking the bottom of a list.

## Standing lessons
- Beat drives light, size, colour and flashes; never spin or travel speed.
- Pure black backgrounds: the OLED edge vanishes on clothing.
- Keep every version: originals in `art/originals/`, older previews in
  version folders.
- Record both builds' memory after every firmware change.
