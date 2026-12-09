#pragma once

#include <array>

#include "fx/beat.h"
#include "patterns/Pattern.h"
#include "patterns/gpt/LivingMotion.h"

namespace gpt {

class RoseGalleryPattern final : public Pattern {
 public:
  const char* name() const override { return "Rose Bloom GPT"; }
  bool usesAudio() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  fx::BeatTracker beat_;
  float age_ = 0.f;
  float hue_ = 0.f;
};

class FaultlineGalleryPattern final : public Pattern {
 public:
  explicit FaultlineGalleryPattern(bool living) : living_(living) {}
  const char* name() const override { return living_ ? "Living Faultline GPT" : "Faultline GPT"; }
  bool usesAudio() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  static constexpr int kSteps = 44;
  static constexpr int kBranches = 8;
  struct Branch {
    int root;
    std::array<V2, 8> points;
  };

  void fracture(uint32_t seed);

  bool living_;
  bool seeded_ = false;
  std::array<V2, kSteps> spine_{};
  std::array<Branch, kBranches> branches_{};
  fx::BeatTracker beat_;
  float age_ = 0.f;
  float waveAge_ = 10.f;
  float hue_ = 0.f;
};

class KundaliniGalleryPattern final : public Pattern {
 public:
  const char* name() const override { return "Kundalini GPT"; }
  bool usesAudio() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  fx::BeatTracker beat_;
  float time_ = 0.f;
  float waveAge_ = 10.f;
};

}  // namespace gpt
