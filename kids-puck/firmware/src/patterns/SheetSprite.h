#pragma once
// A pet picture cut from a kid's drawing sheet (Lady, update 20; Timber,
// update 21), made by kids-puck/tools/pet_sprites.py.

#include <cstdint>

namespace sheet {

// A picture in 255 colours: palette[0] is see-through; each row keeps only
// rowLen[y] pixels from rowX0[y], starting at rowAt[y] in data.
struct Sprite {
  uint16_t w, h;
  const uint16_t* palette;
  const uint8_t* data;
  const uint32_t* rowAt;
  const uint16_t* rowX0;
  const uint16_t* rowLen;
  int16_t x, y;
};

// The colour of one pixel, in the canvas's byte order, 0 if see-through.
inline uint16_t pick(const Sprite& s, int x, int y) {
  if (static_cast<unsigned>(y) >= s.h) return 0;
  const int dx = x - s.rowX0[y];
  if (static_cast<unsigned>(dx) >= s.rowLen[y]) return 0;
  return s.palette[s.data[s.rowAt[y] + dx]];
}

}  // namespace sheet
