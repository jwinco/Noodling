#pragma once

#include "patterns/art/ArtPattern.h"

// Kids Puck (update 13): picture backgrounds behind the clock and the
// picture menu, from ChatGPT's artwork made for the Party Puck (originals in
// m5-stopwatch/art/), brought to life by ArtPattern: calm (no microphone),
// dimmed so the clock reads over them, and slow. Their numbers are the
// `art` of os::kBackdrops (os/Looks.h).
constexpr int kBackdropPieces = 7;
const ArtRecipe& backdropRecipe(int i);
