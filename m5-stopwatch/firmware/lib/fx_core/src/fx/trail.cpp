#include "fx/trail.h"

#include <cstdio>
#include <cstring>

namespace fx {

void trailClear(Trail& trail, uint32_t boots) {
  std::memset(&trail, 0, sizeof(trail));
  trail.magic = kTrailMagic;
  trail.boots = boots;
}

bool trailValid(const Trail& trail) {
  if (trail.magic != kTrailMagic || trail.next >= kTrailLines || trail.count > kTrailLines) return false;
  for (const auto& line : trail.lines) {
    if (std::memchr(line.text, 0, sizeof(line.text)) == nullptr) return false;
  }
  return true;
}

void trailAdd(Trail& trail, uint32_t ms, const char* text) {
  if (!trailValid(trail)) trailClear(trail, 0);
  Trail::Line& line = trail.lines[trail.next];
  line.ms = ms;
  std::snprintf(line.text, sizeof(line.text), "%s", text != nullptr ? text : "");
  // Keep the reply's separators out of the text.
  for (char& ch : line.text) {
    if (ch == ';' || ch == '|' || ch == '\n') ch = ',';
  }
  trail.next = static_cast<uint16_t>((trail.next + 1) % kTrailLines);
  if (trail.count < kTrailLines) ++trail.count;
}

size_t trailFormat(const Trail& trail, char* out, size_t size) {
  if (out == nullptr || size == 0) return 0;
  out[0] = '\0';
  if (!trailValid(trail)) return 0;
  size_t used = 0;
  const int first = (trail.next - trail.count + kTrailLines) % kTrailLines;
  for (int i = 0; i < trail.count; ++i) {
    const Trail::Line& line = trail.lines[(first + i) % kTrailLines];
    const int n = std::snprintf(out + used, size - used, "%s%u.%u %s", i == 0 ? "" : ";",
                                static_cast<unsigned>(line.ms / 1000), static_cast<unsigned>(line.ms / 100 % 10),
                                line.text);
    if (n < 0 || static_cast<size_t>(n) >= size - used) {
      out[used] = '\0';  // the line didn't fit: stop before it
      break;
    }
    used += static_cast<size_t>(n);
  }
  return used;
}

}  // namespace fx
