#include "patterns/rampage/RampageApps.h"

#include "app/Version.h"

#include <cmath>
#include <cstdio>
#include <cstring>

#include "fx/crew.h"
#include "fx/rampage.h"
#include "fx/swarm.h"
#include "patterns/PartyInfo.h"
#include "patterns/easing.h"
#include "patterns/rampage/xmas.h"
#include "patterns/registry.h"
#include "patterns/fastdraw.h"

using namespace xmas;

namespace {

// "7:30 PM" for minutes after midnight on the night (past 1440 is the next day).
void clockText(int minutes, bool clock24, char* out, int size) {
  const int h = (minutes / 60) % 24, m = minutes % 60;
  if (clock24) {
    std::snprintf(out, size, "%d:%02d", h, m);
  } else {
    std::snprintf(out, size, "%d:%02d %s", h % 12 == 0 ? 12 : h % 12, m, h < 12 ? "AM" : "PM");
  }
}

// Two lines split at '\n', centred on (x, y).
void twoLines(M5Canvas& c, const char* text, float x, float y, float gap, uint16_t colour, const lgfx::IFont* font) {
  char first[48];
  const char* nl = std::strchr(text, '\n');
  if (nl == nullptr) {
    word(c, text, x, y, 1.0f, colour, font);
    return;
  }
  const int n = static_cast<int>(nl - text) < 47 ? static_cast<int>(nl - text) : 47;
  std::memcpy(first, text, n);
  first[n] = '\0';
  word(c, first, x, y - gap / 2, 1.0f, colour, font);
  word(c, nl + 1, x, y + gap / 2, 1.0f, colour, font);
}

void dimSnow(M5Canvas& c, float t, float pulse) { snow(c, 40, t, 35.0f, 0.25f + 0.35f * pulse); }

}  // namespace

// ------------------------------------------------------------- rampage ---

void RampagePattern::begin(int width, int height) {
  (void)width;
  (void)height;
  beat_.reset();
  touches_.reset();
}

