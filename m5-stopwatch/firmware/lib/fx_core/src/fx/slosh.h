#pragma once

#include <cstdint>

namespace fx {

// Liquid Light's liquid (update 53): a surface that stays level as the watch
// tilts, lags behind a quick turn and sloshes back, with waves running across
// it. No graphics; Liquid Light draws it.
//
// The surface is kSloshColumns heights across the screen, u from -1 (left
// of the surface) to 1 (right), in units of the screen's radius. Positive
// heights rise against the pull.
constexpr int kSloshColumns = 48;

struct Slosh {
  float angle = 0.0f;  // the way the surface faces: 0 with the pull straight down the screen
  float spin = 0.0f;   // how fast the angle is changing, radians a second
  float height[kSloshColumns] = {};
  float speed[kSloshColumns] = {};
};

// Starts level and still, facing the pull (x right, y down the screen, in g).
void sloshBegin(Slosh& s, float pullX, float pullY);

// Moves it on by dt seconds toward the pull. A weak pull (the watch lying
// flat) keeps the last direction. Sub-steps long frames; never blows up.
void sloshUpdate(Slosh& s, float dt, float pullX, float pullY);

// Throws up a bump at u (-1 to 1); strength about 0.1 is a kick.
void sloshKick(Slosh& s, float u, float strength);

// The surface height at u (-1 to 1), between the columns.
float sloshHeight(const Slosh& s, float u);

// How rough the surface is: the largest height, for tests and sparkle.
float sloshRoughness(const Slosh& s);

}  // namespace fx
