#!/usr/bin/env bash
# Builds the Kids Puck simulator as a Windows program and zips it up, ready
# to unzip and double-click on a Windows PC with nothing installed.
#
#   tools/build-windows-sim.sh
#
# Run from the kids-puck folder, on Linux. Writes one zip to
# windows-simulator/:
#   Kids-Puck-Simulator-Windows.zip    the clock, menus, Dusty, games, shows
# Needs the MinGW-w64 compiler (apt-get install g++-mingw-w64-x86-64-posix)
# and PlatformIO; downloads SDL2 for Windows the first time.
#
# The simulator is Justin Belcher's (github.com/jkbelcher/Stopwatch). His
# build settings find SDL with sdl2-config, which Windows can't run, so this
# compiles the same sources directly with the cross-compiler instead.
set -euo pipefail
cd "$(dirname "$0")/.."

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

root="$(mktemp -d)"
trap 'rm -rf "$root"' EXIT

# The simulator's sources, Justin's fx_core library, and M5GFX without the
# parts for other boards.
sources=()
while IFS= read -r f; do sources+=("$f"); done < <(
  find firmware/src -name '*.cpp' -not -path 'firmware/src/platform/device/*'
  find firmware/lib/fx_core/src -name '*.cpp'
  find "$gfx" \( -name '*.cpp' -o -name '*.c' \) |
    grep -v -E 'platforms/(esp|arduino|framework|rp2040|samd|spresense|stm|chibi|opencv)'
)

# build <out.zip> <folder name> <read-me text> [extra compiler flags...]
build() {
  local out="$1" name="$2" readme="$3"
  shift 3
  local work="$root/$name"
  mkdir -p "$work"
  local flags=(-std=c++17 -O2 -w "-I$sdl/include/SDL2" -Dmain=SDL_main
         -Ifirmware/src -Ifirmware/lib/fx_core/src "-I$gfx" "$@")
  local objects=()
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
  local pkg="$work/$name"
  mkdir -p "$pkg/.pio"
  "$cxx" "${objects[@]}" -o "$work/sim.exe" "-L$sdl/lib" -lmingw32 -mwindows -lSDL2main -lSDL2 \
    -static-libgcc -static-libstdc++ -Wl,-Bstatic -lwinpthread -Wl,-Bdynamic
  x86_64-w64-mingw32-strip "$work/sim.exe" -o "$pkg/Kids Puck Simulator.exe"
  cp "$sdl/bin/SDL2.dll" "$pkg/"
  touch "$pkg/.pio/keep.txt"  # where it saves brightness and name

  printf '@echo off\r\ncd /d "%%~dp0"\r\nset STOPWATCH_MIC=demo\r\nstart "" "Kids Puck Simulator.exe"\r\n' \
    > "$pkg/Start with drum loop.bat"
  printf '%s\n' "$readme" | sed 's/$/\r/' > "$pkg/Read me.txt"

  mkdir -p "$(dirname "$out")"
  rm -f "$out"
  local zipPath
  zipPath="$(cd "$(dirname "$out")" && pwd)/$(basename "$out")"
  (cd "$work" && zip -qr -9 "$zipPath" "$name")
  echo "Wrote $out"
}

credit="The Kids Puck, made for Bjorn and Artemis from the Boise B14 Party
Puck, on Justin Belcher's Stopwatch firmware (github.com/jkbelcher/Stopwatch,
MIT). github.com/jwinco/Noodling, folder kids-puck.

Unzip this whole folder first (right-click the zip, Extract All). It will
not run from inside the zip.

Double-click \"Start with drum loop\" to have it play its own drum beat.
Double-click \"Kids Puck Simulator\" to have it listen to your microphone.
Close the window to quit. Turn your computer's sound up: the pet talks,
purrs, giggles and sings."

build windows-simulator/Kids-Puck-Simulator-Windows.zip "Kids Puck Simulator" "Kids Puck Simulator for Windows

The Kids Puck running on your PC: the clock, the menus, Dusty the pet moth,
the games and the light shows. $credit

The arrow keys are the watch's two buttons (Right is B, Left is A).
- On the clock: click it, or press an arrow, for the menu.
- In a menu: Right and Left move, hold Right (or click a row) to open,
  hold Left to go back.
- In an app or light show: Right and Left step through its group,
  hold Left to go back to the menu, hold Right for brightness.
Click or drag on the watch face: touch. Dusty starts as an egg: click it
five times. Drag back and forth over it to stroke it, click it to pet it,
and click the pictures under it to feed it, give it water, play (it sings)
or put it to bed. Press S to shake it."
