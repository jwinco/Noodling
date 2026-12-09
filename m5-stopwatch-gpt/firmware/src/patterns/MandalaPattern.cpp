#include "patterns/MandalaPattern.h"

#include <cmath>

#include "fx/color.h"
#include "patterns/easing.h"
#include "patterns/shapes.h"

namespace {

constexpr float kTwoPi = 6.28318530718f;
// Petals in each ring, changing every eight beats.
constexpr int kPetals[] = {8, 6, 12, 10};
constexpr int kShapes = sizeof(kPetals) / sizeof(kPetals[0]);

// One ring of petals: where they start and end as a share of the radius, how
// wide they are, and which way and how fast the ring turns.
struct Ring {
  float inner, outer, width, turn, hueStep;
};
constexpr Ring kRings[] = {
    {0.30f, 0.98f, 0.55f, 1.0f, 0.00f},
    {0.18f, 0.72f, 0.45f, -1.6f, 0.22f},
    {0.08f, 0.44f, 0.40f, 2.3f, 0.45f},
};

// A kite-shaped petal pointing at `angle`: from `inner` to `outer`, widest
// at 40% of the way along.
void petal(M5Canvas& canvas, float cx, float cy, float angle, float inner, float outer, float halfWidth,
           uint16_t colour) {
  const float c = std::cos(angle);
  const float s = std::sin(angle);
  const float mid = inner + (outer - inner) * 0.4f;
  const int x0 = static_cast<int>(cx + c * inner);
  const int y0 = static_cast<int>(cy + s * inner);
  const int x1 = static_cast<int>(cx + c * outer);
  const int y1 = static_cast<int>(cy + s * outer);
  const int lx = static_cast<int>(cx + c * mid - s * halfWidth);
  const int ly = static_cast<int>(cy + s * mid + c * halfWidth);
  const int rx = static_cast<int>(cx + c * mid + s * halfWidth);
  const int ry = static_cast<int>(cy + s * mid - c * halfWidth);
  canvas.fillTriangle(x0, y0, lx, ly, x1, y1, colour);
  canvas.fillTriangle(x0, y0, rx, ry, x1, y1, colour);
}

}  // namespace

void MandalaPattern::begin(int width, int height) {
  (void)width;
  (void)height;
  beat_.reset();
  spin_ = 0.0f;
  hue_ = 0.0f;
  petals_ = oldPetals_ = kPetals[0];
  since_ = 10.0f;
}

void MandalaPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  beat_.update(frame.dt, frame.audio);
  const bool enhanced = frame.galleryVariant;
  const float pulse = beat_.pulse() * (enhanced && frame.gentleEffects ? .34f : 1.f);
  if (beat_.beat()) hue_ += 0.01f;  // a small nudge each beat (guide 2)
  spin_ += frame.dt * 0.07f;  // a steady turn: the beat swells the petals instead
  spin_ -= std::floor(spin_);
  hue_ += frame.dt * 0.02f;

  const float cx = canvas.width() * 0.5f;
  const float cy = canvas.height() * 0.5f;
  const float radius = (cx < cy ? cx : cy) * 0.97f;
  // Every eight beats the petal count changes: the old petals thin away as
  // the new ones fill out, over about a second.
  const int wanted = kPetals[(beat_.count() / 8) % kShapes];
  if (wanted != petals_) {
    oldPetals_ = petals_;
    petals_ = wanted;
    since_ = 0.0f;
  }
  since_ += frame.dt;
  const float blend = easing::fade(since_, 1.0f);
  const float swell = 0.82f + 0.12f * beat_.bass() + 0.14f * pulse;

  canvas.fillScreen(TFT_BLACK);

  for (const Ring& ring : kRings) {
    for (int set = 0; set < 2; ++set) {
      const int petals = set == 0 ? oldPetals_ : petals_;
      const float share = set == 0 ? 1.0f - blend : blend;
      if (share <= 0.02f) continue;
      const float inner = ring.inner * radius * swell;
      const float outer = ring.outer * radius * swell;
      const float halfWidth = ring.width * (outer - inner) * kTwoPi / petals * 0.5f * share;
      const float base = spin_ * ring.turn * kTwoPi;
      for (int p = 0; p < petals; ++p) {
        const float a = base + kTwoPi * p / petals;
        const float h = hue_ + ring.hueStep + (p % 2) * 0.08f;
        if (enhanced) {
          const float breath = .90f + .10f * std::sin(frame.timeMs * .0011f + p * .61f + ring.turn);
          const float length = (outer - inner) * breath * .89f;
          const float x = cx + inner * std::cos(a), y = cy + inner * std::sin(a);
          const float tinted = .72f + .18f * ring.hueStep + .027f * std::sin(hue_ * kTwoPi);
          shapes::fillPetal(canvas, x, y, a, length, halfWidth * 1.5f,
                            fx::hsv565(tinted, .89f, .28f + .30f * share), 1.05f, .76f);
          shapes::fillPetal(canvas, x, y, a + .056f * breath, length * .85f, halfWidth * .85f,
                            fx::hsv565(tinted - .08f, .55f, .40f + .36f * pulse + .12f * share), .95f, .67f);
          shapes::fillPetal(canvas, x, y, a - .07f * breath, length * .61f, halfWidth * .31f,
                            fx::hsv565(tinted + .11f, .36f, .55f + .32f * pulse), 1.1f, .8f);
          continue;
        }
        // A dark edge, then the petal, then a bright core: a little depth.
        petal(canvas, cx, cy, a, inner, outer, halfWidth, fx::hsv565(h, 1.0f, 0.35f));
        petal(canvas, cx, cy, a, inner, outer * 0.94f, halfWidth * 0.78f, fx::hsv565(h, 0.95f, 0.9f));
        petal(canvas, cx, cy, a, inner, outer * 0.7f, halfWidth * 0.3f,
              fx::hsv565(h + 0.1f, 0.5f - 0.4f * pulse, 1.0f));
      }
    }
  }

  const float eye = radius * (0.07f + 0.06f * pulse);
  canvas.fillSmoothCircle(cx, cy, eye, fx::hsv565(hue_ + 0.5f, 0.9f, 1.0f));
  canvas.fillSmoothCircle(cx, cy, eye * 0.55f, fx::hsv565(hue_, 0.3f, 1.0f));

  // A ring of dots round the edge, flickering with the highs.
  const int dots = 30;
  for (int d = 0; d < dots; ++d) {
    const float a = -spin_ * kTwoPi + kTwoPi * (d + 0.5f) / dots;
    const float r = radius * (enhanced ? .81f : .93f);
    const float size = 1.5f + 4.0f * beat_.high() * (d % 3 == 0 ? 1.0f : 0.5f);
    canvas.fillSmoothCircle(cx + r * std::cos(a), cy + r * std::sin(a), size,
                            fx::hsv565(hue_ + 0.5f + d * 0.01f, 0.6f, 1.0f));
  }
}
