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
# The welcome as the watch starts: STOPWATCH_WELCOME=1 STOPWATCH_SHOT_FRAME=1
# (and STOPWATCH_SIM_ENV=sim-visualizers for the light-shows build).
# For a long, slow pattern, keep fewer frames: STOPWATCH_SHOT_EVERY=6
# tools/record-gif.sh 16 32 records 32 seconds at 8 frames a second.
# Photos and living art look grainy at the usual 240 pixels and 48 colours:
# STOPWATCH_GIF_PHOTO=1 records 360 pixels and 256 colours. Those files are
# big, so record them with STOPWATCH_SHOT_EVERY=4 (12 frames a second).
set -euo pipefail
cd "$(dirname "$0")/.."

pattern="${1:?usage: tools/record-gif.sh <pattern-number> [seconds] [out.gif]}"
seconds="${2:-8}"
out="${3:-previews/pattern-${pattern}.gif}"
every="${STOPWATCH_SHOT_EVERY:-1}"
frames=$(( seconds * 48 / every ))  # the simulator records about 48 frames a second

work="$(mktemp -d)"
trap 'rm -rf "$work"' EXIT

simEnv="${STOPWATCH_SIM_ENV:-sim}"  # sim-visualizers for the light-shows build
(cd firmware && pio run -e "$simEnv" --silent)
SDL_VIDEODRIVER="${SDL_VIDEODRIVER:-dummy}" SDL_AUDIODRIVER="${SDL_AUDIODRIVER:-dummy}" \
STOPWATCH_PATTERN="$pattern" STOPWATCH_SHOT="$work/f%04d.bmp" \
STOPWATCH_SHOT_FRAME="${STOPWATCH_SHOT_FRAME:-30}" STOPWATCH_SHOT_COUNT="$frames" \
  "firmware/.pio/build/$simEnv/program" >/dev/null

mkdir -p "$(dirname "$out")"
python3 - "$work" "$out" "$every" "${STOPWATCH_GIF_PHOTO:-0}" <<'PY'
import glob, sys
from PIL import Image
src, out, every, photo = sys.argv[1], sys.argv[2], int(sys.argv[3]), sys.argv[4] == "1"
size, colours = (360, 256) if photo else (240, 48)
step = 2 if every == 1 else 1  # at full speed, every other frame: about 24 a second
files = sorted(glob.glob(src + "/f*.bmp"))[::step]
frames = [Image.open(f).convert("RGB").resize((size, size), Image.LANCZOS)
          .quantize(colors=colours, method=Image.Quantize.FASTOCTREE, dither=Image.Dither.NONE) for f in files]
frames[0].save(out, save_all=True, append_images=frames[1:], duration=round(1000 / 48 * every * step), loop=0, optimize=True)
print("wrote", out)
PY
