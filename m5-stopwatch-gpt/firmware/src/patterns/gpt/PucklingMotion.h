#pragma once

#include <algorithm>
#include <cmath>

#include "patterns/gpt/LivingMotion.h"

namespace gpt {

// Only the life stage is stored across power cycles. All timers count time
// spent with the pet on screen, independent of the watch's wall clock.
class PucklingMotion {
 public:
  enum class Stage { Egg, Hatchling, Companion, Evolved };
  static constexpr int kSaveVersion = 0x100;

  void begin(int saved, uint32_t seed) {
    *this = PucklingMotion{};
    if (saved >= kSaveVersion && saved <= kSaveVersion + static_cast<int>(Stage::Evolved)) {
      stage = static_cast<Stage>(saved - kSaveVersion);
    }
    wander.reset(seed);
    blinkIn_ = 2.f + 4.f * wander.rng.next();
  }

  bool update(float dt, bool touching, V2 finger, float lean, bool kick, float strength, bool shaken) {
    age_ += dt;
    quiet_ = kick ? 0.f : quiet_ + dt;
    if (touching) {
      idle_ = 0.f;
      care_ += dt;
    } else {
      idle_ += dt;
    }
    if (shaken) startledFor_ = .65f;
    startledFor_ = std::max(0.f, startledFor_ - dt);

    const bool asleep = idle_ > 24.f && quiet_ > 8.f && startledFor_ == 0.f;
    doze += (static_cast<float>(asleep) - doze) * ease(dt, asleep ? 1.3f : .22f);
    affection += (static_cast<float>(touching) - affection) * ease(dt, .21f);
    const bool dancing = quiet_ < 1.4f && strength > .16f && !touching;
    dance += (static_cast<float>(dancing) - dance) * ease(dt, .6f);
    startle += (static_cast<float>(startledFor_ > 0.f) - startle) * ease(dt, .13f);

    if (stage != Stage::Egg && !asleep) {
      wander.step(dt * (1.f - doze), 68.f, finger + V2{lean * 18.f, 0.f}, touching);
      stride += wander.v.length() * dt * .36f * (1.f - doze);
    }
    const V2 look = touching ? limit((finger - wander.p) * .12f, 9.f)
                             : limit(wander.v * .34f + V2{lean * 3.f, 0.f}, 9.f);
    gaze = gaze + (look - gaze) * ease(dt, .15f);

    blinkIn_ -= dt;
    if (blinkIn_ < -.18f) blinkIn_ = 2.f + 5.f * wander.rng.next();
    const float blink = blinkIn_ > 0.f ? 0.f : std::sin(-blinkIn_ * 17.453293f);
    lids = std::max(doze, blink);

    const Stage previous = stage;
    if (stage == Stage::Egg && (care_ >= 3.f || age_ >= 30.f)) stage = Stage::Hatchling;
    if (stage == Stage::Hatchling && (care_ >= 25.f || age_ >= 240.f)) stage = Stage::Companion;
    if (stage == Stage::Companion && (care_ >= 100.f || age_ >= 900.f)) stage = Stage::Evolved;
    if (stage == previous) return false;
    age_ = care_ = 0.f;
    return true;
  }

  int saveValue() const { return kSaveVersion + static_cast<int>(stage); }
  float stageAge() const { return age_; }

  Stage stage = Stage::Egg;
  Wander wander;
  V2 gaze{};
  float lids = 0.f;
  float stride = 0.f;
  float affection = 0.f;
  float dance = 0.f;
  float doze = 0.f;
  float startle = 0.f;

 private:
  float age_ = 0.f;
  float care_ = 0.f;
  float idle_ = 0.f;
  float quiet_ = 30.f;
  float blinkIn_ = 3.f;
  float startledFor_ = 0.f;
};

}  // namespace gpt
