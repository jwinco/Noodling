# Artwork

Every version of the artwork is kept here, so we can look back and pick
what to use. Nothing here is deleted when a newer version arrives.

- `originals/` holds artwork exactly as it was received, one folder per
  delivery, named by who made it and the date.
  - `chatgpt-portfolio-2026-12-08/`: ChatGPT's nine paintings, the sheet
    they came from and its portfolio PDF.
  - `chatgpt-bardo-reimagined-2026-12-08/`: ChatGPT's own Bardo code and
    the previews it rendered.
- `updated/` holds the versions actually used on the watch, one folder per
  set.
  - `living-art/`: the nine paintings as the watch stores them (466 x 466,
    near-black made pure black, JPEG), named by show number. The firmware's
    copies are made from the originals by `firmware/tools/art_to_header.py`.

The moving versions are in `../previews/` (`living-art/`, `chatgpt/` and
`comparisons/`).
