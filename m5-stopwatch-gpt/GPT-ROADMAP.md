# GPT Edition roadmap

Baseline: Update 24, a21707e4ea04d079b95a9cb4c4cfbb6d7c5ef59d. Built on Justin Belcher's MIT Stopwatch firmware and the existing Party Puck contributions. This is the design plan. See the implementation record below and GPT-HANDOFF for verification results.

## References reviewed
Root README and CLAUDE.md; project README, FRIENDS, IDEAS and CHANGELOG (latest entries); firmware README, CLAUDE.md, new-pattern skill, platformio.ini, registry.cpp/h; all six guides; research/other-builds.md; guide-source/README.md; hardware README; GIF and Windows simulator scripts. Preserve the original source and attribution.

## Isolation and architecture
Only change m5-stopwatch-gpt/ on gpt-party-puck. Preserve indices 0–81 and category positions for ESP-NOW and existing settings. Append experimental IDs in full build; audit every hard-coded index, radio selection, phone list and visualizers-only slice before registering variants. Prefer local alternate rendering for protocol-dependent apps; do not transmit unknown GPT IDs to baseline devices. Keep original variants available for comparison. Audit existing scripts and deploy URLs; never publish over original Pages or installer. Use GPT Gallery category only after verifying category bit capacity. Keep code under firmware/src/patterns/gpt, shared visual helpers under that directory, original artwork masters outside firmware build and converted assets inside firmware as appropriate. No new external runtime dependencies without evidence.

## Design constraints
466x466 RGB565, C++17, M5GFX 0.2.36, M5Unified 0.2.29, 6.5 MB app partition per project docs, 8 MB PSRAM. No per-frame heap allocation or direct hardware calls. BeatTracker once per frame; steady movement, beat affects light/size/shape, eased 8/16 beat phrases, slow drift, quiet fallback. Pure black, focal point, bold readable silhouette, 2–4 hues, gentle Molly effects, no rapid full-screen strobes. Preserve non-beat exceptions Clock, Breathe, Meditate, Lost, Flashlight. Keep touch and buttons consistent. Artwork original, no copies of cards. Use layered sprites or compact textures with procedural effects, decode once when feasible. Avoid full-frame animation banks: 466x466 RGB565 is 434312 bytes. Measure actual flash, RAM, PSRAM and frame time rather than assume capacity.

## Batch 1: signature art
79 Bardo: textured luminous iris, independently animated pupil and detailed rotating skulls; traveling beat glow.
80 Faultline: obsidian texture, static fracture mask, traveling light.
81 Living Faultline: branching crack growth, lit tips, healing; preserve story cycle.
16 Rose Bloom: layered petals opening and falling, gentle light.
18 Kundalini: intertwined luminous serpents, rising chakra illumination.
26 The Burn: recognizable effigy silhouette, layered flame and ember lifecycle.
49 Lighter: gravity-aware flame, heat gradient and sparks; crew height retained.
53 Fireflies: soft particle halos, organic meadow, preserve shared phase.
50 Bees: illustrated bee sprites, wings, honeycomb and crew interaction.
2 Disco Ball: reflective facets with moving highlights; credit Justin.

## Batch 2: remaining art
9 Warp Tunnel: luminous perspective ribs and depth.
10 Mandala: layered radial petals, eased morphology.
11 Acid Rings: liquid iridescent ripples, controlled luminance.
12 Fireworks: layered sparks, tails and fading bursts.
13 Spiral Vortex: luminous ribbons with depth.
14 Laser Fan: crisp volumetric-looking light wedges.
15 Sacred Geometry: precision interlocking luminous shapes.
17 Triple Moon: silver crescent textures and soft halo.
19 Healing Aura: layered flowing translucent-looking fields.
20 Akashic Records: original symbolic glyph ring and beams.
21 Golden Spiral: botanical spiral with golden light chase.
22 Orchid: original botanical layers.
23 Sacred Yoni: abstract vesica and luminous petal forms.
24 Inner Portal: organic concentric folds with depth.
25 Sri Yantra: precision triangle geometry and lotus layers.
27 Banana: expressive illustrated character, peeling animation.
28 Hot Dog: illustrated food, steam and toppings.
29 Gate B14: retro airport signage and landing-to-rave transition.
30 Eye: detailed iris, spectrum-driven fibres and pupil.
47 Mega Banana: upgraded Banana artwork, playful rain, preserve secret.
0 Orbits: elegant light trails.
1 Plasma: organic fluid color fields.
3 VU Meter: crisp spectrum styling, retain actual levels.
4 Analog VU: realistic gauge, clear needle.
5 Star Field: deep-space layered stars.
6 Name Plinko: readable name and glowing pegs.
7 Tumble: luminous physical objects, preserve simulation.
8 Marble Maze: textured labyrinth, preserve gameplay.
Justin's originals remain credited; variants are optional.

