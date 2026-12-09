#include "patterns/EyePattern.h"

#ifndef TOTEM_VISUALIZERS_ONLY
#include "patterns/gpt/Artwork.h"
#endif

#include <cmath>

#include "fx/audio.h"
#include "fx/color.h"
#include "patterns/easing.h"
#include "patterns/shapes.h"

namespace {

using shapes::kTwoPi;

constexpr int kFibres = 144;
constexpr float kLowHz = 50.0f;
constexpr float kHighHz = 8000.0f;
constexpr float kRangeDb = 30.0f;  // how far below loud still shows at all
constexpr int kBlinkBeats = 32;
constexpr float kBlinkSeconds = 0.35f;

// Iris colours, one every 16 beats: the inner hue near the pupil and the
// outer one at the rim.
constexpr float kIrises[][2] = {
    {0.50f, 0.62f},  // aqua to blue
    {0.08f, 0.95f},  // amber to rose
    {0.55f, 0.80f},  // sky to violet
    {0.78f, 0.90f},  // violet to magenta
    {0.58f, 0.02f},  // blue to red: the wild one
};
constexpr int kIrisCount = sizeof(kIrises) / sizeof(kIrises[0]);

float clamp01(float v) { return v < 0.0f ? 0.0f : (v > 1.0f ? 1.0f : v); }

uint16_t hsv(float h, float s, float v) {
  h -= std::floor(h);
  return fx::hsv565(h, s, clamp01(v));
}

}  // namespace

void EyePattern::begin(int width, int height) {
  (void)width;
  (void)height;
  beat_.reset();
  for (float& l : levels_) l = 0.0f;
  reference_ = -40.0f;
  turn_ = 0.0f;
  hue_ = kIrises[0][0];
  open_ = 0.0f;
  sinceBlink_ = 10.0f;
  blinkedAt_ = 0;
}

// Brings each band's level up to date, against a reference that follows the
// loudest band, so quiet music and loud music both fill the iris.
void EyePattern::listen(const FrameInfo& frame) {
  float power[kBands];
  frame.audio.bands(power, kBands, kLowHz, kHighHz);
  float loudest = -120.0f;
  float db[kBands];
  for (int b = 0; b < kBands; ++b) {
    db[b] = fx::powerToDb(power[b]);
    if (db[b] > loudest) loudest = db[b];
  }
  // Up quickly, down slowly.
  easing::toward(reference_, loudest, frame.dt, loudest > reference_ ? 0.3f : 4.0f);
  for (int b = 0; b < kBands; ++b) {
    const float want = frame.galleryVariant && db[b] <= -115.f ? 0.f : clamp01((db[b] - reference_ + kRangeDb) / kRangeDb);
    easing::toward(levels_[b], want, frame.dt, want > levels_[b] ? 0.03f : 0.25f);
  }
}

void EyePattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  beat_.update(frame.dt, frame.audio);
  listen(frame);
  const bool enhanced = frame.galleryVariant;
  const float pulse = beat_.pulse() * (enhanced && frame.gentleEffects ? .34f : 1.f);
  const float t = frame.timeMs * 0.001f;

  turn_ += frame.dt * 0.12f;  // steady
  const float* iris = kIrises[(beat_.count() / 16) % kIrisCount];
  easing::towardHue(hue_, iris[0], frame.dt, 1.0f);
  float spread = iris[1] - iris[0];  // inner to outer, the short way round
  spread -= std::floor(spread + 0.5f);
  const float drift = 0.03f * std::sin(t * 0.2f);  // a slow wander between changes
  easing::toward(open_, clamp01(beat_.energy()), frame.dt, 1.5f);

  const float cx = canvas.width() * 0.5f;
  const float cy = canvas.height() * 0.5f;
  const float R = cx < cy ? cx : cy;
  const float irisR = R * (enhanced ? .69f : .86f);
  // The pupil: a resting size that opens a little in loud parts, and opens
  // wide on each kick.
  const float pupilR = R * (.22f + .06f * open_ + (enhanced ? .035f : .12f) * pulse);

  // The white of the eye round the edge, then the dark rim of the iris.
#ifndef TOTEM_VISUALIZERS_ONLY
  if (enhanced) {
    canvas.fillScreen(TFT_BLACK);
    gpt::art::draw(canvas, gpt::art::iris, {cx, cy}, {2.f * irisR, 2.f * irisR}, turn_,
                   hsv(hue_ + drift, .64f, .66f), .08f + .10f * pulse);
  } else
