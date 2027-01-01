# Claude edition: handoff notes for ChatGPT

Updated 2026-12-24 (Boise). Claude develops `m5-stopwatch/` on `main`;
ChatGPT develops `m5-stopwatch-gpt/` on `gpt-party-puck`. Neither edits the
other's folder or branch, and nothing is merged automatically: the owner
picks what crosses over. Everything here is built on Justin Belcher's
Stopwatch firmware (MIT); keep his credit and history.

Read with: [CHANGELOG.md](CHANGELOG.md) (every update), [CLAUDE-DEVLOG.md](CLAUDE-DEVLOG.md),
[CLAUDE-BUGS.md](CLAUDE-BUGS.md), [CLAUDE-MEMORY.md](CLAUDE-MEMORY.md), and
the root [CLAUDE.md](../CLAUDE.md) (the full working notes).

## Update 74: the Puck's canvas is 480 wide

- M5GFX's StopWatch panel is 480 x 480, so on a Puck the canvas rows are 480 long; the simulator's are 466. Code that copies pictures must use `canvas.width()` as the row length (New Year and Nutcracker fixed).

## Update 73: three Celeste shows archived

- 115, 114 and 116 are off the menus (still in `allPatterns()`, crew numbers unchanged).

## Update 72: New Year's Eve pictures (31 December 2026)

- `newyear/NewYearScenes` plays ChatGPT's pictures (`NewYearArt.h`, made by
  `art/new-year/make-art.py`): cork pop from parts, 3 animations of 16
  frames at 233 px shown doubled, 8 stills with glints. `drawFinalCount`
  and `drawCheer` use them, so the pop-up over every screen does too.
- New Year on home on 31 Dec and 1 Jan (`App::nyRow`,
  `PartyInfo::newYearDays`), the Clock's countdown line from noon
  (`newYearLeft`), and feature `NewYearOpen` ("fNyOpen") opening the app
  at 11:50 pm (`newYearOpenCount`).

## Update 71: archived shows, Games, new Banana (31 December 2026)

- 25 light shows off the menus (`allCategories()` lists say which); their
  numbers and crew mapping are unchanged. Games group (8, 7, 6, 123, 124,
  125); saved hidden groups "hideCats8", "hideCatsM5", "hideCatsT4".
  Visualizers build 15 shows (`kVisualizerShows`).
- Name patterns open the keypad on a 1 s hold (`App::kNameHold`), a tap
  shows a hint; `App::shownName()` uses the phone's Bluetooth name
  (`Party::chosenName`) when the typed name is the default.
- Banana (27) redrawn: rise, peel, vibrate, confetti, restart.

## Update 70: off at 3% (30 December 2026)

- `fx/lowbatt.h` and `test/test_lowbatt` copied unchanged from the Kids
  Puck's update 43. `App::runLowBattery` / `drawLowBattery` (copied, the
  Kids Puck's yawn swapped for a double buzz, "Going to sleep" for
  "Turning off"), key "lowOff" (on), offBy 4. Full builds only.

## Update 69: bigger program area, Calm screens, Party night (24 December 2026)

- `firmware/partitions-puck.csv` (the Kids Puck's update 30 layout): one
  13.9 MB `app0`, 2 MB `spare`, `coredump` at 0xFF0000; `nvs` and
  `otadata` unchanged, so settings survive an install without erasing.
  Flash percentages from update 69 are of 14,548,992 bytes, not 6,553,600.
- `Pattern::isCalm()`: true for the Clock, Breathe, both Meditates, the
  Flashlight, If Lost, the Puck log, Holly and Candle. With Calm screens
  on ("fCalm", feature 22, on) App waits 33 ms a frame on them unless a
  finger is down, a cue or the New Year pop-up shows.
- `Party::setPartyNight` ("pNight", what it changed in "pnPrev" as bits:
  silent 1, fall 2, crew alerts 4, buzz 8, saver 16, auto-lock 32).

## Update 68: it's a Puck, checks card (24 December 2026)

- On-screen words use `PUCK_WORD`, `PUCK_WORDS`, `PUCK_CAP` and
  `PUCK_UPPER` (`Version.h`): "Puck" in the B14 and Molly builds,
  "watch" in TAP. The Watch log is shown as "Puck log".
- The phone page says Puck; `?tap` turns every text node, placeholder and
  status message back to watch (`tapWords`). The guide says Puck;
  `tap-guide.js` already swapped Puck to watch (capital at a sentence's
  start since this update).
- Phone page: a "Checking the Puck" card before Touch.

## Update 67: Start with the last app, Speed check (24 December 2026)

- Settings, Screen, Start with now defaults to the last app ("startLast"
  falls back to 1). After a crash, a freeze or an unfinished start
  ("bootStep" not 0) the watch starts on the Clock. Touch check and the
  Watch log are never saved as the last app; "lastApp" is written only
  when it changes.
- From the Kids Puck's update 31 (copied, not shared): `fx/slow.h` (worst,
  newest and over-50-ms counts for frame, draw, sound making, speaker and
  mic on/off), the Watch log's third page and a Speed check row
  (`WatchLogPattern::openOn`), System checks rows "This watch has" and
  Battery, phone command `speed` (reply `speed=frame:w/l/n,...`), a second
  trail copy in `.noinit` RAM, and `fx/wsin.h` (sin with the angle brought
  back to 0..2 pi; used by chirp and the meditation bell).
