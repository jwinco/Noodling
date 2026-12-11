#pragma once

#include <cstddef>
#include <cstdint>

#include "fx/beat.h"
#include "patterns/Pattern.h"

// Living Art: a painting brought to life (December 2026). The paintings are
// original artwork made with ChatGPT for the Party Puck; each is stored as a
// JPEG in flash and opened into memory when its show starts.
//
// Every frame the painting is redrawn pixel by pixel, each pixel's light set
// by where it sits (its distance from the centre, its angle, or its height)
// and how bright it is in the painting. Bright parts swell with light on the
// beat and ripple as waves run through them; dark parts barely change, so
// the picture glows from inside rather than just flashing. A gentle tint
// eases in every sixteen beats, the painting can breathe, bob or turn
// slowly (never faster on the beat), and drifting sparks are drawn on top.
struct ArtRecipe {
  enum class Flow : uint8_t {
    Outward,  // waves run out from the centre
    Around,   // waves run round the centre
    Upward,   // waves rise from the bottom
    Downward, // waves fall from the top
    Eye,      // outward inside `innerRadius`, round the ring outside it
  };
  enum class Sparks : uint8_t { None, Rise, Drift, Radiate, Twinkle };
  // How the painting's shapes move: the screen looks up a bent place in
  // the painting, so parts of it sway, turn, ripple or open up.
  enum class Warp : uint8_t {
    None,
    Eye,        // the outer ring rocks round the eye, the iris turns slowly, the pupil widens on the beat
    Ripple,     // opens from the middle on the beat, a ripple runs out after each beat
    Tentacles,  // everything below the bell sways, more toward the tips
    Roots,      // the lower part sways gently
    Slither,    // waves run down the whole painting, side to side
    Flame,      // flickers side to side, more toward the top
    Swing,      // swings gently from a string at the top
  };

  const char* name;
  const uint8_t* jpeg;
  size_t jpegSize;
  Flow flow;
  Sparks sparks;
  float sparkHue;      // colour of the sparks
  float turn;          // radians a second the painting turns (steady)
  float bob;           // pixels the painting floats up and down (steady)
  float swell;         // how much bigger it grows on the beat (0.02 = 2%)
  float squash;        // jellyfish: the bell squeezes on the beat
  float innerRadius;   // Eye flow: radius of the eye, as a share of the screen
  float tints[4][3];   // red, green, blue gains eased in every 16 beats
  Warp warp;
  float warpAmount;    // how far: pixels for sways, a share for Ripple, radians for Swing
  float centerY;       // height of the eye's centre, as a share of the screen
  float flicker;       // a fire's flicker in the bright parts (0 = none)
  // Calm (update 42): no microphone, no beat. The light drifts slowly and
  // the tints change every 20 seconds, for the Holiday paintings. With
  // `pulseEvery` set, a soft glow comes on that often instead of on the
  // beat (Molly's meditation: 1.0 s, 60 a minute).
  bool calm = false;
  float pulseEvery = 0.0f;
  // How bright the whole picture is drawn (update 44: Molly's backgrounds
  // are dimmed so the menu and clock read over them).
  float gain = 1.0f;
  // Update 47, for photos: draw every pixel instead of 2 x 2 squares (sharp
  // hair and sequins, about 4 times the work a frame), and keep skin tones
  // out of the beat's brightest lift (faces stay natural).
  bool sharp = false;
  bool calmSkin = false;
};

class ArtPattern : public Pattern {
 public:
  explicit ArtPattern(const ArtRecipe& recipe) : recipe_(recipe) {}
  const char* name() const override { return recipe_.name; }
  bool usesAudio() const override { return !recipe_.calm; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  static constexpr int kSparks = 90;
  static constexpr int kWaves = 4;

  struct Spark {
    float x, y, vx, vy, life, size;
  };

  bool open(int width, int height);
  void buildLight(float pulse, float energy);
  void drawPainting(M5Canvas& canvas, float pulse);
  void moveSparks(float dt, float pulse, float energy);
  void drawSparks(M5Canvas& canvas, float pulse);
  void buildWarp(float pulse);

  const ArtRecipe& recipe_;
  fx::BeatTracker beat_;
  float time_ = 0.0f;
  float waves_[kWaves] = {9.0f, 9.0f, 9.0f, 9.0f};  // seconds since each recent beat
  float drift_ = 0.0f;                               // the slow wave in quiet music
  float tint_[3] = {1.0f, 1.0f, 1.0f};
  float calmPhase_ = 0.0f;  // seconds since the last calm glow
  int calmCount_ = 0;
  // Shared by every Living Art show (only one shows at a time): internal
  // memory on the watch is tight.
  static Spark sparks_[kSparks];
  uint32_t seed_ = 1;
  bool ready_ = false;
  int width_ = 0, height_ = 0;
  // Light for each of the 256 kinds of pixel (4 brightness classes x 64
  // positions), red, green and blue, in sixteenths (16 = as painted).
  static uint8_t light_[256][3];
  // This frame's bends: scale toward the centre by distance (squared), and
  // the eye's twist, which eases from still to the ring's full turn.
  static constexpr int kRadial = 512;
  static constexpr int kTwist = 64;
  static float radial_[kRadial];
  static float twistCos_[kTwist];
  static float twistSin_[kTwist];
  float radialMax2_ = 1.0f;
};
