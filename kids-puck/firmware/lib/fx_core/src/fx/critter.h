#pragma once

#include <cstddef>
#include <cstdint>

// The Kids Puck's pet: a fluffy, glowing moth (the model for Bjorn's and
// Artemis's own creatures to come), made kind for small children from the
// Party Puck's Dusty. This is its life, with no drawing: what it needs, how
// fast it gets hungry, thirsty, tired and bored, what each kind of care does,
// how it grows up, and what it says. It never dies and never bites; left
// alone too long it gets lonely ("feral" in the code: it misses you), and
// care brings it back.
namespace fx {

enum class CritterStage : uint8_t { Egg, Grub, Moth, Elder };

enum class CritterMood : uint8_t { Content, Hungry, Thirsty, Sleepy, Bored, Feral, Asleep, Messy };

// What it does when cared for, for the app to show.
enum class CritterReaction : uint8_t {
  None,
  Crack,    // the egg cracks a little more
  Hatch,    // the egg hatches
  Yum,      // ate
  Gulp,     // drank
  Full,     // won't eat or drink any more just now
  Play,     // played
  Purr,     // liked being petted
  Giggle,   // being petted tickled
  Snore,    // went to sleep
  Grumpy,   // woken up
  Bottle,   // a baby drank its bottle (food and drink at once)
  Fresh,    // a baby got a clean diaper
};

struct Critter {
  // Needs, 0 (none) to 1 (full).
  float food = 0.8f, water = 0.8f, energy = 0.9f, fun = 0.7f;
  float clean = 1.0f;    // a baby's diaper: 1 fresh, 0 needs changing (Kids Puck update 4)
  float age = 0.0f;      // seconds since it hatched
  float neglect = 0.0f;  // seconds of being badly looked after, less as it is cared for
  int cracks = 0;        // taps on the egg so far
  bool hatched = false;
  bool asleep = false;
  uint32_t seed = 12345;  // for its little choices (what it eats, when it bites)
  int lastFood = 0;       // what it ate last, for critterLastFood
};

// Taps that hatch the egg.
constexpr int kCritterHatchTaps = 5;
// Neglect, in seconds, past which it is lonely ("feral").
constexpr float kCritterFeral = 6.0f * 3600.0f;
// The longest time passed to critterPass at once (a week); anything longer
// counts as a week.
constexpr float kCritterMaxPass = 7.0f * 24.0f * 3600.0f;

// Lets `seconds` go by. `music` (0 to 1) is how much of that time it heard a
// beat: music keeps it entertained. An egg just waits.
void critterPass(Critter& c, float seconds, float music = 0.0f);

CritterStage critterStage(const Critter& c);
CritterMood critterMood(const Critter& c);
bool critterFeral(const Critter& c);

// Care. Each returns what it did.
CritterReaction critterTapEgg(Critter& c);
CritterReaction critterFeed(Critter& c);
CritterReaction critterWater(Critter& c);
CritterReaction critterPlay(Critter& c);
CritterReaction critterPet(Critter& c);
// A baby (Grub) has a bottle instead of food and water, and a diaper to
// change (Kids Puck update 4). The bottle fills both food and water and makes
// the diaper a little messier; changing it makes it fresh.
CritterReaction critterBottle(Critter& c);
CritterReaction critterChange(Critter& c);
// Whether it's a baby (its first 3 days): bottle and diaper rather than
// food and water. It's a moth from day 3 and a big moth from day 14.
bool critterBaby(const Critter& c);
// Puts it to bed, or wakes it.
CritterReaction critterSleep(Critter& c);
// A stroke along its fur: it always likes that (no biting), a little.
CritterReaction critterStroke(Critter& c);

// What it ate last (critterFeed picks one): "a strawberry", "a cookie"...
const char* critterLastFood(const Critter& c);

// Something it mutters, for its mood; `n` picks one of several.
const char* critterSays(CritterMood mood, CritterStage stage, uint32_t n);

// The stage's name: "Egg", "Baby", "Moth", "Big Moth".
const char* critterStageName(CritterStage s);

// Saves it as one line of text (with `now`, the time in seconds since 1970,
// or 0 if unknown) and reads it back. critterDecode returns false, leaving
// `c` alone, if the text isn't one of these lines.
void critterEncode(const Critter& c, int64_t now, char* out, size_t size);
bool critterDecode(const char* text, Critter& c, int64_t* savedAt);

}  // namespace fx
