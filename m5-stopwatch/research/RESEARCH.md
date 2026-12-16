# M5Stack StopWatch research

One shared file for everything learned about the M5Stack StopWatch (SKU C152)
and what can be built around it: the watch itself, print files, add-ons,
other people's projects. Several chats read and edit it.

**How to edit (for any chat or person):**
- Add to the section it belongs in; start a new section if none fits.
- Give every item its link, and the month it was found or checked.
- Say what is checked and what is only reported. Nothing here has been
  printed, built or flashed by us unless it says so.
- Don't delete someone else's entry; mark it as out of date and say why.
- Add a line to the log at the bottom saying what changed.
- No em dashes (the owner's rule); use " - " if a dash is needed.

Latest version: https://github.com/jwinco/Noodling/blob/main/m5-stopwatch/research/RESEARCH.md

## The watch

- ESP32-S3R8, 16 MB flash, 8 MB PSRAM, 1.75 in round AMOLED (466 x 466)
  with touch, two buttons plus power, 6-axis motion sensor (BMI270),
  real-time clock, vibration motor, microphone and speaker (ES8311 codec),
  450 mAh battery, USB-C. About US$45.
- Size: 51.95 mm across, 15.5 mm thick (M5Stack's drawing). Three printed
  cases checked in December 2026 use a pocket of 52.2 to 52.65 mm.
- Two M2 screws on the back, 40 mm apart.
- [Official docs](https://docs.m5stack.com/en/core/StopWatch),
  [factory restore](https://docs.m5stack.com/en/guide/stopwatch/restore_factory),
  [factory firmware source](https://github.com/m5stack/M5StopWatch-UserDemo).

## Things the watch has that we hadn't used

- **Four magnets in its back.** M5Stack calls it a "rear magnetic attachment
  design". A community case (kawacci, below) says they are 6 x 3 mm discs,
  and the CounterClock desk stand the owner was sent has four 6.2 mm holes on
  a 25 mm square around the middle, which fits. Their poles and strength
  aren't published. Our magnet holders put the big magnet 2 mm under the
  back, so glue it the way that pulls the watch down (hold a loose magnet to
  the watch's back first and see which face it clicks to).
- **Strap holes.** The back has holes for a strap; M5Stack sells no strap.
- **A lanyard hole.**
- **Grove port (PORT.A):** HY2.0-4P with GND, 5V, G10, G11. Its 5 V is
  switched on and off by the power chip (`EXT_5V_EN`). One GitHub issue says
  `pins_arduino.h` and M5Unified disagree on which pin is SDA and which SCL,
  so check before wiring.
- **Rear expansion bus:** two rows of 2.54 mm header pads, 7 and 6 pins. The
  full pin table is on M5Stack's StopWatch page. One pin is labelled 5V on
  the first hardware version but is the battery pin on v1.0.1: check which
  revision you have before connecting power there.
- In the box: only the watch. No strap, cable or stand.

## Battery: what the watch actually draws

M5Stack measured it (power-test firmware in
[take20m/M5StopWatch-Watch](https://github.com/take20m/M5StopWatch-Watch)),
at 3.7 V:

| What it's doing | Current |
|---|---|
| Normal use, screen 50%, redrawn once a second | 46 mA |
| Screen 100%, all white | 154 mA |
| Wi-Fi connected, nothing else | 106 mA |
| Everything at once (screen drawing, sound, vibration, radio on) | 286 mA |
| Deep sleep | about 0.05 to 0.09 mA |
| Off | 0.009 mA |

The battery is 450 mAh. The Party Puck redraws about 60 times a second
with the microphone and radios on, so it will sit between the first and last
rows: roughly 2 to 4 hours, longer on dark shows. That is an estimate, not
measured. Black pixels cost nothing on this screen, so mostly black shows
and a lower brightness stretch it most.

## Print files

| Design | What it is | Where |
|---|---|---|
| Wrist watch case "elegant" | Snap-in cage with strap lugs | [Printables 1931426](https://www.printables.com/model/1931426-m5stack-stopwatch-wrist-watch-case); our magnet holders are made from it |
| CounterClock M5 Case v2 | Desk stand; four 6.2 mm holes for the back magnets, screw holes 40 mm apart | File the owner was sent, December 2026; source unknown |
| Magnetic Grip Case (yetzt) | Magnetic case for a better grip | [Printables 1747065](https://www.printables.com/model/1747065-m5stack-stopwatch-magnetic-grip-case) |
| Case Stand (AILog) | Opens like a case, folding stand behind; takes a MagSafe magnet sheet; PETG, about 45 minutes | [MakerWorld 3042009](https://makerworld.com/en/models/3042009-m5stack-stopwatch-case-stand) |
| StopWatch TPU Case | Flexible bumper, buttons and ports open | [MakerWorld 3456643](https://3dgo.app/models/makerworld/3456643) |
| Wrist-watch mount and protector (kawacci) | Uses the watch's own back magnets and strap holes; STL and STEP; README in Japanese | [kawacci/m5-stopwatch-watch-case](https://github.com/kawacci/m5-stopwatch-watch-case) |
| Our magnet holders | Made from the "elegant" case: for one 2 in x 1/8 in magnet, or 1.26 in x 1/8 in N52 (one or two stacked), each with a cup worn inside clothing | [hardware/wristcase-magnet](../hardware/wristcase-magnet/) |
| Wristwatch kit (take20m) | Band adapter for standard 22 mm straps, charging stand at 25 degrees | [take20m/M5StopWatch-Watch](https://github.com/take20m/M5StopWatch-Watch) (`3d-print/`, per its listing; the repo now shows power tests) |
| More | Search pages that collect StopWatch models | [yeggi](https://www.yeggi.com/q/m5stack+stopwatch/), [MakerWorld M5Stack](https://makerworld.com/en/more-models/m5stack-3d-print-model-download) |

Check each one's licence before sharing changed versions.

## Add-ons that plug into the Grove port

Ideas for the Party Puck; none tried. The port gives 5 V and two pins.

- **RGB LED Unit or a short LED strip/ring** (SK6812, like NeoPixels): lights
  around the Puck or on a hat, driven in time with the beat. The most direct
  fit for a rave totem.
- **Heart rate unit** (MAX30100): real pulses for the Heartbeat app instead
  of tapping.
- **GPS unit** (AT6668): real distance and direction for Find and Crew.
- **LoRa** (SX1262 units): crew messages over a kilometre or more, where
  ESP-NOW reaches about 100 m. Bigger and power-hungry.
- Anything else from [M5Stack's units list](https://docs.m5stack.com/en/products?id=unit-sensor).

## Sister device: TriviaPOD

[M5Stack TriviaPOD](https://docs.m5stack.com/en/core/TriviaPOD) (TP-01-A)
is the same watch inside (ESP32-S3R8, 1.75 in 466 x 466 round AMOLED, 450
mAh, motion sensor, vibration) sold as a pocket quiz game, with 32 MB of
flash instead of 16, but no Grove port or rear bus. The Party Puck would
likely run on it with small changes; unchecked whether it has a microphone.

## New firmware and apps (since the first round)

| Project | What it does |
|---|---|
| [GOROman/vibewatch](https://github.com/GOROman/vibewatch) | The most popular one (159 stars): a wrist controller for AI coding, made for M5Stack's 2026 contest |
| [LegendaryLionMan](https://github.com/LegendaryLionMan?tab=repositories) | A run of StopWatch apps: a Casio F-91W watch face at about 49 frames a second, a Winamp-style web radio, an 8-bit virtual pet with 10 species, a stocks watch, and a starter template |
| [3110/M5WatchClicker](https://github.com/3110/M5WatchClicker) | Presentation remote and talk timer; a contest winner |
| [KeijiTokunaga/m5stack-stopwatch-medaka](https://github.com/KeijiTokunaga/m5stack-stopwatch-medaka) | A fish tank that tilts with the watch (PlatformIO, M5Unified, like ours) |
| [omiya-bonsai/STOPWATCH-FluidBox](https://github.com/omiya-bonsai/STOPWATCH-FluidBox) | Fluid simulation that sloshes with tilt: an idea for a light show |
| [patrickaes/StopWatchOS](https://github.com/patrickaes/StopWatchOS) | Launcher and apps focused on battery life (MIT) |
| [aigamoid/pulsedial](https://github.com/aigamoid/pulsedial) | Spotify remote |
| [NaohiroIIDA/M5ClaudeWatch](https://github.com/NaohiroIIDA/M5ClaudeWatch) | Approve Claude Code requests from the wrist |
| [kentar0kozai/sky-theater](https://github.com/kentar0kozai/sky-theater) | Tells you when the space station will fly over tonight |
| [lukucz/bullseye-c152](https://github.com/lukucz/bullseye-c152) | Spirit level for a drill |
| [57-TechSolutions/Olympus-Air-A01-M5View-Stopwatch](https://github.com/57-TechSolutions/Olympus-Air-A01-M5View-Stopwatch) | Camera viewfinder and remote |
| [pocket-nexus/pocket-chara](https://github.com/pocket-nexus/pocket-chara) | Animated anime companion characters |
| [rodbegbie/stopwatch-screensaver](https://github.com/rodbegbie/stopwatch-screensaver) | Classic xscreensaver animations: more light show ideas |
| [mikroverk/esp32sim](https://github.com/mikroverk/esp32sim) | An ESP32 emulator that added the StopWatch: runs real firmware in a browser |

Earlier finds (first search, December 2026):
[robustonian/M5StopWatch-Flux](https://github.com/robustonian/M5StopWatch-Flux)
(particle engine),
[saccofrancesco/mimo](https://github.com/saccofrancesco/mimo) (animated avatar),
[jacobe603/m5stack-stopwatch-reference](https://github.com/jacobe603/m5stack-stopwatch-reference)
(hardware-verified notes),
[flore2003/m5-stopwatch](https://github.com/flore2003/m5-stopwatch) (factory
flash backup and restore),
[stormwiwormPI/bruce-m5stack-stopwatch](https://github.com/stormwiwormPI/bruce-m5stack-stopwatch)
(security tools),
[pocket-nexus/m5stack-firmware](https://github.com/pocket-nexus/m5stack-firmware)
(JavaScript apps),
[ciniml/stackchan-idf](https://github.com/ciniml/stackchan-idf) (voice
character); more in [other-builds.md](other-builds.md). All StopWatch
projects: [github.com/topics/m5stack-stopwatch](https://github.com/topics/m5stack-stopwatch).

Still no other music visualizer or beat-reactive build turned up: the Party
Puck ([m5-stopwatch](../)) appears to be the only one.

## Where the watches come from

- WorkOS handed StopWatches out as the badge at its init() 2026 conference,
  with its own firmware ([workos.com/init/badge](https://workos.com/init/badge)).
  Some people in the community got theirs that way.
- M5Stack's [Global Innovation Contest 2026](https://m5stack.com/global-innovation-contest-2026/results)
  had 255 entries; StopWatch winners include ToiCamera (a wearable AI
  camera), M5WatchClicker and the 5-second challenge robot.

## Official watch kit (not for this watch)

M5Stack's [Stick Watch Accessory Kit](https://docs.m5stack.com/en/accessory/Stick_Watch_Accessory_Kit)
(nylon strap, spring bars, watch mount, LEGO and wall mounts) is for the
M5Stick series, not the StopWatch.

## Ideas to look into

(Add ideas here, with who suggested them and when.)

## Log

- 2026-12-07: first search, firmware projects ([other-builds.md](other-builds.md)).
- 2026-12-16: wider search: back magnets, ports, battery use, print files,
  add-ons, TriviaPOD, newer firmware. File made the shared research file.
