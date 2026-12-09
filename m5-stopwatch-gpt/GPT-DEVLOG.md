# Development log

## 2026-12-08 (Boise)
- Duplicated Update 24 subtree without modifying upstream; added AGENTS, roadmap and independent CI. CI baseline passed (756989d, run 48192268781).
- Registry has stable IDs 0–81, full-only categories; stripped build selects first 31. App uses pattern numbers in crew radio, settings and phone status; appended Bardo GPT as 82, mapped crew-facing selection/update to 79. Mapping incomplete until tested in real and simulated multi-device interactions. See bugs.
- Prototype commit 3d9ad04 compiled successfully (run 48192562427). Uses 192 cached procedural fibres and 16 skulls. No imported bitmap; no verified Bardo visual preview. Headless smoke test is generic, not evidence of Bardo rendering quality.
- Firmware logs show +5568 static RAM bytes in both builds, +4028 flash full, +3668 stripped. The stripped build retains GPT pattern state even though it cannot select it. Optimize registration/compilation and shared storage before increasing art inventory.
- Owner wants premium OLED true-black negative space, independent articulated motion, non-canned autonomous screensaver-like behavior, and an interactive original pet. Preserve existing beat rules and non-musical safety/wellness exceptions. New specs in GPT-LIVING-ART and GPT-FLAGSHIP-MOTION.
- Build pipeline uploads firmware, build logs, Windows simulators and smoke frame. The copied baseline ZIPs and PDF are not GPT outputs. Need native-resolution preview and runtime instrumentation.
- Next engineering tasks: isolate stripped build memory, audit crew reset/follow/phone paths, implement shared bounded movement and asset cache, build Pelagic/Puckling, upgrade Bardo with detailed artwork. Verify in CI, inspect actual motion, report storage.

## Experiment 2 - 2026-12-08
Pelagic (83): first autonomous jellyfish procedural prototype, reusable bounded steering, eight 13-node trailing chains, independently moving bell and organs, touch attraction, local music accents. No bitmap asset integration yet. Full-only registration guards for GPT patterns address stripped memory regression; crew reset maps local IDs to original equivalents (Pelagic -> Healing Aura 19). CI and mixed-peer testing pending. No physical test or visual inspection yet.

## 2026-12-09 Gallery and companion

- Started from `fa3b9db`. Baseline host suite passed 355 assertions. Added four state-level tests for the companion, yielding 359 passing assertions in the current handoff.
- Two original artwork atlases provide eight components. The checked-in packer reserves index zero for transparency. Rendering uses a reusable stack scanline and never creates a canvas or decodes a bitmap for a frame.
- Puckling stores a versioned stage only on stage changes. Active-stage progress is session-local. No wall-clock inference, care penalties or sharing of pet progress.
- Audited firmware phone status, selection, beacon updates and peer follow. Keep local numeric IDs in Party status and apply mapping when the crew subsystem receives a selection or display index.
- PlatformIO's Arduino package wrapper substituted an isolated certificate bundle. Added the Cloud system trust roots to the temporary toolchain bundle. A simultaneous simulator build shared PlatformIO's default build directory with the ESP32 build, causing an interrupted stripped compile. Subsequent host jobs use separate build directories.
- Selected 82–92 individually in the full SDL simulator with 124 BPM and silence. Verified actual local status IDs and compatible outgoing beacon IDs. The first Disco Ball render lit 50.8% of the visible circle in music; tightened reflected-spot coverage and queued capture regression.
- The device build exposed a differing dimension typedef for canvas clipping. Normalized to int. A second attempted build read the generated include during replacement, so the packer now replaces the complete file atomically.
- Captured two-minute MP4 sequences at 466×466 for Bardo, Pelagic and Puckling under 124 BPM and silence. The scripted Puckling sequence pets the egg through hatching. Native frames showed distinct animation and focus. Video is simulator evidence; device frame pacing stays unmeasured.
- Batch 2 uses the same original app objects and numeric IDs. Added an A/B setting instead of duplicating their heavy simulation state or filling the menu. The simulator supports a fixed capture clock so equal-time baseline and GPT screenshots use identical demo samples.

- Batch 3 uses the existing seasonal class state and joke timing. Art mode changes only the scene renderer. The same wearable countdown and celebration path serves the current app and global New Year overlay.
- The app pass shared a visual language across menu cards, focus markers and controls. Retained safety and game state, and changed Find and Ear Guard copy to reflect sensing limits.
- Batch 5 offline prototypes use fixed particle storage and explicit local interaction. Dance Battle starts each person's motion round only after their separate tap, and scores are temporary. Passport stores local stamps, and Event Packs stores only a palette preference.
- The fixed-clock Batch 2 comparison generated A/B stills for all 28 affected IDs, each pair visually distinct. See also the full Gallery integration checks and memory ledger.

- All 100 entries up through Event Packs rendered through the normal simulator selector. A live simulator fixture persisted and restored Puckling’s hatchling milestone, a Passport stamp and the Afterglow Event Pack in isolated settings.
- Mycelium initially had too little visible at app launch. Gave it a luminous starter colony and visible early hyphae, then reran the capture. Disco Ball after the second reduction keeps 62.4% of the visible circle black under the 124 BPM fixture. Three nature shows keep 85.6% to 98.9% black under the same fixture.
- Gift Badges adds a separate opt-in interaction with no radio packet or phone command change. Design codes carry only a badge number, two varying digits and a typo check. Recipients enter a code before a collectible appears in their case.

- At `1ee617b`, 359 host test cases passed. Both simulator variants and both ESP32-S3 targets compiled locally. Rendered every one of the 101 full-build IDs at 466×466. Verified the stripped ELF excludes the indexed textures and GPT-only app implementations.
- Fixed-clock checks verified 15 Gallery scenes in silence and at 124 BPM. Bardo, Pelagic and Puckling also ran at 90, 140 and 180 BPM. Bardo kept its local variant when a simulated leader advertised the equivalent original ID. It followed a simulated leader advertising Fireworks. A+B raised and cleared help, and a simulated fall led to Lost mode.
- Tested a valid Gift Badges code through the actual simulator touch path and confirmed its versioned badge state was saved. The simulator capture served as the visual check. The UI-only phone changes passed JavaScript and manifest syntax validation. Physical BLE, ESP-NOW, battery and frame timing remain unmeasured.

- Scripted both 15-second turns of Dance Battle separately. The shake fixture scored 84 for dancer 1 and 1 for the still second turn, with the result view rendering the winner. Verified Features wraps to Easter eggs and shows New Year countdown above it. The three published simulator GIFs each contain 83 frames and retained black at their outer corner.
- Repacked all five original texture masters, and the generated firmware include matched byte-for-byte.
- Dedicated GitHub CI run [48203970388](https://github.com/jwinco/Noodling/actions/runs/48203970388) passed the host, ESP32-S3 and Windows jobs at `1ee617b`. Both device variants' exact CI numbers are in GPT-MEMORY. CI provides build artifacts for review.
