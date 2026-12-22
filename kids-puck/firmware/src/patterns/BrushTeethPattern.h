#pragma once

#include <cstdint>

#include "fx/brush.h"
#include "fx/shake.h"
#include "patterns/Pattern.h"

// Brush Teeth (Kids Puck, update 11), first in Bedtime: two minutes of
// brushing with Dusty. Tap the big toothbrush to start. A picture of a mouth
// shows which corner to brush (it glows, and its teeth sparkle as the 30
// seconds go by); a rainbow ring round the edge fills up; Dusty brushes its
// own teeth at the top, foamier the more the watch moves on the brushing arm.
// A chirp and a tap of the buzzer move on to the next corner. A tune plays all
// the way through. At the end: a fanfare, a buzz, and a gold star to keep
// (counted, saved as "brushStars"). No words needed, for Bjorn.
//
// Not beat-reactive, on purpose (like Sleepy Sheep and the Clock): it is a
// timer for a routine, and the microphone stays off.
class BrushTeethPattern : public Pattern {
 public:
  const char* name() const override { return "Brush Teeth"; }
  bool usesMotion() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  void drawMouth(M5Canvas& c, float cx, float cy, float R) const;
  void drawMoth(M5Canvas& c, float x, float y, float r, bool brushing) const;
  void drawStar(M5Canvas& c, float x, float y, float r, uint16_t colour) const;
  void drawBrush(M5Canvas& c, float x, float y, float len, float angle, bool flip = false) const;

  fx::BrushTimer timer_;
  fx::ShakeMeter shake_;
  float time_ = 0.0f;
  float doneT_ = 0.0f;    // seconds since finishing
  float zoneFlash_ = 0.0f;  // a glow when a new corner starts
  float tuneGap_ = 0.0f;  // seconds before the tune starts again
  // Update 26: a crumb on each tooth of the corner being brushed, popped
  // one by one as it is brushed, or by a tap. Bit per tooth (row * 8 + i).
  uint16_t popped_ = 0;
  float popT_[16] = {};   // seconds since each popped, for its burst
  int pops_ = 0;          // popped tonight, shown at the end
  int stars_ = -1;        // stars kept, loaded on first show
  bool wasDown_ = true;
};
