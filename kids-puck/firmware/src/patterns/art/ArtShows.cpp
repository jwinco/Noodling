#include "patterns/art/ArtShows.h"

#include "patterns/art/assets/crystal_egg.h"
#include "patterns/art/assets/disco_ball.h"
#include "patterns/art/assets/fireplace.h"
#include "patterns/art/assets/jellyfish.h"
#include "patterns/art/assets/moon.h"
#include "patterns/art/assets/moon_jelly.h"
#include "patterns/art/assets/ornament.h"
#include "patterns/art/assets/kid_butterfly.h"
#include "patterns/art/assets/kid_castle.h"
#include "patterns/art/assets/kid_digger.h"
#include "patterns/art/assets/kid_dinosaur.h"
#include "patterns/art/assets/kid_fairy.h"
#include "patterns/art/assets/kid_fire_engine.h"
#include "patterns/art/assets/kid_forest.h"
#include "patterns/art/assets/kid_garbage_truck.h"
#include "patterns/art/assets/kid_kitten.h"
#include "patterns/art/assets/kid_mermaid_shell.h"
#include "patterns/art/assets/kid_night_sky.h"
#include "patterns/art/assets/kid_owl.h"
#include "patterns/art/assets/kid_puppy.h"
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
const ArtRecipe kJellyfish = {
    "Jellyfish", kArtJellyfish, kArtJellyfishSize, Flow::Downward, Sparks::Drift, 0.55f, 0.0f, 7.0f, 0.0f, 0.045f, 0.0f,
    {AS_PAINTED, {0.85f, 1.05f, 1.2f}, {1.1f, 0.88f, 1.15f}, {0.9f, 1.1f, 1.05f}}, Warp::Tentacles, 14.0f, 0.0f, 0.0f};
const ArtRecipe kMoonJelly = {
    "Moon Jelly", kArtMoonJelly, kArtMoonJellySize, Flow::Downward, Sparks::Drift, 0.55f, 0.0f, 6.0f, 0.0f, 0.05f, 0.0f,
    {AS_PAINTED, {0.88f, 1.02f, 1.2f}, {1.1f, 0.88f, 1.15f}, {0.9f, 1.1f, 1.05f}}, Warp::Tentacles, 10.0f, 0.0f, 0.0f};
const ArtRecipe kOrnament = {
    "Ornament", kArtOrnament, kArtOrnamentSize, Flow::Around, Sparks::Twinkle, 0.12f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    {AS_PAINTED, {1.06f, 0.96f, 1.0f}, {0.96f, 1.0f, 1.08f}, {1.04f, 1.02f, 0.94f}}, Warp::Swing, 0.07f, 0.0f, 0.0f, true};
const ArtRecipe kDiscoBall = {
    "Disco Ball", kArtDiscoBall, kArtDiscoBallSize, Flow::Around, Sparks::Twinkle, 0.83f, 0.0f, 0.0f, 0.0f,
    0.0f, 0.0f, {AS_PAINTED, {0.88f, 1.02f, 1.2f}, {1.15f, 0.88f, 1.05f}, {1.1f, 1.05f, 0.85f}}, Warp::Swing, 0.09f, 0.0f, 0.0f};
const ArtRecipe kCrystalEgg = {
    "Crystal Egg", kArtCrystalEgg, kArtCrystalEggSize, Flow::Around, Sparks::Twinkle, 0.78f, 0.0f, 4.0f, 0.02f, 0.0f, 0.0f,
    {AS_PAINTED, {1.1f, 0.88f, 1.18f}, {0.88f, 1.02f, 1.2f}, {1.18f, 0.98f, 0.86f}}, Warp::Ripple, 0.03f, 0.0f, 0.0f};
const ArtRecipe kFireplace = {
    "Fireplace", kArtFireplace, kArtFireplaceSize, Flow::Upward, Sparks::Rise, 0.07f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    {AS_PAINTED, {1.15f, 0.95f, 0.85f}, {1.08f, 0.88f, 1.15f}, {1.15f, 1.02f, 0.85f}}, Warp::Flame, 3.0f, 0.0f, 0.3f, true};


