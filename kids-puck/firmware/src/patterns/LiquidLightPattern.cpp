#include "patterns/LiquidLightPattern.h"

#include <cmath>

#include "patterns/fastdraw.h"
#include "patterns/glow.h"

namespace {
constexpr float kLevel = 0.06f;      // the surface sits this far above the middle (just over half full)
constexpr float kHueDrift = 0.006f;  // steady colour drift, turns a second
constexpr int kDepthSteps = 64;      // the colour table down through the liquid
}  // namespace

// A sine from the table (kept in the pattern, which lives in PSRAM, to spare
// internal RAM): `turns` of a full circle.
float LiquidLightPattern::fastSin(float turns) const {
  turns -= std::floor(turns);
  return sin_[static_cast<int>(turns * kSinSteps) & (kSinSteps - 1)];
}

uint32_t LiquidLightPattern::rand() {
  seed_ ^= seed_ << 13;
  seed_ ^= seed_ >> 17;
  seed_ ^= seed_ << 5;
  return seed_;
}

void LiquidLightPattern::begin(int width, int height) {
  (void)width;
  (void)height;
  if (!sinReady_) {
    for (int i = 0; i < kSinSteps; ++i) sin_[i] = std::sin(6.28318530718f * i / kSinSteps);
    sinReady_ = true;
  }
  beat_.reset();
  shake_.reset();
  started_ = false;
  hue_ = hueTarget_ = 0.55f;
  flash_ = 0.0f;
  time_ = 0.0f;
  for (Bubble& b : bubbles_) b.alive = false;
}

void LiquidLightPattern::spawnBubbles(int count) {
  for (Bubble& b : bubbles_) {
    if (count <= 0) break;
    if (b.alive) continue;
    b.alive = true;
    b.u = rand01() * 1.4f - 0.7f;
    b.depth = 0.55f + rand01() * 0.35f;
    b.size = 0.012f + rand01() * 0.022f;
    b.wobble = rand01();
    --count;
  }
}

void LiquidLightPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  const float dt = frame.dt;
  beat_.update(dt, frame.audio);
  const float shake = shake_.update(dt, frame.gravity);
  if (!started_) {
    fx::sloshBegin(slosh_, frame.gravity.x, frame.gravity.y);
    started_ = true;
  }
  fx::sloshUpdate(slosh_, dt, frame.gravity.x, frame.gravity.y);
  time_ += dt;

  // The kick: a wave from alternate sides, bubbles, a brighter glow.
  if (beat_.beat()) {
    kickSide_ = -kickSide_;
    fx::sloshKick(slosh_, 0.45f * kickSide_, 0.05f + 0.05f * beat_.bass());
    spawnBubbles(3 + static_cast<int>(beat_.energy() * 4.0f));
    flash_ = 1.0f;
    if (beat_.count() % 8 == 0) hueTarget_ += 0.17f;
  }
  if (shake > 0.8f && (rand() & 7) == 0) {
    fx::sloshKick(slosh_, rand01() * 1.6f - 0.8f, 0.04f * (shake > 2.5f ? 2.5f : shake));
    spawnBubbles(1);
  }
  // Quiet music still keeps a little life in it.
  if ((rand() % 90) == 0) spawnBubbles(1);
  flash_ *= std::exp(-4.0f * dt);
  hue_ += (hueTarget_ - hue_) * (1.0f - std::exp(-1.5f * dt)) + kHueDrift * dt;
  hueTarget_ += kHueDrift * dt;

  canvas.fillScreen(TFT_BLACK);
  auto* buffer = static_cast<uint16_t*>(canvas.getBuffer());
  if (buffer == nullptr) return;
  const glow::Pixels px{buffer, canvas.width(), canvas.height()};
  const float cx = canvas.width() * 0.5f;
  const float cy = canvas.height() * 0.5f;
  const float radius = (cx < cy ? cx : cy) * 0.94f;

  // Colours down through the liquid for this frame: bright at the surface,
  // deepening and shifting hue toward the bottom.
  glow::Col table[kDepthSteps];
  const float lift = 0.12f * flash_ + 0.08f * beat_.energy();
  for (int i = 0; i < kDepthSteps; ++i) {
    const float d = i / static_cast<float>(kDepthSteps - 1);  // 0 surface, 1 two radii down
    const float bright = 0.30f + 0.55f / (1.0f + d * 9.0f) + lift;
    table[i] = glow::hsv(hue_ + d * 0.22f, 0.85f - 0.25f / (1.0f + d * 12.0f), bright);
  }
  const glow::Col surfaceGlow = glow::hsv(hue_ - 0.04f, 0.35f, 1.0f);

  const float sa = std::sin(slosh_.angle);
  const float ca = std::cos(slosh_.angle);
  const float inv = 1.0f / radius;
  const float shimmerT = time_ * 0.35f;
  for (int y = 0; y < canvas.height(); y += 2) {
    const float dy = (y + 1 - cy) * inv;
    if (dy < -1.0f || dy > 1.0f) continue;
    const float half = std::sqrt(1.0f - dy * dy);
    int x0 = static_cast<int>(cx - half * radius) & ~1;
    int x1 = static_cast<int>(cx + half * radius);
    if (x0 < 0) x0 = 0;
    if (x1 > canvas.width() - 1) x1 = canvas.width() - 1;
    for (int x = x0; x <= x1; x += 2) {
      const float dx = (x + 1 - cx) * inv;
      const float depth = dx * sa + dy * ca;  // toward the pull
      const float u = dx * ca - dy * sa;      // across the surface
      const float surface = -kLevel - fx::sloshHeight(slosh_, u);
      const float below = depth - surface;
      if (below < -0.035f) continue;  // air: stays black
      if (below < 0.0f) {
        // Just above the surface: its glow fading into the dark.
        const float a = 1.0f + below / 0.035f;
        px.square(x, y, glow::scale(surfaceGlow, a * a * (0.45f + 0.4f * flash_)));
        continue;
      }
      int i = static_cast<int>(below * 0.5f * (kDepthSteps - 1));
      if (i > kDepthSteps - 1) i = kDepthSteps - 1;
      glow::Col c = table[i];
      // Light wandering through the liquid, strongest near the top.
      const float shimmer = fastSin(u * 2.3f + shimmerT) * fastSin(below * 2.0f - shimmerT * 1.3f);
      c = glow::scale(c, 1.0f + 0.22f * shimmer / (1.0f + below * 3.0f));
      if (below < 0.02f) c = glow::mix(c, surfaceGlow, 1.0f - below / 0.02f);
      px.square(x, y, c);
    }
  }

  // Bubbles rise toward the surface and pop there.
  const uint16_t bubbleEdge = glow::to565(glow::hsv(hue_ + 0.1f, 0.25f, 0.95f));
  for (Bubble& b : bubbles_) {
    if (!b.alive) continue;
    b.depth -= (0.18f + b.size * 4.0f) * dt;
    b.wobble += dt * 1.7f;
    const float u = b.u + 0.02f * fastSin(b.wobble);
    const float surface = -kLevel - fx::sloshHeight(slosh_, u);
    if (b.depth <= surface + b.size) {
      b.alive = false;
      continue;
    }
    const float sx = cx + radius * (u * ca + b.depth * sa);
    const float sy = cy + radius * (-u * sa + b.depth * ca);
    canvas.drawCircle(fastdraw::px(sx), fastdraw::px(sy), fastdraw::px(b.size * radius), bubbleEdge);
    fastdraw::circle(canvas, sx - b.size * radius * 0.35f, sy - b.size * radius * 0.35f, b.size * radius * 0.25f,
                     static_cast<uint16_t>(TFT_WHITE));
  }
}
