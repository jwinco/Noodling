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
#include "patterns/art/assets/iris.h"
#include "patterns/art/assets/skull.h"
#include "patterns/art/assets/moon_jelly.h"
#include "patterns/art/assets/crystal_egg.h"
#include "patterns/art/assets/alien_glow.h"
#include "patterns/art/assets/obsidian.h"
#include "patterns/art/assets/serpent.h"
#include "patterns/art/assets/the_man.h"
#include "patterns/art/assets/flip_lighter.h"
#include "patterns/art/assets/honeybee.h"
#include "patterns/art/assets/mirror_ball.h"
#include "patterns/art/assets/grill_dog.h"
#include "patterns/art/assets/ornament.h"
#include "patterns/art/assets/fireplace.h"
#include "patterns/art/assets/laser_piggy.h"
#include "patterns/art/assets/fight_for_love.h"
#include "patterns/art/assets/laser_halo.h"
#include "patterns/art/assets/shades_duo.h"
#include "patterns/art/assets/team_celeste.h"
#include "patterns/art/assets/piggy_badge.h"
#include "patterns/art/assets/celeste_letters.h"
#include "patterns/art/assets/piggy_letters.h"
#ifdef TOTEM_MOLLY  // Molly's pieces are in her edition only (update 44)
#include "patterns/art/assets/moon.h"
#include "patterns/art/assets/rose_petal.h"
#include "patterns/art/assets/orchid_petal.h"
#include "patterns/art/assets/teal_slate.h"
#endif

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

// Update 43: pieces ChatGPT made on its own branch (artwork atlases, 9 December),
// each cut out and set on black. The Holiday two are calm (no beat).
const ArtRecipe kIris = {
    "Iris", kArtIris, kArtIrisSize, Flow::Outward, Sparks::Radiate, 0.5f, 0.03f, 0.0f, 0.012f, 0.0f, 0.0f,
    {AS_PAINTED, {0.88f, 1.02f, 1.2f}, {1.1f, 0.88f, 1.15f}, {0.9f, 1.1f, 1.05f}}, Warp::Ripple, 0.07f, 0.0f, 0.0f};
const ArtRecipe kSkull = {
    "Skull", kArtSkull, kArtSkullSize, Flow::Outward, Sparks::Drift, 0.1f, 0.0f, 0.0f, 0.015f, 0.0f, 0.0f,
    {AS_PAINTED, {1.15f, 0.95f, 0.85f}, {1.08f, 0.88f, 1.15f}, {1.15f, 1.02f, 0.85f}}, Warp::Roots, 4.0f, 0.0f, 0.0f};
const ArtRecipe kMoonJelly = {
    "Moon Jelly", kArtMoonJelly, kArtMoonJellySize, Flow::Downward, Sparks::Drift, 0.55f, 0.0f, 6.0f, 0.0f, 0.05f, 0.0f,
    {AS_PAINTED, {0.88f, 1.02f, 1.2f}, {1.1f, 0.88f, 1.15f}, {0.9f, 1.1f, 1.05f}}, Warp::Tentacles, 10.0f, 0.0f, 0.0f};
const ArtRecipe kCrystalEgg = {
    "Crystal Egg", kArtCrystalEgg, kArtCrystalEggSize, Flow::Around, Sparks::Twinkle, 0.78f, 0.0f, 4.0f, 0.02f, 0.0f, 0.0f,
    {AS_PAINTED, {1.1f, 0.88f, 1.18f}, {0.88f, 1.02f, 1.2f}, {1.18f, 0.98f, 0.86f}}, Warp::Ripple, 0.03f, 0.0f, 0.0f};
const ArtRecipe kAlienGlow = {
    "Alien Glow", kArtAlienGlow, kArtAlienGlowSize, Flow::Outward, Sparks::Drift, 0.47f, 0.0f, 0.0f, 0.0f, 0.035f, 0.0f,
    {AS_PAINTED, {0.88f, 1.02f, 1.2f}, {1.1f, 0.88f, 1.15f}, {0.9f, 1.1f, 1.05f}}, Warp::Ripple, 0.05f, 0.0f, 0.0f};
