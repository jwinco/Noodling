#pragma once

#include <cstddef>
#include <cstdint>

#include "fx/critter.h"
#include "fx/learn.h"

// Dusty's two weeks of growing up (Kids Puck update 5), with no drawing:
// the tricks it learns day by day, the games it can play, the milestones it
// celebrates and keeps in its scrapbook, and a surprise for the child each
// day. Saved as one line beside the critter's own.
namespace fx {

// Tricks, in the order it learns them. The child taps the star to ask for
// one.
enum class Trick : uint8_t { Wiggle, Jump, Bubbles, Loop, Dance, Juggle, Shrink, Rainbow, kCount };
constexpr int kTrickCount = static_cast<int>(Trick::kCount);
// The day of its life it learns `t` (0 is the day it hatched).
float trickDay(Trick t);
// "wiggle", "big jump"... for "I learned to ...!".
const char* trickName(Trick t);
// How many tricks it knows at `ageSeconds`.
int tricksKnown(float ageSeconds);

// Games to play with it, from the play button, taking turns with its songs.
enum class PetGame : uint8_t { Peekaboo, CatchBubbles, HideSeek, kCount };
constexpr int kPetGameCount = static_cast<int>(PetGame::kCount);
float petGameDay(PetGame g);
const char* petGameName(PetGame g);
int petGamesKnown(float ageSeconds);

// What goes in the scrapbook.
enum class Milestone : uint8_t {
  Hatched,
  FirstBottle,
  FirstDiaper,
  FirstSong,
  FirstGame,
  FirstSurprise,
  Wings,      // a moth: day 3
  OneWeek,    // day 7
  BigMoth,    // day 14
  Christmas,  // 25 December together
  Trick0,     // learned each trick, Trick0 + n
  kCount = Trick0 + kTrickCount
};
constexpr int kMilestoneCount = static_cast<int>(Milestone::kCount);
inline Milestone trickMilestone(Trick t) { return static_cast<Milestone>(static_cast<int>(Milestone::Trick0) + static_cast<int>(t)); }
// What the scrapbook page says: "I hatched!", "I got my wings!"...
// (a trick's page says "I learned to " and its name).
void milestoneText(Milestone m, char* out, size_t size);

struct DustyLife {
  uint32_t reached = 0;      // a bit per milestone
  uint32_t celebrated = 0;   // shown with a party already
  uint8_t ageDay[kMilestoneCount] = {};  // how old it was, in days
  int32_t date[kMilestoneCount] = {};    // the day (days since 1970), or -1 if the watch didn't know
  int32_t surpriseDay = -1;  // the day the last surprise was opened
  uint16_t surprises = 0;    // how many it has given
};

// Marks `m` reached now, if it wasn't already. `today` is days since 1970,
// or -1 if unknown.
void lifeReach(DustyLife& life, Milestone m, const Critter& c, int32_t today);
bool lifeHas(const DustyLife& life, Milestone m);
// Reaches the milestones that come with age (wings, a week, big moth, each
// trick) and Christmas (month 12, day 25). Call each frame or after time away.
void lifeCheck(DustyLife& life, const Critter& c, int32_t today, int month, int dayOfMonth);
// The next milestone reached but not yet celebrated, marked celebrated now;
// -1 if none. Oldest first.
int lifeNextParty(DustyLife& life);
// Everything reached counts as celebrated: for a grown-up setting its age.
void lifeQuiet(DustyLife& life);
// The milestones reached, in the order they happened (by age, then by
// number). Returns how many, at most `max`.
int lifePages(const DustyLife& life, Milestone* out, int max);

// The daily surprise: one a day from its second day (by the clock, or by its
// age in days if the watch doesn't know the date), a special one on
// Christmas Day.
constexpr int kSurpriseCount = 14;
constexpr int kChristmasSurprise = kSurpriseCount;  // the special one
bool surpriseReady(const DustyLife& life, const Critter& c, int32_t today);
// Opens today's surprise, returning which (0 to kSurpriseCount).
int surpriseOpen(DustyLife& life, const Critter& c, int32_t today, int month, int dayOfMonth);
// What it says, and the picture it holds up.
const char* surpriseText(int i);
Picture surprisePicture(int i);

// The day to use for "today": the clock's day, or else its age in days
// (offset so it can't be mistaken for a date).
int32_t lifeToday(const Critter& c, bool clockKnown, int64_t localSeconds);

void lifeEncode(const DustyLife& life, char* out, size_t size);
bool lifeDecode(const char* text, DustyLife& life);

}  // namespace fx
