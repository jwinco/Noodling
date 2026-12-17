#include "patterns/FireflyJarPattern.h"

#include <cmath>

#include "patterns/fastdraw.h"
#include "patterns/glow.h"

namespace {
// Firefly colours, stepped through every 16 kicks: warm gold, lime, ice
// blue, pink. Always drawn bright: dim yellows and greens go muddy.
constexpr float kHues[] = {0.13f, 0.22f, 0.53f, 0.92f};
constexpr int kHueCount = sizeof(kHues) / sizeof(kHues[0]);

// Shortest way round the colour wheel from a to b.
float hueStep(float a, float b) {
  float d = b - a;
  d -= std::floor(d + 0.5f);
  return d;
}
}  // namespace

void FireflyJarPattern::begin(int width, int height) {
  (void)width;
  (void)height;
  beat_.reset();
  shake_.reset();
  seed_ = seed_ * 1664525u + 1013904223u;
  fx::jarBegin(jar_, seed_ | 1u);
  colour_ = 0;
  hue_ = hueTarget_ = kHues[0];
}

void FireflyJarPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  const float dt = frame.dt;
  beat_.update(dt, frame.audio);
  const float shake = shake_.update(dt, frame.gravity);
  // Flashes fall on every other kick, so they read as a slow, big pulse.
  const bool flash = beat_.beat() && beat_.count() % 2 == 0;
  const float rate = beat_.interval() > 0.2f ? 0.5f / beat_.interval() : 0.0f;
  fx::jarUpdate(jar_, dt, flash, rate, shake);
  if (beat_.beat() && beat_.count() % 16 == 0) {
    colour_ = (colour_ + 1) % kHueCount;
    hueTarget_ = kHues[colour_];
  }
  hue_ += hueStep(hue_, hueTarget_) * (1.0f - std::exp(-1.2f * dt));

  const float cx = canvas.width() * 0.5f;
  const float cy = canvas.height() * 0.5f;
  const float r = (cx < cy ? cx : cy) * 0.94f;
  canvas.fillScreen(TFT_BLACK);

  // How lit the jar is: the sum of the flashes, so a jar flashing together
  // lights the glass.
  float total = 0.0f;
  for (const fx::Firefly& f : jar_.flies) total += f.glow;
  total /= fx::kJarFlies;

  // The jar: body, shoulders, neck and lid, as glowing glass edges.
  const float bodyW = r * 0.56f, bodyTop = cy - r * 0.42f, bodyBottom = cy + r * 0.72f;
  const float neckW = r * 0.40f, neckTop = bodyTop - r * 0.16f, lidTop = neckTop - r * 0.16f;
  const float corner = r * 0.14f;
  const uint16_t glass = glow::to565(glow::hsv(0.56f, 0.30f, 0.30f + 0.35f * total));
  const uint16_t rim = glow::to565(glow::hsv(0.07f, 0.55f, 0.62f + 0.25f * total));
  const float edge = 3.0f;
  fastdraw::wideLine(canvas, cx - bodyW, bodyTop + corner, cx - bodyW, bodyBottom - corner, edge, glass);
  fastdraw::wideLine(canvas, cx + bodyW, bodyTop + corner, cx + bodyW, bodyBottom - corner, edge, glass);
  fastdraw::wideLine(canvas, cx - bodyW + corner, bodyBottom, cx + bodyW - corner, bodyBottom, edge, glass);
  // Rounded bottom corners and sloping shoulders, a few straight pieces each.
  for (int side = -1; side <= 1; side += 2) {
    const float ox = cx + side * (bodyW - corner);
    const float oy = bodyBottom - corner;
    float px = ox + side * corner, py = oy;
    for (int i = 1; i <= 4; ++i) {
      const float a = 1.5708f * i / 4.0f;
      const float nx = ox + side * corner * std::cos(a), ny = oy + corner * std::sin(a);
      fastdraw::wideLine(canvas, px, py, nx, ny, edge, glass);
      px = nx;
      py = ny;
    }
    fastdraw::wideLine(canvas, cx + side * bodyW, bodyTop + corner, cx + side * neckW, bodyTop, edge, glass);
    fastdraw::wideLine(canvas, cx + side * neckW, bodyTop, cx + side * neckW, neckTop, edge, glass);
  }
  // The lid: a band with screw threads.
  canvas.fillRect(fastdraw::px(cx - neckW - 6), fastdraw::px(lidTop), fastdraw::px(2 * neckW + 12),
                  fastdraw::px(neckTop - lidTop), rim);
  const uint16_t thread = glow::to565(glow::hsv(0.06f, 0.6f, 0.32f + 0.1f * total));
  for (int i = 1; i < 4; ++i) {
    const float ty = lidTop + (neckTop - lidTop) * i / 4.0f;
    canvas.drawFastHLine(fastdraw::px(cx - neckW - 6), fastdraw::px(ty), fastdraw::px(2 * neckW + 12), thread);
  }
  // A highlight down the glass, brighter while the jar flashes.
  const uint16_t shine = glow::to565(glow::hsv(0.56f, 0.15f, 0.25f + 0.55f * total));
  fastdraw::wideLine(canvas, cx - bodyW + r * 0.09f, bodyTop + corner + r * 0.06f, cx - bodyW + r * 0.09f,
                     cy + r * 0.25f, 2.0f, shine);

  // The fireflies: an ember always, a halo when they flash.
  const float spanX = (bodyW - r * 0.08f) / fx::kJarHalfWidth;
  const float midY = (bodyTop + bodyBottom) * 0.5f;
  const float spanY = ((bodyBottom - bodyTop) * 0.5f - r * 0.08f) / fx::kJarHalfHeight;
  for (int i = 0; i < fx::kJarFlies; ++i) {
    const fx::Firefly& f = jar_.flies[i];
    const float x = cx + f.x * spanX;
    const float y = midY + f.y * spanY;
    const float g = f.glow;
    const float h = hue_ + (i % 3 - 1) * 0.015f;
    if (g > 0.08f) {
      fastdraw::circle(canvas, x, y, r * (0.01f + 0.065f * g * g), glow::to565(glow::hsv(h, 0.8f, 0.6f * g)));
      fastdraw::circle(canvas, x, y, r * (0.008f + 0.04f * g * g), glow::to565(glow::hsv(h, 0.6f, 0.75f + 0.25f * g)));
    }
    fastdraw::circle(canvas, x, y, r * 0.014f + 2.0f * g, glow::to565(glow::hsv(h, 0.55f - 0.4f * g, 0.45f + 0.55f * g)));
  }
}