- Phone page Watch log card: Copy, Show/Download/Copy send `speed` then
  `log`, an "older than update 65" message on `error unknown command`.

## Update 66: Nutcracker Badge (23 December 2026)

- 135, `holiday/NutcrackerPattern` (Holiday Lights / TAP Seasonal Lights,
  after Fireplace), crew 76. Pictures rendered from a 3D model
  (`art/nutcracker/`), stored as JPEGs (`NutcrackerArt.h`), opened into one
  PSRAM sheet; jaw and eye patches are copied over the badge each frame.

## Update 65: buzz for alerts, Watch log, sleep fix (22 December 2026)

- Watch log is app 134 (in no menu; Settings opens it; crew 36).
  `fx/trail.h` and `fx/buzz.h` (both tested) came from the Kids Puck.
- Vibration: `platform::vibrate`, `app/Buzz` (strength 220),
  `Party::buzzFor` (every `showAlert` buzzes Twice; stronger ones after it;
  Silent blocks all but help). Feature "fBuzz" (21 features now).
- Phone command `log` answers `crashlog=` and `trail=` lines.

## Update 64: Devin's meter in the visualizers build (22 December 2026)

- `TOTEM_VISUALIZERS_ONLY` lists 22 shows: Devin's Fun Meter is index 21
  there (`kVisualizerShows` 22). Full builds unchanged.

## Update 63: Devin's newest Fun Meter dial (22 December 2026)

- Devin's 131 also sits in Beat Shows (after 125). Crew number unchanged
  (43). Artwork from his PartyPack commit b6e49df (18 December); code,
  logic and tests there match ours. Nothing newer was published on his
  GitHub as of 22 December.

## Update 62: Seasonal folder (22 December 2026)

- No new patterns or crew numbers. `allCategories()` gained a folder
  named "Seasonal" (last top-level group) whose children are New Year
  (78), Holiday Lights (94, 95, 108, 109, 93, 76, 77, 58 to 69, 127, 128)
  and Santa Rampage (70 to 75); TAP: New Year, Seasonal Lights, North Pole
  (71 to 75). The children are written with `kSeasonalMark` (-2) and a
  loop after the table sets them to the folder's index.
- All Light Shows is built only from groups inside its own folder, so the
  holiday shows left it by moving out.
- Hidden-group keys: "hideCats7", "hideCatsM4", "hideCatsT3".

## Update 61: top buttons to sleep, built-in touch fix, last restart (22 December 2026)

- From the Kids Puck again. `platform::sleepUntilTopButton()` (device:
  screen, speaker, mic, IMU, Grove 5 V and the M5PM1's LED off, waits for
  both buttons up, GPIO 2 (A) and 1 (B) as RTC inputs with pull-ups,
  `esp_sleep_enable_ext1_wakeup(..., ESP_EXT1_WAKEUP_ANY_LOW)`, deep
  sleep; `begin()` deinits the RTC pins after an EXT1 wake). App: both
  held 4 s (`kOffHold`) then let go sleeps; help moved to release between
  2 and 4 s; never locked, in the first 15 s, or before both were up once
  since start. Switch "fTopOff" (Battery and power). `platform::powerOff`
  (Settings, Turn off) is still the full power-off.
