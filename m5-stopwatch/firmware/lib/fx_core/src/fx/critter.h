#pragma once

#include <cstddef>
#include <cstdint>

// Dusty, the pet that lives on the watch: a fluffy, glowing playa dust moth,
// cute at first glance and a little off. This is its life, with no drawing:
// what it needs, how fast it gets hungry, thirsty, tired and bored, what each
// kind of care does, how it grows up, and what it mutters. It never dies;
// left alone too long it sulks (goes "feral": matted fur, more nipping), and
// care brings it back.
namespace fx {

enum class CritterStage : uint8_t { Egg, Grub, Moth, Elder };

enum class CritterMood : uint8_t { Content, Hungry, Thirsty, Sleepy, Bored, Feral, Asleep, Gremlin };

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
  Bite,     // bit you
  Snore,    // went to sleep
  Grumpy,   // woken up
  Giggle,   // tickled
  Gremlin,  // fed after midnight: it turns into a gremlin (update 34)
  Multiply, // watered when already full: little copies pop out of it
  Dazzled,  // a bright light in its face
};

// How close it is to you, from all the care it remembers (update 32).
enum class CritterBond : uint8_t { Stranger, Buddy, Friend, Bestie };

struct Critter {
  // Needs, 0 (none) to 1 (full).
  float food = 0.8f, water = 0.8f, energy = 0.9f, fun = 0.7f;
  float age = 0.0f;      // seconds since it hatched
  float neglect = 0.0f;  // seconds of being badly looked after, less as it is cared for
  int cracks = 0;        // taps on the egg so far
  bool hatched = false;
  bool asleep = false;
  uint32_t seed = 12345;  // for its little choices (what it eats, when it bites)
  int lastFood = 0;       // what it ate last, for critterLastFood
  // What it remembers of you (update 32): how close you are, 0 to 1, and
  // how often you have done each thing with it. Kept in the save line.
  float bond = 0.0f;
  uint32_t pets = 0, tickles = 0, meals = 0, games = 0, visits = 0;
  // Seconds left as a gremlin (update 34): fed after midnight. Light,
  // strokes and time bring it back.
  float gremlin = 0.0f;
};

// How long one midnight snack keeps it a gremlin.
constexpr float kCritterGremlinFor = 45.0f * 60.0f;
// The hours (local, 0 to 23) when food turns it: midnight until 6 am.
bool critterAfterMidnight(int hour);

// Taps that hatch the egg.
constexpr int kCritterHatchTaps = 5;
// Neglect, in seconds, past which it is feral.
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
// `localHour` (0 to 23, or -1 if the time isn't known): fed after midnight,
// it eats, then turns into a gremlin (Gremlin), or stays one longer.
CritterReaction critterFeed(Critter& c, int localHour = -1);
// Watered when it is already full, little copies of it pop out (Multiply).
CritterReaction critterWater(Critter& c);
// A bright light in its face: it hides its eyes. Light drives a gremlin out,
// a good part of the way.
CritterReaction critterFlash(Critter& c);
bool critterIsGremlin(const Critter& c);
CritterReaction critterPlay(Critter& c);
CritterReaction critterPet(Critter& c);
// Puts it to bed, or wakes it.
CritterReaction critterSleep(Critter& c);
// A stroke along its fur: it always likes that (no biting), a little.
CritterReaction critterStroke(Critter& c);

// Fingers rubbed quickly back and forth on it. It giggles (or, feral,
// may nip); a tickle wakes it up giggling.
CritterReaction critterTickle(Critter& c);

CritterBond critterBond(const Critter& c);
// "new here", "buddy", "friend", "bestie".
const char* critterBondName(CritterBond b);
// What it likes best, from what you do with it most: "pets", "tickles",
// "snacks" or "games"; nullptr until you have done anything.
const char* critterFavourite(const Critter& c);
// What it says when you come back after `away` seconds; warmer the closer
// you are. Counts the visit. `n` picks one of several.
const char* critterGreet(Critter& c, float away, uint32_t n);

// What it ate last (critterFeed picks one): "half a burrito", "a sequin"...
const char* critterLastFood(const Critter& c);

// Something it mutters, for its mood; `n` picks one of several.
const char* critterSays(CritterMood mood, CritterStage stage, uint32_t n);

// The stage's name: "Egg", "Grub", "Dust Moth", "Elder".
const char* critterStageName(CritterStage s);

// Saves it as one line of text (with `now`, the time in seconds since 1970,
// or 0 if unknown) and reads it back. critterDecode returns false, leaving
// `c` alone, if the text isn't one of these lines.
void critterEncode(const Critter& c, int64_t now, char* out, size_t size);
bool critterDecode(const char* text, Critter& c, int64_t* savedAt);

}  // namespace fx
