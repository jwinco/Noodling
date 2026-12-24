# Stopwatch

Visual-pattern firmware for the M5Stack StopWatch, written in C++ and built
with PlatformIO. The same app also runs in a desktop simulator.

## Commands

| Task | Command |
|---|---|
| Run host unit tests | `pio test -e test` |
| Try Tumble's tests from more seeds | `TUMBLE_SEEDS=200 pio test -e test -f test_tumble` |
| Build the simulator | `pio run -e sim` |
| Run the simulator | `pio run -e sim -t exec` |
| Save a simulator frame as an image | `tools/shot.sh <pattern-index> [frame]` |
| Save the brightness screen as an image | `tools/shot.sh brightness` |
| Save the name screen as an image | `tools/shot.sh name` |
| Record a pattern as a GIF | `../tools/record-gif.sh <pattern-index> [seconds]` |
| Record a pattern as a video with sound | `../tools/record-video.sh <pattern-index> [seconds] [out.mp4]` |
| Build the firmware | `pio run -e stopwatch` |
| Flash over USB | `pio run -e stopwatch -t upload` |
| Serial log | `pio device monitor` |
| Build and flash with nothing installed | `./flash.sh` |
| The same build, without flashing | `./flash.sh --build-only` |

Flashing writes to a connected watch, whether through `pio` or `./flash.sh`.
Only flash when asked to.

## Checking visual changes

Prefer the simulator over the device. `tools/shot.sh 1` builds the simulator,
renders pattern 1 and writes `shots/pattern-1.png`; open that image to see the
result. The simulator masks the frame to the round panel, so the image shows
what is actually visible on the watch.

Simulator controls: Right arrow for the next pattern, Left arrow for the
previous one (buttons B and A on the watch). Hold the Right arrow for the
brightness screen, as holding button B, the top right one, does on the watch.
The mouse stands in for a finger: clicks and drags go to the active pattern
(try Disco Ball) and never switch patterns. On a Name pattern (try Name
Plinko) a click opens the name screen: click the keys to type, then press
Right (button B) to save or Left (button A) to cancel.

The simulator window is never dimmed, so the brightness setting only shows on
the brightness screen itself. It is kept in `.pio/sim-settings.txt`, as is
the name.

`tools/shot.sh` renders without input, so it cannot show touch behaviour. Put
touch logic in `lib/` and cover it with unit tests instead.

Patterns that use motion (try Tumble) take the simulated watch to be held
upright. Press R or L to turn the window, and the watch with it, a quarter
turn clockwise or anticlockwise; things then fall toward the bottom of the
computer's screen. A screenshot cannot be turned, so set
`STOPWATCH_TURN=<degrees>` to have the watch held turned that far clockwise:
the picture stays as it is on the watch's screen and things fall toward
another edge. Hold S to shake the watch; Tumble's squares then swirl up like
the snow in a snow globe. For a screenshot, `STOPWATCH_SHAKE=<from>-<to>`
shakes it between those times, in seconds from the start; the simulator draws
about 55 frames a second, so `STOPWATCH_SHAKE=2-3 tools/shot.sh 7 220` shows
Tumble a second after a one-second shake.

Press Space to lay the watch flat on its back, as Marble Maze needs, and
Space again to stand it up. While it lies flat, hold T, F, G or H to tilt it
so that things roll toward the top, left, bottom or right of the computer's
screen. For a screenshot, `STOPWATCH_TILT=<x>,<y>` has it lie flat from the
start, tilted so that things are pulled x g toward the right of its screen
and y g toward the bottom: `STOPWATCH_TILT=0,0` is level, and
`STOPWATCH_TILT=0.1,0.1 tools/shot.sh 8 260` shows the marble rolled down
and to the right.

Screenshots ignore saved settings, so Name patterns show the default name,
"Name". Set `STOPWATCH_NAME=<text>` to see another, and `STOPWATCH_TYPE=<text>`
with `tools/shot.sh name` to see the name screen with that typed on it.

Patterns that use sound (try VU Meter) hear the computer's microphone in the
simulator; macOS asks once whether the terminal or IDE that launched it may
listen. `tools/shot.sh` plays them a built-in drum loop instead, so a
screenshot shows them reacting and does not depend on the room. Set
`STOPWATCH_MIC=demo` to get the drum loop in a normal run too.

## Layout

- `src/main.cpp`: `setup()` and `loop()`, shared by device and simulator.
- `src/app/`: `App` owns the canvas, runs the active pattern, handles input.
  `BrightnessScreen` and `NameEditScreen` are the screens that are not
  patterns.
- `src/patterns/`: one class per pattern, plus `registry.cpp` listing them.
  `NamePattern.h` is the base class of the Name patterns.