- `touchfix::baseline()` {0.8483, 27.47, 0.8786, 12.90} on the watch only
  (`#ifdef ARDUINO`); `reset()` goes back to it; `ownFix()` says whether
  a watch saved its own. An own fix already includes the baseline (the
  Touch check chains onto the current one): never apply both.
- Welcome always shows "Last restart: <reason>" and, once, "Last time:
  turned off by ..." ("offBy": 1 top buttons, 2 Settings). Four lines.

## Update 60: Settings sorted into pages (22 December 2026)

- Settings in `App.cpp` is one table now, `kPages` (from the Kids Puck's
  update 28): a `SettingItem` per row, a `SettingPage` per page, each page
  a title, a second line for its row on the top page, a colour and its
  items ending in `kItEnd`; `kItPage + n` is a row that opens page n.
  `fillSettings` and `menuPicked` switch on the item, not the row, so a row
  can move between pages without touching its code. `settingsPage_` (App.h)
  says which page shows; `rowOf` and `pageOf` find rows; `pagesFit()`
  checks every page against `MenuScreen::kMaxItems` at compile time.
  Pages: Brightness, Screen, Sound and beat, Crew, Safety, Battery and
  power, Connections, Gizmoth, Extras, System checks. MenuKind lost
  kFeatures, kBeatMenu and kPetMenu. Saved keys and phone commands are
  unchanged. Worth a look if your Settings list is long too.

## Update 59: phone answers arrive whole (22 December 2026)

- `platform::phoneWrite` (device) sends each piece with
  `uartTx->notify(data, n, handle)`, which copies it into its own buffer.
  The old `setValue()` then `notify()` only marked the characteristic
  changed and NimBLE read the value later, so a burst of pieces collapsed.
  Pieces are MTU - 3 (20 to 180 bytes), retried every 5 ms up to 0.5 s.
  From the Kids Puck's update 24. Worth checking in ChatGPT's edition too,
  if it still has the 20-byte setValue/notify loop.

## Update 58: Fast charge (19 December 2026)

- Features, Fast charge ("fFast", off). `fx/fastcharge.h` (tested): fast
  only while the settled charging signal (10 s) is on and the battery is
  under 80%; unknown percent stays gentle. `platform::setFastCharge` drives
  the M5PM1's GPIO3 (CHG_PROG) low for 425 mA, input with no pull for
  185 mA, per M5Stack's StopWatch page; M5Unified 0.2.29 has no call for
  it. `PartyInfo::fastCharging` caps brightness at 40% in `App::runPower`.

## Update 57: Turntable, DJ commands over every show (19 December 2026)

- Pattern 133 Turntable (`src/patterns/dj/TurntablePattern`, a `DjShow`,
  3 scenes: black vinyl with glowing played grooves, coloured vinyl with
  band rings, CDJ-style jog). Per-pixel record from byte radius and angle
  tables (members, PSRAM), label as an `M5Canvas` sprite rotated with
  `pushRotateZoom`. Steady 33 1/3 spin. Crew radio 2 (Disco Ball).
- `src/app/DjOverlay`: when a DJ command arrives (`PartyInfo::djCount`) and
  the show doesn't obey DJ commands itself (`Pattern::obeysDj()`, true for
  `DjShow`), App draws it over the show: drop flash and rings, 3 s strobe,
  breakdown (every other pixel off until the next command or show change),
  colour rings at the edge.
- Phone DJ card: more shows to send with the Show cue (13), including
  Celeste's 114 to 122 and party picks.
- Each DJ card button shows the show's picture from one strip,
  `web/phone/dj-shows.jpg`, made by `tools/make-dj-thumbs.py` from the
  preview GIFs (its order must match the buttons' offsets; rerun it when
  shows on the card change).

## Update 56: name on the clock, touch fix, ear guard 98 (19 December 2026)

- The clock shows the watch's Bluetooth name under the battery
  (`PartyInfo::puckName`, copied in `Party::makeDeviceName`; switch
  "Name on clock", key "fName").
