// New Year's Eve drawings, shared by the New Year app and the pop-up that
// takes over every Puck for the last ten seconds and the first minute of the
// year (App::drawNewYear). All on black, so they float.
#pragma once

#include <M5GFX.h>

#include <cstdint>

namespace newyear {

// The last ten seconds: `count` big in the middle, `frac` seconds into it,
// a ring of lights running out with the second.
void drawFinalCount(M5Canvas& c, int count, float frac, int year, float pulse, bool enhanced = false);

// Midnight: fireworks, "HAPPY NEW YEAR" and the year, then every few
// seconds a kiss. `t` is seconds since midnight; `pulse` throbs on the beat.
void drawCheer(M5Canvas& c, float t, int year, float pulse, bool enhanced = false);

// A pair of red lips, `w` wide, centred on (x, y).
void drawLips(M5Canvas& c, float x, float y, float w, float bright);

}  // namespace newyear
