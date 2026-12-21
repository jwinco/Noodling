#include "patterns/TouchCheckPattern.h"

#include <cmath>
#include <cstdio>

#include "app/Sound.h"
#include "app/TouchFix.h"
#include "os/AppKit.h"
#include "patterns/fastdraw.h"

namespace {

// The dots, as fractions of the radius from the middle.
constexpr float kDotX[TouchCheckPattern::kDots] = {0.0f, 0.0f, 0.7f, 0.0f, -0.7f};
constexpr float kDotY[TouchCheckPattern::kDots] = {0.0f, -0.7f, 0.0f, 0.7f, 0.0f};
const char* const kDotName[TouchCheckPattern::kDots] = {"middle", "top", "right", "bottom", "left"};

// Dusty's four buttons, for the try-out.
constexpr float kButtonAngle[4] = {0.94f, 0.31f, -0.31f, -0.94f};
constexpr float kButtonHue[4] = {0.0f, 0.58f, 0.33f, 0.76f};

// "again" and "undo", at the top.
void topButton(int i, float cx, float cy, float R, float* x, float* y) {
  *x = cx + (i ? 0.36f : -0.36f) * R;
  *y = cy - 0.6f * R;
}

}  // namespace

void TouchCheckPattern::begin(int width, int height) {
  (void)width;
  (void)height;
  restart();
}

void TouchCheckPattern::restart() {
  stage_ = Stage::Dots;
  dot_ = 0;
  down_ = false;
  ignore_ = true;
  time_ = 0.0f;
  samples_ = 0;
  result_[0] = detail_[0] = '\0';
}

void TouchCheckPattern::finish(float R) {
  float wantX[kDots], wantY[kDots];
  const float cx = R, cy = R;
  for (int i = 0; i < kDots; ++i) wantX[i] = cx + kDotX[i] * R, wantY[i] = cy + kDotY[i] * R;
  // How far off the worst dot was, as it stood.
  int worst = 0;
  float worstD = 0.0f;
  for (int i = 0; i < kDots; ++i) {
    const float d = std::hypot(gotX_[i] - wantX[i], gotY_[i] - wantY[i]);
    if (d > worstD) worst = i, worstD = d;
  }
  fx::TouchCal more;
  const int size = static_cast<int>(2 * R);
  if (fx::touchCalFit(gotX_, gotY_, wantX, wantY, kDots, size, R * 0.6f, &more)) {
    touchfix::set(fx::touchCalThen(touchfix::current(), more));
    fixed_ = true;
    std::snprintf(result_, sizeof(result_), worstD < 12.0f ? "Touch is spot on" : "Touch fixed!");
    std::snprintf(detail_, sizeof(detail_), "%s was %d px off", kDotName[worst], static_cast<int>(worstD + 0.5f));
    sound::play(fx::Sound::Tada);
  } else {
    fixed_ = false;
    std::snprintf(result_, sizeof(result_), "Hmm, try again");
    std::snprintf(detail_, sizeof(detail_), "tap right on each dot");
    sound::play(fx::Sound::UhOh);
  }
  stage_ = Stage::Try;
  for (float& p : popped_) p = 0.0f;
}

void TouchCheckPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  const float dt = frame.dt;
  time_ += dt;
  const float cx = canvas.width() * 0.5f, cy = canvas.height() * 0.5f;
  const float R = cx < cy ? cx : cy;
  const TouchInfo& t = frame.touch;
  for (float& p : popped_) p = p > 0.0f ? p - dt : 0.0f;

  // One press: average where it was, and count it when the finger lifts.
  bool pressed = false;
  float px = 0.0f, py = 0.0f;
  if (t.down) {
    if (!down_ && !ignore_) sumX_ = sumY_ = 0.0f, samples_ = 0;
    if (!ignore_) sumX_ += t.x, sumY_ += t.y, ++samples_;
  } else {
    if (down_ && !ignore_ && samples_ > 0) pressed = true, px = sumX_ / samples_, py = sumY_ / samples_;
    ignore_ = false;
  }
  down_ = t.down;

  canvas.fillScreen(TFT_BLACK);
  if (stage_ == Stage::Dots) {
    os::text(canvas, &fonts::FreeSansBold12pt7b, os::hsv(0.92f, 0.5f, 1.0f), "Touch check", cx, cy - R * 0.36f);
    char line[32];
    std::snprintf(line, sizeof(line), "tap the dot  %d of %d", dot_ + 1, kDots);
    os::text(canvas, &fonts::FreeSans9pt7b, os::hsv(0.6f, 0.1f, 0.85f), line, cx, cy + R * 0.34f);
    // Where earlier taps landed: a small cross each.
    for (int i = 0; i < dot_; ++i) {
      const uint16_t c = os::hsv(0.12f, 0.6f, 0.8f);
      canvas.drawLine(static_cast<int>(gotX_[i] - 6), static_cast<int>(gotY_[i]), static_cast<int>(gotX_[i] + 6),
                      static_cast<int>(gotY_[i]), c);
      canvas.drawLine(static_cast<int>(gotX_[i]), static_cast<int>(gotY_[i] - 6), static_cast<int>(gotX_[i]),
                      static_cast<int>(gotY_[i] + 6), c);
    }
    const float x = cx + kDotX[dot_] * R, y = cy + kDotY[dot_] * R;
    const float pulse = 0.5f + 0.5f * std::sin(time_ * 6.0f);
    canvas.drawCircle(static_cast<int>(x), static_cast<int>(y), static_cast<int>(R * (0.08f + 0.03f * pulse)),
                      os::hsv(0.5f, 0.6f, 1.0f));
    fastdraw::circle(canvas, x, y, R * 0.035f, os::hsv(0.5f, 0.4f, 1.0f));
    if (t.down && !ignore_) fastdraw::circle(canvas, t.x, t.y, 6.0f, os::hsv(0.12f, 0.7f, 1.0f));
    if (pressed) {
      gotX_[dot_] = px, gotY_[dot_] = py;
      sound::play(fx::Sound::Pop);
      if (++dot_ >= kDots) finish(R);
    }
    return;
  }

  // The try-out.
  os::text(canvas, &fonts::FreeSansBold12pt7b, fixed_ ? os::hsv(0.33f, 0.6f, 1.0f) : os::hsv(0.08f, 0.7f, 1.0f), result_,
           cx, cy - R * 0.25f);
  os::text(canvas, &fonts::FreeSans9pt7b, os::hsv(0.6f, 0.1f, 0.8f), detail_, cx, cy - R * 0.08f);
  // Update 18: the fix itself, small, to read off and build into every watch.
  if (fixed_ && detail_[0] != '\0') {
    char code[64];
    fx::touchCalEncode(touchfix::current(), code, sizeof(code));
    os::text(canvas, &fonts::FreeSans9pt7b, os::hsv(0.6f, 0.05f, 0.65f), code, cx, cy + R * 0.02f);
  }
  os::text(canvas, &fonts::FreeSans9pt7b, os::hsv(0.6f, 0.1f, 0.6f), "tap the bubbles to try it", cx, cy + R * 0.12f);
  const char* const labels[2] = {"again", "undo"};
  for (int i = 0; i < 2; ++i) {
    float x, y;
    topButton(i, cx, cy, R, &x, &y);
    os::pill(canvas, x, y, R * 0.5f, R * 0.2f, os::hsv(i ? 0.08f : 0.58f, 0.6f, 0.6f), TFT_WHITE, labels[i],
             &fonts::FreeSansBold9pt7b);
  }
  for (int i = 0; i < 4; ++i) {
    const float x = cx - std::sin(kButtonAngle[i]) * R * 0.70f, y = cy + std::cos(kButtonAngle[i]) * R * 0.70f;
    const float r = R * 0.15f * (1.0f + 0.4f * popped_[i]);
    fastdraw::circle(canvas, x, y, r, os::hsv(kButtonHue[i], 0.75f, popped_[i] > 0.0f ? 1.0f : 0.6f));
  }
  if (t.down) canvas.drawCircle(t.x, t.y, static_cast<int>(R * 0.1f), TFT_WHITE);
  if (!pressed) return;
  for (int i = 0; i < 2; ++i) {
    float x, y;
    topButton(i, cx, cy, R, &x, &y);
    if (std::fabs(px - x) < R * 0.3f && std::fabs(py - y) < R * 0.15f) {
      if (i == 1) {
        touchfix::reset();
        std::snprintf(result_, sizeof(result_), "Back to no fix");
        detail_[0] = '\0';
        fixed_ = false;
        sound::play(fx::Sound::Tick);
      } else {
        restart();
        ignore_ = false;
        sound::play(fx::Sound::Tick);
      }
      return;
    }
  }
  // The nearest bubble pops.
  int best = -1;
  float bestD = R * 0.3f;
  for (int i = 0; i < 4; ++i) {
    const float x = cx - std::sin(kButtonAngle[i]) * R * 0.70f, y = cy + std::cos(kButtonAngle[i]) * R * 0.70f;
    const float d = std::hypot(px - x, py - y);
    if (d < bestD) best = i, bestD = d;
  }
  if (best >= 0) {
    popped_[best] = 0.4f;
    sound::play(fx::Sound::Pop, 1.0f + 0.1f * best);
  }
}
