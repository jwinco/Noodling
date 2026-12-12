# The Kids Puck guide

`guide.html` is the guide; `../Kids-Puck-Guide.pdf` is made from it. The
website copies the PDF to `kids/Kids-Puck-Guide.pdf`, linked from the
loading page and the grown-ups' phone page.

To remake it, from this folder, after building the simulator
(`pio run -e sim` in `../firmware`):

```bash
python3 shoot.py img/moth.png 3 PATTERN=92 PHONE="parent 1 dusty age 4;parent 1 dusty fill"   # one watch picture
node phone.js                                                     # the phone page pictures
node topdf.js "$PWD/guide.html" "$PWD/../Kids-Puck-Guide.pdf" /tmp/guide.png
```

`shoot.py` takes the file, the moment in seconds, and any `STOPWATCH_*`
settings without the prefix; `./shoot-all.sh` takes every picture in the
guide. Save a copy of each update's PDF in
`../guide-history/` as `Kids-Puck-Guide-update-N.pdf`. Update the "What's
new" page and the update number on the cover each time.
