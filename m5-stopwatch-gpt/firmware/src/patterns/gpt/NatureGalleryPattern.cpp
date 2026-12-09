#ifndef TOTEM_VISUALIZERS_ONLY

#include "patterns/gpt/NatureGalleryPattern.h"

#include "fx/color.h"
#include "patterns/gpt/LocalExperiences.h"

namespace {

using gpt::V2;
constexpr float kTau = 6.283185307f;

uint16_t shade(float hue, float saturation, float value) {
  return fx::hsv565(hue, saturation, std::clamp(value, 0.f, 1.f));
}

struct SceneView {
  M5Canvas& c;
  V2 center{c.width() * .5f, c.height() * .5f};
  float scale = std::min(center.x, center.y) / 233.f;

  V2 screen(V2 p) const { return center + p * scale; }

  void light(V2 p, float radius, uint16_t color) const {
    p = screen(p);
    c.fillSmoothCircle(p.x, p.y, radius * scale, color);
  }

  void trace(V2 a, V2 b, float width, uint16_t color) const {
    a = screen(a);
    b = screen(b);
    c.drawWideLine(a.x, a.y, b.x, b.y, width * scale, color);
  }
};

float smooth(float u) {
  u = std::clamp(u, 0.f, 1.f);
  return u * u * (3.f - 2.f * u);
}

}  // namespace

namespace gpt {

const char* NatureGalleryPattern::name() const {
  switch (scene_) {
    case Scene::Mycelium: return "Mycelium";
    case Scene::Entanglement: return "Entanglement";
    case Scene::Ember: return "Ember";
  }
  return "Nature";
}

void NatureGalleryPattern::begin(int, int) {
  ready_ = false;
  time_ = hueShift_ = 0.f;
  hit_ = 10.f;
  focus_ = {};
  beat_.reset();
}

std::array<NatureGalleryPattern::Seed, NatureGalleryPattern::kSeeds>& NatureGalleryPattern::embers() {
  static std::array<Seed, kSeeds> seeds{};
  return seeds;
}

void NatureGalleryPattern::newEmber(Seed& item) {
  item.p = {(random_.next() - .5f) * 89.f, 102.f + random_.next() * 20.f};
  item.v = {14.f * (random_.next() - .5f), -24.f - 27.f * random_.next()};
  item.age = 0.f;
  item.life = 2.2f + 3.2f * random_.next();
}

void NatureGalleryPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  if (!ready_) {
    random_.state = (frame.timeMs ^ 0x29fab5d3u) | 1u;
    if (scene_ == Scene::Ember) {
      for (auto& seed : embers()) newEmber(seed);
    }
    ready_ = true;
  }
  const float dt = std::clamp(frame.dt, 0.f, .05f);
  time_ += dt;
  beat_.update(frame.dt, frame.audio);
  const float pulse = beat_.pulse() * (frame.gentleEffects ? .34f : 1.f);
  hit_ = beat_.beat() ? 0.f : std::min(12.f, hit_ + dt);
  const float hues[] = {0.f, .035f, -.02f, .015f};
  hueShift_ += (hues[(beat_.count() / 16) % 4] + eventHueOffset() - hueShift_) * ease(dt, 1.8f);
  canvas.fillScreen(TFT_BLACK);
  switch (scene_) {
    case Scene::Mycelium:
      mycelium(canvas, pulse);
      break;
    case Scene::Entanglement: {
      const SceneView view{canvas};
      const V2 finger{static_cast<float>(frame.touch.x), static_cast<float>(frame.touch.y)};
      entanglement(canvas, dt, pulse, (finger - view.center) * (1.f / view.scale), frame.touch.down);
      break;
    }
    case Scene::Ember:
      ember(canvas, dt, pulse);
      break;
  }
}

