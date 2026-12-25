#pragma once

#include <atomic>
#include <cstdint>

#include "fx/beat.h"
#include "fx/flame.h"
#include "patterns/Pattern.h"

// Fire (Kids Puck, update 40, for Bjorn, who loves fire): a candle and a
// lighter, just to look at (no crew). The flame always stands up against
// gravity, whichever way the puck is turned, as the Fish Tank's water stays
// level (fx::FlameTilt); it swings, trails a quick move and flutters. A tap
// blows it out (it bends away from the finger, puffs out, the wick glows and
// a thread of smoke curls up); another tap lights it again: a match comes
// in for the candle, the lighter's wheel spins and sparks. On the beat the
// flame flares a little and sends up an ember.
//
// Both are painted per pixel. The body (wax and brass, or chrome and red
// enamel) is painted twice at begin(), once lit by its flame and once in the
// dark, and each frame mixes the two by how bright the flame is.
class FirePattern : public Pattern {
 public:
  enum class Kind : uint8_t { Candle, Lighter };
  explicit FirePattern(Kind kind) : kind_(kind) {}

  const char* name() const override { return kind_ == Kind::Candle ? "Fire Candle" : "Lighter"; }
  bool usesAudio() const override { return true; }
  bool usesMotion() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  enum class State : uint8_t { Lit, Blowing, Out, Lighting };
  struct Puff {
    float x = 0, y = 0, vx = 0, vy = 0, age = 0, life = 1, strength = 1, seed = 0;
    bool live = false;
  };
  struct Spark {
    float x = 0, y = 0, vx = 0, vy = 0, age = 0, life = 1;
    bool ember = false;  // a slow ember rising off the flame (else a falling spark)
    bool live = false;
  };
  static constexpr int kPuffs = 56, kSparks = 40;
  static constexpr int kBoxW = 300, kBoxH = 340;

  struct Px;
  void paintBodies();
  void paintCandle(int x, int y, bool lit, float* r, float* g, float* b, float* a) const;
  void paintLighter(int x, int y, bool lit, float* r, float* g, float* b, float* a) const;
  void drawFlame(Px& px, float bx, float by, float H, float Wd, float bright, bool lighterStyle, float blow) const;
  void drawGlow(Px& px, float gx, float gy, float radius, float k, bool add) const;
  void drawSmoke(Px& px) const;
  void drawSparks(Px& px) const;
  void drawCandleWick(Px& px) const;
  void drawMatch(Px& px, float t) const;
  void drawWheel(Px& px) const;
  void puff(float x, float y, float strength);
  void spark(float x, float y, float vx, float vy, float life, bool ember);
  float rnd();  // 0 to 1
  bool inChimney(float x, float y) const;

  Kind kind_;
  fx::FlameTilt tilt_;
  fx::BeatTracker beat_;
  State state_ = State::Lit;
  float stateT_ = 0.0f, time_ = 0.0f;
  float flame_ = 1.0f;   // the flame's size, 0 out to 1 (a little over while catching)
  float ember_ = 0.0f;   // the wick's glow after blowing out, 1 to 0
  float blowDir_ = 1.0f; // which way a blow bends the flame (+1 to its right)
  float flare_ = 0.0f;   // the beat's flare, 1 to 0
  float gust_ = 0.0f, nextGust_ = 6.0f;
  float puffIn_ = 0.0f;
  float wheel_ = 0.0f;   // the lighter's wheel, radians
  bool sparked_ = false;
  bool wasDown_ = true;
  uint32_t seed_ = 0x51f3u;

  // Geometry, from begin().
  float W_ = 466, H_ = 466, R_ = 233, cx_ = 233, cy_ = 233;
  float baseX_ = 0, baseY_ = 0, flameH_ = 0, flameW_ = 0;
  float top_ = 0;  // the candle's top, or the lighter's chimney top
  int boxX_ = 0, boxY_ = 0, boxW_ = 0, boxH_ = 0;

  Puff puffs_[kPuffs];
  Spark sparks_[kSparks];
  // The body, lit and dark, as big-endian RGB565 ready for the canvas; 0 is
  // nothing there.
  // Update 41 (the owner: "they do load a little slow"): painted once, on
  // the other core, the first time either opens (0 not yet, 1 painting, 2
  // ready); the body fades in when it is ready and is kept for next time.
  std::atomic<int> painted_{0};
  float bodyFade_ = 0.0f;
  static void paintJob(void* self);
  // The dark glow round the flame in 4 x 4 blocks, each level dithered once.
  static constexpr int kGlowLevels = 64;
  uint16_t glowLut_[kGlowLevels][16] = {};
  void drawBigGlow(Px& px, float gx, float gy, float radius, float k) const;
  uint16_t bodyLit_[kBoxW * kBoxH] = {};
  uint16_t bodyDark_[kBoxW * kBoxH] = {};
};
