#include "patterns/art/ArtShows.h"

#include "patterns/art/assets/moon.h"
#include "patterns/art/assets/kid_butterfly.h"
#include "patterns/art/assets/kid_digger.h"
#include "patterns/art/assets/kid_fire_engine.h"
#include "patterns/art/assets/kid_garbage_truck.h"
#include "patterns/art/assets/kid_pet_dusty.h"
#include "patterns/art/assets/kid_pet_lady.h"
#include "patterns/art/assets/kid_pet_paws.h"
#include "patterns/art/assets/kid_pet_timber.h"
#include "patterns/art/assets/kid_pet_woodies.h"
#include "patterns/art/assets/kid_mermaid_shell.h"
#include "patterns/art/assets/kid_rainbow.h"
#include "patterns/art/assets/kid_rocket.h"
#include "patterns/art/assets/kid_unicorn.h"

// The recipes are the Party Puck's own (its ArtShows.cpp), unchanged.
namespace {

using Flow = ArtRecipe::Flow;
using Sparks = ArtRecipe::Sparks;
using Warp = ArtRecipe::Warp;

#define AS_PAINTED {1.0f, 1.0f, 1.0f}

const ArtRecipe kMoon = {
    "Moon", kArtMoon, kArtMoonSize, Flow::Around, Sparks::Twinkle, 0.6f, 0.015f, 0.0f, 0.012f, 0.0f, 0.0f,
    {AS_PAINTED, {0.88f, 1.02f, 1.2f}, {1.1f, 0.88f, 1.15f}, {0.9f, 1.1f, 1.05f}}, Warp::Ripple, 0.02f, 0.0f, 0.0f};


// Kids Puck update 17: the kids' own pictures (art/originals/), gentle.
// Calm (no microphone), dimmed behind the clock, kept in flash.
const ArtRecipe kKidPieces[] = {
    {"Butterfly", kArtKidButterfly, kArtKidButterflySize, Flow::Around, Sparks::Twinkle, 0.58f, 0.0f, 3.0f, 0.0f, 0.0f, 0.0f,
     {AS_PAINTED, {1.06f, 0.98f, 1.04f}, {0.96f, 1.0f, 1.08f}, {1.05f, 1.03f, 0.94f}}, Warp::Ripple, 0.02f, 0.0f, 0.0f, true, 0.0f, 0.5f},
    {"Digger", kArtKidDigger, kArtKidDiggerSize, Flow::Outward, Sparks::None, 0.12f, 0.0f, 3.0f, 0.0f, 0.0f, 0.0f,
     {AS_PAINTED, {1.06f, 0.98f, 1.04f}, {0.96f, 1.0f, 1.08f}, {1.05f, 1.03f, 0.94f}}, Warp::None, 0.0f, 0.0f, 0.0f, true, 0.0f, 0.5f},
    {"Mermaid Shell", kArtKidMermaidShell, kArtKidMermaidShellSize, Flow::Upward, Sparks::Rise, 0.55f, 0.0f, 2.0f, 0.0f, 0.0f, 0.0f,
     {AS_PAINTED, {1.06f, 0.98f, 1.04f}, {0.96f, 1.0f, 1.08f}, {1.05f, 1.03f, 0.94f}}, Warp::Ripple, 0.02f, 0.0f, 0.0f, true, 0.0f, 0.5f},
    {"Rainbow", kArtKidRainbow, kArtKidRainbowSize, Flow::Around, Sparks::Twinkle, 0.9f, 0.0f, 3.0f, 0.0f, 0.0f, 0.0f,
     {AS_PAINTED, {1.06f, 0.98f, 1.04f}, {0.96f, 1.0f, 1.08f}, {1.05f, 1.03f, 0.94f}}, Warp::None, 0.0f, 0.0f, 0.0f, true, 0.0f, 0.5f},
    {"Rocket", kArtKidRocket, kArtKidRocketSize, Flow::Upward, Sparks::Rise, 0.08f, 0.0f, 4.0f, 0.0f, 0.0f, 0.0f,
     {AS_PAINTED, {1.06f, 0.98f, 1.04f}, {0.96f, 1.0f, 1.08f}, {1.05f, 1.03f, 0.94f}}, Warp::None, 0.0f, 0.0f, 0.0f, true, 0.0f, 0.5f},
    {"Unicorn", kArtKidUnicorn, kArtKidUnicornSize, Flow::Around, Sparks::Twinkle, 0.9f, 0.0f, 2.0f, 0.0f, 0.0f, 0.0f,
     {AS_PAINTED, {1.06f, 0.98f, 1.04f}, {0.96f, 1.0f, 1.08f}, {1.05f, 1.03f, 0.94f}}, Warp::Roots, 3.0f, 0.0f, 0.0f, true, 0.0f, 0.5f},
    {"Fire Engine", kArtKidFireEngine, kArtKidFireEngineSize, Flow::Outward, Sparks::None, 0.0f, 0.0f, 3.0f, 0.0f, 0.0f, 0.0f,
     {AS_PAINTED, {1.06f, 0.98f, 1.04f}, {0.96f, 1.0f, 1.08f}, {1.05f, 1.03f, 0.94f}}, Warp::None, 0.0f, 0.0f, 0.0f, true, 0.0f, 0.5f},
    {"Garbage Truck", kArtKidGarbageTruck, kArtKidGarbageTruckSize, Flow::Outward, Sparks::None, 0.3f, 0.0f, 3.0f, 0.0f, 0.0f, 0.0f,
     {AS_PAINTED, {1.06f, 0.98f, 1.04f}, {0.96f, 1.0f, 1.08f}, {1.05f, 1.03f, 0.94f}}, Warp::None, 0.0f, 0.0f, 0.0f, true, 0.0f, 0.5f},
    // Update 22: one of each pet (tools/make_pet_backdrops.py).
    {"Dusty", kArtKidPetDusty, kArtKidPetDustySize, Flow::Around, Sparks::Twinkle, 0.8f, 0.0f, 2.0f, 0.0f, 0.0f, 0.0f,
     {AS_PAINTED, {1.06f, 0.98f, 1.04f}, {0.96f, 1.0f, 1.08f}, {1.05f, 1.03f, 0.94f}}, Warp::Ripple, 0.015f, 0.0f, 0.0f, true, 0.0f, 0.5f},
    {"Paws", kArtKidPetPaws, kArtKidPetPawsSize, Flow::Around, Sparks::Twinkle, 0.08f, 0.0f, 2.0f, 0.0f, 0.0f, 0.0f,
     {AS_PAINTED, {1.06f, 0.98f, 1.04f}, {0.96f, 1.0f, 1.08f}, {1.05f, 1.03f, 0.94f}}, Warp::Ripple, 0.015f, 0.0f, 0.0f, true, 0.0f, 0.5f},
    {"Lady", kArtKidPetLady, kArtKidPetLadySize, Flow::Outward, Sparks::None, 0.07f, 0.0f, 2.0f, 0.0f, 0.0f, 0.0f,
     {AS_PAINTED, {1.06f, 0.98f, 1.04f}, {0.96f, 1.0f, 1.08f}, {1.05f, 1.03f, 0.94f}}, Warp::Ripple, 0.015f, 0.0f, 0.0f, true, 0.0f, 0.5f},
    {"Timber", kArtKidPetTimber, kArtKidPetTimberSize, Flow::Outward, Sparks::None, 0.0f, 0.0f, 2.0f, 0.0f, 0.0f, 0.0f,
     {AS_PAINTED, {1.06f, 0.98f, 1.04f}, {0.96f, 1.0f, 1.08f}, {1.05f, 1.03f, 0.94f}}, Warp::Ripple, 0.015f, 0.0f, 0.0f, true, 0.0f, 0.5f},
    {"Woodies", kArtKidPetWoodies, kArtKidPetWoodiesSize, Flow::Outward, Sparks::None, 0.33f, 0.0f, 2.0f, 0.0f, 0.0f, 0.0f,
     {AS_PAINTED, {1.06f, 0.98f, 1.04f}, {0.96f, 1.0f, 1.08f}, {1.05f, 1.03f, 0.94f}}, Warp::Ripple, 0.015f, 0.0f, 0.0f, true, 0.0f, 0.5f},
};
constexpr int kKidCount = sizeof(kKidPieces) / sizeof(kKidPieces[0]);

// Behind the clock and menus: calm (no microphone), dimmed, no swell.
ArtRecipe calmBackdrop(ArtRecipe r, float gain) {
  r.calm = true;
  r.gain = gain;
  r.swell = 0.0f;
  return r;
}

}  // namespace

const ArtRecipe& backdropRecipe(int i) {
  // Update 22: of the Party Puck's seven pictures only the Moon is kept (the
  // other six were cut to make room for Woodies); the kids' own follow it.
  static_assert(kKidCount + 1 == kBackdropPieces, "kBackdropPieces counts every piece");
  if (i >= 1 && i < kBackdropPieces) return kKidPieces[i - 1];
  static const ArtRecipe kFirst = calmBackdrop(kMoon, 0.34f);
  return kFirst;
}
