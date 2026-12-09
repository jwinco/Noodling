# Research register

## Inherited evidence
- [Original design guides](guides/README.md), especially guide 1 and guide 2: Claude reports analysis of 9795 curated MilkDrop presets (70% slow feedback decay, approximately 80% no audio-linked rotation, 55% smoothed bass usage). Inherited statistics, not independently reproduced by GPT. Guide 6 records prior pattern fixes.
- Justin's reported rave observation, recorded in guide 3 and 6: exact black makes the display edge disappear on clothing. Adopt RGB565 zero background and local halos, test on real AMOLED.
- [Other builds](research/other-builds.md): upstream research leads for sprite engines and avatars, not verified integrations.
## External reference leads
- [MilkDrop authoring guide](https://milkdrop.org/resources/preset-authoring) and [Ryan Geiss original guide](https://www.geisswerks.com/milkdrop/milkdrop_preset_authoring.html): feedback decay, smoothed audio.
- [G-Force documentation](https://www.soundspectrum.com/g-force/Documentation/background.html): independent waves, flows, palettes.
- [Magnetosphere](https://roberthodgin.com/project/magnetosphere), [2.0](https://roberthodgin.com/project/magnetosphere-2-0): force-driven particle motion and ribbons.
- [projectM curated presets](https://github.com/projectM-visualizer/presets-cream-of-the-crop): corpus for possible independent analysis.
These URLs are recorded reference leads; external claims in flagship spec should be rechecked before treating as independently confirmed. No third-party artwork or code imported.
## Decisions and rationale
Separate autonomous movement, musical accents and phrase/slow evolution; use smoothed bands and BeatTracker once/frame; no audio-driven spin/travel speed. Use cropped textured layers and bounded procedural deformation rather than storing animation banks. Use original creature design and non-punitive pet state. Keep artistic visualizers distinct from legible utility/safety screens. Memory evidence motivates shared scratch allocation and stripped build guards. Validate with actual CI logs and real hardware rather than assumptions.

## Component art and rendering

Generated two original multi-component atlases for this branch. The originals and conversion assumptions are recorded in [artwork/README.md](artwork/README.md). An 8-bit index with a 256-entry RGB565 palette keeps the visual art in flash. The affine compositor uses fixed-point source coordinates across a 256-pixel scanline and skips transparent pixels via M5GFX. Eye and bell textures retain their surface detail while smaller effects respond through independent geometry. Compare graphics and footprint with the earlier procedural prototypes before selecting a release.
