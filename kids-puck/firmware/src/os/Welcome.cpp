#include "os/Welcome.h"

#include <cmath>

namespace os {
namespace {

constexpr float kTau = 6.2831853f;

uint16_t rgb(float r, float g, float b, float fade) {
  auto c = [fade](float v) { return static_cast<uint8_t>(v * fade < 0.0f ? 0 : v * fade > 255.0f ? 255 : v * fade); };
  return lgfx::color565(c(r), c(g), c(b));
}

}  // namespace

void drawWelcome(M5Canvas& canvas, float t, const char* subtitle, const WelcomeLine* lines, int count) {
  const int w = canvas.width();
  const int h = canvas.height();
  const int cx = w / 2;
  const int cy = h / 2;
  const float s = w / 466.0f;  // drawn for the 466 x 466 watch
  const float fade = t < 0.45f ? t / 0.45f : 1.0f;
  canvas.fillScreen(TFT_BLACK);

  // Runway lights round the edge, a chase going round like an approach
  // strobe. They come on one by one as the welcome starts.
  constexpr int kLights = 40;
  const float radius = 214.0f * s;
  for (int i = 0; i < kLights; ++i) {
    const float a = kTau * i / kLights - kTau / 4.0f;
    const float on = std::fmin(1.0f, std::fmax(0.0f, t * 3.0f - i * 0.04f));
    if (on <= 0.0f) continue;
    float chase = std::fmod(t * 0.9f - static_cast<float>(i) / kLights + 4.0f, 1.0f);
    chase = std::pow(1.0f - chase, 6.0f);
    const float v = on * (0.30f + 0.70f * chase);
    const int x = cx + static_cast<int>(radius * std::cos(a));
    const int y = cy + static_cast<int>(radius * std::sin(a));
    canvas.fillCircle(x, y, static_cast<int>((3.0f + 2.0f * chase) * s), rgb(255, 170 + 60 * chase, 40 + 160 * chase, v));
  }

  canvas.setTextDatum(middle_center);
  canvas.setTextSize(1);

  canvas.setFont(&fonts::FreeSansBold9pt7b);
  canvas.setTextColor(rgb(235, 235, 235, fade));
  canvas.drawString("HELLO, FRIEND!", cx, static_cast<int>(112 * s));

  // The sign: Kids Puck on candy pink (the Party Puck's is Boise's gate B14).
  const int signW = static_cast<int>(212 * s);
  const int signH = static_cast<int>(128 * s);
  const int signX = cx - signW / 2;
  const int signY = static_cast<int>(136 * s);
  canvas.fillRoundRect(signX, signY, signW, signH, static_cast<int>(14 * s), rgb(255, 120, 200, fade));
  canvas.setTextColor(TFT_WHITE);
  canvas.setFont(&fonts::FreeSansBold9pt7b);
  canvas.drawString("THE", cx, signY + static_cast<int>(20 * s));
  canvas.setFont(&fonts::FreeSansBold24pt7b);
  canvas.setTextSize(1.6f * s);
  canvas.drawString("KIDS", cx, signY + static_cast<int>(76 * s));
  canvas.setTextSize(1);

  // The name, in neon: a cyan glow behind hot pink.
  const float buzz = 0.85f + 0.15f * std::sin(t * 9.0f) * std::sin(t * 3.7f);
  canvas.setFont(&fonts::FreeSansBold18pt7b);
  canvas.setTextColor(rgb(0, 200, 255, fade * 0.55f * buzz));
  canvas.drawString("PUCK", cx + 2, static_cast<int>(298 * s) + 2);
  canvas.setTextColor(rgb(255, 50, 170, fade * buzz));
  canvas.drawString("PUCK", cx, static_cast<int>(298 * s));

  canvas.setFont(&fonts::FreeSans9pt7b);
  canvas.setTextColor(rgb(150, 150, 160, fade));
  canvas.drawString(subtitle, cx, static_cast<int>(330 * s));

  // What start-up is doing: the last few lines.
  canvas.setFont(&fonts::Font2);
  // Four lines (update 15, so the restart reason fits with the rest).
  const int first = count > 4 ? count - 4 : 0;
  for (int i = first; i < count; ++i) {
    canvas.setTextColor(lines[i].colour);
    canvas.drawString(lines[i].text, cx, static_cast<int>((348 + 18 * (i - first)) * s));
  }
}

}  // namespace os
