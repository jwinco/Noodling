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
| c202edd full flagship docs | 227308 | 69.4 | 1879995 | 28.7 | [log](https://github.com/jwinco/Noodling/actions/runs/48194311279/job/147929953898) |
| c202edd stripped flagship docs | 179492 | 54.8 | 995603 | 15.2 | same |
| f6395af full documentation | 227308 | 69.4 | 1879995 | 28.7 | [log](https://github.com/jwinco/Noodling/actions/runs/48195107403/job/147932718231) |
| f6395af stripped documentation | 179492 | 54.8 | 995603 | 15.2 | same |
| fa3b9db full Pelagic prototype | 228364 | 69.7 | 1885735 | 28.8 | [log](https://github.com/jwinco/Noodling/actions/runs/48196026163/job/147935917929) |
| fa3b9db stripped Pelagic prototype | 173924 | 53.1 | 991935 | 15.1 | same |

Full experiment delta +5568 RAM/+4028 flash. Stripped +5568 RAM/+3668 flash. Full reported static RAM headroom 100372 bytes, app flash headroom 4673605 bytes, NOT safe runtime allocation allowance. Baseline upstream CLAUDE.md Update 24 recorded 67.7% / 28.6%, agrees with measured duplicate.

## Proposed guardrails (not hardware guarantees)
- Aim to reduce full static RAM toward baseline. Investigate at >=70%; require explicit review at >=75%. Do not treat remaining static denominator as free heap. Measure runtime peak, minimum free and largest contiguous internal block with radio/audio active before release.
- Flash planning review at 60%, stronger review at 75%; retain room for updates and existing apps. Never exceed app partition. Record packed asset bytes and decoded RAM separately. Do not infer capacity for OTA or NVS from app headroom.
- 466x466 RGB565 surface 434312 bytes (424.13 KiB); two 868624. 256x256 131072 bytes. Prefer cropped component assets, reuse shared scene scratch storage and PSRAM for bulk buffers where supported; avoid per-pattern permanent allocations, per-frame decode and per-frame heap allocations. Preserve black backgrounds. Test allocation failure and graceful fallback.
- Track actual FPS and p50/p95 frame times, peak/min/largest free internal/PSRAM, battery current/runtime at matched brightness. Target 60 FPS, provisional minimum 30 sustained, hardware unverified. No assertion of battery savings without measurement.

## Required record per firmware change
Date, commit, build run, both variants RAM and flash exact bytes/% and deltas, asset footprint, test outcome, runtime metrics or explicitly unmeasured, regression decision. Reconcile pending CI at next check. Actual runtime values currently unknown. Use GitHub job logs rather than compressed artifact ZIP size.

Experiment 2 reconciled. Full adds 1056 RAM bytes and 5740 flash bytes over the Bardo prototype. Stripped matches the isolated baseline exactly, recovering 5568 RAM bytes and 3668 app flash bytes. Pelagic chain coordinates are 8 × 13 × 8 = 832 bytes of state, excluding tracker, steering and other members.

## 2026-12-09 component-art development

The first eight indexed arrays contain 137,448 pixel indices and eight 512-byte RGB565 palettes. The festival and visualizer components add 82,232 pixel indices and seven further palettes. The winter atlas adds the final nine components. Across all 24 textures the arrays contain 321,583 bytes of indices and 12,288 bytes of palettes, or 333,871 bytes before descriptors and alignment. The compositor uses up to 512 bytes for a tinted palette and 512 bytes for a scanline on the stack. The original masters remain outside the firmware tree. Actual linked full/stripped sizes and deltas will be reconciled after the current local builds and dedicated CI. On-device heap, PSRAM, frame pacing and power are unmeasured.

| Local snapshot | Variant | Static RAM | App flash | Build |
|---|---|---:|---:|---|
| 2026-12-09 Batch 1 and 2 source | Full | 226100/327680 (69.0%) | 2138035/6553600 (32.6%) | PlatformIO stopwatch |
| 2026-12-09 Batch 1 and 2 source | Visualizers only | 174092/327680 (53.1%) | 1001859/6553600 (15.3%) | PlatformIO stopwatch-visualizers |

Compared with the isolated Update 24 baseline, that full snapshot adds 4360 RAM bytes and 262068 app flash bytes. Stripped adds 168 RAM bytes and 9924 flash bytes. Compared with experiment 1, stripped RAM drops by 5400 bytes, with image data excluded from stripped and smaller visualizer additions retained. Current final sources are building again.

| Revision | Variant | Static RAM | App flash | Build |
|---|---|---:|---:|---|
| f892fd8 | Full | 227692/327680 (69.5%) | 2258491/6553600 (34.5%) | [Dedicated CI](https://github.com/jwinco/Noodling/actions/runs/48203283362) and local PlatformIO |
| f892fd8 | Visualizers only | 174092/327680 (53.1%) | 1004291/6553600 (15.3%) | same |

Local f892fd8 delta from isolated baseline is +5952 RAM and +382524 app flash bytes full, and +168 RAM and +12356 app flash bytes stripped. Gift Badges adds a local state machine and no bitmap data. Dedicated CI measured f892fd8 flash at 2258571 full and 1004339 stripped, with the same RAM as local. See [job log](https://github.com/jwinco/Noodling/actions/runs/48203283362/job/147960747441).


| Revision | Variant | Static RAM | App flash | Build |
|---|---|---:|---:|---|
| 1ee617b | Full | 227748/327680 (69.5%) | 2261879/6553600 (34.5%) | Local PlatformIO |
| 1ee617b | Visualizers only | 174092/327680 (53.1%) | 1004291/6553600 (15.3%) | Local PlatformIO |

Local Gift Badges delta is +56 RAM bytes and +3388 app flash bytes full, with stripped sizes unchanged. Firmware compiled with the pinned ESP32-S3 toolchain. The linked stripped ELF has no GPT artwork or extras symbols.

| Revision | Variant | Static RAM | App flash | Verification |
|---|---|---:|---:|---|
| 1ee617b | Full | 227748/327680 (69.5%) | 2261959/6553600 (34.5%) | [CI firmware log](https://github.com/jwinco/Noodling/actions/runs/48203970388/job/147963066198) |
| 1ee617b | Visualizers only | 174092/327680 (53.1%) | 1004339/6553600 (15.3%) | same |

Hosted deltas from f892fd8 are +56 RAM and +3388 app flash bytes full, and zero in the stripped build. Deltas from the isolated Update 24 baseline are +6008 RAM and +385992 flash bytes full, and +168 RAM and +12404 flash bytes stripped. Hosted static RAM matches local. Hosted flash is 80 bytes higher full and 48 bytes higher stripped. Both builds fit their configured app partitions. Runtime memory, frame time, battery and radio performance still require the physical watch.
