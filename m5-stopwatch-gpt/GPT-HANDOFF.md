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
