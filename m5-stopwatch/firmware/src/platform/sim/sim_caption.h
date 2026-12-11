// A caption over the simulator's window, for a few seconds after a pattern
// is chosen: its number, its name and the file it is written in, so you know
// what to ask for when you want it changed. The simulator only: the watch
// never shows it, and screenshots and recordings leave it out.
#pragma once

#include <cstdint>

namespace sim {

// Shows the two lines until `untilMs` (in platform::millis() time).
void showCaption(const char* title, const char* detail, uint32_t untilMs);

// Writes the sounds played so far to STOPWATCH_SOUND_OUT, if it is set. Call
// before the simulator exits after saving frames.
void saveSoundTrack();

}  // namespace sim
