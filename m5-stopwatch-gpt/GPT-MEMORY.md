# Resource ledger and budget

## Verified compile measurements (2026-12-08 Boise)
PlatformIO reports 327680 bytes static RAM denominator and 6553600 bytes app flash partition. These are not runtime free heap or total physical flash. Documented device has 16 MB total flash and 8 MB PSRAM, not included in RAM percentage.

| Commit / build | RAM bytes | RAM % | Flash bytes | Flash % | CI |
|---|---:|---:|---:|---:|---|
| 756989d full baseline | 221740 | 67.7 | 1875967 | 28.6 | [log](https://github.com/jwinco/Noodling/actions/runs/48192268781/job/147922884451) |
| 756989d stripped baseline | 173924 | 53.1 | 991935 | 15.1 | same |
| 3d9ad04 full Bardo | 227308 | 69.4 | 1879995 | 28.7 | [log](https://github.com/jwinco/Noodling/actions/runs/48192562427/job/147923897978) |
| 3d9ad04 stripped Bardo | 179492 | 54.8 | 995603 | 15.2 | same |
| c5975e9 full docs-only | 227308 | 69.4 | 1879995 | 28.7 | [log](https://github.com/jwinco/Noodling/actions/runs/48193101436/job/147925750356) |
| c5975e9 stripped docs-only | 179492 | 54.8 | 995603 | 15.2 | same |
| c202edd flagship docs | pending | pending | pending | pending | [run](https://github.com/jwinco/Noodling/actions/runs/48194311279) |

Full experiment delta +5568 RAM/+4028 flash. Stripped +5568 RAM/+3668 flash. Full reported static RAM headroom 100372 bytes, app flash headroom 4673605 bytes, NOT safe runtime allocation allowance. Baseline upstream CLAUDE.md Update 24 recorded 67.7% / 28.6%, agrees with measured duplicate.

## Proposed guardrails (not hardware guarantees)
- Aim to reduce full static RAM toward baseline. Investigate at >=70%; require explicit review at >=75%. Do not treat remaining static denominator as free heap. Measure runtime peak, minimum free and largest contiguous internal block with radio/audio active before release.
- Flash planning review at 60%, stronger review at 75%; retain room for updates and existing apps. Never exceed app partition. Record packed asset bytes and decoded RAM separately. Do not infer capacity for OTA or NVS from app headroom.
- 466x466 RGB565 surface 434312 bytes (424.13 KiB); two 868624. 256x256 131072 bytes. Prefer cropped component assets, reuse shared scene scratch storage and PSRAM for bulk buffers where supported; avoid per-pattern permanent allocations, per-frame decode and per-frame heap allocations. Preserve black backgrounds. Test allocation failure and graceful fallback.
- Track actual FPS and p50/p95 frame times, peak/min/largest free internal/PSRAM, battery current/runtime at matched brightness. Target 60 FPS, provisional minimum 30 sustained, hardware unverified. No assertion of battery savings without measurement.

## Required record per firmware change
Date, commit, build run, both variants RAM and flash exact bytes/% and deltas, asset footprint, test outcome, runtime metrics or explicitly unmeasured, regression decision. Reconcile pending CI at next check. Actual runtime values currently unknown. Use GitHub job logs rather than compressed artifact ZIP size.

Experiment 2: pending CI measurements. Pelagic chain coordinates are 8 x 13 x 8 = 832 bytes of state, excluding tracker, steering and other members. No per-frame heap allocation in new source. Stripped registry guards intended to remove both GPT objects; verify actual compiler output.
