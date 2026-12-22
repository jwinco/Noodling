#pragma once

#include "patterns/art/ArtPattern.h"

// Kids Puck (update 13): picture backgrounds behind the clock and the
// picture menu, from ChatGPT's artwork made for the Party Puck (originals in
// m5-stopwatch/art/), brought to life by ArtPattern: calm (no microphone),
// dimmed so the clock reads over them, and slow. Their numbers are the
// `art` of os::kBackdrops (os/Looks.h).
// Update 17: plus the kids' own 16 pictures (7 to 22).
constexpr int kBackdropPieces = 14;
const ArtRecipe& backdropRecipe(int i);