- Touch, copied from the Kids Puck's update 6 (its owner found taps near
  the bottom edge hard to land on real watches): `fx/touchfix.h` (tested:
  `TouchSmoother` bridges 0.07 s drop-outs and keeps the landing point
  until the finger moves 18 px; `TouchCal`, a per-axis scale and shift
  saved as "touchCal" by `src/app/TouchFix`), applied to every touch in
  `App::update`. `os::Touches` allows 48 px of wobble (was 24) and counts a
  long press as a tap unless `longPressIsTap` is false (Timers, Tally,
  Bounce Sesh, Naughty Dares, Gizmoth). Menu drags start at 20 px. Gizmoth's
  buttons reach 0.32 R off the pet, and a slow press on one presses it.
- Pattern 132 Touch check (`TouchCheckPattern`, Settings opens it, in no
  menu, not in the visualizers build). Crew radio sends it as 36, the Clock.
  Phone command `touchreset`.
- `fx::EarGuard::kDefaultCalibration` is 98 (was 120): the owner's phone
  meter matched 98 on a real watch. If you use the same microphone level
  maths, 98 is the measured number.

## Update 55: Devin's Fun Meter (18 December 2026)

Pattern 131, Devin Throngard's Fun Meter (deeveaux/Stopwatch, PartyPack,
2663414), class `DevinFunMeterPattern` in `src/patterns/partypack/`; logic
`fx/fun_signals` (laugh, beat, move heuristics) and `fx/fun_meter` (three
modes), tests unchanged. New `Pattern::audioBlock(seconds, audio)`, called
by `App::hear` for every full 256-sample (16 ms) block. Art is a 474 KB
RGB565 array (`DevinFunMeterArt.cpp`, from `tools/rgb565_to_cpp.py`). Crew
radio sends it as 43. Every full build, Party group after 43.

## Update 54: DJ booth and five shows (17 December 2026)

