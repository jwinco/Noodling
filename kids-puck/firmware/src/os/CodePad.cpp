#include "os/CodePad.h"

#include <cmath>
#include <cstdio>
#include <cstring>

#include "app/Sound.h"
#include "os/AppKit.h"
#include "patterns/fastdraw.h"

namespace {
constexpr float kKeyR = 0.13f;     // of the radius, as drawn
constexpr float kReach = 0.2f;     // a press this close counts
constexpr int kMoveLimit = 48;     // pixels a finger may move and still press
}  // namespace

void CodePad::open() {
  typed_[0] = '\0';
  down_ = true;
  tracking_ = false;
  pressed_ = -1;
  shake_ = 0.0f;
}

void CodePad::keyAt(int k, float R, float* x, float* y) {
  const int col = k % 3, row = k / 3;
  *x = R + (col - 1) * R * 0.36f;
  *y = R + (-0.3f + row * 0.27f) * R;
  if (k == 10) *x = R;  // the 0 sits in the middle of the bottom row
}

int CodePad::update(float dt, const TouchInfo& touch) {
  if (pressedFor_ > 0.0f) pressedFor_ -= dt;
  if (shake_ > 0.0f) shake_ -= dt;
  const float R = size_ * 0.5f;
  int result = -1;
  if (touch.down && !down_) {
    tracking_ = true;
    startX_ = touch.x, startY_ = touch.y;
  }
  if (touch.down && tracking_ && std::abs(touch.x - startX_) + std::abs(touch.y - startY_) > kMoveLimit) {
    tracking_ = false;
  }
  if (!touch.down && down_ && tracking_) {
    tracking_ = false;
    int best = -1;
    float bestD = R * kReach;
    for (int k = 0; k <= 10; ++k) {
      float x, y;
      keyAt(k, R, &x, &y);
      const float d = std::hypot(startX_ - x, startY_ - y);
      if (d < bestD) best = k, bestD = d;
    }
    if (best >= 0) {
      pressed_ = best;
      pressedFor_ = 0.2f;
      const size_t n = std::strlen(typed_);
      if (best == 9) {
        if (n > 0) typed_[n - 1] = '\0';
        sound::play(fx::Sound::Tick);
      } else if (n < 4) {
        typed_[n] = static_cast<char>(best == 10 ? '0' : '1' + best);
        typed_[n + 1] = '\0';
        sound::play(fx::Sound::Tick, 1.0f + 0.05f * best);
        if (n + 1 == 4) {
          if (std::strcmp(typed_, kCode) == 0) {
            result = 1;
          } else {
            result = 0;
            shake_ = 0.5f;
            typed_[0] = '\0';
            sound::play(fx::Sound::UhOh);
          }
        }
      }
    }
  }
  down_ = touch.down;
  return result;
}

void CodePad::render(M5Canvas& c, const os::Theme& theme) const {
  const float R = c.width() * 0.5f;
  c.fillScreen(theme.background);
  os::text(c, &fonts::FreeSansBold12pt7b, theme.text, "Grown-ups' code", R, R * 0.28f);
  // A dot for each digit, filled as they're typed.
  const float jiggle = shake_ > 0.0f ? std::sin(shake_ * 60.0f) * R * 0.04f : 0.0f;
  const size_t n = std::strlen(typed_);
  for (int i = 0; i < 4; ++i) {
    const float x = R + (i - 1.5f) * R * 0.14f + jiggle, y = R * 0.47f;
    if (static_cast<size_t>(i) < n) {
      fastdraw::circle(c, x, y, R * 0.035f, theme.text);
    } else {
      c.drawCircle(static_cast<int>(x), static_cast<int>(y), static_cast<int>(R * 0.035f), theme.dim);
    }
  }
  for (int k = 0; k <= 10; ++k) {
    float x, y;
    keyAt(k, R, &x, &y);
    const bool lit = k == pressed_ && pressedFor_ > 0.0f;
    fastdraw::circle(c, x, y, R * kKeyR, lit ? os::accent(theme, 0.55f) : theme.card);
    char label[4];
    if (k == 9) {
      std::snprintf(label, sizeof(label), "<");
    } else {
      std::snprintf(label, sizeof(label), "%d", k == 10 ? 0 : k + 1);
    }
    os::text(c, &fonts::FreeSansBold12pt7b, theme.text, label, x, y);
  }
}
