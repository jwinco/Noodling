#!/usr/bin/env python3
"""Saves one simulator frame, as a round PNG, at a given moment.

    python3 shoot.py <out.png> <seconds> KEY=VALUE ...

KEY=VALUE are STOPWATCH_* settings without the prefix, for example
PATTERN=92 PHONE="parent 1 dusty age 9" PRESS="2:T373/105". Run from
kids-puck/guide-source after building the simulator (pio run -e sim).
"""
import os, subprocess, sys, tempfile
from PIL import Image, ImageDraw

out, at = sys.argv[1], float(sys.argv[2])
here = os.path.dirname(os.path.abspath(__file__))
program = os.path.join(here, '..', 'firmware', '.pio', 'build', 'sim', 'program')
with tempfile.TemporaryDirectory() as work:
    env = dict(os.environ, SDL_VIDEODRIVER='dummy', SDL_AUDIODRIVER='dummy', STOPWATCH_CREW='off',
               STOPWATCH_SHOT=os.path.join(work, 'f%04d.bmp'), STOPWATCH_SHOT_EVERY='2',
               STOPWATCH_SHOT_COUNT=str(int(at * 30) + 20), STOPWATCH_SHOT_TIMES=os.path.join(work, 't.txt'))
    for kv in sys.argv[3:]:
        k, v = kv.split('=', 1)
        env['STOPWATCH_' + k] = v
    subprocess.run([program], env=env, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, timeout=600)
    times = [int(x) / 1000 for x in open(os.path.join(work, 't.txt'))]
    i = min(range(len(times)), key=lambda j: abs(times[j] - at))
    im = Image.open(os.path.join(work, 'f%04d.bmp' % i)).convert('RGB')
mask = Image.new('L', im.size, 0)
ImageDraw.Draw(mask).ellipse((0, 0, im.size[0] - 1, im.size[1] - 1), fill=255)
round_ = Image.new('RGBA', im.size)
round_.paste(im, mask=mask)
round_.resize((360, 360), Image.LANCZOS).save(out)
print(out, 'at', round(times[i], 2))
