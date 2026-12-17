// The DJ booth's shows (update 54): N2N, Rampage DJ and Santa Strip.
#include "patterns/dj/DjShows.h"

#include <cmath>

#include "fx/swarm.h"
#include "patterns/PartyInfo.h"
#include "patterns/easing.h"
#include "patterns/fastdraw.h"
#include "patterns/rampage/xmas.h"

using namespace xmas;

namespace {
float frac(float v) { return v - std::floor(v); }
// The colours the shows step through on their own, every four bars: bright
// ones only (dim yellows and greens go muddy on this screen).
constexpr float kBright[] = {0.88f, 0.55f, 0.75f, 0.02f, 0.62f, 0.95f, 0.5f, 0.82f};
float smooth01(float t) {
  t = t < 0.0f ? 0.0f : (t > 1.0f ? 1.0f : t);
  return t * t * (3.0f - 2.0f * t);
}
}  // namespace

// ------------------------------------------------------------- the base ---

void DjShow::start() {
  scene_ = 0;
  sceneTime_ = 0.0f;
  hue_ = hueTarget_ = baseHue_;
  drop_ = 0.0f;
  calm_ = 0.0f;
  djScene_ = djColour_ = calmOn_ = false;
  strobe_ = 0.0f;
  seenSet_ = false;
  startShow();
}

void DjShow::obey(int command) {
  if (command >= fx::kDjScene0 && command < fx::kDjScene0 + sceneCount()) {
    scene_ = command - fx::kDjScene0;
    sceneTime_ = 0.0f;
    djScene_ = true;  // the DJ chose: stay on it until told otherwise
    calmOn_ = false;
    sceneChanged();
  } else if (command == fx::kDjDrop) {
    drop_ = 1.0f;
    calmOn_ = false;
  } else if (command == fx::kDjStrobe) {
    strobe_ = 3.0f;
  } else if (command == fx::kDjCalm) {
    calmOn_ = true;
  } else if (command >= fx::kDjColour0 && command < fx::kDjColour0 + fx::kDjColours) {
    hueTarget_ = (command - fx::kDjColour0) / static_cast<float>(fx::kDjColours);
    djColour_ = true;
  }
}

void DjShow::draw(M5Canvas& c, const FrameInfo& frame) {
  const float dt = frame.dt;
  // The DJ's newest command, once: commands from before this show started
  // are only noted.
  if (frame.party != nullptr) {
    const PartyInfo& info = *frame.party;
    if (!seenSet_) {
      seenDj_ = info.djCount;
      seenSet_ = true;
    } else if (info.djCount != seenDj_) {
      seenDj_ = info.djCount;
      if (info.djCommand >= 0) obey(info.djCommand);
    }
  }
  sceneTime_ += dt;
  // On its own: a new scene every few bars and a new colour every four.
  if (tick_ && ticks_ > 0) {
    if (!djScene_ && ticks_ % beatsPerScene() == 0) {
      scene_ = (scene_ + 1) % sceneCount();
      sceneTime_ = 0.0f;
      sceneChanged();
    }
    if (!djColour_ && ticks_ % 16 == 0) {
      // The next bright colour that isn't the one showing.
      int i = static_cast<int>(ticks_ / 16) % 8;
      if (std::fabs(kBright[i] - hueTarget_) < 0.02f) i = (i + 1) % 8;
      hueTarget_ = kBright[i];
    }
  }
  // Ease the colour the short way round.
  float d = hueTarget_ - hue_;
  d -= std::round(d);
  hue_ += d * (1.0f - std::exp(-dt / 0.5f));
  easing::toward(calm_, calmOn_ ? 1.0f : 0.0f, dt, 0.4f);
  pulse_ *= 1.0f - 0.7f * calm_;
  drop_ = std::fmax(0.0f, drop_ - dt / 2.0f);

  drawShow(c, frame);

  const float cx = c.width() * 0.5f, cy = c.height() * 0.5f, R = cx < cy ? cx : cy;
  // The drop: a white flash, then a ring of light flying out.
  if (drop_ > 0.0f) {
    const float age = 1.0f - drop_;
    if (age < 0.12f) {
      c.fillCircle(px(cx), px(cy), px(R), white(1.0f - age / 0.12f));
    }
    for (int i = 0; i < 3; ++i) {
      const float r = R * (0.2f + 1.6f * age) - i * R * 0.08f;
      if (r > 0.0f && r < R) c.drawCircle(px(cx), px(cy), px(r), hsv(hue_ + 0.1f * i, 0.5f, drop_));
    }
  }
  // The strobe: white on and off five times a second, for three seconds.
  if (strobe_ > 0.0f) {
    strobe_ -= dt;
    if (frac(strobe_ * 5.0f) > 0.5f) c.fillCircle(px(cx), px(cy), px(R), white(0.95f));
  }
}

// ---------------------------------------------------------------- N2N ---

