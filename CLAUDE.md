# Noodling

The owner's projects and experiments, one folder each. `README.md` is the
index.

## Working with the owner

- Not a developer. Explain things plainly, without jargon, and say what to
  click or type.
- Never use the em dash in anything written for them. Use " - " if a dash is
  needed.
- They can't see a simulator window from a cloud session. Show visual work
  as an animated GIF (see `m5-stopwatch/tools/record-gif.sh`), not a still.
- Push to GitHub only when asked.
- Credit Justin Belcher wherever his work is used or described: READMEs,
  commit messages, anything shared. `m5-stopwatch/README.md` has the full
  credits; keep it up to date when adding things.

## m5-stopwatch

Light patterns for the M5Stack StopWatch (ESP32-S3, 466 x 466 round AMOLED,
microphone, motion sensor, touch, two buttons). The owner wears it as a
totem pin at EDM shows, so **every new pattern must react to the beat**.

- `firmware/` is Justin Belcher's project (github.com/jkbelcher/Stopwatch,
  MIT), brought in with `git subtree` so his history is kept. Its own
  `CLAUDE.md` and the `/new-pattern` skill in `firmware/.claude/skills/`
  cover the code in depth. Work inside `firmware/` for anything in the code:
  that is where the skill and his notes load.
- The beat detector is `firmware/lib/fx_core/src/fx/beat.h` (`fx::BeatTracker`).
  The beat patterns are 9 to 15 in `firmware/src/patterns/registry.cpp`.
- Patterns 16 to 25 are for the owner's wife, Molly: nature, the sacred
  feminine, witchcraft, tantra, chakras, reiki and healing touch, the
  Akashic records. Design for her with organic, flowing shapes and soft,
  glowing colour (roses, moons, lotuses, auras, golden spirals), tasteful
  and symbolic. 22 to 25 are yoni symbols (orchid, vesica piscis, nested
  folds, Sri Yantra): suggestive but abstract, like O'Keeffe's flowers. Gentler on the beat than the show patterns, but still
  beat-reactive, and alive in quiet music. `src/patterns/shapes.h` has
  petal, lotus and almond (vesica) helpers. Avoid dim yellows and greens: they go muddy.
- Patterns 26 to 30 are just for fun: The Burn, Banana, Hot Dog, Gate B14 and Eye
  (an inside joke about partying at gate B14 in Boise airport; it plays a
  plane-landing intro each time it is chosen, timed from `begin()`).
- `previews/` holds a GIF of every pattern: `justin-original/` (0 to 8),
  `beat-reactive/` (9 to 15), `for-molly/` (16 to 25) and `just-for-fun/` (26 on). Add a GIF there for each new pattern and a row to
  `m5-stopwatch/README.md`.
- The owner's computer is a Windows 10 PC. They run the simulator from
  `windows-simulator/Stopwatch-Simulator-Windows.zip`, a ready-made program
  (unzip, then double-click "Start with drum loop"). After adding or changing
  a pattern, run `tools/build-windows-sim.sh` from `m5-stopwatch/` and commit
  the new zip, or they won't see it. Justin's sim build uses `sdl2-config`,
  which Windows can't run, so the script cross-compiles with MinGW-w64
  instead. Flashing from Windows would go through VS Code's PlatformIO
  extension (untried); `flash.sh` doesn't cover Windows.
- `guides/` holds the design guides, from a study of MilkDrop, AVS, G-Force,
  the iTunes visualizer, WLED, VJ apps and 9,795 MilkDrop presets. Read its
  README checklist before designing or changing a pattern, and keep
  `guides/6-review-of-our-patterns.md` up to date when patterns change.
- `research/other-builds.md` lists other StopWatch projects. As of December
  2026 none of them is a music visualizer.
- `firmware/.github/` and `firmware/.run/` came with Justin's project. GitHub
  ignores workflows that deep, so the checks run from
  `.github/workflows/m5-stopwatch.yml` at the top of this repo instead. The
  CLion run configurations work when CLion opens the `firmware/` folder.

### Getting Justin's updates

```bash
git subtree pull --prefix=m5-stopwatch/firmware https://github.com/jkbelcher/Stopwatch.git main
```

Changes here that differ from his: the beat tracker and its test, the seven
beat patterns, Molly's patterns, `shapes.h` and `easing.h`, their registry entries,
`STOPWATCH_SHOT_COUNT` and `STOPWATCH_SHOT_EVERY` in
`src/platform/sim/sim_main.cpp`, the pattern caption there and in
`platform_sim.cpp` and `sim_caption.h` (number, name and file name for 3 s
after each switch, simulator only), a note at the top of his `README.md`, and beat notes in his `CLAUDE.md` and the
new-pattern skill. Expect conflicts only in `registry.cpp` if he adds patterns.

Justin also builds stage lighting (Chromatik / LX Studio, Pixelblaze, Pangolin
Beyond lasers) and keeps a fork of beat-link, which reads the beat from
Pioneer DJ gear over the network. Worth asking him about if the watch ever
needs to sync to a DJ instead of listening.

### Things learned the hard way

- Beat detection was tuned on the simulator's drum loop: 40 to 90 Hz catches
  every kick and skips the bass line (120 Hz let a bass note through). It has
  not yet been tried in a real club. If it misses or doubles beats there,
  tune `BeatConfig` in `beat.h`.
- Spin speed must not follow the beat or the volume: the owner found sudden
  spin surges jarring (December 2026). Rotation is steady; the beat drives
  colour, size, brightness and flashes. Patterns 9 to 25 were changed to
  match, then brought in line with all of `guides/` (flows lift at most
  1.5 to 2 times, small colour nudges, phrase changes eased with
  `src/patterns/easing.h`).
- On the watch, the microphone takes about a second to settle after a sound
  pattern is first selected. Switching between sound patterns keeps it on.
- The app caps frames at about 60 a second. The watch is far slower than the
  computer; Acid Rings (a full-screen grid) is the heaviest pattern and the
  first to check for stutter on the real watch.
- `./flash.sh` is for flashing from the owner's own computer. A cloud
  session can't reach a watch on USB.

### Cloud sessions

- PlatformIO needs `api.registry.platformio.org` and
  `dl.registry.platformio.org` allowed. They are on the owner's Default cloud
  environment.
- The ESP32 build makes its own Python in `~/.platformio/penv` that ignores the
  container proxy's certificate. If `pio run -e stopwatch` fails with
  CERTIFICATE_VERIFY_FAILED, append `/root/.ccr/ca-bundle.crt` to
  `~/.platformio/penv/lib/python3.*/site-packages/certifi/cacert.pem`.
- Wine crashes in the cloud container, so the Windows simulator can't be
  run here. It was confirmed working on the owner's PC in December 2026.
- The simulator runs headless with `SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy`.
- Pushing needs the Claude GitHub App installed on this repo.
