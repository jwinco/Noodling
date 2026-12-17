# The guide's source

`guide.html` is the friends' guide; `topdf.js` turns it into the PDF with
Playwright. Since update 54 GitHub does this on every push (the
"downloads" job in `.github/workflows/m5-stopwatch.yml`) and posts both
guides on the Releases page; the PDFs are not committed. To make them
locally (git ignores them):

```bash
node topdf.js "$PWD/guide.html" "$PWD/../Party-Puck-Guide.pdf" /tmp/full.png
```

`img/` holds the watch pictures (from the simulator) and `phone/` the
phone page pictures (`node phone.js "$PWD/phone"` retakes them all; the
card numbers follow the page's sections, so check the guide still points
at the right ones). Page numbers in the footers are written by hand: renumber
them after adding or removing a page.

## The TAP guide (update 49)

`tap-guide.js` makes `../TAP-Guide.pdf` from `guide.html`: it opens the
page, swaps in TAP's words and pictures (`img/tap/`, `phone-tap/`), takes
out the Boise, B14, Rampage and Celeste parts, renumbers the pages and
prints. It stops if something it changes isn't found, and lists any
leftover word TAP shouldn't have. Run it after `topdf.js`:

```bash
node tap-guide.js "$PWD/guide.html" "$PWD/../TAP-Guide.pdf"
```

`node phone.js "$PWD/phone-tap" tap` retakes the TAP remote's pictures.
Pictures can still carry B14 where a text check can't see it: look at the
pages after changing the guide.
