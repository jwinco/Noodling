# The guide's source

`guide.html` is the friends' guide; `topdf.js` turns it into the PDF with
the simulator machine's Playwright:

```bash
node topdf.js "$PWD/guide.html" "$PWD/../Party-Puck-Guide.pdf" /tmp/full.png
```

`img/` holds the watch pictures (from the simulator) and `phone/` the
phone page pictures (`node phone.js "$PWD/phone"` retakes them all; the
card numbers follow the page's sections, so check the guide still points
at the right ones). Page numbers in the footers are written by hand: renumber
them after adding or removing a page.
