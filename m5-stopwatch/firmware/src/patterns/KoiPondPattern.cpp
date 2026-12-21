#include "patterns/KoiPondPattern.h"

#include <cmath>

#include "patterns/fastdraw.h"
#include "patterns/glow.h"

namespace {
constexpr float kPond = 0.93f;  // the pond's radius, of the screen's
constexpr float kRippleLife = 2.6f;

// Each koi's markings from head to tail: 0 white, 1 red-orange, 2 gold,
// 3 ink (drawn as a deep blue so it shows on black), 4 pale blue.
constexpr uint8_t kMarkings[fx::kKoiCount][fx::kKoiSpine] = {
    {1, 0, 1, 1, 0, 0, 1, 0, 0, 0},  // red and white
    {2, 2, 2, 2, 2, 2, 2, 2, 2, 2},  // all gold
    {3, 1, 0, 3, 1, 1, 0, 3, 0, 0},  // ink, red and white
    {4, 4, 1, 4, 4, 4, 1, 4, 4, 4},  // pale blue with orange
};
// Body half-widths along the spine, of the koi's length.
constexpr float kWidth[fx::kKoiSpine] = {0.085f, 0.11f, 0.12f, 0.115f, 0.10f, 0.085f, 0.065f, 0.048f, 0.034f, 0.024f};

glow::Col marking(int m, float lift) {
  switch (m) {
    case 0: return glow::hsv(0.08f, 0.06f, 0.82f + lift);
    case 1: return glow::hsv(0.03f, 0.92f, 0.85f + lift);
    case 2: return glow::hsv(0.10f, 0.85f, 0.92f + lift);
    case 3: return glow::hsv(0.62f, 0.65f, 0.38f + lift);
    default: return glow::hsv(0.56f, 0.30f, 0.80f + lift);
  }
}
}  // namespace

uint32_t KoiPondPattern::rand() {
  seed_ ^= seed_ << 13;
  seed_ ^= seed_ >> 17;
  seed_ ^= seed_ << 5;
  return seed_;
}

void KoiPondPattern::begin(int width, int height) {
  (void)width;
  (void)height;
  beat_.reset();
  fx::pondBegin(pond_, rand() | 1u);
  for (Ripple& p : ripples_) p.alive = false;
  flick_ = 0.0f;
  touchRipple_ = 0.0f;
}

void KoiPondPattern::addRipple(float x, float y) {
  Ripple* oldest = &ripples_[0];
  for (Ripple& p : ripples_) {
    if (!p.alive) {
      oldest = &p;
      break;
    }
    if (p.age > oldest->age) oldest = &p;
  }
  *oldest = Ripple{x, y, 0.0f, true};
}

void KoiPondPattern::drawKoi(M5Canvas& canvas, const fx::Koi& koi, int which, float cx, float cy, float r) {
  const float rp = r * kPond;
  const float len = fx::kKoiLength * rp;
  const float lift = 0.15f * beat_.pulse();
  // The body sways from side to side behind the head; a kick flicks it harder.
  float sx[fx::kKoiSpine], sy[fx::kKoiSpine];
  for (int s = 0; s < fx::kKoiSpine; ++s) {
    const int a = s > 0 ? s - 1 : 0, b = s > 0 ? s : 1;
    float nx = -(koi.y[b] - koi.y[a]), ny = koi.x[b] - koi.x[a];
    const float n = std::sqrt(nx * nx + ny * ny);
    if (n > 1e-6f) {
      nx /= n;
      ny /= n;
    }
    const float along = s / static_cast<float>(fx::kKoiSpine - 1);
    const float sway = std::sin(6.2832f * (koi.swim - along * 0.8f)) * along * along * (0.035f + 0.05f * flick_);
    sx[s] = cx + (koi.x[s] + nx * sway) * rp;
    sy[s] = cy + (koi.y[s] + ny * sway) * rp;
  }
  // Tail fin: two soft lobes fanning out behind the last point.
  const float tx = sx[fx::kKoiSpine - 1] - sx[fx::kKoiSpine - 2];
  const float ty = sy[fx::kKoiSpine - 1] - sy[fx::kKoiSpine - 2];
  const float tl = std::sqrt(tx * tx + ty * ty) + 1e-6f;
  const float ux = tx / tl, uy = ty / tl;
  const float spread = 0.55f + 0.25f * std::sin(6.2832f * koi.swim) + 0.25f * flick_;
  const uint16_t fin = glow::to565(glow::scale(marking(kMarkings[which][fx::kKoiSpine - 1], lift), 0.55f));
  for (int side = -1; side <= 1; side += 2) {
    const float ax = ux * std::cos(spread * side) - uy * std::sin(spread * side);
    const float ay = ux * std::sin(spread * side) + uy * std::cos(spread * side);
    fastdraw::wedgeLine(canvas, sx[fx::kKoiSpine - 1], sy[fx::kKoiSpine - 1], sx[fx::kKoiSpine - 1] + ax * len * 0.26f,
                        sy[fx::kKoiSpine - 1] + ay * len * 0.26f, len * 0.03f, len * 0.07f, fin);
  }
  // Pectoral fins at the shoulders.
  {
    const float hx = sx[1] - sx[2], hy = sy[1] - sy[2];
    const float hl = std::sqrt(hx * hx + hy * hy) + 1e-6f;
    const float fx0 = hx / hl, fy0 = hy / hl;
    const float beat = 0.35f * std::sin(6.2832f * koi.swim * 2.0f);
    for (int side = -1; side <= 1; side += 2) {
      const float a = side * (2.2f + beat);
      const float dx = fx0 * std::cos(a) - fy0 * std::sin(a), dy = fx0 * std::sin(a) + fy0 * std::cos(a);
      fastdraw::wedgeLine(canvas, sx[2], sy[2], sx[2] + dx * len * 0.2f, sy[2] + dy * len * 0.2f, len * 0.05f,
                          len * 0.02f, fin);
    }
  }
  // The body, tail end first so the head sits on top.
  for (int s = fx::kKoiSpine - 1; s > 0; --s) {
    const uint16_t c = glow::to565(marking(kMarkings[which][s], lift));
    fastdraw::wedgeLine(canvas, sx[s], sy[s], sx[s - 1], sy[s - 1], kWidth[s] * len, kWidth[s - 1] * len, c);
  }
  fastdraw::circle(canvas, sx[0], sy[0], kWidth[0] * len, glow::to565(marking(kMarkings[which][0], lift)));
  // Eyes.
  const float hx = sx[0] - sx[1], hy = sy[0] - sy[1];
  const float hl = std::sqrt(hx * hx + hy * hy) + 1e-6f;
  for (int side = -1; side <= 1; side += 2) {
    const float ex = sx[0] - hx / hl * len * 0.01f - hy / hl * side * len * 0.06f;
    const float ey = sy[0] - hy / hl * len * 0.01f + hx / hl * side * len * 0.06f;
    fastdraw::circle(canvas, ex, ey, len * 0.018f, static_cast<uint16_t>(TFT_BLACK));
  }
}

void KoiPondPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  const float dt = frame.dt;
  beat_.update(dt, frame.audio);

  const float cx = canvas.width() * 0.5f;
  const float cy = canvas.height() * 0.5f;
  const float r = (cx < cy ? cx : cy);
  const float rp = r * kPond;

  // The finger, in pond units.
  const bool touching = frame.touch.down;
  const float tx = (frame.touch.x - cx) / rp;
  const float ty = (frame.touch.y - cy) / rp;
  fx::pondUpdate(pond_, dt, touching, tx, ty);

  if (beat_.beat()) {
    const float a = rand01() * 6.2832f;
    const float d = 0.2f + rand01() * 0.6f;
    addRipple(std::cos(a) * d, std::sin(a) * d);
    flick_ = 1.0f;
    if (beat_.count() % 8 == 0) rippleTarget_ += 0.13f;
  }
  touchRipple_ -= dt;
  if (touching && touchRipple_ <= 0.0f) {
    addRipple(tx, ty);
    touchRipple_ = 0.6f;
  }
  // Quiet music still gets the odd ripple, from a fish or a falling leaf.
  if ((rand() % 240) == 0) addRipple(rand01() * 1.2f - 0.6f, rand01() * 1.2f - 0.6f);
  flick_ *= std::exp(-3.0f * dt);
  rippleHue_ += (rippleTarget_ - rippleHue_) * (1.0f - std::exp(-1.0f * dt));

  canvas.fillScreen(TFT_BLACK);
  // The pond's edge, faint.
  canvas.drawCircle(fastdraw::px(cx), fastdraw::px(cy), fastdraw::px(rp + 4), glow::to565(glow::hsv(0.50f, 0.6f, 0.24f)));

  // Ripples: two rings spreading and fading.
  for (Ripple& p : ripples_) {
    if (!p.alive) continue;
    p.age += dt;
    if (p.age > kRippleLife) {
      p.alive = false;
      continue;
    }
    const float fade = 1.0f - p.age / kRippleLife;
    const float px = cx + p.x * rp, py = cy + p.y * rp;
    for (int ring = 0; ring < 2; ++ring) {
      const float rad = (p.age * 0.32f - ring * 0.07f) * rp;
      if (rad < 1.0f) continue;
      const uint16_t c = glow::to565(glow::hsv(rippleHue_, 0.55f, (0.85f - ring * 0.3f) * fade));
      canvas.drawCircle(fastdraw::px(px), fastdraw::px(py), fastdraw::px(rad), c);
    }
  }

  // The koi swim under the lily pads.
  for (int i = 0; i < fx::kKoiCount; ++i) drawKoi(canvas, pond_.koi[i], i, cx, cy, r);

  // Three lily pads, still, each with its notch.
  static constexpr float kPads[3][3] = {{-0.48f, -0.42f, 0.17f}, {0.52f, 0.30f, 0.14f}, {-0.22f, 0.58f, 0.11f}};
  const uint16_t pad = glow::to565(glow::hsv(0.40f, 0.75f, 0.42f + 0.1f * beat_.pulse()));
  const uint16_t vein = glow::to565(glow::hsv(0.40f, 0.6f, 0.62f));
  for (int i = 0; i < 3; ++i) {
    const float px = cx + kPads[i][0] * rp, py = cy + kPads[i][1] * rp, pr = kPads[i][2] * rp;
    fastdraw::circle(canvas, px, py, pr, pad);
    const float a = 0.8f + i * 2.1f;
    canvas.fillTriangle(fastdraw::px(px), fastdraw::px(py), fastdraw::px(px + std::cos(a - 0.25f) * pr * 1.05f),
                        fastdraw::px(py + std::sin(a - 0.25f) * pr * 1.05f), fastdraw::px(px + std::cos(a + 0.25f) * pr * 1.05f),
                        fastdraw::px(py + std::sin(a + 0.25f) * pr * 1.05f), TFT_BLACK);
    for (int v = 1; v < 6; ++v) {
      const float va = a + v * 6.2832f / 6.0f;
      canvas.drawLine(fastdraw::px(px), fastdraw::px(py), fastdraw::px(px + std::cos(va) * pr * 0.8f),
                      fastdraw::px(py + std::sin(va) * pr * 0.8f), vein);
    }
  }
}
