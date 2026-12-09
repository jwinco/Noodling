# Living artwork and Puckling

Owner direction, 2026-12-08: artwork must move internally and feel alive, not merely change color or rotate as one picture. Original generated imagery is a starting point, not the finished animation.

## Living artwork acceptance criteria
- Every redesigned artistic show has a visible independently moving component beyond hue, global rotation or global scale. Prefer articulated sprites, overlapping layers, segmented curves, bounded mesh-like deformation, particles and occasional life-cycle transitions.
- Quiet music still has continuous organic motion. Keep movement speed independent of audio; use beat for illumination, deformation amplitude and bounded size changes. Ease phrase transitions. Preserve black negative space and the established gentle Molly palette.
- Jellyfish: contracting bell and independently undulating tentacles. Bardo: pupil/iris movement and individually orbiting skulls. Rose: unfolding and falling petals. Mycelium: branching growth and spores. Kundalini: articulated serpent bodies. Faultline: expanding and healing fractures. Apply the same principle across the inventory.
- Start with compact reusable components; allocate buffers only during initialization, avoid full-frame animation banks and per-frame decode where possible. Validate on pinned M5GFX and both firmware builds; report actual storage and frame time. Show animated A/B comparisons with identical inputs and quiet scenes. No claims of completed artwork until rendered and checked.

## Puckling
- Choose an original alien, mushroom, dragon or spirit design; begin with one creature and an egg/hatchling/adult progression. Use layered eyes, mouth, limbs, body and tail with breathing, blinking, walking, sleep and dance state animations. No static image with tint alone.
- Touch gaze, petting, taps, motion/tilt and optional dance input. Reuse existing audio/motion interfaces, never hardware directly. Deterministic bounded state machine, time-based easing, fixed-size state, offline operation. No death or punitive neglect; sleep while away. Persistence only at milestones/settings, versioned and tested to avoid flash wear; do not infer elapsed time from invalid clock.
- Crew encounters and gifts are opt-in later extensions. Do not change shared radio packet layout until separately audited; map unsupported local IDs safely or keep pet local initially. No automatic identity or private activity sharing. Preserve help, lost, silence, button navigation and feature switches. No always-on sensor solely for pet when not needed.
- Acceptance: visibly distinct idle, happy, dance, sleep and touch animations; test quiet and music, tilt, touch, restart, invalid clock, long absence, both builds, frame time and battery. Record GIFs and memory report. No hardware flashing without owner request.

Status: Puckling 84 has the first alien implementation, versioned milestones and independently animated components. Device and long-session verification are tracked in GPT-BUGS and GPT-MEMORY. Built on Justin Belcher's MIT Stopwatch firmware and existing Party Puck contributions. GPT branch only; no changes to original main project.
