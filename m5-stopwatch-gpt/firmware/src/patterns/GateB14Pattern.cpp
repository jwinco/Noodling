#include "patterns/GateB14Pattern.h"

#include <cmath>

#include "fx/color.h"
#include "patterns/easing.h"
#include "patterns/shapes.h"

namespace {

using shapes::kPi;
using shapes::kTwoPi;

// The intro: the plane's approach, then a fade through black to the sign.
constexpr float kApproach = 4.4f;
constexpr float kFadeOut = 0.6f;
constexpr float kFadeIn = 0.8f;

constexpr int kCityLights = 40;
constexpr int kRunwayLights = 10;
constexpr int kSparkles = 36;
constexpr int kBulbsAcross = 9;
constexpr int kBulbsDown = 5;
// The party lights' colours, one set every 16 beats: hues of the three
// lasers and the glow round the letters is the first.
constexpr float kParties[][3] = {
    {0.92f, 0.52f, 0.78f},  // pink, cyan, violet
    {0.06f, 0.92f, 0.58f},  // orange, magenta, aqua
    {0.33f, 0.80f, 0.97f},  // green, violet, red
    {0.62f, 0.14f, 0.88f},  // blue, gold, magenta
};
constexpr int kPartyCount = sizeof(kParties) / sizeof(kParties[0]);

float scatter(int i, float salt) {
  const float v = std::sin(static_cast<float>(i) * 12.9898f + salt * 78.233f) * 43758.5453f;
  return v - std::floor(v);
}

float clamp01(float v) { return v < 0.0f ? 0.0f : (v > 1.0f ? 1.0f : v); }

uint16_t hsv(float h, float s, float v) { return fx::hsv565(h, s, clamp01(v)); }

}  // namespace

float GateB14Pattern::random01() {
  seed_ = seed_ * 1664525u + 1013904223u;
  return static_cast<float>(seed_ >> 8) * (1.0f / 16777216.0f);
}

void GateB14Pattern::begin(int width, int height) {
  (void)width;
  (void)height;
  beat_.reset();
  since_ = 0.0f;
  hue_ = kParties[0][0];
  chase_ = 0.0f;
  spin_ = 0.0f;
  for (Confetti& c : confetti_) c.live = false;
  nextConfetti_ = 0;
}

void GateB14Pattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  beat_.update(frame.dt, frame.audio);
  since_ += frame.dt;

  if (since_ < kApproach + kFadeOut) {
    const float fade = since_ < kApproach ? 1.0f : 1.0f - easing::fade(since_ - kApproach, kFadeOut);
    drawLanding(canvas, since_, fade, frame.galleryVariant);
    return;
  }
  drawParty(canvas, frame, easing::fade(since_ - kApproach - kFadeOut, kFadeIn));
}

