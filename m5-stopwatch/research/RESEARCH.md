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
- Owner standing instruction (2026-12-16): log new Party Puck hardware, accessory, wiring, firmware and related maker research as it is found, including unresolved checks. Do not claim a test or verification that was not performed.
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
  aren't published. Justin's backer (December 2026) holds its 1.26 in magnet right
  against the back, so put it in the way that pulls the watch down (hold a
  loose magnet to the watch's back first and see which face it clicks to).
  *Update (Claude, 2026-12-16):* M5Stack's own size drawing
  ([C152-StopWatch-model-size.pdf](https://m5stack-doc.oss-cn-shenzhen.aliyuncs.com/1242/C152-StopWatch-model-size.pdf))
  shows four 5 mm circles on a 25.46 mm square on the back. That matches
  ToiCamera's 5 mm figure (below), not the 6 mm community estimate. The
  drawing doesn't label them as magnets, and gives no thickness or strength.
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
  *Correction (Claude, 2026-12-16), from the
  [official page](https://docs.m5stack.com/en/core/StopWatch):* the pin is
  number 14. On v1.0 it is a **5V IN** (external power input), but some
  v1.0 stickers wrongly print **BAT** on it. On v1.0.1 (released 27 August
  2026) it really is **BAT**. So the sticker alone can't tell you which you
  have. M5Stack: "Never connect a battery to it" on v1.0.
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

### Power notes and proposed measurements (GPT, December 2026)

- Clarification: black AMOLED pixels emit no light, but the panel electronics, CPU, microphone and radios still draw power. The 2-4 hour estimate above is not a measured Party Puck runtime.
- Proposed test: log battery runtime and USB input power at matched brightness for quiet clock, dark visualizer, bright visualizer, microphone on/off and crew radio on/off. A USB meter measures input, not directly internal battery current; charging and conversion losses confound the result. Record hardware revision, firmware commit, brightness, ambient conditions and battery state. Reference: [official C152 hardware](https://docs.m5stack.com/en/core/StopWatch), [power-test project](https://github.com/take20m/M5StopWatch-Watch).
- Pocket power bank (5000 mAh, estimated $15-30) and short flexible USB-C cable: verify charging while running, low-current auto-off and strain relief. Do not parallel the internal lithium cell or inject power into the rear bus. Enclosed external batteries preferred. Reference: [Anker power banks](https://www.anker.com/collections/power-banks). Not tested.

## Print files

| Design | What it is | Where |
|---|---|---|
| Wrist watch case "elegant" | Snap-in cage with strap lugs | [Printables 1931426](https://www.printables.com/model/1931426-m5stack-stopwatch-wrist-watch-case); our magnet holders are made from it |
| CounterClock M5 Case v2 | Desk stand; four 6.2 mm holes for the back magnets, screw holes 40 mm apart | File the owner was sent, December 2026; source unknown |
| Magnetic Grip Case (yetzt) | Magnetic case for a better grip | [Printables 1747065](https://www.printables.com/model/1747065-m5stack-stopwatch-magnetic-grip-case) |
| Case Stand (AILog) | Opens like a case, folding stand behind; takes a MagSafe magnet sheet; PETG, about 45 minutes | [MakerWorld 3042009](https://makerworld.com/en/models/3042009-m5stack-stopwatch-case-stand) |
| StopWatch TPU Case | Flexible bumper, buttons and ports open | [MakerWorld 3456643](https://3dgo.app/models/makerworld/3456643) |
| Wrist-watch mount and protector (kawacci) | Uses the watch's own back magnets and strap holes; STL and STEP; README in Japanese | [kawacci/m5-stopwatch-watch-case](https://github.com/kawacci/m5-stopwatch-watch-case) |
| Our magnet holders | Out of date (2026-12-19): made from the "elegant" case, for one 2 in x 1/8 in magnet or 1.26 in x 1/8 in N52, each with a cup. The owner reports they didn't print right; their files were taken out (still in git history, up to commit 0c83be3). Replaced by Justin's backer, below | Pictures: [renders/old-wristcase-holder](../hardware/renders/old-wristcase-holder/) |
| Justin Belcher's backer (2026-12-19) | 5 mm printed disc screwed on with the watch's own two screw holes (2 mm longer M2 screws); a pocket for one 1.26 in x 1/8 in N52 magnet against the back; a second magnet inside clothing. PLA, Bambu X1C file. The owner's choice; not yet checked how well it holds by us | [hardware/justin-backer](../hardware/justin-backer/) |
| Wristwatch kit (take20m) | Band adapter for standard 22 mm straps, charging stand at 25 degrees | [take20m/M5StopWatch-Watch](https://github.com/take20m/M5StopWatch-Watch) (`3d-print/`, per its listing; the repo now shows power tests) |
| Official StopWatch outer model (M5Stack) | STL only (no STEP), 51.95 mm across, 15.0 mm body; four 5 mm pockets on the back about 3.3 mm deep; repo licence MIT. Best base for our own cases. Checked 2026-12-16 | [M5_Hardware C152 Structures](https://github.com/m5stack/M5_Hardware/tree/master/Products/C152_StopWatch/Structures) |
| More | Search pages that collect StopWatch models | [yeggi](https://www.yeggi.com/q/m5stack+stopwatch/), [MakerWorld M5Stack](https://makerworld.com/en/more-models/m5stack-3d-print-model-download) |

Check each one's licence before sharing changed versions.

### Print-file licensing and mount design (GPT, December 2026)

- [Kawacci wrist mount](https://github.com/kawacci/m5-stopwatch-watch-case): prior GPT review found README MIT statement and editable STEP files, with 20/22/24 mm band options. Verify license coverage of specific CAD files and retain copyright/license before redistribution. [Take20m](https://github.com/take20m/M5StopWatch-Watch) repository MIT wording was reported to cover source code; CAD coverage not established.
- Elegant, Yetzt, AILog, TPU bumper and CounterClock licenses remain unverified; do not assume publicly downloadable means remix redistribution is permitted. In particular check [Elegant case](https://www.printables.com/model/1931426-m5stack-stopwatch-wrist-watch-case) before distributing derived magnet holders. Independent CAD from measured hardware dimensions is an alternative. No license was newly verified in this edit.
- Proposed universal removable cradle: replaceable magnetic, webbing, hat, wrist and totem attachments; TPU grip, PETG body, port/button clearance, secondary tether, encapsulated magnets. Consider rounded steel inner backing rather than opposed stacked magnets; compare holding and release force through actual garments, test dynamic loads and sweat, ensure no sharp edges. Strong magnets pose pinch and implant-interference risks; [FDA magnet guidance](https://www.fda.gov/radiation-emitting-products/cell-phones/magnets-cell-phones-and-smart-watches-may-affect-pacemakers-and-other-implanted-medical-devices). Estimates $5-12 for cradle, $3-10 for attachments, $8-20 for wrist strap. Not built.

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

### Expansion candidates and cautions (GPT, December 2026)

| Candidate / link | Proposed use | Estimated project cost / difficulty | Check first |
|---|---|---|---|
| [Adafruit 24 RGB NeoPixel ring #1586](https://www.adafruit.com/product/1586) | Removable illuminated Halo | $20-35 / moderate | Reported 66 mm OD, 52.5 mm ID, about 0.275 mm radial clearance on 51.95 mm watch; pads, button and cable clearance. Verify physical dimensions. 5 V separate supply, suitable 3.3-to-5 V data level shift and shared ground. |
| [M5Stack SK6812 strip](https://shop.m5stack.com/products/sk6812-rgb-led-flex-strip) | Hat or backpack lighting | $15-35 / moderate | Exact strip voltage, current, pin allocation, cable strain relief. |
| [WLED](https://kno.wled.ge/) | Independent wireless totem or fiber-optic light controller | $25-60 / moderate | Separate battery, communication latency, radio coexistence, offline operation. |
| [C6L Meshtastic unit](https://shop.m5stack.com/products/m5stack-c6l-unit-for-meshtastic-sx1262-esp32-c6) | Long-range crew messages | $23-40/person / advanced | ESP32-C6 + SX1262 reported, no GPS; confirm US region/frequency, serial protocol, antenna, supply and privacy. Range not guaranteed. |
| [GPS/BDS AT6668](https://shop.m5stack.com/products/gps-bds-unit-v1-1-at6668) | Save camp location and return | $10-20 / moderate | UART reported 115200 baud; check pins and power. GPS course requires movement; no built-in magnetic compass confirmed. |
| [Heart Unit MAX30100](https://docs.m5stack.com/en/unit/heart) | Pulse visualizer | $10-20 / moderate | I2C pins, skin contact and motion artifacts; entertainment only. Alternative: BLE heart-rate strap, check GATT and radio coexistence. |
| [M5Stack units catalogue](https://docs.m5stack.com/en/products?id=unit-sensor) (UWB candidate) | More precise friend ranging | $25-50/person / advanced | Exact module, regional compliance, two-way ranging protocol, power; distance alone is not direction. |

These are research leads from the accessory discussion, not new bench tests or confirmed compatibility. Cost ranges are planning estimates, not current quotes. Grove 5 V current limit and revision-specific rear pinout are unresolved. Do not draw LED power from the watch until verified. Conservative 60 mA/pixel estimate gives 1.44 A for 24 RGB pixels at full white (actual parts vary); [NeoPixel power guide](https://learn.adafruit.com/adafruit-neopixel-uberguide/powering-neopixels). Separate enclosed 5 V supply preferred; avoid backfeeding watch. Check level shifter and common ground. For crew location sharing use opt-in private communication and no safety-critical navigation claims.

### Removable Grove Halo wiring (GPT, 2026-12-16)

- [Adafruit 24 RGB ring #1586](https://www.adafruit.com/product/1586) and [NeoPixel power guidance](https://learn.adafruit.com/adafruit-neopixel-uberguide/powering-neopixels/) checked December 2026. Proposed removable printed bezel with short HY2.0-4P pigtail soldered to accessory, no soldering to watch. Check button/USB/Grove clearance and actual ring ID/OD before printing.
- [C152 port documentation](https://docs.m5stack.com/en/core/StopWatch): proposed black GND, red switched 5 V, yellow G10 data, white G11 unused; verify physical pin order and cable colors with documentation/meter, confirm GPIO availability in firmware. NeoPixel DIN (not DOUT) through 5 V-powered 74AHCT125 or equivalent suitable one-way logic buffer, common ground, 300-500 ohm series resistor close to DIN; tie buffer enable to valid state, decouple IC. 500-1000 uF capacitor rated >=6.3 V across ring supply, observe polarity. Insulate unused wires. Power down before plugging/unplugging.
- Preferred initial prototype: separate regulated 5 V supply with current limiting, ring and shifter powered from that supply; watch Grove red wire disconnected and insulated, common ground and data only. Do not backfeed either device; prevent data driving unpowered ring/buffer, follow power sequencing. Direct Grove power NOT approved until M5PM1/board rail current limit, transient behavior and battery load verified. Firmware brightness cap alone does not establish electrical safety. Capacitor inrush also matters.
- Conservative full white estimate 24 x 60 mA = 1.44 A; 10/25/50% nominal PWM gives ~144/360/720 mA plus idle overhead, not measurements or guaranteed limits. Actual ring revision, color, idle draw and firmware scaling affect current. Bench test before wearable use. Approximate parts: ring $17, short Grove cable $2-4, buffer $2-5, resistor/capacitor $1-2, plus power source and printed bezel. Estimates not quotes.
- Firmware concept: Halo setting, independent brightness/current budget, active visualizer palette, traveling beat waves, optional crew sync, quiet ambient mode; avoid extra flashing and preserve offline festival use. No code or hardware built by this entry.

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

## JARVIS-style assistant and related maker projects (GPT, 2026-12-16)

### Spencer Ryan / @thespenceryan

Likely match for owner's JARVIS build: [original YouTube video](https://www.youtube.com/watch?v=kC4Ojx1rPSw), [Instagram original](https://www.instagram.com/p/Dfua7qUxDjh/), [TikTok post](https://www.tiktok.com/@thespenceryan/video/7708034689239403790), [public caption mirror](https://imginn.com/p/Dfua7qUxDjh/), [auto-transcript](https://savedthat.app/transcript/instagram/Dfua7qUxDjh). Reported November 2026. Creator describes buying C152 from DigiKey, using Claude Code to create firmware plus a Hermes Agent plugin, and a pet on the display as the interaction surface. First local Wi-Fi connection, then automatic BLE fallback to a nearby PC and return to Wi-Fi, then optional TailTiny/Tailscale remote access over available Wi-Fi. Creator reports model routing between Qwen 3.8 27B for simpler tasks and GPT-OSS 120B for complex work; model names as reported, not independently benchmarked. AI computation is on external server, not ESP32. No cellular or offline LLM capability established. Caption publishes prompts, not source code; no public repo attributable to this exact build found in this search, no code redistribution license confirmed. Do not conflate with other Hermes projects.

Related same-maker project: [Building a second brain](https://www.youtube.com/watch?v=eeJcKl72qoQ), [transcript](https://savedthat.app/transcript/instagram/DgYVu3gRPA1), December 2026. Reports Hindsight memory, Obsidian knowledge store and Hermes/local models on a server with unified memory/CUDA. Relevant to shared agent context and personal knowledge retrieval. Exact server hardware, implementation, repo and licensing not confirmed. Creator channel: [YouTube](https://www.youtube.com/@thespenceryan), [Instagram](https://www.instagram.com/thespenceryan/). No exhaustive creator project inventory claimed.

### Independent reproducible alternatives (not attributed to Spencer)

- [Adolanium Hermes Gadget SDK](https://github.com/Adolanium/hermes-gadget-sdk), [C152 hardware documentation](https://github.com/Adolanium/hermes-gadget-sdk/blob/main/docs/hardware.md), [physical validation](https://adolanium.github.io/hermes-gadget-sdk/docs/hardware-validation.html), [supported hardware](https://adolanium.github.io/hermes-gadget-sdk/docs/supported-hardware.html), [Hermes plugin marketplace](https://hermes-agent.nousresearch.com/marketplace/gadget). Documented C152 voice/text client, blue key or touch hold to talk, yellow cancel, red screen toggle, on-board audio, Wi-Fi server connection, pairing and update mechanism. Plugin requires Hermes Agent >=0.21.6 and configured STT/TTS for voice. Hardware report describes ESP-IDF 6.1.0 / PlatformIO 6.2.0, 16 MiB factory backup, local app binaries ~1.683-1.689 MB and ~17% OTA slot free on its own partition layout; do not compare directly to Party Puck's 6.25 MiB app partition. This is a different firmware and framework; no Party Puck merge tested. [Allinnb earlier C152 port](https://github.com/allinnb/hermes-gadget-sdk/blob/main/STOPWATCH.md). Check licenses before reusing individual files/dependencies. Do not flash a merged binary or erase settings without backup.
- [TailTiny lead](https://github.com/Asimmimx/tailtiny), [Microlink](https://github.com/CamM2325/microlink), [ESPHome Tailscale](https://github.com/Csontikka/esphome-tailscale): embedded VPN projects, not confirmed to be Spencer's exact revision. Microlink advertises ~100 KB SRAM usage; benchmark actual runtime heap, TLS/audio and radio coexistence rather than assume fit. Consider phone/server gateway instead of on-watch VPN. No remote access without working network; BLE fallback requires nearby compatible host/bridge.
- Additional new StopWatch leads: [Kiro StopWatch](https://github.com/vokako/kiro-stopwatch) BLE HID, sensors, animated ghost and macOS bridge; [M5Stack toys](https://github.com/sindney/m5stack_toys) multi-app launcher with bubble level and badge slideshow; [MQTT counter](https://github.com/slochewie/M5StopWatch-MQTT-Counter), [community discussion](https://www.reddit.com/r/M5Stack/comments/1tzyifx/m5stack_stopwatch_mqtt_counter_app/) useful for Home Assistant-style messaging; [Muse reconnect community report](https://www.reddit.com/r/MuseAgent/comments/1yjticp/m5stack_connectionwake_delays/) reports 30 seconds to almost 3 minutes after sleep, anecdotal, not our hardware. Inspect actual licenses, protocols and current repos before copying.

### Party Puck assistant concept (not implemented)

Separate optional Home/JARVIS mode or independent firmware, never require cloud for festival visuals. Start with push-to-talk over authenticated LAN to a local server, explicit recording indicator, bounded recording, text/audio response and animated companion state; later BLE phone/PC fallback and remote connection via authenticated private network. Use opt-in Home Assistant actions and confirmations for consequential commands. Store credentials privately, not in public GitHub, avoid always-listening and ambient recordings. No assumption of offline AI inference on C152. Measure internal heap, PSRAM, flash, connection recovery, latency, audio buffering, current draw and ESP-NOW/BLE/Wi-Fi coexistence before integration. Links above are investigation starting points, not verified compatibility with our firmware. Keep shared research updated for future GPT/Claude/Codex sessions.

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

### GPT accessory and software ideas (December 2026)

All are proposed, not implemented by this research entry. Costs exclude tools, Puck, shipping and tax.

| Idea | Estimated cost / difficulty | Reference or next check |
|---|---|---|
| Universal locking cradle, TPU bumper, tether | $5-12 / easy | [C152 dimensions](https://docs.m5stack.com/en/core/StopWatch); measure fit and retention |
| Hydration-pack/MOLLE clip, curved hat mount, pendant with breakaway lanyard | $3-10 each / easy | [Justin's backer](../hardware/justin-backer/); independent CAD or license clearance, dynamic load test |
| PowerBack removable enclosed USB battery holder | $15-30 / moderate | [C152 charging](https://docs.m5stack.com/en/core/StopWatch); low-current auto-off, cable clearance, heat |
| Angled USB-C dock / four-six Puck crew charging station | $5-15 / $30-60; easy/moderate | [Take20m stand lead](https://github.com/take20m/M5StopWatch-Watch); validate connector alignment, total charger capacity, ventilation |
| Halo, wireless hat/backpack/totem lighting | $20-60 / moderate | [NeoPixel](https://www.adafruit.com/product/1586), [WLED](https://kno.wled.ge/); see expansion table |
| Living aquarium, Liquid Light, Gravity Galaxy, Firefly Jar | $0 / moderate | [Medaka](https://github.com/KeijiTokunaga/m5stack-stopwatch-medaka), [FluidBox](https://github.com/omiya-bonsai/STOPWATCH-FluidBox), [Flux](https://github.com/robustonian/M5StopWatch-Flux); inspect licenses and benchmark |
| Social pet, festival passport, digital Kandi collectibles, collective art | $0 / moderate-advanced | [Party Puck](../); opt-in exchange, stable protocol, bounded storage |
| Crew proximity/vibration, silent messages, meetup timer, lost-and-found QR | $0 / easy-moderate | [Party Puck](../); audit existing features before duplicating, owner-approved contact details; RSSI not bearing |
| Camp mode, Home Assistant dock, battery endurance mode | $0 / easy-moderate | [StopWatchOS](https://github.com/patrickaes/StopWatchOS), [take20m](https://github.com/take20m/M5StopWatch-Watch); low power and authenticated local integration |
| DJ/media remote | $0 / moderate | [pulsedial](https://github.com/aigamoid/pulsedial); verify Bluetooth profile and coexistence |

Suggested bench tools: digital calipers ($12-25), USB power meter ($12-25), multimeter ($15-30), spring scale ($8-15), flexible silicone wire ($8-12), HY2.0-4P cables ($5-10), PETG/TPU ($15-30 per spool), M2/M3 hardware ($8-15). Verify actual prices before purchase.

Priority: measure power and fit, universal cradle/tether, pocket power bank, charging dock, Halo, independent lighting, GPS, then long-range crew radio. Software work should maintain true-black OLED artwork, autonomous motion and the established music-response rules. GPT experimental branch documents rendering and resource tracking separately: [GPT handoff](https://github.com/jwinco/Noodling/blob/gpt-party-puck/m5-stopwatch-gpt/GPT-HANDOFF.md). Review both branches before adding overlapping features. No firmware or CAD changes made by this research update.

### Ranked opportunities from the primary-source check (Claude, 2026-12-16)

Best first. None started; details in "Primary-source hardware check" below.

1. **Grove power test first:** on a real watch with nothing plugged in, check whether the Grove 5 V is on at start and what voltage it gives. Free, and settles the on/off conflict between two community reports.
2. **Screen size:** confirm 466 vs 468 pixels on the watch; a mismatch could put shows slightly off centre.
3. **Magnet holders from the official model:** rebuild them on M5Stack's MIT STL and the 5 mm pockets on a 25.46 mm square, so they can be shared freely.
4. **Small light first:** M5Stack's 3-LED RGB Unit, or the 35-LED cat-ear Unit Neco, on its own battery, before the 24-LED ring.
5. **Crew sync:** study CrowdClock's self-syncing badges for keeping the crew in step (idea only; no licence, so no copying).
6. **Optional extras:** a "buzz when your computer needs you" mode like agentlink, and a trackpad-style DJ remote.
7. **Fast charging and wake-on-plug:** bench test later; no firmware changes yet.

## Additional mounting, retail and project scouting (GPT, 2026-12-16)

### Mechanical discoveries
- [ToiCamera](https://www.hackster.io/takeotani/toicamera-a-stopwatch-ai-camera-that-tells-what-it-sees-ec5715): indexed project description reports a printed rear plate using two M2 bosses at 40 mm pitch, LEGO Technic-compatible holes 4.8 mm diameter on 8 mm pitch, and 7.8 mm beam thickness. Useful for modular totem/hat/accessory mounts ($2-6 estimated print materials). Full project page could not be opened, files/license not confirmed. Author reports four 5 mm magnets on 25.46 mm square, conflicting with earlier community 6 mm estimate; measure actual magnets/centers and revision rather than choosing either value.
- [Garmin mount finished enclosure](https://www.reddit.com/r/M5Stack/comments/1w151jo/got_the_m5_stopwatch_open/), [disassembly discussion](https://www.reddit.com/r/M5Stack/comments/1vuo9nd/how_do_i_open_the_m5stack_stopwatch/), [cycling build](https://www.reddit.com/r/esp32/comments/1voq1k2/cycling_computer/): maker reports custom C152 enclosure with Garmin-style mount and planned GPS. No public CAD/license confirmed. Prefer external cradle with a replaceable commercial quarter-turn interface rather than opening watch; $5-15 estimated interface cost. Test retention and use tether.
- [Take20m Japanese writeup, Dec 1](https://zenn.dev/jigjp_engineer/articles/m5stack-stopwatch-watch): actual firmware and printed adapter project, charging stand mode, wrist wake, daily NTP sync. Reports ~0.7 s wake and any-motion plus pose check more reliable in small test than BMI270 built-in wrist wake. [Official power demo](https://github.com/m5stack/M5StopWatch-PowerDemo) cited by author as MIT. Relevant battery-saving reference; not a Party Puck benchmark.
- [Kawacci](https://github.com/kawacci/m5-stopwatch-watch-case) README confirms reverse modelling from manufacturer STL; [creator social account](https://x.com/kawacci) worth scouting for folding stand prototypes (indexed social mirror describes locking hinge, sideways insertion and M3 countersunk steel receiver change; actual release/permission unconfirmed). [Official hardware repository](https://github.com/m5stack/M5_Hardware) and [issues](https://github.com/m5stack/M5_Hardware/issues) useful for CAD leads; exact current StopWatch file and license coverage not verified in this pass. No new third-party CAD reuse clearance.
- Retail C152 sources found: [DigiKey 2221-C152-ND](https://www.digikey.com/en/products/detail/m5stack-technology-co-ltd/C152/29706270), [OpenELAB](https://openelab.com/products/m5stack-stopwatch-dev-kit-esp32-s3), [MTools Tec](https://shop.mtoolstec.com/product/m5stack-stopwatch-esp32-s3-round-amoled-touch-development-board), [official store](https://shop.m5stack.com/products/m5stack-stopwatch-dev-kit-esp32-s3). Current delivered cost and stock not confirmed. No confirmed ready-made C152-specific screen protector, strap or bumper retail listing found in this pass. Generic 22 mm straps require adapter; generic round protectors must be sized to actual flat exposed glass, not 52 mm enclosure or nominal active display. Check touch sensitivity and edge geometry. Search Printables, MakerWorld, Thingiverse, Thangs, Cults3D, BOOTH, Etsy and AliExpress periodically; search indexing is incomplete.

### Adaptable retail accessories and direct search links (GPT, 2026-12-16)

These are generic shopping leads, not confirmed C152-compatible retail products; prices are rough planning estimates, not checked offers. Use an external cradle and mechanically secured interfaces where practical, verify dimensions and retention, and add a safety tether for festival use.

| Accessory | Estimated cost | Link / fit check |
|---|---|---|
| Garmin quarter-turn adhesive adapter | $5-12 | [Search](https://www.amazon.com/s?k=garmin+quarter+turn+adhesive+adapter); verify adapter standard, diameter, bonding surface and dynamic retention |
| SP Connect twist-lock interface | $15-25 | [Manufacturer](https://sp-connect.com/); verify interface generation, dimensions and lock compatibility |
| MOLLE rotating quick-release clip | $5-15 | [Search](https://www.amazon.com/s?k=molle+rotating+quick+release+clip); match webbing width and printed interface |
| MagSafe-style steel adapter ring | $5-10 | [Search](https://www.amazon.com/s?k=magsafe+metal+adapter+ring); attachment only, does not imply wireless charging; verify holding force |
| Short low-profile right-angle USB-C cable | $5-12 | [Search](https://www.amazon.com/s?k=short+low+profile+right+angle+usb+c+cable); check orientation, clearance, charge current and strain relief |
| Round screen protector film | $5-10 | [Search](https://www.amazon.com/s?k=round+watch+screen+protector+film); measure actual exposed flat glass, check edge and touch response |

Direct model search bookmarks: [Printables](https://www.printables.com/search/models?q=M5Stack%20StopWatch), [MakerWorld](https://makerworld.com/en/search/models?keyword=M5Stack%20StopWatch), [Thingiverse](https://www.thingiverse.com/search?q=M5Stack+StopWatch&type=things), [Thangs](https://thangs.com/search/M5Stack%20StopWatch), [Yeggi](https://www.yeggi.com/q/m5stack+stopwatch/), [Cults3D](https://cults3d.com/), [BOOTH Japan](https://booth.pm/en/search/M5Stack). Also scout [r/homeassistant](https://www.reddit.com/r/homeassistant/) for integrations. Search links are bookmarks, not evidence of available direct-fit products. Check each model's license before remix distribution.

### New project leads
- [M5Ware StopWatch index](https://m5ware.com/?q=stopwatch) showed 22 mixed device results on Dec 16: Trentct KK procedural 60 fps avatar (claimed, useful pet rendering), ochyai compiler-driven Mac simulator with golden frames, digitsisyph Codex Micro BLE control, Moskic Arduino rewrite of factory demo, oliverxing2025 ChronoTrace particle clock, huaxx-lab Codex controller, Jiaranbb voice coding badge, jiangew Agent Bezel, phantom5125 Token Link and styles01 Ollama Meter. These are catalog leads, not individually audited repositories; use index links to locate exact sources/license.
- [M5StarScope](https://github.com/uezo/M5StarScope): virtual telescope with StopWatch, AtomS3R and viewing tube; potential star/sky visualizer, location/time/orientation integration. Inspect sensors and licenses before porting.
- [Backrooms Marble](https://community.m5stack.com/topic/8418/backrooms-marble-后室滚珠-a-tilt-marble-game-for-m5stack-stopwatch-made-by-a-10-year-old): tilt game listed on M5Ware and M5Burner; firmware replaces existing OS, back up first. No source license confirmed.
- [Italic C152](https://app.italic.com/docs/third-party-devices/m5stack-stopwatch): commercial/third-party voice recording firmware streams to iPhone via BLE; relevant to optional assistant UX, not offline festival recording. Privacy/terms/license and interoperability not verified.
- [Hackshop bench counter](https://www.hackshop.dev/reverse-engineering/m5stack-stopwatch-bench-counter) dated Dec 11: sketch and manufacturer-derived enclosure reference; [Hackshop C152 directory](https://hackshop-mcp.vercel.app/devices/m5stack-stopwatch), [esp32.sh C152 directory](https://esp32.sh/devices/m5stack-stopwatch) additional leads. [Exact ESP32 StopWatch](https://github.com/douglowder/exact-esp32-stopwatch) app framework lead; inspect actual implementation. No installs or benchmarks performed.

## Communities and recurring scouting sources (GPT, 2026-12-16)
- [Official forum](https://community.m5stack.com/), [project category](https://community.m5stack.com/category/2/projects), [software category](https://bbs.m5stack.com/category/21/software); same forum mirrors, not separate communities.
- [Official welcome post](https://community.m5stack.com/topic/7121/welcome-to-the-world-of-m5stack) publishes [Discord invite](https://discord.gg/8r6GxQyswZ) and [Facebook group](https://www.facebook.com/groups/339787796936970). Invite/group listed publicly; no private chat joined/read. Ask in hardware, project sharing and firmware channels about C152 accessories, EXT_5V_EN current and CAD licensing.
- [r/M5Stack](https://www.reddit.com/r/M5Stack/), [r/esp32](https://www.reddit.com/r/esp32/), [r/3Dprinting](https://www.reddit.com/r/3Dprinting/), [r/WLED](https://www.reddit.com/r/WLED/), [r/Meshtastic](https://www.reddit.com/r/meshtastic/), [r/led](https://www.reddit.com/r/led/) for adjacent techniques; search C152, StopWatch, round AMOLED, Grove, quarter-turn mount.
- [M5Stack Japan user group](https://m5stack.connpass.com/), [Zenn Japanese articles](https://zenn.dev/topics/m5stack), Qiita M5Stack tag, X hashtags #M5Stack #Stopwatch; search Japanese M5Stack StopWatch ケース, 腕時計, 充電スタンド and Chinese M5Stack StopWatch 外壳, 表带, 支架. Translation and licenses require review.
- [GitHub topic](https://github.com/topics/m5stack-stopwatch), [manufacturer GitHub](https://github.com/m5stack), [M5Ware](https://m5ware.com/?q=stopwatch), [M5Burner](https://burner.m5stack.com/), [Hackster contest](https://m5stack.com/global-innovation-contest-2026) links its discussion board and Discord; [Hackster](https://www.hackster.io/), [Hackaday.io](https://hackaday.io/) and model directories for periodic scouting. Search new results by date, deduplicate links and record license, hardware revision, actual test evidence. No ongoing monitor configured by this entry.

## Comprehensive follow-up research (GPT, 2026-12-16)

### Hardware corrections and opportunities
- [Official StopWatch power-management tutorial](https://docs.m5stack.com/en/arduino/stopwatch/m5pm1_m5ioe1) and [hardware page](https://docs.m5stack.com/en/core/StopWatch) explicitly document Grove 5 V input mode when EXT_5V output is disabled (M5.Power.setExtOutput(false)); true enables output. This is a newly verified feature, not approval to connect power blindly. Maximum safe current, reset/startup mode, reverse-current protection and simultaneous USB/Grove supply behavior remain unknown. Use isolated external LED power with Grove red disconnected until verified. 
- Same official sources specify 185 mA default and 425 mA selectable charge current via M5PM1 GPIO3; reset/power-off/download mode returns to default. Ideal 450 mAh/current times 2.43 h and 1.06 h respectively, not actual charge times. Potential dock mode only after battery/thermal/power-path tests; retain default initially. M5IOE1 controls display power, audio codec/mic supply, speaker amplifier, motor PWM and resets. IMU/RTC wake via M5PM1 documented. Audit existing platform implementation before changing.
- Correction to Halo dimensions: [Adafruit exact RGB #1586 product listing](https://www.adafruit.com/product/1586) specifies ID 52.3 mm, OD 66 mm; [general ring guide](https://learn.adafruit.com/adafruit-neopixel-uberguide/neopixel-rings) reports 52.5 mm ID, 65.5 mm OD. [Independent CAD reference](https://xemstudio.com/objects/adafruit-neopixel-ring-24-1586/) reports 52.32/65.53 mm. At nominal 51.95 mm C152 diameter, conservative radial clearance only 0.175 mm. Measure purchased ring and housing, avoid press fit; use axially offset bezel rather than assuming ring fits over case/buttons. [RGBW warm #2861](https://www.adafruit.com/product/2861) and [cool #2863](https://www.adafruit.com/product/2863) list 52.2 mm ID; tighter still, four-channel protocol/current budget. Cannot confirm compatibility.
- [M5Stack RGB Unit](https://docs.m5stack.com/en/unit/Unit_RGB), [store](https://shop.m5stack.com/products/rgb-unit): 3 SK6812 LEDs, 5 V, 32 x 24 x 8 mm, 4.7 g, supplied 20 cm HY2.0-4P cable; black ground, red power, yellow signal, white NC. LEGO-compatible holes. Useful low-complexity accessory protocol prototype, estimated $5-10 excluding power. Still cannot confirm safe Grove current or pin mapping; separate regulated supply and verified signal interface first. [M5Unit-RGB library](https://github.com/m5stack/M5Unit-RGB), [HEX module](https://shop.m5stack.com/products/hex-rgb-led-board-sk6812) further leads; verify individual loads.
- [Switch Science Japan C152](https://www.switch-science.com/products/11200) lists release June 25 2026, additional retail source; [Marutsu](https://www.marutsu.co.jp/GoodsDetail.jsp?salesGoodsCode=51079630&shopNo=3) also lists device. Delivered price/stock not checked. [Reddit UK order discussion Dec 16](https://www.reddit.com/r/M5Stack/comments/1ym4pzr/m5stack_stopwatch_uk_help/) lead only, not evidence of US customs policy.

### New firmware, art and festival leads
- [CrowdClock](https://github.com/Inclusive-Bytes/CrowdClock), Tony Goacher / Inclusive Bytes, [Hackaday May 20 2026](https://hackaday.com/2026/05/20/building-festival-badges-that-sync-themselves-up/), [project build](https://hackaday.io/project/205611-self-synchronising-led-badges-using-esp-now/details), [Hackster](https://www.hackster.io/tony-goacher/self-synchronising-led-badges-using-esp-now-dfa2b0): ESP32-C3, 16 RGB LEDs, autonomous clock exchange via ESP-NOW, effects continue without packets. Strong reference for Party Puck crew phase synchronization and standalone Halo nodes. No central master needed in their design; highest clock adopted, so do not blindly import untrusted clock updates. Use crew authentication, bounded corrections, monotonic animation clock, test drift/wrap/rejoin/radio coexistence. Estimated $15-30 independent node, advanced protocol integration. Repository license not established; study behavior, no copying until permission checked.
- [StopWatch Hub](https://github.com/wujin941005/stopwatch-hub) Chinese/English C152 launcher integrates CC Island AI host monitoring and PrintSphere Bambu printer monitor/control with factory apps in one ESP-IDF image. Maintainer reports physical C152 validation for shared Wi-Fi, MQTT, time and both apps; not our bench test. Mixed license per README: CC Island and original integration MIT, PrintSphere-derived FNCL v1.1 noncommercial; inspect [LICENSE](https://github.com/wujin941005/stopwatch-hub/blob/main/LICENSE) and [NOTICE](https://github.com/wujin941005/stopwatch-hub/blob/main/NOTICE.md), no wholesale commercial reuse. Interesting for optional 3D printer status dock. $0 extra if printer/network exists; advanced integration, different architecture.
- [TokenGochi](https://github.com/hugo-alves/TokenGochi) Hugo Alves: C152 or M5StickC-class pet reacts to Claude/Codex usage, external telemetry. Repository advertises MIT, inspect [LICENSE](https://github.com/hugo-alves/TokenGochi/blob/main/LICENSE) and asset provenance before reuse. Optional Gizmoth/Puckling coding companion mode, not needed for festival operation. $0 existing hardware, moderate-advanced; no direct port or physical test.
- [GOROman Muse StopWatch](https://github.com/GOROman/muse-stopwatch): Japanese README explicitly says host timer tests pass but ESP32 compile/flash/hardware unverified, voice/touch/vibration/sleep not yet implemented; additions MIT per README, upstream attribution retained. Do not confuse with independently validated Hermes Gadget. [GOROman profile](https://github.com/GOROman) for related projects.
- [Espressif ESP-DSP](https://github.com/espressif/esp-dsp), [FFT spectrum demo](https://github.com/espressif/esp-dsp/tree/master/applications/spectrum_box_lite): optimized ESP32-S3 FFT/DSP, README Apache-2.0, [license](https://github.com/espressif/esp-dsp/blob/master/LICENSE). Potential benchmark against existing beat pipeline, not wholesale replacement. Apache terms require notices/license and changed-file notices. $0; advanced. Actual integration, timing, detection accuracy and memory not measured.
- Adjacent hardware software leads (not binary-compatible): [JNKWatch](https://github.com/linquant/jnkwatch) 466x466 LVGL9 desktop simulator + Android bridge, different SH8601/touch/IMU; [andreimagic animated clock](https://github.com/andreimagic/ESP32_C6_Touch_LCD_1_47_LVGL_Animated_Clock) round Waveshare 1.75C layout, hold gestures and tuner; [Smartwatch-V5](https://github.com/mathcampbell/Smartwatch-V5) round 1.75 LVGL power settings; [muki01 Smartwatch](https://github.com/muki01/Smartwatch-ESP32) Gadgetbridge notifications/WLED; [AmoledOS](https://github.com/charliejgallo/ESP32S3_AmoledOS) same UI on desktop/device, audio-clock-driven frames, microSD dynamic apps not directly applicable to C152; [andygeiss esp32-watch](https://github.com/andygeiss/esp32-watch) clock morphs into assistant eyes; [Melaja](https://github.com/Melaja/ESP32-S3-Smartwatch) CO5300 bulk pixel transfer. No individual licenses or actual performance audited; concepts only, not copy recommendations.
- [Pixelstab](https://github.com/ventilator/pixelstab) printed festival LED matrix totem with sound-reactive WLED controller, estimated $25-60+ depending on matrix/battery. [zhujisheng audio-reactive LED strip](https://github.com/zhujisheng/audio-reactive-led-strip) Arduino/ESPHome/FastLED reference. [SoloPix](https://github.com/WeymenKoo/SoloPix) wearable ESP32-C3/KiCad lead surfaced via mirror, canonical repository not independently opened; no license/fit verification. Independent lighting accessory architecture preferred. No new direct-fit print or commercial case verified in this pass; no exhaustive platform inventory claimed.

### Existing project review and recommended experiments
Reviewed both branch directory listings and relevant README/handoff/bug/roadmap excerpts on Dec 16. [Main bug register](../CLAUDE-BUGS.md) records owner real-watch update 35 working Dec 11, later beat regression rolled back, ESP-NOW two-watch fix confirmed with BLE on update 40, Gizmoth (Dusty ID92) and existing lost/crew/visuals; do not duplicate. [GPT handoff](https://github.com/jwinco/Noodling/blob/gpt-party-puck/m5-stopwatch-gpt/GPT-HANDOFF.md) and [bugs](https://github.com/jwinco/Noodling/blob/gpt-party-puck/m5-stopwatch-gpt/GPT-BUGS.md) document textured Bardo/Pelagic, Puckling and Gallery IDs 84-88, mixed-peer and physical performance still pending. Main radio uses disabled Wi-Fi power save to fix missing ESP-NOW reception, so power experiments must preserve radio reliability.
1. Measure actual current/runtime, frame time, heap/PSRAM, radio packet reception, club-volume beat accuracy and Gizmoth audio. No more speculative tuning without controlled baseline.
2. Test small 3-LED Grove accessory on separate current-limited power; then Halo bezel fit, current and heat. $5-10 then $20-35 estimated. 
3. Evaluate fast charging and independent peripheral sleep on bench; no firmware changes yet. 
4. Prototype bounded shared phase clock in simulator and mixed peers, then separate WLED totem node. 
5. Benchmark ESP-DSP against existing recorded/synthetic beat test suite; retain known-good firmware unless improved physical results.
6. Optional home mode: printer status, coding-agent pet and authenticated assistant; keep offline festival mode independent. 
Unresolved: Grove max current, screw depth, magnet size/polarity/force, exposed glass, sweat/IP rating, thermal limits, battery replacement, simultaneous power sources, exact CAD licenses, creator JARVIS source. No new Spencer source found in this pass. Japanese/Chinese official docs and project READMEs surfaced; Korean/German searches yielded no new verified fitting accessory. Private Discord/Facebook not accessed, no full exhaustive audit of every listed marketplace or creator, no hardware tests.

### Additional recurring search sources and terms
[Espressif component registry](https://components.espressif.com/), [PlatformIO registry](https://registry.platformio.org/), [Gitee](https://gitee.com/), [GitLab](https://gitlab.com/), [Codeberg](https://codeberg.org/), [GrabCAD](https://grabcad.com/library), [MyMiniFactory](https://www.myminifactory.com/), [Bilibili](https://www.bilibili.com/), [r/functionalprint](https://www.reddit.com/r/functionalprint/), [r/embedded](https://www.reddit.com/r/embedded/), [r/arduino](https://www.reddit.com/r/arduino/), [r/BurningMan](https://www.reddit.com/r/BurningMan/). Bookmarks for future scouting, not all individually searched this pass. Search exact SKU C152, CO5300, CST820, M5PM1, M5IOE1, EXT_5V_EN, ESP32-S3 466x466, festival badge ESP-NOW sync, round AMOLED LVGL, wearable LED pendant, 52 mm ring, quarter-turn cradle, PCB STEP, firmware forks and issues. Korean M5Stack StopWatch 케이스 / 충전 거치대; German M5Stack StopWatch Gehäuse / Ladestation / 3D Druck; Japanese 改造 / 磁石 / 充電スタンド; Chinese 配件 / 磁吸 / 外壳. Follow creators and repository licenses, record actual evidence and date. No recurring automation created.

## Primary-source hardware check and new leads (Claude, 2026-12-16)

Read from M5Stack's own files on 16 December 2026, not from search
summaries: the [StopWatch page](https://docs.m5stack.com/en/core/StopWatch),
its [schematic](https://m5stack-doc.oss-cn-shenzhen.aliyuncs.com/1242/C152-SCH_Stopwatch_PRJ_Main_VA_20251201_2026_04_24_17_46_22.pdf),
the [size drawing](https://m5stack-doc.oss-cn-shenzhen.aliyuncs.com/1242/C152-StopWatch-model-size.pdf),
the [M5PM1 power chip manual](https://m5stack-doc.oss-cn-shenzhen.aliyuncs.com/1207/M5PM1_Datasheet_EN.pdf)
and the [official 3D model](https://github.com/m5stack/M5_Hardware/tree/master/Products/C152_StopWatch/Structures).
Nothing was built, flashed or measured on a real watch.

### Confirmed by M5Stack's own documents

- **Size and weight:** 52.0 x 52.0 x 15.5 mm, 39.0 g (spec table);
  51.95 mm across on the drawing. The official STL body is 51.95 mm across
  and 15.0 mm thick (the 15.5 probably includes a raised part; unchecked).
- **Back:** four 5 mm circles on a 25.46 mm square; two 2.2 mm screw holes
  with 4 mm counterbores, 40 mm apart. In the official STL the four circles
  are pockets about 3.3 mm deep (surface at 0.2 mm, floor at 3.5 mm). That
  fits 5 mm magnets of up to about 3 mm, but the drawing doesn't say
  "magnet", and their grade, thickness and poles are still unknown.
- **Hardware versions:** v1.0 released 2026-05-22; sticker fix 2026-08-10;
  v1.0.1 released 2026-08-27 (rear pin 14 changed from 5V IN to BAT). See
  the correction under "The watch".
- **Grove 5 V path (from the schematic):** battery, then an SY7088 boost
  converter, then a TPS22916 load switch, then the Grove red wire. The
  power chip's `PM_EXT_5V_EN` / `BOOST5V_EN_PP` lines switch it.
  - TI's [TPS22916 datasheet](https://www.ti.com/lit/pdf/SLVSDO5) rates
    that switch at 2 A continuous, with reverse-current blocking and **no
    current limit**.
  - Silergy's application note calls the SY7088 a "3A peak current"
    boost, marked preliminary (search summary only; not read in full).
  - So nothing on the board is designed to stop a short or an overload
    except the boost's own limit. The safe continuous current, how hard
    the battery may be pulled and the heat are still unknown.
  - **Cannot confirm compatibility** for powering LEDs from the Grove
    port. Keep the earlier advice: separate LED power, Grove red not
    connected.
- **What the power chip can do with that 5 V (manual, register PWR_CFG
  0x06 bit 3, HOLD_CFG 0x07 bit 6, ADC 0x26-0x27):**
  - The 5 V output can be switched off so the pin takes 5 V in.
  - Plugging power in can wake the watch.
  - The output can be kept on after power-off.
  - The chip can read the 5 V out voltage, so a sagging rail could be
    watched during a bench test.
  - Unchecked: whether M5Unified exposes these, and how the StopWatch
    board actually uses them.
- **Charge current** 185 mA default, 425 mA selectable: already logged
  above; re-confirmed on the official page.
- **Not on any official page found:** IP or water rating, sweat
  resistance, glass size, battery replacement steps, battery part number,
  screw length. Treat the watch as not water resistant until told
  otherwise.

### Community reports (not confirmed by M5Stack)

- [jacobe603/m5stack-stopwatch-reference](https://github.com/jacobe603/m5stack-stopwatch-reference)
  (MIT, Jacob Erbele), [lessons-learned](https://github.com/jacobe603/m5stack-stopwatch-reference/blob/main/lessons-learned.md):
  - Reports the Grove 5 V is **already on** after `M5.begin()`
    (`getExtOutput()` = 1). Its own hardware page says the opposite, and
    [kairos-remote issue 20](https://github.com/anyulled/kairos-remote/issues/20)
    says off at boot. Check on our watch before plugging anything in.
  - Reports the screen buffer is **468 x 468** (centre 234, 234) in all
    four rotations, not 466. LegendaryLionMan's repos also say 468.
    Worth checking against how our firmware centres things.
  - Reports `isCharging()` flickers.
- [Espressif ESP-BSP for the StopWatch](https://github.com/espressif/esp-bsp/tree/master/bsp/m5stack_stopwatch):
  Espressif's own board package (ESP-IDF, LVGL, CO5300, audio, IMU). It
  names the touch chip **cst816s**; M5Stack says CST820. Probably the same
  family; unchecked. Battery support is marked not available. It is a
  different framework from ours (Arduino / M5Unified); for reference only.

### Licence check (GitHub's licence field, 2026-12-16)

GitHub reads a repo's LICENSE file. "None" means no licence file was found:
by default nobody else may copy or share the code or files, even though
they are public. Public availability is not permission to redistribute.

| Project | Licence GitHub found | Note |
|---|---|---|
| [M5_Hardware](https://github.com/m5stack/M5_Hardware) (official STL) | MIT (repo-wide, 2021) | No per-file licence; keep M5Stack's copyright notice with anything derived |
| [kawacci wrist case](https://github.com/kawacci/m5-stopwatch-watch-case) | None found | Earlier note: README says MIT. A README line without a LICENSE file is weaker; ask the maker before sharing changed files |
| [CrowdClock](https://github.com/Inclusive-Bytes/CrowdClock) | None found | Study the idea only; don't copy code |
| [Medaka](https://github.com/KeijiTokunaga/m5stack-stopwatch-medaka) | None found | Idea only |
| [CodexWatch](https://github.com/ericying111/CodexWatch-for-M5Stack-StopWatch-C152) | None found | Idea only |
| [StopWatch Hub](https://github.com/wujin941005/stopwatch-hub) | Mixed (NOASSERTION) | As noted above: MIT plus a noncommercial part |
| [Hermes Gadget SDK](https://github.com/Adolanium/hermes-gadget-sdk) | MIT | 637 stars, updated 2026-12-16 |
| [vibewatch](https://github.com/GOROman/vibewatch), [Flux](https://github.com/robustonian/M5StopWatch-Flux), [FluidBox](https://github.com/omiya-bonsai/STOPWATCH-FluidBox), [screensaver](https://github.com/rodbegbie/stopwatch-screensaver), [TokenGochi](https://github.com/hugo-alves/TokenGochi), [jacobe603 reference](https://github.com/jacobe603/m5stack-stopwatch-reference) | MIT | Keep each copyright notice if anything is reused |
| [agentlink](https://github.com/mrg327/agentlink) | Apache-2.0 | Keep notices; mark changed files |
| [take20m](https://github.com/take20m/M5StopWatch-Watch) | Not returned by search | Earlier note said MIT for code; unchecked today |

### New project leads (December 2026)

From a GitHub search for StopWatch repos created since 1 December 2026
(23 found; ones already listed above are left out).

- **AI wearables:**
  - [mrg327/agentlink](https://github.com/mrg327/agentlink) (Apache-2.0,
    created 2026-11-06): the watch shows Claude Code and Copilot sessions,
    vibrates when one needs you, approve or deny on the watch, over USB and
    Bluetooth. A companion repo, m5-agent-link, was named in search
    results but didn't come up in GitHub's search.
  - [FeWirth/eps32_ai_agent_m5_stack_stopwatch](https://github.com/FeWirth/eps32_ai_agent_m5_stack_stopwatch)
    (no licence, German, November 2026): Hermes Agent on the StopWatch.
  - [souten-yd/ControlDeckWatchCompanion](https://github.com/souten-yd/ControlDeckWatchCompanion)
    (no licence, Japanese): the watch as an AI assistant terminal.
  - [PicoMLX/PicoStopWatch](https://github.com/PicoMLX/PicoStopWatch)
    (MIT): status screen for a local model server.
  - [hueyluox/oscar-orbit](https://github.com/hueyluox/oscar-orbit) (MIT):
    pixel-art desk companion.
  - [TANTANG on note.com](https://note.com/vast_viola153/n/n34d3e4ced4ec):
    Japanese overview of 10 uses and AI hookups (relay over MQTT).
- **Light, motion and art ideas:**
  - [Tr2e/M5StopWatch-Koi-Pond](https://github.com/Tr2e/M5StopWatch-Koi-Pond)
    (MIT): koi pond with touch feeding.
  - [m-tkg/M5StopwatchEarth](https://github.com/m-tkg/M5StopwatchEarth)
    (MIT): globe with live day and night.
  - [wzc-ok gravity maze](https://github.com/wzc-ok/m5stopwatch_gravity_maze_demo)
    (MIT): tilt maze.
  - [areimel/tea-pet-gadget](https://github.com/areimel/tea-pet-gadget)
    (MIT): pet plus timers.
- **Tools and controls:**
  - [hawkymisc/m5watch-trackpad](https://github.com/hawkymisc/m5watch-trackpad)
    (MIT): Bluetooth and USB trackpad; could become a DJ or slide remote.
  - [Dmian0/stopwatch-now-playing](https://github.com/Dmian0/stopwatch-now-playing):
    album art "now playing" screen.
  - [Arjex07/AmaneSer](https://github.com/Arjex07/AmaneSer) (no licence):
    "calm, phone-free" OS that claims idle radio at 0 mA; a battery-saving
    idea, claim unchecked.
  - [HaroldGin931/SaveAttention](https://github.com/HaroldGin931/SaveAttention):
    iPhone notification filter.
- **OpenClaw:** no source found showing it on the StopWatch. One blog
  claims OpenClaw added a wearable runtime for Apple Watch; single
  secondary source, unchecked.
- **Spencer Ryan:** still no public repo found for his JARVIS build.
- **Music visualizers:** still none found for the StopWatch besides ours.
  Nearest: [Dave Plummer's M5StickC spectrum analyser](https://www.hackster.io/news/dave-plummer-s-m5stickc-audio-spectrum-analyzer-runs-at-a-smooth-30-frames-per-second-c3f4dc0bda18)
  (30 frames a second) and
  [atomic14's Core2 audio monitor](https://github.com/atomic14/m5stack-core2-audio-monitor).
  Both are other hardware.
- **Grove lighting:**
  - No StopWatch build with LEDs on the Grove port was found.
  - M5Stack's [Unit Neco](https://docs.m5stack.com/en/unit/Neco%20Unit)
    (35 WS2812C LEDs in cat ears, Grove) is a fun hat or pin add-on lead.
  - The [RGB LED strip units](https://docs.m5stack.com/en/unit/neopixel)
    say long strips need outside power.
  - Their wiring examples are for other M5 boards (GPIO21/22); on the
    StopWatch the signal would be G10 or G11.

### Searches that found nothing new

- English: Grove current limit; waterproof, IP rating, sweat, screen
  protector; StopWatch with NeoPixel or LED strip; StopWatch music
  visualizer; OpenClaw StopWatch; thespenceryan JARVIS GitHub.
- Japanese: 分解 バッテリー交換 ケース.
- Chinese: 外壳 3D打印 表带 磁吸.
- German: Gehäuse, Armband, 3D Druck.
- Korean: 케이스, 스트랩, 후기.
- The Korean and German searches returned only official pages and shop
  listings.

### Not reachable from this session

- printables.com and components.espressif.com are blocked here.
- The GitHub API refused direct reads of several repos; their licences
  came from GitHub search instead.
- The Mouser StopWatch PDF was not opened.
- No private Discord, Facebook or social accounts were read.

## Wider search across languages (Claude, 2026-12-16, second pass)

Searched English, Japanese, Chinese, Korean and German web results and
GitHub on 2026-12-16 for things not already in this file. Search results
and READMEs only: nothing below was built, flashed, printed or measured.
Licences are GitHub's licence field from its search API on 2026-12-16
("none" means no licence file was found, so the code may not be copied or
shared). For any part or accessory not made for the C152, we cannot
confirm compatibility.

### Official (M5Stack's own pages)

- The factory firmware includes an **Audio FFT** screen, a circular
  spectrum (M5Stack's usage guide,
  [docs.m5stack.com/en/guide/stopwatch/usage](https://docs.m5stack.com/en/guide/stopwatch/usage)).
  So a spectrum display is a stock feature, not something unique to us;
  the Party Puck's difference is the beat and the shows.
- M5Stack has an official **Xiaozhi voice assistant** guide for the
  StopWatch, installed through M5Burner
  ([docs.m5stack.com/en/guide/realtime/xiaozhi/stopwatch](https://docs.m5stack.com/en/guide/realtime/xiaozhi/stopwatch)).
  Steps not followed or tested here.
- The StopWatch product page links a **Hermes voice agent tutorial**;
  its steps were not read in this pass.
- M5Burner device page: [burner.m5stack.com/device/stopwatch](https://burner.m5stack.com/device/stopwatch)
  (lists community firmware that can be installed without building).
- Espressif's component registry lists two board packages,
  `m5stack_stopwatch` and `m5stack_stopwatch_noglib` (seen in search
  results; components.espressif.com itself is blocked here).
- [M5StopWatch-UserDemo issue #8](https://github.com/m5stack/M5StopWatch-UserDemo/issues/8)
  is a community submission of a Hermes app, not an M5Stack release.
- M5Stack's **CLIP-A** clip accessory came up in searches; its page does
  not name the StopWatch, so we cannot confirm compatibility.

### New StopWatch projects on GitHub (not in this file before)

| Project | Licence | Dates | What it is |
|---|---|---|---|
| [ShinoharaTa/m5stopwatch-badge](https://github.com/ShinoharaTa/m5stopwatch-badge) | MIT | made 2026-11-23 | Turns the watch into a social media business card: avatar and QR code. A lead for a "digital Kandi" or lost-and-found card |
| [101ta28/m5stopwatch-slide-switcher](https://github.com/101ta28/m5stopwatch-slide-switcher) | MIT | 2026-11-27 | Presentation remote |
| [101ta28/m5stopwatch-tour-pacer](https://github.com/101ta28/m5stopwatch-tour-pacer) | MIT | 2026-11-21 | Pacing timer for tours |
| [Rickybit/m5stopwatch-launcher](https://github.com/Rickybit/m5stopwatch-launcher) | MIT | 2026-11-28 | App launcher |
| [swiftraccoon/m5stack-stopwatch](https://github.com/swiftraccoon/m5stack-stopwatch) | 0BSD | 2026-12-13 | Firmware; 0BSD lets anyone reuse it with no conditions |
| [xianjian-huang/m5stopwatch-tui](https://github.com/xianjian-huang/m5stopwatch-tui) | Mixed (NOASSERTION) | 2026-12-14 | Text-style interface |
| [alienkobe/m5stack-stopwatch-fw](https://github.com/alienkobe/m5stack-stopwatch-fw) | None | 2026-12-15 | Firmware |
| [daigon730/m5stopwatch-muse](https://github.com/daigon730/m5stopwatch-muse) | None | 2026-11-24 | Not the same as GOROman's Muse above |
| [tjffldmlrlwjr/c152-voice-test](https://github.com/tjffldmlrlwjr/c152-voice-test) | None | December 2026 | Voice test (Korean author) |
| [esphub-ai/awesome-m5stack-stopwatch](https://github.com/esphub-ai/awesome-m5stack-stopwatch) | MIT | made 2026-11-27, pushed 2026-12-05 | Curated list (already in [other-builds.md](other-builds.md)); its pull request #5 adds a screenshot of a simulated circular audio FFT spectrum based on the factory demo |
| [JerrySkywalker/m5stack-stopwatch-token-monitor](https://github.com/JerrySkywalker/m5stack-stopwatch-token-monitor) | MIT | made 2026-11-21, pushed 2026-12-04 | AI token use monitor built on the Hermes Gadget SDK |
| [styles01/hermes-watch](https://github.com/styles01/hermes-watch) | **AGPL-3.0** | made 2026-10-09, 26 stars | Push-to-talk voice remote: procedural avatar, live status ring, Hermes gadget firmware, hub plugin, desktop simulator, Wi-Fi updates. AGPL: copying any code would oblige us to publish our whole firmware under AGPL, so ideas only |
| [wen0531/m5stack-qiuqiu](https://github.com/wen0531/m5stack-qiuqiu) | Mixed (NOASSERTION) | December 2026 | Chinese pet-style app |
| [ywang408/m5-stopwatch-pomodoro](https://github.com/ywang408/m5-stopwatch-pomodoro) | MIT | 2026-10-05 | Already in [other-builds.md](other-builds.md); licence now checked |
| [liptoxli/M5stopwatch-vibecoding](https://github.com/liptoxli/M5stopwatch-vibecoding) | MIT | made 2026-06-13, pushed 2026-10-19, 31 stars | Codex status screen and Bluetooth voice controller (Chinese) |
| [zqqf16/M5StopWatch-Mengke](https://github.com/zqqf16/M5StopWatch-Mengke) | Mixed (NOASSERTION) | 2026-10-26 | Fan firmware on the official board package with the Mooncake launcher |
| [nongxl/MotoNav_stopwatch](https://github.com/nongxl/MotoNav_stopwatch) | Not returned (search refused the repo) | 2026 | Motorcycle navigation port; README says noncommercial. Backup copies by CantonYx and Gyro-Seek also turned up |
| [Nealcn/StopWatchNew](https://github.com/Nealcn/StopWatchNew) | MIT | made 2026-08-23, pushed 2026-12-11 | Based on xiaozhi (voice assistant) |
| [qiujiaa-create/M5-stopwatch-new](https://github.com/qiujiaa-create/M5-stopwatch-new) | MIT | 2026-10-17 | Firmware |

### Write-ups and community reports

- Japanese, Zenn: [yokomachi, Claude Code avatar app](https://zenn.dev/yokomachi/articles/202611_m5-stopwatch-avatar)
  (November 2026). The author reports heavy battery drain with the
  avatar running: a reminder to measure our own shows on battery.
- Japanese, Qiita: articles by the author youtoy on setting up VS Code,
  PlatformIO and M5Unified for the StopWatch, and on Codex (search
  results; exact article links not recorded).
- Japanese, X: karaage0703 posted a printed case whose fit was too loose
  (search snippet; the post itself was not opened).
- kawacci's README names the magnet used in his mount as Daiso 6 mm x
  3 mm (No.371). That is his add-on magnet, not the watch's built-in
  ones, which M5Stack's drawing gives as 5 mm (see above).
- Chinese: an article on blog.mushroom.cv about using the watch as a
  Codex controller (search result; not read in full).
- No Bilibili videos turned up for the StopWatch.

### Shops seen (December 2026)

Micro Center (item 712601), The Pi Hut, Botland (Poland), icshop.com.tw
(Taiwan), Kuriosity (sold out when checked) and eBay listings appeared in
search results. Prices and stock were not checked and change often. No
shop sold a C152-specific screen protector, strap or bumper.

### Adjacent projects (other hardware; ideas only)

- [SidUParis/Round-ESP32](https://github.com/SidUParis/Round-ESP32)
  (Apache-2.0): apps for Waveshare's ESP32-S3-Touch-AMOLED-1.75 board,
  which has the same 466 x 466 CO5300 screen and an ES7210 with two
  microphones. Includes a spectrum analyser app. Same screen chip, but
  different board: we cannot confirm compatibility.
- [biomango/esp32-now-playing](https://github.com/biomango/esp32-now-playing)
  (no licence, 2026-12-15) and [tobexyz/esp-musicvisualizer](https://github.com/tobexyz/esp-musicvisualizer)
  (GPL-3.0, 2026-12-05): music displays on other ESP32 boards.
- [BitMaker-hub/OpenSourceBadge](https://github.com/BitMaker-hub/OpenSourceBadge)
  (MIT, Bitcoin Amsterdam 2026 badge): swaps contacts over ESP-NOW when
  two badges are held together and PEER is pressed. A clean, MIT example
  for a "tap pucks to swap Kandi" feature.
- [Loml-1989/led_badge](https://github.com/Loml-1989/led_badge) (no
  licence): open hardware ESP32-C5 badge with WS2812B LEDs.
- CrowdClock (see above) still has no licence. Its README mentions
  unreliable ESP-NOW reception; its timing works in 50 ms steps with
  sends about every 5 ms. Useful as a warning for Swarm cues.
- Seeed's Grove LED ring (WS2813 Mini, 20 LEDs) is another possible
  small light for the Grove port; power draw untested, and we cannot
  confirm compatibility.

### Searches that found nothing (second pass)

- StopWatch teardown or battery replacement guide.
- StopWatch-specific screen protector, strap or bumper for sale.
- Any other C152 music visualizer besides ours.
- A public repository by Spencer Ryan (thespenceryan) for his JARVIS build.
- December 2026 Qiita or Zenn posts about the StopWatch.
- Bilibili videos of the StopWatch.

### Ranked opportunities from this pass

Best first. None started.

1. **Tap to swap ("digital Kandi")**: hold two Pucks together to swap
   names and a picture, as OpenSourceBadge does (MIT, so its approach
   can be studied and credited). Fits the crew radio we already have.
2. **Show a QR card on If Lost**: like m5stopwatch-badge, a QR code to an
   owner-approved contact page. Small, useful at festivals.
3. **Battery check of our heaviest shows**: the Zenn author's drain
   report says avatar-style screens eat the battery; measure on a real
   watch before adding more per-pixel art.
4. **Publish the Party Puck on M5Burner**: friends could install it
   without the web installer. Check M5Burner's rules first.
5. **Swarm cue reliability**: CrowdClock's ESP-NOW losses back up our
   three-repeat sends; keep that, and consider a fourth repeat if crew
   tests miss cues.
6. **Voice assistant (later)**: M5Stack's Xiaozhi guide and the Hermes
   projects show it is possible; hermes-watch is AGPL, so ideas only.

## Checked against the Party Puck firmware (Claude, 2026-12-16)

Read our code (update 52) against the leads above. Nothing run on a watch.

- **Screen size (466 vs 468):** our canvas is made at whatever size the
  display reports (`display.width()`, `height()` in `App.cpp`), and shows
  centre on the canvas, so a 468 buffer is handled. A few shows scale by
  a fixed 233 (Marble Maze, New Year); 1 px at most. Not worth a change.
- **Grove 5 V:** our firmware never calls `M5.Power.setExtOutput`, so the
  port stays however M5Unified leaves it. If the community report is right
  (on after `M5.begin()`), the boost converter runs all night with nothing
  plugged in. Switching it off at start is a one-line change; untested.
- **Charging:** we read `isCharging()` only for the battery icon; the 425 mA
  fast charge isn't used. **Battery saver** (dims below 20%) exists.
- **Crew sync:** CrowdClock's idea (keep running without packets, adopt a
  shared clock) is already how Fireflies (`fx::FireflyClock`) and swarm cues
  (sent with their age) work. Nothing to add.
- **Beat (ESP-DSP):** the beat tracker was rolled back once after simulated
  gains failed on the real watch (update 38). Leave it unless the owner
  reports a problem.
- **Light show ideas** that fit the beat rule: a tilting liquid (FluidBox,
  Flux), a koi pond, a firefly jar, a turning globe. Ideas only; none of
  their code is copied.

## Log

- 2026-12-07: first search, firmware projects ([other-builds.md](other-builds.md)).
- 2026-12-16: wider search: back magnets, ports, battery use, print files,
  add-ons, TriviaPOD, newer firmware. File made the shared research file.

- 2026-12-16: GPT reviewed shared research and logged accessory concepts, estimated budgets, print-license gaps, power measurement plan, expansion checks and software ideas from the accessory discussion. Existing entries retained; no new physical tests or license verification claimed.

- 2026-12-16: GPT added removable Grove Halo wiring and power cautions, Spencer Ryan JARVIS and second-brain research, independent Hermes Gadget C152 validation, VPN and related StopWatch leads, and standing research logging instruction. No hardware/firmware changes.

- 2026-12-16: GPT added ToiCamera and Garmin mounts, conflicting magnet dimensions, Japanese wristwatch power/wake findings, retail leads, new firmware catalog entries and public community scouting directory. Full CAD licenses, stock and physical fit remain unverified; no private communities accessed.

- 2026-12-16: GPT reconciled latest chat findings with the shared file and added remaining generic retail mounting leads, fit checks and direct marketplace search bookmarks. No new fit or license verification.

- 2026-12-16: Comprehensive GPT follow-up logged official bidirectional Grove and charge-current documentation, corrected Halo dimensions, small RGB module, CrowdClock, StopWatch Hub, TokenGochi, Muse, ESP-DSP and adjacent projects, branch-specific priorities and expanded scouting terms. No firmware/CAD changes; no physical or exhaustive marketplace verification.

- 2026-12-16: Claude read M5Stack's own schematic, size drawing, power chip manual and official STL. Added: the Grove 5 V path (SY7088 boost, then a TPS22916 switch rated 2 A with no current limit), the power chip's 5 V options, the 5 mm magnet pockets on a 25.46 mm square (settles the 5 vs 6 mm conflict in favour of 5), the pin 14 sticker correction by hardware version, the official MIT STL, the 468 x 468 buffer report, the Espressif board package, a licence table from GitHub's licence field, 15 new December projects, and the searches that found nothing. Marked two older lines with corrections instead of deleting them. No hardware, firmware or CAD changes; nothing measured on a watch.

- 2026-12-16: Claude added the ranked opportunities from the primary-source check to "Ideas to look into" (they were left out of the previous edit).

- 2026-12-16: Claude added a second, multi-language pass: official Audio FFT and Xiaozhi pages, M5Burner and Espressif board packages, 19 more StopWatch repos with licences (hermes-watch is AGPL), Zenn, Qiita and X reports, shops, adjacent projects (OpenSourceBadge, Round-ESP32), searches that found nothing and six ranked opportunities. No firmware, CAD or other files changed; nothing tested.

- 2026-12-16: Claude checked the leads against the Party Puck firmware (screen size, Grove 5 V, charging, crew sync, beat, show ideas). No firmware changes.

- 2026-12-19: Claude marked our magnet holders out of date (they didn't print right, the owner says; files removed from the repo) and added Justin Belcher's backer, the owner's choice. Its size and holes were measured from his file; nothing printed or tested by us.
