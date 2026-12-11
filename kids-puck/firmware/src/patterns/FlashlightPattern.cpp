#include "patterns/FlashlightPattern.h"

void FlashlightPattern::begin(int width, int height) {
  (void)width;
  (void)height;
  touches_.reset();
  hintFor_ = 2.5f;
}

void FlashlightPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  touches_.update(frame.dt, frame.touch);
  if (touches_.tap()) {
    red_ = !red_;
    hintFor_ = 2.5f;
  }
  canvas.fillScreen(red_ ? os::hsv(0.0f, 1.0f, 1.0f) : TFT_WHITE);
  // A hint for a moment after opening or switching, then nothing but light.
  if (hintFor_ > 0.0f) {
    hintFor_ -= frame.dt;
    const float cx = canvas.width() * 0.5f, cy = canvas.height() * 0.5f;
    const uint16_t ink = red_ ? os::hsv(0.0f, 1.0f, 0.45f) : os::hsv(0.0f, 0.0f, 0.55f);
    os::text(canvas, &fonts::FreeSansBold12pt7b, ink, red_ ? "RED LIGHT" : "FLASHLIGHT", cx, cy - 16);
    os::text(canvas, &fonts::FreeSans9pt7b, ink, red_ ? "tap for white" : "tap for red", cx, cy + 16);
  }
}
