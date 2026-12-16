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
| Our magnet holders | Made from the "elegant" case: for one 2 in x 1/8 in magnet, or 1.26 in x 1/8 in N52 (one or two stacked), each with a cup worn inside clothing | [hardware/wristcase-magnet](../hardware/wristcase-magnet/) |
| Wristwatch kit (take20m) | Band adapter for standard 22 mm straps, charging stand at 25 degrees | [take20m/M5StopWatch-Watch](https://github.com/take20m/M5StopWatch-Watch) (`3d-print/`, per its listing; the repo now shows power tests) |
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
| Hydration-pack/MOLLE clip, curved hat mount, pendant with breakaway lanyard | $3-10 each / easy | [Existing mount designs](../hardware/wristcase-magnet/); independent CAD or license clearance, dynamic load test |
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

## Log

- 2026-12-07: first search, firmware projects ([other-builds.md](other-builds.md)).
- 2026-12-16: wider search: back magnets, ports, battery use, print files,
  add-ons, TriviaPOD, newer firmware. File made the shared research file.

- 2026-12-16: GPT reviewed shared research and logged accessory concepts, estimated budgets, print-license gaps, power measurement plan, expansion checks and software ideas from the accessory discussion. Existing entries retained; no new physical tests or license verification claimed.

- 2026-12-16: GPT added removable Grove Halo wiring and power cautions, Spencer Ryan JARVIS and second-brain research, independent Hermes Gadget C152 validation, VPN and related StopWatch leads, and standing research logging instruction. No hardware/firmware changes.

- 2026-12-16: GPT added ToiCamera and Garmin mounts, conflicting magnet dimensions, Japanese wristwatch power/wake findings, retail leads, new firmware catalog entries and public community scouting directory. Full CAD licenses, stock and physical fit remain unverified; no private communities accessed.

- 2026-12-16: GPT reconciled latest chat findings with the shared file and added remaining generic retail mounting leads, fit checks and direct marketplace search bookmarks. No new fit or license verification.
