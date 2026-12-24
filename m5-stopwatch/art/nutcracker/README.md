# Nutcracker Badge (update 66)

The owner asked for "a nutcracker badge but make sure it's well rendered and
life like" (23 December 2026). This is Claude's own work, drawn from nothing:
no photos or other people's art.

- `nutcracker.frag`: the nutcracker as a 3D model made of distance-field
  shapes (shako, star plate, cords, plume, painted face, fur beard,
  moustache and brows, coat, frogging, epaulettes, the gold badge), and the
  lighting: a warm key light with soft shadows, a cool fill, two rim
  lights, ambient occlusion, and two soft boxes and a ceiling strip
  reflected in the lacquer and the gold.
- `render.js`: draws it in headless Chromium (Playwright's, with its
  software WebGL), at 932 x 932. `node render.js out.png <jaw 0..1> <eye -1..1>`.
- `make-art.py`: renders the whole badge, the jaw at three openings and the
  eyes at four glances, keeps them in `renders/` (the `-932` files are full
  size), and writes `firmware/src/patterns/holiday/NutcrackerArt.h` (JPEGs:
  the badge, then only the patches that change). `python3 make-art.py`
  reuses existing renders; `--again` renders afresh.

Change the model, run `python3 make-art.py --again`, then build. Keep the
old `renders/` in a version folder first if a new look replaces them.
