// The Santa Rampage light shows (December 2026), for Boise's costumed bar
// crawl and the Hot Santa Rave: Christmas, but make it a rave. All twelve
// hit on the kick; spins stay steady and the beat drives size, colour and
// flashes, as the rest of the Party Puck's shows do.
#pragma once

#include "fx/beat.h"
#include "fx/shake.h"
#include "patterns/Pattern.h"

// What every Rampage show shares: a beat tracker and the time.
class RampageShow : public Pattern {
 public:
  bool usesAudio() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 protected:
  virtual void start() {}
  virtual void draw(M5Canvas& canvas, const FrameInfo& frame) = 0;
  fx::BeatTracker beat_;
  float time_ = 0.0f;
  // Beats, or in a quiet room or a breakdown a soft one every 0.6 s, so the
  // show keeps moving: ticks_ counts them, tick_ is true in the frame one
  // lands, sinceTick_ is seconds since the last, pulse_ throbs with them.
  uint32_t ticks_ = 0;
  bool tick_ = false;
  float sinceTick_ = 0.0f;
  float sinceBeat_ = 10.0f;
  float pulse_ = 0.0f;
};

// A red present with a gold bow that bounces on the kick. Every eight beats
// the lid blows off and the gift pops out, censored. By request.
class BoxPattern : public RampageShow {
 public:
  const char* name() const override { return "Dick in a Box"; }

 protected:
  void start() override;
  void draw(M5Canvas& canvas, const FrameInfo& frame) override;
  float pop_ = 0.0f;   // 0 shut, 1 popped out
  float lid_ = 0.0f;   // how high the lid is
};

// A mirror-ball Christmas bauble, its facets glinting as it turns, throwing
// flecks of light on every kick.
class OrnamentPattern : public RampageShow {
 public:
  const char* name() const override { return "Disco Ornament"; }

 protected:
  void draw(M5Canvas& canvas, const FrameInfo& frame) override;
  float turn_ = 0.0f;
};

// A yule log fire that roars up on each kick, sparks flying.
class YuleLogPattern : public RampageShow {
 public:
  const char* name() const override { return "Yule Log Inferno"; }

 protected:
  void draw(M5Canvas& canvas, const FrameInfo& frame) override;
  float roar_ = 0.0f;
};

// A snow globe: the kick blasts the snow up, and it settles in the
// breakdowns. Shake the watch to stir it too.
class SnowGlobePattern : public RampageShow {
 public:
  const char* name() const override { return "Snow Globe Rave"; }
  bool usesMotion() const override { return true; }

 protected:
  void start() override;
  void draw(M5Canvas& canvas, const FrameInfo& frame) override;
  static constexpr int kFlakes = 90;
  float x_[kFlakes], y_[kFlakes], vx_[kFlakes], vy_[kFlakes];
  fx::ShakeMeter shake_;
};

// Big old-fashioned bulbs on a wire round the edge, chasing on the beat.
class LightStrandPattern : public RampageShow {
 public:
  const char* name() const override { return "Light Strand"; }

 protected:
  void draw(M5Canvas& canvas, const FrameInfo& frame) override;
  float turn_ = 0.0f;
};

// A red and white peppermint spiral, turning steadily, swelling on the kick.
class CandyCanePattern : public RampageShow {
 public:
  const char* name() const override { return "Candy Cane Hypno"; }

 protected:
  void draw(M5Canvas& canvas, const FrameInfo& frame) override;
  float turn_ = 0.0f;
};

// Krampus in the dark: glowing red eyes that blink on the beat, horns, and
// now and then a whisper of who's been naughty.
class KrampusPattern : public RampageShow {
 public:
  const char* name() const override { return "Krampus Eyes"; }

 protected:
  void draw(M5Canvas& canvas, const FrameInfo& frame) override;
};

// The Grinch's heart grows three sizes, one a beat, then bursts.
class GrinchHeartPattern : public RampageShow {
 public:
  const char* name() const override { return "Grinch Heart"; }

 protected:
  void draw(M5Canvas& canvas, const FrameInfo& frame) override;
  float size_ = 1.0f;
};

// An ugly Christmas sweater: knitted bands of reindeer, snowflakes and trees
// that scroll by, the colours swapping on the kick.
class SweaterPattern : public RampageShow {
 public:
  const char* name() const override { return "Ugly Sweater"; }

 protected:
  void draw(M5Canvas& canvas, const FrameInfo& frame) override;
  float scroll_ = 0.0f;
};

// Santa's belly, belt and all, jiggling on every bass hit.
class BellyPattern : public RampageShow {
 public:
  const char* name() const override { return "Santa's Belly"; }

 protected:
  void start() override;
  void draw(M5Canvas& canvas, const FrameInfo& frame) override;
  float wobble_ = 0.0f, speed_ = 0.0f;  // a spring the kick sets going
};

// Reindeer galloping across the night sky in step with the music, Rudolph's
// nose leading.
class StampedePattern : public RampageShow {
 public:
  const char* name() const override { return "Reindeer Stampede"; }

 protected:
  void draw(M5Canvas& canvas, const FrameInfo& frame) override;
  float run_ = 0.0f;
};

// A present that unwraps itself a little each beat, until it bursts.
class UnwrapPattern : public RampageShow {
 public:
  const char* name() const override { return "Unwrap Me"; }

 protected:
  void draw(M5Canvas& canvas, const FrameInfo& frame) override;
  float undone_ = 0.0f;
};

// "I DO IT FOR MY HO HO HO'S", each HO jumping on its beat, then every four
// beats it flips to Santa in shades dancing: raise the roof, knee up, hips
// swaying. Back and forth all night, on black so it floats.
class HoHoPattern : public RampageShow {
 public:
  const char* name() const override { return "Ho Ho Ho's"; }

 protected:
  void start() override;
  void draw(M5Canvas& canvas, const FrameInfo& frame) override;
  void drawWords(M5Canvas& canvas, float p);
  void drawSanta(M5Canvas& canvas, float p, float dt, bool enhanced);
  float flip_ = 1.0f;   // 0 just after a flip, growing to 1
  int card_ = 0;        // 0 the words, 1 Santa
  float arms_ = 0.0f;   // 0 arms down and out, 1 raised
  float sway_ = 0.0f;   // hips, -1 to 1
  float flop_ = 0.0f;   // the hat's tip, lagging the sway
};

// A leg lamp: fishnet leg, black heel, fringed shade, glowing warm on every
// kick. Every eight beats it turns into a kickline of four lamps doing the
// can-can, and every sixteen it wins a major award.
class LegLampPattern : public RampageShow {
 public:
  const char* name() const override { return "Leg Lamp"; }

 protected:
  void draw(M5Canvas& canvas, const FrameInfo& frame) override;
  float kick_[4] = {};  // each dancer's kick, 0 down to 1 up
};
