#pragma once
// Made by kids-puck/tools/paws_sprites.py from Artemis's Paws pictures: don't edit.

#include <cstdint>

namespace paws {

// RGB565 in the canvas's byte order, 0 see-through. x, y: where it sits in its
// whole picture (wings); px, py: the point a wing turns about, in that picture.
struct Sprite {
  uint16_t w, h;
  const uint16_t* pixels;
  int16_t x, y, px, py;
};

struct Face {
  float eyeX[2], eyeY[2], eyeRX[2], eyeRY[2];
  float mouthX, mouthY;
};

// How the picture bends (see paws_sprites.py). Maps are mw x mh, half the
// sprite's size: head weight 0-255, and part (1 earL, 2 earR, 3 jaw, 4 tail,
// 5 wingL, 6 wingR) << 5 | its weight 0-31. Pivots in sprite pixels.
constexpr int kRigParts = 6;
struct Rig {
  uint16_t mw, mh;
  const uint8_t* head;
  const uint8_t* part;
  float neckX, neckY;
  float pivX[kRigParts], pivY[kRigParts];
};

extern const Sprite kEgg;
extern const Sprite kBaby;
extern const Sprite kKitten;
extern const Sprite kAdult;
extern const Sprite kFlyWing0;
extern const Sprite kFlyWing1;
extern const Sprite kFly;
extern const Sprite kCurl;
extern const Face kBabyFace;
extern const Face kAdultFace;
extern const Rig kBabyRig;
extern const Rig kAdultRig;

}  // namespace paws