namespace {

// The letters as tube strokes, in a box 1 wide and 1 tall, top left at 0.
constexpr float kN[][2] = {{0.0f, 1.0f}, {0.0f, 0.0f}, {1.0f, 1.0f}, {1.0f, 0.0f}};
constexpr float kTwo[][2] = {{0.02f, 0.28f}, {0.1f, 0.1f}, {0.3f, 0.0f}, {0.6f, 0.0f}, {0.85f, 0.1f}, {0.95f, 0.3f},
                             {0.88f, 0.5f}, {0.6f, 0.7f}, {0.0f, 1.0f}, {1.0f, 1.0f}};

template <size_t N>
void tube(M5Canvas& c, const float (&pts)[N][2], float x, float y, float w, float h, float width, uint16_t outer,
          uint16_t inner, uint16_t core) {
  for (int pass = 0; pass < 3; ++pass) {
    const float wd = pass == 0 ? width * 2.4f : (pass == 1 ? width : width * 0.35f);
    const uint16_t col = pass == 0 ? outer : (pass == 1 ? inner : core);
    for (size_t i = 0; i + 1 < N; ++i) {
      fastdraw::wideLine(c, x + pts[i][0] * w, y + pts[i][1] * h, x + pts[i + 1][0] * w, y + pts[i + 1][1] * h, wd, col);
    }
  }
}

// One beat of a heartbeat trace, `d` seconds after the kick: a little dip, a
// tall spike, a deep drop, then a soft bump.
float heartbeatAt(float d) {
  if (d < -0.02f || d > 0.4f) return 0.0f;
  if (d < 0.0f) return -0.1f * (d + 0.02f) / 0.02f;
  if (d < 0.03f) return -0.1f + 1.1f * d / 0.03f;
  if (d < 0.06f) return 1.0f - 1.45f * (d - 0.03f) / 0.03f;
  if (d < 0.09f) return -0.45f + 0.45f * (d - 0.06f) / 0.03f;
  return 0.22f * std::sin(3.14159f * (d - 0.09f) / 0.31f);
}

}  // namespace

void N2NPattern::startShow() {
  baseHue_ = 0.88f;  // hot pink first
  hue_ = hueTarget_ = baseHue_;
  for (float& t : beatAt_) t = -10.0f;
  for (float& t : ringAt_) t = -10.0f;
  nextBeat_ = nextRing_ = 0;
}

void N2NPattern::drawName(M5Canvas& c, float cx, float cy, float h, float glow) {
  const float w = h * 0.62f, gap = h * 0.22f;
  const float total = 3.0f * w + 2.0f * gap;
  const float x0 = cx - total * 0.5f, y0 = cy - h * 0.5f;
  const float width = h * 0.075f;
  const uint16_t outer = hsv(hue_, 0.9f, 0.18f + 0.22f * glow);
  const uint16_t inner = hsv(hue_, 0.75f, 0.55f + 0.45f * glow);
  const uint16_t core = hsv(hue_, 0.15f, 0.7f + 0.3f * glow);
  const uint16_t outer2 = hsv(hue_ + 0.5f, 0.9f, 0.18f + 0.22f * glow);
  const uint16_t inner2 = hsv(hue_ + 0.5f, 0.75f, 0.55f + 0.45f * glow);
  const uint16_t core2 = hsv(hue_ + 0.5f, 0.15f, 0.7f + 0.3f * glow);
  tube(c, kN, x0, y0, w, h, width, outer, inner, core);
  tube(c, kTwo, x0 + w + gap, y0, w, h, width, outer2, inner2, core2);
  tube(c, kN, x0 + 2.0f * (w + gap), y0, w, h, width, outer, inner, core);
}

void N2NPattern::drawHeartbeat(M5Canvas& c, float cx, float cy, float R, float p) {
  drawName(c, cx, cy - R * 0.22f, R * 0.42f, p);
  // The trace runs across the middle; the newest beat comes in on the right
  // and travels left over two seconds.
  const float y0 = cy + R * 0.32f, amp = R * 0.26f;
  const float span = 2.0f;
  const int steps = 90;
  float lx = 0.0f, ly = 0.0f;
  for (int i = 0; i <= steps; ++i) {
    const float u = static_cast<float>(i) / steps;
    const float x = cx - R * 0.9f + u * R * 1.8f;
    const float t = time_ - (1.0f - u) * span;  // the moment this point shows
    float v = 0.0f;
    for (float b : beatAt_) v += heartbeatAt(t - b);
    const float y = y0 - amp * v;
    const float fade = smooth01(u * 4.0f) * smooth01((1.0f - u) * 12.0f + 0.2f);
    if (i > 0) {
      fastdraw::wideLine(c, lx, ly, x, y, 7.0f, hsv(hue_ + 0.5f, 0.9f, 0.25f * fade));
      fastdraw::wideLine(c, lx, ly, x, y, 3.0f, hsv(hue_ + 0.5f, 0.5f, (0.6f + 0.4f * p) * fade));
    }
    lx = x, ly = y;
  }
  // The pen: a bright dot at the right end.
  c.fillCircle(px(lx), px(ly), px(4.0f + 4.0f * p), white(0.7f + 0.3f * p));
}

