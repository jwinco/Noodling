#include "patterns/MessagesPattern.h"

#include <cmath>
#include <cstdio>

#include "patterns/PartyInfo.h"

void MessagesPattern::begin(int width, int height) {
  (void)width;
  (void)height;
  beat_.reset();
  touches_.reset();
  sent_ = 10.0f;
}

void MessagesPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  beat_.update(frame.dt, frame.audio);
  touches_.update(frame.dt, frame.touch);
  const float pulse = beat_.pulse();
  const float cx = canvas.width() * 0.5f, cy = canvas.height() * 0.5f;
  const float R = cx < cy ? cx : cy;
  PartyInfo& party = *frame.party;
  const fx::Crew& crew = *party.crew;
  sent_ += frame.dt;
  if (to_ >= crew.count()) to_ = -1;

  if (touches_.tap()) {
    const float x = touches_.x() - cx, y = touches_.y() - cy;
    if (y < -R * 0.45f) {
      to_ = to_ + 1 >= crew.count() ? -1 : to_ + 1;
    } else if (y > R * 0.05f && y < R * 0.33f) {
      party.noteMember = to_;
      party.noteIndex = note_;
      sent_ = 0.0f;
    } else if (std::fabs(x) > R * 0.3f) {
      note_ = (note_ + (x > 0 ? 1 : fx::kCrewNoteCount - 1)) % fx::kCrewNoteCount;
    }
  }

  canvas.fillScreen(TFT_BLACK);
  canvas.drawFastHLine(static_cast<int>(cx - R * .53f), static_cast<int>(cy + R * .35f),
                       static_cast<int>(R * 1.06f), os::hsv(.55f, .33f, .24f));
  char line[48];
  std::snprintf(line, sizeof(line), "To: %s", to_ < 0 ? "Everyone" : crew.member(to_).name);
  os::pill(canvas, cx, cy - R * 0.62f, R * 0.9f, R * 0.17f, os::hsv(0.55f, 0.5f, 0.25f), TFT_WHITE, line);
  os::text(canvas, &fonts::FreeSansBold18pt7b, os::hsv(0.0f, 0.0f, 0.55f), "<", cx - R * 0.78f, cy - R * 0.22f);
  os::text(canvas, &fonts::FreeSansBold18pt7b, os::hsv(0.0f, 0.0f, 0.55f), ">", cx + R * 0.78f, cy - R * 0.22f);
  os::text(canvas, &fonts::FreeSansBold18pt7b, TFT_WHITE, fx::crewNote(note_), cx, cy - R * 0.22f);
  os::pill(canvas, cx, cy + R * 0.18f, R * 0.6f, R * 0.2f,
           sent_ < 2.0f ? os::hsv(0.33f, 0.8f, 0.8f) : os::hsv(0.5f, 0.85f, 0.5f + 0.35f * pulse), TFT_WHITE,
           sent_ < 2.0f ? "SENT" : "SEND");

  // The inbox.
  float y = cy + R * 0.43f;
  if (party.inboxCount == 0) {
    os::text(canvas, &fonts::FreeSans9pt7b, os::hsv(0.0f, 0.0f, 0.55f), "No crew messages", cx, y + R * 0.03f);
  }
  if (party.inboxCount == 0) {
    os::text(canvas, &fonts::FreeSans9pt7b, os::hsv(.55f, .26f, .73f), "Hold A + B for help", cx, y + R * .17f);
  }
  for (int i = 0; i < party.inboxCount && i < 2; ++i) {
    const InboxNote& n = party.inbox[i];
    const int minutes = static_cast<int>(n.age / 60.0f);
    std::snprintf(line, sizeof(line), "%s: %s", n.name, n.text);
    os::text(canvas, &fonts::FreeSans12pt7b, i == 0 ? TFT_WHITE : os::hsv(0.0f, 0.0f, 0.65f), line, cx, y);
    std::snprintf(line, sizeof(line), minutes < 1 ? "just now" : "%d min ago", minutes);
    os::text(canvas, &fonts::FreeSans9pt7b, os::hsv(0.0f, 0.0f, 0.5f), line, cx, y + R * 0.1f);
    y += R * 0.22f;
  }
}
