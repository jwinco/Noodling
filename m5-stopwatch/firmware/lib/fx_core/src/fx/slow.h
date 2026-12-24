#pragma once

#include <cstddef>
#include <cstdint>
#include <cstdio>

// Update 26 (the owner: "big loading lags and freezes between button
// presses"): the slowest moments since the watch started, so the phone page
// can show what the lag on a real watch is made of. Each slot keeps its
// worst time, how many times it went over kSlowMs, and its newest time.
namespace fx {

enum class Slow : uint8_t {
  Frame,         // a whole frame of the app, drawing included
  Draw,          // the pattern's own drawing
  SoundMake,     // making a sound (on the other core since update 26)
  SpeakerStart,  // M5.Speaker.begin, before a sound plays
  SpeakerEnd,    // M5.Speaker.end, after it
  MicStop,       // M5.Mic.end, before a sound plays
  MicStart,      // the microphone again after a sound
  kCount
};

constexpr uint32_t kSlowMs = 50;  // a frame this long is a visible hitch

struct SlowStat {
  uint32_t worstMs = 0;
  uint32_t lastMs = 0;
  uint32_t over = 0;  // times over kSlowMs
};

inline SlowStat* slowStats() {
  static SlowStat stats[static_cast<int>(Slow::kCount)];
  return stats;
}

inline void noteSlow(Slow what, uint32_t ms) {
  SlowStat& s = slowStats()[static_cast<int>(what)];
  s.lastMs = ms;
  if (ms > s.worstMs) s.worstMs = ms;
  if (ms > kSlowMs) ++s.over;
}

inline const char* slowName(Slow what) {
  static const char* const names[] = {"frame", "draw", "make", "spkOn", "spkOff", "micOff", "micOn"};
  return names[static_cast<int>(what)];
}

// "frame:120/16/3,draw:..." : worst ms / newest ms / times over kSlowMs.
inline size_t slowLine(char* out, size_t size) {
  size_t n = 0;
  if (size == 0) return 0;
  out[0] = '\0';
  for (int i = 0; i < static_cast<int>(Slow::kCount); ++i) {
    const SlowStat& s = slowStats()[i];
    const int w = std::snprintf(out + n, size - n, "%s%s:%u/%u/%u", i ? "," : "", slowName(static_cast<Slow>(i)),
                                static_cast<unsigned>(s.worstMs), static_cast<unsigned>(s.lastMs),
                                static_cast<unsigned>(s.over));
    if (w < 0 || static_cast<size_t>(w) >= size - n) break;
    n += static_cast<size_t>(w);
  }
  return n;
}

}  // namespace fx
