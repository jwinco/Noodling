# Claude edition: memory ledger

From `pio run -e stopwatch` and `pio run -e stopwatch-visualizers` in
`firmware/`. RAM is static internal RAM out of 327,680 bytes; flash is the
6.5 MB app partition (6,553,600 bytes). The watch's 8 MB PSRAM is not
counted, and runtime use (heap, PSRAM, frame time, battery) has not been
measured: no watch yet.

Review points, as ChatGPT proposed: static RAM 70% (look for savings before
adding), 75% (needs a reason); flash 60% and 75%. No memory taken per frame.

| Date | Update | Full RAM | Full flash | Visualizers RAM | Visualizers flash |
|---|---|---|---|---|---|
| 2026-12-08 | 24 Living Faultline wider | 67.7% | 28.6% | not recorded | not recorded |
| 2026-12-08 | 25 Living Art, Bardo Reimagined | 70.4% | 41.4% | not recorded | not recorded |
| 2026-12-09 | 26 Living Art warps | 71.2% | 41.4% | not recorded | not recorded |
| 2026-12-09 | 27 Dusty (cartoon) | 71.3% | 41.7% | not recorded | not recorded |
| 2026-12-09 | 28 Dusty (glowing) | 71.8% (235,356 B) | 41.8% (2,740,623 B) | 57.2% (187,532 B) | 28.6% (1,871,523 B) |
| 2026-12-09 | 29 crew numbers, trimmed visualizers build | 71.8% (235,356 B) | 41.8% (2,740,703 B) | 43.7% (143,324 B) | 12.8% (837,847 B) |
| 2026-12-09 | 30 menus hold 24 rows, crew reset mapped | 72.0% (236,028 B) | 41.8% (2,740,831 B) | 43.9% (143,996 B) | 12.8% (837,823 B) |
| 2026-12-10 | 31 welcome, patterns and App in PSRAM, fast drawing | 28.7% (93,940 B) | 41.9% (2,742,767 B) | 12.0% (39,460 B) | 12.9% (845,463 B) |
| 2026-12-10 | 32 Dusty remembers you (bond, tickle, hearts, resume) | 28.7% (93,972 B) | 41.9% (2,745,875 B) | 12.0% (39,460 B) | 12.9% (845,463 B) |
| 2026-12-10 | 33 Snowman Globe | 28.7% (93,988 B) | 42.1% (2,756,423 B) | 12.0% (39,460 B) | 12.9% (845,463 B) |
| 2026-12-11 | 34 Gizmoth gremlin rules | 28.7% (93,988 B) | 42.1% (2,761,515 B) | 12.0% (39,460 B) | 12.9% (845,463 B) |
| 2026-12-11 | 35 Gizmoth's voice | 28.7% (94,004 B) | 42.3% (2,774,491 B) | 12.0% (39,476 B) | 12.9% (846,011 B) |
| 2026-12-11 | 36 A steadier beat (+2,312 B static RAM: the bigger beat tracker) | 29.4% (96,316 B) | 42.4% (2,779,271 B) | 12.0% (39,484 B) | 13.0% (849,507 B) |
| 2026-12-11 | 37 Crew radio check | 29.4% (96,332 B) | 42.4% (2,780,483 B) | 12.0% (39,484 B) | 13.0% (849,507 B) |
| 2026-12-11 | 38 Beat back to update 35, crew radio stays awake | 28.7% (94,020 B) | 42.4% (2,776,875 B) | 12.0% (39,476 B) | 12.9% (846,011 B) |
| 2026-12-11 | 39 Settings, Beat | 28.7% (94,100 B) | 42.4% (2,778,559 B) | 12.1% (39,500 B) | 12.9% (846,731 B) |
| 2026-12-11 | 40 Crew receive buffer fixed (+1,024 B: 16 packets x 64 more bytes) | 29.0% (95,132 B) | 42.4% (2,778,607 B) | 12.1% (39,500 B) | 12.9% (846,731 B) |
| 2026-12-11 | 41 Tap to stop a SHOUT | 29.0% (95,132 B) | 42.4% (2,778,719 B) | 12.1% (39,500 B) | 12.9% (846,731 B) |
| 2026-12-11 | 42 Holiday (Holly, Candle), Snowman Globe physics (holly table kept in the pattern, in PSRAM: +32 B internal) | 29.0% (95,164 B) | 42.6% (2,789,943 B) | 12.1% (39,500 B) | 12.9% (846,731 B) |
| 2026-12-11 | 43 Gallery: 18 living art pieces (~600 KB of JPEGs); patterns made in PSRAM (as globals they cost 4,392 B internal) | 29.2% (95,524 B) | 51.8% (3,392,683 B) | 12.1% (39,500 B) | 12.9% (846,731 B) |
| 2026-12-11 | 44 Molly's shows only in her edition (her classes and paintings no longer linked here), Background setting. Molly's edition (`stopwatch-molly`): 29.3% (96,012 B) RAM, 51.8% (3,395,171 B) flash | 26.0% (85,052 B) | 49.0% (3,214,535 B) | 12.0% (39,340 B) | 12.6% (828,107 B) |
| 2026-12-11 | 45 Dragon Piggy group (3 drawn shows, 4 of Celeste's pictures, ~430 KB of JPEGs), TAP friend build. Molly's edition: 29.3% (96,124 B) RAM, 58.6% (3,837,783 B) flash; TAP: the same as B14 (85,164 B, 3,657,383 B) | 26.0% (85,164 B) | 55.8% (3,657,319 B) | 12.0% (39,340 B) | 12.6% (828,107 B) |
| 2026-12-11 | 46 Team Celeste and Dance Commander taken out. Molly's edition: 29.3% (96,092 B) RAM, 58.4% (3,829,803 B) flash; TAP as B14 | 26.0% (85,132 B) | 55.7% (3,649,243 B) | 12.0% (39,340 B) | 12.6% (828,107 B) |
| 2026-12-11 | 47 ChatGPT's Celeste pictures (8 pieces, ~456 KB of JPEGs), sharp living art. Molly's edition: 29.3% (96,172 B) RAM, 58.9% (3,860,883 B) flash; TAP as B14 | 26.0% (85,196 B) | 56.2% (3,680,223 B) | 12.0% (39,340 B) | 12.6% (828,107 B) |
| 2026-12-11 | 48 TAP all TAP (no Boise, Rampage or Celeste): TAP 25.9% (84,924 B) RAM, 48.7% (3,194,603 B) flash. Molly's edition: 29.3% (96,172 B), 58.9% (3,860,883 B) | 26.0% (85,196 B) | 56.2% (3,680,207 B) | 12.0% (39,340 B) | 12.6% (828,107 B) |
| 2026-12-11 | 49 TAP's Seasonal group and guide, 14:14 sign fix: TAP 25.9% (85,004 B) RAM, 48.9% (3,203,679 B) flash. Molly's edition: 29.3% (96,172 B), 58.9% (3,860,919 B) | 26.0% (85,196 B) | 56.2% (3,680,243 B) | 12.0% (39,340 B) | 12.6% (828,107 B) |
| 2026-12-12 | 50 Gizmoth's care buttons and props, Bluetooth names, Turn off: TAP 26.0% (85,140 B) RAM, 49.4% (3,236,115 B) flash. Molly's edition: 29.4% (96,308 B), 59.4% (3,894,083 B) | 26.0% (85,332 B) | 56.7% (3,712,963 B) | 12.0% (39,340 B) | 12.6% (828,107 B) |
| 2026-12-16 | 51 Molly's own Meditate (her edition only; the bells, about 96 KB, live in PSRAM with the pattern): TAP 26.0% (85,140 B) RAM, 49.4% (3,236,151 B) flash. Molly's edition: 29.5% (96,820 B), 59.5% (3,900,147 B) | 26.0% (85,332 B) | 56.7% (3,712,983 B) | 12.0% (39,340 B) | 12.6% (828,107 B) |
| 2026-12-16 | 52 Simpler menus: Light Shows folder, merged groups, Settings last, no wrap. TAP 26.0% (85,140 B) RAM, 49.4% (3,237,883 B) flash. Molly's edition: 29.5% (96,820 B), 59.5% (3,901,551 B) | 26.0% (85,332 B) | 56.7% (3,714,035 B) | 12.0% (39,340 B) | 12.6% (828,191 B) |
| 2026-12-17 | 53 Liquid Light, Firefly Jar, Koi Pond, battery timer, port power off (Liquid Light's sine table kept in the pattern, PSRAM). TAP 26.0% (85,196 B) RAM, 49.6% (3,253,575 B) flash. Molly's edition: 29.6% (96,876 B), 59.8% (3,917,007 B) | 26.1% (85,388 B) | 56.9% (3,731,275 B) | 12.0% (39,340 B) | 12.6% (828,499 B) |
| 2026-12-17 | 54 DJ booth, N2N, Rampage DJ, Santa Strip, Hello My Name Is, Radiance (Molly), Candle cache (in the pattern, PSRAM). TAP 26.0% (85,212 B) RAM, 49.9% (3,268,899 B) flash. Molly's edition: 29.6% (96,956 B), 60.3% (3,953,151 B) | 26.1% (85,452 B) | 57.5% (3,765,107 B) | 12.0% (39,340 B) | 12.6% (828,499 B) |
| 2026-12-18 | 55 Devin's Fun Meter (474 KB dial artwork in flash; the visualizers build drops it). TAP 26.0% (85,228 B) RAM, 57.2% (3,749,607 B) flash. Molly's edition: 29.6% (96,972 B), 67.7% (4,434,291 B) | 26.1% (85,468 B) | 64.8% (4,245,507 B) | 12.0% (39,340 B) | 12.6% (828,663 B) |
| 2026-12-19 | 56 Name on the clock, touch fix and Touch check, ear guard 98. TAP 26.0% (85,260 B) RAM, 57.3% (3,755,075 B) flash. Molly's edition: 29.6% (97,004 B), 67.7% (4,439,679 B) | 26.1% (85,500 B) | 64.9% (4,250,999 B) | 12.0% (39,356 B) | 12.9% (845,759 B) |
| 2026-12-19 | 57 Turntable, DJ commands over every show. TAP 26.0% (85,276 B) RAM, 57.5% (3,769,075 B) flash. Molly's edition: 29.6% (97,020 B), 67.9% (4,452,671 B) | 26.1% (85,516 B) | 65.1% (4,263,891 B) | 12.0% (39,356 B) | 12.9% (845,871 B) |
| 2026-12-19 | 58 Fast charge. TAP 26.0% (85,276 B) RAM, 57.5% (3,769,715 B) flash. Molly's edition: 29.6% (97,020 B), 68.0% (4,453,251 B) | 26.1% (85,516 B) | 65.1% (4,264,495 B) | 12.0% (39,356 B) | 12.9% (845,871 B) |
| 2026-12-22 | 59 phone answers sent whole (Molly 29.6% / 68.0%, TAP 26.0% / 57.5%) | 26.1% (85,516 B) | 65.1% (4,264,703 B) | 12.0% (39,356 B) | 12.9% (845,871 B) |
| 2026-12-22 | 60 Settings sorted into pages (Molly 29.6% / 68.0%, TAP 26.0% / 57.5%) | 26.1% (85,516 B) | 65.1% (4,266,187 B) | 12.0% (39,356 B) | 12.9% (845,875 B) |
| 2026-12-22 | 61 top buttons to sleep, built-in touch fix, last restart (Molly 29.6% / 68.0%, TAP 26.0% / 57.6%) | 26.1% (85,516 B) | 65.1% (4,269,391 B) | 12.0% (39,364 B) | 12.9% (846,023 B) |
| 2026-12-22 | 62 Seasonal folder (Molly 29.6% (97,020 B) / 68.0% (4,458,207 B), TAP 26.0% (85,276 B) / 57.6% (3,774,883 B)) | 26.1% (85,516 B) | 65.2% (4,269,683 B) | 12.0% (39,364 B) | 12.9% (846,023 B) |
| 2026-12-22 | 63 Devin's newest dial, his meter in Beat Shows too (Molly 29.6% (97,020 B) / 68.0% (4,458,207 B), TAP 26.0% (85,276 B) / 57.6% (3,774,899 B)) | 26.1% (85,516 B) | 65.2% (4,269,683 B) | 12.0% (39,364 B) | 12.9% (846,007 B) |
| 2026-12-22 | 64 Devin's meter in the visualizers build (Molly 29.6% (97,020 B) / 68.0% (4,458,207 B), TAP 26.0% (85,276 B) / 57.6% (3,774,899 B)) | 26.1% (85,516 B) | 65.2% (4,269,683 B) | 12.0% (39,380 B) | 20.2% (1,326,247 B) |
| 2026-12-22 | 65 Buzz for alerts, Watch log, sleep fix (Molly 29.6% (97,156 B) / 68.1% (4,465,311 B), TAP 26.1% (85,412 B) / 57.7% (3,781,871 B)) | 26.1% (85,652 B) | 65.3% (4,276,707 B) | 12.0% (39,428 B) | 20.3% (1,329,287 B) |
| 2026-12-23 | 66 Nutcracker Badge (Molly 29.8% (97,524 B) / 70.4% (4,612,799 B), TAP 26.2% (85,780 B) / 60.0% (3,929,327 B)) | 26.3% (86,020 B) | 67.5% (4,424,167 B) | 12.0% (39,428 B) | 20.3% (1,329,287 B) |
| 2026-12-24 | 67 Start with the last app, Speed check, watch log in two memories (+1,060 B static RAM: the second trail copy in .noinit, as on the Kids Puck; Molly 30.1% (98,584 B) / 70.4% (4,614,131 B), TAP 26.5% (86,840 B) / 60.0% (3,930,495 B)) | 26.6% (87,080 B) | 67.5% (4,425,331 B) | 12.4% (40,480 B) | 20.3% (1,329,451 B) |
| 2026-12-24 | 68 It's a Puck, checks card (Molly 30.1% (98,584 B) / 70.4% (4,614,083 B), TAP 26.5% (86,840 B) / 60.0% (3,930,479 B)) | 26.6% (87,080 B) | 67.5% (4,425,283 B) | 12.4% (40,480 B) | 20.3% (1,329,451 B) |
| 2026-12-24 | 69 Bigger program area (flash now of 14,548,992 B, was 6,553,600), Calm screens, Party night (Molly 30.1% (98,584 B) / 31.7% (4,615,375 B), TAP 26.5% (86,840 B) / 27.0% (3,931,511 B)) | 26.6% (87,080 B) | 30.4% (4,426,495 B) | 12.4% (40,480 B) | 9.1% (1,329,555 B) |
| 2026-12-30 | 70 Off at 3%, from the Kids Puck (Molly 30.1% (98,584 B) / 31.7% (4,617,323 B), TAP 26.5% (86,840 B) / 27.0% (3,933,519 B)) | 26.6% (87,080 B) | 30.4% (4,428,455 B) | 12.4% (40,480 B) | 9.1% (1,329,575 B) |
| 2026-12-31 | 71 Archived shows, Games, new Banana, hold to type (Molly 30.1% (98,600 B) / 31.8% (4,619,759 B), TAP 26.5% (86,856 B) / 27.1% (3,935,735 B)) | 26.6% (87,096 B) | 30.5% (4,430,679 B) | 12.3% (40,424 B) | 9.2% (1,331,679 B) |
| 2026-12-31 | 72 New Year: cork pop, ChatGPT pictures, home row, 11:50 (Molly 30.5% (99,968 B) / 38.6% (5,611,079 B), TAP 26.9% (88,224 B) / 33.9% (4,926,955 B)) | 27.0% (88,464 B) | 37.3% (5,422,055 B) | 12.3% (40,424 B) | 9.2% (1,331,703 B) |
| 2026-12-31 | 73 Three Celeste shows archived (Molly 30.5% (99,968 B) / 38.6% (5,611,063 B), TAP unchanged) | 27.0% (88,464 B) | 37.3% (5,422,039 B) | 12.3% (40,424 B) | 9.2% (1,331,703 B) |
| 2026-12-31 | 74 New Year pictures and Nutcracker at the Puck's 480 width (Molly 30.5% (99,968 B) / 38.6% (5,611,355 B), TAP 26.9% (88,224 B) / 33.9% (4,927,247 B)) | 27.0% (88,464 B) | 37.3% (5,422,335 B) | 12.3% (40,424 B) | 9.2% (1,331,703 B) |

Full build static RAM is past the 70% review point. The biggest single
users of internal RAM (`nm -S --size-sort` on `firmware.elf`, update 29):
Tumble 36.1 KB, the App object 27.7 KB, Disco Ball 22.2 KB, Fireworks
10.3 KB, Marble Maze 7.0 KB, Faultline's crack segments 7.0 KB, Star Field
4.8 KB. Tumble, Disco Ball, Fireworks, Marble Maze and Star Field are
Justin's; moving their big arrays into PSRAM (allocated once) would free
about 80 KB, but should be agreed with him so his updates still merge.

Update 31 did the move: every pattern object (`made<T>()` in `registry.cpp`)
and the App are now built in PSRAM through `platform::allocLarge`, without
touching the code inside Justin's patterns. Free internal RAM at start is
unmeasured on the watch; the welcome screen and the 5-second speed log
show it.