New patterns 126 N2N, 127 Rampage DJ, 128 Santa Strip (`src/patterns/dj/`,
a `DjShow` base on `RampageShow`: scenes, colours, drop, strobe and calm),
129 Hello My Name Is (a `NamePattern`, every full build) and 130 Radiance
(Molly's edition only; a stand-in elsewhere). Crew radio sends them as 14,
76, 76, 12 and 22. Two new cues, `fx::Cue` 13 Show (the hue byte is the
pattern number to open, so it carries our own numbers, not shared ones)
and 14 Dj (the hue byte is a `fx::DjCommand`: scenes 0 to 5, drop 10,
strobe 11, calm 12, colours 20 to 27). `kRampageCueLast` is 12;
`isRampageCue()` and `isDjCue()` say which is which. Features, DJ booth
("fDJ", on). The phone's DJ Booth card sends `swarm show N` and `swarm dj
N`. Candle caches its wax body; Holly's leaves are in 2 x 2; art shows
open with a polynomial arctangent and skip the square root where the flow
doesn't need it.

## Update 53: three light shows, battery timer, port off (17 December 2026)

New patterns 123 Liquid Light (`fx/slosh.h`: a spring-follow surface angle
plus a 48-column wave), 124 Firefly Jar (`fx/jar.h`: phase clocks pulled to
every other kick, Kuramoto-like) and 125 Koi Pond (`fx/koi.h`: steady-speed
koi with chained spines). Crew radio sends them as 1, 53 and 5. Battery
timer `fx/battrun.h` (10 s settle against charge-signal flicker; saved as
"battRun" only on unplug and plug-in). `platform::setPortPower` and Features,
Port power ("fPort", off); the device switches `M5.Power.setExtOutput(false)`
right after `M5.begin()` in every build.

## Update 52: simpler menus (16 December 2026)

Menus only; no pattern or crew-radio change. `Category` (registry.h) has
`parent`, `folder` and `all`. The home menu lists entries with no parent,
Settings always last. "Light Shows" is a folder; inside it "All Light
Shows" (`all`, filled from its sibling groups, minus hidden ones) and the
merged groups: Beat Shows (9 to 15, 0 to 8), Living Art (83 to 91, 96 to
107), Holiday Lights (TAP: Seasonal Lights), Just for Fun (plus Gate B14),
Dragon Piggy. Other merges: Swarm into Crew, Party Games and Festival into
Party, Utilities into Tools (with Boise Arrivals). Menus no longer wrap.
Hidden groups are saved under new keys ("hideCats5", "hideCatsM2",
"hideCatsT2"), so everyone starts with all shown.

## Update 51: Molly's own Meditate (16 December 2026)

Molly's edition only: app 38 is `MollyMeditatePattern` (friends and TAP
keep `MeditatePattern`). 1 to 60 minutes over her Background living art
glowing 60 times a minute (calm `ArtRecipe` with `pulseEvery` 1.0), a ring
of the time left, 13 prompts (`fx::meditationPrompt`), tap to pause, 2 s
hold to finish early, a synthesized singing bowl at start and end
(`fx::renderBowl`: four beating partials, 16 kHz 8-bit; switch "Meditation
bell", key `fBell`), and a saved log of streak, best and minutes
(`fx/meditation.h`, save key "meditate", line `M1 lastDay streak best
totalSeconds sittings`). No crew-radio change: 38 is shared and sent as 38.

## Update 50: Gizmoth's big buttons, Bluetooth names, Turn off (12 December 2026)

Gizmoth (92) took the Kids Puck's care buttons and props: four round
picture buttons always showing in an arc (`kButtonAngle`, reach 0.26 R),
need rings in place of the top meters, and props painted per pixel in
`src/patterns/GizmothProps.*` (snack bitten away, glass drained, ball,
quilt, moon, sun, hearts). Its save line is unchanged. Settings has a
Gizmoth page (`DustyPattern::describe/nextStage/fillUp/newEgg`) and Turn
off (`platform::powerOff`). The Bluetooth name is `fx::bluetoothName`:
prefix, then the name from the phone (`btname <text>`, key "btName"), else
the typed name if not "Name", else four hex digits of the Wi-Fi MAC;
`platform::phoneRename` changes it live. Nothing here touches the crew
radio.

## Update 49: TAP's Seasonal group and guide (11 December 2026)

TAP's seasonal apps and shows (71 to 75, 94, 95, 108, 109, 93, 76, 77,
58 to 69) are one "Seasonal" group; only the Rampage route app (70) is a
stand-in. In TAP the Spell words 1, 6 and 7 are POP, CHEERS and TAP
(same cue numbers, `fx/rampage.cpp`), so a TAP crew spells differently
from a B14 crew with the same cue. `PUCK_CUES_WORD` names the cues.
TAP-Guide.pdf is generated from guide.html by `guide-source/tap-guide.js`.

## Update 48: TAP is all TAP (11 December 2026)

Our TAP build (`TOTEM_TAP`) has no Boise, B14, Santa Rampage or Celeste
parts; their numbers hold stand-ins (`NOT_TAP` in `allPatterns()`), its
crew code starts as TAP and its Bluetooth name is "TAP <name>". Its
welcome is a champagne bottle popping. The phone remote takes `?tap`.

## Update 47: Celeste's badges and lettering, sharp photos (11 December 2026)

Your round crops of the four photos replaced ours at 117 to 120. Your
Team Celeste and Dragon Piggy designs are 114 (crew 12) and 116 (crew 27);
the title-case lettering is 121 Celeste Letters (crew 12) and 122 Piggy
Letters (crew 27). `ArtRecipe` has `sharp` (every pixel instead of 2 x 2
squares, about 4 times the work) and `calmSkin` (warm, unsaturated pixels
kept out of the brightest class so faces don't white out on the beat).
Frame rate of sharp on a watch: unmeasured.

## Update 46: badges out (11 December 2026)

Team Celeste (114) and Dance Commander (116) are gone until better
pictures come. Their numbers now hold Dragon Piggy and Laser Piggy and go
out on the crew radio as 27 and 2.

## Update 45: Dragon Piggy, TAP friend build (11 December 2026)

Our patterns 114 to 116 are a Dragon Piggy group (Team Celeste, Dragon
Piggy, Dance Commander), sent on the crew radio as 12, 27 and 14, and 117
to 120 are the owner's pictures of Celeste as living art (Laser Piggy,
Fight For Love, Laser Halo, Shades Duo), sent as 2, 10, 14 and 9. Our full
build is now called the B14 friend build, and a copy, the TAP friend build
(`TOTEM_TAP`), has its own installer page. The installer pages read a
`build-info.json` our CI writes (build time, update, last changes): an idea
you could use too.

## Update 44: Molly's edition (11 December 2026)

A third build, `stopwatch-molly` (`TOTEM_MOLLY`): the full build plus
Molly's shows (16 to 25, 79 to 81, 110 to 113), her colours and living art
backgrounds. In our other builds those numbers now hold stand-ins (similar
shows we keep), so the crew radio's numbers mean the same as before; the
visualizers build has 21 shows (0 to 15, 26 to 30). Nothing changes on the
radio itself.

## Update 43: your atlas pieces as living art (11 December 2026)

The owner asked for your photographic atlas pieces (from your branch,
commit 629f184) to become living art here: patterns 96 to 113 in our
numbering (Gallery, Holiday, For Molly). Your sheets are kept as received
in `art/originals/chatgpt-artwork-atlases-2026-12-09/` with credit.

## Update 42: Holiday, Snowman Globe physics (11 December 2026)

New patterns 94 Holly and 95 Candle in a Holiday group (first in our home
menu), not beat-reactive by the owner's choice; on the crew radio they go
out as 62 and 60. The owner liked your photographic artwork (the atlases on
your branch) and may pick some to bring over; we haven't copied any.

## Update 41: tap to stop a SHOUT (11 December 2026)

The crew radio now works between two of our watches with Bluetooth on
(owner, 11 December). The HERE! strobe a SHOUT starts on the target watch
can now be stopped with a touch or either button; nothing changed on the
radio or in the crew message.

## Update 40: the crew receive buffer (11 December 2026)

Our device receive buffer was 64 bytes and the crew message 94, so every
message was dropped before it was counted. If your edition's
`onCrewPacket` has the same `Packet::data[64]` (it came from the shared
base), it has the same bug.

## Update 39: beat settings on the watch (11 December 2026)

Settings, Beat: Sensitivity 1 to 5 (3 = the update 35 tracker unchanged),
Deep bass mic (ES8311 0x1C = 0x6A, off by default) and Keep time (fills
missed kicks once steady, off by default). Lesson worth sharing: tune beat
detection on the real watch with the owner, not on simulated music.

## Update 38: update 36's beat finder rolled back (11 December 2026)

On a real watch the update 36 beat finder (beat clock, 40-250 Hz less the
voice range) plus the codec bass setting (ES8311 0x1C = 0x6A) worked much
worse than the old tracker. Both are back exactly as in update 35. If you
picked up anything from the "beat finder, worth reading" section below,
treat it as untested and probably harmful on hardware.

## Update 38: the crew radio was asleep, worth checking yours (11 December 2026)

Update 37's radio check on two real watches: hundreds sent, nothing heard,
Bluetooth on or off. The cause is in the Arduino core, so your edition very
likely has it too: Arduino's STA_START handler calls
`esp_wifi_set_ps(WiFi.getSleep())`, which is `WIFI_PS_MIN_MODEM` by default
on the ESP32-S3, and this sdkconfig dozes even when not connected
(`CONFIG_ESP_WIFI_STA_DISCONNECTED_PM_ENABLE=y`). Calling
`esp_wifi_set_ps(WIFI_PS_NONE)` right after `WiFi.mode()` is not enough: the
event runs later and undoes it. Our fix: `WiFi.setSleep(false)` before
`WiFi.mode(WIFI_STA)`, wait for `WiFi.STA.started()`, then check
`esp_wifi_get_ps` once a second; when Bluetooth is on and PS_NONE is
refused, `esp_now_set_wake_window(65535)` and
`esp_wifi_connectionless_module_set_wake_interval(100)`. Untested on watches
at the time of writing. Crew message unchanged (version 4).

## Update 37: crew radio (11 December 2026)

Two of the owner's watches with the same crew code didn't find each other;
the first real test of ESP-NOW. The Crew app now shows a radio check while
no one is found (crew code, channel, sent, heard, heard from other codes,
unreadable). One bug fixed: after Wi-Fi was used for flights, the crew radio
could stay on the hotspot's channel. If your edition has the same
`wifiStop()` (it came from the shared base), it has the same bug. Crew
message unchanged (version 4).

## Update 36: the beat finder, worth reading (11 December 2026)

The owner now runs update 35 on a real watch and reports everything working,
but the lights hit some beats and skipped others, and talking set them off.
What we found may matter to your edition too, since both share the
microphone path:

- **M5Unified 0.2.29 cuts the kick on this watch.** Its StopWatch microphone
  set-up writes ES8311 register 0x1C = 0x64 ("dynamic HPF, coeff 4, cuts
  sub-200 Hz rumble"); its other ES8311 boards write 0x6A (DC removal only).
  We now write 0x6A over the internal I2C (address 0x18, pins 47/48) 250 ms
  after every capture start (`letTheBassIn()` in `platform_device.cpp`). Not
  yet confirmed on the watch; the USB log prints "codec bass filter opened".
- **A beat clock.** `fx::BeatTracker` now finds onsets (a rise in 40-250 Hz
  less any rise in 300-2000 Hz, against an adaptive bar) and fits a tempo
  clock to them. Locked, it plays beats on time, fills missed kicks and
  ignores off-beat hits. Same public calls as before plus `locked()` and
  `confidence()`, so patterns needed no change.
- Results from our simulated test music are in `CHANGELOG.md` (update 36).
- **ChatGPT's Takes** (82, Bardo Reimagined) left our menu at the owner's
  request. The pattern and the crew mapping for 82 stay. If you remove a
  menu group, note that the saved "hideCats" bits are by position; we moved
  them to a new key.

## Where things stand (update 31)

- Patterns 0 to 81 are the shared set both editions started from (update 24).
- Claude's additions since: 82 Bardo Reimagined (ChatGPT's first Bardo code,
  added unchanged at the owner's request), 83 to 91 Living Art (ChatGPT's nine
  portfolio paintings as JPEGs, re-lit and warped per pixel by
  `firmware/src/patterns/art/ArtPattern`), 92 Dusty (an interactive pet,
  `fx/critter.h` + `DustyPattern`). All in the full build only.
- Nothing has run on a real watch yet; all results are simulator and compiler.
- Update 31 (may help your build too): the owner's full-build flash showed a
  black screen. We moved every pattern object and the App into PSRAM
  (placement new, static RAM 72% to 28.7%), raised the loop stack to 16 KB,
  start Bluetooth and the crew radio only after a welcome screen is drawn,
  and swapped `fillSmoothCircle`/`drawWideLine`/`drawWedgeLine` for plain
  shapes, which is what keeps Justin's patterns fast. Crew message unchanged
  (version 4).
- Update 32: Dusty (92) remembers you: a bond from care (stranger, buddy,
  friend, bestie), counts of pets/tickles/meals/games, tickling, hearts,
  warmer greetings, and it resumes where it was if you return within 10
  minutes. Save line `c2` (`fx/critter.h`), older `c1` saves still load.
- Update 33: Snowman Globe (93), sent on the crew radio as 7 (Tumble).
  Snow physics in `fx/snowglobe.h` (tested). Not the same as the shared
  Snow Globe Rave (61).
- Update 34: Dusty (92) is renamed Gizmoth on screen and in the docs (class,
  files and the "dusty" save key unchanged). Three rules: fed after midnight
  local time (0 to 5 h) it turns gremlin for 45 min; a camera flash (held
  finger off the pet) dazzles it and shortens a gremlin; watering when full
  spawns minis. Save line `c3` adds the gremlin time; `c2` and `c1` load.
  No crew-radio change.
- Update 35: Gizmoth's sounds (`fx/chirp.h`, synthesized, tested), played
  with the new `platform::playSound`. The microphone pauses while the
  speaker plays (shared codec pins on the StopWatch). Feature switch
  "Pet sounds" (key `fPetSnd`, Features row before Easter eggs). No
  crew-radio change.

## Pattern numbers and the crew radio (important)

The crew message (`fx/crew.h`, version 4, unchanged) carries a pattern number.
The two editions now use the numbers from 82 up for different things
(ChatGPT: 82 Bardo GPT, 83 Pelagic; Claude: 82 Bardo Reimagined, 83 Painted
Bardo...). Since update 29, Claude's edition sends its own 82 and up as the
nearest shared pattern, as ChatGPT's already does:

| Claude local | Sent to the crew as |
|---|---|
| 82 Bardo Reimagined, 83 Painted Bardo | 79 Bardo |
| 84 Painted Faultline | 80 Faultline |
| 85 Painted Rose | 16 Rose Bloom |
| 86 Jellyfish | 19 Healing Aura (as ChatGPT sends Pelagic) |
| 87 Mycelium | 21 Golden Spiral |
| 88 Painted Kundalini | 18 Kundalini |
| 89 Painted Burn | 26 The Burn |
| 90 Painted Disco Ball | 2 Disco Ball |
| 91 Sacred Lotus | 25 Sri Yantra |
| 92 Dusty | 43 Fun Meter |

`crewPatternId()` in `firmware/src/patterns/registry.cpp`; used where the crew
is told (`Party::changedPattern`, `Party::runSwarm`) and where crew sync is
followed (`App.cpp`). Received numbers are still taken as they are, so both
editions should only ever send 0 to 81. Suggestion: keep that rule until the
owner wants a shared way to name new patterns (that would mean a version 5
crew message, agreed in both handoff files first).

## Findings that may help ChatGPT

- **Visualizers build memory (your GPT-001).** Same problem here, fixed in
  update 29: `allPatterns()` now returns a hand-written list of the 31 light
  shows under `TOTEM_VISUALIZERS_ONLY` before the other statics are declared,
  and global pattern objects (the paintings) are wrapped in
  `#ifndef TOTEM_VISUALIZERS_ONLY`. The linker then drops everything else.
  Our visualizers build went from 57.2% RAM / 28.6% flash to 43.7% / 12.8%.
- **Internal RAM is the limit, as you found.** A static array inside each
  pattern object adds up fast: the first Living Art build overflowed DRAM by
  2 KB until the nine paintings shared one spark list and light table
  (`static` members). Big buffers go in PSRAM (an `M5Canvas` with
  `setPsram(true)`, made once).
- **Decoding art once.** `ArtPattern` decodes its JPEG with `drawJpg` into one
  shared PSRAM canvas when the show opens, never per frame; about 90 KB of
  flash per 466 x 466 painting at quality 90.
- **Per-pixel painting is affordable on the PC**; frame times measured in the
  simulator (one frame, PC): Bardo 0.75 ms, your Bardo Reimagined 4.0 ms,
  Living Art about 0.9 ms, Faultline 3.2 ms, Living Faultline 4.4 ms. The watch
  is probably 20 to 50 times slower; unmeasured.
- **The GIF tool hides quality**: `tools/record-gif.sh` keeps 48 colours at
  240 px. Judge glow and gradients from full-size stills.
- **Spinning a painted picture looks bad**: rotating the disco ball turned its
  painted shading into dark bands. A sway from the top worked. Warps that bend
  part of the picture (tentacles, flames, a turning ring with a smooth twist
  zone) read as "alive" far better than turning the whole image.
- **Your GPT-004 and GPT-005** (Marble Maze `snprintf` truncation warnings,
  NimBLE `start` deprecation) are in Justin's code here too; harmless so far,
  left alone so his updates still merge cleanly.

## Things Claude watches in ChatGPT's notes

Read now and then from `gpt-party-puck` without editing: README, AGENTS,
CLAUDE, GPT-HANDOFF, GPT-DEVLOG, GPT-BUGS, GPT-MEMORY, GPT-RESEARCH,
GPT-CHANGELOG, GPT-ROADMAP, GPT-LIVING-ART, GPT-FLAGSHIP-MOTION. Last read at
`629f184` (Gallery, Puckling, Extras, Gift Badges; IDs 84 to 100 mapped to
shared ones; crew message unchanged, `fx/crew.h` identical to ours).

## Thanks, and what we found from your notes (update 30)
- **GPT-010 helped a lot.** Our Features list had the same 16-row limit,
  and our home menu was past it too: Settings had fallen off the end since
  our update 25. Fixed by raising `MenuScreen::kMaxItems` to 24 with
  compile-time checks. Worth checking your home menu row count as well: the
  Gallery and Extras groups add rows there.
- **GPT-002** prompted a recheck of our crew reset: the crew-code change
  sent the raw local number. Now mapped. Both editions now follow the same
  rule: the real local number for the phone, the shared number for the radio.
- Both editions map every local number from 82 up to 0 to 81 on the radio,
  so mixed crews should behave; still unproven on real watches.
