#!/usr/bin/env python3
"""Makes web/phone/dj-shows.jpg: one small round picture per show on the
phone page's DJ Booth card, side by side in one strip (update 57).
Each comes from the show's preview GIF: of the frames 30% to 70% of the
way in, the one with the most lit pixels that isn't a full-screen flash.
Run from m5-stopwatch/:  python3 tools/make-dj-thumbs.py
The order here must match the data-thumb numbers in web/phone/index.html."""
from PIL import Image, ImageDraw, ImageSequence

SIZE = 96
SHOWS = [
    (126, 'dj-booth/126-n2n.gif'), (133, 'dj-booth/133-turntable.gif'),
    (127, 'dj-booth/127-rampage-dj.gif'), (128, 'dj-booth/128-santa-strip.gif'),
    (115, 'celeste/115-dragon-piggy.gif'), (116, 'celeste/116-piggy-badge.gif'),
    (114, 'celeste/114-team-celeste.gif'), (117, 'celeste/117-laser-piggy.gif'),
    (118, 'celeste/118-fight-for-love.gif'), (119, 'celeste/119-laser-halo.gif'),
    (120, 'celeste/120-shades-duo.gif'), (121, 'celeste/121-celeste-letters.gif'),
    (122, 'celeste/122-piggy-letters.gif'),
    (61, 'santa-rampage/snow-globe-rave.gif'), (76, 'santa-rampage/ho-ho-hos.gif'),
    (59, 'santa-rampage/disco-ornament.gif'), (62, 'santa-rampage/light-strand.gif'),
    (77, 'santa-rampage/leg-lamp.gif'), (58, 'santa-rampage/dick-in-a-box.gif'),
    (29, 'just-for-fun/29-gate-b14.gif'), (106, 'gallery/106-mirror-ball.gif'),
    (9, 'beat-reactive/9-warp-tunnel.gif'), (12, 'beat-reactive/12-fireworks.gif'),
    (14, 'beat-reactive/14-laser-fan.gif'), (123, 'beat-reactive/123-liquid-light.gif'),
    (129, 'just-for-fun/129-hello-my-name-is.gif'),
    (131, 'party-tools/131-devins-fun-meter.gif'),
]

def thumb(path):
    frames = [f.convert('RGB') for f in ImageSequence.Iterator(Image.open(path))]
    pick = frames[int(len(frames) * 0.3):int(len(frames) * 0.7) + 1] or frames
    def lit(fr):
        g = fr.convert('L').resize((64, 64))
        px = list(g.getdata())
        if sum(px) / len(px) > 110: return -1  # a flash
        return sum(1 for v in px if v > 40)
    f = max(pick, key=lit)
    w, h = f.size
    s = min(w, h)
    f = f.crop(((w - s) // 2, (h - s) // 2, (w + s) // 2, (h + s) // 2))
    f = f.resize((SIZE * 4, SIZE * 4), Image.LANCZOS)
    mask = Image.new('L', f.size, 0)
    ImageDraw.Draw(mask).ellipse((0, 0, f.size[0] - 1, f.size[1] - 1), fill=255)
    out = Image.new('RGB', f.size, (0, 0, 0))
    out.paste(f, mask=mask)
    return out.resize((SIZE, SIZE), Image.LANCZOS)

strip = Image.new('RGB', (SIZE * len(SHOWS), SIZE), (0, 0, 0))
for i, (_, p) in enumerate(SHOWS):
    strip.paste(thumb('previews/' + p), (i * SIZE, 0))
strip.save('web/phone/dj-shows.jpg', quality=82, optimize=True)
print('order:', ' '.join(str(n) for n, _ in SHOWS))
