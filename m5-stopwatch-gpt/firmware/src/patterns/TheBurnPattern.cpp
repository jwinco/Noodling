#include "patterns/TheBurnPattern.h"

#ifndef TOTEM_VISUALIZERS_ONLY
#include "patterns/gpt/Artwork.h"
#endif

#include <cmath>

#include "fx/color.h"
#include "patterns/PartyInfo.h"
#include "patterns/easing.h"
#include "patterns/shapes.h"

namespace {

using shapes::kPi;
using shapes::kTwoPi;

constexpr int kStars = 45;
constexpr int kFlames = 13;
constexpr int kEmbers = 40;
constexpr int kBurstSparks = 28;
// Beats for the fire to build from nothing to the climax.
constexpr float kBuildBeats = 48.0f;

// A fixed scatter in 0 to 1, the same every frame, for star and flame places.
float scatter(int i, float salt) {
  const float v = std::sin(static_cast<float>(i) * 12.9898f + salt * 78.233f) * 43758.5453f;
  return v - std::floor(v);
}

// One neon line: a wide dim glow under a thin bright core.
void neon(M5Canvas& canvas, float x0, float y0, float x1, float y1, float width, float hue, float sat,
          float light) {
  canvas.drawWideLine(x0, y0, x1, y1, width * 2.6f, fx::hsv565(hue, sat, 0.30f * light));
  canvas.drawWideLine(x0, y0, x1, y1, width, fx::hsv565(hue, sat * 0.6f, light));
}

}  // namespace

void TheBurnPattern::begin(int width, int height) {
  (void)width;
  (void)height;
  beat_.reset();
  burn_ = 0.15f;
  burnTarget_ = 0.15f;
  sinceBurst_ = 10.0f;
  rise_ = 0.0f;
  burstHue_ = 0.0f;
}

void TheBurnPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  beat_.update(frame.dt, frame.audio);
  const bool gallery = frame.galleryVariant;
  const float pulse = beat_.pulse() * (gallery && frame.gentleEffects ? .34f : 1.f);
  const float t = frame.timeMs * 0.001f;

  // The fire builds a little on every beat. At the top, fireworks burst and
  // it settles back to embers to build again.
  if (beat_.beat()) {
    // On burn night it burns every 16 beats instead. The visualizers-only
    // build has no party info, so it is checked for.
    const bool burnNight = frame.party != nullptr && frame.party->burnNight;
    burnTarget_ += 1.0f / (burnNight ? 16.0f : kBuildBeats);
    if (burnTarget_ >= 1.0f) {
      burnTarget_ = 0.15f;
      sinceBurst_ = 0.0f;
      burstHue_ += 0.37f;
    }
  }
  easing::toward(burn_, burnTarget_, frame.dt, burnTarget_ < burn_ ? 2.5f : 0.4f);
  sinceBurst_ += frame.dt;
  rise_ += frame.dt * 0.18f * (gallery ? 1.f : 1.f + .3f * beat_.energy());
  rise_ -= std::floor(rise_);

  const float cx = canvas.width() * 0.5f;
  const float cy = canvas.height() * 0.5f;
  const float R = cx < cy ? cx : cy;
  const float ground = cy + R * 0.50f;
  const float baseTop = cy + R * 0.24f;

  // Night sky and stars, twinkling with the highs.
  canvas.fillScreen(TFT_BLACK);
  for (int i = 0; i < kStars; ++i) {
    const float x = scatter(i, 1.0f) * 2.0f * R + cx - R;
    const float y = scatter(i, 2.0f) * (ground - cy + R) + cy - R;
    const float tw = 0.5f + 0.5f * std::sin(t * (1.0f + 2.0f * scatter(i, 3.0f)) + 6.0f * scatter(i, 4.0f));
    const float light = 0.25f + 0.35f * tw + 0.4f * beat_.high();
    canvas.fillSmoothCircle(x, y, 0.8f + 0.9f * scatter(i, 5.0f), fx::hsv565(0.6f, 0.2f, light > 1.0f ? 1.0f : light));
  }

  // Fireworks behind the effigy at the climax.
  if (sinceBurst_ < 2.2f) {
    const float age = sinceBurst_ / 2.2f;
    for (int ring = 0; ring < 2; ++ring) {
      const float bx = cx + (ring == 0 ? -0.35f : 0.38f) * R;
      const float by = cy - (ring == 0 ? 0.45f : 0.30f) * R;
      const float spread = R * (0.12f + 0.38f * std::sqrt(age)) * (ring == 0 ? 1.0f : 0.8f);
      for (int k = 0; k < kBurstSparks; ++k) {
        const float a = kTwoPi * k / kBurstSparks;
        canvas.fillSmoothCircle(bx + spread * std::cos(a), by + spread * std::sin(a) + age * age * R * 0.12f,
                                2.4f * (1.0f - age) + 0.6f,
                                fx::hsv565(burstHue_ + ring * 0.3f + k * 0.01f, 0.7f, 1.0f - 0.8f * age));
      }
    }
  }

  const float baseHalf = R * .30f;
