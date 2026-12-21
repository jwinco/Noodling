// Turntable (133, update 57): a DJ's deck seen from above, spinning at a
// steady 33 1/3. The owner asked for "a spinning turntable, make it look
// really good, it needs to be clear that it's a DJ setup". Three scenes:
//  - Vinyl: a black record with its sheen, grooves and the gaps between
//    tracks, a label reading DJ, strobe dots round the platter, the tone
//    arm with its needle working inward, a pitch fader and start button.
//    The grooves already played glow in the show's colour with the music,
//    and every kick sends a ring of light out from the needle.
//  - Coloured vinyl: a see-through coloured record lit from below, the
//    grooves split into bands that light with the bass, mids and highs.
//  - Jog wheel: a club CD deck's jog, brushed metal turning round a screen
//    with the tempo, a ring that counts the beats of the bar, a light ring
//    round its edge and PLAY and CUE buttons.
// The record is painted per pixel in 2 x 2 squares from look-up tables of
// each square's radius and angle (members, so they live in PSRAM with the
// pattern). It turns at one steady speed whatever the music: the beat
// drives light and colour, never the spin. A DjShow, so the DJ booth can
// pick its scene and colour, drop and strobe it.
#pragma once

#include <cstdint>

#include "patterns/dj/DjShows.h"

class TurntablePattern : public DjShow {
 public:
  const char* name() const override { return "Turntable"; }

 protected:
  void startShow() override;
  void drawShow(M5Canvas& canvas, const FrameInfo& frame) override;
  int sceneCount() const override { return 3; }

 private:
  void build(int width, int height);
  void listen(const FrameInfo& frame);
  void paint(M5Canvas& c, float R);
  void drawDeck(M5Canvas& c, float cx, float cy, float R);
  void drawArm(M5Canvas& c, float cx, float cy, float R);
  void drawJog(M5Canvas& c, float cx, float cy, float R);
  void drawLabel(M5Canvas& c, float cx, float cy, float R);

  static constexpr int kMaxSide = 236;  // squares across: a 468 px canvas, halved, rounded up
  static constexpr int kOutside = 255;  // radius index of a square off the platter
  uint8_t radius_[kMaxSide * kMaxSide] = {};
  uint8_t angle_[kMaxSide * kMaxSide] = {};
  int side_ = 0, builtW_ = 0, builtH_ = 0;

  static constexpr int kBands = 8;
  float levels_[kBands] = {};
  float reference_ = -40.0f;
  float rot_ = 0.0f;       // the record's turn, radians, clockwise
  float needle_ = 0.0f;    // 0 at the outside groove, 1 at the last
  float played_ = 0.0f;   // how bright the played grooves glow
  M5Canvas label_;      // the label's printing, turned with the record
  int labelSize_ = 0;
};
