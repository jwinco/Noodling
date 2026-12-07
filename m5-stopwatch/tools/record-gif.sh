#!/usr/bin/env bash
# Records a pattern from the desktop simulator as an animated GIF, so it can be
# watched without the watch or a simulator window.
#
#   tools/record-gif.sh <pattern-number> [seconds] [out.gif]
#
# Run from the m5-stopwatch folder. Needs PlatformIO, SDL2 and Python's Pillow
# (pip install pillow). Sound patterns hear the simulator's built-in drum loop.
# Extra settings pass straight through, for example
#   STOPWATCH_SHAKE=1-2 tools/record-gif.sh 7      Tumble, shaken
#   STOPWATCH_TILT=0.1,0.1 tools/record-gif.sh 8   Marble Maze, tilted
set -euo pipefail
cd "$(dirname "$0")/.."

pattern="${1:?usage: tools/record-gif.sh <pattern-number> [seconds] [out.gif]}"
seconds="${2:-8}"
out="${3:-previews/pattern-${pattern}.gif}"
frames=$(( seconds * 48 ))  # the simulator records about 48 frames a second

work="$(mktemp -d)"
trap 'rm -rf "$work"' EXIT

(cd firmware && pio run -e sim --silent)
SDL_VIDEODRIVER="${SDL_VIDEODRIVER:-dummy}" SDL_AUDIODRIVER="${SDL_AUDIODRIVER:-dummy}" \
STOPWATCH_PATTERN="$pattern" STOPWATCH_SHOT="$work/f%04d.bmp" \
STOPWATCH_SHOT_FRAME=30 STOPWATCH_SHOT_COUNT="$frames" \
  firmware/.pio/build/sim/program >/dev/null

mkdir -p "$(dirname "$out")"
python3 - "$work" "$out" <<'PY'
import glob, sys
from PIL import Image
src, out = sys.argv[1], sys.argv[2]
files = sorted(glob.glob(src + "/f*.bmp"))[::2]  # every other frame, about 24 a second
frames = [Image.open(f).convert("RGB").resize((240, 240), Image.LANCZOS)
          .quantize(colors=48, method=Image.Quantize.FASTOCTREE, dither=Image.Dither.NONE) for f in files]
frames[0].save(out, save_all=True, append_images=frames[1:], duration=42, loop=0, optimize=True)
print("wrote", out)
PY
