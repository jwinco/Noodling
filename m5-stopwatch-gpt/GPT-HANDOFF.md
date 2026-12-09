# GPT / Claude parallel development handoff

Updated 2026-12-08 Boise. Read-only context for upstream Claude unless owner authorizes edits. GPT branch `gpt-party-puck`; original project remains separate. Built on Justin Belcher MIT firmware.

## Current actual changes
- Isolated baseline copy; GPT documentation and separate root CI workflow .github/workflows/gpt-party-puck.yml (no Pages deployment).
- Bardo GPT procedural prototype ID 82, GPT Gallery appended, original 79 and IDs 0–81 retained. App.cpp crew-facing mapping 82 -> 79 implemented but mixed firmware compatibility not proven. No radio packet schema changes. Stripped list remains 0–30.
- CI baseline and prototype all jobs passed. Full 69.4% static RAM and 28.7% app flash; stripped 54.8% and 15.2%. See GPT-MEMORY for exact bytes/logs. No physical testing or Bardo-specific preview yet.
- Living-art, flagship specifications and Puckling proposed; no actual bitmap engine, Jellyfish, or pet firmware yet.

## Driving principles
True-black-first premium 466x466 artwork; independently animated parts, autonomous non-canned movement, restrained music response, three clocks, smoothly eased phrase changes, no audio-driven rotation/travel speed. Original art and MIT credits; preserve calm/utility/safety exceptions. Resource economy, frame rate and battery matter. See GPT-FLAGSHIP-MOTION and upstream guides.

## Coordination
Keep original numeric IDs, category ordering, packet version, phone command semantics, safety shortcuts, settings keys, deployment paths and attribution stable. Announce proposed interface changes here before implementation. New local-only IDs need explicit compatibility policy; do not assume peers accept them. Compare main changes by commit and report overlap before porting; no automatic merge. Claude may review findings and suggest fixes in its own notes; communicate exact path/commit and evidence. Existing original installer still serves original firmware only. GPT CI artifacts are experimental.
## Open items for Claude to be aware of
GPT-001 unused pattern memory in stripped build; GPT-002 radio/phone mapping audit; GPT-003 actual Bardo preview; GPT-004/005 inherited compiler warnings; runtime resource measurements pending. See GPT-BUGS. Do not treat proposed specs as shipping features.

## Experiment 2 - 2026-12-08
Pelagic (83): first autonomous jellyfish procedural prototype, reusable bounded steering, eight 13-node trailing chains, independently moving bell and organs, touch attraction, local music accents. No bitmap asset integration yet. Full-only registration guards for GPT patterns address stripped memory regression; crew reset maps local IDs to original equivalents (Pelagic -> Healing Aura 19). CI and mixed-peer testing pending. No physical test or visual inspection yet.

## 2026-12-09 Gallery and Puckling

Bardo and Pelagic now use original textured components. The full build appends Puckling (84), Rose Bloom GPT (85), Faultline GPT (86), Living Faultline GPT (87) and Kundalini GPT (88) in the existing GPT Gallery. Firmware maps those IDs to 19, 16, 80, 81 and 18 for ESP-NOW, respectively. The phone advertises the actual local ID together with its existing negotiated list. No packet layout changes. Mixed physical peers remain a verification item.

Puckling persists versioned stage in `gptPetStage`, with writes at stage transitions. Settings uses `gptGentleFx` for Gallery accent strength. These new keys are local to the GPT edition. The Gallery scene compositor keeps indexed textures in flash and uses a row buffer on the render stack. No full-sized additional surface. See the ledger for actual builds and the bug register for checks that still require hardware.

The Batch 1 Gallery also includes The Burn (89), Lighter (90), Bees (91), Fireflies (92) and Disco Ball (93), mapping to 26, 49, 50, 53 and 2. Those views share their baseline animation/game objects to avoid duplicating their RAM. Range 0–30 and secret Mega Banana use the `gptArt` visual style setting for the additional Batch 2 renderers. Existing numbers and menu positions still refer to the same underlying apps and control behavior.

Winter variants share the `gptArt` setting and use existing seasonal IDs. Clock, menu and safety shortcuts keep their existing routing. The New Year popup and app share the same enhanced renderer. The telemetry field for ear warnings is unchanged. Ear Guard now uses estimate wording regardless of that field.

GPT Extras is appended after GPT Gallery. Mycelium (94), Entanglement (95), Ember (96), Dance Battle (97), Passport (98) and Event Packs (99) advertise compatible IDs 19, 19, 49, 33, 36 and 36. Local Passport stores stamps in `gptPassport`. Pack choice uses `gptEventPack`. Dance Battle is session-only and shares no scores. Gift Badges (100) maps to Clock (36) on the crew radio. Two people explicitly share and enter a four-digit design code in person. The code has a typo check and is reusable. Each watch stores at most one of each design under `gptGiftBadges`. The code carries no account, watch identity or activity data. Automatic discovery and radio transfers remain separate experiments.
