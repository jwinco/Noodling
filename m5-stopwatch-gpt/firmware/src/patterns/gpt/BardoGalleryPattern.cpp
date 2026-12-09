#ifndef TOTEM_VISUALIZERS_ONLY

#include "patterns/gpt/BardoGalleryPattern.h"

#include "fx/color.h"
#include "patterns/gpt/LocalExperiences.h"
#include "patterns/gpt/Artwork.h"

namespace {

constexpr float kTau = 6.283185307f;
constexpr int kSkulls = 16;

int pixel(float v) { return static_cast<int>(std::lround(v)); }

}  // namespace

namespace gpt {

void BardoGalleryPattern::begin(int, int) {
  beat_.reset();
  turn_ = time_ = hue_ = 0.f;
  sinceBeat_ = 10.f;
  beatSkull_ = 0;
}

void BardoGalleryPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  beat_.update(frame.dt, frame.audio);
  const float dt = std::clamp(frame.dt, 0.f, .05f);
  const float accent = frame.gentleEffects ? .34f : 1.f;
  const float pulse = beat_.pulse() * accent;
  turn_ = std::fmod(turn_ + dt * .083f, kTau);
  time_ = std::fmod(time_ + dt, 600.f);
  sinceBeat_ = std::min(10.f, sinceBeat_ + dt);
  if (beat_.beat()) {
    sinceBeat_ = 0.f;
    beatSkull_ = (beatSkull_ + 3) % kSkulls;
  }
  const float palettes[] = {.51f, .76f, .58f, .09f};
  const float targetHue = palettes[(beat_.count() / 16) % 4] + eventHueOffset();
  hue_ += (targetHue - hue_) * ease(dt, 1.55f);
  const auto tint = fx::hsv565(hue_, .77f, .68f);
  const V2 center{canvas.width() * .5f, canvas.height() * .5f};
  const float radius = std::min(center.x, center.y);
  const float scale = radius / 233.f;
  canvas.fillScreen(TFT_BLACK);

  // A texture layer follows the iris, the pupil follows its own gaze, and
  // the two corneal reflections move differently from either surface.
  const float breathe = std::sin(time_ * .78f);
  const V2 irisCenter = center + V2{5.f * std::sin(time_ * .32f), 4.f * std::cos(time_ * .29f)} * scale;
  const float irisSize = scale * (229.f + 6.f * breathe + 7.f * pulse);
  art::draw(canvas, art::iris, irisCenter, {irisSize, irisSize * (1.f + .022f * breathe)},
            .052f * std::sin(time_ * .44f), tint, .035f + .08f * pulse + .055f * beat_.bass());
  const V2 pupil = irisCenter + V2{2.5f * std::sin(time_ * .32f), 2.f * std::cos(time_ * .29f)} * scale;
  const float pupilRadius = (25.f + 2.f * breathe + 2.7f * pulse) * scale;
  canvas.fillCircle(pixel(pupil.x), pixel(pupil.y), pixel(pupilRadius), TFT_BLACK);
  const V2 reflection = pupil + V2{-.36f + .08f * std::sin(time_ * .53f), -.32f} * pupilRadius;
  canvas.fillEllipse(pixel(reflection.x), pixel(reflection.y), pixel(pupilRadius * .27f),
                     pixel(pupilRadius * .13f), fx::hsv565(.56f, .25f, .69f + .21f * pulse));
  canvas.fillCircle(pixel(pupil.x + pupilRadius * .39f), pixel(pupil.y + pupilRadius * .35f),
                    std::max(1, pixel(2.f * scale)), fx::hsv565(.54f, .29f, .58f));

  for (int i = 0; i < kSkulls; ++i) {
    const float phase = i * kTau / kSkulls;
    const float angle = turn_ + phase;
    const float orbit = radius * (.755f + .017f * std::sin(phase * 3.f + time_ * .67f));
    const V2 position = center + V2{std::cos(angle), std::sin(angle)} * orbit;
    const float orientation = angle + kTau * .25f + .14f * std::sin(time_ * .86f + phase * 4.f);
    const float s = scale * (1.f + .08f * std::sin(time_ * .53f + phase * 5.f));
    const float distance = static_cast<float>((i - beatSkull_ + kSkulls) % kSkulls);
    const float wave = accent * std::max(0.f, 1.f - std::abs(sinceBeat_ - distance * .046f) * 12.f);
    art::draw(canvas, art::cranium, position, {41.f * s, 48.f * s}, orientation, tint, .11f * wave);

    if (wave > .08f) {
      const V2 across{std::cos(orientation), std::sin(orientation)};
      const V2 down{-across.y, across.x};
      for (int side : {-1, 1}) {
        const V2 socket = position + (across * (side * 9.8f) + down * 3.f) * s;
        canvas.fillCircle(pixel(socket.x), pixel(socket.y), std::max(1, pixel((1.f + wave) * s)),
                          fx::hsv565(hue_, .45f, .45f + .4f * wave));
      }
    }
  }
}

}  // namespace gpt

#endif
