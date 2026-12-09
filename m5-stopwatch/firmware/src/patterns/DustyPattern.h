#pragma once

#include "fx/beat.h"
#include "fx/critter.h"
#include "fx/shake.h"
#include "os/AppKit.h"
#include "patterns/Pattern.h"

// Dusty: a pet that lives on the watch. A scruffy, slightly-off playa dust
// gremlin with mismatched bloodshot eyes, a crooked antenna whose light
// flashes on the beat, cracked goggles and patchy fur. It hatches from a
// dusty egg (tap it five times), grows from Grub to Gremlin to Elder (a third
// eye, a beard), and needs food, water, sleep and fun; it gets thirsty
// fastest. Music keeps it entertained, and it sways and squashes to the beat.
// Tap it to pet it (sometimes it bites). Shake the watch and it gets dizzy.
// It never dies: left alone for long it goes feral (flies, wild fur, more
// biting) until it is looked after again. Its life is in fx/critter.h; it is
// saved on the watch, and time away is caught up from the clock.
class DustyPattern : public Pattern {
 public:
  const char* name() const override { return "Dusty"; }
  bool usesAudio() const override { return true; }
  bool usesMotion() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  void catchUp(const FrameInfo& frame);
  void save();
  void react(fx::CritterReaction r);
  void drawMeters(M5Canvas& c, float cx, float cy, float R);
  void drawEgg(M5Canvas& c, float x, float y, float r, float pulse);
  void drawCritter(M5Canvas& c, float x, float y, float r, float pulse);
  void drawEye(M5Canvas& c, float x, float y, float r, float pulse, float lid, float blink, bool bloodshot,
               float gazeX, float gazeY);

  fx::BeatTracker beat_;
  fx::ShakeMeter shake_;
  os::Touches touches_;
  float time_ = 0.0f;
  float sinceBeat_ = 99.0f;
  float dizzy_ = 0.0f;       // seconds left of being dizzy
  float reaction_ = 0.0f;    // seconds left of showing the last reaction
  fx::CritterReaction last_ = fx::CritterReaction::None;
  float hatchBurst_ = 0.0f;  // seconds since hatching, while the shell flies
  float sinceSave_ = 0.0f;
  float mutterAt_ = 0.0f;
  uint32_t mutter_ = 0;
  float blinkL_ = 0.0f, blinkR_ = 0.0f, blinkTop_ = 0.0f;  // seconds until each eye next blinks
  float wobble_ = 0.0f;      // the egg's or body's jolt from a tap
};
