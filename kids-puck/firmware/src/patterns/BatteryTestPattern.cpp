#include "patterns/BatteryTestPattern.h"

#include <cmath>
#include <cstdio>

#include "app/Sound.h"
#include "os/AppKit.h"
#include "patterns/registry.h"
#include "platform/Platform.h"

namespace {
constexpr char kSaveKey[] = "battTest";
constexpr float kPeekFor = 5.0f;

void hoursText(float seconds, char* out, size_t size) {
  const int m = static_cast<int>(seconds / 60.0f + 0.5f);
  if (m >= 60) {
    std::snprintf(out, size, "%d h %d min", m / 60, m % 60);
  } else {
    std::snprintf(out, size, "%d min", m);
  }
}
}  // namespace

void BatteryTestPattern::savedLine(char* out, size_t size) {
  if (!platform::loadText(kSaveKey, out, size)) std::snprintf(out, size, "bt1");
}

int BatteryTestPattern::radioOverride() const {
  if (!test_.running()) return -1;
  return fx::battStageRadio(test_.stage()) ? 1 : 0;
}

int BatteryTestPattern::brightnessOverride() const {
  if (!test_.running() || test_.waitingToUnplug()) return -1;
  const int s = test_.stage();
  if (fx::battStageBright(s)) return 100;
  if (fx::battStagePet(s)) return -1;
  return peek_ > 0.0f ? 40 : 0;  // the dark stages
}

void BatteryTestPattern::begin(int width, int height) {
  (void)width;
  (void)height;
  // Leaving stops a test; the stages already finished are kept.
  test_.stop();
  char line[200];
  hadResults_ = platform::loadText(kSaveKey, line, sizeof(line)) && test_.parse(line) && test_.doneCount() > 0;
  peek_ = 0.0f;
  readIn_ = 0.0f;
  wasDown_ = true;  // a finger already down from Settings doesn't count
  petStage_ = -1;
}

void BatteryTestPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  const float dt = frame.dt;
  const float cx = canvas.width() * 0.5f, cy = canvas.height() * 0.5f;
  const float R = cx < cy ? cx : cy;
  const bool tapped = !frame.touch.down && wasDown_;
  const float tx = frame.touch.x, ty = frame.touch.y;
  if (frame.touch.down) lastX_ = tx, lastY_ = ty;
  wasDown_ = frame.touch.down;

  readIn_ -= dt;
  if (readIn_ <= 0.0f) {
    readIn_ = 1.0f;
    mv_ = platform::batteryMilliVolts();
    pct_ = platform::batteryPercent(&charging_);
  }
  if (peek_ > 0.0f) peek_ -= dt;

  if (!test_.running()) {
    canvas.fillScreen(TFT_BLACK);
    if (test_.finished() || hadResults_) {
      drawResults(canvas, cx, cy, R);
    } else {
      drawIntro(canvas, cx, cy, R);
    }
    // The Start button.
    if (tapped && std::fabs(lastX_ - cx) < R * 0.35f && std::fabs(lastY_ - (cy + R * 0.66f)) < R * 0.16f) {
      test_.start();
      hadResults_ = false;
      peek_ = kPeekFor;
      sound::play(fx::Sound::Ding);
      platform::logf("battery test: started at %d mV, %d%%", mv_, pct_);
    }
    return;
  }

  if (tapped) peek_ = kPeekFor;
  if (test_.update(dt, mv_, pct_, charging_)) {
    char line[200];
    test_.format(line, sizeof(line));
    platform::saveText(kSaveKey, line);
    platform::logf("battery test: %s", line);
    if (test_.finished()) sound::play(fx::Sound::Tada);
  }
  if (!test_.running()) return;  // finished: the results show next frame

  const int s = test_.stage();
  if (test_.waitingToUnplug()) {
    canvas.fillScreen(TFT_BLACK);
    os::text(canvas, &fonts::FreeSansBold12pt7b, os::hsv(0.08f, 0.7f, 1.0f), "Unplug to go on", cx, cy - R * 0.1f);
    os::text(canvas, &fonts::FreeSans9pt7b, os::hsv(0.6f, 0.1f, 0.8f), "the battery test only counts", cx, cy + R * 0.1f);
    os::text(canvas, &fonts::FreeSans9pt7b, os::hsv(0.6f, 0.1f, 0.8f), "while it is unplugged", cx, cy + R * 0.22f);
    return;
  }
  if (fx::battStagePet(s)) {
    Pattern* pet = allPatterns()[kDustyApp];
    if (petStage_ != s) {
      pet->begin(canvas.width(), canvas.height());
      petStage_ = s;
    }
    FrameInfo f = frame;
    f.touch.down = false;  // taps are for the progress, not the pet
    pet->render(canvas, f);
    // A thin ring round the edge shows how far the stage has got.
    const float share = test_.stageSeconds() / fx::kBattStageSeconds;
    canvas.drawArc(static_cast<int>(cx), static_cast<int>(cy), static_cast<int>(R - 2), static_cast<int>(R - 6), -90.0f,
                   -90.0f + 360.0f * share, os::hsv(0.33f, 0.6f, 0.5f));
    if (peek_ > 0.0f) drawProgress(canvas, cx, cy, R);
    return;
  }
  if (fx::battStageBright(s)) {
    hue_ += dt * 0.02f;
    if (hue_ > 1.0f) hue_ -= 1.0f;
    canvas.fillScreen(os::hsv(hue_, 0.6f, 1.0f));
  } else {
    canvas.fillScreen(TFT_BLACK);
  }
  if (peek_ > 0.0f) drawProgress(canvas, cx, cy, R);
}