- `src/platform/Platform.h`: the only interface to hardware.
  - `platform/device/`: the watch, through M5Unified.
  - `platform/sim/`: an SDL2 window, plus the screenshot option and
    stand-ins for the microphone and the motion sensor.
- `lib/fx_core/`: pure logic with no hardware or graphics dependencies.
- `test/`: host unit tests for `lib/` code.
- `flash.sh`: builds and flashes for someone with nothing installed.
- `tools/`: `shot.sh` for screenshots, and `requirements.txt`, the PlatformIO
  version that `flash.sh` and CI install.

## Conventions

- Code outside `src/platform/` must not include `M5Unified.h` or call hardware
  directly. Add a function to `Platform.h` and implement it for both device
  and simulator.
- Patterns draw with the M5GFX API into the `M5Canvas` they are given and keep
  no dependency on the display object.
- Put anything testable without a screen (maths, colour, timing, signal
  processing) in `lib/` and give it a unit test.
- Many bodies knocking into each other, as in Tumble's pile, are chaotic: the
  slightest difference in rounding sends them somewhere else, and Linux, macOS
  and the watch all round differently. A test of such a simulation must hold
  for any seed, not just the one it tries, or it passes on one computer and
  fails in CI. Try several seeds in the test, and many more
  (`TUMBLE_SEEDS=200`) after changing the physics.
- To add a pattern: create `src/patterns/<Name>Pattern.h/.cpp` implementing
  `Pattern`, then add it in `src/patterns/registry.cpp`.
- Touch never switches patterns; only the buttons do (the arrow keys in the
  simulator). People touch the screen to find out whether a pattern reacts, so
  touch always goes to the active pattern, which reads `FrameInfo::touch`.
  The exceptions are the brightness screen, which takes touch while it is
  up, and the Name patterns.
- Name patterns show the user's name as part of the animation. They derive
  from `NamePattern` and read `FrameInfo::name`. There is one name for all of
  them: `App` owns it, loads it at start and saves it when a new one is typed
  in. A tap on any Name pattern opens the name screen, so a Name pattern
  cannot use taps for anything else. The screen opens empty; B saves what has
  been typed, or changes nothing if that is nothing, and A cancels. After a
  save `App` calls the pattern's `begin()` again. The name is at most
  `fx::kMaxNameLength` (12) printable ASCII characters and never empty; until
  one is typed it is `fx::kDefaultName`.