void RampagePattern::render(M5Canvas& c, const FrameInfo& frame) {
  beat_.update(frame.dt, frame.audio);
  touches_.update(frame.dt, frame.touch);
  time_ += frame.dt;
  const float p = beat_.pulse();
  const float cx = c.width() * 0.5f, cy = c.height() * 0.5f, R = cx < cy ? cx : cy;
  PartyInfo& party = *frame.party;
  const fx::Roster* roster = party.roster;
  char line[64], t0[16], t1[16];

  const float sbx = cx, sby = cy + R * 0.5f, sbw = R * 1.1f, sbh = R * 0.24f;  // the sleigh button
  if (touches_.tap()) {
    if (page_ == 1 && os::inside(TouchInfo{true, touches_.x(), touches_.y()}, sbx, sby, sbw, sbh)) {
      party.sendCue = static_cast<int>(fx::Cue::Sleigh);
    } else {
      page_ = (page_ + 1) % 3;
    }
  }

  c.fillScreen(TFT_BLACK);
  dimSnow(c, time_, p);
  loudWord(c, "SANTA RAMPAGE", cx, cy - R * 0.74f, 1.0f, gold(0.85f + 0.15f * p), red(0.3f), &fonts::FreeSansBold12pt7b);

  if (page_ == 0) {
    const fx::RouteStatus s = fx::routeStatus(party.localSeconds);
    if (!party.timeKnown) {
      word(c, fx::rampageDate(), cx, cy - R * 0.5f, 1.0f, white(0.85f), &fonts::FreeSansBold9pt7b);
    } else if (s.phase == fx::RouteStatus::Phase::Before) {
      fx::formatCountdown(s.seconds, line, sizeof(line));
      loudWord(c, line, cx, cy - R * 0.38f, 1.0f + 0.05f * p, white(), red(0.3f));
      word(c, "until the Rampage", cx, cy - R * 0.17f, 1.0f, white(0.8f), &fonts::FreeSansBold9pt7b);
    } else if (s.phase == fx::RouteStatus::Phase::AtStop) {
      const fx::RouteStop& stop = fx::routeStop(s.stop);
      std::snprintf(line, sizeof(line), "STOP %d OF %d", s.stop + 1, fx::routeStops());
      word(c, line, cx, cy - R * 0.5f, 1.0f, white(0.7f), &fonts::FreeSansBold9pt7b);
      loudWord(c, stop.name, cx, cy - R * 0.32f, 1.0f, white(), red(0.3f), &fonts::FreeSansBold12pt7b);
      fx::formatCountdown(s.seconds, t0, sizeof(t0));
      if (s.stop + 1 < fx::routeStops()) {
        std::snprintf(line, sizeof(line), "Sleigh leaves in %s", t0);
      } else {
        std::snprintf(line, sizeof(line), "%s: %s left", stop.note, t0);
      }
      word(c, line, cx, cy - R * 0.13f, 1.0f, gold(0.7f + 0.3f * p), &fonts::FreeSansBold9pt7b);
    } else {
      loudWord(c, "MERRY RAMPAGE", cx, cy - R * 0.35f, 1.0f, white(), red(0.3f), &fonts::FreeSansBold12pt7b);
      word(c, "Get home safe, elves", cx, cy - R * 0.15f, 1.0f, white(0.8f), &fonts::FreeSansBold9pt7b);
    }
    const fx::RouteStatus now = party.timeKnown ? s : fx::RouteStatus();
    for (int i = 0; i < fx::routeStops(); ++i) {
      const fx::RouteStop& stop = fx::routeStop(i);
      const bool here = now.phase == fx::RouteStatus::Phase::AtStop && now.stop == i;
      const bool done = now.phase == fx::RouteStatus::Phase::After || (now.phase == fx::RouteStatus::Phase::AtStop && now.stop > i);
      const float y = cy + R * (0.08f + 0.2f * i);
      if (here) c.fillRoundRect(px(cx - R * 0.78f), px(y - R * 0.09f), px(R * 1.56f), px(R * 0.18f), px(R * 0.09f), green(0.6f + 0.3f * p));
      clockText(stop.start, party.clock24, t0, sizeof(t0));
      std::snprintf(line, sizeof(line), "%s  %s", t0, stop.name);
      word(c, line, cx, y, 1.0f, done ? white(0.4f) : white(0.95f), &fonts::FreeSansBold9pt7b);
    }
    word(c, "Tap: the crew", cx, cy + R * 0.76f, 1.0f, white(0.45f), &fonts::FreeSans9pt7b);
  } else if (page_ == 1) {
    const int seen = roster != nullptr ? roster->count() : 0;
    const int here = roster != nullptr ? roster->hereCount() : 0;
    std::snprintf(line, sizeof(line), "%d of %d elves here", here + 1, seen + 1);
    loudWord(c, line, cx, cy - R * 0.5f, 1.0f, white(), red(0.3f), &fonts::FreeSansBold12pt7b);
    int missing = 0;
    for (int i = 0; i < seen && missing < 4; ++i) {
      if (roster->here(i)) continue;
      const int mins = static_cast<int>(roster->since(i) / 60.0f);
      std::snprintf(line, sizeof(line), "%s - missing %d min", roster->name(i), mins);
      word(c, line, cx, cy - R * (0.25f - 0.15f * missing), 1.0f, hsv(0.08f, 0.7f, 1.0f), &fonts::FreeSansBold9pt7b);
      ++missing;
    }
    if (missing == 0) {
      word(c, seen == 0 ? "No crew heard yet tonight" : "Nobody missing. Ho ho ho!", cx, cy - R * 0.2f, 1.0f, white(0.8f),
           &fonts::FreeSansBold9pt7b);
    }
    os::pill(c, sbx, sby, sbw, sbh, red(0.7f + 0.3f * p), TFT_WHITE, "SLEIGH'S LEAVING", &fonts::FreeSansBold12pt7b);
    word(c, "rallies every crew Puck", cx, cy + R * 0.7f, 1.0f, white(0.5f), &fonts::FreeSans9pt7b);
  } else {
    const fx::RouteStop& rave = fx::routeStop(fx::routeStops() - 1);
    loudWord(c, rave.note, cx, cy - R * 0.5f, 1.0f, white(), red(0.3f), &fonts::FreeSansBold12pt7b);
    clockText(rave.start, party.clock24, t0, sizeof(t0));
    clockText(rave.end, party.clock24, t1, sizeof(t1));
    std::snprintf(line, sizeof(line), "%s - %s, %s", t0, t1, rave.address);
    word(c, line, cx, cy - R * 0.33f, 1.0f, white(0.7f), &fonts::FreeSans9pt7b);
    for (int i = 0; i < fx::lineupCount(); ++i) {
      const float glow = (beat_.count() + i) % fx::lineupCount() == 0 ? 0.25f * p : 0.0f;
      word(c, fx::lineupAct(i), cx, cy + R * (-0.12f + 0.17f * i), 1.0f, hsv(0.95f - 0.08f * i, 0.5f, 0.75f + glow),
           &fonts::FreeSansBold12pt7b);
    }
    word(c, "For Idaho Burners Alliance", cx, cy + R * 0.62f, 1.0f, gold(0.7f), &fonts::FreeSans9pt7b);
    word(c, "Ask first. Always.", cx, cy + R * 0.76f, 1.0f, white(0.5f), &fonts::FreeSans9pt7b);
  }
}

