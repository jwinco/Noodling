# Party Puck GPT Edition

Baseline: Party Puck Update 24, commit a21707e4ea04d079b95a9cb4c4cfbb6d7c5ef59d.

## Isolation
- Work only on branch `gpt-party-puck` and paths under `m5-stopwatch-gpt/`. Never change the original `m5-stopwatch/` tree, root deployment workflows, or main branch. No force pushes or history rewrites.
- Preserve Justin Belcher's MIT license and original authorship, plus existing contributor attribution.
- Treat copied documentation, binaries and previews as baseline artifacts until rebuilt; do not claim they describe new changes.
- Audit relative paths, build tooling, simulator and web deployment before declaring the copy independently buildable. Do not publish to the existing phone remote or firmware release paths.

## Direction
Offline-first festival wearable, not an AI assistant. Preserve the baseline features and crew-radio compatibility. Prefer original artwork plus efficient beat-reactive procedural animation. Retain existing visualizers for A/B comparison. Target 466x466 RGB565 on ESP32-S3; no per-frame heap allocation; steady movement speed independent of audio; eased phrase transitions; black background. Provide globally accessible gentle-effects options. Prioritize battery life and real-device validation.

## Validation
Use existing simulator and tests; separately report host compilation, actual firmware build, and physical testing. Never equate simulation with hardware validation. Record all GPT-specific changes in GPT-CHANGELOG.md. No secrets, private personal data, or unlicensed artwork in this public repository.
