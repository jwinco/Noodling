#pragma once
// Made by kids-puck/tools/reveal_sprites.py from the owner's reveal sheets: don't edit.

#include "patterns/SheetSprite.h"

namespace reveal {

// Four frames each: hidden at rest, hidden wiggling, peeking, coming out.
// Anchor: the middle of the rug's or box's bottom edge, x then y, in sprite pixels.
extern const sheet::Sprite kLady[4];
extern const int16_t kLadyAnchor[4][2];
extern const sheet::Sprite kTimber[4];
extern const int16_t kTimberAnchor[4][2];
extern const sheet::Sprite kWoodies[4];
extern const int16_t kWoodiesAnchor[4][2];

}  // namespace reveal
