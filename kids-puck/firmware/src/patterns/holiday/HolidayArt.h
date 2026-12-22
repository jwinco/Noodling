#pragma once

#include <M5GFX.h>

// Kids Puck update 23: pictures for the holidays and the countdowns, drawn
// with shapes (no picture files): a big one for the middle of a screen and a
// small one that floats about. `holiday` is an fx::Holiday number, `picture`
// an fx::CountPicture. `r` is about the picture's radius in pixels; `t` is
// seconds, for the bits that twinkle.
namespace holidayart {

void icon(M5Canvas& c, int holiday, float x, float y, float r, float t);
// The small floating one; `variant` picks between its kinds (coins and
// shamrocks, ghosts and sweets ...), `spin` turns it.
void floater(M5Canvas& c, int holiday, int variant, float x, float y, float r, float spin, float t);
void picture(M5Canvas& c, int picture, float x, float y, float r, float t);
void cake(M5Canvas& c, float x, float y, float r, float t);
void star(M5Canvas& c, float x, float y, float r, float turn, uint16_t colour);
// A firework burst: `k` 0 (just burst) to 1 (gone).
void burst(M5Canvas& c, float x, float y, float r, float k, float hue);

}  // namespace holidayart