void N2NPattern::drawTherapy(M5Canvas& c, float cx, float cy, float R, float p) {
  // Rings of hearts sent out on each kick, fading as they grow.
  auto heartPath = [&](float s, float lift, uint16_t col, float width) {
    float lx = 0, ly = 0;
    for (int i = 0; i <= 48; ++i) {
      const float t = kTwoPi * i / 48;
      const float hx = 16.0f * std::pow(std::sin(t), 3.0f);
      const float hy = -(13.0f * std::cos(t) - 5.0f * std::cos(2 * t) - 2.0f * std::cos(3 * t) - std::cos(4 * t));
      const float x = cx + hx * s / 17.0f, y = cy - lift + hy * s / 17.0f;
      if (i > 0) fastdraw::wideLine(c, lx, ly, x, y, width, col);
      lx = x, ly = y;
    }
  };
  for (int i = 0; i < kRings; ++i) {
    const float age = time_ - ringAt_[i];
    if (age < 0.0f || age > 2.5f) continue;
    const float s = R * (0.3f + 0.45f * age);
    if (s > R * 1.1f) continue;
    heartPath(s, R * 0.05f, hsv(hue_ + 0.04f * i, 0.8f, 0.6f * (1.0f - age / 2.5f)), 3.0f);
  }
  // The heart itself, beating.
  const float s = R * (0.36f + 0.06f * p);
  heartPath(s, R * 0.05f, hsv(hue_, 0.9f, 0.3f + 0.2f * p), 14.0f);
  heartPath(s, R * 0.05f, hsv(hue_, 0.6f, 0.75f + 0.25f * p), 5.0f);
  word(c, "DANCE", cx, cy + R * 0.5f, 0.7f * R / 233.0f, hsv(hue_ + 0.5f, 0.5f, 0.75f + 0.25f * p),
       &fonts::FreeSansBold18pt7b);
  word(c, "THERAPY", cx, cy + R * 0.7f, 0.7f * R / 233.0f, hsv(hue_ + 0.5f, 0.5f, 0.75f + 0.25f * p),
       &fonts::FreeSansBold18pt7b);
  word(c, "N2N", cx, cy, 0.7f * R / 233.0f, white(0.85f + 0.15f * p), &fonts::FreeSansBold24pt7b);
}

void N2NPattern::drawSunset(M5Canvas& c, float cx, float cy, float R, float p) {
  // A big sun sinking into stripes, a sunset over the sea for tropical house.
  const float sunR = R * (0.42f + 0.03f * p);
  const float sunY = cy + R * 0.12f;
  const int bands = 14;
  for (int b = 0; b < bands; ++b) {
    const float y0 = sunY - sunR + 2.0f * sunR * b / bands;
    const float y1 = y0 + 2.0f * sunR / bands;
    const float t = static_cast<float>(b) / bands;
    // Below the middle the stripes get thinner, as on a retro sun.
    const float keep = t < 0.5f ? 1.0f : 1.0f - (t - 0.5f) * 1.3f;
    const float yb = y0 + (y1 - y0) * keep;
    for (int y = px(y0); y < px(yb); ++y) {
      const float dy = y - sunY;
      if (std::fabs(dy) >= sunR) continue;
      const float half = std::sqrt(sunR * sunR - dy * dy);
      c.drawFastHLine(px(cx - half), y, px(2.0f * half), hsv(hue_ + 0.08f - 0.1f * t, 0.85f, 0.65f + 0.35f * p));
    }
  }
  // The horizon and its glints, flashing with the kick.
  const float hy = cy + R * 0.42f;
  fastdraw::wideLine(c, cx - R * 0.85f, hy, cx + R * 0.85f, hy, 3.0f, hsv(hue_ + 0.5f, 0.7f, 0.6f));
  for (int i = 0; i < 9; ++i) {
    const float gy = hy + R * 0.06f * (i + 1);
    const float gw = R * (0.5f - 0.04f * i) * (0.6f + 0.4f * rnd(i + ticks_ * 3));
    if (gy > cy + R * 0.92f) break;
    fastdraw::wideLine(c, cx - gw * 0.5f, gy, cx + gw * 0.5f, gy, 2.0f, hsv(hue_ + 0.05f, 0.6f, (0.25f + 0.5f * p) * (1.0f - i / 9.0f)));
  }
  // Palm trees at both sides, swaying slowly, in silhouette with a rim light.
  for (int side = -1; side <= 1; side += 2) {
    const float bx = cx + side * R * 0.62f, by = cy + R * 0.7f;
    const float sway = 0.06f * std::sin(time_ * 0.7f + side);
    const float tx = bx - side * R * 0.12f + sway * R, ty = cy - R * 0.32f;
    const uint16_t palm = hsv(hue_ + 0.5f, 0.9f, 0.45f + 0.3f * p);
    fastdraw::wedgeLine(c, bx, by, tx, ty, R * 0.035f, R * 0.02f, palm);
    for (int f = 0; f < 6; ++f) {
      const float a = -kPi * 0.5f + (f - 2.5f) * 0.55f + sway * 2.0f + 0.05f * std::sin(time_ * 1.3f + f);
      const float len = R * (0.24f + 0.04f * (f % 2));
      const float ex = tx + len * std::cos(a) * 1.2f, ey = ty + len * std::sin(a) + len * 0.45f;
      const float mx = tx + len * 0.6f * std::cos(a), my = ty + len * 0.6f * std::sin(a) - len * 0.05f;
      fastdraw::wedgeLine(c, tx, ty, mx, my, R * 0.03f, R * 0.022f, palm);
      fastdraw::wedgeLine(c, mx, my, ex, ey, R * 0.022f, R * 0.004f, palm);
    }
  }
  drawName(c, cx, cy - R * 0.62f, R * 0.2f, p);
}

