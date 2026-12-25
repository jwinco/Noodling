#!/usr/bin/env python3
"""Pack the owner's recorded Kind Words into the firmware (Kids Puck update 34).

Usage (from kids-puck/): python3 tools/voice_to_header.py
Reads voice/kind-words/NN-*.mp3 in order (clip N is fx::kindLine(N - 1)),
makes each 16 kHz mono, cuts the low rumble a small speaker can't play,
evens the loudness, trims silence at the ends, and packs it as IMA ADPCM
(four bits a sample, the same as fx/adpcm.cpp). Writes
firmware/src/patterns/kind/KindVoice.cpp. Needs ffmpeg.
"""
import pathlib
import subprocess
import sys

import numpy as np

STEP = [7, 8, 9, 10, 11, 12, 13, 14, 16, 17, 19, 21, 23, 25, 28, 31, 34, 37, 41, 45, 50, 55, 60, 66, 73,
        80, 88, 97, 107, 118, 130, 143, 157, 173, 190, 209, 230, 253, 279, 307, 337, 371, 408, 449, 494,
        544, 598, 658, 724, 796, 876, 963, 1060, 1166, 1282, 1411, 1552, 1707, 1878, 2066, 2272, 2499,
        2749, 3024, 3327, 3660, 4026, 4428, 4871, 5358, 5894, 6484, 7132, 7845, 8630, 9493, 10442,
        11487, 12635, 13899, 15289, 16818, 18500, 20350, 22385, 24623, 27086, 29794, 32767]
INDEX = [-1, -1, -1, -1, 2, 4, 6, 8, -1, -1, -1, -1, 2, 4, 6, 8]


def encode(samples):
    pred, idx = 0, 0
    out = bytearray((len(samples) + 1) // 2)
    for i, s in enumerate(samples):
        step = STEP[idx]
        diff = int(s) - pred
        code = 0
        if diff < 0:
            code, diff = 8, -diff
        if diff >= step:
            code |= 4
            diff -= step
        if diff >= step >> 1:
            code |= 2
            diff -= step >> 1
        if diff >= step >> 2:
            code |= 1
        # the decoder's own step, so both stay in step
        d = step >> 3
        if code & 1: d += step >> 2
        if code & 2: d += step >> 1
        if code & 4: d += step
        pred = max(-32768, min(32767, pred - d if code & 8 else pred + d))
        idx = max(0, min(88, idx + INDEX[code]))
        if i & 1:
            out[i >> 1] |= code << 4
        else:
            out[i >> 1] = code
    return bytes(out)


def load(path):
    raw = subprocess.run(
        ["ffmpeg", "-nostdin", "-loglevel", "error", "-i", str(path), "-ac", "1", "-ar", "16000",
         "-af", "highpass=f=140,loudnorm=I=-15:TP=-1.5:LRA=7", "-ar", "16000", "-f", "s16le", "-"],
        capture_output=True, check=True).stdout
    x = np.frombuffer(raw, np.int16).astype(np.float32)
    # Trim quiet ends, keeping 60 ms either side, then a short fade.
    env = np.convolve(np.abs(x), np.ones(160) / 160, "same")
    loud = np.where(env > 300)[0]
    if len(loud):
        a, b = max(0, loud[0] - 960), min(len(x), loud[-1] + 960)
        x = x[a:b]
    n = min(400, len(x) // 4)
    x[:n] *= np.linspace(0, 1, n)
    x[-n:] *= np.linspace(1, 0, n)
    return np.clip(x, -32768, 32767).astype(np.int16)


def main():
    root = pathlib.Path(__file__).resolve().parent.parent
    clips = sorted((root / "voice" / "kind-words").glob("[0-9][0-9]-*.mp3"))
    if len(clips) != 73:
        sys.exit(f"expected 73 clips, found {len(clips)}")
    out = ["// Made by tools/voice_to_header.py from kids-puck/voice/kind-words/: the owner's",
           "// own voice saying each Kind Words line (update 34). Don't edit by hand.",
           '#include "patterns/kind/KindVoice.h"', "", "namespace kindvoice {", "", "namespace {", ""]
    table, total, longest = [], 0, 0
    for i, c in enumerate(clips):
        s = load(c)
        data = encode(s)
        total += len(data)
        longest = max(longest, len(s))
        out.append(f"// {c.name}")
        out.append(f"const uint8_t kClip{i}[] = {{")
        for k in range(0, len(data), 24):
            out.append("    " + ", ".join(str(b) for b in data[k:k + 24]) + ",")
        out.append("};")
        table.append(f"    {{kClip{i}, {len(s)}}},")
        print(f"{c.name}: {len(s) / 16000:.2f} s, {len(data)} bytes")
    out += ["", "}  // namespace", "", f"const Clip kClips[kClipCount] = {{"] + table + ["};", "",
            "}  // namespace kindvoice", ""]
    dest = root / "firmware" / "src" / "patterns" / "kind" / "KindVoice.cpp"
    dest.parent.mkdir(parents=True, exist_ok=True)
    dest.write_text("\n".join(out))
    print(f"{len(clips)} clips, {total / 1024:.0f} KB, longest {longest} samples")


main()
