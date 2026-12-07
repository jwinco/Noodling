#include "patterns/HeartbeatPattern.h"

#include <cmath>
#include <cstdio>

#include "os/AppKit.h"
#include "patterns/PartyInfo.h"
#include "patterns/registry.h"

namespace {

constexpr float kPi = 3.14159265f;

// A heart centred on (x, y), `s` across.
void heart(M5Canvas& c, float x, float y, float s, uint16_t colour) {
  const float r = s * 0.27f;
  c.fillCircle(static_cast<int>(x - r), static_cast<int>(y - r * 0.6f), static_cast<int>(r), colour);
  c.fillCircle(static_cast<int>(x + r), static_cast<int>(y - r * 0.6f), static_cast<int>(r), colour);
  c.fillTriangle(static_cast<int>(x - 2 * r + 1), static_cast<int>(y - r * 0.25f), static_cast<int>(x + 2 * r - 1),
                 static_cast<int>(y - r * 0.25f), static_cast<int>(x), static_cast<int>(y + s * 0.5f), colour);
}

// A heartbeat's double thump through one beat.
float thump(float p) {
  return std::fmax(std::exp(-p * 14.0f), 0.6f * std::exp(-std::fabs(p - 0.18f) * 22.0f));
}

}  // namespace

void HeartbeatPattern::begin(int width, int height) {
  (void)width;
  (void)height;
  beat_.reset();
  sinceBeat_ = 10.0f;
}

void HeartbeatPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  beat_.update(frame.dt, frame.audio);
  sinceBeat_ = beat_.beat() ? 0.0f : sinceBeat_ + frame.dt;
  const float pulse = beat_.pulse();
  const float cx = canvas.width() * 0.5f, cy = canvas.height() * 0.5f;
  const float R = cx < cy ? cx : cy;
  PartyInfo& party = *frame.party;
  const fx::Crew& crew = *party.crew;

  // Our own tempo, once the beat has been steady for a few kicks.
  int own = 0;
  if (beat_.count() >= 4 && sinceBeat_ < 3.0f && beat_.interval() > 0.2f) {
    own = static_cast<int>(60.0f / beat_.interval() + 0.5f);
  }
  party.bpm = own;

  int sum = own, hearts = own > 0 ? 1 : 0;
  for (int i = 0; i < crew.count(); ++i) {
    const fx::CrewMember& m = crew.member(i);
    if (m.bpm > 0 && m.sinceHeard < 4.0f) {
      sum += m.bpm;
      ++hearts;
    }
  }
  const float tempo = hearts > 0 ? static_cast<float>(sum) / hearts : 0.0f;
  phase_ += frame.dt * (tempo > 0.0f ? tempo / 60.0f : 1.0f);
  phase_ -= std::floor(phase_);
  const float beatNow = tempo > 0.0f ? thump(phase_) : 0.3f * thump(phase_);
  const float glow = std::fmax(beatNow, pulse);

  canvas.fillScreen(os::hsv(0.97f, 0.9f, 0.04f + 0.1f * glow));
  canvas.fillCircle(static_cast<int>(cx), static_cast<int>(cy), static_cast<int>(R * (0.5f + 0.15f * glow)),
                    os::hsv(0.97f, 0.9f, 0.08f + 0.12f * glow));
  heart(canvas, cx, cy, R * (0.7f + 0.18f * glow), os::hsv(0.98f, 0.85f, 0.55f + 0.45f * glow));

  char line[32];
  if (tempo > 0.0f) {
    std::snprintf(line, sizeof(line), "%d", static_cast<int>(tempo + 0.5f));
    os::text(canvas, &fonts::FreeSansBold24pt7b, TFT_WHITE, line, cx, cy - R * 0.06f);
    os::text(canvas, &fonts::FreeSans9pt7b, TFT_WHITE, hearts > 1 ? "crew BPM" : "BPM", cx, cy + R * 0.16f);
  } else {
    os::text(canvas, &fonts::FreeSansBold9pt7b, TFT_WHITE, "Listening...", cx, cy);
  }
  os::text(canvas, &fonts::FreeSansBold12pt7b, os::hsv(0.97f, 0.6f, 1.0f), "HEARTBEAT", cx, cy - R * 0.78f);
  if (hearts > 1) {
    std::snprintf(line, sizeof(line), "%d hearts as one", hearts);
  } else {
    std::snprintf(line, sizeof(line), crew.count() > 0 ? "Friends on Heartbeat join in" : "Feel the room's tempo");
  }
  os::text(canvas, &fonts::FreeSans9pt7b, os::hsv(0.0f, 0.0f, 0.75f), line, cx, cy - R * 0.62f);

  // Friends' hearts round the edge, each on its own tempo.
  int k = 0;
  const float t = frame.timeMs * 0.001f;
  for (int i = 0; i < crew.count(); ++i) {
    const fx::CrewMember& m = crew.member(i);
    if (m.bpm == 0 || m.sinceHeard > 4.0f) continue;
    const float a = kPi * (0.25f + 0.5f * (k + 0.5f) / (hearts - (own > 0 ? 1 : 0)));
    const float x = cx + R * 0.72f * std::cos(a), y = cy + R * 0.72f * std::sin(a);
    float p = t * m.bpm / 60.0f;
    p -= std::floor(p);
    heart(canvas, x, y, R * (0.13f + 0.04f * thump(p)), os::hsv(0.98f, 0.8f, 0.5f + 0.5f * thump(p)));
    std::snprintf(line, sizeof(line), "%s %d", m.name, m.bpm);
    os::text(canvas, &fonts::FreeSans9pt7b, os::hsv(0.0f, 0.0f, 0.8f), line, x, y + R * 0.12f);
    ++k;
  }
}