void N2NPattern::drawTunnel(M5Canvas& c, float cx, float cy, float R, float p) {
  // Neon frames fly out of the middle, one per kick, turning steadily.
  for (int i = 0; i < kRings; ++i) {
    const float age = time_ - ringAt_[i];
    if (age < 0.0f || age > 3.0f) continue;
    const float s = R * 0.12f * std::exp(age * 1.1f);
    if (s > R * 1.5f) continue;
    const float turn = time_ * 0.35f + i * 0.2f;
    const float bright = smooth01((3.0f - age) / 1.0f) * smooth01(age * 3.0f);
    float lx = 0, ly = 0;
    for (int k = 0; k <= 4; ++k) {
      const float a = turn + kTwoPi * k / 4;
      const float x = cx + s * std::cos(a), y = cy + s * std::sin(a);
      if (k > 0) {
        fastdraw::wideLine(c, lx, ly, x, y, 8.0f, hsv(hue_ + 0.07f * i, 0.9f, 0.25f * bright));
        fastdraw::wideLine(c, lx, ly, x, y, 3.0f, hsv(hue_ + 0.07f * i, 0.5f, 0.9f * bright));
      }
      lx = x, ly = y;
    }
  }
  drawName(c, cx, cy, R * (0.2f + 0.03f * p), p);
}

void N2NPattern::drawShow(M5Canvas& c, const FrameInfo& frame) {
  (void)frame;
  if (tick_) {
    beatAt_[nextBeat_] = time_;
    nextBeat_ = (nextBeat_ + 1) % kBeats;
    ringAt_[nextRing_] = time_;
    nextRing_ = (nextRing_ + 1) % kRings;
  }
  c.fillScreen(TFT_BLACK);
  const float cx = c.width() * 0.5f, cy = c.height() * 0.5f, R = cx < cy ? cx : cy;
  const float p = pulse_;
  switch (scene_) {
    case 0: drawHeartbeat(c, cx, cy, R, p); break;
    case 1: drawTherapy(c, cx, cy, R, p); break;
    case 2: drawSunset(c, cx, cy, R, p); break;
    default: drawTunnel(c, cx, cy, R, p); break;
  }
}

// --------------------------------------------------------- Rampage DJ ---

void RampageDjPattern::drawSleigh(M5Canvas& c, float cx, float cy, float R, float p) {
  // Stars that twinkle on the kick.
  for (int i = 0; i < 40; ++i) {
    const float a = rnd(i * 2) * kTwoPi, r = R * 0.95f * std::sqrt(rnd(i * 2 + 1));
    const bool lit = (i + ticks_) % 5 == 0;
    c.fillCircle(px(cx + r * std::cos(a)), px(cy + r * std::sin(a)), lit ? 2 : 1, white(lit ? 0.4f + 0.6f * p : 0.3f));
  }
  // The moon.
  const float mx = cx + R * 0.18f, my = cy - R * 0.12f, mr = R * 0.42f;
  c.fillCircle(px(mx), px(my), px(mr + 6), hsv(0.13f, 0.4f, 0.15f + 0.1f * p));
  c.fillCircle(px(mx), px(my), px(mr), hsv(0.13f, 0.25f, 0.85f));
  c.fillCircle(px(mx - mr * 0.3f), px(my - mr * 0.2f), px(mr * 0.15f), hsv(0.13f, 0.25f, 0.7f));
  c.fillCircle(px(mx + mr * 0.25f), px(my + mr * 0.3f), px(mr * 0.1f), hsv(0.13f, 0.25f, 0.72f));
  // The sleigh and three reindeer cross every eight seconds, at a steady
  // pace, in silhouette; their legs gallop on the beat.
  const float t = frac(time_ / 8.0f);
  const float sx = cx - R * 1.6f + t * R * 3.2f, sy = cy - R * 0.05f + R * 0.12f * std::sin(t * kPi * 2.0f);
  const uint16_t ink = TFT_BLACK;
  const uint16_t rim = hsv(hue_, 0.7f, 0.5f + 0.5f * p);
  const float gallop = (ticks_ % 2 == 0 ? 1.0f : -1.0f) * p;
  for (int d = 0; d < 3; ++d) {
    const float dx = sx + R * (0.32f + 0.26f * d), dy = sy - R * 0.06f * d;
    c.fillEllipse(px(dx), px(dy), px(R * 0.1f), px(R * 0.045f), ink);
    c.drawEllipse(px(dx), px(dy), px(R * 0.1f), px(R * 0.045f), rim);
    for (int l = 0; l < 2; ++l) {
      const float lx = dx + R * (l == 0 ? -0.06f : 0.06f);
      fastdraw::wideLine(c, lx, dy, lx + R * 0.04f * gallop * (l == 0 ? 1 : -1), dy + R * 0.09f, 3.0f, rim);
    }
    const float hx = dx + R * 0.12f, hy = dy - R * 0.06f;
    fastdraw::wideLine(c, dx + R * 0.07f, dy, hx, hy, 5.0f, rim);
    c.fillCircle(px(hx), px(hy), px(R * 0.03f), ink);
    c.drawCircle(px(hx), px(hy), px(R * 0.03f), rim);
    fastdraw::wideLine(c, hx, hy - R * 0.02f, hx - R * 0.03f, hy - R * 0.09f, 2.0f, rim);
    fastdraw::wideLine(c, hx, hy - R * 0.02f, hx + R * 0.02f, hy - R * 0.08f, 2.0f, rim);
    if (d == 2) c.fillCircle(px(hx + R * 0.03f), px(hy), px(R * 0.015f + 2.0f * p), red(1.0f));  // the red nose
  }
  // The sleigh.
  c.fillRoundRect(px(sx - R * 0.14f), px(sy - R * 0.08f), px(R * 0.28f), px(R * 0.1f), px(R * 0.03f), ink);
  c.drawRoundRect(px(sx - R * 0.14f), px(sy - R * 0.08f), px(R * 0.28f), px(R * 0.1f), px(R * 0.03f), rim);
  fastdraw::wideLine(c, sx - R * 0.16f, sy + R * 0.05f, sx + R * 0.18f, sy + R * 0.05f, 3.0f, rim);
  fastdraw::wideLine(c, sx + R * 0.14f, sy - R * 0.02f, sx + R * 0.3f, sy - R * 0.06f, 2.0f, rim);
  c.fillCircle(px(sx - R * 0.04f), px(sy - R * 0.12f), px(R * 0.045f), ink);
  c.drawCircle(px(sx - R * 0.04f), px(sy - R * 0.12f), px(R * 0.045f), rim);
}

