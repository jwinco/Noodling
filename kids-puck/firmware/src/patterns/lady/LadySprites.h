#pragma once
// Made by kids-puck/tools/lady_sprites.py from Bjorn's Lady pictures: don't edit.

#include <cstdint>

#include "patterns/paws/PawsSprites.h"

namespace lady {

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

extern const Sprite kRug;
extern const Sprite kKitten;
extern const Sprite kYoung;
extern const Sprite kAdult;
extern const Sprite kBedJump;
extern const Sprite kBedSleep;
extern const Sprite kEat;
extern const Sprite kDrink;
extern const Sprite kPurr;
extern const Sprite kYawn;
extern const Sprite kAsk;
extern const Sprite kGroom;
extern const Sprite kLeap;
extern const Sprite kPounce;
extern const Sprite kCatch;
extern const Sprite kBatL;
extern const Sprite kBatR;
extern const Sprite kMeow;
extern const Sprite kCrouch;
extern const Sprite kLaunch;
extern const Sprite kApex;
extern const Sprite kLand;
extern const Sprite kStretch;
extern const Sprite kRest;
extern const Sprite kKWalk;
extern const Sprite kKDrink;
extern const Sprite kKYarn;
extern const Sprite kKHop;
extern const Sprite kKSleep;
extern const Sprite kKKiss;
extern const paws::Face kKittenFace;
extern const paws::Face kAdultFace;
extern const paws::Rig kKittenRig;
extern const paws::Rig kAdultRig;

}  // namespace lady