const ArtRecipe kObsidian = {
    "Obsidian", kArtObsidian, kArtObsidianSize, Flow::Around, Sparks::Twinkle, 0.75f, 0.04f, 0.0f, 0.015f, 0.0f, 0.0f,
    {AS_PAINTED, {1.1f, 0.88f, 1.18f}, {0.88f, 1.02f, 1.2f}, {1.18f, 0.98f, 0.86f}}, Warp::Ripple, 0.025f, 0.0f, 0.0f};
const ArtRecipe kSerpent = {
    "Serpent", kArtSerpent, kArtSerpentSize, Flow::Upward, Sparks::Drift, 0.5f, 0.0f, 0.0f, 0.01f, 0.0f, 0.0f,
    {AS_PAINTED, {0.9f, 1.06f, 1.08f}, {0.86f, 1.02f, 1.18f}, {1.0f, 1.08f, 0.96f}}, Warp::Slither, 6.0f, 0.0f, 0.0f};
const ArtRecipe kTheMan = {
    "The Man", kArtTheMan, kArtTheManSize, Flow::Upward, Sparks::Rise, 0.07f, 0.0f, 0.0f, 0.01f, 0.0f, 0.0f,
    {AS_PAINTED, {1.15f, 0.95f, 0.85f}, {1.08f, 0.88f, 1.15f}, {1.15f, 1.02f, 0.85f}}, Warp::Flame, 4.0f, 0.0f, 0.2f};
const ArtRecipe kFlipLighter = {
    "Flip Lighter", kArtFlipLighter, kArtFlipLighterSize, Flow::Upward, Sparks::Rise, 0.08f, 0.0f, 0.0f, 0.01f, 0.0f, 0.0f,
    {AS_PAINTED, {1.1f, 0.88f, 1.18f}, {0.88f, 1.02f, 1.2f}, {1.18f, 0.98f, 0.86f}}, Warp::Flame, 3.0f, 0.0f, 0.15f};
const ArtRecipe kHoneybee = {
    "Honeybee", kArtHoneybee, kArtHoneybeeSize, Flow::Around, Sparks::Drift, 0.12f, 0.0f, 6.0f, 0.012f, 0.0f, 0.0f,
    {AS_PAINTED, {1.15f, 0.95f, 0.85f}, {1.08f, 0.88f, 1.15f}, {1.15f, 1.02f, 0.85f}}, Warp::Swing, 0.06f, 0.0f, 0.0f};
const ArtRecipe kMirrorBall = {
    "Mirror Ball", kArtMirrorBall, kArtMirrorBallSize, Flow::Around, Sparks::Twinkle, 0.83f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    {AS_PAINTED, {0.88f, 1.02f, 1.2f}, {1.1f, 0.88f, 1.15f}, {0.9f, 1.1f, 1.05f}}, Warp::Swing, 0.09f, 0.0f, 0.0f};
const ArtRecipe kGrillDog = {
    "Grill Dog", kArtGrillDog, kArtGrillDogSize, Flow::Outward, Sparks::Rise, 0.06f, 0.0f, 5.0f, 0.02f, 0.0f, 0.0f,
    {AS_PAINTED, {1.15f, 0.95f, 0.85f}, {1.08f, 0.88f, 1.15f}, {1.15f, 1.02f, 0.85f}}, Warp::Ripple, 0.03f, 0.0f, 0.0f};
const ArtRecipe kOrnament = {
    "Ornament", kArtOrnament, kArtOrnamentSize, Flow::Around, Sparks::Twinkle, 0.12f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    {AS_PAINTED, {1.06f, 0.96f, 1.0f}, {0.96f, 1.0f, 1.08f}, {1.04f, 1.02f, 0.94f}}, Warp::Swing, 0.07f, 0.0f, 0.0f, true};
const ArtRecipe kFireplace = {
    "Fireplace", kArtFireplace, kArtFireplaceSize, Flow::Upward, Sparks::Rise, 0.07f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    {AS_PAINTED, {1.15f, 0.95f, 0.85f}, {1.08f, 0.88f, 1.15f}, {1.15f, 1.02f, 0.85f}}, Warp::Flame, 3.0f, 0.0f, 0.3f, true};
