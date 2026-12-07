#!/usr/bin/env bash
# Builds the desktop simulator as a Windows program and zips it up, ready to
# unzip and double-click on a Windows PC with nothing installed.
#
#   tools/build-windows-sim.sh [out.zip]
#
# Run from the m5-stopwatch folder, on Linux. Writes
# windows-simulator/Stopwatch-Simulator-Windows.zip unless told otherwise.
# Needs the MinGW-w64 compiler (apt-get install g++-mingw-w64-x86-64-posix)
# and PlatformIO; downloads SDL2 for Windows the first time.
#
# The simulator is Justin Belcher's (github.com/jkbelcher/Stopwatch). His
# build settings find SDL with sdl2-config, which Windows can't run, so this
# compiles the same sources directly with the cross-compiler instead.
set -euo pipefail
cd "$(dirname "$0")/.."

out="${1:-windows-simulator/Stopwatch-Simulator-Windows.zip}"
sdlVersion=2.30.9
cache="${XDG_CACHE_HOME:-$HOME/.cache}/stopwatch-windows"
sdl="$cache/SDL2-$sdlVersion/x86_64-w64-mingw32"
cxx=x86_64-w64-mingw32-g++

command -v "$cxx" >/dev/null || { echo "Needs $cxx: apt-get install g++-mingw-w64-x86-64-posix" >&2; exit 1; }

if [ ! -d "$sdl" ]; then
  mkdir -p "$cache"
  curl -sSL -o "$cache/sdl.tgz" \
    "https://github.com/libsdl-org/SDL/releases/download/release-$sdlVersion/SDL2-devel-$sdlVersion-mingw.tar.gz"
  tar -xzf "$cache/sdl.tgz" -C "$cache"
fi

# Have PlatformIO fetch M5GFX, the one library the simulator uses.
(cd firmware && pio pkg install -e sim --silent)
gfx=firmware/.pio/libdeps/sim/M5GFX/src

work="$(mktemp -d)"
trap 'rm -rf "$work"' EXIT

# The simulator's sources, Justin's fx_core library, and M5GFX without the
# parts for other boards.
sources=()
while IFS= read -r f; do sources+=("$f"); done < <(
  find firmware/src -name '*.cpp' -not -path 'firmware/src/platform/device/*'
  find firmware/lib/fx_core/src -name '*.cpp'
  find "$gfx" \( -name '*.cpp' -o -name '*.c' \) |
    grep -v -E 'platforms/(esp|arduino|framework|rp2040|samd|spresense|stm|chibi|opencv)'
)

flags=(-std=c++17 -O2 -w "-I$sdl/include/SDL2" -Dmain=SDL_main
       -Ifirmware/src -Ifirmware/lib/fx_core/src "-I$gfx")
objects=()
for i in "${!sources[@]}"; do
  objects+=("$work/$i.o")
  "$cxx" "${flags[@]}" -x c++ -c "${sources[$i]}" -o "$work/$i.o" &
  # A few at a time.
  if (( (i + 1) % 8 == 0 )); then wait; fi
done
wait
for o in "${objects[@]}"; do [ -f "$o" ] || { echo "A source failed to compile" >&2; exit 1; }; done

# Everything but SDL itself goes inside the program, so it needs nothing
# that Windows doesn't already have.
pkg="$work/Stopwatch Simulator"
mkdir -p "$pkg/.pio"
"$cxx" "${objects[@]}" -o "$work/sim.exe" "-L$sdl/lib" -lmingw32 -mwindows -lSDL2main -lSDL2 \
  -static-libgcc -static-libstdc++ -Wl,-Bstatic -lwinpthread -Wl,-Bdynamic
x86_64-w64-mingw32-strip "$work/sim.exe" -o "$pkg/Stopwatch Simulator.exe"
cp "$sdl/bin/SDL2.dll" "$pkg/"
touch "$pkg/.pio/keep.txt"  # where it saves brightness and name

printf '@echo off\r\ncd /d "%%~dp0"\r\nset STOPWATCH_MIC=demo\r\nstart "" "Stopwatch Simulator.exe"\r\n' \
  > "$pkg/Start with drum loop.bat"
sed 's/$/\r/' > "$pkg/Read me.txt" <<'EOF'
Stopwatch Simulator for Windows

The M5Stack StopWatch patterns, running on your PC. Built on Justin
Belcher's Stopwatch firmware (github.com/jkbelcher/Stopwatch), with the beat
patterns and Molly's patterns added (github.com/jwinco/Noodling).

Unzip this whole folder first (right-click the zip, Extract All). It will
not run from inside the zip.

Double-click "Start with drum loop" to have it play its own drum beat.
Double-click "Stopwatch Simulator" to have it listen to your microphone.

Right arrow: next pattern.  Left arrow: previous pattern.
Click or drag on the watch face: touch.
After each switch, the pattern's number, name and file name show for a
few seconds. Ask Claude for changes by that name.
Close the window to quit.

The beat patterns (9 on) react to the thump of a kick drum, not to voices
or claps. To check the microphone, go to VU Meter (press Right 3 times)
and talk: its bars move with any sound.
EOF

mkdir -p "$(dirname "$out")"
rm -f "$out"
zipPath="$(cd "$(dirname "$out")" && pwd)/$(basename "$out")"
(cd "$work" && zip -qr -9 "$zipPath" "Stopwatch Simulator")
echo "Wrote $out"
