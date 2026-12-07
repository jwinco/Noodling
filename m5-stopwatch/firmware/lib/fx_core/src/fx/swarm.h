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
};
constexpr int kCueCount = 6;  // not counting None

// The cue's name on buttons and in pop-ups ("Pulse"), and the word the phone
// page sends for it ("pulse").
const char* cueName(Cue cue);
const char* cueWord(Cue cue);

// Reads a phone word ("pulse", "wave", "countdown", "lighters", "bees",
// "colour" or "color"). Returns false for anything else.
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
