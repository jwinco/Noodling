#include "patterns/StopwatchPattern.h"

#include <cstdio>

namespace {

void format(uint32_t ms, char* out, size_t size) {
  const uint32_t cs = (ms / 10) % 100, s = (ms / 1000) % 60, m = (ms / 60000) % 60, h = ms / 3600000;
  if (h > 0) {
    std::snprintf(out, size, "%u:%02u:%02u", static_cast<unsigned>(h), static_cast<unsigned>(m),
                  static_cast<unsigned>(s));
  } else {
    std::snprintf(out, size, "%02u:%02u.%02u", static_cast<unsigned>(m), static_cast<unsigned>(s),
                  static_cast<unsigned>(cs));
  }
}

}  // namespace

void StopwatchPattern::begin(int width, int height) {
  (void)width;
  (void)height;
  beat_.reset();
  touches_.reset();
}

void StopwatchPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  beat_.update(frame.dt, frame.audio);
  touches_.update(frame.dt, frame.touch);
  const float pulse = beat_.pulse();
  const float cx = canvas.width() * 0.5f, cy = canvas.height() * 0.5f;
  const float R = cx < cy ? cx : cy;
  const uint32_t now = frame.timeMs;

  if (touches_.tap()) {
    if (touches_.y() > cy + R * 0.42f) {
      if (running_) {
        for (int i = kLaps - 1; i > 0; --i) laps_[i] = laps_[i - 1];
        laps_[0] = elapsed(now);
        ++lapCount_;
      } else {
        kept_ = 0;
        lapCount_ = 0;
      }
    } else if (running_) {
      kept_ = elapsed(now);
      running_ = false;
    } else {
      since_ = now;
      running_ = true;
    }
  }

  const uint32_t ms = elapsed(now);
  const float hue = running_ ? 0.33f : 0.08f;
  canvas.fillScreen(os::hsv(hue, 0.6f, 0.05f + 0.03f * pulse));
  // The ring: ticks for the seconds, and a sweep once a minute.
  const float sweep = static_cast<float>(ms % 60000) / 60000.0f * 360.0f;
  canvas.fillArc(static_cast<int>(cx), static_cast<int>(cy), static_cast<int>(R * 0.97f),
                 static_cast<int>(R * (0.90f - 0.03f * pulse)), 0, 360, os::hsv(hue, 0.5f, 0.18f + 0.1f * pulse));
  if (sweep > 0.5f) {
    canvas.fillArc(static_cast<int>(cx), static_cast<int>(cy), static_cast<int>(R * 0.97f),
                   static_cast<int>(R * (0.90f - 0.03f * pulse)), 270.0f, 270.0f + sweep,
                   os::hsv(hue, 0.9f, 0.7f + 0.3f * pulse));
  }
  char line[24];
  format(ms, line, sizeof(line));
  os::text(canvas, &fonts::FreeSansBold24pt7b, TFT_WHITE, line, cx, cy - R * 0.12f);
  os::text(canvas, &fonts::FreeSans9pt7b, os::hsv(0.0f, 0.0f, 0.6f), running_ ? "tap to stop" : "tap to start", cx,
           cy - R * 0.42f);
  for (int i = 0; i < kLaps && i < lapCount_; ++i) {
    char lap[32], time[16];
    format(laps_[i], time, sizeof(time));
    std::snprintf(lap, sizeof(lap), "Lap %d   %s", lapCount_ - i, time);
    os::text(canvas, &fonts::FreeSans9pt7b, os::hsv(0.0f, 0.0f, i == 0 ? 0.9f : 0.6f), lap, cx,
             cy + R * (0.12f + 0.12f * i));
  }
  if (running_ || ms > 0) {
    os::pill(canvas, cx, cy + R * 0.64f, R * 0.5f, R * 0.2f, os::hsv(hue, 0.6f, 0.4f), TFT_WHITE,
             running_ ? "Lap" : "Reset", &fonts::FreeSansBold9pt7b);
  }
}
