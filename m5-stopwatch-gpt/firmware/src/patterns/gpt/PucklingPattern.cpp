#ifndef TOTEM_VISUALIZERS_ONLY

#include "patterns/gpt/PucklingPattern.h"

#include "fx/color.h"
#include "patterns/gpt/LocalExperiences.h"
#include "patterns/gpt/Artwork.h"
#include "platform/Platform.h"

namespace {

using gpt::PucklingMotion;
using gpt::V2;

constexpr char kPetKey[] = "gptPetStage";
constexpr float kTau = 6.283185307f;

int pixel(float v) { return static_cast<int>(std::lround(v)); }

uint16_t color(float hue, float saturation, float value) {
  return fx::hsv565(hue, saturation, std::clamp(value, 0.f, 1.f));
}

struct View {
  M5Canvas& canvas;
  V2 origin;
  float scale;

  int x(float value) const { return pixel(origin.x + scale * value); }
  int y(float value) const { return pixel(origin.y + scale * value); }
  int size(float value) const { return std::max(1, pixel(scale * value)); }

  void oval(V2 p, float rx, float ry, uint16_t ink) const {
    canvas.fillEllipse(x(p.x), y(p.y), size(rx), size(ry), ink);
  }

  void line(V2 a, V2 b, uint16_t ink) const {
    canvas.drawLine(x(a.x), y(a.y), x(b.x), y(b.y), ink);
  }

  // Offset nested contours follow the light on a convex surface. Each part
  // can translate or deform without a scratch image or an alpha buffer.
  void surface(V2 p, float rx, float ry, float hue, float light) const {
    constexpr int bands = 16;
    for (int i = 0; i < bands; ++i) {
      const float u = static_cast<float>(i) / bands;
      const float width = 1.f - .94f * u;
      const V2 center = p + V2{-.34f * rx, -.37f * ry} * u;
      oval(center, rx * width, ry * width,
           color(hue - .095f * u, .86f - .54f * u, (.17f + .72f * u) * light));
    }
  }
};

void drawEgg(const View& view, float time, float pulse, float affection) {
  const float rock = 4.f * std::sin(time * 2.5f) * (.34f + affection);
  const float stretch = 1.f + .05f * std::sin(time * 2.f) + .06f * pulse;
  const V2 p{rock, 10.f};
  gpt::art::draw(view.canvas, gpt::art::egg, {float(view.x(p.x)), float(view.y(p.y))},
                 {100.f * view.scale, 132.f * stretch * view.scale}, rock * .025f,
                 color(.56f, .72f, .64f), .11f * pulse);
  if (affection > .25f) {
    const V2 crack[] = {{-24,-18}, {-9,-6}, {1,-14}, {12,5}, {30,-1}};
    for (size_t i = 1; i < std::size(crack); ++i) {
      view.line(p + crack[i-1], p + crack[i], color(.57f,.27f,.37f + .43f * affection));
    }
  }
}

void drawCompanion(const View& view, const PucklingMotion& pet, float time, float pulse, float hue) {
  const float breath = std::sin(time * 2.1f);
  const float gait = std::min(pet.wander.v.length() / 14.f, 1.f) * (1.f - pet.doze);
  const float bounce = 4.f * gait * std::sin(pet.stride * 2.f) - 10.f * pet.dance * pulse;
  const float expansion = 1.f + .026f * breath + .065f * pulse * pet.dance;
  const float height = 1.f + .035f * breath - .14f * pet.doze - .065f * pulse * pet.dance;
  const V2 body{0, bounce + 14.f * pet.doze};

  for (int side : {-1, 1}) {
    const float stride = std::sin(pet.stride + (side > 0 ? 3.14159f : 0.f));
    const float reach = std::sin(time * 3.f + side * .9f) * (3.f + 8.f * pet.dance);
    view.surface(body + V2{side * 51.f, 22.f + reach - pet.affection * 8.f}, 15, 24, hue + .10f, .86f);
    const V2 foot = body + V2{side * 25.f + 7.f * gait * stride,
                              44.f - 8.f * gait * std::max(stride, 0.f)};
    view.surface(foot, 18, 11, hue + .05f, .91f);
    for (int toe = -1; toe <= 1; ++toe) {
      view.oval(foot + V2{toe * 6.f, 3.f}, 2, 1, color(hue, .4f, .49f));
    }
  }

  // The antennae bend independently, with a phase delay along each stalk.
  for (int side : {-1, 1}) {
    V2 tip{};
    for (int j = 0; j <= 12; ++j) {
      const float u = j / 12.f;
      const float sway = std::sin(time * 3.f - .65f * u + side * 1.9f);
      tip = body + V2{side * (25.f + 21.f * u) + (7.f * sway + 7.f * pet.startle) * u * u,
                     -28.f - u * (32.f - 9.f * pet.doze) - 5.f * u * pulse};
      view.oval(tip, 6.f - 3.f * u, 6.f - 3.f * u, color(hue + .08f, .68f, .30f + .27f * u));
    }
    view.oval(tip, 11, 11, color(hue + .2f, .86f, .14f + .10f * pulse));
    view.surface(tip, 7, 7, hue + .18f, .96f + .24f * pulse);
    view.oval(tip + V2{-2, -2}, 2, 2, color(hue + .12f, .21f, .93f));
  }

  gpt::art::draw(view.canvas, gpt::art::pucklingBody, {float(view.x(body.x)), float(view.y(body.y))},
                 {112.f * expansion * view.scale, 91.f * height * view.scale},
                 .035f * gait * std::sin(pet.stride), color(hue, .66f, .77f), .07f + .11f * pulse);
  const bool evolved = pet.stage == PucklingMotion::Stage::Evolved;
  for (int i = 0; i < (evolved ? 38 : 21); ++i) {
    const float a = i * 2.399963f;
    const float r = .45f + .42f * std::sin(i * 7.67f) * std::sin(i * 7.67f);
    const V2 fleck{50.f * r * std::cos(a), 41.f * height * r * std::sin(a)};
    const float twinkle = .56f + .18f * std::sin(time * 1.7f + i * 2.f) + .18f * pulse;
    view.oval(body + fleck, i % 7 == 0 ? 2 : 1, 1, color(hue - .10f, .47f, twinkle));
  }

  for (int side : {-1, 1}) {
    const V2 eye = body + V2{side * 22.f, -7.f};
    const float open = (1.f - pet.lids) * (1.f - .28f * pet.affection);
    if (open < .12f) {
      view.line(eye + V2{-10,-1}, eye + V2{-3,2}, color(hue + .21f, .74f, .18f));
      view.line(eye + V2{-3,2}, eye + V2{10,-1}, color(hue + .21f, .74f, .18f));
      continue;
    }
    const float eyeHeight = (14.f + 2.f * pet.startle) * open;
    view.oval(eye, 15, eyeHeight + 2.f, color(hue + .23f, .63f, .19f));
    view.oval(eye, 13, eyeHeight, color(hue - .08f, .25f, .88f));
    const V2 pupil = eye + gpt::limit(pet.gaze, 6.f) * .65f * open;
    view.oval(pupil, 8, eyeHeight * .78f, color(hue + .15f, .9f, .17f));
    view.oval(pupil, 5, eyeHeight * .69f, TFT_BLACK);
    view.oval(pupil + V2{-2, -eyeHeight * .27f}, 2, 2, color(hue, .07f, .98f));
  }

  const V2 mouth = body + V2{0, 15};
  const auto shadow = color(hue + .24f, .73f, .16f);
  if (pet.affection > .4f || pet.dance > .55f) {
    view.oval(mouth, 7 + pet.affection * 5.f, 3 + pet.dance * 3.f, shadow);
    view.oval(mouth + V2{1, 2}, 4, 1, color(.91f, .49f, .62f));
  } else {
    view.line(mouth + V2{-5, -1}, mouth + V2{0, 2}, shadow);
    view.line(mouth + V2{0, 2}, mouth + V2{5, -1}, shadow);
  }
}

}  // namespace