void BatteryTestPattern::drawProgress(M5Canvas& canvas, float cx, float cy, float R) {
  char line[48], left[24];
  canvas.fillRoundRect(static_cast<int>(cx - R * 0.8f), static_cast<int>(cy - R * 0.3f), static_cast<int>(R * 1.6f),
                       static_cast<int>(R * 0.6f), static_cast<int>(R * 0.1f), TFT_BLACK);
  std::snprintf(line, sizeof(line), "Stage %d of %d", test_.stage() + 1, fx::kBattStages);
  os::text(canvas, &fonts::FreeSansBold12pt7b, os::hsv(0.33f, 0.5f, 1.0f), line, cx, cy - R * 0.17f);
  os::text(canvas, &fonts::FreeSans9pt7b, os::hsv(0.6f, 0.1f, 0.9f), fx::battStageName(test_.stage()), cx, cy - R * 0.02f);
  hoursText(test_.secondsLeft(), left, sizeof(left));
  std::snprintf(line, sizeof(line), "%s left - A stops", left);
  os::text(canvas, &fonts::FreeSans9pt7b, os::hsv(0.6f, 0.1f, 0.7f), line, cx, cy + R * 0.11f);
  if (mv_ > 0) {
    std::snprintf(line, sizeof(line), "%d%%  %.2f V", pct_, mv_ / 1000.0f);
    os::text(canvas, &fonts::FreeSans9pt7b, os::hsv(0.6f, 0.05f, 0.55f), line, cx, cy + R * 0.22f);
  }
}

void BatteryTestPattern::drawIntro(M5Canvas& canvas, float cx, float cy, float R) {
  os::text(canvas, &fonts::FreeSansBold12pt7b, os::hsv(0.33f, 0.5f, 1.0f), "Battery test", cx, cy - R * 0.56f);
  const char* const lines[] = {"Finds what uses the battery most.", "Charge it, unplug it, tap Start,",
                               "then leave it on a table.", "Five parts of 20 minutes each:",
                               "1 h 40 min in all. A tap shows", "how far it has got. A stops."};
  for (int i = 0; i < 6; ++i) {
    os::text(canvas, &fonts::FreeSans9pt7b, os::hsv(0.6f, 0.1f, 0.85f), lines[i], cx, cy - R * 0.36f + i * R * 0.13f);
  }
  char line[40];
  if (mv_ > 0) {
    std::snprintf(line, sizeof(line), "Now %d%%, %.2f V%s", pct_, mv_ / 1000.0f, charging_ ? ", plugged in" : "");
    os::text(canvas, &fonts::FreeSans9pt7b, os::hsv(0.12f, 0.5f, 0.8f), line, cx, cy + R * 0.45f);
  }
  os::pill(canvas, cx, cy + R * 0.66f, R * 0.6f, R * 0.22f, os::hsv(0.33f, 0.7f, 0.6f), TFT_WHITE, "Start",
           &fonts::FreeSansBold12pt7b);
}

void BatteryTestPattern::drawResults(M5Canvas& canvas, float cx, float cy, float R) {
  os::text(canvas, &fonts::FreeSansBold12pt7b, os::hsv(0.33f, 0.5f, 1.0f), "Battery test", cx, cy - R * 0.66f);
  os::text(canvas, &fonts::FreeSans9pt7b, os::hsv(0.6f, 0.1f, 0.6f), "hours a full charge would last", cx,
           cy - R * 0.5f);
  for (int i = 0; i < fx::kBattStages; ++i) {
    const fx::BattStageResult& r = test_.result(i);
    char line[64];
    const float h = r.hoursPerCharge();
    if (!r.done) {
      std::snprintf(line, sizeof(line), "%s: -", fx::battStageName(i));
    } else if (h > 0.0f) {
      std::snprintf(line, sizeof(line), "%s: %.1f h", fx::battStageName(i), h);
    } else {
      std::snprintf(line, sizeof(line), "%s: too slow to see", fx::battStageName(i));
    }
    os::text(canvas, &fonts::FreeSans9pt7b, os::hsv(0.12f + 0.1f * i, 0.4f, r.done ? 0.95f : 0.5f), line, cx,
             cy - R * 0.32f + i * R * 0.14f);
  }
  os::text(canvas, &fonts::FreeSans9pt7b, os::hsv(0.6f, 0.1f, 0.6f), "The phone page shows the details", cx,
           cy + R * 0.42f);
  os::pill(canvas, cx, cy + R * 0.66f, R * 0.7f, R * 0.22f, os::hsv(0.33f, 0.7f, 0.6f), TFT_WHITE, "Start again",
           &fonts::FreeSansBold12pt7b);
}
