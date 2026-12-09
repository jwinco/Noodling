#pragma once

#include <array>

#include "fx/beat.h"
#include "patterns/Pattern.h"
#include "patterns/gpt/LivingMotion.h"

namespace gpt {

class NatureGalleryPattern final : public Pattern {
 public:
  enum class Scene { Mycelium, Entanglement, Ember };

  explicit NatureGalleryPattern(Scene scene) : scene_(scene) {}
  const char* name() const override;
  bool usesAudio() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  struct Seed {
    V2 p;
    V2 v;
    float age;
    float life;
  };
  static constexpr size_t kSeeds = 34;

  void mycelium(M5Canvas& canvas, float pulse);
  void entanglement(M5Canvas& canvas, float dt, float pulse, V2 finger, bool touching);
  void ember(M5Canvas& canvas, float dt, float pulse);
  void newEmber(Seed& seed);

  Scene scene_;
  fx::BeatTracker beat_;
  Random random_;
  static std::array<Seed, kSeeds>& embers();
  V2 focus_{};
  float time_ = 0.f;
  float hit_ = 10.f;
  float hueShift_ = 0.f;
  bool ready_ = false;
};

}  // namespace gpt