void RampageDjPattern::drawHoHoHo(M5Canvas& c, float cx, float cy, float R, float p) {
  const int b = static_cast<int>(ticks_ % 4);
  const float s = R / 233.0f;
  for (int i = 0; i < 3; ++i) {
    const bool on = b == 3 || b == i;
    const float y = cy + (i - 1) * R * 0.42f;
    const uint16_t col = i == 1 ? green(1.0f) : red(1.0f);
    loudWord(c, "HO", cx + (i - 1) * R * 0.12f, y - (on ? R * 0.06f * p : 0.0f), s * (on ? 1.4f + 0.3f * p : 1.1f),
             on ? white() : col, on ? col : TFT_BLACK);
  }
  // Sparkles round the rim on the kick.
  for (int i = 0; i < 16; ++i) {
    const float a = kTwoPi * i / 16 + time_ * 0.2f;
    snowflake(c, cx + R * 0.86f * std::cos(a), cy + R * 0.86f * std::sin(a), R * (0.03f + 0.03f * p), a,
              gold(0.4f + 0.6f * p), 1.5f);
  }
}

void RampageDjPattern::drawCane(M5Canvas& c, float cx, float cy, float R, float p) {
  // A candy cane spiral that turns at a steady pace; the kick brightens it.
  const int rings = 24, stripes = 12;
  const float turn = time_ * 0.6f;
  for (int r = rings - 1; r >= 0; --r) {
    const float r0 = R * 0.95f * r / rings, r1 = R * 0.95f * (r + 1) / rings;
    const float twist = r * 0.12f;
    for (int s = 0; s < stripes; ++s) {
      const bool redStripe = s % 2 == 0;
      const uint16_t col = redStripe ? red(0.6f + 0.4f * p) : white(0.55f + 0.4f * p);
      for (int q = 0; q < 4; ++q) {  // each stripe in four pieces, so the edge stays round
        const float a0 = turn + twist + kTwoPi * (s + q * 0.25f) / stripes, a1 = a0 + kTwoPi * 0.25f / stripes + 0.004f;
        sector(c, cx, cy, r0, r1 + 1.0f, a0, a1, col);
      }
    }
  }
  c.fillCircle(px(cx), px(cy), px(R * (0.12f + 0.04f * p)), white(0.95f));
  c.fillCircle(px(cx), px(cy), px(R * (0.07f + 0.03f * p)), hsv(hue_, 0.8f, 0.9f));
}

void RampageDjPattern::drawStorm(M5Canvas& c, float cx, float cy, float R, float p) {
  snow(c, 50, time_, 30.0f, 0.5f, 0.9f);
  // A burst of flakes out from the middle on each kick.
  const float age = sinceTick_;
  for (int i = 0; i < 18; ++i) {
    const float a = kTwoPi * i / 18 + ticks_ * 0.37f;
    const float r = R * (0.1f + 1.4f * age);
    if (r > R * 0.95f) continue;
    snowflake(c, cx + r * std::cos(a), cy + r * std::sin(a), R * 0.05f, a + time_, hsv(hue_ + 0.5f, 0.35f, 1.0f - age), 2.0f);
  }
  snowflake(c, cx, cy, R * (0.22f + 0.08f * p), time_ * 0.4f, hsv(hue_ + 0.5f, 0.3f, 0.7f + 0.3f * p), 4.0f);
}

void RampageDjPattern::drawPresents(M5Canvas& c, float cx, float cy, float R, float p) {
  const int lead = static_cast<int>(ticks_ % 3);
  for (int i = 0; i < 3; ++i) {
    const float x = cx + (i - 1) * R * 0.52f;
    const bool hop = i == lead;
    const float y = cy + R * 0.15f - (hop ? R * 0.15f * p : 0.0f);
    const uint16_t box = i == 1 ? green(0.9f) : red(0.9f);
    present(c, x, y, R * 0.38f, R * 0.36f, box, gold(0.8f + 0.2f * p), hop ? R * 0.25f * p : 0.0f);
    if (hop && p > 0.3f) {
      for (int k = 0; k < 6; ++k) {
        const float a = -kPi * 0.5f + (k - 2.5f) * 0.3f;
        const float rr = R * (0.2f + 0.25f * (1.0f - p));
        c.fillCircle(px(x + rr * std::cos(a)), px(y - R * 0.2f + rr * std::sin(a)), 4, hsv(hue_ + 0.15f * k, 0.7f, p));
      }
    }
  }
}