## Batch 3: seasonal collection
58 Dick in a Box: illustrated gift, censored reveal; 59 Ornament: reflective bauble; 60 Yule Log: realistic embers; 61 Snow Globe: layered snow scene; 62 Light Strand: luminous bulbs; 63 Candy Cane: glossy spiral; 64 Krampus: expressive eyes; 65 Grinch Heart: growing heart; 66 Ugly Sweater: cached knit texture; 67 Santa's Belly: layered character; 68 Stampede: reindeer sprites; 69 Unwrap: ribbon reveal; 76 Ho Ho Ho's: illustrated dancing Santa and typography; 77 Leg Lamp: retro illustrated lamp/kickline. Preserve timing and jokes. 78 New Year: elegant countdown and fireworks, preserve shared overlay.

## Batch 4: applications and OS
31 Crew, 40 Find, 41 Messages, 39 Lost: legible proximity/status, honest no-direction indication, preserve controls and safety.
48 Swarm, 52 Leader, 54 Heartbeat, 55 Mood Ring, 56 Constellation, 57 Hot Potato: polished shared cues, organic graphics, protocol-compatible behavior.
33 Dance Score, 43 Fun Meter, 44 Bounce Sesh: clear playful scoring, private history.
34 Set Times, 35 Boise Arrivals, 36 Clock, 42 Timers, 45 Stopwatch, 46 Tally: high-contrast typography and intuitive hierarchy.
32 Ear Guard: approximate noise indicator, not calibrated dosimeter.
37 Breathe, 38 Meditate: calm original lotus imagery.
51 Flashlight: preserve steady white/red.
70 Rampage, 71 North Pole, 72 Mistletoe, 73 Naughty Meter, 74 Dares, 75 Coal: seasonal visual polish, preserve consent and controls.
OS menus/settings/brightness/name edit, notifications, help, lost, cues, Easter eggs: consistent design, readable critical text, no safety regressions. Web remote: separate GPT branding and local development, no original deployment changes.

## Batch 5: new optional experiences
Mycelium, Entanglement, digital gifting/passport, jellyfish, Ember, dance battles, social badges, event packs. First explore existing IDEAS.md (contacts, private crews, phone authentication, follow-leader color/brightness, firefly overlay, character selection, present swap, elf hunt). Obtain opt-in for social games and new data sharing. Separate protocol experiments from stable visual work.

## Acceptance gates for each batch
Record New/Changed/Fixed in GPT changelog. Build baseline first. Run pio test -e test, pio run -e sim, pio run -e sim-visualizers, pio run -e stopwatch and pio run -e stopwatch-visualizers; report actual RAM/flash after firmware changes. Render baseline and variant with identical demo audio and timing, silence, low brightness approximation, touch and motion where applicable. Use tools/record-gif.sh; verify pattern name and ID. Preserve full-resolution stills too; GIF palette can hide artwork quality. Measure frame times and PSRAM, then physical performance and battery when hardware available. Rebuild separate Windows zips and guide (cover, update page, archive) only after validated changes. Never flash without request. No claims of hardware success based on simulator.


## Implementation record

| Plan area | Shipped into the experimental source | Open |
|---|---|---|
| Flagship | Original component textures for Bardo, Pelagic and Puckling, articulated motion, preserved RGB565 black | Device performance, radio coexistence, physical validation |
| Batch 1 | All ten signature variants in GPT Gallery, with source texture or layered render changes | Visual and hardware acceptance gates |
| Batch 2 | Selectable GPT renditions for the remaining visualizer IDs and Mega Banana in the full build | Native-resolution A/B review and hardware acceptance gates |
| Batch 3 | GPT renderers for the seasonal shows, including a softened shared New Year overlay | Visual and hardware acceptance gates |
| Batch 4 | GPT menu treatment, app control styling, true-black utilities, proximity and dose wording, calm lotus rendering, phone branding and cache | Individual visual review of every tool, physical control and radio testing |
| Batch 5 | Pelagic, Puckling, Mycelium, Entanglement, Ember, two-person local Dance Battle, local Passport, Event Packs and opt-in Gift Badges via in-person codes | Radio-based encounters and other protocol-dependent trials |