#ifndef TOTEM_VISUALIZERS_ONLY
  if (gallery) {
    const auto warm = fx::hsv565(.063f, .91f, .69f);
    const float heat = .07f + .20f * burn_ + .12f * pulse;
    for (int i = 15; i > 0; --i) {
      const float u = i / 15.f;
      canvas.fillEllipse(cx, ground + 2.f, R * .52f * u, R * .11f * u,
                         fx::hsv565(.05f, .95f, (.06f + .13f * burn_) * (1.f - u)));
    }
    gpt::art::draw(canvas, gpt::art::effigy, {cx, cy - R * .095f},
                   {R * .64f, R * 1.06f}, 0.f, warm, heat);
  } else
#endif
  {
    // The playa: a dusky violet floor with a glow where the fire lights it.
    canvas.fillRect(0, static_cast<int>(ground), canvas.width(), canvas.height() - static_cast<int>(ground),
                    fx::hsv565(0.76f, 0.45f, 0.16f));
    // Firelight on the ground, in deep rose: dim orange would look brown.
    canvas.fillEllipse(static_cast<int>(cx), static_cast<int>(ground + R * 0.03f),
                       static_cast<int>(R * (0.45f + 0.3f * burn_)), static_cast<int>(R * 0.14f),
                       fx::hsv565(0.97f, 0.75f, 0.22f + 0.18f * burn_ + 0.08f * pulse));
    canvas.fillRect(0, static_cast<int>(ground), canvas.width(), 2, fx::hsv565(0.06f, 0.6f, 0.45f));

    // The effigy's colour: neon blue, warming to burning orange as the fire grows.
    const float heat = burn_ < 0.5f ? 0.0f : (burn_ - 0.5f) * 2.0f;
    const float manHue = 0.55f + (1.08f - 0.55f) * heat;  // blue round through violet to orange
    const float manLight = 0.75f + 0.25f * pulse;

    // The base: a stepped pyramid outlined in amber neon.
    canvas.fillTriangle(static_cast<int>(cx - baseHalf), static_cast<int>(ground), static_cast<int>(cx + baseHalf),
                        static_cast<int>(ground), static_cast<int>(cx), static_cast<int>(baseTop - R * 0.06f),
                        fx::hsv565(0.72f, 0.5f, 0.12f));
    neon(canvas, cx - baseHalf, ground, cx - baseHalf * 0.35f, baseTop, 2.0f, 0.09f, 0.9f, 0.75f + 0.25f * pulse);
    neon(canvas, cx + baseHalf, ground, cx + baseHalf * 0.35f, baseTop, 2.0f, 0.09f, 0.9f, 0.75f + 0.25f * pulse);
    neon(canvas, cx - baseHalf * 0.35f, baseTop, cx + baseHalf * 0.35f, baseTop, 2.0f, 0.09f, 0.9f,
         0.75f + 0.25f * pulse);

    // The effigy: legs, body, raised arms, and a diamond head.
    const float hip = baseTop - R * 0.24f;
    const float shoulder = baseTop - R * 0.54f;
    const float w = 4.0f + 1.5f * pulse;
    neon(canvas, cx - R * 0.10f, baseTop, cx, hip, w, manHue, 0.9f, manLight);
    neon(canvas, cx + R * 0.10f, baseTop, cx, hip, w, manHue, 0.9f, manLight);
    neon(canvas, cx, hip, cx, shoulder, w, manHue, 0.9f, manLight);
    neon(canvas, cx, shoulder, cx - R * 0.22f, shoulder - R * 0.30f, w, manHue, 0.9f, manLight);
    neon(canvas, cx, shoulder, cx + R * 0.22f, shoulder - R * 0.30f, w, manHue, 0.9f, manLight);
    const float headY = shoulder - R * 0.11f;
    const float hs = R * 0.06f;
    neon(canvas, cx, headY - hs, cx + hs, headY, w * 0.8f, manHue, 0.9f, manLight);
    neon(canvas, cx + hs, headY, cx, headY + hs, w * 0.8f, manHue, 0.9f, manLight);
    neon(canvas, cx, headY + hs, cx - hs, headY, w * 0.8f, manHue, 0.9f, manLight);
    neon(canvas, cx - hs, headY, cx, headY - hs, w * 0.8f, manHue, 0.9f, manLight);

  }

  // The fire: tongues of flame round the base, flickering on their own and
  // leaping on the beat, taller as the burn builds.
  for (int i = 0; i < kFlames; ++i) {
    const float u = (static_cast<float>(i) + 0.5f) / kFlames * 2.0f - 1.0f;  // -1 to 1 across the base
    const float x = cx + u * baseHalf * 1.15f;
    const float y = ground - (1.0f - u * u) * R * 0.10f;
    const float flicker = 0.6f + 0.25f * std::sin(t * (5.0f + 3.0f * scatter(i, 6.0f)) + 7.0f * scatter(i, 7.0f)) +
                          0.15f * std::sin(t * 11.0f + i);
    const float reach = R * (0.10f + 0.62f * burn_ * (1.0f - 0.45f * u * u)) * flicker *
                        (1.0f + 0.18f * pulse + 0.1f * beat_.energy());
    const float lean = -kPi * 0.5f + 0.18f * std::sin(t * 1.7f + i) + u * 0.15f;
    const float wide = R * 0.10f;
    shapes::fillPetal(canvas, x, y, lean, reach, wide, fx::hsv565(0.99f, 0.95f, 0.85f), 1.4f, 0.8f);
    shapes::fillPetal(canvas, x, y, lean, reach * 0.78f, wide * 0.7f, fx::hsv565(0.06f, 0.95f, 1.0f), 1.4f, 0.8f);
    shapes::fillPetal(canvas, x, y, lean, reach * 0.5f, wide * 0.4f, fx::hsv565(0.12f, 0.55f, 1.0f), 1.4f, 0.8f);
  }

  // Embers rise and drift from the fire, glowing brighter on the beat.
  for (int k = 0; k < kEmbers; ++k) {
    float h = static_cast<float>(k) * 0.618034f + rise_;
    h -= std::floor(h);  // 0 just left the fire, 1 high in the sky
    const float x = cx + (scatter(k, 8.0f) * 2.0f - 1.0f) * baseHalf + std::sin(t * 1.3f + k) * R * 0.08f * h;
    const float y = ground - R * 0.1f - h * R * (0.7f + 0.5f * burn_);
    const float light = (1.0f - h) * (0.55f + 0.45f * pulse) * (0.5f + 0.5f * burn_);
    canvas.fillSmoothCircle(x, y, 1.0f + 1.4f * (1.0f - h), fx::hsv565(0.07f, 0.85f, light));
  }
}
