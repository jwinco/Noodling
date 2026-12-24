#pragma once

#include <M5GFX.h>

#include "fx/kindwords.h"

// Kids Puck update 34: a picture for every Kind Words line, so Bjorn (4)
// knows what it says without reading (the owner: "pictures too"). Simple,
// bright shapes on black that move gently on their own (a heart that beats,
// a seed that grows, a balloon to breathe along with) and bounce on the
// beat. `r` is about the picture's radius, `t` seconds since the card
// came up, `beat` 0 to 1 (1 just on a beat).
namespace kindpics {

void draw(M5Canvas& c, fx::KindPicture p, float x, float y, float r, float t, float beat);

// The breathing balloon's size, 0 (empty) to 1 (full), at `t`: four
// seconds in, four out. Shared so the words can say "in" and "out".
float breath(float t);

}  // namespace kindpics
