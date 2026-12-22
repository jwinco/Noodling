#pragma once

#include <M5GFX.h>

#include "fx/learn.h"

// The things Dusty is given, as pictures a child can follow without reading
// (Kids Puck update 3): the food it eats, bitten away bite by bite; a glass of
// water it tips up and drains, the water staying level as the glass tilts; a
// ball it bounces on its head while it sings; a patchwork blanket pulled up
// for bed under a moon and stars; a sun when it wakes; hearts when petted.
//
// Each is painted pixel by pixel into the canvas (smooth edges, lit like
// Dusty's fur), and none keeps any state: DustyPattern says where, how big
// and how far along. Sizes are in pixels.
namespace dustyprops {

// How many foods there are: the list in fx/critter.cpp, in its order
// (strawberry, cookie, blueberry, pancake, carrot, moonbeam, snowflake,
// gingerbread man, honey, candy cane, noodle, grape, cheese, star, sugar plum).
constexpr int kFoods = 15;
// Update 16: Paws's own foods come after Dusty's: a pineapple, pepperoni and
// a cat food hoagie (Artemis's choices).
constexpr int kPawsFood0 = 15;
constexpr int kPawsFoods = 3;
// Update 20: Lady's, after those: a bowl of cat food and a fish treat
// (Bjorn's choice: "cat food, treats and water").
constexpr int kLadyFood0 = kPawsFood0 + kPawsFoods;
constexpr int kLadyFoods = 2;
// Update 21: Timber's: a bowl of dog food, a bone biscuit and a carrot
// (TIMBER.md: "dog food, snacks, and carrots").
constexpr int kTimberFood0 = kLadyFood0 + kLadyFoods;
constexpr int kTimberFoods = 3;
// Update 22: Woodies's: canned cat food (WOODIES.md) and a fish treat.
constexpr int kWoodiesFood0 = kTimberFood0 + kTimberFoods;
constexpr int kWoodiesFoods = 2;
constexpr int kAllFoods = kFoods + kPawsFoods + kLadyFoods + kTimberFoods + kWoodiesFoods;

// Food `id`, `r` across from the middle at (x, y), turned `angle` radians,
// with `bites` (0 to 3) bitten out of its top; 3 bites leave nothing.
void food(M5Canvas& c, int id, float x, float y, float r, int bites, float angle = 0.0f, float alpha = 1.0f);
// The food's main colour, for its crumbs.
uint16_t foodCrumb(int id, int n);

// A glass of water, `h` half as tall, centred on (x, y), tipped `tilt`
// radians towards the left (its mouth). `fill` is how full, 0 to 1; the
// water's surface stays level. Writes where its lip is (the corner nearest
// the mouth), for the stream.
// With `bottle`, a baby's bottle of milk with a teat, drunk from the teat.
void glass(M5Canvas& c, float x, float y, float h, float tilt, float fill, float alpha, float* lipX, float* lipY,
           bool bottle = false);

// A fresh diaper, `r` across, turned `angle`, `k` faded in (update 4).
void diaper(M5Canvas& c, float x, float y, float r, float angle, float k);

// A beach ball, `r` across, spun `spin` radians, squashed by `squash`
// (0 round, 0.3 flattened against what it hit).
void ball(M5Canvas& c, float x, float y, float r, float spin, float squash);

// The blanket over the bottom of a body of radius rb at (bx, by), pulled
// `up` of the way (0 none, 1 tucked under the chin).
void blanket(M5Canvas& c, float bx, float by, float rb, float up, float time);

// A crescent moon and twinkling stars in the sky round the top of the
// screen (middle cx, cy, radius R), faded in `k` of the way.
void night(M5Canvas& c, float cx, float cy, float R, float k, float time);

// A sun rising at (x, y), `r` across, `k` faded in.
void sun(M5Canvas& c, float x, float y, float r, float k, float time);

// A heart, `r` across, in hue `hue`, `k` faded in.
void heart(M5Canvas& c, float x, float y, float r, float hue, float k);

// A music note, `r` tall, in hue `hue`.
void note(M5Canvas& c, float x, float y, float r, float hue, float k);

// A picture for the learning games (fx::Picture), `r` across.
void picture(M5Canvas& c, fx::Picture p, float x, float y, float r);
// The same, painted once and then copied (update 12): for pictures shown
// still for a while, like the learning games'.
void pictureCached(M5Canvas& c, fx::Picture p, float x, float y, float r);

// A tired-out, sleeping moon face, for the rest screen.
void sleepyMoon(M5Canvas& c, float x, float y, float r, float time);

}  // namespace dustyprops
