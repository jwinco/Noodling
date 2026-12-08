#include "patterns/rampage/RampageCues.h"

#include <cmath>
#include <cstdio>

#include "fx/rampage.h"
#include "fx/swarm.h"
#include "patterns/PartyInfo.h"
#include "patterns/rampage/xmas.h"

using namespace xmas;

namespace rampage {

void drawCue(M5Canvas& c, const PartyInfo& info) {
  const fx::Cue cue = static_cast<fx::Cue>(info.cue);
  const float age = info.cueAge;
  const fx::CueLook look = fx::cueLook(cue, age, info.cueRank, info.cueSize);
  const float cx = c.width() * 0.5f, cy = c.height() * 0.5f, R = cx < cy ? cx : cy;
  const float f = look.flash;
  char line[48];

  switch (cue) {
    case fx::Cue::HoHoHo: {
      c.fillScreen(hsv(0.99f, 0.9f, 0.15f + 0.75f * f));
      const int shown = age < 1.8f ? static_cast<int>(age / 0.6f) + 1 : 3;
      for (int i = 0; i < shown; ++i) {
        loudWord(c, "HO", cx + (i - 1) * R * 0.15f, cy + (i - 1) * R * 0.42f, 2.0f, white(), red(0.4f));
      }
      break;
    }
    case fx::Cue::Snowstorm:
      c.fillScreen(white(0.1f + 0.9f * f));
      snow(c, 120, age * 3.0f, 900.0f, f > 0.5f ? 0.3f : 1.0f, 1.6f);
      if (age < 1.2f) loudWord(c, "SNOWSTORM", cx, cy, 1.0f, hsv(0.58f, 0.6f, 1.0f), 0);
      break;
    case fx::Cue::Sleigh: {
      c.fillScreen(f > 0.3f ? red(1.0f) : green(1.0f));
      loudWord(c, "SLEIGH'S", cx, cy - R * 0.3f, 1.0f, white(), 0);
      loudWord(c, "LEAVING!", cx, cy + R * 0.05f, 1.0f, white(), 0);
      const fx::RouteStatus s = fx::routeStatus(info.localSeconds);
      if (info.timeKnown && s.phase == fx::RouteStatus::Phase::AtStop && s.stop + 1 < fx::routeStops()) {
        std::snprintf(line, sizeof(line), "Next: %s", fx::routeStop(s.stop + 1).name);
      } else {
        std::snprintf(line, sizeof(line), "Move it, elves!");
      }
      loudWord(c, line, cx, cy + R * 0.42f, 1.0f, gold(), 0, &fonts::FreeSansBold12pt7b);
      break;
    }
    case fx::Cue::Spell: {
      c.fillScreen(hsv(0.99f, 0.9f, 0.12f * f));
      const char letter[2] = {fx::spellLetter(info.cueHue, info.cueRank), '\0'};
      loudWord(c, letter, cx, cy - R * 0.05f, 6.0f * (0.85f + 0.15f * f), gold(f), red(0.5f * f));
      std::snprintf(line, sizeof(line), "Spelling %s: line up!", fx::spellWord(info.cueHue));
      word(c, line, cx, cy + R * 0.72f, 1.0f, white(0.8f * f), &fonts::FreeSansBold9pt7b);
      break;
    }
    case fx::Cue::Rudolph: {
      bool landed = false;
      const int at = fx::rudolphAt(age, info.cueSize, info.cueHue, &landed);
      const bool mine = at == info.cueRank % (info.cueSize < 1 ? 1 : info.cueSize);
      c.fillScreen(hsv(0.65f, 0.8f, mine ? 0.15f : 0.04f));
      if (mine) {
        const float glow = landed ? 0.8f + 0.2f * std::sin(age * 8.0f) : 1.0f;
        c.fillCircle(px(cx), px(cy), px(R * 0.55f), hsv(0.0f, 0.9f, 0.3f * glow));
        c.fillCircle(px(cx), px(cy), px(R * 0.38f), hsv(0.0f, 0.95f, 0.9f * glow));
        c.fillEllipse(px(cx - R * 0.12f), px(cy - R * 0.14f), px(R * 0.1f), px(R * 0.06f), white(0.8f));
      }
      if (landed) {
        if (mine) {
          loudWord(c, "YOU'RE RUDOLPH!", cx, cy - R * 0.62f, 1.0f, white(), 0, &fonts::FreeSansBold12pt7b);
          loudWord(c, "Lead the sleigh", cx, cy + R * 0.62f, 1.0f, gold(), 0, &fonts::FreeSansBold12pt7b);
        } else {
          word(c, "Follow the red nose!", cx, cy, 1.0f, white(0.85f), &fonts::FreeSansBold12pt7b);
        }
      }
      break;
    }
    case fx::Cue::Naughty: {
      if (age < 1.5f) {
        const bool flick = std::fmod(age, 0.2f) < 0.1f;
        c.fillScreen(flick ? red(0.5f) : green(0.5f));
        loudWord(c, "Naughty", cx, cy - R * 0.2f, 1.0f, white(), 0, &fonts::FreeSansBold18pt7b);
        loudWord(c, "or Nice?", cx, cy + R * 0.2f, 1.0f, white(), 0, &fonts::FreeSansBold18pt7b);
      } else if (fx::naughtyVerdict(info.cueHue, info.cueRank)) {
        c.fillScreen(hsv(0.99f, 0.95f, 0.3f + 0.6f * f));
        for (int s = -1; s <= 1; s += 2) {  // little devil horns
          c.fillTriangle(px(cx + s * R * 0.3f), px(cy - R * 0.25f), px(cx + s * R * 0.5f), px(cy - R * 0.25f), px(cx + s * R * 0.48f),
                         px(cy - R * 0.6f), hsv(0.0f, 0.9f, 1.0f));
        }
        loudWord(c, "NAUGHTY", cx, cy, 1.4f, white(), 0);
        word(c, "Santa saw that", cx, cy + R * 0.4f, 1.0f, white(0.85f), &fonts::FreeSansBold12pt7b);
      } else {
        c.fillScreen(hsv(0.36f, 0.85f, 0.25f + 0.5f * f));
        c.drawEllipse(px(cx), px(cy - R * 0.42f), px(R * 0.3f), px(R * 0.08f), gold());
        c.drawEllipse(px(cx), px(cy - R * 0.42f), px(R * 0.3f) - 1, px(R * 0.08f) - 1, gold());
        loudWord(c, "NICE", cx, cy, 1.6f, white(), 0);
        word(c, "...for now", cx, cy + R * 0.4f, 1.0f, white(0.85f), &fonts::FreeSansBold12pt7b);
      }
      break;
    }
    default:
      return;
  }
  if (age < 1.6f && cue != fx::Cue::Spell) {
    std::snprintf(line, sizeof(line), "%s: %s", info.cueFrom, fx::cueName(cue));
    const float w = R * 1.0f, h = R * 0.17f, y = cy - R * 0.8f;
    c.fillRoundRect(px(cx - w / 2), px(y - h / 2), px(w), px(h), px(h / 2), hsv(0.13f, 0.8f, 0.3f));
    word(c, line, cx, y, 1.0f, white(), &fonts::FreeSansBold9pt7b);
  }
}

}  // namespace rampage
