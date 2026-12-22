#include "patterns/BrushTeethPattern.h"

#include <cmath>
#include <cstdio>

#include "app/Buzz.h"
#include "app/Sound.h"
#include "os/AppKit.h"
#include "patterns/fastdraw.h"
#include "platform/Platform.h"

namespace {

constexpr float kPi = 3.14159265f;
constexpr const char* kStarsKey = "brushStars";
// Each corner's colour: top left, top right, bottom right, bottom left.
constexpr float kZoneHue[fx::kBrushZones] = {0.55f, 0.83f, 0.08f, 0.33f};

float clamp01(float v) { return v < 0.0f ? 0.0f : (v > 1.0f ? 1.0f : v); }

uint32_t hash(uint32_t x) {
  x ^= x >> 16;
  x *= 0x7feb352dU;
  x ^= x >> 15;
  x *= 0x846ca68bU;
  x ^= x >> 16;
  return x;
}

// Which corner a tooth is in: row 0 top, 1 bottom; i 0 to 7 left to right.
int zoneOf(int row, int i) {
  if (row == 0) return i < 4 ? 0 : 1;
  return i < 4 ? 3 : 2;
}

// Where tooth i (0 to 7, left to right) of a row (0 top) sits, as drawMouth
// draws it.
void toothAt(float cx, float cy, float R, int row, int i, float* x, float* y) {
  const float mx = cx, my = cy + R * 0.3f, w = R * 0.62f, h = R * 0.36f;
  const float t = (i + 0.5f) / 8.0f * 2.0f - 1.0f;
  const float curve = 1.0f - t * t;
  *x = mx + t * w * 0.8f;
  *y = row == 0 ? my - h * (0.42f + 0.3f * curve) : my + h * (0.42f + 0.3f * curve);
}

}  // namespace

void BrushTeethPattern::begin(int width, int height) {
  (void)width;
  (void)height;
  timer_.reset();
  shake_.reset();
  time_ = 0.0f;
  doneT_ = 0.0f;
  zoneFlash_ = 0.0f;
  tuneGap_ = 0.0f;
  popped_ = 0;
  pops_ = 0;
  for (float& t : popT_) t = 9.0f;
  wasDown_ = true;
  if (stars_ < 0) stars_ = platform::loadSetting(kStarsKey, 0);
}

void BrushTeethPattern::drawStar(M5Canvas& c, float x, float y, float r, uint16_t colour) const {
  for (int k = 0; k < 5; ++k) {
    const float a = -kPi * 0.5f + k * 2.0f * kPi / 5.0f;
    fastdraw::wedgeLine(c, x, y, x + std::cos(a) * r, y + std::sin(a) * r, r * 0.38f, 1.0f, colour);
  }
  fastdraw::circle(c, x, y, r * 0.38f, colour);
}

void BrushTeethPattern::drawBrush(M5Canvas& c, float x, float y, float len, float angle, bool flip) const {
  // A toothbrush: handle from (x, y) along `angle`, head at the far end with
  // white bristles and a blob of mint paste.
  const float ca = std::cos(angle), sa = std::sin(angle);
  const float hx = x + ca * len, hy = y + sa * len;
  fastdraw::wideLine(c, x, y, hx, hy, len * 0.14f, os::hsv(0.55f, 0.75f, 0.95f));
  fastdraw::wideLine(c, x + ca * len * 0.15f, y + sa * len * 0.15f, x + ca * len * 0.5f, y + sa * len * 0.5f,
                     len * 0.06f, os::hsv(0.55f, 0.3f, 1.0f));
  // Bristles stick out on the -normal side.
  const float nx = flip ? -sa : sa, ny = flip ? ca : -ca;
  for (int k = 0; k < 4; ++k) {
    const float t = 0.72f + k * 0.08f;
    const float bx = x + ca * len * t, by = y + sa * len * t;
    fastdraw::wideLine(c, bx, by, bx + nx * len * 0.16f, by + ny * len * 0.16f, len * 0.06f, TFT_WHITE);
  }
  const float px = x + ca * len * 0.84f + nx * len * 0.22f, py = y + sa * len * 0.84f + ny * len * 0.22f;
  fastdraw::circle(c, px, py, len * 0.08f, os::hsv(0.45f, 0.35f, 1.0f));
  fastdraw::circle(c, px + ca * len * 0.08f, py + sa * len * 0.08f, len * 0.06f, os::hsv(0.97f, 0.25f, 1.0f));
}