// Kids Puck update 17: the kids' own pictures (art/originals/), gentle.
// Calm (no microphone), dimmed behind the clock, kept in flash.
const ArtRecipe kKidPieces[] = {
    {"Butterfly", kArtKidButterfly, kArtKidButterflySize, Flow::Around, Sparks::Twinkle, 0.58f, 0.0f, 3.0f, 0.0f, 0.0f, 0.0f,
     {AS_PAINTED, {1.06f, 0.98f, 1.04f}, {0.96f, 1.0f, 1.08f}, {1.05f, 1.03f, 0.94f}}, Warp::Ripple, 0.02f, 0.0f, 0.0f, true, 0.0f, 0.5f},
    {"Castle", kArtKidCastle, kArtKidCastleSize, Flow::Around, Sparks::Twinkle, 0.13f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
     {AS_PAINTED, {1.06f, 0.98f, 1.04f}, {0.96f, 1.0f, 1.08f}, {1.05f, 1.03f, 0.94f}}, Warp::Ripple, 0.015f, 0.0f, 0.0f, true, 0.0f, 0.5f},
    {"Digger", kArtKidDigger, kArtKidDiggerSize, Flow::Outward, Sparks::None, 0.12f, 0.0f, 3.0f, 0.0f, 0.0f, 0.0f,
     {AS_PAINTED, {1.06f, 0.98f, 1.04f}, {0.96f, 1.0f, 1.08f}, {1.05f, 1.03f, 0.94f}}, Warp::None, 0.0f, 0.0f, 0.0f, true, 0.0f, 0.5f},
    {"Dinosaur", kArtKidDinosaur, kArtKidDinosaurSize, Flow::Upward, Sparks::None, 0.3f, 0.0f, 2.0f, 0.0f, 0.0f, 0.0f,
     {AS_PAINTED, {1.06f, 0.98f, 1.04f}, {0.96f, 1.0f, 1.08f}, {1.05f, 1.03f, 0.94f}}, Warp::Roots, 4.0f, 0.0f, 0.0f, true, 0.0f, 0.5f},
    {"Fairy", kArtKidFairy, kArtKidFairySize, Flow::Around, Sparks::Twinkle, 0.12f, 0.0f, 3.0f, 0.0f, 0.0f, 0.0f,
     {AS_PAINTED, {1.06f, 0.98f, 1.04f}, {0.96f, 1.0f, 1.08f}, {1.05f, 1.03f, 0.94f}}, Warp::Ripple, 0.015f, 0.0f, 0.0f, true, 0.0f, 0.5f},
    {"Fire Engine", kArtKidFireEngine, kArtKidFireEngineSize, Flow::Outward, Sparks::None, 0.0f, 0.0f, 3.0f, 0.0f, 0.0f, 0.0f,
     {AS_PAINTED, {1.06f, 0.98f, 1.04f}, {0.96f, 1.0f, 1.08f}, {1.05f, 1.03f, 0.94f}}, Warp::None, 0.0f, 0.0f, 0.0f, true, 0.0f, 0.5f},
    {"Forest", kArtKidForest, kArtKidForestSize, Flow::Upward, Sparks::Drift, 0.2f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
     {AS_PAINTED, {1.06f, 0.98f, 1.04f}, {0.96f, 1.0f, 1.08f}, {1.05f, 1.03f, 0.94f}}, Warp::Roots, 3.0f, 0.0f, 0.0f, true, 0.0f, 0.42f},
    {"Garbage Truck", kArtKidGarbageTruck, kArtKidGarbageTruckSize, Flow::Outward, Sparks::None, 0.3f, 0.0f, 3.0f, 0.0f, 0.0f, 0.0f,
     {AS_PAINTED, {1.06f, 0.98f, 1.04f}, {0.96f, 1.0f, 1.08f}, {1.05f, 1.03f, 0.94f}}, Warp::None, 0.0f, 0.0f, 0.0f, true, 0.0f, 0.5f},
    {"Kitten", kArtKidKitten, kArtKidKittenSize, Flow::Outward, Sparks::None, 0.6f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
     {AS_PAINTED, {1.06f, 0.98f, 1.04f}, {0.96f, 1.0f, 1.08f}, {1.05f, 1.03f, 0.94f}}, Warp::Ripple, 0.015f, 0.0f, 0.0f, true, 0.0f, 0.5f},
    {"Mermaid Shell", kArtKidMermaidShell, kArtKidMermaidShellSize, Flow::Upward, Sparks::Rise, 0.55f, 0.0f, 2.0f, 0.0f, 0.0f, 0.0f,
     {AS_PAINTED, {1.06f, 0.98f, 1.04f}, {0.96f, 1.0f, 1.08f}, {1.05f, 1.03f, 0.94f}}, Warp::Ripple, 0.02f, 0.0f, 0.0f, true, 0.0f, 0.5f},
    {"Night Sky", kArtKidNightSky, kArtKidNightSkySize, Flow::Around, Sparks::Twinkle, 0.14f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
     {AS_PAINTED, {1.06f, 0.98f, 1.04f}, {0.96f, 1.0f, 1.08f}, {1.05f, 1.03f, 0.94f}}, Warp::Ripple, 0.01f, 0.0f, 0.0f, true, 0.0f, 0.42f},
    {"Owl", kArtKidOwl, kArtKidOwlSize, Flow::Around, Sparks::Twinkle, 0.12f, 0.0f, 2.0f, 0.0f, 0.0f, 0.0f,
     {AS_PAINTED, {1.06f, 0.98f, 1.04f}, {0.96f, 1.0f, 1.08f}, {1.05f, 1.03f, 0.94f}}, Warp::Roots, 3.0f, 0.0f, 0.0f, true, 0.0f, 0.5f},
    {"Puppy", kArtKidPuppy, kArtKidPuppySize, Flow::Outward, Sparks::None, 0.1f, 0.0f, 2.0f, 0.0f, 0.0f, 0.0f,
     {AS_PAINTED, {1.06f, 0.98f, 1.04f}, {0.96f, 1.0f, 1.08f}, {1.05f, 1.03f, 0.94f}}, Warp::Ripple, 0.015f, 0.0f, 0.0f, true, 0.0f, 0.5f},
    {"Rainbow", kArtKidRainbow, kArtKidRainbowSize, Flow::Around, Sparks::Twinkle, 0.9f, 0.0f, 3.0f, 0.0f, 0.0f, 0.0f,
     {AS_PAINTED, {1.06f, 0.98f, 1.04f}, {0.96f, 1.0f, 1.08f}, {1.05f, 1.03f, 0.94f}}, Warp::None, 0.0f, 0.0f, 0.0f, true, 0.0f, 0.5f},
    {"Rocket", kArtKidRocket, kArtKidRocketSize, Flow::Upward, Sparks::Rise, 0.08f, 0.0f, 4.0f, 0.0f, 0.0f, 0.0f,
     {AS_PAINTED, {1.06f, 0.98f, 1.04f}, {0.96f, 1.0f, 1.08f}, {1.05f, 1.03f, 0.94f}}, Warp::None, 0.0f, 0.0f, 0.0f, true, 0.0f, 0.5f},
    {"Unicorn", kArtKidUnicorn, kArtKidUnicornSize, Flow::Around, Sparks::Twinkle, 0.9f, 0.0f, 2.0f, 0.0f, 0.0f, 0.0f,
     {AS_PAINTED, {1.06f, 0.98f, 1.04f}, {0.96f, 1.0f, 1.08f}, {1.05f, 1.03f, 0.94f}}, Warp::Roots, 3.0f, 0.0f, 0.0f, true, 0.0f, 0.5f},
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
  static_assert(kKidCount + 7 == kBackdropPieces, "kBackdropPieces counts every piece");
  if (i >= 7 && i < kBackdropPieces) return kKidPieces[i - 7];
  static const ArtRecipe kAll[7] = {
      calmBackdrop(kMoon, 0.34f),      calmBackdrop(kJellyfish, 0.42f), calmBackdrop(kMoonJelly, 0.45f),
      calmBackdrop(kOrnament, 0.45f),  calmBackdrop(kDiscoBall, 0.40f), calmBackdrop(kCrystalEgg, 0.45f),
      calmBackdrop(kFireplace, 0.45f)};
  return kAll[i < 0 ? 0 : (i >= 7 ? 6 : i)];
}