// Update 45: Celeste's pictures, from the owner; since update 47 ChatGPT's
// round crops of them (art/originals/celeste/chatgpt-2026-12-11/). Photos
// are drawn sharp (every pixel) with calm skin, so faces stay natural and
// the light moves round them. Then update 47's badges and lettering.
const ArtRecipe kLaserPiggy = {
    "Laser Piggy", kArtLaserPiggy, kArtLaserPiggySize, Flow::Outward, Sparks::Twinkle, 0.8f, 0.0f, 0.0f, 0.02f, 0.0f, 0.0f,
    {AS_PAINTED, {1.1f, 0.88f, 1.18f}, {0.88f, 1.02f, 1.2f}, {1.15f, 0.95f, 1.0f}}, Warp::Swing, 0.05f, 0.0f, 0.0f,
    false, 0.0f, 1.0f, true, false};
const ArtRecipe kFightForLove = {
    "Fight For Love", kArtFightForLove, kArtFightForLoveSize, Flow::Outward, Sparks::Radiate, 0.1f, 0.0f, 0.0f, 0.012f, 0.0f, 0.0f,
    {AS_PAINTED, {1.08f, 0.92f, 1.12f}, {1.12f, 1.0f, 0.88f}, {1.0f, 0.9f, 1.15f}}, Warp::Ripple, 0.03f, 0.0f, 0.0f,
    false, 0.0f, 0.85f, true, true};
const ArtRecipe kLaserHalo = {
    "Laser Halo", kArtLaserHalo, kArtLaserHaloSize, Flow::Outward, Sparks::Radiate, 0.85f, 0.0f, 0.0f, 0.012f, 0.0f, 0.0f,
    {AS_PAINTED, {0.92f, 1.0f, 1.15f}, {1.12f, 0.9f, 1.05f}, {1.1f, 1.04f, 0.9f}}, Warp::Ripple, 0.025f, 0.0f, 0.0f,
    false, 0.0f, 0.85f, true, true};
const ArtRecipe kShadesDuo = {
    "Shades Duo", kArtShadesDuo, kArtShadesDuoSize, Flow::Around, Sparks::Twinkle, 0.55f, 0.0f, 0.0f, 0.012f, 0.0f, 0.0f,
    {AS_PAINTED, {1.1f, 0.9f, 1.1f}, {0.9f, 1.02f, 1.15f}, {1.12f, 1.0f, 0.9f}}, Warp::Ripple, 0.025f, 0.0f, 0.0f,
    false, 0.0f, 0.92f, true, true};
const ArtRecipe kTeamCeleste = {
    "Team Celeste", kArtTeamCeleste, kArtTeamCelesteSize, Flow::Around, Sparks::Twinkle, 0.55f, 0.0f, 0.0f, 0.025f, 0.0f, 0.0f,
    {AS_PAINTED, {1.1f, 0.88f, 1.15f}, {0.88f, 1.05f, 1.15f}, {1.12f, 1.0f, 0.9f}}, Warp::Swing, 0.05f, 0.0f, 0.0f,
    false, 0.0f, 1.0f, true, false};
const ArtRecipe kPiggyBadge = {
    "Piggy Badge", kArtPiggyBadge, kArtPiggyBadgeSize, Flow::Upward, Sparks::Rise, 0.05f, 0.0f, 0.0f, 0.025f, 0.0f, 0.0f,
    {AS_PAINTED, {1.12f, 0.95f, 0.88f}, {1.05f, 0.88f, 1.15f}, {0.95f, 1.0f, 1.12f}}, Warp::Ripple, 0.04f, 0.0f, 0.0f,
    false, 0.0f, 1.0f, true, false};
const ArtRecipe kCelesteLetters = {
    "Celeste Letters", kArtCelesteLetters, kArtCelesteLettersSize, Flow::Upward, Sparks::Twinkle, 0.5f, 0.0f, 0.0f, 0.03f, 0.0f, 0.0f,
    {AS_PAINTED, {1.1f, 0.9f, 1.15f}, {0.9f, 1.05f, 1.15f}, {1.15f, 0.95f, 1.05f}}, Warp::Ripple, 0.05f, 0.0f, 0.0f,
    false, 0.0f, 1.0f, true, false};
const ArtRecipe kPiggyLetters = {
    "Piggy Letters", kArtPiggyLetters, kArtPiggyLettersSize, Flow::Upward, Sparks::Rise, 0.06f, 0.0f, 0.0f, 0.03f, 0.0f, 0.0f,
    {AS_PAINTED, {1.12f, 0.95f, 0.85f}, {1.08f, 0.88f, 1.12f}, {1.15f, 1.02f, 0.85f}}, Warp::Flame, 2.5f, 0.0f, 0.12f,
    false, 0.0f, 1.0f, true, false};

