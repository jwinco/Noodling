#pragma once

#include "fx/beat.h"
#include "fx/critter.h"
#include "fx/dustylife.h"
#include "fx/petlink.h"
#include "fx/shake.h"
#include "fx/sound.h"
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

  // For the grown-ups' phone page (update 5; on the watch's Settings in
  // update 3): put Dusty back as it was after the watch has been wiped, or
  // get it ready for Christmas morning. Each saves at once.
  // One line for the phone: "dusty stage=Moth|days=5.2|food=80|...".
  static void phoneStatus(char* out, size_t size);
  // Hatched and `days` old; the tricks and milestones up to then go
  // quietly into its book.
  static void setAgeDays(float days);
  // Food, water, fun, rest and a clean diaper, and not lonely.
  static void fillUp();
  // A new egg, to hatch again, with an empty book (and no name yet).
  static void newEgg();

  // Update 13: its name ("Dusty" until one is given), saved as "petName".
  // The watch asks for one a few seconds after it hatches: App sees
  // wantsName() once and opens the name screen, then calls setName.
  static const char* petName();
  static void setPetName(const char* name);  // empty: back to "Dusty"
  static bool wantsName();                   // true once, when it's time to ask
  static void askForName();                  // ask again (Settings, Pet name)
  // Update 27: the bedtime routine (RoutinePaint.inc): bath, brush, story,
  // bed, then Sleepy Sheep; or only the brushing (Brush Teeth).
  static void startRoutine(bool brushOnly);
  static bool wantsSheep();                  // true once, when the routine is done

  // Update 16: which creature this watch has, saved as "creature": 0 Dusty
  // the moth, 1 Paws (Artemis's cat with crow wings), 2 Lady (Bjorn's
  // orange cat, update 20). Same life underneath.
  static int creature();
  static void setCreature(int kind);
  static const char* creatureName(int kind);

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

  // Update 5: growing up over two weeks (fx/dustylife.h). What it's doing
  // besides being looked after: a trick (the star button), a game (the play
  // button, taking turns with songs), a party for a milestone, opening the
  // day's surprise (the present), or showing its book (the book button).
  enum class Act : uint8_t { None, Trick, Game, Party, Surprise, Book, Routine };  // Routine: update 27
  void startAct(Act a, int which);
  void runLife(const FrameInfo& frame);
  bool lifeTouch(float tx, float ty, float cx, float cy, float R, float bx, float by, float rb);
  void runAct(float cx, float cy, float R, float* bx, float* by, float* rb);
  void drawActBehind(M5Canvas& c, float cx, float cy, float R, float bx, float by, float rb);
  void drawActFront(M5Canvas& c, float cx, float cy, float R, float bx, float by, float rb);
  void drawLifeButtons(M5Canvas& c, float cx, float cy, float R, float bx, float by, float rb);
  void drawBook(M5Canvas& c, float cx, float cy, float R);
  void runRoutineAsk();
  void startRoutineStep(int step);
  void nextRoutineStep();
  void runRoutine(float moved);
  bool routineTouch(const FrameInfo& frame, float cx, float cy, float R, float bx, float by, float rb);
  void drawRoutineFront(M5Canvas& c, float cx, float cy, float R, float bx, float by, float rb);
  void drawStory(M5Canvas& c, float cx, float cy, float R);
  float brushRub_ = 0.0f;   // seconds since the finger last scrubbed
  // Update 37: the pets' own bedtime pictures (bath, brush, towel, story,
  // yawn, asleep), drawn in place of the pet while the routine runs.
  int routinePose() const;
  void drawBedPose(M5Canvas& c, float x, float y, float rb, float pulse);
  float towelAt_ = -1.0f;   // when the bath ended (the towel shows then)
  int bedPose_ = -1, bedFrom_ = -1;
  float bedFade_ = 1.0f;
  float moved_ = 0.0f;      // the watch was wiggled just now
  void drawDusty(M5Canvas& c, float x, float y, float rb, float pulse);
  Act act_ = Act::None;
  float actT_ = 0.0f;       // seconds into it
  int actWhich_ = 0;        // which trick, game, milestone or surprise
  int nextTrick_ = 0, nextGame_ = 0;
  bool songNext_ = true;    // the play button: a song, then a game, in turn
  int page_ = 0;            // the book's page
  float bookIdle_ = 0.0f;
  // The games' own state.
  struct Bubble {
    float x, y, r, born;
    bool live;
  };
  static constexpr int kBubbles = 10;
  Bubble bubbles_[kBubbles] = {};
  float spawnAt_ = 0.0f;
  int popped_ = 0;
  int round_ = 0;           // peekaboo or hide and seek
  float roundT_ = 0.0f;
  int hideAt_ = 0;          // the bush it hides behind
  int shook_ = -1;          // a bush tapped wrongly, shaking
  float shakeT_ = 0.0f;
  bool found_ = false;
  float lifeSaveIn_ = 0.0f;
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
  bool wasBedtime_ = false;     // update 13: it was bedtime last frame
  float awakeAtBedtime_ = 0.0f; // seconds awake during bedtime (it yawns, then goes back to bed)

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

  // Update 16: Paws (PawsPaint.inc). kind_ is the creature being drawn:
  // this watch's own, or a visiting friend's.
  uint8_t kind_ = 0;
  int foodShown(int food) const;  // the food drawn: Paws has its own
  const char* foodName() const;
  bool inNest_ = false;     // Paws sits in its little nest at home
  float flyT_ = -1.0f;      // seconds since it fell asleep on screen (Paws's flight to the lap)
  bool purred_ = false;
  void drawPaws(M5Canvas& c, float x, float y, float rb, float pulse);
  void drawPawsEgg(M5Canvas& c, float x, float y, float r, float pulse);
  void drawYarn(M5Canvas& c, float x, float y, float r, float spin);
  void drawPawsPounce(M5Canvas& c, float x, float y, float size, float t);
  float mouthX_ = 0.0f, mouthY_ = 0.0f;  // where Paws's mouth was last drawn, for its food
  bool drawPawsBedtime(M5Canvas& c, float cx, float cy, float R, float bx, float by, float rb, float pulse);
  bool cat() const { return kind_ == 1 || kind_ == 2 || kind_ == 4; }  // Paws, Lady or Woodies
  // A pet drawn from a kid's pictures (Paws, Lady, Timber, Woodies): it hides a toy
  // in hide and seek and eats from its mouth, not Dusty's way.
  const char* petSays(fx::CritterMood mood, fx::CritterStage stage, uint32_t n) const;
  bool spritePet() const { return kind_ >= 1 && kind_ <= 4; }
  // Lady's voice: her plain meow for chirps and giggles, her two-syllable
  // "hello" meow for hellos (the owner: "2 different meows"). Timber's
  // (update 21): a woof for hellos, "ruff ruff" for chirps and giggles.
  fx::Sound voiced(fx::Sound s) const {
    if (kind_ == 3) {
      if (s == fx::Sound::Hello) return fx::Sound::Woof;
      if (s == fx::Sound::Chirp || s == fx::Sound::Giggle) return fx::Sound::Ruff;
      return s;
    }
    if (kind_ != 2 && kind_ != 4) return s;  // Woodies (update 22) meows too, a lot
    if (s == fx::Sound::Hello) return fx::Sound::MeowHello;
    if (s == fx::Sound::Chirp || s == fx::Sound::Giggle) return fx::Sound::Meow;
    return s;
  }

  // Update 20: Lady (LadyPaint.inc), from Bjorn's 30 pictures. She sits
  // (a rigged picture, like Paws) and changes pose for what she's doing,
  // one pose dissolving into the next.
  void drawLady(M5Canvas& c, float x, float y, float rb, float pulse);
  void drawNameQuestion(M5Canvas& c, float cx, float cy, float R, float pulse);
  bool drawHiddenStart(M5Canvas& c, float x, float y, float r, float pulse);  // HiddenStart.inc
  void drawLadyPounce(M5Canvas& c, float x, float y, float size, float t);
  bool drawLadyBedtime(M5Canvas& c, float cx, float cy, float R, float bx, float by, float rb, float pulse);
  int ladyPoseNow() const;
  // Update 21: Timber (TimberPaint.inc), the family's dog, the same way:
  // a rigged sitting picture (ear perk and head tilt when he listens, jaw
  // for the "oo" and the howl) and 29 poses.
  void drawTimber(M5Canvas& c, float x, float y, float rb, float pulse);
  void drawTimberFetch(M5Canvas& c, float x, float y, float size, float t);
  bool drawTimberBedtime(M5Canvas& c, float cx, float cy, float R, float bx, float by, float rb, float pulse);
  int timberPoseNow() const;
  // Update 22: Woodies (WoodiesPaint.inc), the family's black cat: a rigged
  // sit, the slow blink and meows on the same body, the blep, the couch.
  void drawWoodies(M5Canvas& c, float x, float y, float rb, float pulse);
  void drawWoodiesToy(M5Canvas& c, float x, float y, float size, float t);
  bool drawWoodiesBedtime(M5Canvas& c, float cx, float cy, float R, float bx, float by, float rb, float pulse);
  int woodiesPoseNow() const;
  float listenT_ = -1.0f;            // seconds into a listen (ears up, head on one side), -1 none
  bool heardMusic_ = false;          // music was on last frame: he listens when it starts
  // Lady's and Timber's pose state (only one pet's shows at a time).
  int spPose_ = 0, spFrom_ = 0;  // the pose, and the one fading out
  float spFade_ = 1.0f;            // 0 just changed, 1 done
  float spIdleAt_ = 14.0f;         // when she next grooms, stretches or walks about
  int spIdle_ = -1;                // that idle pose, while it lasts
  float spIdleT_ = 0.0f;
  bool spDish_ = false;            // her pose has its own dish (eating, drinking)
  float spDishX_ = 0.0f, spDishY_ = 0.0f;
  bool drawingGuest_ = false;        // drawing a visiting friend's pet: no pose changes

  // Update 8: visits with the other kid's watch (fx/petlink.h, run by
  // Party). A friend bubble on the left when their watch is close and on
  // its pet screen; tapped, a picker: go visit, or send one of four
  // stickers. Away, an empty nest (tap it to call it home); hosting, both
  // pets side by side, and care for the guest goes back to its own watch.
  void runVisits(const FrameInfo& frame);
  void runBedtime(const FrameInfo& frame);  // update 13
  bool visitTouch(float tx, float ty, float cx, float cy, float R, float bx, float by, float rb);
  bool placeForVisit(float cx, float cy, float R, float* bx, float* by, float* rb);  // false: it's away
  void drawNest(M5Canvas& c, float cx, float cy, float R, float pulse);
  void drawVisitFront(M5Canvas& c, float cx, float cy, float R, float pulse, float by);
  void drawOtherPet(M5Canvas& c, float x, float y, float rb, float pulse, const fx::PetBeacon& who, float lookX);
  void drawSticker(M5Canvas& c, int which, float x, float y, float r, float k);
  void guestAt(float cx, float cy, float R, float by, float* x, float* y, float* rb) const;
  bool petAway() const;
  bool hosting() const;
  fx::PetLink* pets_ = nullptr;
  float heartHue_ = 0.06f;  // the fur's warm heart colour (a guest has its own)
  float hostShift_ = 0.0f;  // 0 alone to 1 moved over for a guest
  bool picker_ = false;
  float pickerT_ = 0.0f;
  int stickerIn_ = -1, stickerOut_ = -1;  // a sticker arriving, or just sent
  float stickerInT_ = 0.0f, stickerOutT_ = 0.0f;
  char stickerFrom_[fx::kCrewNameLength + 1] = "";
  bool friendWasHere_ = false;
  bool needLow_[4] = {};    // update 10: each need already low (buzzed once)
  bool needsKnown_ = false;
  fx::PetLink::Mine lastMine_ = fx::PetLink::Mine::Home;
  fx::PetLink::Guest lastGuest_ = fx::PetLink::Guest::None;
  float guestHearts_ = 0.0f;  // seconds left of hearts over a patted guest
  float lastGuestY_ = 0.0f;
  // Update 9: dancing in step with the friend's pet (a shared sway clock,
  // radians), and whether both are dancing together just now.
  float danceT_ = 0.0f;
  bool music_ = false;
  bool together_ = false;

  // Update 17 (the owner: "no new menu popped open to facilitate
  // interactions"): playing together during a visit. Four picture buttons in
  // a row at the top on both watches (a hug, catch, a dance, bubbles); either
  // child starts one (fx::PetLink::playTogether) and both pets act it out on
  // the host's screen, and in the thought bubble on the other.
  void startPlay(int kind);
  bool playShowing() const;  // the row of play buttons is up
  void drawPlayButtons(M5Canvas& c, float cx, float cy, float R, float pulse);
  bool playTouch(float tx, float ty, float cx, float cy, float R);
  // How far each pet moves along the gap between them (a share of it) and
  // how high it hops (a share of its body), for the game going on.
  void playOffsets(float* leftDx, float* leftHop, float* rightDx, float* rightHop) const;
  void drawPlayFx(M5Canvas& c, float xl, float xr, float y, float rb);
  int play_ = -1;
  float playT_ = 0.0f;
  int playPops_ = 0;

  // Update 17: disco party (the owner: "a button that allows it to listen to
  // ambient noise and respond to music ... a strobe disco ball that drops
  // down"). The small disco ball at the top: tapped, it drops down on its
  // string, spins and throws coloured spots round the screen; the pet dances
  // to the beat and sings along (mouth open, notes) to voices. Off again with
  // a tap, or after a minute and a half of quiet.
  void runParty(const FrameInfo& frame);
  void drawDisco(M5Canvas& c, float cx, float cy, float R, float pulse, bool front);
  bool discoShowing() const;
  bool party_ = false;
  float discoDrop_ = 0.0f;    // 0 up and small, 1 hanging down
  float partyQuiet_ = 0.0f;   // seconds without sound
  float loud_ = 0.0f;         // how loud it is now, 0 to 1
  float singAlong_ = 0.0f;    // 0 to 1: someone is singing, it joins in
  float hop_ = 0.0f;          // a hop on the beat
  // Update 17: a swipe over the egg cracks it too (the owner: the egg was
  // hard to swipe open).
  float eggStroke_ = 0.0f;
  float eggCrackWait_ = 0.0f;
};
