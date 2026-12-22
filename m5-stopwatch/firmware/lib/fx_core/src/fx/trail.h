#pragma once

#include <cstddef>
#include <cstdint>

// Kids Puck update 29 (the owner: "a background log running to watch for
// crashes"): the last few things the watch did, oldest dropped first. The
// watch keeps one in memory that survives a crash or a watchdog restart
// (not a power-off), so after a crash the start-up can read what led to
// it. Plain data, so it can live in that memory as it is.
namespace fx {

constexpr int kTrailLines = 24;
constexpr int kTrailText = 36;  // each line's text, ending zero included
constexpr uint32_t kTrailMagic = 0x4B505431;  // "KPT1"

struct Trail {
  uint32_t magic;
  uint32_t boots;  // how many starts in a row it has survived
  uint16_t next;   // where the next line goes
  uint16_t count;  // lines held, up to kTrailLines
  struct Line {
    uint32_t ms;  // since that start
    char text[kTrailText];
  } lines[kTrailLines];
};

// Empty, marked good, counting `boots`.
void trailClear(Trail& trail, uint32_t boots);

// Whether it holds a trail (memory after a power-on holds noise).
bool trailValid(const Trail& trail);

// Adds a line (cut to fit), dropping the oldest when full.
void trailAdd(Trail& trail, uint32_t ms, const char* text);

// Oldest first, "12.3 open 95;12.4 sound Pop;...", cut to fit `size`.
// Returns the length written.
size_t trailFormat(const Trail& trail, char* out, size_t size);

}  // namespace fx