void RampageDjPattern::drawSign(M5Canvas& c, float cx, float cy, float R, float p) {
  // A string of bulbs round the rim, chasing a step per kick.
  const int bulbs = 28;
  for (int i = 0; i < bulbs; ++i) {
    const float a = kTwoPi * i / bulbs;
    const bool lit = (i + ticks_) % 3 == 0;
    const float hue = (i % 4) * 0.25f + hue_;
    c.fillCircle(px(cx + R * 0.88f * std::cos(a)), px(cy + R * 0.88f * std::sin(a)), px(R * 0.035f),
                 hsv(hue, 0.85f, lit ? 0.5f + 0.5f * p : 0.18f));
  }
  const float s = R / 233.0f;
  loudWord(c, "SANTA", cx, cy - R * 0.2f, s * (1.15f + 0.1f * p), red(1.0f), white(0.15f + 0.3f * p));
  loudWord(c, "RAMPAGE", cx, cy + R * 0.2f, s * (0.85f + 0.08f * p), green(1.0f), white(0.15f + 0.3f * p));
}

void RampageDjPattern::drawShow(M5Canvas& c, const FrameInfo& frame) {
  (void)frame;
  c.fillScreen(TFT_BLACK);
  const float cx = c.width() * 0.5f, cy = c.height() * 0.5f, R = cx < cy ? cx : cy;
  const float p = pulse_;
  switch (scene_) {
    case 0: drawSleigh(c, cx, cy, R, p); break;
    case 1: drawHoHoHo(c, cx, cy, R, p); break;
    case 2: drawCane(c, cx, cy, R, p); break;
    case 3: drawStorm(c, cx, cy, R, p); break;
    case 4: drawPresents(c, cx, cy, R, p); break;
    default: drawSign(c, cx, cy, R, p); break;
  }
}

// -------------------------------------------------------- Santa Strip ---

void SantaStripPattern::startShow() {
  baseHue_ = 0.9f;
  hue_ = hueTarget_ = baseHue_;
  sway_ = 0.0f;
  toss_ = 1.0f;
}

void SantaStripPattern::sceneChanged() { toss_ = scene_ == 0 ? 1.0f : 0.0f; }

