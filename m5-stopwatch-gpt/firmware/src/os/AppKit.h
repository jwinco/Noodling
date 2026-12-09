#pragma once

#include <M5GFX.h>

#include <cmath>

#include "fx/color.h"
#include "patterns/Pattern.h"

// Small helpers the Totem OS apps share: colours, text, buttons drawn on the
// screen, and telling a tap from a press and hold.
namespace os {

inline uint16_t hsv(float h, float s, float v) {
  h -= std::floor(h);
  return fx::hsv565(h, s < 0.0f ? 0.0f : (s > 1.0f ? 1.0f : s), v < 0.0f ? 0.0f : (v > 1.0f ? 1.0f : v));
}

inline void text(M5Canvas& c, const lgfx::IFont* font, uint16_t colour, const char* s, float x, float y,
                 textdatum_t datum = textdatum_t::middle_center) {
  c.setFont(font);
  c.setTextSize(1);
  c.setTextDatum(datum);
  c.setTextColor(colour);
  c.drawString(s, static_cast<int>(x), static_cast<int>(y));
}

// A rounded button with a word on it, centred on (x, y).
inline void pill(M5Canvas& c, float x, float y, float w, float h, uint16_t fill, uint16_t ink, const char* label,
                 const lgfx::IFont* font = &fonts::FreeSansBold12pt7b) {
  c.fillRoundRect(static_cast<int>(x - w / 2), static_cast<int>(y - h / 2), static_cast<int>(w),
                  static_cast<int>(h), static_cast<int>(h / 2), fill);
  const lgfx::rgb565_t tone{fill};
  const auto edge = fx::rgb565(fx::mix({tone.R8(), tone.G8(), tone.B8()}, {255, 255, 255}, .18f));
  c.drawRoundRect(static_cast<int>(x - w / 2), static_cast<int>(y - h / 2), static_cast<int>(w),
                  static_cast<int>(h), static_cast<int>(h / 2), edge);
  text(c, font, ink, label, x, y);
}

inline bool inside(const TouchInfo& t, float x, float y, float w, float h) {
  return t.x >= x - w / 2 && t.x <= x + w / 2 && t.y >= y - h / 2 && t.y <= y + h / 2;
}

// Taps and holds from frame-by-frame touch. A tap counts when the finger
// lifts having barely moved; a hold once it has stayed down `holdTime`.
class Touches {
 public:
  void reset() {
    wasDown_ = true;  // a finger already down when an app opens is not a tap
    held_ = false;
    downFor_ = 0.0f;
  }

  void update(float dt, const TouchInfo& t) {
    tap_ = hold_ = false;
    if (t.down && !wasDown_) {
      startX_ = t.x, startY_ = t.y;
      downFor_ = 0.0f;
      held_ = false;
      moved_ = false;
      tracking_ = true;
    }
    if (t.down && tracking_) {
      downFor_ += dt;
      if (std::abs(t.x - startX_) + std::abs(t.y - startY_) > 24) moved_ = true;
      if (!held_ && !moved_ && downFor_ >= holdTime) {
        held_ = true;
        hold_ = true;
      }
    }
    if (!t.down && wasDown_ && tracking_) {
      tap_ = !held_ && !moved_;
      tracking_ = false;
    }
    if (!t.down) downFor_ = 0.0f;
    wasDown_ = t.down;
  }

  bool tap() const { return tap_; }
  bool hold() const { return hold_; }
  int x() const { return startX_; }  // where the tap or hold began
  int y() const { return startY_; }
  // How far into a hold, 0 to 1, while the finger is still down.
  float holding() const { return tracking_ && !moved_ && !held_ ? downFor_ / holdTime : 0.0f; }
  bool down() const { return tracking_; }

  float holdTime = 0.8f;

 private:
  bool wasDown_ = true;
  bool tracking_ = false;
  bool moved_ = false;
  bool held_ = false;
  bool tap_ = false, hold_ = false;
  int startX_ = 0, startY_ = 0;
  float downFor_ = 0.0f;
};

}  // namespace os
