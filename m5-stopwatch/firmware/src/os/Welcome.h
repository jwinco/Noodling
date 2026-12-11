#pragma once

#include <M5GFX.h>

#include <cstdint>

// The Boise B14 Party Puck welcome, shown each time the watch starts (the
// TAP build shows its own: a champagne bottle popping, and TAP). Under
// it, a few lines say what start-up is doing (and anything that went wrong
// last time), so a watch that stops part way shows where.
//
// Drawn only with plain shapes and text: no smoothed edges, so it costs the
// watch little (the recipe Justin's light shows use).
namespace os {

struct WelcomeLine {
  char text[56] = "";
  uint16_t colour = 0;
};

// `t` is seconds since the welcome began; `subtitle` goes under the name.
void drawWelcome(M5Canvas& canvas, float t, const char* subtitle, const WelcomeLine* lines, int count);

}  // namespace os
