#!/usr/bin/env bash
# Records a pattern from the desktop simulator as an MP4 video with its
# sounds (Gizmoth's chirps), for listening without the watch.
#
#   tools/record-video.sh <pattern-number> [seconds] [out.mp4]
#
# Run from the m5-stopwatch folder. Needs PlatformIO, SDL2 and ffmpeg. Works
# like record-gif.sh, and the same STOPWATCH_* settings pass through. The
# sound is what the watch's speaker would play, over the drum loop the sound
# patterns hear (since update 36). Each frame gets the part of the loop it
# heard, so beats line up with the picture; the loop may play a little fast
# or slow, depending on how fast the simulator drew.
set -euo pipefail
cd "$(dirname "$0")/.."

pattern="${1:?usage: tools/record-video.sh <pattern-number> [seconds] [out.mp4]}"
seconds="${2:-8}"
out="${3:-previews/pattern-${pattern}.mp4}"
frames=$(( seconds * 48 ))  # the simulator records about 48 frames a second

work="$(mktemp -d)"
trap 'rm -rf "$work"' EXIT

simEnv="${STOPWATCH_SIM_ENV:-sim}"
(cd firmware && pio run -e "$simEnv" --silent)
SDL_VIDEODRIVER="${SDL_VIDEODRIVER:-dummy}" SDL_AUDIODRIVER="${SDL_AUDIODRIVER:-dummy}" \
STOPWATCH_PATTERN="$pattern" STOPWATCH_SHOT="$work/f%05d.bmp" STOPWATCH_SHOT_EVERY=1 \
STOPWATCH_SHOT_FRAME="${STOPWATCH_SHOT_FRAME:-30}" STOPWATCH_SHOT_COUNT="$frames" \
STOPWATCH_SOUND_OUT="$work/sound.wav" \
  "firmware/.pio/build/$simEnv/program" >/dev/null

# A silent track if nothing played, so ffmpeg always has one.
[ -s "$work/sound.wav" ] || ffmpeg -loglevel error -f lavfi -i anullsrc=r=16000:cl=mono -t 1 "$work/sound.wav"
first=$(ls "$work" | grep -m1 '^f' | sed 's/^f0*\([0-9]*\)\.bmp$/\1/')
mkdir -p "$(dirname "$out")"
ffmpeg -y -loglevel error -framerate 48 -start_number "${first:-0}" -i "$work/f%05d.bmp" -i "$work/sound.wav" \
  -vf "scale=480:480:flags=lanczos,format=yuv420p" -c:v libx264 -crf 22 -preset veryfast \
  -af "apad" -c:a aac -b:a 96k -shortest -movflags +faststart "$out"
echo "wrote $out"
