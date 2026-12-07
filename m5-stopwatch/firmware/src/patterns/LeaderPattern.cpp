#include "patterns/LeaderPattern.h"

#include <cmath>
#include <cstdio>

#include "patterns/PartyInfo.h"
#include "patterns/registry.h"

namespace {
constexpr float kPi = 3.14159265f;
}

void LeaderPattern::begin(int width, int height) {
  (void)width;
  (void)height;
  beat_.reset();
  touches_.reset();
}

void LeaderPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  beat_.update(frame.dt, frame.audio);
  touches_.update(frame.dt, frame.touch);
  time_ += frame.dt;
  const float pulse = beat_.pulse();
  const float cx = canvas.width() * 0.5f, cy = canvas.height() * 0.5f;
  const float R = cx < cy ? cx : cy;
  PartyInfo& party = *frame.party;
  const fx::Crew& crew = *party.crew;
  const int leader = party.leader;
  const bool leading = party.leading;
  const bool otherLeads = leader >= 0 && !leading;

  const float bw = R * 0.95f, bh = R * 0.3f, by = cy + R * 0.12f;
  if (touches_.tap() && std::fabs(touches_.x() - cx) <= bw / 2 && std::fabs(touches_.y() - by) <= bh / 2) {
    if (otherLeads && !party.following) {
      party.followAgain = true;
    } else if (!otherLeads) {
      party.toggleLead = true;
    }
  }

  const float hue = leading ? 0.10f : (party.following ? 0.55f : 0.75f);
  canvas.fillScreen(os::hsv(hue, 0.7f, 0.05f + 0.05f * pulse));
  // Rings going out from the middle on each beat.
  for (int i = 0; i < 3; ++i) {
    const float r = R * (0.3f + 0.25f * i + 0.12f * pulse);
    canvas.drawCircle(static_cast<int>(cx), static_cast<int>(cy), static_cast<int>(r),
                      os::hsv(hue, 0.6f, 0.15f + 0.25f * pulse / (1 + i)));
  }
  os::text(canvas, &fonts::FreeSansBold12pt7b, os::hsv(hue, 0.5f, 1.0f), "FOLLOW THE LEADER", cx, cy - R * 0.72f);

  char line[48];
  const char* label = "LEAD";
  if (leading) {
    std::snprintf(line, sizeof(line), "You lead. Pick any app:");
    label = "STOP";
  } else if (otherLeads && party.following) {
    std::snprintf(line, sizeof(line), "Following %s", crew.member(leader).name);
    label = "FOLLOWING";
  } else if (otherLeads) {
    std::snprintf(line, sizeof(line), "%s leads", crew.member(leader).name);
    label = "FOLLOW";
  } else if (crew.count() == 0) {
    std::snprintf(line, sizeof(line), "No crew in range yet");
  } else {
    std::snprintf(line, sizeof(line), "Tap LEAD: the crew copies you");
  }
  os::text(canvas, &fonts::FreeSansBold9pt7b, TFT_WHITE, line, cx, cy - R * 0.42f);
  if (leading) {
    os::text(canvas, &fonts::FreeSans9pt7b, os::hsv(0.0f, 0.0f, 0.75f), "the crew follows", cx, cy - R * 0.27f);
  } else if (!party.followLeader && otherLeads) {
    os::text(canvas, &fonts::FreeSans9pt7b, os::hsv(0.0f, 0.0f, 0.75f), "Off in Settings, Features", cx,
             cy - R * 0.27f);
  }

  const uint16_t fill = leading ? os::hsv(0.10f, 0.9f, 0.6f + 0.35f * pulse)
                                : os::hsv(hue, 0.75f, 0.4f + 0.3f * pulse);
  os::pill(canvas, cx, by, bw, bh, fill, TFT_WHITE, label, &fonts::FreeSansBold18pt7b);

  // The crew along the bottom: the leader crowned, all bobbing on the beat.
  const int n = crew.count();
  for (int i = 0; i < n; ++i) {
    const fx::CrewMember& m = crew.member(i);
    const float a = kPi * (n == 1 ? 0.5f : 0.78f - 0.56f * static_cast<float>(i) / (n - 1));
    const float r = R * (i % 2 == 0 ? 0.68f : 0.82f);
    const float x = cx + r * std::cos(a);
    const float y = cy + r * std::sin(a) - R * 0.05f * pulse * (i % 2 == 0 ? 1.0f : 0.6f);
    const bool isLeader = i == leader;
    const uint16_t ink = isLeader ? os::hsv(0.12f, 0.9f, 1.0f) : os::hsv(0.0f, 0.0f, 0.6f + 0.4f * pulse);
    if (isLeader) {
      canvas.fillTriangle(static_cast<int>(x - 10), static_cast<int>(y - 16), static_cast<int>(x),
                          static_cast<int>(y - 28), static_cast<int>(x + 10), static_cast<int>(y - 16), ink);
    }
    os::text(canvas, &fonts::FreeSans9pt7b, ink, m.name, x, y);
  }
}