// ---------------------------------------------------------- north pole ---

void NorthPolePattern::begin(int width, int height) {
  (void)width;
  (void)height;
  beat_.reset();
  touches_.reset();
  sentAge_ = 10.0f;
}

void NorthPolePattern::render(M5Canvas& c, const FrameInfo& frame) {
  beat_.update(frame.dt, frame.audio);
  touches_.update(frame.dt, frame.touch);
  time_ += frame.dt;
  sentAge_ += frame.dt;
  const float p = beat_.pulse();
  const float cx = c.width() * 0.5f, cy = c.height() * 0.5f, R = cx < cy ? cx : cy;
  PartyInfo& party = *frame.party;
  const float w = R * 0.68f, h = R * 0.27f;
  constexpr int kButtons = fx::kRampageCueLast - fx::kBasicCueCount;
  auto spot = [&](int i, float* x, float* y) {
    *x = cx + (i % 2 == 0 ? -1.0f : 1.0f) * R * 0.36f;
    *y = cy + (-0.28f + 0.33f * static_cast<float>(i / 2)) * R;
  };
  if (touches_.tap()) {
    for (int i = 0; i < kButtons; ++i) {
      float x, y;
      spot(i, &x, &y);
      if (std::fabs(touches_.x() - x) <= w / 2 && std::fabs(touches_.y() - y) <= h / 2) {
        const fx::Cue cue = static_cast<fx::Cue>(fx::kBasicCueCount + 1 + i);
        party.sendCue = static_cast<int>(cue);
        if (cue == fx::Cue::Spell) {
          party.sendCueHue = word_;
          word_ = (word_ + 1) % fx::spellWords();
        } else {
          party.sendCueHue = static_cast<int>(time_ * 1000.0f) & 255;  // Rudolph and Naughty pick from it
        }
        sent_ = i + 1;
        sentAge_ = 0.0f;
      }
    }
  }
  c.fillScreen(TFT_BLACK);
  dimSnow(c, time_, p);
  loudWord(c, "NORTH POLE", cx, cy - R * 0.72f, 1.0f, white(), red(0.4f), &fonts::FreeSansBold18pt7b);
  char line[40];
  const int size = party.crew != nullptr ? party.crew->size() : 1;
  if (!party.rampageCues) {
    std::snprintf(line, sizeof(line), "%s cues are off in Settings", PUCK_CUES_WORD);
  } else if (size <= 1) {
    std::snprintf(line, sizeof(line), "No crew in range yet");
  } else {
    std::snprintf(line, sizeof(line), "Control: %d " PUCK_WORDS, size);
  }
  word(c, line, cx, cy - R * 0.53f, 1.0f, white(0.7f), &fonts::FreeSans9pt7b);
  const float hues[kButtons] = {0.99f, 0.58f, 0.36f, 0.12f, 0.0f, 0.9f};
  for (int i = 0; i < kButtons; ++i) {
    float x, y;
    spot(i, &x, &y);
    const fx::Cue cue = static_cast<fx::Cue>(fx::kBasicCueCount + 1 + i);
    const bool justSent = sent_ == i + 1 && sentAge_ < 1.5f;
    const char* label = fx::cueName(cue);
    if (cue == fx::Cue::Sleigh) label = "Sleigh!";
    if (cue == fx::Cue::Naughty) label = "Naughty?";
    if (cue == fx::Cue::Spell) label = fx::spellWord(word_);
    os::pill(c, x, y, w, h, justSent ? green(1.2f) : hsv(hues[i], 0.85f, 0.45f + 0.35f * p), TFT_WHITE,
             justSent ? "SENT" : label, &fonts::FreeSansBold12pt7b);
  }
  word(c, "Tap one: every crew " PUCK_WORD " does it", cx, cy + R * 0.76f, 1.0f, white(0.55f), &fonts::FreeSans9pt7b);
}

