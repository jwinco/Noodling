// Santa Rampage: Boise's costumed bar crawl every December, ending at the
// Hot Santa Rave in the Shrine basement. The route and its times, who in
// the crew has been seen tonight, the dares deck, and the Rampage swarm
// cues' shared sums. No hardware or graphics dependencies, so it unit-tests
// on the host.
//
// To update for next year, change kRampageDate and kStops in rampage.cpp.
#pragma once

#include <cstdint>

namespace fx {

class Crew;  // fx/crew.h

// ------------------------------------------------------------- route ---

struct RouteStop {
  const char* name;     // "Neurolux"
  const char* address;  // "111 N 11th St"
  const char* note;     // "" or "Hot Santa Rave"
  int start, end;       // minutes after midnight on the night; past 1440 is after midnight
};

int routeStops();
const RouteStop& routeStop(int i);
// The night itself, as "Saturday, December 19th".
const char* rampageDate();
// The rave's lineup, one act per entry.
int lineupCount();
const char* lineupAct(int i);

// Days since 1970-01-01 for a date (the proleptic Gregorian calendar).
int64_t daysFromCivil(int year, int month, int day);

// Where the night is at `localSeconds` (seconds since 1970, local time).
struct RouteStatus {
  enum class Phase { Before, AtStop, After };
  Phase phase = Phase::Before;
  int stop = 0;            // AtStop: which stop
  int64_t seconds = 0;     // Before: until the first stop; AtStop: until it ends
};
RouteStatus routeStatus(int64_t localSeconds);

// Whether, going from `before` to `now` (local seconds), the time came to
// warn that the sleigh leaves a stop in `minutes`. Sets *stop to the stop
// being left. The last stop has no warning: it is home time.
bool sleighWarning(int64_t before, int64_t now, int minutes, int* stop);

// "2d 4h", "3h 12m", "12m", "45s": a short countdown.
void formatCountdown(int64_t seconds, char* out, int size);

// ------------------------------------------------------------ roster ---

// Everyone in the crew this watch has heard tonight, kept after they go out
// of range, so the Rampage app can say who is here and who is missing.
class Roster {
 public:
  static constexpr int kMax = 16;
  static constexpr int kNameLength = 12;
  // Members are "here" while the crew list has them.
  void update(float dt, const Crew& crew);
  void clear() { count_ = 0; }
  int count() const { return count_; }
  const char* name(int i) const { return entries_[i].name; }
  bool here(int i) const { return entries_[i].here; }
  float since(int i) const { return entries_[i].since; }  // seconds since last heard
  int hereCount() const;

  // For tests and the simulator: a member heard (or not) this frame.
  void heard(const char* name);

 private:
  struct Entry {
    char name[kNameLength + 1] = "";
    float since = 0.0f;
    bool here = false;
  };
  Entry entries_[kMax];
  int count_ = 0;
};

// ------------------------------------------------------------- dares ---

// Bar-friendly dares; the spicy deck is added when Spicy dares is on.
// Lines are split with '\n'.
int dareCount(bool spicy);
const char* dare(int index, bool spicy);

// -------------------------------------------------------- swarm cues ---

// Spell It Out: each watch in the crew's order shows one letter.
int spellWords();
const char* spellWord(int word);
// The letter for the watch at `rank`; the word repeats for a big crew.
char spellLetter(int word, int rank);

// Rudolph's nose passes round the crew, slowing, and stops on one watch.
// Which watch holds it `age` seconds in, and whether it has stopped.
int rudolphAt(float age, int size, int arg, bool* landed);
constexpr float kRudolphSpin = 4.5f;  // seconds before it stops

// Naughty or Nice: each watch gets a verdict from the cue's number.
bool naughtyVerdict(int arg, int rank);

}  // namespace fx
