#ifndef TOTEM_VISUALIZERS_ONLY

#include "patterns/gpt/SignaturePatterns.h"

#include "fx/color.h"
#include "patterns/gpt/LocalExperiences.h"
#include "patterns/gpt/Artwork.h"

namespace {

using gpt::V2;
constexpr float kTau = 6.283185307f;

float smooth(float x) {
  x = std::clamp(x, 0.f, 1.f);
  return x * x * (3.f - 2.f * x);
}

uint16_t light(float hue, float saturation, float value) {
  return fx::hsv565(hue, saturation, std::clamp(value, 0.f, 1.f));
}

int pixel(float v) { return static_cast<int>(std::lround(v)); }

struct Scene {
  M5Canvas& canvas;
  const V2 center{canvas.width() * .5f, canvas.height() * .5f};
  const float scale = std::min(center.x, center.y) / 233.f;

  V2 screen(V2 p) const { return center + p * scale; }

  void disk(V2 p, float r, uint16_t color) const {
    p = screen(p);
    canvas.fillCircle(pixel(p.x), pixel(p.y), std::max(1, pixel(r * scale)), color);
  }

  void line(V2 a, V2 b, uint16_t color) const {
    a = screen(a);
    b = screen(b);
    canvas.drawLine(pixel(a.x), pixel(a.y), pixel(b.x), pixel(b.y), color);
  }

  void texture(const gpt::art::Texture& image, V2 p, V2 size, float angle = 0.f,
               uint16_t tint = 0, float amount = 0.f) const {
    gpt::art::draw(canvas, image, screen(p), size * scale, angle, tint, amount);
  }
};

}  // namespace

namespace gpt {

void RoseGalleryPattern::begin(int, int) {
  beat_.reset();
  age_ = hue_ = 0.f;
}

void RoseGalleryPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  const float dt = std::clamp(frame.dt, 0.f, .05f);
  beat_.update(frame.dt, frame.audio);
  const float pulse = beat_.pulse() * (frame.gentleEffects ? .34f : 1.f);
  age_ = std::fmod(age_ + dt, 31.f);
  const float palette[] = {.93f, .99f, .83f, .95f};
  hue_ += (palette[(beat_.count() / 16) % 4] + eventHueOffset() - hue_) * ease(dt, 1.5f);
  canvas.fillScreen(TFT_BLACK);
  const Scene scene{canvas};
  const float appear = smooth(age_ / 1.4f);
  const float tilt = .12f * std::sin(age_ * .44f);

  // Each petal opens in place and peels away on its own ballistic arc.
  // Paint outer petals first so the heart remains sharply defined.
  for (int layer = 0; layer < 3; ++layer) {
    const int petals = 8 - layer * 2;
    for (int i = 0; i < petals; ++i) {
      const float angle = i * kTau / petals + .46f * layer + tilt;
      const float lag = .19f * (i % 5) + layer * .9f;
      const float opening = smooth((age_ - 1.f - lag) / (7.1f - layer));
      const float falling = std::max(0.f, age_ - 22.f - lag - .34f * i);
      const float reach = (53.f - layer * 17.f) * opening + 8.f + 4.f * pulse;
      const V2 radial{std::sin(angle), -std::cos(angle)};
      const V2 p = radial * (reach + falling * (7.f + i % 3)) +
                   V2{falling * 9.f * std::sin(angle), 12.f * falling * falling};
      if (p.length() > 191.f) continue;
      const float flutter = std::sin(age_ * (1.35f + .12f * (i % 3)) + i);
      const float w = (71.f - 10.f * layer) * (.30f + .70f * opening) * appear;
      const float h = (95.f - 17.f * layer) * (.50f + .50f * opening) * appear;
      const float fold = 1.f + .10f * flutter + .07f * pulse;
      scene.texture(art::rosePetal, p, {w * fold, h}, angle + .075f * flutter + falling * .29f,
                    light(hue_, .70f, .71f), .06f + .11f * pulse + .017f * layer);
    }
  }
}

void FaultlineGalleryPattern::begin(int, int) {
  age_ = hue_ = 0.f;
  waveAge_ = 10.f;
  seeded_ = false;
  beat_.reset();
}

void FaultlineGalleryPattern::fracture(uint32_t seed) {
  Random random{seed ? seed : 1};
  float offset = 0.f;
  for (int i = 0; i < kSteps; ++i) {
    const float u = i / float(kSteps - 1);
    offset = .72f * offset + (random.next() - .5f) * 17.f;
    spine_[i] = {offset + 17.f * std::sin(u * kTau * 1.4f), -111.f + u * 218.f};
  }
  for (int i = 0; i < kBranches; ++i) {
    auto& branch = branches_[i];
    branch.root = 3 + 5 * i;
    const int side = i % 2 ? 1 : -1;
    V2 p = spine_[branch.root];
    for (auto& step : branch.points) {
      p = p + V2{side * (5.f + 6.f * random.next()), 15.f * (random.next() - .46f)};
      step = p;
    }
  }
}

void FaultlineGalleryPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  const float dt = std::clamp(frame.dt, 0.f, .05f);
  const float accent = frame.gentleEffects ? .34f : 1.f;
  beat_.update(frame.dt, frame.audio);
  age_ += dt;
  if (!seeded_ || (living_ && age_ >= 29.f)) {
    fracture(frame.timeMs ^ (living_ ? 0xab1cf38u : 0x6b1ee11du));
    seeded_ = true;
    age_ = 0.f;
  }
  waveAge_ = beat_.beat() ? 0.f : std::min(10.f, waveAge_ + dt);
  const float colors[] = {.96f, .75f, .53f, .85f};
  hue_ += (colors[(beat_.count() / 16) % 4] + eventHueOffset() - hue_) * ease(dt, 1.7f);
  canvas.fillScreen(TFT_BLACK);
  const Scene scene{canvas};
  scene.texture(art::obsidian, {0, 0}, {255, 241}, 0.f, TFT_BLACK, .23f);

  const float extent = living_ ? smooth(age_ / 12.f) * (1.f - smooth((age_ - 18.f) / 11.f)) : 1.f;
  auto fissure = [&](V2 a, V2 b, float progress, float width, float visible) {
    if (visible <= 0.f) return;
    const float wave = std::max(0.f, 1.f - std::abs(progress - waveAge_ * .92f) * 7.f) * accent;
    const float heat = std::clamp(.26f + .66f * wave + .22f * visible, 0.f, 1.f);
    const auto shadow = light(hue_, .87f, heat * .26f);
    scene.line(a + V2{-width, 0}, b + V2{-width, 0}, shadow);
    scene.line(a + V2{width, 0}, b + V2{width, 0}, shadow);
    scene.line(a, b, light(hue_, .71f - .36f * wave, heat));
  };

  for (int i = 1; i < kSteps; ++i) {
    const float progress = (i - 1) / float(kSteps - 1);
    const float fraction = std::clamp(extent * (kSteps - 1) - (i - 1), 0.f, 1.f);
    const V2 a = spine_[i - 1];
    fissure(a, a + (spine_[i] - a) * fraction, progress, 1.45f, fraction);
  }
  for (const auto& branch : branches_) {
    V2 a = spine_[branch.root];
    for (size_t i = 0; i < branch.points.size(); ++i) {
      const V2 b = branch.points[i];
      const float progress = branch.root / float(kSteps - 1) + .007f * i;
      const float fraction = smooth((extent - progress) * 40.f);
      fissure(a, a + (b - a) * fraction, progress, 1.f, fraction * .54f);
      a = b;
    }
  }
}

void KundaliniGalleryPattern::begin(int, int) {
  beat_.reset();
  time_ = 0.f;
  waveAge_ = 10.f;
}

void KundaliniGalleryPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  beat_.update(frame.dt, frame.audio);
  const float dt = std::clamp(frame.dt, 0.f, .05f);
  const float accent = frame.gentleEffects ? .34f : 1.f;
  time_ += dt;
  waveAge_ = beat_.beat() ? 0.f : std::min(10.f, waveAge_ + dt);
  canvas.fillScreen(TFT_BLACK);
  const Scene scene{canvas};
  const float phase = time_ * .90f;
  const float pulse = beat_.pulse() * accent;
  const float chakra[] = {.99f, .04f, .13f, .39f, .52f, .65f, .78f};

  for (int i = 0; i < 7; ++i) {
    const V2 p{0, 119.f - i * 37.f};
    const float hit = std::max(0.f, 1.f - std::abs(i * .105f - waveAge_) * 5.f) * accent;
    for (int ring = 8; ring > 0; --ring) {
      scene.disk(p, (ring + 4.f) * (1.f + .13f * hit),
                 light(chakra[i], .82f - .06f * (8 - ring), .08f + .063f * (8 - ring) + .20f * hit));
    }
    scene.disk(p, 2.5f, light(chakra[i], .18f, .71f + .24f * hit));
  }

  // Layers are painted far-side first. Each body is a tapering chain of
  // overlapping scale segments, with head pose from the actual end tangent.
  auto path = [phase](float u, int side) -> V2 {
    const float taper = .50f + .50f * std::sin(u * 1.45f);
    return {side * std::sin(u * kTau * 1.65f - phase) * (42.f * taper),
            145.f - 283.f * u};
  };
  constexpr int steps = 100;
  for (int depth : {-1, 1}) {
    for (int side : {-1, 1}) {
      const float hue = side == -1 ? .53f : .77f;
      for (int i = 0; i <= steps; ++i) {
        const float u = i / float(steps);
        const bool near = side * std::cos(u * kTau * 1.65f - phase) >= 0.f;
        if (near != (depth == 1)) continue;
        const V2 p = path(u, side);
        const float width = 1.9f + 8.f * std::sqrt(u);
        const float glow = std::max(0.f, 1.f - std::abs(u - waveAge_ * 1.3f) * 6.f) * accent;
        const float value = (near ? .60f : .33f) + .22f * glow;
        scene.disk(p, width, light(hue + .04f, .87f, value * .48f));
        scene.disk(p + V2{-width * .22f, 0}, width * .76f, light(hue, .76f, value));
        if (i % 2 == 0) {
          scene.line(p + V2{-width * .67f, -1}, p + V2{width * .27f, 2},
                     light(hue - .03f, .51f, value * .77f + .14f * glow));
        }
      }
    }
  }
  for (int side : {-1, 1}) {
    const V2 p = path(1.f, side);
    const V2 tangent = p - path(.975f, side);
    const float hue = side == -1 ? .53f : .77f;
    scene.texture(art::serpentHead, p, {35.f + 2.f * pulse, 36.f},
                  std::atan2(tangent.x, -tangent.y), light(hue, .68f, .73f), side == 1 ? .21f : .045f);
  }
}

}  // namespace gpt

#endif