// ----------------------------------------------------------- mistletoe ---

namespace {

void sprig(M5Canvas& c, float x, float y, float s, float sway, float pulse) {
  fastdraw::wideLine(c, x, y - s * 2.0f, x, y - s * 0.3f, 2.0f, white(0.5f));
  for (int k = -1; k <= 1; k += 2) {
    shapes::fillPetal(c, x, y, kPi / 2 + k * (0.7f + sway), s * 1.1f, s * 0.42f, green(1.1f));
    shapes::fillPetal(c, x, y, kPi / 2 + k * (0.25f + sway), s * 0.9f, s * 0.36f, hsv(0.33f, 0.8f, 0.6f));
  }
  for (int b = 0; b < 3; ++b) {
    c.fillCircle(px(x + (b - 1) * s * 0.14f), px(y + s * 0.08f + (b == 1 ? s * 0.08f : 0.0f)), px(s * (0.11f + 0.03f * pulse)), white(0.95f));
  }
  shapes::fillPetal(c, x, y - s * 0.1f, -kPi * 0.85f, s * 0.4f, s * 0.25f, red(1.0f), 1.0f, 0.5f);
  shapes::fillPetal(c, x, y - s * 0.1f, -kPi * 0.15f, s * 0.4f, s * 0.25f, red(1.0f), 1.0f, 0.5f);
  c.fillCircle(px(x), px(y - s * 0.1f), px(s * 0.07f) + 1, red(1.0f));
}

}  // namespace

void MistletoePattern::begin(int width, int height) {
  (void)width;
  (void)height;
  beat_.reset();
  touches_.reset();
  drop_ = 0.0f;
}

