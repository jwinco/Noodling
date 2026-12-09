#include "patterns/DustyPattern.h"

#include <cmath>
#include <cstdio>

#include "platform/Platform.h"

namespace {

constexpr float kTwoPi = 6.2831853f;
constexpr char kSaveKey[] = "dusty";
constexpr float kSaveEvery = 300.0f;  // seconds, while it is showing
constexpr float kReactFor = 2.6f;     // seconds a reaction shows

// One Dusty for the whole watch, kept while other apps show.
fx::Critter critter;
bool loaded = false;
bool everShown = false;
int64_t lastEpoch = 0;   // the clock when it last showed, 0 if unknown
uint32_t lastMs = 0;     // the app's time when it last showed

char reactText[48] = "";

uint16_t hsv(float h, float s, float v) { return os::hsv(h, s, v); }

int I(float v) { return static_cast<int>(std::lround(v)); }

void line(M5Canvas& c, float x0, float y0, float x1, float y1, float w, uint16_t col) {
  c.drawWideLine(x0, y0, x1, y1, w, col);
}

// The body's lumps: the same every time, so it is always the same Dusty.
float lump(int i) { return 0.07f * std::sin(i * 2.3f + 1.0f) + 0.05f * std::sin(i * 5.1f + 0.4f); }

}  // namespace

void DustyPattern::begin(int width, int height) {
  (void)width;
  (void)height;
  beat_.reset();
  shake_.reset();
  touches_.reset();
  time_ = 0.0f;
  sinceBeat_ = 99.0f;
  dizzy_ = reaction_ = hatchBurst_ = wobble_ = 0.0f;
  last_ = fx::CritterReaction::None;
  sinceSave_ = 0.0f;
  mutterAt_ = 0.0f;
  blinkL_ = 2.0f, blinkR_ = 3.3f, blinkTop_ = 4.1f;
  everShown = false;  // catch up on the first frame
}

void DustyPattern::save() {
  int64_t now = 0;
  if (!platform::clockNow(&now)) now = 0;
  char text[160];
  fx::critterEncode(critter, now, text, sizeof(text));
  platform::saveText(kSaveKey, text);
  sinceSave_ = 0.0f;
}

void DustyPattern::catchUp(const FrameInfo& frame) {
  int64_t now = 0;
  const bool clock = platform::clockNow(&now);
  float away = 0.0f;
  if (!loaded) {
    loaded = true;
    char text[160];
    int64_t savedAt = 0;
    if (platform::loadText(kSaveKey, text, sizeof(text)) && fx::critterDecode(text, critter, &savedAt)) {
      if (clock && savedAt > 0 && now > savedAt) away = static_cast<float>(now - savedAt);
    }
  } else if (clock && lastEpoch > 0 && now > lastEpoch) {
    away = static_cast<float>(now - lastEpoch);
  } else if (frame.timeMs > lastMs) {
    away = (frame.timeMs - lastMs) / 1000.0f;
  }
  if (away > 1.0f) fx::critterPass(critter, away);
  if (away > 60.0f) save();
}

void DustyPattern::react(fx::CritterReaction r) {
  using R = fx::CritterReaction;
  if (r == R::None) return;
  last_ = r;
  reaction_ = kReactFor;
  wobble_ = 1.0f;
  const uint32_t n = critter.seed;
  switch (r) {
    case R::Crack: std::snprintf(reactText, sizeof(reactText), "*crk*"); break;
    case R::Hatch:
      std::snprintf(reactText, sizeof(reactText), "it's... something");
      hatchBurst_ = 0.001f;
      break;
    case R::Yum: std::snprintf(reactText, sizeof(reactText), "*munch* %s", fx::critterLastFood(critter)); break;
    case R::Gulp: std::snprintf(reactText, sizeof(reactText), "*glug glug glug*"); break;
    case R::Full: std::snprintf(reactText, sizeof(reactText), "no."); break;
    case R::Play:
      std::snprintf(reactText, sizeof(reactText), "%s", n % 3 == 0 ? "again" : (n % 3 == 1 ? "wheee (flatly)" : "I win"));
      break;
    case R::Purr: std::snprintf(reactText, sizeof(reactText), "%s", critter.asleep ? "*snrk*" : "purrrr (ish)"); break;
    case R::Bite: std::snprintf(reactText, sizeof(reactText), "OW. it bit you"); break;
    case R::Snore: std::snprintf(reactText, sizeof(reactText), "fine. night."); break;
    case R::Grumpy: std::snprintf(reactText, sizeof(reactText), "WHAT. I was asleep"); break;
    case R::None: break;
  }
  if (r != R::Crack && r != R::Purr && r != R::Bite) save();
  if (r == R::Hatch) save();
}

void DustyPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  if (!everShown) {
    catchUp(frame);
    everShown = true;
  }
  const float dt = frame.dt;
  time_ += dt;
  beat_.update(dt, frame.audio);
  touches_.update(dt, frame.touch);
  sinceBeat_ = beat_.beat() ? 0.0f : sinceBeat_ + dt;
  const bool music = sinceBeat_ < 2.5f;
  const float pulse = beat_.pulse();

  fx::critterPass(critter, dt, music ? 1.0f : 0.0f);
  int64_t now = 0;
  lastEpoch = platform::clockNow(&now) ? now : 0;
  lastMs = frame.timeMs;
  sinceSave_ += dt;
  if (sinceSave_ > kSaveEvery) save();

  // Shaken: dizzy for a bit.
  if (shake_.update(dt, frame.gravity) > 0.6f && critter.hatched) {
    if (dizzy_ <= 0.0f) {
      std::snprintf(reactText, sizeof(reactText), "%s", critter.asleep ? "huh? HUH?" : "stop. that.");
      reaction_ = kReactFor;
      last_ = fx::CritterReaction::None;
      critter.asleep = false;
    }
    dizzy_ = 3.0f;
  }
  dizzy_ = dizzy_ > 0.0f ? dizzy_ - dt : 0.0f;
  blinkL_ -= dt, blinkR_ -= dt, blinkTop_ -= dt;
  reaction_ = reaction_ > 0.0f ? reaction_ - dt : 0.0f;
  wobble_ = wobble_ > 0.0f ? wobble_ - dt * 2.0f : 0.0f;
  if (hatchBurst_ > 0.0f) hatchBurst_ = hatchBurst_ < 1.4f ? hatchBurst_ + dt : 0.0f;

  const float cx = canvas.width() * 0.5f, cy = canvas.height() * 0.5f;
  const float R = cx < cy ? cx : cy;
  const fx::CritterStage stage = fx::critterStage(critter);
  const float scale = stage == fx::CritterStage::Grub ? 0.8f : (stage == fx::CritterStage::Elder ? 1.06f : 1.0f);
  const float r = R * 0.3f * scale;
  const float bx = cx, by = cy + R * 0.1f;
  const float rowY = cy + R * 0.68f;
  const float btnX[4] = {-0.47f, -0.16f, 0.16f, 0.47f};

  // Taps: the buttons along the bottom, or the pet itself.
  if (touches_.tap()) {
    const float tx = touches_.x(), ty = touches_.y();
    if (!critter.hatched) {
      react(fx::critterTapEgg(critter));
    } else if (std::fabs(ty - rowY) < R * 0.11f) {
      int best = 0;
      for (int i = 1; i < 4; ++i) {
        if (std::fabs(tx - (cx + btnX[i] * R)) < std::fabs(tx - (cx + btnX[best] * R))) best = i;
      }
      switch (best) {
        case 0: react(fx::critterFeed(critter)); break;
        case 1: react(fx::critterWater(critter)); break;
        case 2: react(fx::critterPlay(critter)); break;
        default: react(fx::critterSleep(critter)); break;
      }
    } else if (std::hypot(tx - bx, ty - by) < r * 1.5f) {
      react(fx::critterPet(critter));
    }
  }

  // What it mutters changes every so often.
  if (time_ >= mutterAt_) {
    mutter_ = static_cast<uint32_t>(time_ * 1000.0f) * 2654435761u + critter.seed;
    mutter_ ^= mutter_ >> 15;
    mutterAt_ = time_ + 9.0f;
  }

  canvas.fillScreen(TFT_BLACK);
  const fx::CritterMood mood = fx::critterMood(critter);

  if (critter.hatched) drawMeters(canvas, cx, cy, R);

  // The name and the stage, then what it says.
  char title[40];
  std::snprintf(title, sizeof(title), "Dusty  -  %s%s", fx::critterStageName(stage),
                fx::critterFeral(critter) ? " (feral)" : "");
  os::text(canvas, &fonts::FreeSans9pt7b, hsv(0.08f, 0.25f, 0.6f), title, cx, cy - R * 0.66f);
  const char* says = reaction_ > 0.0f ? reactText
                     : critter.hatched ? fx::critterSays(mood, stage, mutter_)
                                       : (critter.cracks == 0 ? "tap the egg" : "keep tapping");
  const uint16_t sayCol = last_ == fx::CritterReaction::Bite && reaction_ > 0.0f ? hsv(0.0f, 0.8f, 1.0f)
                                                                                   : hsv(0.12f, 0.15f, 0.95f);
  os::text(canvas, &fonts::FreeSansBold9pt7b, sayCol, says, cx, cy - R * 0.5f);

  if (!critter.hatched) {
    drawEgg(canvas, bx, by + r * 0.1f, r * 1.1f, pulse);
    return;
  }
  drawCritter(canvas, bx, by, r, pulse);

  // Bits of shell flying off just after it hatches.
  if (hatchBurst_ > 0.0f) {
    for (int i = 0; i < 10; ++i) {
      const float a = i * kTwoPi / 10.0f + 0.3f;
      const float d = r * (0.6f + 2.2f * hatchBurst_);
      const float x = bx + std::cos(a) * d, y = by + std::sin(a) * d + 120.0f * hatchBurst_ * hatchBurst_;
      canvas.fillTriangle(I(x), I(y), I(x + 9), I(y + 4), I(x + 2), I(y + 10), hsv(0.09f, 0.15f, 0.75f));
    }
  }

  // The care buttons.
  const char* labels[4] = {"Feed", "Water", "Play", critter.asleep ? "Wake" : "Sleep"};
  const float hues[4] = {0.07f, 0.55f, 0.9f, 0.75f};
  for (int i = 0; i < 4; ++i) {
    os::pill(canvas, cx + btnX[i] * R, rowY, R * 0.29f, R * 0.17f, hsv(hues[i], 0.75f, 0.32f + 0.08f * pulse),
             TFT_WHITE, labels[i], &fonts::FreeSansBold9pt7b);
  }
}