void NatureGalleryPattern::mycelium(M5Canvas& canvas, float pulse) {
  if (time_ > 67.f) {
    time_ -= 67.f;
    random_.next();
  }
  Random morphology{random_.state};
  const SceneView view{canvas};
  const float fade = 1.f - smooth((time_ - 55.f) / 12.f);
  for (int ring = 5; ring > 0; --ring) {
    view.light({}, (4.f + 2.9f * ring) * (1.f + .07f * pulse),
               shade(.61f + hueShift_, .76f, fade * (.31f - .045f * ring + .15f * pulse)));
  }

  for (int stem = 0; stem < 10; ++stem) {
    const float angle = kTau * (stem + .59f * morphology.next()) / 10.f + .2f * std::sin(time_ * .08f);
    const float reach = 116.f + 62.f * morphology.next();
    const float growth = .17f + .83f * smooth((time_ + 3.f - .43f * stem) /
                                              (16.f + 14.f * morphology.next()));
    const float curve = .30f + .36f * morphology.next();
    const float hue = .51f + .16f * morphology.next() + hueShift_;
    V2 current = {};
    for (int node = 1; node <= 24; ++node) {
      const float u = node / 24.f;
      if (u > growth) break;
      const float a = angle + curve * std::sin(u * 7.f + stem);
      const V2 next{reach * u * std::cos(a), reach * u * std::sin(a)};
      const float wave = std::max(0.f, 1.f - std::abs(hit_ * 1.1f - u) * 6.f) * pulse;
      const auto tint = shade(hue, .69f, fade * (.27f + .42f * wave + .12f * (1.f - u)));
      view.trace(current, next, 1.6f + 2.1f * (1.f - u), tint);
      if (node % 4 == 0 && node > 4) {
        const float fork = (node % 8 == 0 ? 1.f : -1.f) * (1.2f + .1f * std::sin(time_ * .65f + stem));
        const float length = 22.f * smooth((growth - u) * 9.f) * (1.f - .45f * u);
        const V2 tip = next + V2{std::cos(a + fork), std::sin(a + fork)} * length;
        view.trace(next, tip, 1.3f, shade(hue + .07f, .73f, fade * (.23f + .27f * wave)));
        const float spore = std::fmod(time_ * .14f + node * .29f + stem * .17f, 1.f);
        view.light(tip + V2{std::sin(stem + time_ * .9f) * spore * 10.f, -spore * 23.f},
                   1.1f + wave, shade(hue + .1f, .34f, fade * (1.f - spore) * .56f));
      }
      current = next;
    }
    if (growth > .07f) view.light(current, 2.4f + pulse, shade(hue, .38f, fade * (.43f + .30f * pulse)));
  }
}

void NatureGalleryPattern::entanglement(M5Canvas& canvas, float dt, float pulse, V2 finger, bool touching) {
  const SceneView view{canvas};
  const V2 attract = touching ? limit(finger, 60.f) : V2{15.f * std::sin(time_ * .17f), 9.f * std::cos(time_ * .23f)};
  focus_ = focus_ + (attract - focus_) * ease(dt, .50f);
  constexpr int kSegments = 68;
  for (int layer = 0; layer < 3; ++layer) {
    for (int side : {-1, 1}) {
      V2 prior{};
      for (int i = 0; i <= kSegments; ++i) {
        const float u = i / float(kSegments);
        const float a = side * u * kTau * 1.65f + time_ * (.25f + .045f * layer) + layer * .41f;
        const float radius = 24.f + 115.f * std::sin(u * 2.34f);
        const float sway = .72f + .20f * std::sin(time_ * .63f + u * kTau);
        const V2 point = focus_ * (1.f - .49f * u) +
                         V2{std::cos(a) * radius, std::sin(a) * radius * sway};
        const float hue = (side > 0 ? .52f : .81f) + .035f * layer + hueShift_;
        const float shadeAt = (.37f + .32f * std::sin(a + u * 5.f)) * (1.f - .20f * layer);
        const float wave = std::max(0.f, 1.f - std::abs(hit_ * .86f - u) * 9.f) * pulse;
        if (i > 0) {
          view.trace(prior, point, 8.f - layer * 1.4f, shade(hue, .90f, (shadeAt + wave) * .23f));
          view.trace(prior, point, 2.f, shade(hue - .05f, .54f, shadeAt + .67f * wave));
        }
        if (i % 17 == 0 && ((i / 17) + layer) % 2 == 0) {
          view.light(point, 2.2f + 2.1f * wave, shade(hue, .36f, .59f + wave));
        }
        prior = point;
      }
    }
  }
}

void NatureGalleryPattern::ember(M5Canvas& canvas, float dt, float pulse) {
  const SceneView view{canvas};
  for (int band = 8; band > 0; --band) {
    const float u = band / 8.f;
    view.light({0.f, 101.f}, (20.f + 33.f * u) * (1.f + .06f * pulse),
               shade(.033f + hueShift_, .96f, (1.f - u) * (.30f + .20f * pulse)));
  }
  auto& particles = embers();
  for (size_t i = 0; i < particles.size(); ++i) {
    auto& item = particles[i];
    item.age += dt;
    if (item.age >= item.life || item.p.length() > 199.f) newEmber(item);
    const float u = item.age / item.life;
    item.v.x += (11.f * std::sin(time_ * 1.4f + i * .96f) - .77f * item.v.x) * dt;
    item.p = item.p + item.v * dt;
    const float wake = smooth(u * 8.f) * (1.f - smooth(u));
    const float heat = wake * (.68f + .29f * pulse);
    const float hue = .12f - .11f * u + hueShift_ * .40f;
    view.trace(item.p, item.p - item.v * (.13f + .10f * u), 4.1f * (1.f - u),
               shade(hue, .93f, heat * .53f));
    view.light(item.p, (1.4f + 1.9f * (1.f - u)) * (1.f + .10f * pulse),
               shade(hue + .04f, .34f + .55f * u, heat));
  }
}

}  // namespace gpt

#endif