void MistletoePattern::render(M5Canvas& c, const FrameInfo& frame) {
  beat_.update(frame.dt, frame.audio);
  touches_.update(frame.dt, frame.touch);
  time_ += frame.dt;
  if (wavedFor_ > 0.0f) wavedFor_ -= frame.dt;
  const float p = beat_.pulse();
  const float cx = c.width() * 0.5f, cy = c.height() * 0.5f, R = cx < cy ? cx : cy;
  const PartyInfo& party = *frame.party;

  // Someone in the crew, right up close, also holding up Mistletoe.
  const char* with = nullptr;
  if (party.mistletoe && party.crew != nullptr) {
    for (int i = 0; i < party.crew->count(); ++i) {
      const fx::CrewMember& m = party.crew->member(i);
      const fx::Closeness near = fx::closenessOf(m.rssi);
      if (m.pattern == kMistletoeApp && (near == fx::Closeness::RightHere || near == fx::Closeness::Close)) {
        if (wavedFor_ > 0.0f && std::strcmp(waved_, m.name) == 0) continue;
        with = m.name;
        break;
      }
    }
  }
  if (with != nullptr && touches_.tap()) {
    std::snprintf(waved_, sizeof(waved_), "%s", with);
    wavedFor_ = 120.0f;
    with = nullptr;
  }
  easing::toward(drop_, with != nullptr ? 1.0f : 0.0f, frame.dt, 0.12f);

  c.fillScreen(drop_ > 0.01f ? hsv(0.95f, 0.7f, 0.15f * drop_) : TFT_BLACK);
  if (drop_ > 0.05f) {
    for (int i = 0; i < 14; ++i) {  // hearts floating up
      const float f = std::fmod(time_ * 0.25f + rnd(i), 1.0f);
      heart(c, cx + (rnd(i * 3) - 0.5f) * R * 1.6f, cy + R * (0.9f - 1.8f * f), R * (0.06f + 0.06f * rnd(i)) * (1.0f + 0.3f * p),
            hsv(0.97f, 0.7f, drop_ * (1.0f - f)));
    }
  }
  const float sway = 0.12f * std::sin(time_ * 1.3f);
  const float sy = cy - R * 0.25f + drop_ * R * 0.15f + R * 0.02f * p;
  sprig(c, cx + R * 0.3f * sway, sy, R * (0.32f + 0.05f * drop_), sway, p);

  if (!party.mistletoe) {
    word(c, "Mistletoe is off", cx, cy + R * 0.4f, 1.0f, white(0.8f), &fonts::FreeSansBold12pt7b);
    word(c, "Settings > Features", cx, cy + R * 0.58f, 1.0f, white(0.5f), &fonts::FreeSans9pt7b);
  } else if (drop_ > 0.5f && with != nullptr) {
    char line[40];
    loudWord(c, "MISTLETOE!", cx, cy - R * 0.7f, 1.0f, white(), red(0.4f), &fonts::FreeSansBold18pt7b);
    std::snprintf(line, sizeof(line), "You and %s", with);
    loudWord(c, line, cx, cy + R * 0.3f, 1.0f, white(), 0, &fonts::FreeSansBold12pt7b);
    word(c, "Kiss, hug or high five:", cx, cy + R * 0.48f, 1.0f, white(0.85f), &fonts::FreeSansBold9pt7b);
    word(c, "your call. Ask first.", cx, cy + R * 0.6f, 1.0f, white(0.85f), &fonts::FreeSansBold9pt7b);
    word(c, "Tap to wave it off", cx, cy + R * 0.76f, 1.0f, white(0.45f), &fonts::FreeSans9pt7b);
  } else if (wavedFor_ > 110.0f) {
    word(c, "Waved off. No worries!", cx, cy + R * 0.4f, 1.0f, white(0.85f), &fonts::FreeSansBold12pt7b);
  } else {
    word(c, "Hold it up high", cx, cy + R * 0.38f, 1.0f, white(0.85f), &fonts::FreeSansBold12pt7b);
    word(c, "If a crew " PUCK_WORD " with Mistletoe", cx, cy + R * 0.56f, 1.0f, white(0.55f), &fonts::FreeSans9pt7b);
    word(c, "comes close, it drops", cx, cy + R * 0.69f, 1.0f, white(0.55f), &fonts::FreeSans9pt7b);
  }
}

// ------------------------------------------------------ naughty-o-meter ---

namespace {

const char* levelName(float level) {
  if (level < 0.15f) return "Angelic";
  if (level < 0.35f) return "Nice";
  if (level < 0.55f) return "Mischievous";
  if (level < 0.75f) return "Naughty";
  if (level < 0.9f) return "Very naughty";
  return "Krampus-level";
}

}  // namespace

void NaughtyMeterPattern::begin(int width, int height) {
  (void)width;
  (void)height;
  beat_.reset();
  shake_.reset();
  touches_.reset();
  judging_ = -1.0f;
}

