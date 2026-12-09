# Claude edition: development log

Discoveries and lessons, newest first. The full list of changes is
[CHANGELOG.md](CHANGELOG.md); memory is [CLAUDE-MEMORY.md](CLAUDE-MEMORY.md).

## 2026-12-09
- Update 29: crew pattern numbers mapped to the shared 0 to 81 (see
  CLAUDE-HANDOFF), and the visualizers-only build trimmed to its 31 shows
  (RAM 57.2% to 43.7%, flash 28.6% to 12.8%).
- Update 28: Dusty redrawn. The owner found the flat cartoon "a waste on
  these nice OLED displays" and asked for "cute but just off, more
  realistic". Painting per pixel straight into the canvas buffer (pixels are
  stored byte-swapped) gives fur, glossy eyes and glow that primitives can't.
  `fastAtan2` and byte tables keep it cheap; tables as `uint8_t` save 4.5 KB
  of internal RAM over floats. The simulator's `STOPWATCH_PRESS` gained a
  stroke (`S<x0>/<y0>/<x1>/<y1>`) to record petting.
- Update 27: first Dusty, drawn with M5GFX primitives. Rejected as too flat.
- Update 26: Living Art warps. Bending the per-pixel look-up (ripples,
  tentacle sway, slithering, flames, a rocking ring with a smoothstep twist
  zone) makes parts of a painting move. A whole-picture spin was rejected.
- Update 25: Living Art engine. JPEG decoded once into a shared PSRAM canvas;
  an 8-bit map gives each pixel a brightness class and a position along the
  painting's flow; a 256-entry light table per frame; additive sparks
  written straight into the buffer (drawing them with primitives left dark
  specks). The first build overflowed internal RAM by 2 KB; shared statics
  fixed it.

## Standing lessons
- Beat drives light, size, colour and flashes; never spin or travel speed.
- Pure black backgrounds: the OLED edge vanishes on clothing.
- Keep every version: originals in `art/originals/`, older previews in
  version folders.
- Record both builds' memory after every firmware change.
