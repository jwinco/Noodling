#pragma once

#include "fx/beat.h"
#include "fx/chirp.h"
#include "fx/critter.h"
#include "fx/shake.h"
#include "os/AppKit.h"
#include "patterns/Pattern.h"

// Dusty: a pet that lives on the watch. A fluffy, glowing playa dust moth,
// painted pixel by pixel for the OLED: a fur ball lit from above with
// glowing, colour-shifting fur tips, huge glossy eyes with real highlights,
// feathery antennae and little moth wings. Cute at first glance, then a
// little off: its eyes don't match and one wanders, now and then it blinks
// sideways with a milky inner lid, its legs have one joint too many, and
// sometimes it smiles with far too many tiny teeth.
//
// It hatches from an egg (tap it five times) and grows from Grub to Dust Moth
// to Elder. Its eyes follow your finger; stroke it and it purrs, its fur
// rippling; tap it to pet it (now and then it nips). Tilt the watch and it
// walks to the low side; shake it and it gets dizzy. Music makes it dance:
// a steady sway and fluttering wings, with its fur tips, antennae and pupils
// flaring on the beat. Left in quiet it dozes off. Coming back after a while
// away, it greets you. Its care buttons (feed, water, play, sleep) are always
// there in an arc round the bottom, each a picture in its own colour with a
// ring showing how full that need is (update 50, from the Kids Puck); a tap
// anywhere else pets it. You see it eat, drink, play with a ball and get
// tucked in. Its life is in fx/critter.h; it saves itself on the watch and
// catches up the time away from the clock.
class DustyPattern : public Pattern {
 public:
  const char* name() const override { return "Gizmoth"; }
  bool usesAudio() const override { return true; }
  bool usesMotion() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

  // For the Gizmoth page in Settings (update 50): put it back as it was
  // after the watch has been wiped, or skip ahead. Each saves at once.
  // Its stage, age and bond, as words: "Dust Moth, 2 days, bestie".
  static void describe(char* out, size_t size);
  // Grub, Dust Moth, Elder in turn (an egg hatches as a grub).
  static void nextStage();
  // Food, water, fun and rest all full, and not sulking.
  static void fillUp();
  // A new egg, to hatch again. Its bond and memories go with the old one.
  static void newEgg();

 private:
  // Plays one of its sounds, if pet sounds are on and the watch isn't Silent.
  void chirp(fx::PetSound sound);
  bool soundOn_ = false;
  int soundBuf_ = 0;
  int8_t sound_[2][fx::kChirpMaxSamples];  // two, so a new sound never overwrites one playing
  void catchUp(const FrameInfo& frame);
  void save();
  void react(fx::CritterReaction r);
  void handleTouch(const FrameInfo& frame, float cx, float cy, float R, float bx, float by, float rb);
  void drawHearts(M5Canvas& c, float x, float y, float pulse);
  void spawnMinis();
  void updateMinis(float dt, const FrameInfo& frame, float cx, float cy, float R);
  void drawMinis(M5Canvas& c, float rb, float pulse);
  void drawSantaHat(M5Canvas& c, float x, float y, float rb);
  void drawButtons(M5Canvas& c, float cx, float cy, float R, float pulse);
  void drawIcon(M5Canvas& c, int which, float x, float y, float r, float k);
  void runProp();
  void drawProps(M5Canvas& c, float cx, float cy, float R, float bx, float by, float rb);
  void drawEgg(M5Canvas& c, float x, float y, float r, float pulse);
  void drawWings(M5Canvas& c, float x, float y, float rb, float pulse);
  void drawLegs(M5Canvas& c, float x, float y, float rb);
  void drawFur(M5Canvas& c, float x, float y, float rb, float pulse);
  void drawEye(M5Canvas& c, float x, float y, float er, float pulse, float irisHue, float gazeX, float gazeY,
               float lid, float membrane, bool innerOnRight);
  void drawFace(M5Canvas& c, float x, float y, float rb, float pulse);
  void drawAntennae(M5Canvas& c, float x, float y, float rb, float pulse);
  void drawMotes(M5Canvas& c, float x, float y, float rb, float pulse);

