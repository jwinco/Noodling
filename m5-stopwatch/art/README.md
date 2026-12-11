# Artwork

Every version of the artwork is kept here, so we can look back and pick
what to use. Nothing here is deleted when a newer version arrives.

- `originals/` holds artwork exactly as it was received, one folder per
  delivery, named by who made it and the date.
  - `chatgpt-portfolio-2026-12-08/`: ChatGPT's nine paintings, the sheet
    they came from and its portfolio PDF.
  - `chatgpt-bardo-reimagined-2026-12-08/`: ChatGPT's own Bardo code and
    the previews it rendered.
  - `chatgpt-artwork-atlases-2026-12-09/`: ChatGPT's five artwork sheets
    from its branch (commit 629f184), and its README for them.
  - `celeste/`: the owner's pictures for Celeste's Dragon Piggy group
    (update 45), as received.
  - `holiday/`: where the owner puts ChatGPT's holiday paintings (its
    README holds the prompt).
- `updated/` holds the versions actually used on the watch, one folder per
  set.
  - `living-art/`: the nine paintings as the watch stores them (466 x 466,
    near-black made pure black, JPEG), named by show number. The firmware's
    copies are made from the originals by `firmware/tools/art_to_header.py`.
  - `gallery/`: update 43's pieces cut from the atlases and set on black
    (466 x 466), named by show number. The ornament got a drawn brass cap
    and thread.
  - `celeste/`: Celeste's pieces as used, named by show number (since
    update 47 ChatGPT's 466 x 466 versions); update 45's own squares and
    `make_squares.py` are in `update-45-claude-crops/`.

The moving versions are in `../previews/` (`living-art/`, `chatgpt/` and
`comparisons/`). Older versions of the animations are kept beside the
newest, never overwritten:

- `previews/living-art/` is the newest (update 26: the shapes move).
- `previews/living-art/update-25-light-only/` is the first version (update
  25: light only, shapes still).
- `previews/comparisons/bardo-three-ways.gif` is the newest comparison,
  `bardo-three-ways-update-25.gif` the first.

The rule from here on: the originals are never edited, and a new style or
version of a painting or animation goes in a new folder (or a new file name)
next to the old one, never over it.
