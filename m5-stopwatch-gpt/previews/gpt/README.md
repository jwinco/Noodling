# GPT simulator previews

The captured firmware is `1ee617b`. GIFs use the 124 BPM demo drums and retain the watch's true-black background. The Gallery contact sheet uses 466×466 simulator frames scaled for easy comparison.

| Bardo | Pelagic | Puckling |
|---|---|---|
| ![Bardo skulls orbit a textured iris](bardo.gif) | ![Pelagic swims with trailing tentacles](pelagic.gif) | ![Puckling's egg hatches after touch](puckling.gif) |

[Gallery contact sheet](gallery.png) · [Full resolution frames and simulator builds](https://github.com/jwinco/Noodling/actions/runs/48203970388)

Use `STOPWATCH_SHOT_CLOCK=1 STOPWATCH_DEMO_BPM=124 tools/record-gif.sh 82` to repeat a capture after installing the project dependencies. Set `STOPWATCH_MIC=quiet` for silence or `STOPWATCH_ART=original` to compare a baseline light show at the same capture time. The frame and audio clock advance in 16 ms steps. GIF palette and size are limited, so inspect the full-resolution stills for texture and exact RGB565 black.
