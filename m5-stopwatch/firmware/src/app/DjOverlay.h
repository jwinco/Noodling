// The DJ booth over any show (update 57). The DJ shows (N2N, Turntable,
// Rampage DJ, Santa Strip) act on the DJ's live commands themselves; for
// every other show, this draws them on top: DROP (a white flash and rings
// flying out), Strobe (three seconds of white flashes), a colour (a ring of
// that colour round the edge for a few seconds) and Breakdown (the show at
// half brightness until the next command or another show). Scenes only
// mean something to the DJ shows.
#pragma once

#include <M5GFX.h>

#include <cstdint>

struct PartyInfo;
class Pattern;

class DjOverlay {
 public:
  void draw(M5Canvas& canvas, const PartyInfo& info, const Pattern* showing, float dt);

 private:
  uint32_t seen_ = 0;
  bool seenSet_ = false;
  const Pattern* last_ = nullptr;
  float drop_ = 0.0f;    // 1 at the drop, fading over two seconds
  float strobe_ = 0.0f;  // seconds of strobe left
  float tint_ = 0.0f;    // 1 when a colour is picked, fading over four seconds
  float hue_ = 0.0f;
  bool calm_ = false;
};
