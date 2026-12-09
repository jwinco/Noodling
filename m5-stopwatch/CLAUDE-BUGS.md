# Claude edition: bugs, risks and open checks

Status: open, watching, or fixed (kept with how it was fixed).

| ID | Status | What | What would settle it |
|---|---|---|---|
| C-001 | Open | Nothing has run on a real watch: frame rate, PSRAM use, battery and the microphone in a club are all unmeasured. | The owner's first watch; time frames on Dusty, Living Faultline, Bardo Reimagined and Acid Rings first. |
| C-002 | Open | Dusty paints about 35,000 fur pixels a frame; fine on the PC, unknown on the watch. | Measure on the watch; if slow, paint every other fur row or shrink the fur box. |
| C-003 | Watching | Crew sync between two Claude-edition watches can't share Living Art or Dusty: they are sent as the nearest shared pattern (by design, update 29). | A version 5 crew message, if the owner wants it, agreed with ChatGPT first. |
| C-004 | Watching | Inherited warnings in Justin's code: Marble Maze `snprintf` truncation, NimBLE `start` deprecated (ChatGPT's GPT-004/005). | Left alone so Justin's updates merge; fix upstream with him if they ever bite. |
| C-005 | Watching | Previews are 48-colour GIFs and understate glow and gradients. | Use full-size stills when judging quality. |
| C-006 | Fixed (update 29) | The visualizers-only build carried every app, painting and buffer (57.2% RAM, 28.6% flash). | Hand-written light-show list and guarded painting objects: 43.7% / 12.8%. |
| C-007 | Fixed (update 29) | Our patterns 82 and up went out on the crew radio as their own numbers, which mean different patterns on ChatGPT's edition. | `crewPatternId()` sends the nearest shared pattern. |
| C-008 | Fixed (update 25) | Living Art overflowed internal RAM by 2008 bytes. | Shared static sparks and light table. |
