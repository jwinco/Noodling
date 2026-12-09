# Bugs, risks and verification queue

Status labels: confirmed issue, observed warning, suspected risk, pending validation. Do not call an item fixed until reproduced and retested; preserve resolution history.

| ID | Status | Description / evidence | Acceptance |
|---|---|---|---|
| GPT-001 | Fixed in fa3b9db and verified in CI | Stripped build static RAM +5568 bytes and flash +3668 despite Bardo 82 unavailable; compare baseline and experiment 1 CI logs. | Exclude unused full-only state/code and show stripped memory delta. |
| GPT-002 | Pending validation | Bardo 82 to 79 radio mapping applied in App.cpp selection/update; Party::setStatus and crew reset paths need audit, plus sync/follow same-equivalent behavior. | Test mixed baseline/GPT peers, selecting, joining, resetting crew, following, phone commands; no unsupported IDs broadcast or involuntary pattern jumps. |
| GPT-003 | Simulator verification complete | Captured Bardo 82 at 90, 124, 140 and 180 BPM and in silence. Fixed-clock images at 124 BPM measure 61.1% black in music and 61.2% in silence. | Physical AMOLED and performance checks remain open under GPT-006. |
| GPT-004 | Buffer corrected in GPT | The LEVEL label buffers now accommodate the longest signed decimal int and terminator. The full simulator rendered Marble Maze at its normal entry point. | Upstream may apply the same buffer sizing in its own branch. |
| GPT-005 | Observed upstream warning | platform_device_party.cpp NimBLEService::start deprecated (baseline and GPT). | Verify pinned dependency behavior before removing; test phone connection. |
| GPT-006 | Pending validation | Runtime internal heap, PSRAM, frame rate, battery and radio coexistence unmeasured. | Add instrumentation; test physical watch under demanding art and radio load. |
| GPT-007 | Known documentation limitation | Copied previews, Windows ZIPs, guide PDF and installer refer to baseline. | Rebuild GPT artifacts and update guide with verified release; never overwrite original Pages. |
| GPT-008 | Implemented, device verification pending | Original indexed component masters, independent motion and fixed-clock A/B capture are in the GPT branch. | Measure frame timings, display brightness and power with a physical watch. |

Source: [baseline firmware log](https://github.com/jwinco/Noodling/actions/runs/48192268781/job/147922884451), [experiment firmware log](https://github.com/jwinco/Noodling/actions/runs/48192562427/job/147923897978).

Experiment 2: GPT-001 registration guard implemented and matching baseline sizes verified in CI run 48196026163; GPT-002 reset mapping corrected, still needs mixed-peer tests. GPT-009: Textured Pelagic 83 rendered in 466×466 music and silence captures, including held touch. Physical tentacle continuity and frame rate remain under GPT-006.

## 2026-12-09 findings

- GPT-002, phone-status issue found in source. `Party::update` could overwrite the actual app ID before replying. Keep the local ID in `Party` and translate solely at crew call sites. Simulator confirmed all 15 Gallery beacon and phone status IDs, plus retained Bardo variant when a leader advertised Bardo 79 and followed a leader advertising Fireworks 12. Physical mixed peers remain pending.
- GPT-010, inherited Settings row capacity. Features lists 18 rows but the renderer allowed 16. Raised capacity to 18 and added compile-time checks for both Settings lists. Button navigation reached the New Year countdown and Easter eggs rows in a simulator capture. Physical interaction remains pending.
- GPT-011, local build setup. The device package installer overwrote the CA path and rejected the proxy certificate. Restored TLS trust by adding the Cloud CA roots to the temporary toolchain's own certificate bundle. Host and device builds use separate build directories to avoid SCons deleting another build's scratch state.
- GPT-012, ESP32 clipping type mismatch. The device treats the M5GFX canvas dimension typedef differently from native GCC. Explicit int conversion applied before clipping. Full ESP32-S3 compilation passed in the following local build.
- GPT-013, Disco Ball negative space. First 124 BPM full simulator screenshot had 49.2% black within the visible circle. Limited reflected spot angles and intensity, then reduced the ball diameter. Fixed-clock recheck at 124 BPM and in silence measured 62.4% black.
- GPT-014, artwork generation atomicity. Concurrent compilation read a partially written generated include. The packer now writes to a temporary file and replaces the complete output in one operation.
- GPT-015, Mycelium start. The first formatted frame was nearly black while the colony grew. Added a small nucleus and immediately visible short branches. Rechecked at 124 BPM and in silence, where the fixed-clock frame measured 98.9% black with visible branching.
