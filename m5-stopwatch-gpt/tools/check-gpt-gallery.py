#!/usr/bin/env python3
"""Render named Gallery entries and verify local/crew IDs and black pixels."""
import argparse
import os
from pathlib import Path
import struct
import subprocess

GALLERY = {
    82: ("Bardo GPT", 79),
    83: ("Pelagic", 19),
    84: ("Puckling", 19),
    85: ("Rose Bloom GPT", 16),
    86: ("Faultline GPT", 80),
    87: ("Living Faultline GPT", 81),
    88: ("Kundalini GPT", 18),
    89: ("The Burn GPT", 26),
    90: ("Lighter GPT", 49),
    91: ("Bees GPT", 50),
    92: ("Fireflies GPT", 53),
    93: ("Disco Ball GPT", 2),
    94: ("Mycelium", 19),
    95: ("Entanglement", 19),
    96: ("Ember", 49),
}


def read_frame(path):
    data = path.read_bytes()
    assert data[:2] == b"BM", f"{path} is not a BMP"
    offset = struct.unpack_from("<I", data, 10)[0]
    width, height = struct.unpack_from("<ii", data, 18)
    bits = struct.unpack_from("<H", data, 28)[0]
    assert (width, height, bits) == (466, 466, 24), f"Unexpected display format in {path}"
    stride = (width * 3 + 3) & ~3
    pixels = memoryview(data)[offset:]
    rows = [pixels[y * stride:y * stride + width * 3] for y in range(height)]
    return rows


def verify_frame(path, strict_rim):
    rows = read_frame(path)
    black = lit_rim = visible = 0
    for y, row in enumerate(rows):
        for x in range(466):
            radius_sq = (x - 232.5) ** 2 + (y - 232.5) ** 2
            lit = any(row[3 * x:3 * x + 3])
            if radius_sq < 231 ** 2:
                visible += 1
                black += not lit
                lit_rim += lit and radius_sq >= 214 ** 2
    assert black / visible > .55, f"{path} has only {black / visible:.1%} black pixels"
    assert black / visible < .998, f"{path} rendered almost entirely black"
    if strict_rim:
        assert lit_rim <= 12, f"{path} has {lit_rim} lit outer-annulus pixels"
    return black / visible


def capture(program, destination, number, mic, bpm, variant):
    title, peer_id = variant
    base = destination / f"{number}-{mic}"
    env = {
        **os.environ,
        "SDL_VIDEODRIVER": "dummy",
        "SDL_AUDIODRIVER": "dummy",
        "STOPWATCH_CREW": "off",
        "STOPWATCH_TRACE_CREW": "1",
        "STOPWATCH_PHONE": "status",
        "STOPWATCH_PATTERN": str(number),
        "STOPWATCH_MIC": mic,
        "STOPWATCH_DEMO_BPM": str(bpm),
        "STOPWATCH_SHOT": str(base) + "-%d.bmp",
        "STOPWATCH_SHOT_COUNT": "2",
        "STOPWATCH_SHOT_FRAME": "120",
        "STOPWATCH_SHOT_EVERY": "25",
        "STOPWATCH_SHOT_CLOCK": "1",
    }
    result = subprocess.run([program], env=env, text=True, stdout=subprocess.PIPE,
                            stderr=subprocess.STDOUT, check=True, timeout=30)
    base.with_suffix(".log").write_text(result.stdout, encoding="utf-8")
    assert f"pattern {number}: {title}" in result.stdout, result.stdout
    assert f"|pattern={number}|" in result.stdout, result.stdout
    assert f"crew beacon pattern {peer_id}\n" in result.stdout, result.stdout

    start = Path(f"{base}-0.bmp")
    end = Path(f"{base}-1.bmp")
    black = verify_frame(start, number in (82, 83, 84, 85, 86, 87, 88))
    verify_frame(end, number in (82, 83, 84, 85, 86, 87, 88))
    if number != 86:
        assert start.read_bytes() != end.read_bytes(), f"{base} produced identical frames"
    print(f"{number:2} {title:20} {mic:5} {bpm:3} BPM   {black:6.1%} black   crew ID {peer_id}")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("program", type=Path)
    parser.add_argument("destination", type=Path)
    parser.add_argument("--bpm", type=int, default=124)
    parser.add_argument("--patterns", nargs="+", type=int, choices=GALLERY, default=list(GALLERY))
    parser.add_argument("--mic", nargs="+", choices=["demo", "quiet"], default=["demo", "quiet"])
    args = parser.parse_args()
    args.destination.mkdir(parents=True, exist_ok=True)
    for number in args.patterns:
        for mic in args.mic:
            capture(args.program.resolve(), args.destination.resolve(), number, mic, args.bpm, GALLERY[number])


if __name__ == "__main__":
    main()