void SantaStripPattern::drawSanta(M5Canvas& c, float cx, float cy, float k, float p) {
  const int stage = scene_;  // 0 dressed, 1 hat off, 2 coat off, 3 trousers off, 4 naughty, 5 finale
  const bool hat = stage < 1, coat = stage < 2, trousers = stage < 3;
  const float bounce = -k * 0.04f * p;
  const float hipX = cx + k * 0.12f * sway_;
  const float bodyY = cy + k * 0.12f + bounce;
  const float headX = cx - k * 0.03f * sway_;
  const float headY = cy - k * 0.36f + bounce;
  const uint16_t skin = hsv(0.06f, 0.42f, 0.95f);
  const uint16_t skinDark = hsv(0.05f, 0.5f, 0.7f);
  const uint16_t suit = red(1.0f);
  const uint16_t fur = white(0.95f);
  const bool leftKnee = ticks_ % 2 == 0;

  // Legs: trousers and boots, or bare legs with stripy socks.
  for (int side = -1; side <= 1; side += 2) {
    const bool lifted = (side < 0) == leftKnee;
    const float hx = hipX + side * k * 0.13f, hy = bodyY + k * 0.22f;
    const float lift = lifted ? p : 0.0f;
    const float kx = hx + side * k * (0.06f + 0.1f * lift), ky = hy + k * (0.24f - 0.14f * lift);
    const float fx = hx + side * k * 0.08f, fy = hy + k * (0.5f - 0.2f * lift);
    const uint16_t leg = trousers ? suit : skin;
    fastdraw::wideLine(c, hx, hy, kx, ky, k * (trousers ? 0.14f : 0.11f), leg);
    fastdraw::wideLine(c, kx, ky, fx, fy, k * (trousers ? 0.13f : 0.1f), leg);
    if (!trousers) {
      // Stripy knee socks.
      for (int s = 0; s < 4; ++s) {
        const float t0 = 0.35f + 0.16f * s, t1 = t0 + 0.08f;
        fastdraw::wideLine(c, kx + (fx - kx) * t0, ky + (fy - ky) * t0, kx + (fx - kx) * t1, ky + (fy - ky) * t1,
                           k * 0.11f, s % 2 ? fur : suit);
      }
    }
    c.fillRoundRect(px(fx - k * 0.09f + side * k * 0.03f), px(fy - k * 0.04f), px(k * 0.2f), px(k * 0.1f),
                    px(k * 0.04f), trousers ? white(0.12f) : suit);
  }

  // Arms: one hand on the pole, the other waving with the beat.
  for (int side = -1; side <= 1; side += 2) {
    const float sx = hipX + side * k * 0.26f, sy = bodyY - k * 0.22f;
    float hx, hy;
    if (side < 0) {
      hx = cx - k * 0.02f, hy = sy - k * 0.18f;  // holding the pole
    } else {
      const float up = ticks_ % 2 == 0 ? 1.0f : 0.4f;
      hx = sx + k * (0.3f - 0.1f * up), hy = sy - k * (0.45f * up) + bounce;
    }
    const float ex = (sx + hx) * 0.5f + side * k * 0.1f, ey = (sy + hy) * 0.5f + k * 0.06f;
    const uint16_t sleeve = coat ? suit : skin;
    fastdraw::wideLine(c, sx, sy, ex, ey, k * 0.12f, sleeve);
    fastdraw::wideLine(c, ex, ey, hx, hy, k * 0.1f, sleeve);
    c.fillCircle(px(hx), px(hy), px(k * 0.07f), coat ? fur : skin);
  }

  // The body.
  if (coat) {
    c.fillEllipse(px(hipX), px(bodyY), px(k * 0.33f), px(k * 0.3f), suit);
    c.fillRect(px(hipX - k * 0.04f), px(bodyY - k * 0.3f), px(k * 0.08f), px(k * 0.56f), fur);
    c.fillRect(px(hipX - k * 0.32f), px(bodyY + k * 0.02f), px(k * 0.64f), px(k * 0.09f), white(0.08f));
    c.drawRect(px(hipX - k * 0.07f), px(bodyY + k * 0.01f), px(k * 0.14f), px(k * 0.11f), gold(0.6f + 0.4f * p));
  } else {
    // A round belly, chest hair, a belly button, and braces (or not).
    c.fillEllipse(px(hipX), px(bodyY), px(k * 0.31f), px(k * 0.29f), skin);
    c.fillEllipse(px(hipX + k * 0.05f), px(bodyY + k * 0.06f), px(k * 0.2f), px(k * 0.16f), hsv(0.06f, 0.38f, 1.0f));
    for (int i = 0; i < 14; ++i) {
      const float hx = hipX + k * (rnd(i * 3) - 0.5f) * 0.3f, hy = bodyY - k * (0.06f + 0.16f * rnd(i * 3 + 1));
      c.drawCircle(px(hx), px(hy), 2, skinDark);
    }
    c.fillCircle(px(hipX + k * 0.02f), px(bodyY + k * 0.1f), px(k * 0.018f), skinDark);
    if (stage < 4) {
      for (int side = -1; side <= 1; side += 2) {
        fastdraw::wideLine(c, hipX + side * k * 0.2f, bodyY - k * 0.26f, hipX + side * k * 0.17f, bodyY + k * 0.2f,
                           k * 0.04f, gold(0.8f));
      }
    }
  }
  if (!trousers) {
    // Heart boxers.
    c.fillRoundRect(px(hipX - k * 0.3f), px(bodyY + k * 0.14f), px(k * 0.6f), px(k * 0.18f), px(k * 0.05f), suit);
    for (int i = 0; i < 5; ++i) {
      heart(c, hipX - k * 0.22f + k * 0.11f * i, bodyY + k * 0.22f + (i % 2) * k * 0.04f, k * 0.06f, fur);
    }
    if (stage >= 4) {
      // The NAUGHTY bar, flashing on the kick.
      const uint16_t bar = p > 0.3f ? white(1.0f) : TFT_BLACK;
      c.fillRect(px(hipX - k * 0.36f), px(bodyY + k * 0.12f), px(k * 0.72f), px(k * 0.13f), bar);
      word(c, "NAUGHTY", hipX, bodyY + k * 0.185f, 0.42f * k / 140.0f, p > 0.3f ? red(1.0f) : white(1.0f),
           &fonts::FreeSansBold12pt7b);
    }
  }

  // The head: face, beard, a wink on every other beat, and the hat or a
  // bald patch.
  c.fillCircle(px(headX), px(headY), px(k * 0.15f), skin);
  c.fillEllipse(px(headX), px(headY + k * 0.13f), px(k * 0.19f), px(k * 0.15f), fur);
  c.fillEllipse(px(headX), px(headY + k * 0.055f), px(k * 0.1f), px(k * 0.035f), white(1.0f));
  c.fillCircle(px(headX), px(headY + k * 0.02f), px(k * 0.03f), hsv(0.99f, 0.7f, 0.9f));
  const bool wink = ticks_ % 2 == 1 && p > 0.3f;
  c.fillCircle(px(headX - k * 0.06f), px(headY - k * 0.03f), px(k * 0.02f), TFT_BLACK);
  if (wink) {
    fastdraw::wideLine(c, headX + k * 0.03f, headY - k * 0.03f, headX + k * 0.09f, headY - k * 0.03f, 3.0f, TFT_BLACK);
  } else {
    c.fillCircle(px(headX + k * 0.06f), px(headY - k * 0.03f), px(k * 0.02f), TFT_BLACK);
  }
  // Eyebrows that waggle on the kick.
  fastdraw::wideLine(c, headX - k * 0.1f, headY - k * (0.08f + 0.03f * p), headX - k * 0.02f, headY - k * (0.09f + 0.03f * p),
                     3.0f, fur);
  fastdraw::wideLine(c, headX + k * 0.02f, headY - k * (0.09f + 0.03f * p), headX + k * 0.1f, headY - k * (0.08f + 0.03f * p),
                     3.0f, fur);
  if (hat) {
    const float brimY = headY - k * 0.1f;
    const float tipX = headX + k * (0.2f + 0.15f * sway_), tipY = brimY - k * 0.28f;
    c.fillTriangle(px(headX - k * 0.16f), px(brimY), px(headX + k * 0.16f), px(brimY), px(tipX), px(tipY), suit);
    c.fillRoundRect(px(headX - k * 0.19f), px(brimY - k * 0.05f), px(k * 0.38f), px(k * 0.09f), px(k * 0.04f), fur);
    c.fillCircle(px(tipX), px(tipY), px(k * 0.06f), fur);
  } else {
    // Fluffy hair round the sides, shiny on top.
    c.fillCircle(px(headX - k * 0.14f), px(headY - k * 0.04f), px(k * 0.06f), fur);
    c.fillCircle(px(headX + k * 0.14f), px(headY - k * 0.04f), px(k * 0.06f), fur);
    c.fillCircle(px(headX - k * 0.04f), px(headY - k * 0.1f), px(k * 0.025f), white(0.9f * p + 0.1f));
  }
}