void GateB14Pattern::drawLanding(M5Canvas& canvas, float t, float fade, bool enhanced) {
  const int w = canvas.width();
  const int h = canvas.height();
  const float cx = w * 0.5f;
  const float cy = h * 0.5f;
  const float R = cx < cy ? cx : cy;
  const float horizon = cy + R * 0.10f;

  // Dusk: deep blue overhead, through violet and rose to orange at the
  // horizon.
  canvas.fillScreen(TFT_BLACK);
  constexpr int kBands = 16;
  for (int b = 0; b < kBands; ++b) {
    const float u = static_cast<float>(b) / (kBands - 1);  // 0 top, 1 horizon
    const float hue = u < 0.6f ? 0.66f + (0.86f - 0.66f) * (u / 0.6f) : 0.86f + (1.06f - 0.86f) * ((u - 0.6f) / 0.4f);
    const float y0 = horizon * b / kBands;
    const float y1 = horizon * (b + 1) / kBands;
    const int inset = enhanced ? static_cast<int>(R * (.14f + .55f * (1.f - u) * (1.f - u))) : 0;
    canvas.fillRect(inset, static_cast<int>(y0), w - 2 * inset, static_cast<int>(y1 - y0) + 1,
                    hsv(hue, 0.75f, (0.30f + 0.55f * u) * fade));
  }
  canvas.fillSmoothCircle(cx + R * 0.30f, horizon - R * 0.02f, R * 0.13f, hsv(0.09f, 0.65f, fade));

  // The Boise foothills, rolling across the horizon.
  for (int x = 0; x < w; x += 2) {
    const float top = horizon - R * (0.07f + 0.05f * std::sin(x * 0.011f + 1.0f) +
                                     0.035f * std::sin(x * 0.029f + 2.0f) + 0.015f * std::sin(x * 0.07f));
    canvas.fillRect(x, static_cast<int>(top), 2, static_cast<int>(horizon - top) + 1, hsv(0.74f, 0.55f, 0.22f * fade));
  }
  if (!enhanced) {
    canvas.fillRect(0, static_cast<int>(horizon), w, h - static_cast<int>(horizon), hsv(.70f, .5f, .11f * fade));
  }

  // City lights twinkling in the valley.
  for (int i = 0; i < kCityLights; ++i) {
    const float x = cx + (scatter(i, 1.0f) * 2.0f - 1.0f) * R;
    const float y = horizon + R * 0.015f + scatter(i, 2.0f) * R * 0.09f;
    const float tw = 0.6f + 0.4f * std::sin(t * (2.0f + 3.0f * scatter(i, 3.0f)) + 6.0f * scatter(i, 4.0f));
    canvas.fillSmoothCircle(x, y, 1.0f + scatter(i, 5.0f), hsv(0.10f + 0.05f * scatter(i, 6.0f), 0.6f, tw * fade));
  }

  // The runway, running from the horizon to our feet, its lights streaming
  // past.
  const float far = R * 0.02f, near = R * 0.60f;
  canvas.fillTriangle(static_cast<int>(cx - far), static_cast<int>(horizon), static_cast<int>(cx + far),
                      static_cast<int>(horizon), static_cast<int>(cx + near), h, hsv(0.66f, 0.15f, 0.22f * fade));
  canvas.fillTriangle(static_cast<int>(cx - far), static_cast<int>(horizon), static_cast<int>(cx + near), h,
                      static_cast<int>(cx - near), h, hsv(0.66f, 0.15f, 0.22f * fade));
  for (int j = 0; j < kRunwayLights; ++j) {
    float d = static_cast<float>(j) / kRunwayLights + t * 0.35f;
    d -= std::floor(d);
    const float y = horizon + d * d * (h - horizon);
    const float half = far + (near - far) * d * d;
    const float size = 0.8f + 3.0f * d * d;
    canvas.fillSmoothCircle(cx - half, y, size, hsv(0.12f, 0.3f, fade));
    canvas.fillSmoothCircle(cx + half, y, size, hsv(0.12f, 0.3f, fade));
    canvas.fillRect(static_cast<int>(cx - size * 0.5f), static_cast<int>(y), static_cast<int>(size) + 1,
                    static_cast<int>(size * 3.0f) + 1, hsv(0.0f, 0.0f, 0.8f * fade));
  }

  // The plane, seen head on, growing as it comes in and touches down.
  const float p = clamp01(t / kApproach);
  const float S = R * (0.05f + 1.15f * std::pow(p, 2.3f));  // half its wingspan
  const float x = cx - R * 0.12f * (1.0f - p);
  const float y = horizon - R * 0.32f + R * 0.62f * std::pow(p, 1.6f);
  const uint16_t body = hsv(0.6f, 0.06f, 0.80f * fade);
  const uint16_t grey = hsv(0.6f, 0.08f, 0.55f * fade);
  const float line = S * 0.05f > 1.5f ? S * 0.05f : 1.5f;
  canvas.drawWideLine(x, y - S * 0.08f, x, y - S * 0.45f, line, body);                         // tail fin
  canvas.drawWideLine(x - S * 0.33f, y - S * 0.37f, x + S * 0.33f, y - S * 0.37f, line * 0.6f, grey);  // tailplane
  canvas.drawWideLine(x - S, y - S * 0.05f, x, y + S * 0.04f, line, body);                     // wings
  canvas.drawWideLine(x, y + S * 0.04f, x + S, y - S * 0.05f, line, body);
  for (int side = -1; side <= 1; side += 2) {
    canvas.fillSmoothCircle(x + side * S * 0.42f, y + S * 0.08f, S * 0.075f, grey);  // engines
    canvas.fillSmoothCircle(x + side * S * 0.42f, y + S * 0.08f, S * 0.045f, hsv(0.6f, 0.2f, 0.15f * fade));
  }
  if (p > 0.35f) {  // the wheels come down
    canvas.drawWideLine(x, y + S * 0.12f, x, y + S * 0.30f, line * 0.5f, grey);
    for (int side = -1; side <= 1; side += 2) {
      canvas.drawWideLine(x + side * S * 0.2f, y + S * 0.05f, x + side * S * 0.2f, y + S * 0.27f, line * 0.5f, grey);
    }
  }
  canvas.fillSmoothCircle(x, y, S * 0.15f, body);                                            // the fuselage
  canvas.fillSmoothCircle(x, y - S * 0.035f, S * 0.07f, hsv(0.6f, 0.5f, 0.25f * fade));     // the windscreen
  // Landing lights blazing, red and green at the wingtips, a white strobe.
  for (int side = -1; side <= 1; side += 2) {
    canvas.fillSmoothCircle(x + side * S * 0.22f, y + S * 0.02f, S * 0.10f + 3.0f, hsv(0.12f, 0.25f, 0.35f * fade));
    canvas.fillSmoothCircle(x + side * S * 0.22f, y + S * 0.02f, S * 0.035f + 1.5f, hsv(0.0f, 0.0f, fade));
    canvas.fillSmoothCircle(x + side * S, y - S * 0.05f, S * 0.025f + 1.5f, side < 0 ? hsv(0.0f, 1.0f, fade) : hsv(0.35f, 1.0f, fade));
  }
  if (std::fmod(t, 1.0f) < 0.08f) {
    canvas.fillSmoothCircle(x - S, y - S * 0.05f, S * 0.05f + 2.5f, hsv(0.0f, 0.0f, fade));
    canvas.fillSmoothCircle(x + S, y - S * 0.05f, S * 0.05f + 2.5f, hsv(0.0f, 0.0f, fade));
  }

  // The welcome.
  const float words = easing::fade(t - 0.5f, 1.0f) * fade;
  if (words > 0.0f) {
    canvas.setTextDatum(textdatum_t::middle_center);
    canvas.setTextSize(1);
    canvas.setFont(&fonts::FreeSansBold9pt7b);
    canvas.setTextColor(hsv(0.12f, 0.3f, words));
    canvas.drawString("WELCOME TO", cx, cy - R * 0.70f);
    canvas.setFont(&fonts::FreeSansBold18pt7b);
    canvas.setTextColor(hsv(0.0f, 0.0f, words));
    canvas.drawString("BOISE", cx, cy - R * 0.55f);
  }
}