void DustyPattern::drawMeters(M5Canvas& c, float cx, float cy, float R) {
  const float levels[4] = {critter.food, critter.water, critter.energy, critter.fun};
  const float hues[4] = {0.07f, 0.55f, 0.75f, 0.9f};
  const char* names[4] = {"food", "water", "sleep", "fun"};
  for (int i = 0; i < 4; ++i) {
    const float a0 = 214.0f + i * 29.0f, span = 26.0f;
    const bool low = levels[i] < 0.25f;
    const bool flash = low && std::fmod(time_, 1.0f) < 0.5f;
    c.fillArc(I(cx), I(cy), I(R * 0.97f), I(R * 0.9f), a0, a0 + span, hsv(hues[i], 0.7f, 0.16f));
    c.fillArc(I(cx), I(cy), I(R * 0.97f), I(R * 0.9f), a0, a0 + span * levels[i],
              flash ? hsv(0.0f, 0.9f, 1.0f) : hsv(hues[i], 0.8f, 0.9f));
    const float mid = (a0 + span * 0.5f) * kTwoPi / 360.0f;
    os::text(c, &fonts::Font2, hsv(hues[i], 0.4f, low ? 1.0f : 0.7f), names[i], cx + std::cos(mid) * R * 0.82f,
             cy + std::sin(mid) * R * 0.82f);
  }
}