- Totem OS, now called the Boise B14 Party Puck (this fork's full build, `src/os/`): the app starts on the Clock
  and groups patterns into menu categories (`allCategories()` in
  `registry.cpp`). There B and A step within the category, holding A goes
  back to the menu, and a tap or button on the Clock opens the home menu.
  Built with `-DTOTEM_VISUALIZERS_ONLY` (`stopwatch-visualizers`,
  `sim-visualizers`) the app behaves as described below, with only the
  light shows, and `FrameInfo::party` is null.
  Built with `-DTOTEM_MOLLY` (`stopwatch-molly`, `sim-molly`) it is Molly's
  edition: the full build plus her shows, colours and living art
  backgrounds (see the root `CLAUDE.md`).
- Buttons: a short press of B is the next pattern and of A the previous one.
  Holding B, the top right button, opens the brightness screen; holding it
  again or tapping Done closes it. On that screen a short press of B is
  brighter and of A dimmer. `Platform` only reports whether each button
  is down. `fx::Button` turns that into clicks and holds, so the watch and
  the simulator behave the same.
- Settings that must outlast a power cycle go through `platform::loadSetting`
  and `saveSetting`, or `loadText` and `saveText` for text. Save when a
  setting has been chosen, not while it is changing: each save wears the
  flash. `App` applies the brightness at start
  and saves it when the brightness screen closes.
- Sound is shared and only costs power when it is used. `App` owns the one
  `fx::AudioAnalyzer` and runs the microphone only while the active pattern's
  `usesAudio()` returns true. A pattern that reacts to sound overrides
  `usesAudio()` and reads `FrameInfo::audio`: loudness, spectrum, frequency
  bands. Each of those is worked out only when a pattern asks for it. Don't
  capture or measure sound anywhere else.
- Beats: `fx::BeatTracker` (`fx/beat.h`) finds the kick drum in the 40 to
  90 Hz band and follows the tempo. Settings, Beat (`fx::beatTuning()`)
  sets the sensitivity and Keep time for every tracker at once, and Deep
  bass mic (`platform::setDeepBass`) the codec's filter. Each beat pattern owns one and updates it
  from `FrameInfo::audio` once a frame. In this fork every new pattern reacts
  to the beat (see the new-pattern skill). On the watch the microphone takes
  about a second to settle after it starts, so the first beat comes late.
- The speaker: `platform::playSound` plays a short sound (signed 8-bit
  samples) and `soundPlaying` says whether it still is. On the watch the
  speaker and the microphone share the codec's clock pins, so the
  microphone pauses while a sound plays and restarts by itself. Make sounds
  in `lib/` (as `fx/chirp.h` does), not from recordings, and give them a
  switch in Features. In the simulator they play on the computer's
  speakers, or with `STOPWATCH_SOUND_OUT=<file.wav>` while saving frames
  they are written in step with the frames.
- Motion works the same way as the microphone. A pattern that reacts to the watch being tilted,
  turned or shaken overrides `usesMotion()` and reads `FrameInfo::gravity`:
  which way loose things inside the watch are pulled, in g, along the screen's
  axes (x right, y down the screen, z into it). `App` reads the accelerometer
  through `platform::readGravity` only while such a pattern is showing; the
  others are told the watch is upright and still. The sign of each axis is
  settled in one place, `readGravity` in `platform/device/`. To react to a
  shake rather than a tilt, feed `FrameInfo::gravity` to an `fx::ShakeMeter`
  (`fx/shake.h`), as Tumble does.
- Work that takes a good share of a frame and draws nothing, like Tumble's
  physics, can run on the watch's second core while this one draws:
  `platform::startJob` and `platform::waitForJob`. The app uses only one
  core, and a frame then takes as long as the slower of the two jobs rather
  than both together. Wait for the job before touching anything it uses, as
  `TumblePattern` does at the start of `begin()` and `render()`. The
  simulator runs the job at once, inside `startJob`.
- C++17. No exceptions or RTTI in device code. No heap allocation per frame.

## Hardware

M5Stack StopWatch (SKU C152):

- ESP32-S3R8, dual core at 240 MHz, 16 MB flash, 8 MB octal PSRAM
- 1.75" round AMOLED, 466 x 466, capacitive touch
- Two buttons (A, B) plus a power button
- 6-axis motion sensor, real-time clock, vibration motor
- Microphone, audio codec and speaker
- 450 mAh battery, USB-C (native USB serial and JTAG)

A full-screen 16-bit frame is about 434 KB, so the canvas lives in PSRAM.

## Build notes

- Device builds use the pioarduino platform (Arduino core 3.x). The stock
  PlatformIO `espressif32` platform only provides core 2.x.
- Library versions are pinned in `platformio.ini`. M5GFX is listed before
  M5Unified on purpose: otherwise M5Unified's own requirement pulls in a
  second, newer M5GFX.
- The simulator builds its own 466 x 466 SDL display instead of using
  M5Unified's desktop mode, which does not know this watch's screen size.
- Motion is read through M5Unified's `M5.Imu`, once a frame. M5Unified 0.2.29
  has no axis table entry for this watch, and its sensor sits a quarter turn
  round from the screen: the sensor's x runs down the screen (checked on the
  watch) and its y to the screen's right (worked out from that, assuming z
  comes out of the screen). `readGravity` turns the reading into the screen's
  axes.
- M5Unified 0.2.29 sets the ES8311's ADC high-pass (register 0x1C) to 0x64
  on this watch, cutting below about 200 Hz. Update 36 opened it to 0x6A
  (DC only) and rewrote the beat tracker; on a real watch the beat got much
  worse, so update 38 put both back. Leave 0x64 alone unless it is tried on
  a watch first.
- Sound is captured through M5Unified's `M5.Mic` at 16 kHz, the rate it sets
  the watch's ES8311 codec up for. That gives patterns frequencies up to 8 kHz.
- The FFT is our own (`fx::Fft`) so that the watch, the simulator and the unit
  tests all run the same code. ESP-DSP has a faster one and comes with the
  Arduino core, but only builds for the watch.
- Settings live in the flash's NVS partition (0x9000 to 0xDFFF, the same in
  `partitions-puck.csv` since update 69 as in `default_16MB.csv` before), through the Arduino core's `Preferences`. Uploading
  with `pio` or `flash.sh` writes the bootloader, partition table, boot_app0
  and firmware around it and leaves it alone, so settings survive a re-flash.
  They are lost by erasing the flash (`pio run -e stopwatch -t erase`), by
  writing a single merged image at 0x0 (`firmware.factory.bin`, or restoring
  M5Stack's own firmware), or by a partition table that moves nvs (update 69's keeps it in place).
- The simulator needs SDL2 (`brew install sdl2` on macOS).
- The ESP32 platform needs Python 3.10 to 3.14 and `git` on the PATH. The
  Python that macOS ships is 3.9, so `flash.sh` brings its own: it downloads
  uv, Python, PlatformIO and the ESP32 toolchain into `~/.stopwatch-flash` and
  builds with those. CI builds the firmware through it.
- `flash.sh` never uses `~/.platformio`. The ESP32 platform deletes the `penv`
  folder there whenever a different Python version runs it, which would break
  an installed PlatformIO. To try the script as a clean machine would, run it
  with `HOME` set to an empty folder.
