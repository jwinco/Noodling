// The DJ booth's shows (update 54). Each is a beat show on its own: it keeps
// time with the kick, ticks softly in silence, and moves through its scenes
// every few bars. The phone page's DJ Booth card can also steer them on every
// crew Puck at once, through the Dj cue (fx/swarm.h): pick a scene, a colour,
// the drop, a strobe or a breakdown. PartyInfo carries the newest command.
#pragma once

#include <cstdint>

#include "patterns/rampage/RampageShows.h"

class DjShow : public RampageShow {
 public:
  bool obeysDj() const override { return true; }

 protected:
  void start() final;
  void draw(M5Canvas& canvas, const FrameInfo& frame) final;
  virtual void startShow() {}
  virtual void drawShow(M5Canvas& canvas, const FrameInfo& frame) = 0;
  virtual int sceneCount() const = 0;
  virtual int beatsPerScene() const { return 32; }
  virtual void sceneChanged() {}

  int scene_ = 0;            // the scene showing
  float sceneTime_ = 0.0f;   // seconds since it began
  float hue_ = 0.0f;         // the show's colour now, eased toward hueTarget_
  float hueTarget_ = 0.0f;
  float drop_ = 0.0f;        // 1 at the drop, fading over two seconds
  float calm_ = 0.0f;        // 1 in a breakdown
  float baseHue_ = 0.0f;     // where the colour starts

 private:
  void obey(int command);
  bool djScene_ = false, djColour_ = false, calmOn_ = false;
  float strobe_ = 0.0f;
  uint32_t seenDj_ = 0;
  bool seenSet_ = false;
};

// N2N (126): for the DJ N2N, headlining the Hot Santa Rave. He plays long,
// joyful house sets and runs a label called Dance Therapy, so: his name in
// neon tubes over a heartbeat line that spikes with the kick (Neon), a
// heart that beats and sends rings out (Dance Therapy), a striped sunset
// between swaying palms (Sunset) and neon frames flying out of the middle
// (Tunnel). Original lettering, not his logo.
class N2NPattern : public DjShow {
 public:
  const char* name() const override { return "N2N"; }

 protected:
  void startShow() override;
  void drawShow(M5Canvas& canvas, const FrameInfo& frame) override;
  int sceneCount() const override { return 4; }

 private:
  void drawName(M5Canvas& c, float cx, float cy, float h, float glow);
  void drawHeartbeat(M5Canvas& c, float cx, float cy, float R, float p);
  void drawTherapy(M5Canvas& c, float cx, float cy, float R, float p);
  void drawSunset(M5Canvas& c, float cx, float cy, float R, float p);
  void drawTunnel(M5Canvas& c, float cx, float cy, float R, float p);
  static constexpr int kBeats = 8;
  float beatAt_[kBeats] = {};  // when the last few kicks landed, for the heartbeat line
  int nextBeat_ = 0;
  static constexpr int kRings = 8;
  float ringAt_[kRings] = {};  // when each ring was sent out
  int nextRing_ = 0;
};

// Rampage DJ (127): the Santa Rampage as a DJ's light show, in six scenes the
// DJ can call up: a sleigh crossing the moon, HO HO HO, a candy cane spiral,
// a snowstorm that bursts out on the kick, presents that pop, and SANTA
// RAMPAGE in lights. On its own it moves on every four bars.
class RampageDjPattern : public DjShow {
 public:
  const char* name() const override { return "Rampage DJ"; }

 protected:
  void drawShow(M5Canvas& canvas, const FrameInfo& frame) override;
  int sceneCount() const override { return 6; }
  int beatsPerScene() const override { return 16; }

 private:
  void drawSleigh(M5Canvas& c, float cx, float cy, float R, float p);
  void drawHoHoHo(M5Canvas& c, float cx, float cy, float R, float p);
  void drawCane(M5Canvas& c, float cx, float cy, float R, float p);
  void drawStorm(M5Canvas& c, float cx, float cy, float R, float p);
  void drawPresents(M5Canvas& c, float cx, float cy, float R, float p);
  void drawSign(M5Canvas& c, float cx, float cy, float R, float p);
};

// Santa Strip (128): Santa at a pole, taking it off one piece every two bars:
// the hat goes flying, then the coat (hairy chest and braces), then the
// trousers (heart boxers and stripy socks), a NAUGHTY bar for the big finish
// under a shower of candy canes, then he's dressed again. Cheeky, not rude.
// The DJ's scenes jump straight to a stage.
class SantaStripPattern : public DjShow {
 public:
  const char* name() const override { return "Santa Strip"; }

 protected:
  void startShow() override;
  void drawShow(M5Canvas& canvas, const FrameInfo& frame) override;
  int sceneCount() const override { return 6; }
  int beatsPerScene() const override { return 8; }
  void sceneChanged() override;

 private:
  void drawSanta(M5Canvas& c, float cx, float cy, float k, float p);
  float sway_ = 0.0f;
  float toss_ = 1.0f;  // 0 when a piece comes off, then flying away to 1
};