#ifdef TOTEM_MOLLY
const ArtRecipe kMoon = {
    "Moon", kArtMoon, kArtMoonSize, Flow::Around, Sparks::Twinkle, 0.6f, 0.015f, 0.0f, 0.012f, 0.0f, 0.0f,
    {AS_PAINTED, {0.88f, 1.02f, 1.2f}, {1.1f, 0.88f, 1.15f}, {0.9f, 1.1f, 1.05f}}, Warp::Ripple, 0.02f, 0.0f, 0.0f};
const ArtRecipe kRosePetal = {
    "Rose Petal", kArtRosePetal, kArtRosePetalSize, Flow::Outward, Sparks::Drift, 0.95f, 0.0f, 6.0f, 0.012f, 0.0f, 0.0f,
    {AS_PAINTED, {1.06f, 0.96f, 1.0f}, {0.96f, 1.0f, 1.08f}, {1.04f, 1.02f, 0.94f}}, Warp::Swing, 0.08f, 0.0f, 0.0f};
const ArtRecipe kOrchidPetal = {
    "Orchid Petal", kArtOrchidPetal, kArtOrchidPetalSize, Flow::Outward, Sparks::Drift, 0.85f, 0.0f, 6.0f, 0.012f, 0.0f, 0.0f,
    {AS_PAINTED, {1.06f, 0.96f, 1.0f}, {0.96f, 1.0f, 1.08f}, {1.04f, 1.02f, 0.94f}}, Warp::Swing, 0.08f, 0.0f, 0.0f};
const ArtRecipe kTealSlate = {
    "Teal Slate", kArtTealSlate, kArtTealSlateSize, Flow::Downward, Sparks::Drift, 0.5f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    {AS_PAINTED, {0.9f, 1.06f, 1.08f}, {0.86f, 1.02f, 1.18f}, {1.0f, 1.08f, 0.96f}}, Warp::Ripple, 0.04f, 0.0f, 0.0f};

// Her menu and clock backgrounds (update 44): the same pieces, calm (no
// microphone), dimmed so the text over them reads, and slow.
ArtRecipe calmBackdrop(ArtRecipe r, float gain) {
  r.calm = true;
  r.gain = gain;
  r.swell = 0.0f;
  return r;
}
#endif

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

// Update 43's pieces, made in PSRAM by the registry (allPatterns()).
// Molly's four (14 to 17) are only in her edition.
const ArtRecipe& galleryRecipe(int i) {
  static const ArtRecipe* const kAll[] = {&kIris, &kSkull, &kMoonJelly, &kCrystalEgg, &kAlienGlow, &kObsidian, &kSerpent, &kTheMan, &kFlipLighter, &kHoneybee, &kMirrorBall, &kGrillDog, &kOrnament, &kFireplace,
#ifdef TOTEM_MOLLY
                                          &kMoon, &kRosePetal, &kOrchidPetal, &kTealSlate
#endif
  };
  return *kAll[i];
}

const ArtRecipe& celesteRecipe(int i) {
  static const ArtRecipe* const kAll[kCelestePieces] = {&kLaserPiggy,  &kFightForLove,   &kLaserHalo,     &kShadesDuo,
                                                        &kTeamCeleste, &kPiggyBadge, &kCelesteLetters, &kPiggyLetters};
  return *kAll[i];
}

#ifdef TOTEM_MOLLY
const ArtRecipe& backdropRecipe(int i) {
  static const ArtRecipe kAll[kBackdropPieces] = {calmBackdrop(kMoon, 0.45f), calmBackdrop(kTealSlate, 0.42f),
                                                  calmBackdrop(kOrchidPetal, 0.45f), calmBackdrop(kRosePetal, 0.45f)};
  return kAll[i];
}

namespace {
ArtRecipe glowing(ArtRecipe r, float gain) {
  r = calmBackdrop(r, gain);
  r.pulseEvery = 1.0f;
  return r;
}
}  // namespace

const ArtRecipe& meditationRecipe(int i) {
  static const ArtRecipe kAll[kBackdropPieces] = {glowing(kMoon, 0.62f), glowing(kTealSlate, 0.58f),
                                                  glowing(kOrchidPetal, 0.6f), glowing(kRosePetal, 0.6f)};
  return kAll[i];
}
#endif