#endif
  {
    canvas.fillScreen(hsv(0.60f, 0.10f, 0.42f));
    canvas.fillSmoothCircle(cx, cy, R * 0.97f, hsv(0.60f, 0.08f, 0.55f));
    canvas.fillSmoothCircle(cx, cy, irisR + R * 0.05f, hsv(hue_ + spread, 0.8f, 0.10f));
    canvas.fillSmoothCircle(cx, cy, irisR, hsv(hue_ + spread * 0.5f + drift, 0.85f, 0.18f));

  }

  // The fibres: each one the colour of its place between pupil and rim,
  // lit out from the pupil as far as its band is loud.
  for (int i = 0; i < kFibres; ++i) {
    const float u = static_cast<float>(i) / kFibres;
    const float mirror = u < 0.5f ? 2.0f * u : 2.0f - 2.0f * u;  // bass, up to treble, back
    const float at = mirror * (kBands - 1);
    const int b = static_cast<int>(at);
    const float frac = at - b;
    const float level = b + 1 < kBands ? levels_[b] * (1.0f - frac) + levels_[b + 1] * frac : levels_[b];
    const float a = turn_ + kTwoPi * u;
    const float wiggle = 0.06f * std::sin(i * 2.7f + t * 0.5f);  // fibres bend a little, slowly
    const float ca = std::cos(a), sa = std::sin(a);
    const float cb = std::cos(a + wiggle), sb = std::sin(a + wiggle);
    const float r0 = pupilR + R * 0.01f;
    const float rm = r0 + (irisR - r0) * 0.5f;
    const float lit = r0 + (irisR - r0) * (0.25f + 0.75f * level);
    // A dim fibre the full width of the iris.
    if (enhanced && level < .05f) continue;
    const uint16_t dim = hsv(hue_ + spread * .7f + drift, .85f, .30f);
    if (!enhanced) {
    canvas.drawWideLine(cx + r0 * ca, cy + r0 * sa, cx + rm * cb, cy + rm * sb, 1.2f, dim);
    canvas.drawWideLine(cx + rm * cb, cy + rm * sb, cx + irisR * ca, cy + irisR * sa, 1.2f, dim);
    }
    // Its lit part, from the pupil out.
    const float mid = lit < rm ? lit : rm;
    const float hueIn = hue_ + drift, hueOut = hue_ + spread * (lit - r0) / (irisR - r0) + drift;
    const float v = (enhanced ? .32f : .55f) + .35f * level + .10f * pulse;
    canvas.drawWideLine(cx + r0 * ca, cy + r0 * sa, cx + mid * cb, cy + mid * sb, 1.8f, hsv(hueIn, 0.75f, v));
    if (lit > rm) {
      canvas.drawWideLine(cx + rm * cb, cy + rm * sb, cx + lit * ca, cy + lit * sa, 1.8f, hsv(hueOut, 0.85f, v));
    }
    // A bright bead at its tip.
    canvas.fillSmoothCircle(cx + lit * ca, cy + lit * sa, 1.5f + 1.5f * level, hsv(hueOut, 0.5f, 0.6f + 0.4f * level));
  }

  // The bright ring round the pupil, flashing on the beat, then the pupil.
  canvas.fillSmoothCircle(cx, cy, pupilR + R * 0.035f, hsv(hue_ + 0.5f, 0.6f, 0.45f + 0.55f * pulse));
  canvas.fillSmoothCircle(cx, cy, pupilR, TFT_BLACK);

  // The catch-lights: reflections stay put while the iris turns.
  canvas.fillSmoothCircle(cx - R * 0.30f, cy - R * 0.32f, R * 0.075f, hsv(0.0f, 0.0f, 0.95f));
  canvas.fillSmoothCircle(cx + R * 0.20f, cy + R * 0.24f, R * 0.03f, hsv(0.0f, 0.0f, 0.75f));

  // A blink every 32 beats: lids close from above and below and open again.
  if (beat_.beat() && beat_.count() - blinkedAt_ >= kBlinkBeats) {
    blinkedAt_ = beat_.count();
    sinceBlink_ = 0.0f;
  }
  sinceBlink_ += frame.dt;
  if (sinceBlink_ < kBlinkSeconds) {
    const float shut = std::sin(3.14159265f * sinceBlink_ / kBlinkSeconds);  // 0, closed at 1, 0
    const int h = canvas.height();
    const int lid = static_cast<int>(shut * h * 0.52f);
    const uint16_t skin = enhanced ? TFT_BLACK : hsv(.80f, .55f, .16f);
    canvas.fillRect(0, 0, canvas.width(), lid, skin);
    canvas.fillRect(0, h - lid, canvas.width(), lid, skin);
    if (!enhanced) {
      canvas.fillRect(0, lid - 3, canvas.width(), 3, hsv(0.80f, 0.4f, 0.35f));  // the lashes' edge
      canvas.fillRect(0, h - lid, canvas.width(), 3, hsv(0.80f, 0.4f, 0.35f));
    }
  }
}