  fx::BeatTracker beat_;
  fx::ShakeMeter shake_;
  os::Touches touches_;
  float time_ = 0.0f;
  float dt_ = 0.0f;
  float sinceBeat_ = 99.0f;
  float dizzy_ = 0.0f;      // seconds left of being dizzy
  float reaction_ = 0.0f;   // seconds left of showing the last reaction
  fx::CritterReaction last_ = fx::CritterReaction::None;
  float hatchBurst_ = 0.0f;  // seconds since hatching, while the shell flies
  float sinceSave_ = 0.0f;
  float mutterAt_ = 0.0f;
  uint32_t mutter_ = 0;
  float wobble_ = 0.0f;     // a jolt from a tap, dying away
  float hud_ = 0.0f;        // seconds left of the care buttons at full brightness
  float pressed_[4] = {};   // seconds left of each button's press bounce
  // What it was just given, shown as a picture (update 50): food eaten bite
  // by bite, a glass tipped up and drained, or either turned down when full.
  enum class Prop : uint8_t { None, Food, FoodNo, Glass, GlassNo };
  Prop prop_ = Prop::None;
  float propT_ = 0.0f;      // seconds since it was given
  int propFood_ = 0;        // which food
  int propSounds_ = 0;      // munches or slurps played so far
  int lastCare_ = -1;       // the button last pressed, for "no thank you"
  float play_ = 0.0f;       // seconds left of bouncing the ball
  float blanket_ = 0.0f;    // 0 off to 1 tucked in
  float sunT_ = 0.0f;       // seconds left of the morning sun
  bool wasAsleep_ = false;
  float posX_ = 0.0f, velX_ = 0.0f;  // walking to the low side, pixels from the middle
  float stride_ = 0.0f;     // walking phase
  float gazeX_ = 0.0f, gazeY_ = 0.0f;  // where it looks, -1 to 1
  float lookAt_ = 0.0f;     // seconds left of looking at a finger
  float lookX_ = 0.0f, lookY_ = 0.0f;
  float strokeLen_ = 0.0f;  // how far a finger has stroked it, pixels
  float happy_ = 0.0f;      // 0 to 1, after stroking: eyes squint, fur ripples
  float rippleAt_ = 0.0f;   // the angle the last stroke ran past
  float idle_ = 0.0f;       // seconds with no touch and no music
  float doze_ = 0.0f;       // 0 awake to 1 dozing
  float greet_ = 0.0f;      // seconds left of greeting you back
  float blinkAt_ = 2.0f, blinkT_ = -1.0f;   // next blink, and how far into one
  float lazyAt_ = 5.0f;     // when the wandering eye next drifts
  float lazy_ = 0.0f;
  float membraneAt_ = 9.0f, membraneT_ = -1.0f;  // the sideways inner-lid blink
  float grinAt_ = 25.0f, grin_ = 0.0f;           // the too-many-teeth smile
  float flutter_ = 0.0f;    // wing phase
  float wingsOpen_ = 0.0f;  // 0 folded to 1 open
  int prevX_ = -1, prevY_ = -1;
  // Update 32: tickles, hearts, and asking for its favourite.
  int tickleFlips_ = 0, tickleDir_ = 0;  // direction changes of a rubbing finger
  float tickleFor_ = 0.0f;   // seconds left to make the next one
  float tickleRun_ = 0.0f;   // pixels moved since the last change
  float giggle_ = 0.0f;      // seconds left of giggling
  struct Heart {
    float x = 0.0f, y = 0.0f, drift = 0.0f, life = 0.0f;
  };
  Heart hearts_[8];
  float heartsFrom_ = 0.0f;  // seconds left of sending hearts up
  float heartGap_ = 0.0f;
  char favText_[32] = "";
  // Update 34: the gremlin rules and Easter eggs.
  int localHour_ = -1, localMinute_ = 0;  // the watch's time, -1 if unknown
  bool december_ = false;
  float dazzle_ = 0.0f;   // seconds left of hiding from a bright light
  float flash_ = 0.0f;    // seconds left of the camera flash
  float changeT_ = 0.0f;  // seconds into turning gremlin, 0 when not
  float lastBx_ = 0.0f, lastBy_ = 0.0f;
  struct Mini {
    float x = 0.0f, y = 0.0f, vx = 0.0f, vy = 0.0f, life = 0.0f, phase = 0.0f, pop = 0.0f;
  };
  Mini minis_[6];
};
