#pragma once

#include "fx/beat.h"
#include "fx/critter.h"
#include "fx/shake.h"
#include "os/AppKit.h"
#include "patterns/Pattern.h"

// Dusty, Kids Puck edition: the Party Puck's moth made kind and noisy for
// Bjorn (4) and Artemis (7). Matching eyes, a big smile, no biting, and a
// sound for everything: it chirps, purrs, giggles when tickled, munches,
// gulps, sings Jingle Bells or Twinkle Twinkle when you play, hums a lullaby
// at bedtime, snores, and says what it's thinking in its own babble. It
// greets the watch's owner by name. The care buttons are pictures (apple,
// water drop, music note, moon), so it needs no reading. The model for each
// child's own creature to come. Big, with four big buttons always showing
// in an arc round the bottom (tap areas bigger than they look), and a tap
// anywhere else pets it.
//
// The Party Puck's notes follow. A pet that lives on the watch. A fluffy, glowing playa dust moth,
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
// away, it greets you. Tap the space around it for its care buttons (feed,
// water, play, sleep). Its life is in fx/critter.h; it saves itself on the
// watch and catches up the time away from the clock.
class DustyPattern : public Pattern {
 public:
  const char* name() const override { return "Dusty"; }
  bool usesAudio() const override { return true; }
  bool usesMotion() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

  // For the grown-ups page in Settings (update 3): put Dusty back as it was
  // after the watch has been wiped, or get it ready for Christmas morning.
  // Each saves at once.
  // Its stage and age, as words: "Moth, 2 days old".
  static void describe(char* out, size_t size);
  // Baby, Moth, Big Moth in turn (an egg hatches as a baby).
  static void nextStage();
  // A day older.
  static void addDay();
  // Food, water, fun and rest all full, and not lonely.
  static void fillUp();
  // A new egg, to hatch again.
  static void newEgg();

 private:
  void catchUp(const FrameInfo& frame);
  void save();
  void react(fx::CritterReaction r);
  void handleTouch(const FrameInfo& frame, float cx, float cy, float R, float bx, float by, float rb);
  void drawButtons(M5Canvas& c, float cx, float cy, float R, float pulse);
  void drawIcon(M5Canvas& c, int which, float x, float y, float r, float k);
  void drawEgg(M5Canvas& c, float x, float y, float r, float pulse);
  void drawWings(M5Canvas& c, float x, float y, float rb, float pulse);
  void drawLegs(M5Canvas& c, float x, float y, float rb);
  void drawFur(M5Canvas& c, float x, float y, float rb, float pulse);
  void drawEye(M5Canvas& c, float x, float y, float er, float pulse, float irisHue, float gazeX, float gazeY,
               float lid, float membrane, bool innerOnRight);
  void drawFace(M5Canvas& c, float x, float y, float rb, float pulse);
  void drawAntennae(M5Canvas& c, float x, float y, float rb, float pulse);
  void drawMotes(M5Canvas& c, float x, float y, float rb, float pulse);
  void runProp(float cx, float cy, float R, float bx, float by, float rb);
  void drawProps(M5Canvas& c, float cx, float cy, float R, float bx, float by, float rb);

  // What it was just given, shown as a picture (update 3): food eaten bite
  // by bite, a glass tipped up and drained, or either one turned down when
  // it is full.
  enum class Prop : uint8_t { None, Food, FoodNo, Glass, GlassNo, Bottle, Diaper };
  Prop prop_ = Prop::None;
  float propT_ = 0.0f;      // seconds since it was given
  int propFood_ = 0;        // which food
  int propSounds_ = 0;      // munches or gulps played so far
  int lastCare_ = -1;       // the button last pressed, for "I'm full"
  bool chewing_ = false, sipping_ = false;
  float blanket_ = 0.0f;    // 0 off to 1 tucked in
  float sunT_ = 0.0f;       // seconds left of the morning sun
  bool wasAsleep_ = false;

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
  const char* name_ = "";   // the watch's owner, to greet
  float singing_ = 0.0f;    // 1 while it sings a song
  float snoreAt_ = 6.0f;    // when it next snores, asleep
  float flutter_ = 0.0f;    // wing phase
  float wingsOpen_ = 0.0f;  // 0 folded to 1 open
  int prevX_ = -1, prevY_ = -1;
};