void NaughtyMeterPattern::render(M5Canvas& c, const FrameInfo& frame) {
  beat_.update(frame.dt, frame.audio);
  touches_.update(frame.dt, frame.touch);
  const float shake = shake_.update(frame.dt, frame.gravity);
  time_ += frame.dt;
  const float p = beat_.pulse();
  const float cx = c.width() * 0.5f, cy = c.height() * 0.5f, R = cx < cy ? cx : cy;
  // Dancing pushes it up; standing still lets it settle back toward nice.
  const float want = std::fmin(1.0f, 0.12f + 0.35f * shake + 0.45f * beat_.energy());
  easing::toward(level_, want, frame.dt, want > level_ ? 1.2f : 6.0f);
  if (touches_.tap() && judging_ < 0.0f) {
    judging_ = 0.0f;
    verdict_ = level_;
  }
  if (judging_ >= 0.0f) {
    judging_ += frame.dt;
    if (judging_ > 4.5f) judging_ = -1.0f;
  }

  c.fillScreen(TFT_BLACK);
  const float gy = cy + R * 0.12f, gr = R * 0.78f;
  // The dial: green (nice) round to red (naughty), across the top half.
  constexpr int kSteps = 24;
  for (int i = 0; i < kSteps; ++i) {
    const float u0 = static_cast<float>(i) / kSteps, u1 = static_cast<float>(i + 1) / kSteps;
    const float a0 = kPi + kPi * u0, a1 = kPi + kPi * u1;
    const bool lit = u0 <= level_;
    sector(c, cx, gy, gr * 0.72f, gr, a0 + 0.01f, a1 - 0.01f, hsv(0.36f - 0.37f * u0, 0.85f, lit ? 0.7f + 0.3f * p : 0.25f));
  }
  word(c, "NICE", cx - gr * 0.85f, gy + R * 0.1f, 1.0f, green(1.2f), &fonts::FreeSansBold9pt7b);
  word(c, "NAUGHTY", cx + gr * 0.78f, gy + R * 0.1f, 1.0f, red(1.1f), &fonts::FreeSansBold9pt7b);
  const float a = kPi + kPi * std::fmin(1.0f, level_ + 0.03f * p);
  fastdraw::wideLine(c, cx, gy, cx + gr * 0.85f * std::cos(a), gy + gr * 0.85f * std::sin(a), 5.0f, white());
  c.fillCircle(px(cx), px(gy), px(R * 0.07f), white(0.9f));

  if (judging_ >= 0.0f && judging_ < 1.6f) {
    word(c, "Santa is judging...", cx, cy + R * 0.45f, 1.0f, white(std::fmod(judging_, 0.4f) < 0.2f ? 1.0f : 0.5f),
         &fonts::FreeSansBold12pt7b);
  } else if (judging_ >= 1.6f) {
    loudWord(c, levelName(verdict_), cx, cy + R * 0.45f, 1.0f, verdict_ > 0.5f ? red(1.2f) : green(1.3f), white(), &fonts::FreeSansBold18pt7b);
  } else {
    loudWord(c, levelName(level_), cx, cy + R * 0.42f, 1.0f, white(), 0, &fonts::FreeSansBold12pt7b);
    word(c, "Dance harder. Tap to be judged.", cx, cy + R * 0.62f, 1.0f, white(0.5f), &fonts::FreeSans9pt7b);
  }
  word(c, "NAUGHTY-O-METER", cx, cy - R * 0.78f, 1.0f, white(0.7f), &fonts::FreeSansBold9pt7b);
}

// --------------------------------------------------------------- dares ---

void DaresPattern::begin(int width, int height) {
  (void)width;
  (void)height;
  beat_.reset();
  shake_.reset();
  touches_.reset();
  touches_.longPressIsTap = false;  // a hold does something here (update 56)
  spin_ = -1.0f;
  flip_ = 1.0f;
}