void BrushTeethPattern::drawMoth(M5Canvas& c, float x, float y, float r, bool brushing) const {
  // Dusty, drawn small and simple: amber fluff, soft wings, big kind eyes, a
  // wide smile with shiny teeth, and its own toothbrush.
  const float flap = std::sin(time_ * 3.0f) * 0.08f;
  const uint16_t wing = os::hsv(0.09f, 0.45f, 0.75f), wingDot = os::hsv(0.6f, 0.5f, 0.95f);
  for (int s = -1; s <= 1; s += 2) {
    const float wx = x + s * r * (1.05f + flap), wy = y - r * 0.25f;
    c.fillEllipse(static_cast<int>(wx), static_cast<int>(wy), static_cast<int>(r * 0.62f), static_cast<int>(r * 0.48f),
                  wing);
    fastdraw::circle(c, wx + s * r * 0.12f, wy - r * 0.05f, r * 0.16f, wingDot);
  }
  // Antennae.
  for (int s = -1; s <= 1; s += 2) {
    fastdraw::wideLine(c, x + s * r * 0.3f, y - r * 0.8f, x + s * r * 0.55f, y - r * 1.25f, r * 0.07f,
                       os::hsv(0.08f, 0.5f, 0.7f));
    fastdraw::circle(c, x + s * r * 0.57f, y - r * 1.28f, r * 0.11f, os::hsv(0.1f, 0.5f, 0.95f));
  }
  // Fluffy body: a ring of tufts round a round middle.
  for (int k = 0; k < 12; ++k) {
    const float a = k * kPi / 6.0f;
    fastdraw::circle(c, x + std::cos(a) * r * 0.8f, y + std::sin(a) * r * 0.8f, r * 0.3f, os::hsv(0.08f, 0.55f, 0.82f));
  }
  fastdraw::circle(c, x, y, r * 0.88f, os::hsv(0.09f, 0.5f, 0.95f));
  fastdraw::circle(c, x - r * 0.2f, y - r * 0.3f, r * 0.35f, os::hsv(0.1f, 0.35f, 1.0f));  // soft light
  // Eyes: matching, with highlights; a happy squint while brushing hard.
  for (int s = -1; s <= 1; s += 2) {
    const float ex = x + s * r * 0.33f, ey = y - r * 0.18f;
    if (brushing && std::fmod(time_, 1.6f) < 0.8f) {
      c.drawArc(static_cast<int>(ex), static_cast<int>(ey + r * 0.06f), static_cast<int>(r * 0.17f),
                static_cast<int>(r * 0.17f) - 3, 200, 340, TFT_BLACK);
    } else {
      fastdraw::circle(c, ex, ey, r * 0.21f, TFT_WHITE);
      fastdraw::circle(c, ex, ey + r * 0.03f, r * 0.14f, os::hsv(0.6f, 0.6f, 0.25f));
      fastdraw::circle(c, ex - r * 0.05f, ey - r * 0.04f, r * 0.05f + 0.5f, TFT_WHITE);
    }
  }
  // A wide smile showing clean teeth.
  const float my = y + r * 0.32f;
  c.fillEllipse(static_cast<int>(x), static_cast<int>(my), static_cast<int>(r * 0.36f), static_cast<int>(r * 0.2f),
                os::hsv(0.98f, 0.6f, 0.45f));
  c.fillRect(static_cast<int>(x - r * 0.3f), static_cast<int>(my - r * 0.2f), static_cast<int>(r * 0.6f),
             static_cast<int>(r * 0.1f), TFT_WHITE);
  // Its toothbrush, scrubbing side to side (faster when the child brushes).
  const float rate = brushing ? 14.0f : 5.0f;
  const float side = std::sin(time_ * rate) * r * 0.18f;
  drawBrush(c, x + r * 1.15f + side, my + r * 0.55f, r * 1.05f, kPi + 0.45f);
  // Foam bubbles round the mouth while brushing.
  const float foam = timer_.started() && !timer_.done() ? 0.25f + 0.75f * timer_.scrub() : 0.0f;
  const int n = static_cast<int>(foam * 9.0f);
  for (int k = 0; k < n; ++k) {
    const uint32_t h = hash(static_cast<uint32_t>(k) * 977u + 5u);
    const float a = kPi * (0.1f + 0.8f * ((h & 255) / 255.0f));
    const float wob = std::sin(time_ * 3.0f + k) * r * 0.04f;
    const float bx = x + std::cos(a) * r * 0.48f + wob, by = my + std::sin(a) * r * 0.25f + r * 0.05f;
    const float br = r * (0.06f + 0.05f * ((h >> 8) & 3) / 3.0f);
    fastdraw::circle(c, bx, by, br, os::hsv(0.5f, 0.12f, 1.0f));
  }
}

