#pragma once

#include <M5GFX.h>

#include "patterns/gpt/LivingMotion.h"

namespace gpt::art {

struct Texture {
  int width;
  int height;
  const uint8_t* indices;
  const uint16_t* palette;
};

extern const Texture iris;
extern const Texture cranium;
extern const Texture bell;
extern const Texture egg;
extern const Texture pucklingBody;
extern const Texture rosePetal;
extern const Texture obsidian;
extern const Texture serpentHead;
extern const Texture effigy;
extern const Texture lighter;
extern const Texture honeybee;
extern const Texture moon;
extern const Texture orchidPetal;
extern const Texture hotDog;
extern const Texture slate;
extern const Texture foilGift;
extern const Texture bauble;
extern const Texture embers;
extern const Texture globeGlass;
extern const Texture peppermint;
extern const Texture knit;
extern const Texture santaBelt;
extern const Texture reindeer;
extern const Texture santaHead;

// Draw a cropped component with a transparent palette index of zero.
void draw(M5Canvas& canvas, const Texture& texture, V2 center, V2 size,
          float rotation = 0.f, uint16_t tint = 0, float tintAmount = 0.f);

}  // namespace gpt::art
