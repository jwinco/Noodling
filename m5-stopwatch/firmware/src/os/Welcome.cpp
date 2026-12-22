#include "os/Welcome.h"

#include <cmath>

namespace os {
namespace {

constexpr float kTau = 6.2831853f;

uint16_t rgb(float r, float g, float b, float fade) {
  auto c = [fade](float v) { return static_cast<uint8_t>(v * fade < 0.0f ? 0 : v * fade > 255.0f ? 255 : v * fade); };
  return lgfx::color565(c(r), c(g), c(b));
}

#ifdef TOTEM_TAP
// TAP (update 48): a champagne bottle, tilted, whose cork pops a moment in,
// foam spraying out after it, bubbles rising round the edge, and TAP in
// gold under it.
struct Axis {
  float bx, by, ux, uy, vx, vy, s;
  // A point `along` the bottle from its base and `across` from its middle.
  int x(float along, float across) const { return static_cast<int>(bx + (ux * along + vx * across) * s); }
  int y(float along, float across) const { return static_cast<int>(by + (uy * along + vy * across) * s); }
};

// A slice of the bottle from a0 to a1, w0 and w1 wide either side.
void slice(M5Canvas& c, const Axis& a, float a0, float a1, float w0, float w1, uint16_t colour) {
  c.fillTriangle(a.x(a0, -w0), a.y(a0, -w0), a.x(a0, w0), a.y(a0, w0), a.x(a1, w1), a.y(a1, w1), colour);
  c.fillTriangle(a.x(a0, -w0), a.y(a0, -w0), a.x(a1, w1), a.y(a1, w1), a.x(a1, -w1), a.y(a1, -w1), colour);
}

float hash01(int i, int k) {
  uint32_t v = static_cast<uint32_t>(i) * 2654435761u + static_cast<uint32_t>(k) * 40503u;
  v ^= v >> 13;
  v *= 1274126177u;
  v ^= v >> 16;
  return static_cast<float>(v & 0xFFFF) / 65535.0f;
}

void drawTap(M5Canvas& canvas, float t, float fade, float s) {
  const int w = canvas.width();
  const int cx = w / 2;
  const int cy = canvas.height() / 2;

  // Bubbles rising round the edge, all the time.
  constexpr int kBubbles = 34;
  for (int i = 0; i < kBubbles; ++i) {
    const float a = kTau * hash01(i, 1);
    const float speed = 0.18f + 0.22f * hash01(i, 2);
    const float life = std::fmod(t * speed + hash01(i, 3), 1.0f);
    const float r = (150.0f + 62.0f * hash01(i, 4)) * s;
    const int x = cx + static_cast<int>(r * std::cos(a) + 10.0f * s * std::sin(t * 2.0f + i));
    const int y = cy + static_cast<int>(r * std::sin(a)) - static_cast<int>(life * 60.0f * s);
    const float v = fade * std::sin(life * 3.14159f);
    canvas.drawCircle(x, y, static_cast<int>((2.0f + 3.0f * hash01(i, 5)) * s), rgb(255, 215, 120, v));
  }

  // The bottle, leaning to the right, neck up.
  const float lean = -0.96f;  // radians from straight right (about 55 degrees up)
  const float k = 0.85f * s;  // the bottle's own scale
  const Axis a{cx - 50.0f * s, 236.0f * s, std::cos(lean), std::sin(lean), -std::sin(lean), std::cos(lean), k};
  const float shake = t < 0.9f ? 1.6f * std::sin(t * 60.0f) * (t / 0.9f) : 0.0f;  // it trembles, then pops
  const Axis b{a.bx + shake * a.vx * s, a.by + shake * a.vy * s, a.ux, a.uy, a.vx, a.vy, k};
  slice(canvas, b, 0, 112, 31, 31, rgb(16, 92, 52, fade));            // body
  slice(canvas, b, 112, 142, 31, 11, rgb(16, 92, 52, fade));          // shoulder
  slice(canvas, b, 142, 186, 11, 11, rgb(16, 92, 52, fade));          // neck
  slice(canvas, b, 6, 106, -20, -14, rgb(90, 200, 130, fade * 0.7f));  // shine down one side
  slice(canvas, b, 26, 80, 31, 31, rgb(245, 232, 200, fade));         // label
  slice(canvas, b, 46, 60, 31, 31, rgb(200, 30, 60, fade));           // its red band
  slice(canvas, b, 130, 190, 13, 13, rgb(230, 180, 60, fade));        // gold foil
  slice(canvas, b, 186, 192, 14, 14, rgb(255, 214, 100, fade));       // the lip

  const float pop = 1.0f;  // seconds in
  const int mouthX = b.x(194, 0), mouthY = b.y(194, 0);
  if (t < pop) {
    slice(canvas, b, 192, 208, 9, 10, rgb(205, 160, 105, fade));  // the cork, still in
    return;
  }
  const float since = t - pop;

  // The cork flies up and off to the right, turning.
  if (since < 1.6f) {
    const float fx = mouthX + (a.ux * 320.0f * since + 70.0f * since) * s;
    const float fy = mouthY + (a.uy * 320.0f * since + 260.0f * since * since) * s;
    const float turn = lean + since * 14.0f;
    const Axis cork{fx, fy, std::cos(turn), std::sin(turn), -std::sin(turn), std::cos(turn), k};
    slice(canvas, cork, -8, 8, 9, 10, rgb(205, 160, 105, 1.0f));
  }

  // POP!, with a burst of lines, for a moment.
  if (since < 0.7f) {
    const float v = 1.0f - since / 0.7f;
    const int px = mouthX + static_cast<int>(62 * s), py = mouthY + static_cast<int>(30 * s);  // beside the mouth, inside the circle
    for (int i = 0; i < 10; ++i) {
      const float ang = kTau * i / 10.0f;
      const float r0 = (14.0f + 30.0f * since) * s, r1 = (28.0f + 70.0f * since) * s;
      canvas.drawLine(px + static_cast<int>(r0 * std::cos(ang)), py + static_cast<int>(r0 * std::sin(ang)),
                      px + static_cast<int>(r1 * std::cos(ang)), py + static_cast<int>(r1 * std::sin(ang)),
                      rgb(255, 230, 140, v));
    }
    canvas.setFont(&fonts::FreeSansBold12pt7b);
    canvas.setTextDatum(middle_center);
    canvas.setTextColor(rgb(255, 240, 200, v));
    canvas.drawString("POP!", px, py);
  }

  // Foam spraying out of the mouth: a fountain of golden drops, strongest
  // just after the pop, then a steady fizz.
  constexpr int kDrops = 70;
  for (int i = 0; i < kDrops; ++i) {
    const float period = 1.1f;
    const float born = hash01(i, 7) * period;
    float age = std::fmod(since - born + 10.0f * period, period);
    if (since < born) continue;  // not out yet
    const float strength = since < 1.5f ? 1.0f : 0.55f;
    const float spread = (hash01(i, 8) - 0.5f) * 0.9f;
    const float dirx = a.ux * std::cos(spread) - a.uy * std::sin(spread);
    const float diry = a.ux * std::sin(spread) + a.uy * std::cos(spread);
    const float speed = (140.0f + 160.0f * hash01(i, 9)) * strength;
    const int x = mouthX + static_cast<int>((dirx * speed * age) * s);
    const int y = mouthY + static_cast<int>((diry * speed * age + 240.0f * age * age) * s);
    const float v = (1.0f - age / period);
    const bool white = hash01(i, 10) < 0.4f;
    canvas.fillCircle(x, y, static_cast<int>((1.5f + 2.5f * hash01(i, 11) * (1.0f - age / period)) * s),
                      white ? rgb(255, 250, 235, v) : rgb(255, 205, 90, v));
  }
}
#endif

}  // namespace

void drawWelcome(M5Canvas& canvas, float t, const char* subtitle, const WelcomeLine* lines, int count) {
  const int w = canvas.width();
  const int h = canvas.height();
  const int cx = w / 2;
  const int cy = h / 2;
  const float s = w / 466.0f;  // drawn for the 466 x 466 watch
  const float fade = t < 0.45f ? t / 0.45f : 1.0f;
  canvas.fillScreen(TFT_BLACK);

#ifdef TOTEM_TAP
  drawTap(canvas, t, fade, s);
  // The name, in gold: a warm glow behind it.
  canvas.setTextDatum(middle_center);
  canvas.setTextSize(1);
  canvas.setFont(&fonts::FreeSansBold24pt7b);
  canvas.setTextSize(1.35f * s);
  const float glow = 0.85f + 0.15f * std::sin(t * 5.0f);
  canvas.setTextColor(rgb(255, 120, 40, fade * 0.5f * glow));
  canvas.drawString("TAP", cx + 3, static_cast<int>(296 * s) + 3);
  canvas.setTextColor(rgb(255, 214, 90, fade * glow));
  canvas.drawString("TAP", cx, static_cast<int>(296 * s));
  canvas.setTextSize(1);
  (void)cy;
#else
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
  canvas.drawString("WELCOME TO BOISE", cx, static_cast<int>(112 * s));

  // The gate sign: airport yellow, black letters.
  const int signW = static_cast<int>(212 * s);
  const int signH = static_cast<int>(128 * s);
  const int signX = cx - signW / 2;
  const int signY = static_cast<int>(136 * s);
  canvas.fillRoundRect(signX, signY, signW, signH, static_cast<int>(14 * s), rgb(255, 198, 0, fade));
  canvas.setTextColor(TFT_BLACK);
  canvas.setFont(&fonts::FreeSansBold9pt7b);
  canvas.drawString("GATE", cx, signY + static_cast<int>(20 * s));
  canvas.setFont(&fonts::FreeSansBold24pt7b);
  canvas.setTextSize(2.0f * s);
  canvas.drawString("B14", cx, signY + static_cast<int>(76 * s));
  canvas.setTextSize(1);

  // The name, in neon: a cyan glow behind hot pink.
  const float buzz = 0.85f + 0.15f * std::sin(t * 9.0f) * std::sin(t * 3.7f);
  canvas.setFont(&fonts::FreeSansBold18pt7b);
  canvas.setTextColor(rgb(0, 200, 255, fade * 0.55f * buzz));
  canvas.drawString("PARTY PUCK", cx + 2, static_cast<int>(298 * s) + 2);
  canvas.setTextColor(rgb(255, 50, 170, fade * buzz));
  canvas.drawString("PARTY PUCK", cx, static_cast<int>(298 * s));

#endif

  canvas.setFont(&fonts::FreeSans9pt7b);
  canvas.setTextColor(rgb(150, 150, 160, fade));
  canvas.drawString(subtitle, cx, static_cast<int>(330 * s));

  // What start-up is doing: the last few lines.
  canvas.setFont(&fonts::Font2);
  // Update 61: four lines (was three), as on the Kids Puck, so "Last
  // restart" and "Last time" stay up longer.
  const int first = count > 4 ? count - 4 : 0;
  for (int i = first; i < count; ++i) {
    canvas.setTextColor(lines[i].colour);
    canvas.drawString(lines[i].text, cx, static_cast<int>((350 + 18 * (i - first)) * s));
  }
}

}  // namespace os
