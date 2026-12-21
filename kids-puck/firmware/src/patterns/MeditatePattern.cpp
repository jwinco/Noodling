#include "patterns/MeditatePattern.h"

#include <cmath>
#include <cstdio>

#include "fx/color.h"
#include "patterns/shapes.h"
#include "patterns/fastdraw.h"

namespace {

using shapes::kPi;
using shapes::kTwoPi;

constexpr int kMinutes[] = {1, 3, 5, 10, 15, 20, 30};
constexpr int kChoices = sizeof(kMinutes) / sizeof(kMinutes[0]);

uint16_t hsv(float h, float s, float v) {
  h -= std::floor(h);
  return fx::hsv565(h, s, v < 0.0f ? 0.0f : (v > 1.0f ? 1.0f : v));
}

}  // namespace

void MeditatePattern::begin(int width, int height) {
  (void)width;
  (void)height;
  state_ = State::Choosing;
  since_ = 0.0f;
  wasDown_ = true;
}

void MeditatePattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  const float cx = canvas.width() * 0.5f;
  const float cy = canvas.height() * 0.5f;
  const float R = cx < cy ? cx : cy;
  since_ += frame.dt;

  // Taps: left and right choose the length, the middle starts and pauses.
  if (frame.touch.down && !wasDown_) {
    const float x = frame.touch.x - cx;
    const bool middle = std::fabs(x) < R * 0.35f;
    if (state_ == State::Choosing) {
      if (middle) {
        state_ = State::Running;
        left_ = kMinutes[choice_] * 60.0f;
      } else {
        choice_ = (choice_ + (x > 0 ? 1 : kChoices - 1)) % kChoices;
      }
    } else if (state_ == State::Running && middle) {
      state_ = State::Paused;
    } else if (state_ == State::Paused && middle) {
      state_ = State::Running;
    } else if (state_ == State::Done) {
      state_ = State::Choosing;
    }
    since_ = 0.0f;
  }
  wasDown_ = frame.touch.down;

  if (state_ == State::Running) {
    left_ -= frame.dt;
    if (left_ <= 0.0f) {
      left_ = 0.0f;
      state_ = State::Done;
      since_ = 0.0f;
    }
  }

  const float t = frame.timeMs * 0.001f;
  const float total = kMinutes[choice_] * 60.0f;
  const float done = state_ == State::Choosing ? 0.0f : 1.0f - left_ / total;
  // At the end the screen brightens slowly and fades again: the bell.
  const float bell = state_ == State::Done ? std::exp(-since_ / 6.0f) * std::sin(std::fmin(since_, 1.5f) / 1.5f * kPi * 0.5f) : 0.0f;
  canvas.fillScreen(hsv(0.72f, 0.6f, 0.30f * bell));

  // The ring: what's left of the time, lit; what's gone, faint.
  constexpr int kTicks = 90;
  for (int i = 0; i < kTicks; ++i) {
    const float u = static_cast<float>(i) / kTicks;
    const float a = -kPi * 0.5f + kTwoPi * u;
    const bool gone = u < done;
    fastdraw::wideLine(canvas, cx + R * 0.84f * std::cos(a), cy + R * 0.84f * std::sin(a), cx + R * 0.93f * std::cos(a),
                        cy + R * 0.93f * std::sin(a), 2.5f,
                        gone ? hsv(0.72f, 0.4f, 0.14f) : hsv(0.78f + 0.12f * u, 0.55f, 0.65f));
  }

  // The glow in the middle breathes slowly, about six breaths a minute.
  const float breath = 0.5f + 0.5f * std::sin(t * kTwoPi / 10.0f);
  const float size = R * (0.36f + 0.06f * breath);
  for (int k = 5; k >= 1; --k) {
    fastdraw::circle(canvas, cx, cy, size * (1.0f + 0.14f * k), hsv(0.80f, 0.5f, 0.05f + 0.05f * (6 - k) * (0.6f + 0.4f * breath)));
  }
  if (state_ == State::Done) {
    const float bloom = std::fmin(since_ / 3.0f, 1.0f);
    shapes::fillLotus(canvas, cx, cy, 10, size * (0.5f + 0.5f * bloom), t * 0.05f, hsv(0.92f, 0.5f, 0.75f));
    shapes::fillLotus(canvas, cx, cy, 10, size * (0.35f + 0.35f * bloom), t * 0.05f + kPi / 10, hsv(0.95f, 0.35f, 0.9f));
  }

  char text[24];
  canvas.setTextDatum(textdatum_t::middle_center);
  canvas.setTextSize(1);
  if (state_ == State::Choosing) {
    std::snprintf(text, sizeof(text), "%d", kMinutes[choice_]);
    canvas.setFont(&fonts::FreeSansBold24pt7b);
    canvas.setTextSize(1.8f);
    canvas.setTextColor(TFT_WHITE);
    canvas.drawString(text, static_cast<int>(cx), static_cast<int>(cy - R * 0.06f));
    canvas.setTextSize(1);
    canvas.setFont(&fonts::FreeSans12pt7b);
    canvas.setTextColor(hsv(0.80f, 0.3f, 0.85f));
    canvas.drawString(kMinutes[choice_] == 1 ? "minute" : "minutes", static_cast<int>(cx), static_cast<int>(cy + R * 0.20f));
    canvas.setFont(&fonts::FreeSansBold18pt7b);
    canvas.drawString("<", static_cast<int>(cx - R * 0.62f), static_cast<int>(cy));
    canvas.drawString(">", static_cast<int>(cx + R * 0.62f), static_cast<int>(cy));
    canvas.setFont(&fonts::FreeSans9pt7b);
    canvas.drawString("tap the middle to begin", static_cast<int>(cx), static_cast<int>(cy + R * 0.62f));
  } else if (state_ == State::Done) {
    canvas.setFont(&fonts::FreeSansBold18pt7b);
    canvas.setTextColor(TFT_WHITE);
    canvas.drawString("Well done!", static_cast<int>(cx), static_cast<int>(cy + R * 0.62f));
  } else {
    const int secs = static_cast<int>(std::ceil(left_));
    std::snprintf(text, sizeof(text), "%d:%02d", secs / 60, secs % 60);
    canvas.setFont(&fonts::FreeSansBold24pt7b);
    canvas.setTextColor(hsv(0.80f, 0.25f, 0.95f));
    canvas.drawString(text, static_cast<int>(cx), static_cast<int>(cy));
    if (state_ == State::Paused) {
      canvas.setFont(&fonts::FreeSans12pt7b);
      canvas.drawString("paused - tap to go on", static_cast<int>(cx), static_cast<int>(cy + R * 0.62f));
    }
  }
}
