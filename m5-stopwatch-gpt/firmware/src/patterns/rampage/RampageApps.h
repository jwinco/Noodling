// The Santa Rampage's tools (December 2026): the route and who's here, the
// North Pole cue pad, Mistletoe, the Naughty-o-meter and Naughty Dares. The
// Lump of Coal is PotatoPattern(true). All of them throb on the beat.
#pragma once

#include "fx/beat.h"
#include "fx/shake.h"
#include "os/AppKit.h"
#include "patterns/Pattern.h"

// The night: a countdown to the Rampage, then which bar the crawl is at,
// when the sleigh leaves for the next, who in the crew is here and who is
// missing, and the rave's lineup. Tap to change page; on the crew page,
// SLEIGH'S LEAVING rallies everyone.
class RampagePattern : public Pattern {
 public:
  const char* name() const override { return "Rampage"; }
  bool usesAudio() const override { return true; }
  bool usesCrew() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  fx::BeatTracker beat_;
  os::Touches touches_;
  float time_ = 0.0f;
  int page_ = 0;
};

// North Pole Control: the Rampage's swarm cues, one tap for every crew watch
// in range: Ho Ho Ho, Snowstorm, Sleigh's leaving, Spell it out, Rudolph,
// Naughty or Nice. The phone page has the same buttons for the DJ booth.
class NorthPolePattern : public Pattern {
 public:
  const char* name() const override { return "North Pole"; }
  bool usesAudio() const override { return true; }
  bool usesCrew() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  fx::BeatTracker beat_;
  os::Touches touches_;
  float time_ = 0.0f;
  int sent_ = 0;
  float sentAge_ = 10.0f;
  int word_ = 0;  // the word Spell sends next
};

// Mistletoe: hold it up. When another crew Puck showing Mistletoe comes
// right up close, mistletoe drops on both screens. A kiss, a hug or a high
// five: their call, and a tap waves it off.
class MistletoePattern : public Pattern {
 public:
  const char* name() const override { return "Mistletoe"; }
  bool usesAudio() const override { return true; }
  bool usesCrew() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  fx::BeatTracker beat_;
  os::Touches touches_;
  float time_ = 0.0f;
  float drop_ = 0.0f;           // 0 hanging, 1 dropped
  float wavedFor_ = 0.0f;       // seconds left of "waved off"
  char waved_[16] = "";         // whom it was waved off with
};

// The Naughty-o-meter: dance harder, get naughtier. Tap for a verdict.
class NaughtyMeterPattern : public Pattern {
 public:
  const char* name() const override { return "Naughty-o-meter"; }
  bool usesAudio() const override { return true; }
  bool usesMotion() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  fx::BeatTracker beat_;
  fx::ShakeMeter shake_;
  os::Touches touches_;
  float time_ = 0.0f;
  float level_ = 0.3f;     // 0 angelic to 1 Krampus
  float judging_ = -1.0f;  // seconds into a verdict, or -1
  float verdict_ = 0.0f;
};

// Naughty Dares: shake or tap for a dare (the spicy deck too, if Spicy dares
// is on). Hold for Secret Santa roulette: it picks someone in the crew.
class DaresPattern : public Pattern {
 public:
  const char* name() const override { return "Naughty Dares"; }
  bool usesAudio() const override { return true; }
  bool usesMotion() const override { return true; }
  bool usesCrew() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  fx::BeatTracker beat_;
  fx::ShakeMeter shake_;
  os::Touches touches_;
  float time_ = 0.0f;
  int dare_ = 0;
  float flip_ = 1.0f;      // the card turning over, 0 to 1
  float wait_ = 0.0f;      // a pause so one shake deals one dare
  float spin_ = -1.0f;     // seconds into the roulette, or -1
  int picked_ = 0;
  uint32_t seed_ = 1;
};
