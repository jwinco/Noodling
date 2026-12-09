#!/usr/bin/env bash
# Records a pattern from the desktop simulator as an animated GIF, so it can be
# watched without the watch or a simulator window.
#
#   tools/record-gif.sh <pattern-number> [seconds] [out.gif]
#
# Run from the GPT project folder. Needs PlatformIO, SDL2 and Python's Pillow
# (pip install pillow). Sound patterns hear the simulator's built-in drum loop.
# Extra settings pass straight through, for example
#   STOPWATCH_SHAKE=1-2 tools/record-gif.sh 7      Tumble, shaken
#   STOPWATCH_TILT=0.1,0.1 tools/record-gif.sh 8   Marble Maze, tilted
# For a long, slow pattern, keep fewer frames: STOPWATCH_SHOT_EVERY=6
# tools/record-gif.sh 16 32 records 32 seconds at 8 frames a second.
set -euo pipefail
cd "$(dirname "$0")/.."

pattern="${1:?usage: tools/record-gif.sh <pattern-number> [seconds] [out.gif]}"
seconds="${2:-8}"
out="${3:-previews/pattern-${pattern}.gif}"
every="${STOPWATCH_SHOT_EVERY:-1}"
if [[ -n "${STOPWATCH_SHOT_CLOCK:-}" ]]; then
  rate=62.5  # fixed 16 ms simulation steps
  frames=$(( seconds * 125 / (2 * every) ))
else
  rate=48  # approximate rate during live capture
  frames=$(( seconds * 48 / every ))
fi

work="$(mktemp -d)"
trap 'rm -rf "$work"' EXIT

simulator="${STOPWATCH_SIM_PROGRAM:-}"
if [[ -z "$simulator" ]]; then
  (cd firmware && pio run -e sim --silent)
  simulator=firmware/.pio/build/sim/program
fi
SDL_VIDEODRIVER="${SDL_VIDEODRIVER:-dummy}" SDL_AUDIODRIVER="${SDL_AUDIODRIVER:-dummy}" \
STOPWATCH_PATTERN="$pattern" STOPWATCH_SHOT="$work/f%04d.bmp" \
STOPWATCH_SHOT_FRAME=30 STOPWATCH_SHOT_COUNT="$frames" \
  "$simulator" >/dev/null

mkdir -p "$(dirname "$out")"
python3 - "$work" "$out" "$every" "$rate" <<'PY'
import glob, sys
from PIL import Image
src, out, every, rate = sys.argv[1], sys.argv[2], int(sys.argv[3]), float(sys.argv[4])
step = 2 if every == 1 else 1  # at full speed, every other frame: about 24 a second
files = sorted(glob.glob(src + "/f*.bmp"))[::step]
frames = [Image.open(f).convert("RGB").resize((240, 240), Image.LANCZOS)
          .quantize(colors=48, method=Image.Quantize.FASTOCTREE, dither=Image.Dither.NONE) for f in files]
frames[0].save(out, save_all=True, append_images=frames[1:], duration=round(1000 / rate * every * step), loop=0, optimize=True)
print("wrote", out)
PY
