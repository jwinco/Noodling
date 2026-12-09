#include "patterns/FirefliesPattern.h"

#include <cmath>
#include <cstdio>

#include "fx/swarm.h"
#include "os/AppKit.h"
#include "patterns/PartyInfo.h"
#include "patterns/registry.h"

namespace {

constexpr float kPi = 3.14159265f;
constexpr int kSparks = 14;

float hash(int i, int salt) {
  uint32_t h = static_cast<uint32_t>(i) * 2654435761u + static_cast<uint32_t>(salt) * 40503u;
  h ^= h >> 13;
  h *= 1274126177u;
  h ^= h >> 16;
  return static_cast<float>(h & 0xFFFF) / 65535.0f;
}

// How bright a firefly is at `phase`: a quick flash just after it wraps.
float glowAt(float phase) { return std::exp(-phase * 7.0f); }

}  // namespace

void FirefliesPattern::begin(int width, int height) {
  (void)width;
  (void)height;
  beat_.reset();
  sync_ = 0.0f;
}

void FirefliesPattern::drawFly(M5Canvas& canvas, float x, float y, float glow, float size, bool gallery) {
  const int ix = static_cast<int>(x), iy = static_cast<int>(y);
  if (gallery) {
    for (int layer = 8; layer > 0; --layer) {
      const float u = layer / 8.f;
      const float power = (1.f - u) * (1.f - u);
      const float radius = size * (.48f + (1.2f + 1.5f * glow) * u);
      canvas.fillCircle(ix, iy, static_cast<int>(radius),
                        os::hsv(.22f - .07f * power, .85f - .45f * power,
                                glow * .85f * power));
    }
    canvas.fillCircle(ix, iy, static_cast<int>(size * .38f),
                      os::hsv(.16f, .52f - .25f * glow, .14f + .86f * glow));
    return;
  }
  if (glow > 0.05f) {
    canvas.fillCircle(ix, iy, static_cast<int>(size * (1.0f + 2.2f * glow)), os::hsv(0.2f, 0.9f, 0.25f * glow));
    canvas.fillCircle(ix, iy, static_cast<int>(size * (1.0f + 1.1f * glow)), os::hsv(0.19f, 0.85f, 0.6f * glow));
  }
  canvas.fillCircle(ix, iy, static_cast<int>(size), os::hsv(0.17f, 0.7f - 0.5f * glow, 0.25f + 0.75f * glow));
}

void FirefliesPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  beat_.update(frame.dt, frame.audio);
  time_ += frame.dt;
  const bool gallery = frame.galleryVariant;
  const float pulse = beat_.pulse() * (gallery && frame.gentleEffects ? .34f : 1.f);
  const float cx = canvas.width() * 0.5f, cy = canvas.height() * 0.5f;
  const float R = cx < cy ? cx : cy;
  const PartyInfo& party = *frame.party;
  const fx::Crew& crew = *party.crew;

  // The sky, then the grass, swaying harder on the beat.
  canvas.fillScreen(TFT_BLACK);
  for (int i = 0; i < 40; ++i) {
    const float bx = gallery ? cx + (2.f * hash(i, 1) - 1.f) * R * .74f : cx - R + 2.f * R * hash(i, 1);
    const float h = R * (0.18f + 0.22f * hash(i, 2));
    const float sway = std::sin(time_ * 1.3f + i) * R * 0.03f + (hash(i, 3) - 0.5f) * R * 0.1f * pulse;
    if (gallery) {
      const float base = cy + .78f * R - .17f * R * hash(i, 6);
      float x = bx, y = base;
      for (int segment = 1; segment <= 5; ++segment) {
        const float u = segment / 5.f;
        const float nextX = bx + (sway + .063f * R * (hash(i, 7) - .5f)) * u * u;
        const float nextY = base - h * u;
        canvas.drawWideLine(x, y, nextX, nextY, 3.4f - 2.5f * u,
                            os::hsv(.33f + .09f * hash(i, 6), .72f, .045f + .17f * u + .05f * pulse));
        x = nextX;
        y = nextY;
      }
    } else {
      canvas.drawWideLine(bx, cy + R, bx + sway, cy + R - h, 3.f, os::hsv(.33f, .7f, .14f + .08f * pulse));
    }
  }

  // Little fireflies, sparking on each beat.
  for (int i = 0; i < kSparks; ++i) {
    const float x = cx + R * 0.85f * (hash(i, 4) * 2 - 1) + R * 0.05f * std::sin(time_ * 0.7f + i);
    const float y = cy + R * 0.7f * (hash(i, 5) * 2 - 1) + R * 0.05f * std::cos(time_ * 0.5f + i * 2);
    const float g = pulse * hash(i + static_cast<int>(beat_.count()), 6);
    drawFly(canvas, x, y, g * .7f, 2.f, gallery);
  }

  // Friends showing Fireflies, round yours, where their clock is by now.
  float phases[fx::Crew::kMaxMembers + 1];
  int n = 0;
  phases[n++] = party.fireflyPhase;
  int shown = 0;
  for (int i = 0; i < crew.count(); ++i) {
    const fx::CrewMember& m = crew.member(i);
    if (m.pattern != kFirefliesApp || m.sinceHeard > 3.0f) continue;
    float p = m.phase + m.sinceHeard / fx::FireflyClock::kPeriod;
    p -= std::floor(p);
    phases[n++] = p;
    ++shown;
  }
  int k = 0;
  for (int i = 0; i < crew.count(); ++i) {
    const fx::CrewMember& m = crew.member(i);
    if (m.pattern != kFirefliesApp || m.sinceHeard > 3.0f) continue;
    const float a = 2.0f * kPi * k / shown - kPi / 2 + 0.2f * std::sin(time_ * 0.3f + k);
    const float x = cx + R * 0.5f * std::cos(a), y = cy + R * 0.42f * std::sin(a);
    drawFly(canvas, x, y, glowAt(phases[k + 1]), R * .05f, gallery);
    os::text(canvas, &fonts::FreeSans9pt7b, os::hsv(0.17f, 0.4f, 0.6f), m.name, x, y + R * 0.13f);
    ++k;
  }
  drawFly(canvas, cx, cy, std::fmax(glowAt(party.fireflyPhase), .3f * pulse), R * .08f, gallery);

  const float together = fx::phaseTogether(phases, n);
  sync_ += (together - sync_) * (1.0f - std::exp(-frame.dt / 1.5f));
  char line[40];
  if (shown == 0) {
    std::snprintf(line, sizeof(line), "Friends on Fireflies join in");
  } else {
    std::snprintf(line, sizeof(line), "%d fireflies, %d%% in sync", n, static_cast<int>(sync_ * 100.0f + 0.5f));
  }
  os::text(canvas, &fonts::FreeSansBold12pt7b, os::hsv(0.17f, 0.6f, 0.9f), "FIREFLIES", cx, cy - R * 0.78f);
  os::text(canvas, &fonts::FreeSans9pt7b, os::hsv(0.0f, 0.0f, 0.75f), line, cx, cy - R * 0.62f);
  if (shown > 0) {  // the meter
    const float w = R * 0.9f;
    canvas.fillRoundRect(static_cast<int>(cx - w / 2), static_cast<int>(cy + R * 0.72f), static_cast<int>(w), 10, 5,
                         os::hsv(0.0f, 0.0f, 0.2f));
    canvas.fillRoundRect(static_cast<int>(cx - w / 2), static_cast<int>(cy + R * 0.72f),
                         static_cast<int>(w * sync_), 10, 5, os::hsv(0.17f + 0.15f * sync_, 0.9f, 0.9f));
  }
}
