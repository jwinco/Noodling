# Bugs, risks and verification queue

Status labels: confirmed issue, observed warning, suspected risk, pending validation. Do not call an item fixed until reproduced and retested; preserve resolution history.

| ID | Status | Description / evidence | Acceptance |
|---|---|---|---|
| GPT-001 | Confirmed resource regression | Stripped build static RAM +5568 bytes and flash +3668 despite Bardo 82 unavailable; compare baseline and experiment 1 CI logs. | Exclude unused full-only state/code and show stripped memory delta. |
| GPT-002 | Pending validation | Bardo 82 to 79 radio mapping applied in App.cpp selection/update; Party::setStatus and crew reset paths need audit, plus sync/follow same-equivalent behavior. | Test mixed baseline/GPT peers, selecting, joining, resetting crew, following, phone commands; no unsupported IDs broadcast or involuntary pattern jumps. |
| GPT-003 | Pending validation | Bardo prototype compiles; generic smoke test does not prove actual pattern 82 rendered. | Record actual pattern 82 with identical baseline audio and silence, inspect motion, black pixels and rim. |
| GPT-004 | Observed upstream warning | MarbleMazePattern.cpp lines 375/408 snprintf format truncation warnings in baseline and GPT CI. | Reproduce with extreme inputs, fix only GPT copy if needed, test text layout; advise upstream. |
| GPT-005 | Observed upstream warning | platform_device_party.cpp NimBLEService::start deprecated (baseline and GPT). | Verify pinned dependency behavior before removing; test phone connection. |
| GPT-006 | Pending validation | Runtime internal heap, PSRAM, frame rate, battery and radio coexistence unmeasured. | Add instrumentation; test physical watch under demanding art and radio load. |
| GPT-007 | Known documentation limitation | Copied previews, Windows ZIPs, guide PDF and installer refer to baseline. | Rebuild GPT artifacts and update guide with verified release; never overwrite original Pages. |
| GPT-008 | Planned | High quality artwork pipeline and living movement not implemented; avoid representing concepts as completed features. | Native-res animation A/B, actual device memory/performance and visual review. |

Source: [baseline firmware log](https://github.com/jwinco/Noodling/actions/runs/48192268781/job/147922884451), [experiment firmware log](https://github.com/jwinco/Noodling/actions/runs/48192562427/job/147923897978).

Experiment 2: GPT-001 registration guard implemented, awaiting measured build; GPT-002 reset mapping corrected, still needs mixed-peer tests. GPT-009: Pelagic 83 procedural appearance, touch, tentacle continuity and frame rate require actual preview and hardware validation.