void GateB14Pattern::drawParty(M5Canvas& canvas, const FrameInfo& frame, float fade) {
  const bool enhanced = frame.galleryVariant;
  const float pulse = beat_.pulse() * (enhanced && frame.gentleEffects ? .34f : 1.f);
  const float t = frame.timeMs * 0.001f;
  const float* party = kParties[(beat_.count() / 16) % kPartyCount];
  easing::towardHue(hue_, party[0], frame.dt, 0.8f);
  const float shift = hue_ - party[0];  // the other lights ease along with it
  chase_ += frame.dt * 5.0f;            // steady chase; the beat flashes them all
  spin_ += frame.dt * 0.3f;

  const int w = canvas.width();
  const int h = canvas.height();
  const float cx = w * 0.5f;
  const float cy = h * 0.5f;
  const float R = cx < cy ? cx : cy;

  canvas.fillScreen(enhanced ? TFT_BLACK : hsv(.70f, .8f, .10f * fade));

  // Lasers sweeping up from the floor on both sides.
  for (int j = 0; j < 6; ++j) {
    const int side = j < 3 ? -1 : 1;
    const float swing = 0.25f + 0.30f * (0.5f + 0.5f * std::sin(t * 0.8f + j * 1.7f));
    const float a = -kPi * 0.5f - side * swing;
    const float x0 = cx + side * R * 0.45f, y0 = cy + R * 0.95f;
    canvas.drawWideLine(x0, y0, x0 + 2.2f * R * std::cos(a), y0 + 2.2f * R * std::sin(a), 2.0f + 3.0f * pulse,
                        hsv(party[j % 3] + shift, 0.8f, (0.35f + 0.5f * pulse) * fade));
  }

  // Mirror-ball sparkles turning round the room.
  for (int i = 0; i < kSparkles; ++i) {
    const float a = spin_ + kTwoPi * scatter(i, 1.0f);
    const float d = R * (0.30f + 0.65f * scatter(i, 2.0f));
    const float tw = 0.5f + 0.5f * std::sin(t * (2.0f + 2.0f * scatter(i, 3.0f)) + 6.0f * scatter(i, 4.0f));
    canvas.fillSmoothCircle(cx + d * std::cos(a), cy + d * std::sin(a), 1.2f + 1.3f * scatter(i, 5.0f),
                            hsv(party[i % 3] + shift, 0.3f, (0.25f + 0.35f * tw + 0.4f * beat_.high()) * fade));
  }

  // The gate sign: a steel frame, a dark panel, and marquee bulbs round it.
  const float halfW = R * 0.62f, halfH = R * 0.38f;
  const float top = cy - halfH, left = cx - halfW;
  canvas.fillRoundRect(static_cast<int>(left - 8), static_cast<int>(top - 8), static_cast<int>(2 * halfW + 16),
                       static_cast<int>(2 * halfH + 16), 14, hsv(0.6f, 0.1f, 0.40f * fade));
  canvas.fillRoundRect(static_cast<int>(left), static_cast<int>(top), static_cast<int>(2 * halfW),
                       static_cast<int>(2 * halfH), 8, hsv(0.62f, 0.4f, 0.08f * fade));
  const int bulbs = 2 * (kBulbsAcross + kBulbsDown);
  for (int b = 0; b < bulbs; ++b) {
    float bx, by;
    if (b < kBulbsAcross) {
      bx = left + 2 * halfW * (b + 0.5f) / kBulbsAcross, by = top - 4;
    } else if (b < kBulbsAcross + kBulbsDown) {
      bx = left + 2 * halfW + 4, by = top + 2 * halfH * (b - kBulbsAcross + 0.5f) / kBulbsDown;
    } else if (b < 2 * kBulbsAcross + kBulbsDown) {
      bx = left + 2 * halfW * (1.0f - (b - kBulbsAcross - kBulbsDown + 0.5f) / kBulbsAcross), by = top + 2 * halfH + 4;
    } else {
      bx = left - 4, by = top + 2 * halfH * (1.0f - (b - 2 * kBulbsAcross - kBulbsDown + 0.5f) / kBulbsDown);
    }
    float behind = chase_ - b;
    behind -= std::floor(behind / bulbs) * bulbs;  // 0 at the head of the chase
    const float lit = behind < 4.0f ? 1.0f - behind / 4.0f : 0.0f;
    const float glow = lit > pulse ? lit : pulse;
    if (enhanced) canvas.fillSmoothCircle(bx, by, 6.f, hsv(.11f, .81f, (.10f + .12f * glow) * fade));
    canvas.fillSmoothCircle(bx, by, 3.5f, hsv(0.12f, 0.45f, (0.30f + 0.70f * glow) * fade));
  }

  // GATE, an arrow, the big glowing B14, and the boarding call.
  canvas.setTextSize(1);
  canvas.setTextDatum(textdatum_t::top_left);
  canvas.setFont(&fonts::FreeSansBold12pt7b);
  canvas.setTextColor(hsv(0.14f, 0.95f, fade));
  canvas.drawString("GATE", static_cast<int>(left + 12), static_cast<int>(top + 10));
  const float ax = left + 2 * halfW - 22, ay = top + 22;
  canvas.fillTriangle(static_cast<int>(ax + 12), static_cast<int>(ay), static_cast<int>(ax - 4), static_cast<int>(ay - 11),
                      static_cast<int>(ax - 4), static_cast<int>(ay + 11), hsv(0.14f, 0.95f, fade));
  canvas.fillRect(static_cast<int>(ax - 22), static_cast<int>(ay - 4), 20, 9, hsv(0.14f, 0.95f, fade));

  canvas.setTextDatum(textdatum_t::middle_center);
  canvas.setFont(&fonts::FreeSansBold24pt7b);
  canvas.setTextSize(1.9f + 0.12f * pulse);
  const int tx = static_cast<int>(cx), ty = static_cast<int>(cy + R * 0.04f);
  canvas.setTextColor(hsv(hue_, 0.85f, (0.45f + 0.55f * pulse) * fade));
  for (int dx = -3; dx <= 3; dx += 3) {
    for (int dy = -3; dy <= 3; dy += 3) {
      if (dx != 0 || dy != 0) canvas.drawString("B14", tx + dx, ty + dy);
    }
  }
  canvas.setTextColor(hsv(hue_, 0.08f, (0.85f + 0.15f * pulse) * fade));
  canvas.drawString("B14", tx, ty);

  canvas.setTextSize(1);
  canvas.setFont(&fonts::FreeSansBold9pt7b);
  canvas.setTextColor(hsv(0.14f, 0.95f, fade));
  canvas.drawString("NOW BOARDING: PARTY", static_cast<int>(cx), static_cast<int>(top + 2 * halfH - 18));

  // Confetti thrown on every beat, drifting down over everything.
  if (beat_.beat()) {
    for (int k = 0; k < 8; ++k) {
      Confetti& c = confetti_[nextConfetti_];
      nextConfetti_ = (nextConfetti_ + 1) % kConfetti;
      c.x = cx + (random01() * 2.0f - 1.0f) * R * 0.85f;
      c.y = cy - R * (0.9f + 0.2f * random01());
      c.vy = R * (0.25f + 0.25f * random01());
      c.sway = random01() * kTwoPi;
      c.hue = party[k % 3];
      c.live = true;
    }
  }
  for (Confetti& c : confetti_) {
    if (!c.live) continue;
    c.y += c.vy * frame.dt;
    c.sway += frame.dt * 3.0f;
    if (c.y > cy + R) {
      c.live = false;
      continue;
    }
    const float x = c.x + std::sin(c.sway) * R * 0.04f;
    const int flat = std::cos(c.sway * 1.3f) > 0.0f ? 6 : 3;  // tumbling
    canvas.fillRect(static_cast<int>(x), static_cast<int>(c.y), flat, 6, hsv(c.hue + shift, 0.75f, fade));
  }
}
