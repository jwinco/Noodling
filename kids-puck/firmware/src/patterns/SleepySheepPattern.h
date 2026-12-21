#pragma once

#include <cstdint>

#include "patterns/Pattern.h"

// Bedtime (Kids Puck update 7, the owner: "make the bedtime something more
// bedtime-ish"): counting sheep. A calm night over a dark blue hill, the
// moon, twinkling stars; one fluffy sheep at a time trots up and hops a
// little fence, and a big soft number counts them. A lullaby plays when it
// opens. A tap sends a shooting star. Everything dims slowly over the first
// three minutes and the sheep slow down, to settle into sleep.
//
// Not beat-reactive, on purpose (like the Clock, Breathe and Learn): it is
// for going to sleep, and the microphone stays off.
class SleepySheepPattern : public Pattern {
 public:
  const char* name() const override { return "Sleepy Sheep"; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  void drawSheep(M5Canvas& c, float x, float y, float r, float step, bool jumping, float dim) const;

  float time_ = 0.0f;
  float sheepT_ = 0.0f;   // 0 to 1 across the screen
  int count_ = 0;
  bool counted_ = false;  // this sheep has been counted
  float shootT_ = -1.0f;  // seconds into a shooting star, or below 0
  float shootX_ = 0.0f, shootY_ = 0.0f;
  bool wasDown_ = true;
  float hurry_ = 0.0f;     // a tap: this sheep hurries and hops high (update 16)
  float popT_ = 0.0f;      // the count's number swells as a sheep is counted
  bool tapped_ = false;    // tapped since it opened (the "tap me" ring goes)
  bool together_ = false;  // the other kid's watch is counting too (update 9)
  char friendName_[16] = "";
};
