#include "patterns/MoodRingPattern.h"

#include <cmath>
#include <cstdio>

#include "fx/swarm.h"
#include "patterns/PartyInfo.h"

namespace {

constexpr float kPi = 3.14159265f;
constexpr int kWheel = 36;

float moodHue(int mood) { return (mood - 1) / 254.0f; }

}  // namespace

void MoodRingPattern::begin(int width, int height) {
  (void)width;
  (void)height;
  beat_.reset();
  touches_.reset();
}

void MoodRingPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  beat_.update(frame.dt, frame.audio);
  touches_.update(frame.dt, frame.touch);
  time_ += frame.dt;
  const float pulse = beat_.pulse();
  const float cx = canvas.width() * 0.5f, cy = canvas.height() * 0.5f;
  const float R = cx < cy ? cx : cy;
  PartyInfo& party = *frame.party;
  const fx::Crew& crew = *party.crew;

  // A tap on the wheel picks that colour; in the middle, clears it.
  if (touches_.tap()) {
    const float dx = touches_.x() - cx, dy = touches_.y() - cy, d = std::sqrt(dx * dx + dy * dy);
    if (d > R * 0.72f) {
      float h = std::atan2(dy, dx) / (2 * kPi) + 0.25f;
      h -= std::floor(h);
      party.mood = 1 + static_cast<int>(h * 254.0f + 0.5f);
      party.moodChanged = true;
    } else if (d < R * 0.3f && party.mood != 0) {
      party.mood = 0;
      party.moodChanged = true;
    }
  }

  // Everyone's moods, this watch's first.
  float hues[fx::Crew::kMaxMembers + 1];
  int n = 0;
  if (party.mood != 0) hues[n++] = moodHue(party.mood);
  for (int i = 0; i < crew.count(); ++i) {
    if (crew.member(i).mood != 0) hues[n++] = moodHue(crew.member(i).mood);
  }
  float agree = 0.0f;
  const float mean = fx::meanHue(hues, n, &agree);

  canvas.fillScreen(n > 0 ? os::hsv(mean, 0.8f * agree, 0.05f + 0.04f * pulse) : TFT_BLACK);

  // The wheel, the chosen colour marked.
  const float rw = R * 0.86f;
  for (int i = 0; i < kWheel; ++i) {
    const float h = static_cast<float>(i) / kWheel;
    const float a = (h - 0.25f) * 2 * kPi;
    const bool mine = party.mood != 0 && std::fabs(h - moodHue(party.mood)) < 0.5f / kWheel + 0.001f;
    const float r = R * (mine ? 0.085f : 0.06f) * (1.0f + 0.25f * pulse);
    canvas.fillCircle(static_cast<int>(cx + rw * std::cos(a)), static_cast<int>(cy + rw * std::sin(a)),
                      static_cast<int>(r), os::hsv(h, 0.9f, mine ? 1.0f : 0.7f));
    if (mine) {
      canvas.drawCircle(static_cast<int>(cx + rw * std::cos(a)), static_cast<int>(cy + rw * std::sin(a)),
                        static_cast<int>(r + 4), TFT_WHITE);
    }
  }

  // Friends' moods inside the wheel.
  int k = 0;
  for (int i = 0; i < crew.count(); ++i) {
    const fx::CrewMember& m = crew.member(i);
    if (m.mood == 0) continue;
    const float a = (moodHue(m.mood) - 0.25f) * 2 * kPi + 0.08f * (k % 3);
    const float r = R * (0.58f - 0.07f * (k % 2));
    const float x = cx + r * std::cos(a), y = cy + r * std::sin(a);
    canvas.fillCircle(static_cast<int>(x), static_cast<int>(y), static_cast<int>(R * 0.045f * (1 + 0.3f * pulse)),
                      os::hsv(moodHue(m.mood), 0.85f, 0.95f));
    os::text(canvas, &fonts::FreeSans9pt7b, TFT_WHITE, m.name, x, y + R * 0.09f);
    ++k;
  }

  // The crew's blend in the middle.
  const float rc = R * (0.3f + 0.05f * pulse);
  if (n > 0) {
    canvas.fillCircle(static_cast<int>(cx), static_cast<int>(cy), static_cast<int>(rc * 1.25f),
                      os::hsv(mean, 0.7f * agree, 0.25f + 0.1f * pulse));
    canvas.fillCircle(static_cast<int>(cx), static_cast<int>(cy), static_cast<int>(rc),
                      os::hsv(mean, 0.25f + 0.7f * agree, 0.75f + 0.25f * pulse));
  } else {
    canvas.drawCircle(static_cast<int>(cx), static_cast<int>(cy), static_cast<int>(rc), os::hsv(0, 0, 0.5f));
  }
  const uint16_t ink = n > 0 && agree > 0.5f ? TFT_BLACK : TFT_WHITE;
  char line[32];
  if (n == 0) {
    os::text(canvas, &fonts::FreeSansBold9pt7b, TFT_WHITE, "Tap a colour", cx, cy - 10);
    os::text(canvas, &fonts::FreeSans9pt7b, TFT_WHITE, "on the ring", cx, cy + 12);
  } else {
    os::text(canvas, &fonts::FreeSansBold9pt7b, ink, n > 1 ? "CREW MOOD" : "YOUR MOOD", cx, cy - 10);
    std::snprintf(line, sizeof(line), n > 1 ? "%d%% agree" : "tap to clear", static_cast<int>(agree * 100 + 0.5f));
    os::text(canvas, &fonts::FreeSans9pt7b, ink, line, cx, cy + 12);
  }
}
