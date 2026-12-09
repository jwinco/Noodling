#include "patterns/art/ArtShows.h"

#include "patterns/art/assets/bardo.h"
#include "patterns/art/assets/disco_ball.h"
#include "patterns/art/assets/jellyfish.h"
#include "patterns/art/assets/kundalini.h"
#include "patterns/art/assets/living_faultline.h"
#include "patterns/art/assets/mycelium.h"
#include "patterns/art/assets/rose_bloom.h"
#include "patterns/art/assets/sacred_lotus.h"
#include "patterns/art/assets/the_burn.h"

namespace {

using Flow = ArtRecipe::Flow;
using Sparks = ArtRecipe::Sparks;
using Warp = ArtRecipe::Warp;

// Red, green and blue gains eased in every sixteen beats: as painted, then
// three gentle tints.
#define AS_PAINTED {1.0f, 1.0f, 1.0f}

// name, picture, flow of light, sparks, spark hue, turn (rad/s), bob (px),
// swell, squash, eye radius, tints, warp, warp amount, centre height, flicker
const ArtRecipe kBardo = {
    "Painted Bardo", kArtBardo, kArtBardoSize, Flow::Eye, Sparks::Radiate, 0.11f, 0.0f, 0.0f, 0.012f, 0.0f, 0.6f,
    {AS_PAINTED, {1.1f, 0.88f, 1.18f}, {0.88f, 1.02f, 1.2f}, {1.18f, 0.98f, 0.86f}}, Warp::Eye, 0.0f, 0.477f, 0.0f};
const ArtRecipe kFaultline = {
    "Painted Faultline", kArtLivingFaultline, kArtLivingFaultlineSize, Flow::Outward, Sparks::Drift, 0.85f, 0.02f,
    0.0f, 0.0f, 0.0f, 0.0f,
    {AS_PAINTED, {1.15f, 0.9f, 1.0f}, {1.05f, 0.85f, 1.2f}, {0.85f, 1.05f, 1.2f}}, Warp::Ripple, 0.04f, 0.0f, 0.0f};
const ArtRecipe kRose = {
    "Painted Rose", kArtRoseBloom, kArtRoseBloomSize, Flow::Outward, Sparks::Drift, 0.92f, 0.025f, 0.0f, 0.025f, 0.0f,
    0.0f, {AS_PAINTED, {1.12f, 0.9f, 0.95f}, {1.0f, 0.88f, 1.18f}, {1.15f, 1.0f, 0.88f}}, Warp::Ripple, 0.07f, 0.0f, 0.0f};
const ArtRecipe kJellyfish = {
    "Jellyfish", kArtJellyfish, kArtJellyfishSize, Flow::Downward, Sparks::Drift, 0.55f, 0.0f, 7.0f, 0.0f, 0.045f, 0.0f,
    {AS_PAINTED, {0.85f, 1.05f, 1.2f}, {1.1f, 0.88f, 1.15f}, {0.9f, 1.1f, 1.05f}}, Warp::Tentacles, 14.0f, 0.0f, 0.0f};
const ArtRecipe kMycelium = {
    "Mycelium", kArtMycelium, kArtMyceliumSize, Flow::Downward, Sparks::Rise, 0.8f, 0.0f, 0.0f, 0.01f, 0.0f, 0.0f,
    {AS_PAINTED, {1.15f, 0.95f, 0.85f}, {0.88f, 1.0f, 1.2f}, {1.05f, 0.85f, 1.2f}}, Warp::Roots, 6.0f, 0.0f, 0.0f};
const ArtRecipe kKundalini = {
    "Painted Kundalini", kArtKundalini, kArtKundaliniSize, Flow::Upward, Sparks::Rise, 0.12f, 0.0f, 0.0f, 0.0f, 0.0f,
    0.0f, {AS_PAINTED, {1.15f, 1.0f, 0.85f}, {0.88f, 1.05f, 1.2f}, {1.08f, 0.88f, 1.18f}}, Warp::Slither, 7.0f, 0.0f, 0.0f};
const ArtRecipe kBurn = {
    "Painted Burn", kArtTheBurn, kArtTheBurnSize, Flow::Upward, Sparks::Rise, 0.06f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    {AS_PAINTED, {1.15f, 0.92f, 0.8f}, {1.08f, 0.88f, 1.15f}, {1.15f, 1.02f, 0.85f}}, Warp::Flame, 5.0f, 0.0f, 0.22f};
const ArtRecipe kDiscoBall = {
    "Painted Disco Ball", kArtDiscoBall, kArtDiscoBallSize, Flow::Around, Sparks::Twinkle, 0.83f, 0.0f, 0.0f, 0.0f,
    0.0f, 0.0f, {AS_PAINTED, {0.88f, 1.02f, 1.2f}, {1.15f, 0.88f, 1.05f}, {1.1f, 1.05f, 0.85f}}, Warp::Swing, 0.09f, 0.0f, 0.0f};
const ArtRecipe kLotus = {
    "Sacred Lotus", kArtSacredLotus, kArtSacredLotusSize, Flow::Outward, Sparks::Rise, 0.12f, 0.0f, 0.0f, 0.02f, 0.0f,
    0.0f, {AS_PAINTED, {1.1f, 0.9f, 1.12f}, {0.9f, 1.0f, 1.18f}, {1.15f, 1.0f, 0.88f}}, Warp::Ripple, 0.06f, 0.0f, 0.0f};

}  // namespace

#ifndef TOTEM_VISUALIZERS_ONLY  // the paintings are only in the full build
ArtPattern paintedBardo(kBardo);
ArtPattern paintedFaultline(kFaultline);
ArtPattern paintedRose(kRose);
ArtPattern jellyfishArt(kJellyfish);
ArtPattern myceliumArt(kMycelium);
ArtPattern paintedKundalini(kKundalini);
ArtPattern paintedBurn(kBurn);
ArtPattern paintedDiscoBall(kDiscoBall);
ArtPattern sacredLotusArt(kLotus);
#endif
