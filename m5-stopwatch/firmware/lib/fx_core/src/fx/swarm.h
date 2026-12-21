// Swarm cues: one crew member taps a cue and every crew watch in range does
// it at the same moment. A cue travels in the crew message (fx/crew.h) with
// how long ago it started, so a watch that missed the first packet still
// joins in step a second later.
//
// The radio says how near a friend is but not where, so a wave can't follow
// where people stand. It goes round the crew in a fixed order instead (each
// watch's place in that order is its rank), the same order on every watch
// that hears the same crew.
#pragma once

#include <cstdint>

namespace fx {

enum class Cue : uint8_t {
  None = 0,
  Pulse,      // four flashes together
  Wave,       // a flash that goes round the crew, three times
  Countdown,  // 3, 2, 1, then a big flash: for the drop
  Lighters,   // everyone opens the Lighter
  Bees,       // everyone opens the Bees
  Colour,     // everyone glows the same colour for a few seconds
  // Santa Rampage (fx/rampage.h; drawn by patterns/rampage/RampageCues.cpp):
  HoHoHo,     // HO HO HO in big letters, three flashes together
  Snowstorm,  // a white strobe and a blizzard: for the drop
  Sleigh,     // "the sleigh is leaving": rally the crew to the next bar
  Spell,      // each watch shows one letter of a word, in the crew's order
  Rudolph,    // a red nose goes round the crew and stops on one: they lead
  Naughty,    // every watch gets a verdict: NAUGHTY or NICE
  // The DJ booth (update 54; the phone page's DJ Booth card). Neither draws
  // anything over the screen:
  Show,       // every watch opens the show numbered in the cue's byte
  Dj,         // a live command for the DJ shows (fx::DjCommand in the byte)
};
constexpr int kCueCount = 14;          // not counting None
constexpr int kBasicCueCount = 6;      // the Swarm app's six
constexpr int kRampageCueLast = 12;    // 7 to 12 are the Santa Rampage's
inline bool isRampageCue(int cue) { return cue > kBasicCueCount && cue <= kRampageCueLast; }
inline bool isDjCue(int cue) { return cue > kRampageCueLast && cue <= kCueCount; }

// The DJ's live commands, carried in a Dj cue's byte. The DJ shows read the
// newest one from PartyInfo (djCommand, djCount).
enum DjCommand : uint8_t {
  kDjScene0 = 0,     // 0 to 5: pick a scene (each DJ show says what they are)
  kDjDrop = 10,      // the drop: everything at once
  kDjStrobe = 11,    // white strobe for a few seconds
  kDjCalm = 12,      // breakdown: slow and dim until the next command
  kDjColour0 = 20,   // 20 to 27: a colour, kDjColour0 + n for hue n / 8
};
constexpr int kDjScenes = 6, kDjColours = 8;

// The cue's name on buttons and in pop-ups ("Pulse"), and the word the phone
// page sends for it ("pulse").
const char* cueName(Cue cue);
const char* cueWord(Cue cue);

// Reads a phone word ("pulse", "wave", "countdown", "lighters", "bees",
// "colour" or "color", "hohoho", "snowstorm", "sleigh", "spell", "rudolph",
// "naughty"). Returns false for anything else.
bool parseCue(const char* word, Cue* cue);

// How a cue looks `age` seconds after it started, on the watch at `rank` in a
// crew of `size` watches (this one included).
struct CueLook {
  float flash = 0.0f;  // 0 (nothing) to 1 (full)
  int count = 0;       // the countdown's number while it counts, else 0
};
CueLook cueLook(Cue cue, float age, int rank, int size);

// How long the cue lasts, in seconds.
float cueLength(Cue cue, int size);

// Seconds between one watch's flash and the next one's in a wave.
constexpr float kWaveStep = 0.25f;

}  // namespace fx

namespace fx {

// Fireflies: each watch blinks on its own clock, and nudges it toward the
// blinks it hears, so a crew falls into blinking together over half a
// minute, as real fireflies do (a Kuramoto oscillator).
class FireflyClock {
 public:
  static constexpr float kPeriod = 1.2f;   // seconds between blinks
  static constexpr float kPull = 0.9f;     // how hard others pull, per second

  // Moves on `dt` seconds, pulled toward `others` phases (0 to 1) heard now.
  // Returns true when this watch blinks (its phase wraps).
  bool update(float dt, const float* others, int count);
  float phase() const { return phase_; }
  void setPhase(float p) { phase_ = p - static_cast<float>(static_cast<int>(p)); }

 private:
  float phase_ = 0.0f;
};

// How in step a group of phases (0 to 1) is: 1 all together, 0 scattered.
float phaseTogether(const float* phases, int count);

// The average of hues (0 to 1) round the colour wheel, and how much they
// agree (0 all over the wheel, 1 the same).
float meanHue(const float* hues, int count, float* agreement);

// Hot potato: one watch holds it; tapping or shaking throws it to another.
// When the hidden time runs out, whoever holds it is burned. Every watch
// passes on the newest state it has heard, so all agree on who holds it.
struct Potato {
  uint16_t game = 0;     // which game; 0 for none yet
  uint16_t pass = 0;     // how many throws this game
  uint32_t holder = 0;   // idHash() of the watch holding it
  uint16_t leftDs = 0;   // tenths of a second left; 0 once burned

  bool playing() const { return game != 0 && leftDs > 0; }
  // Whether `other` is newer news than this.
  bool olderThan(const Potato& other) const;
};

}  // namespace fx
