#!/usr/bin/env bash
# Records a pattern from the Kids Puck simulator with its sound: an MP4
# video (picture and sound) and a silent animated GIF of the same frames.
#
#   tools/record-video.sh <pattern-number> [seconds] [out-name]
#
# Run from the kids-puck folder. Writes <out-name>.mp4 and <out-name>.gif
# (default previews/pattern-<n>). Needs PlatformIO, SDL2, ffmpeg and Python's
# Pillow. Extra settings pass straight through, as with record-gif.sh, for
# example STOPWATCH_PRESS to script taps and strokes.
set -euo pipefail
cd "$(dirname "$0")/.."

pattern="${1:?usage: tools/record-video.sh <pattern-number> [seconds] [out-name]}"
seconds="${2:-10}"
out="${3:-previews/pattern-${pattern}}"
every="${STOPWATCH_SHOT_EVERY:-2}"
frames=$(( seconds * 48 / every ))

work="$(mktemp -d)"
trap 'rm -rf "$work"' EXIT

(cd firmware && pio run -e sim --silent)
SDL_VIDEODRIVER="${SDL_VIDEODRIVER:-dummy}" SDL_AUDIODRIVER="${SDL_AUDIODRIVER:-dummy}" \
STOPWATCH_PATTERN="$pattern" STOPWATCH_SHOT="$work/f%04d.bmp" STOPWATCH_SHOT_EVERY="$every" \
STOPWATCH_SHOT_FRAME="${STOPWATCH_SHOT_FRAME:-2}" STOPWATCH_SHOT_COUNT="$frames" \
STOPWATCH_SHOT_TIMES="$work/times.txt" STOPWATCH_SOUND_OUT="$work/sound.wav" \
  firmware/.pio/build/sim/program >/dev/null || true  # it may turn itself off (exits) before the last frame

mkdir -p "$(dirname "$out")"
python3 - "$work" "$out" <<'PY'
import glob, os, sys
from PIL import Image
work, out = sys.argv[1], sys.argv[2]
files = sorted(glob.glob(work + "/f*.bmp"))
times = [int(t) for t in open(work + "/times.txt").read().split()]
n = min(len(files), len(times))
# The video: each frame shown until the next one, at full size.
with open(work + "/list.txt", "w") as f:
    for i in range(n):
        png = files[i][:-4] + ".png"
        Image.open(files[i]).convert("RGB").save(png)
        dur = (times[i + 1] - times[i]) / 1000.0 if i + 1 < n else 0.05
        f.write(f"file '{png}'\nduration {dur:.3f}\n")
    f.write(f"file '{files[n-1][:-4]}.png'\n")
open(work + "/start.txt", "w").write(f"{times[0] / 1000.0:.3f}")
# The GIF: smaller, at its frames' own timing.
frames = [Image.open(p).convert("RGB").resize((240, 240), Image.LANCZOS)
          .quantize(colors=64, method=Image.Quantize.FASTOCTREE, dither=Image.Dither.NONE) for p in files[:n]]
durs = [max(20, times[i + 1] - times[i]) if i + 1 < n else 50 for i in range(n)]
frames[0].save(out + ".gif", save_all=True, append_images=frames[1:], duration=durs, loop=0, optimize=True)
print("wrote", out + ".gif")
PY
start="$(cat "$work/start.txt")"
if [ -f "$work/sound.wav" ]; then
  ffmpeg -loglevel error -y -f concat -safe 0 -i "$work/list.txt" -ss "$start" -i "$work/sound.wav" \
    -map 0:v -map 1:a -c:v libx264 -pix_fmt yuv420p -vf "fps=30" -af "apad,volume=6dB" -c:a aac -b:a 96k -shortest "$out.mp4"
else
  ffmpeg -loglevel error -y -f concat -safe 0 -i "$work/list.txt" -c:v libx264 -pix_fmt yuv420p -vf "fps=30" "$out.mp4"
fi
echo "wrote $out.mp4"
