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
