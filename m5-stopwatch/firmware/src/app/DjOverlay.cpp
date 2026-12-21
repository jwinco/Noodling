#include "app/DjOverlay.h"

#include <cmath>

#include "fx/swarm.h"
#include "patterns/PartyInfo.h"
#include "patterns/Pattern.h"
#include "patterns/fastdraw.h"
#include "patterns/rampage/xmas.h"

using namespace xmas;

void DjOverlay::draw(M5Canvas& c, const PartyInfo& info, const Pattern* showing, float dt) {
  if (showing != last_) {
    last_ = showing;
    calm_ = false;  // a new show starts at full brightness
  }
  // The DJ's newest command, once; those from before we looked are only noted.
  if (!seenSet_) {
    seen_ = info.djCount;
    seenSet_ = true;
  }
  const bool fresh = info.djCount != seen_;
  seen_ = info.djCount;
  const bool own = showing != nullptr && showing->obeysDj();
  if (fresh && !own && info.djCommand >= 0) {
    const int command = info.djCommand;
    if (command == fx::kDjDrop) {
      drop_ = 1.0f;
      calm_ = false;
    } else if (command == fx::kDjStrobe) {
      strobe_ = 3.0f;
    } else if (command == fx::kDjCalm) {
      calm_ = true;
    } else if (command >= fx::kDjColour0 && command < fx::kDjColour0 + fx::kDjColours) {
      hue_ = (command - fx::kDjColour0) / static_cast<float>(fx::kDjColours);
      tint_ = 1.0f;
      calm_ = false;
    }
  }
  if (own) {
    drop_ = strobe_ = tint_ = 0.0f;
    calm_ = false;
    return;
  }

  const float cx = c.width() * 0.5f, cy = c.height() * 0.5f, R = cx < cy ? cx : cy;
  // Breakdown: every other pixel off, so the show runs at half brightness.
  if (calm_) {
    auto* buffer = static_cast<uint16_t*>(c.getBuffer());
    if (buffer != nullptr) {
      const int w = c.width(), h = c.height();
      for (int y = 0; y < h; ++y) {
        for (int x = y & 1; x < w; x += 2) buffer[y * w + x] = 0;
      }
    }
  }
  // A colour: a glowing ring of it round the edge, fading over four seconds.
  if (tint_ > 0.0f) {
    tint_ = std::fmax(0.0f, tint_ - dt / 4.0f);
    for (int i = 0; i < 14; ++i) {
      c.drawCircle(px(cx), px(cy), px(R - 2 - i * 2), hsv(hue_, 0.9f, tint_ * (1.0f - i / 15.0f)));
    }
  }
  // The drop: a white flash, then rings flying out.
  if (drop_ > 0.0f) {
    const float age = 1.0f - drop_;
    if (age < 0.12f) c.fillCircle(px(cx), px(cy), px(R), white(1.0f - age / 0.12f));
    for (int i = 0; i < 3; ++i) {
      const float r = R * (0.2f + 1.6f * age) - i * R * 0.08f;
      if (r > 0.0f && r < R) c.drawCircle(px(cx), px(cy), px(r), hsv(hue_ + 0.1f * i, 0.5f, drop_));
    }
    drop_ = std::fmax(0.0f, drop_ - dt / 2.0f);
  }
  // The strobe: white on and off five times a second.
  if (strobe_ > 0.0f) {
    strobe_ -= dt;
    const float f = strobe_ * 5.0f;
    if (f - std::floor(f) > 0.5f) c.fillCircle(px(cx), px(cy), px(R), white(0.95f));
  }
}