namespace gpt {

void PucklingPattern::begin(int, int) {
  beat_.reset();
  touched_ = false;
  statusTime_ = 0.f;
}

void PucklingPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  if (!loaded_) {
    pet_.begin(platform::loadSetting(kPetKey, 0), frame.timeMs ^ 0x570c5971u);
    loaded_ = true;
  }
  const float dt = std::clamp(frame.dt, 0.f, .05f);
  seconds_ = std::fmod(seconds_ + dt, kTau * 100.f);
  beat_.update(frame.dt, frame.audio);
  const float pulse = (beat_.pulse() * (frame.gentleEffects ? .34f : 1.f));
  const float palettes[] = {0.f, .045f, .09f, .04f};
  hueOffset_ += (palettes[(beat_.count() / 16) % 4] + eventHueOffset() - hueOffset_) * ease(dt, 1.6f);
  const float scale = std::min(canvas.width(), canvas.height()) / 466.f;
  const V2 center{canvas.width() * .5f, canvas.height() * .5f};
  const V2 finger = (V2{static_cast<float>(frame.touch.x), static_cast<float>(frame.touch.y)} - center) * (1.f / scale);
  const bool tap = frame.touch.down && !touched_;
  touched_ = frame.touch.down;
  statusTime_ = tap ? 2.8f : std::max(0.f, statusTime_ - dt);
  const float lean = std::clamp(frame.gravity.x, -1.f, 1.f);
  const float gravitySquared = frame.gravity.x * frame.gravity.x + frame.gravity.y * frame.gravity.y +
                               frame.gravity.z * frame.gravity.z;
  if (pet_.update(dt, touched_, finger, lean, beat_.beat(), beat_.energy(), gravitySquared > 3.24f)) {
    platform::saveSetting(kPetKey, pet_.saveValue());
    statusTime_ = 3.7f;
  }

  canvas.fillScreen(TFT_BLACK);
  const auto stage = pet_.stage;
  if (stage == PucklingMotion::Stage::Egg) {
    drawEgg({canvas, center, scale}, seconds_, pulse, pet_.affection);
  } else {
    const float blend = std::min(pet_.stageAge() / 1.5f, 1.f);
    const float maturity = stage == PucklingMotion::Stage::Hatchling ? .65f + .15f * blend :
                           stage == PucklingMotion::Stage::Companion ? .80f + .20f * blend : 1.f + .13f * blend;
    const V2 origin = center + pet_.wander.p * scale;
    drawCompanion({canvas, origin, scale * maturity}, pet_, seconds_, pulse, .49f + hueOffset_);
  }
  if (statusTime_ > 0.f) {
    constexpr const char* labels[] = {"Egg", "Hatchling", "Companion", "Evolved"};
    canvas.setTextDatum(middle_center);
    canvas.setTextSize(2);
    canvas.setTextColor(color(.55f, .23f, std::min(statusTime_ * 2.f, .83f)));
    canvas.drawString(labels[static_cast<int>(stage)], pixel(center.x), pixel(center.y + 156.f * scale));
  }
}

}  // namespace gpt

#endif