void DaresPattern::render(M5Canvas& c, const FrameInfo& frame) {
  beat_.update(frame.dt, frame.audio);
  touches_.update(frame.dt, frame.touch);
  const float shake = shake_.update(frame.dt, frame.gravity);
  time_ += frame.dt;
  if (wait_ > 0.0f) wait_ -= frame.dt;
  const float p = beat_.pulse();
  const float cx = c.width() * 0.5f, cy = c.height() * 0.5f, R = cx < cy ? cx : cy;
  const PartyInfo& party = *frame.party;
  const bool spicy = party.spicyDares;
  seed_ = seed_ * 1664525u + 1013904223u + static_cast<uint32_t>(frame.timeMs);

  if ((touches_.tap() || shake > 1.4f) && wait_ <= 0.0f && spin_ < 0.0f) {
    dare_ = static_cast<int>((seed_ >> 8) % static_cast<uint32_t>(fx::dareCount(spicy)));
    flip_ = 0.0f;
    wait_ = 1.0f;
  }
  if (touches_.hold() && spin_ < 0.0f) {
    spin_ = 0.0f;
    const int people = 1 + (party.roster != nullptr ? party.roster->count() : 0);
    picked_ = static_cast<int>((seed_ >> 4) % static_cast<uint32_t>(people));
  }
  easing::toward(flip_, 1.0f, frame.dt, 0.08f);

  c.fillScreen(TFT_BLACK);
  if (spin_ >= 0.0f) {
    spin_ += frame.dt;
    const int people = 1 + (party.roster != nullptr ? party.roster->count() : 0);
    // Names flick past, slowing, and stop on the one picked.
    const float t = std::fmin(spin_, 3.0f) / 3.0f;
    const int steps = people * 4 + picked_;
    const int at = spin_ >= 3.0f ? picked_ : static_cast<int>(std::sqrt(t) * steps) % people;
    const char* who = at == 0 ? "You" : party.roster->name(at - 1);
    loudWord(c, "SECRET SANTA SAYS", cx, cy - R * 0.55f, 1.0f, gold(), 0, &fonts::FreeSansBold9pt7b);
    loudWord(c, who, cx, cy - R * 0.1f, 1.4f, white(), red(0.4f), &fonts::FreeSansBold18pt7b);
    if (spin_ >= 3.0f) {
      word(c, at == 0 ? "pick the next dare!" : "picks the next dare!", cx, cy + R * 0.25f, 1.0f, white(0.85f), &fonts::FreeSansBold12pt7b);
    }
    if (spin_ > 7.0f) spin_ = -1.0f;
    return;
  }
  // The card, turning over when a new dare is dealt.
  const float squash = std::fabs(std::cos(kPi * (1.0f - flip_)));
  const float w = R * 1.4f * (0.1f + 0.9f * squash), h = R * 0.8f;
  const bool spicyCard = dare_ >= fx::dareCount(false);
  c.fillRoundRect(px(cx - w / 2), px(cy - h / 2 - R * 0.05f), px(w), px(h), px(R * 0.08f), white(0.95f));
  c.drawRoundRect(px(cx - w / 2 + 5), px(cy - h / 2 - R * 0.05f + 5), px(w - 10), px(h - 10), px(R * 0.06f),
                  spicyCard ? red(1.0f) : green(1.0f));
  if (squash > 0.6f) {
    twoLines(c, fx::dare(dare_, spicy), cx, cy - R * 0.05f, R * 0.2f, hsv(0.0f, 0.0f, 0.1f), &fonts::FreeSansBold12pt7b);
    if (spicyCard) word(c, "SPICY", cx, cy - h / 2 + R * 0.06f, 1.0f, red(1.1f), &fonts::FreeSansBold9pt7b);
  }
  loudWord(c, "NAUGHTY DARES", cx, cy - R * 0.72f, 1.0f, white(0.85f + 0.15f * p), red(0.3f), &fonts::FreeSansBold12pt7b);
  word(c, "Shake or tap: a new dare", cx, cy + R * 0.5f, 1.0f, white(0.6f), &fonts::FreeSans9pt7b);
  word(c, "Hold: Secret Santa picks", cx, cy + R * 0.62f, 1.0f, white(0.6f), &fonts::FreeSans9pt7b);
  word(c, "Ask first. Always.", cx, cy + R * 0.76f, 1.0f, gold(0.7f), &fonts::FreeSans9pt7b);
}
