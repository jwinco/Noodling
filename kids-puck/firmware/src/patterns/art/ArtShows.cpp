#include "patterns/art/ArtShows.h"

#include "patterns/art/assets/crystal_egg.h"
#include "patterns/art/assets/disco_ball.h"
#include "patterns/art/assets/fireplace.h"
#include "patterns/art/assets/jellyfish.h"
#include "patterns/art/assets/moon.h"
#include "patterns/art/assets/moon_jelly.h"
#include "patterns/art/assets/ornament.h"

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

// Behind the clock and menus: calm (no microphone), dimmed, no swell.
ArtRecipe calmBackdrop(ArtRecipe r, float gain) {
  r.calm = true;
  r.gain = gain;
  r.swell = 0.0f;
  return r;
}

}  // namespace

const ArtRecipe& backdropRecipe(int i) {
  static const ArtRecipe kAll[kBackdropPieces] = {
      calmBackdrop(kMoon, 0.34f),      calmBackdrop(kJellyfish, 0.42f), calmBackdrop(kMoonJelly, 0.45f),
      calmBackdrop(kOrnament, 0.45f),  calmBackdrop(kDiscoBall, 0.40f), calmBackdrop(kCrystalEgg, 0.45f),
      calmBackdrop(kFireplace, 0.45f)};
  return kAll[i < 0 ? 0 : (i >= kBackdropPieces ? kBackdropPieces - 1 : i)];
}