void DustyPattern::drawEgg(M5Canvas& c, float x, float y, float r, float pulse) {
  const float tilt = std::sin(time_ * 2.2f) * 0.05f + std::sin(time_ * 23.0f) * 0.08f * wobble_;
  const float rx = r * 0.72f * (1.0f + 0.05f * pulse), ry = r * 0.95f * (1.0f - 0.04f * pulse);
  const float ox = std::sin(tilt) * ry * 0.5f;
  c.fillEllipse(I(x + ox), I(y), I(rx), I(ry), hsv(0.09f, 0.16f, 0.74f));
  // Speckles of dust, and a darker patch.
  c.fillEllipse(I(x + ox - rx * 0.3f), I(y + ry * 0.35f), I(rx * 0.35f), I(ry * 0.22f), hsv(0.07f, 0.25f, 0.55f));
  for (int i = 0; i < 14; ++i) {
    const float a = i * 2.39996f, d = 0.75f * std::sqrt((i + 0.5f) / 14.0f);
    c.fillCircle(I(x + ox + std::cos(a) * rx * d), I(y + std::sin(a) * ry * d), 2 + i % 3, hsv(0.07f, 0.3f, 0.45f));
  }
  // Cracks, one more for each tap.
  float px = x + ox - rx * 0.1f, py = y - ry * 0.75f;
  for (int i = 0; i < critter.cracks * 2; ++i) {
    const float nx = px + ((i % 2) ? 1.0f : -1.0f) * rx * 0.18f, ny = py + ry * 0.17f;
    line(c, px, py, nx, ny, 3.0f, TFT_BLACK);
    px = nx, py = ny;
  }
  // Something glints inside on the beat once it is cracked.
  if (critter.cracks > 0) {
    c.fillCircle(I(x + ox), I(y - ry * 0.2f), I(3 + 5 * pulse), hsv(0.3f, 0.9f, 0.3f + 0.7f * pulse));
  }
}

void DustyPattern::drawEye(M5Canvas& c, float x, float y, float r, float pulse, float lid, float blink,
                           bool bloodshot, float gazeX, float gazeY) {
  const uint16_t lidCol = hsv(0.08f, 0.22f, 0.6f);
  if (blink > 0.5f || critter.asleep) {
    line(c, x - r, y, x + r, y + r * 0.15f, 3.0f, hsv(0.07f, 0.4f, 0.3f));
    return;
  }
  c.fillCircle(I(x), I(y), I(r), hsv(0.1f, 0.08f, 0.93f));
  if (dizzy_ > 0.0f) {
    // A spiral instead of a pupil.
    float px = x, py = y;
    for (int i = 1; i < 26; ++i) {
      const float a = i * 0.55f + time_ * 6.0f, d = r * 0.85f * i / 26.0f;
      const float nx = x + std::cos(a) * d, ny = y + std::sin(a) * d;
      line(c, px, py, nx, ny, 2.0f, TFT_BLACK);
      px = nx, py = ny;
    }
    return;
  }
  if (bloodshot) {
    for (int i = 0; i < 6; ++i) {
      const float a = i * 1.1f + 0.4f;
      const float x0 = x + std::cos(a) * r * 0.95f, y0 = y + std::sin(a) * r * 0.95f;
      const float x1 = x + std::cos(a + 0.25f) * r * 0.6f, y1 = y + std::sin(a + 0.25f) * r * 0.6f;
      const float x2 = x + std::cos(a - 0.1f) * r * 0.45f, y2 = y + std::sin(a - 0.1f) * r * 0.45f;
      line(c, x0, y0, x1, y1, 1.5f, hsv(0.0f, 0.85f, 0.75f));
      line(c, x1, y1, x2, y2, 1.0f, hsv(0.0f, 0.85f, 0.6f));
    }
  }
  const float ix = x + gazeX * r * 0.35f, iy = y + gazeY * r * 0.3f;
  c.fillCircle(I(ix), I(iy), I(r * 0.55f), hsv(0.11f, 0.95f, 0.75f + 0.25f * pulse));
  c.fillCircle(I(ix), I(iy), I(r * 0.27f * (1.0f + 0.4f * pulse)), TFT_BLACK);
  c.fillCircle(I(ix - r * 0.18f), I(iy - r * 0.2f), I(r * 0.1f + 1), TFT_WHITE);
  // A heavy lid over the top, and its edge.
  if (lid > 0.0f) {
    const float edge = y - r + 2.0f * r * lid;
    c.fillRect(I(x - r - 1), I(y - r - 2), I(2 * r + 2), I(edge - (y - r - 2)), lidCol);
    line(c, x - r * 0.95f, edge, x + r * 0.95f, edge + r * 0.05f, 2.5f, hsv(0.07f, 0.4f, 0.32f));
  }
}