void BrushTeethPattern::drawMouth(M5Canvas& c, float cx, float cy, float R) const {
  // A big open mouth seen from the front: lips, two rows of eight teeth on
  // arcs. The corner to brush now glows in its colour.
  const float mx = cx, my = cy + R * 0.3f;
  const float w = R * 0.62f, h = R * 0.36f;
  c.fillEllipse(static_cast<int>(mx), static_cast<int>(my), static_cast<int>(w + R * 0.05f),
                static_cast<int>(h + R * 0.05f), os::hsv(0.97f, 0.55f, 0.85f));  // lips
  c.fillEllipse(static_cast<int>(mx), static_cast<int>(my), static_cast<int>(w), static_cast<int>(h),
                os::hsv(0.98f, 0.65f, 0.3f));  // inside
  c.fillEllipse(static_cast<int>(mx), static_cast<int>(my + h * 0.35f), static_cast<int>(w * 0.45f),
                static_cast<int>(h * 0.35f), os::hsv(0.97f, 0.45f, 0.75f));  // tongue
  const int zone = timer_.started() ? timer_.zone() : -1;
  const float beat = 0.5f + 0.5f * std::sin(time_ * 4.0f);
  for (int row = 0; row < 2; ++row) {
    for (int i = 0; i < 8; ++i) {
      const float t = (i + 0.5f) / 8.0f * 2.0f - 1.0f;  // -1 to 1 across
      const float tx = mx + t * w * 0.8f;
      const float curve = (1.0f - t * t);
      const float ty = row == 0 ? my - h * (0.42f + 0.3f * curve) : my + h * (0.42f + 0.3f * curve);
      const float tw = R * 0.1f * (0.75f + 0.25f * curve), th = R * 0.12f * (0.8f + 0.2f * curve);
      const int z = zoneOf(row, i);
      const float clean = timer_.clean(z);
      const bool now = z == zone && !timer_.done();
      // Teeth start a soft cream and turn bright white as they're brushed.
      const uint16_t col = os::hsv(0.12f, 0.25f * (1.0f - clean), 0.75f + 0.25f * clean);
      if (now) {
        // The corner to brush: its teeth glow in the corner's colour.
        const float g = R * (0.025f + 0.01f * beat + 0.02f * zoneFlash_);
        c.fillRoundRect(static_cast<int>(tx - tw * 0.5f - g), static_cast<int>(ty - th * 0.5f - g),
                        static_cast<int>(tw + 2.0f * g), static_cast<int>(th + 2.0f * g), static_cast<int>(tw * 0.5f),
                        os::hsv(kZoneHue[z], 0.8f, 0.7f + 0.3f * beat));
      }
      c.fillRoundRect(static_cast<int>(tx - tw * 0.5f), static_cast<int>(ty - th * 0.5f), static_cast<int>(tw),
                      static_cast<int>(th), static_cast<int>(tw * 0.35f), col);
      // Update 26: a crumb on each tooth still to brush in this corner, a
      // different colour each, and a burst of bubbles where one popped.
      const int bit = row * 8 + i;
      if (now && !(popped_ & (1u << bit))) {
        const uint32_t hc = hash(static_cast<uint32_t>(bit) * 131u + 7u);
        const float wob = std::sin(time_ * 6.0f + bit) * R * 0.006f;
        fastdraw::circle(c, tx + wob, ty, R * 0.045f, os::hsv((hc & 255) / 255.0f, 0.7f, 0.95f));
        fastdraw::circle(c, tx + wob - R * 0.014f, ty - R * 0.014f, R * 0.013f, TFT_WHITE);
      }
      if (popT_[bit] < 0.6f) {
        const float k = popT_[bit] / 0.6f;
        for (int b = 0; b < 6; ++b) {
          const float a = b * kPi / 3.0f + bit;
          const float d = R * (0.03f + 0.12f * k);
          fastdraw::circle(c, tx + std::cos(a) * d, ty + std::sin(a) * d, R * 0.022f * (1.0f - k) + 1.0f,
                           os::hsv(0.55f, 0.25f, 1.0f - 0.5f * k));
        }
      }
      // Sparkles on clean teeth.
      const uint32_t hh = hash(static_cast<uint32_t>(row * 8 + i) + 31u);
      const float tw2 = std::sin(time_ * (2.0f + (hh & 3)) + (hh >> 8));
      if (clean > 0.6f && tw2 > 0.6f) {
        const float s = R * 0.025f * (tw2 - 0.6f) * 2.5f * clean;
        const float sx = tx + tw * 0.25f, sy = ty - th * 0.25f;
        fastdraw::wideLine(c, sx - s, sy, sx + s, sy, 2.0f, TFT_WHITE);
        fastdraw::wideLine(c, sx, sy - s, sx, sy + s, 2.0f, TFT_WHITE);
      }
    }
  }
}

void BrushTeethPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  const float dt = frame.dt;
  time_ += dt;
  shake_.update(dt, frame.gravity);
  const float W = static_cast<float>(canvas.width()), H = static_cast<float>(canvas.height());
  const float cx = W * 0.5f, cy = H * 0.5f, R = cx < cy ? cx : cy;

  // A tap starts (or, once done, starts again after a moment).
  const bool tap = frame.touch.down && !wasDown_;
  wasDown_ = frame.touch.down;
  // Update 26: it starts by itself after a second (no Start button to
  // find); once done, a tap starts it again.
  if ((!timer_.started() && time_ > 1.0f) || (tap && timer_.done() && doneT_ > 2.0f)) {
    timer_.start();
    shake_.reset();
    doneT_ = 0.0f;
    zoneFlash_ = 1.0f;
    tuneGap_ = 1.0f;
    popped_ = 0;
    pops_ = 0;
    sound::play(fx::Sound::Chirp, 1.1f);
    buzz::play(fx::Buzz::Tap);
  }

  switch (timer_.update(dt, shake_.shake())) {
    case fx::BrushEvent::NextZone:
      zoneFlash_ = 1.0f;
      popped_ = 0;
      tuneGap_ = 0.8f;
      sound::play(fx::Sound::Ding, 1.0f + 0.06f * timer_.zone());
      buzz::play(fx::Buzz::Tap);
      break;
    case fx::BrushEvent::Done:
      doneT_ = 0.0f;
      stars_ = (stars_ < 0 ? 0 : stars_) + 1;
      platform::saveSetting(kStarsKey, stars_);
      sound::play(fx::Sound::Tada, 1.0f);
      buzz::play(fx::Buzz::Twice);
      break;
    case fx::BrushEvent::None:
      break;
  }
  zoneFlash_ = std::fmax(0.0f, zoneFlash_ - dt * 1.5f);
  if (timer_.done()) doneT_ += dt;

  // The tune, again and again while brushing.
  if (timer_.started() && !timer_.done()) {
    if (sound::busy()) {
      tuneGap_ = 0.6f;
    } else {
      tuneGap_ -= dt;
      if (tuneGap_ <= 0.0f) sound::play(fx::Sound::Twinkle, 1.0f);
    }
  }

  // Update 26: the crumbs on this corner's four teeth pop in turn as it is
  // brushed (a fifth of the way, two fifths, ...), and a tap on one pops it
  // at once. Each pop is a "pop!" and a burst of bubbles.
  for (float& t : popT_) t += dt;
  if (timer_.started() && !timer_.done()) {
    const int z = timer_.zone();
    int k = 0;
    for (int row = 0; row < 2; ++row) {
      for (int i = 0; i < 8; ++i) {
        if (zoneOf(row, i) != z) continue;
        const int bit = row * 8 + i;
        const bool due = timer_.zoneProgress() > (k + 1) * 0.2f;
        bool tapped = false;
        if (tap) {
          float tx, ty;
          toothAt(cx, cy, R, row, i, &tx, &ty);
          tapped = std::hypot(frame.touch.x - tx, frame.touch.y - ty) < R * 0.13f;
        }
        if (!(popped_ & (1u << bit)) && (due || tapped)) {
          popped_ |= static_cast<uint16_t>(1u << bit);
          popT_[bit] = 0.0f;
          ++pops_;
          sound::play(fx::Sound::Pop, 0.9f + 0.1f * k);
          if (tapped) buzz::play(fx::Buzz::Tap);
        }
        ++k;
      }
    }
  }

  canvas.fillScreen(TFT_BLACK);

  // The rainbow ring round the edge: fills clockwise from the top, a colour
  // per corner.
  {
    const float p = timer_.progress();
    const int ro = static_cast<int>(R - 3.0f), ri = static_cast<int>(R - R * 0.07f);
    canvas.fillArc(static_cast<int>(cx), static_cast<int>(cy), ro, ri, 0.0f, 360.0f, os::hsv(0.6f, 0.3f, 0.18f));
    for (int z = 0; z < fx::kBrushZones; ++z) {
      const float a0 = z * 0.25f, a1 = std::fmin(p, (z + 1) * 0.25f);
      if (a1 <= a0) break;
      canvas.fillArc(static_cast<int>(cx), static_cast<int>(cy), ro, ri, -90.0f + a0 * 360.0f, -90.0f + a1 * 360.0f,
                     os::hsv(kZoneHue[z], 0.75f, 1.0f));
    }
    if (timer_.started() && !timer_.done()) {
      const float a = (-90.0f + p * 360.0f) * kPi / 180.0f;
      fastdraw::circle(canvas, cx + std::cos(a) * (R - R * 0.035f - 2.0f), cy + std::sin(a) * (R - R * 0.035f - 2.0f),
                       R * 0.05f, TFT_WHITE);
    }
  }

  const bool brushing = timer_.started() && !timer_.done() && timer_.scrub() > 0.4f;
  const float bob = std::sin(time_ * 2.0f) * R * 0.015f;

  if (!timer_.started()) {
    // Waiting: Dusty with its brush, and a big round toothbrush button.
    drawMoth(canvas, cx, cy - R * 0.38f + bob, R * 0.2f, false);
    const float pulse = 0.5f + 0.5f * std::sin(time_ * 3.0f);
    fastdraw::circle(canvas, cx, cy + R * 0.35f, R * (0.3f + 0.015f * pulse), os::hsv(0.55f, 0.6f, 0.35f + 0.15f * pulse));
    fastdraw::circle(canvas, cx, cy + R * 0.35f, R * 0.26f, os::hsv(0.55f, 0.65f, 0.6f));
    drawBrush(canvas, cx - R * 0.17f, cy + R * 0.5f, R * 0.4f, -0.75f);
    // A finger-tap hint: rings going out from the button.
    const float k = std::fmod(time_, 1.5f) / 1.5f;
    canvas.drawCircle(static_cast<int>(cx), static_cast<int>(cy + R * 0.35f), static_cast<int>(R * (0.3f + 0.12f * k)),
                      os::hsv(0.55f, 0.4f, 1.0f - k));
  } else if (!timer_.done()) {
    drawMoth(canvas, cx, cy - R * 0.4f + bob, R * 0.17f, brushing);
    drawMouth(canvas, cx, cy, R);
    // Update 16 (the owner: brushing "isn't intuitive"): a big toothbrush
    // always scrubs on the glowing teeth, showing where to brush. It
    // scrubs faster while the watch moves, and grows and wiggles harder
    // when the arm has stopped, as a nudge.
    {
      const int z = timer_.zone();
      const float side = z == 0 || z == 3 ? -1.0f : 1.0f;
      const bool top = z < 2;
      // The brush head on the glowing teeth, its handle out to the side.
      const float tx = cx + side * R * 0.3f, ty = cy + (top ? R * 0.2f : R * 0.44f);
      const float nudge = clamp01((timer_.still() - 2.0f) / 2.0f);
      const float speed = 9.0f + 9.0f * timer_.scrub() + 6.0f * nudge;
      const float wig = std::sin(time_ * speed) * R * (0.06f + 0.03f * nudge);
      const float len = R * (0.5f + 0.1f * nudge);
      const float angle = side < 0.0f ? 0.0f : kPi;  // the head points in toward the middle
      // Bristles up for top teeth, down for bottom ones.
      const bool flip = (side < 0.0f) != top;
      drawBrush(canvas, tx - std::cos(angle) * len * 0.82f + wig, ty, len, angle, flip);
    }
  } else {
    // All done: Dusty grins, stars burst, a big gold star and the count.
    drawMoth(canvas, cx, cy - R * 0.42f + bob, R * 0.17f, false);
    const float grow = clamp01(doneT_ / 0.6f);
    drawStar(canvas, cx, cy + R * 0.12f, R * 0.28f * (0.5f + 0.5f * grow) * (1.0f + 0.04f * std::sin(time_ * 5.0f)),
             os::hsv(0.13f, 0.75f, 1.0f));
    for (int k = 0; k < 10 && doneT_ < 3.0f; ++k) {
      const float a = k * 2.0f * kPi / 10.0f + 0.3f;
      const float d = R * (0.2f + doneT_ * 0.25f);
      drawStar(canvas, cx + std::cos(a) * d, cy + R * 0.12f + std::sin(a) * d, R * 0.04f * (1.0f - doneT_ / 3.0f),
               os::hsv(k * 0.1f, 0.6f, 1.0f));
    }
    // The stars kept: up to seven little ones, plus the number.
    const int n = stars_ < 0 ? 0 : stars_;
    const int show = n < 7 ? n : 7;
    for (int k = 0; k < show; ++k) {
      drawStar(canvas, cx + (k - (show - 1) * 0.5f) * R * 0.13f, cy + R * 0.56f, R * 0.045f, os::hsv(0.13f, 0.7f, 1.0f));
    }
    char line[12];
    std::snprintf(line, sizeof(line), "%d", n);
    os::text(canvas, &fonts::FreeSansBold18pt7b, os::hsv(0.13f, 0.5f, 1.0f), line, cx, cy + R * 0.75f);
  }
}
