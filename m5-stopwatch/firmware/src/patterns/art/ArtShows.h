#pragma once

#include "patterns/art/ArtPattern.h"

// The Living Art shows (December 2026): nine paintings made with ChatGPT
// for the Party Puck (originals in m5-stopwatch/art/originals/),
// brought to life by ArtPattern. Their recipes are in ArtShows.cpp.
extern ArtPattern paintedBardo;
extern ArtPattern paintedFaultline;
extern ArtPattern paintedRose;
extern ArtPattern jellyfishArt;
extern ArtPattern myceliumArt;
extern ArtPattern paintedKundalini;
extern ArtPattern paintedBurn;
extern ArtPattern paintedDiscoBall;
extern ArtPattern sacredLotusArt;
// Update 43: ChatGPT's artwork atlases, each piece on its own, in pattern
// order 96 to 113. The registry makes their patterns in PSRAM.
constexpr int kGalleryPieces = 18;
const ArtRecipe& galleryRecipe(int i);

// Update 45: Celeste's pictures as living art, patterns 117 to 120, in the
// Dragon Piggy group of every full build.
constexpr int kCelestePieces = 4;
const ArtRecipe& celesteRecipe(int i);

#ifdef TOTEM_MOLLY
// Molly's living art backgrounds for her menus and clock (update 44):
// Moon, Teal Slate, Orchid Petal and Rose Petal, calm and dimmed.
constexpr int kBackdropPieces = 4;
const ArtRecipe& backdropRecipe(int i);
#endif