void DustyPattern::drawCritter(M5Canvas& c, float x, float y, float r, float pulse) {
  using S = fx::CritterStage;
  using M = fx::CritterMood;
  const S stage = fx::critterStage(critter);
  const M mood = fx::critterMood(critter);
  const bool feral = fx::critterFeral(critter);
  const bool music = sinceBeat_ < 2.5f;
  const bool asleep = critter.asleep;

  // A steady sway while there's music (never faster on the beat), a slow
  // breath otherwise; the beat squashes it.
  x += (music && !asleep ? std::sin(time_ * 2.4f) * r * 0.12f : 0.0f) + std::sin(time_ * 31.0f) * r * 0.05f * wobble_;
  const float breath = 1.0f + 0.025f * std::sin(time_ * (asleep ? 1.2f : 1.9f));
  const float wx = r * breath * (1.0f + 0.08f * pulse), hy = r * (1.0f - 0.06f * pulse) / breath;
  y += r * 0.06f * pulse;

  const uint16_t body = feral ? hsv(0.07f, 0.28f, 0.52f) : hsv(0.08f, 0.22f, 0.66f);
  const uint16_t dark = hsv(0.07f, 0.35f, 0.38f);
  const uint16_t fur = feral ? hsv(0.07f, 0.3f, 0.45f) : hsv(0.08f, 0.25f, 0.55f);

  // Legs and big flat feet (a grub just has nubs).
  if (stage != S::Grub) {
    for (int s = -1; s <= 1; s += 2) {
      const float kx = x + s * wx * 0.45f, fy = y + hy * 1.2f;
      line(c, x + s * wx * 0.35f, y + hy * 0.7f, kx, y + hy * 1.0f, r * 0.12f, dark);
      line(c, kx, y + hy * 1.0f, x + s * wx * 0.5f, fy, r * 0.1f, dark);
      c.fillEllipse(I(x + s * wx * 0.6f), I(fy), I(r * 0.24f), I(r * 0.09f), dark);
    }
  }

  // The lumpy body: a fan of triangles round a ring of uneven points.
  constexpr int kN = 30;
  float px[kN], py[kN];
  for (int i = 0; i < kN; ++i) {
    const float a = i * kTwoPi / kN;
    const float k = 1.0f + lump(i) + (stage == S::Grub ? 0.0f : 0.05f * std::sin(a * 2.0f + 1.0f));
    px[i] = x + std::cos(a) * wx * k;
    py[i] = y + std::sin(a) * hy * k * (std::sin(a) > 0 ? 0.92f : 1.05f);
  }
  for (int i = 0; i < kN; ++i) {
    const int j = (i + 1) % kN;
    c.fillTriangle(I(x), I(y), I(px[i]), I(py[i]), I(px[j]), I(py[j]), body);
  }
  // Mangy patches and dust.
  c.fillEllipse(I(x + wx * 0.45f), I(y + hy * 0.45f), I(wx * 0.28f), I(hy * 0.2f), hsv(0.07f, 0.3f, 0.5f));
  c.fillEllipse(I(x - wx * 0.6f), I(y - hy * 0.1f), I(wx * 0.15f), I(hy * 0.22f), hsv(0.07f, 0.3f, 0.52f));
  c.fillCircle(I(x + wx * 0.66f), I(y + hy * 0.1f), I(r * 0.08f), hsv(0.95f, 0.35f, 0.6f));  // a bald pink spot
  for (int i = 0; i < 18; ++i) {
    const float a = i * 2.39996f, d = 0.85f * std::sqrt((i + 0.5f) / 18.0f);
    c.drawPixel(I(x + std::cos(a) * wx * d), I(y + std::sin(a) * hy * d), hsv(0.1f, 0.1f, 0.9f));
  }
  // Patchy tufts of fur, wilder when feral.
  const float tuft = feral ? 0.32f : 0.16f;
  for (int i = 0; i < kN; ++i) {
    if ((i * 7) % 3 == 1 && !feral) continue;
    const float a = i * kTwoPi / kN;
    const float len = r * tuft * (0.6f + 0.6f * std::fabs(std::sin(i * 3.7f)));
    const float twitch = std::sin(time_ * 1.3f + i) * 0.15f;
    line(c, px[i], py[i], px[i] + std::cos(a + 0.3f + twitch) * len, py[i] + std::sin(a + 0.3f + twitch) * len, 2.0f,
         fur);
  }

  // Stringy arms; up with the music on the beat.
  const float up = music && !asleep ? pulse : 0.0f;
  const float armLen = stage == S::Grub ? 0.45f : 0.75f;
  for (int s = -1; s <= 1; s += 2) {
    const float sx = x + s * wx * 0.92f, sy = y + hy * 0.15f;
    const float ex = sx + s * r * armLen * 0.8f, ey = sy + r * armLen * (0.45f - 1.1f * up);
    line(c, sx, sy, ex, ey, 3.0f, dark);
    for (int f = -1; f <= 1; ++f) {
      const float a = std::atan2(ey - sy, ex - sx) + f * 0.5f;
      line(c, ex, ey, ex + std::cos(a) * r * 0.12f, ey + std::sin(a) * r * 0.12f, 2.0f, dark);
    }
  }

  // Goggles pushed up on its head, one lens cracked.
  if (stage != S::Grub) {
    const float gy = y - hy * 0.68f;
    line(c, x - wx * 0.95f, gy + r * 0.12f, x + wx * 0.9f, gy - r * 0.05f, r * 0.07f, hsv(0.05f, 0.5f, 0.3f));
    for (int s = 0; s < 2; ++s) {
      const float gx = x - wx * 0.38f + s * wx * 0.36f, ggy = gy + r * (0.06f - 0.07f * s);
      c.fillCircle(I(gx), I(ggy), I(r * 0.17f), hsv(0.07f, 0.75f, 0.75f));
      c.fillCircle(I(gx), I(ggy), I(r * 0.12f), hsv(0.5f, 0.7f, 0.3f + 0.35f * pulse));
      if (s == 1) {
        line(c, gx - r * 0.1f, ggy - r * 0.06f, gx + r * 0.02f, ggy + r * 0.02f, 1.5f, TFT_WHITE);
        line(c, gx + r * 0.02f, ggy + r * 0.02f, gx + r * 0.08f, ggy - r * 0.08f, 1.5f, TFT_WHITE);
      }
    }
  }

  // Eyes that don't match, and blink on their own schedules.
  auto blinkOf = [](float& t, float every) {
    if (t < -0.12f) t = every;
    return t < 0.0f ? 1.0f : 0.0f;
  };
  const float bl = blinkOf(blinkL_, 3.1f), br = blinkOf(blinkR_, 4.7f), bt = blinkOf(blinkTop_, 2.3f);
  const float gazeX = std::sin(time_ * 0.37f) * 0.8f + std::sin(time_ * 1.9f) * 0.2f;
  const float gazeY = std::sin(time_ * 0.23f + 1.0f) * 0.6f;
  const bool tired = critter.energy < 0.3f;
  const float bigR = r * (stage == S::Grub ? 0.36f : 0.31f);
  const float ex0 = x - wx * 0.3f, ey0 = y - hy * 0.2f;
  const float ex1 = x + wx * 0.36f, ey1 = y - hy * 0.12f;
  if (tired && !asleep) {
    c.fillEllipse(I(ex0), I(ey0 + bigR * 0.9f), I(bigR * 0.8f), I(bigR * 0.3f), hsv(0.8f, 0.4f, 0.35f));
    c.fillEllipse(I(ex1), I(ey1 + r * 0.14f), I(r * 0.14f), I(r * 0.06f), hsv(0.8f, 0.4f, 0.35f));
  }
  drawEye(c, ex0, ey0, bigR, pulse, tired ? 0.35f : 0.08f, bl, true, gazeX, gazeY);
  drawEye(c, ex1, ey1, r * 0.15f, pulse, 0.45f, br, false, -gazeY, gazeX * 0.5f);
  if (stage == S::Elder) {
    // The third eye opened on its cheek, of course.
    drawEye(c, x - wx * 0.62f, y + hy * 0.22f, r * 0.11f, pulse, 0.2f, bt, true, gazeY, 0.0f);
  }

  // The mouth: a crooked smirk with one snaggletooth, or whatever it is doing.
  const float mx0 = x - wx * 0.28f, my0 = y + hy * 0.33f, mx1 = x + wx * 0.25f, my1 = y + hy * 0.4f;
  const bool eating = last_ == fx::CritterReaction::Yum && reaction_ > kReactFor - 1.5f;
  const bool biting = last_ == fx::CritterReaction::Bite && reaction_ > 0.0f;
  if (eating) {
    const float open = 0.5f + 0.5f * std::sin(time_ * 18.0f);
    c.fillEllipse(I((mx0 + mx1) / 2), I((my0 + my1) / 2), I(wx * 0.2f), I(r * (0.04f + 0.1f * open)), TFT_BLACK);
  } else if (biting || mood == M::Feral) {
    c.fillEllipse(I((mx0 + mx1) / 2), I((my0 + my1) / 2), I(wx * 0.3f), I(r * 0.12f), hsv(0.0f, 0.6f, 0.18f));
    for (int t = 0; t < 6; ++t) {
      const float tx = mx0 + (mx1 - mx0) * (t + 0.5f) / 6.0f;
      const float top = (my0 + my1) / 2 - r * 0.11f;
      c.fillTriangle(I(tx - r * 0.04f), I(top), I(tx + r * 0.04f), I(top), I(tx), I(top + r * 0.09f), TFT_WHITE);
    }
  } else if (asleep) {
    c.fillCircle(I(x + wx * 0.05f), I(my1), I(r * 0.05f), TFT_BLACK);
    const float drip = std::fmod(time_ * 0.4f, 1.0f);
    c.fillCircle(I(x + wx * 0.12f), I(my1 + r * (0.05f + 0.15f * drip)), I(2 + 2 * drip), hsv(0.55f, 0.3f, 0.8f));
  } else {
    line(c, mx0, my0, (mx0 + mx1) / 2, my1 + r * 0.03f, 3.0f, TFT_BLACK);
    line(c, (mx0 + mx1) / 2, my1 + r * 0.03f, mx1, my0 - r * 0.04f, 3.0f, TFT_BLACK);
    c.fillTriangle(I(mx1 - r * 0.16f), I(my0 + r * 0.02f), I(mx1 - r * 0.07f), I(my0), I(mx1 - r * 0.12f),
                   I(my0 + r * 0.13f), hsv(0.15f, 0.25f, 0.85f));
    if (mood == M::Thirsty) {
      c.fillRoundRect(I(x - r * 0.02f), I(my1), I(r * 0.13f), I(r * 0.22f), I(r * 0.06f), hsv(0.97f, 0.5f, 0.85f));
    }
  }

  // An Elder's scraggly beard.
  if (stage == S::Elder) {
    for (int i = 0; i < 9; ++i) {
      const float bx = x + wx * (-0.3f + 0.075f * i), sway = std::sin(time_ * 1.1f + i) * r * 0.04f;
      line(c, bx, y + hy * 0.55f, bx + sway, y + hy * (0.95f + 0.08f * std::sin(i * 2.1f)), 2.0f,
           hsv(0.1f, 0.05f, 0.8f));
    }
  }

  // The crooked antenna, its light flashing on the beat.
  {
    const float lean = std::sin(time_ * 1.7f) * r * 0.06f;
    const float x0 = x + wx * 0.12f, y0 = y - hy * 0.9f;
    const float x1 = x + wx * 0.3f + lean, y1 = y - hy * 1.25f;
    const float x2 = x + wx * 0.12f + lean * 1.6f, y2 = y - hy * 1.48f;
    line(c, x0, y0, x1, y1, 3.0f, dark);
    line(c, x1, y1, x2, y2, 2.5f, dark);
    const float hue = std::fmod(time_ * 0.03f, 1.0f);
    if (pulse > 0.2f) c.fillCircle(I(x2), I(y2), I(r * (0.1f + 0.12f * pulse)), hsv(hue, 0.9f, 0.35f * pulse));
    c.fillCircle(I(x2), I(y2), I(r * 0.07f), hsv(hue, asleep ? 0.3f : 0.9f, asleep ? 0.3f : 0.4f + 0.6f * pulse));
  }

  // Flies, when it's been neglected or something is nearly empty.
  const bool grim = feral || critter.food < 0.1f || critter.water < 0.1f;
  if (grim) {
    for (int i = 0; i < (feral ? 5 : 2); ++i) {
      const float t = time_ * (1.3f + 0.2f * i) + i * 2.0f;
      const float fx = x + std::sin(t * 1.7f) * r * 1.3f + std::sin(t * 5.3f) * r * 0.15f;
      const float fy = y - hy * 0.6f + std::sin(t * 2.3f + i) * r * 0.7f + std::sin(t * 7.1f) * r * 0.1f;
      c.fillCircle(I(fx), I(fy), 3, hsv(0.0f, 0.0f, 0.55f));
      const int wing = std::fmod(time_ * 30.0f + i, 2.0f) < 1.0f ? 4 : 2;
      c.fillEllipse(I(fx - 3), I(fy - 3), wing, 2, hsv(0.55f, 0.1f, 0.9f));
      c.fillEllipse(I(fx + 3), I(fy - 3), wing, 2, hsv(0.55f, 0.1f, 0.9f));
    }
  }

  // Z's drifting up while it sleeps.
  if (asleep) {
    for (int i = 0; i < 3; ++i) {
      const float k = std::fmod(time_ * 0.35f + i / 3.0f, 1.0f);
      os::text(c, k < 0.5f ? &fonts::FreeSansBold9pt7b : &fonts::FreeSansBold12pt7b, hsv(0.6f, 0.3f, 1.0f - k), "z",
               x + wx * (0.6f + 0.5f * k), y - hy * (0.9f + 1.1f * k));
    }
  }

  // Props for what it is doing: food falling in, water, the glow stick.
  const float since = kReactFor - reaction_;
  if (reaction_ > 0.0f && since < 1.2f) {
    const float k = since / 1.2f;
    if (last_ == fx::CritterReaction::Yum) {
      const float fy = y - r * 2.0f + (my0 - (y - r * 2.0f)) * std::fmin(1.0f, k * 1.6f);
      if (k < 0.6f) c.fillCircle(I(x), I(fy), I(r * 0.13f), hsv(std::fmod(critter.seed * 0.0001f, 1.0f), 0.7f, 0.9f));
      for (int i = 0; i < 4 && k > 0.6f; ++i) {
        c.fillCircle(I(x + (i - 1.5f) * r * 0.15f), I(my1 + r * 0.1f + k * r * 0.5f), 2, hsv(0.08f, 0.5f, 0.8f));
      }
    } else if (last_ == fx::CritterReaction::Gulp) {
      for (int i = 0; i < 5; ++i) {
        const float dy = std::fmod(k * 2.0f + i * 0.2f, 1.0f);
        c.fillCircle(I(x + (i - 2) * r * 0.08f), I(y - r * 1.8f + dy * (my0 - (y - r * 1.8f))), 4,
                     hsv(0.55f, 0.8f, 1.0f));
      }
    }
  }
  if (last_ == fx::CritterReaction::Play && reaction_ > 0.0f) {
    const float a = time_ * 5.0f;
    const float gx = x + std::sin(time_ * 3.0f) * r * 0.6f, gy = y - r * 1.75f;
    const float hue = std::fmod(critter.seed * 0.00013f, 1.0f);
    line(c, gx - std::cos(a) * r * 0.3f, gy - std::sin(a) * r * 0.3f, gx + std::cos(a) * r * 0.3f,
         gy + std::sin(a) * r * 0.3f, r * 0.08f, hsv(hue, 0.9f, 0.6f + 0.4f * pulse));
  }
  if (last_ == fx::CritterReaction::Purr && reaction_ > 0.0f) {
    for (int s = -1; s <= 1; s += 2) {
      for (int i = 0; i < 3; ++i) {
        const float sx = x + s * wx * (1.25f + 0.12f * i), sy = y - hy * 0.3f + i * r * 0.06f;
        line(c, sx, sy, sx + s * r * 0.08f, sy - r * 0.05f, 2.0f, hsv(0.85f, 0.4f, 0.9f));
      }
    }
  }
}