void SantaStripPattern::drawShow(M5Canvas& c, const FrameInfo& frame) {
  const float dt = frame.dt;
  c.fillScreen(TFT_BLACK);
  const float cx = c.width() * 0.5f, cy = c.height() * 0.5f, R = cx < cy ? cx : cy;
  const float p = pulse_;
  // Hips sway one way per beat, in time with the music.
  const bool music = sinceBeat_ < 2.0f;
  const float phase = music ? (static_cast<float>(ticks_ % 2) + beat_.phase()) * 0.5f : time_ * 0.8f;
  const float target = std::sin(kTwoPi * phase);
  sway_ += (target - sway_) * (1.0f - std::exp(-dt / 0.06f));
  toss_ = std::fmin(1.0f, toss_ + dt / 1.2f);

  // Club lights: soft beams from the top, in the show's colour, flicking
  // across on the beat.
  for (int i = 0; i < 4; ++i) {
    const float a = kPi * 0.5f + (i - 1.5f) * 0.35f + 0.15f * std::sin(time_ * 0.5f + i);
    const float x1 = cx + R * 1.2f * std::cos(a), y1 = cy - R + R * 2.0f * std::sin(a);
    fastdraw::wedgeLine(c, cx + (i - 1.5f) * R * 0.2f, cy - R, x1, y1, 2.0f, R * 0.18f,
                        hsv(hue_ + 0.12f * i, 0.8f, 0.08f + 0.12f * p * ((i + ticks_) % 2)));
  }
  // The stage and the pole.
  c.fillEllipse(px(cx), px(cy + R * 0.66f), px(R * 0.55f), px(R * 0.08f), hsv(hue_, 0.7f, 0.15f + 0.25f * p));
  fastdraw::wideLine(c, cx - R * 0.12f, cy - R, cx - R * 0.12f, cy + R * 0.66f, R * 0.035f, gold(0.75f));
  fastdraw::wideLine(c, cx - R * 0.125f, cy - R, cx - R * 0.125f, cy + R * 0.66f, 2.0f, white(0.6f + 0.4f * p));

  drawSanta(c, cx + R * 0.04f, cy, R * 0.8f, p);

  // The last piece off, flying away.
  if (toss_ < 1.0f && scene_ >= 1 && scene_ <= 3) {
    const float t = toss_;
    const float fromY = scene_ == 1 ? -0.45f : (scene_ == 2 ? 0.0f : 0.35f);  // hat, coat, trousers
    const float x = cx + R * (0.15f + 0.8f * t), y = cy + R * fromY - R * 0.6f * t + R * 1.2f * t * t;
    const float spin = t * 9.0f;
    const uint16_t suit = red(1.0f - 0.5f * t);
    if (scene_ == 1) {
      c.fillTriangle(px(x - 18 * std::cos(spin)), px(y - 18 * std::sin(spin)), px(x + 18 * std::cos(spin)),
                     px(y + 18 * std::sin(spin)), px(x + 30 * std::sin(spin)), px(y - 30 * std::cos(spin)), suit);
    } else {
      c.fillEllipse(px(x), px(y), px(R * 0.14f), px(R * 0.09f), suit);
      c.fillRect(px(x - R * 0.14f), px(y - 3), px(R * 0.28f), 6, white(0.8f));
    }
  }
  // The finale: candy canes and hearts raining, and the words.
  if (scene_ >= 4) {
    for (int i = 0; i < 14; ++i) {
      const float fall = std::fmod(rnd(i) * 2.0f * R + time_ * R * (0.4f + 0.3f * rnd(i + 9)), 2.0f * R);
      const float x = cx + (rnd(i * 5) - 0.5f) * 1.8f * R, y = cy - R + fall;
      if (i % 2) {
        fastdraw::wideLine(c, x, y, x, y + R * 0.1f, 5.0f, white(0.9f));
        fastdraw::wideLine(c, x, y, x + R * 0.04f, y - R * 0.02f, 5.0f, red(1.0f));
      } else {
        heart(c, x, y, R * 0.06f, hsv(0.95f, 0.8f, 0.7f));
      }
    }
    if (scene_ == 5) {
      loudWord(c, "HO HO HOT", cx, cy - R * 0.72f, (0.6f + 0.12f * p) * R / 233.0f, red(1.0f), white(0.2f + 0.6f * p),
               &fonts::FreeSansBold18pt7b);
    }
  }
}
