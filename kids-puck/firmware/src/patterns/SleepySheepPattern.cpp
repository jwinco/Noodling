#include "patterns/SleepySheepPattern.h"

#include <cmath>
#include <cstdio>

#include "app/Sound.h"
#include "fx/petlink.h"
#include "patterns/PartyInfo.h"
#include "os/AppKit.h"
#include "patterns/DustyProps.h"
#include "patterns/fastdraw.h"

namespace {

constexpr float kPi = 3.14159265f;
constexpr float kCrossFor = 2.6f;   // seconds for a sheep to cross, at first (update 16: was 5)
constexpr float kDimOver = 180.0f;  // seconds to settle to the dimmest

uint32_t hash(uint32_t x) {
  x ^= x >> 16;
  x *= 0x7feb352dU;
  x ^= x >> 15;
  x *= 0x846ca68bU;
  x ^= x >> 16;
  return x;
}

uint16_t hsvDim(float h, float s, float v, float dim) { return os::hsv(h, s, v * dim); }

}  // namespace

void SleepySheepPattern::begin(int width, int height) {
  (void)width;
  (void)height;
  time_ = 0.0f;
  sheepT_ = 0.0f;
  count_ = 0;
  counted_ = false;
  shootT_ = -1.0f;
  wasDown_ = true;
  hurry_ = popT_ = 0.0f;
  tapped_ = false;
  sound::play(fx::Sound::Lullaby, 1.0f);
}

void SleepySheepPattern::drawSheep(M5Canvas& c, float x, float y, float r, float step, bool jumping, float dim) const {
  const uint16_t wool = hsvDim(0.6f, 0.06f, 1.0f, dim), shade = hsvDim(0.62f, 0.12f, 0.78f, dim);
  const uint16_t face = hsvDim(0.07f, 0.25f, 0.35f, dim), leg = hsvDim(0.07f, 0.2f, 0.3f, dim);
  // Legs: trotting, or tucked up in a hop.
  for (int i = 0; i < 4; ++i) {
    const float lx = x + (i < 2 ? -0.55f : 0.45f) * r + (i % 2) * 0.18f * r;
    const float swing = jumping ? 0.0f : std::sin(step + i * kPi * 0.5f) * 0.18f * r;
    const float len = jumping ? 0.45f * r : 0.75f * r;
    fastdraw::wideLine(c, lx, y + 0.5f * r, lx + swing, y + 0.5f * r + len, r * 0.16f, leg);
  }
  // A fluffy cloud of a body.
  fastdraw::circle(c, x, y + 0.1f * r, r * 0.8f, shade);
  static constexpr float kPuff[7][3] = {{-0.55f, -0.05f, 0.42f}, {-0.2f, -0.35f, 0.45f}, {0.2f, -0.38f, 0.45f},
                                         {0.55f, -0.1f, 0.42f},   {-0.35f, 0.3f, 0.42f},  {0.25f, 0.3f, 0.45f},
                                         {0.0f, 0.0f, 0.55f}};
  for (const auto& p : kPuff) fastdraw::circle(c, x + p[0] * r, y + p[1] * r, p[2] * r, wool);
  // Its head, to the right (it walks that way), sleepy closed eyes and a smile.
  const float hx = x + 0.95f * r, hy = y - 0.15f * r;
  fastdraw::circle(c, hx - 0.18f * r, hy - 0.28f * r, 0.16f * r, face);  // ear
  fastdraw::circle(c, hx, hy, 0.36f * r, face);
  fastdraw::circle(c, hx - 0.05f * r, hy - 0.3f * r, 0.2f * r, wool);  // a tuft
  const uint16_t eye = hsvDim(0.0f, 0.0f, 0.95f, dim);
  c.drawArc(static_cast<int>(hx + 0.12f * r), static_cast<int>(hy - 0.02f * r), static_cast<int>(0.09f * r),
            static_cast<int>(0.09f * r) - 2, 10, 170, eye);
  c.drawArc(static_cast<int>(hx + 0.1f * r), static_cast<int>(hy + 0.14f * r), static_cast<int>(0.1f * r),
            static_cast<int>(0.1f * r) - 2, 20, 160, hsvDim(0.95f, 0.5f, 0.9f, dim));
}

void SleepySheepPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  const float dt = frame.dt;
  time_ += dt;
  const float cx = canvas.width() * 0.5f, cy = canvas.height() * 0.5f;
  const float R = cx < cy ? cx : cy;
  // Counting in step with the other kid's watch (update 9): whichever has
  // counted more keeps the count, and the other follows its sheep.
  fx::PetLink* pets = frame.party != nullptr ? frame.party->pets : nullptr;
  together_ = false;
  if (pets != nullptr) {
    uint16_t n = 0;
    float phase = 0.0f, settle = 0.0f;
    if (pets->sheepLead(&n, &phase, &settle)) {
      count_ = n;
      float d = phase - sheepT_;
      d -= std::floor(d + 0.5f);
      if (std::fabs(d) > 0.3f) {
        sheepT_ = phase;  // far off (just opened): jump to it
      } else {
        sheepT_ += d * std::fmin(1.0f, dt * 3.0f);
      }
      if (sheepT_ < 0.0f) sheepT_ += 1.0f;
      counted_ = sheepT_ > 0.67f;  // already past the fence: counted on the leading watch
      if (settle * kDimOver > time_) time_ = settle * kDimOver;
    }
    const fx::PetLink::Friend& f = pets->friendWatch();
    together_ = f.known && f.sinceHeard < 1.5f && f.last.onSheep;
    if (together_) std::snprintf(friendName_, sizeof(friendName_), "%s", f.last.owner);
  }
  // Settling down: dimmer and slower over the first three minutes.
  const float settle = std::fmin(1.0f, time_ / kDimOver);
  const float dim = 1.0f - 0.55f * settle;
  const float cross = kCrossFor * (1.0f + 0.5f * settle);

  // A tap (update 16: the owner couldn't tell what a tap did): the sheep
  // hurries over the fence with a big hop, and a shooting star goes by.
  if (frame.touch.down && !wasDown_) {
    tapped_ = true;
    if (!counted_) hurry_ = 1.0f;
    sound::play(fx::Sound::Boing, 1.2f);
    if (shootT_ < 0.0f) {
      shootT_ = 0.0f;
      const uint32_t h = hash(static_cast<uint32_t>(time_ * 1000.0f));
      shootX_ = cx - R * 0.6f + (h % 100) * R * 0.006f;
      shootY_ = cy - R * 0.75f + ((h >> 8) % 100) * R * 0.002f;
    }
  }
  wasDown_ = frame.touch.down;
  popT_ = std::fmax(0.0f, popT_ - dt * 2.5f);

  canvas.fillScreen(TFT_BLACK);
  // Stars, each twinkling at its own pace.
  for (int i = 0; i < 60; ++i) {
    const uint32_t h = hash(static_cast<uint32_t>(i) * 2654435761u + 11u);
    const float a = (h & 1023) / 1023.0f * 2.0f * kPi;
    const float d = std::sqrt(((h >> 10) & 1023) / 1023.0f) * R * 0.95f;
    const float sx = cx + std::cos(a) * d, sy = cy + std::sin(a) * d;
    if (sy > cy + R * 0.25f) continue;  // behind the hill
    const float tw = 0.5f + 0.5f * std::sin(time_ * (0.6f + ((h >> 20) & 7) * 0.15f) + i);
    const float size = 1.0f + ((h >> 24) & 3) * 0.5f;
    fastdraw::circle(canvas, sx, sy, size, hsvDim(0.13f + ((h >> 5) & 3) * 0.12f, 0.2f, 0.35f + 0.65f * tw, dim));
  }
  // The moon, with a soft halo.
  const float mx = cx + R * 0.5f, my = cy - R * 0.45f;
  for (int k = 4; k >= 1; --k) {
    fastdraw::circle(canvas, mx, my, R * (0.13f + 0.035f * k), hsvDim(0.14f, 0.35f, 0.06f + 0.03f * (4 - k), dim));
  }
  dustyprops::pictureCached(canvas, fx::Picture::Moon, mx, my, R * 0.15f);

  // The shooting star.
  if (shootT_ >= 0.0f) {
    shootT_ += dt;
    const float k = shootT_ / 1.1f;
    if (k >= 1.0f) {
      shootT_ = -1.0f;
    } else {
      const float hx = shootX_ + k * R * 0.9f, hy = shootY_ + k * R * 0.35f;
      for (int j = 0; j < 14; ++j) {
        const float b = 1.0f - j / 14.0f;
        fastdraw::circle(canvas, hx - j * R * 0.025f, hy - j * R * 0.01f, 2.5f * b + 0.5f,
                         hsvDim(0.15f, 0.3f, b * (1.0f - k * 0.5f), dim));
      }
    }
  }

  // The big soft number: how many sheep so far.
  if (count_ > 0) {
    char n[8];
    std::snprintf(n, sizeof(n), "%d", count_);
    // Swells and brightens as each sheep is counted.
    const float pop = popT_ * popT_;
    os::text(canvas, pop > 0.3f ? &fonts::FreeSansBold24pt7b : &fonts::FreeSansBold18pt7b,
             hsvDim(0.13f * pop + 0.6f * (1.0f - pop), 0.35f, 0.85f + 0.15f * pop, std::fmax(dim, pop)), n,
             cx - R * 0.2f, cy - R * 0.45f);
  }

  // The hill, dark blue (no muddy green on the OLED), with a lighter rim.
  const float ground = cy + R * 0.32f;
  fastdraw::circle(canvas, cx, ground + R * 1.6f, R * 1.62f, hsvDim(0.6f, 0.55f, 0.45f, dim));
  fastdraw::circle(canvas, cx, ground + R * 1.62f, R * 1.62f, hsvDim(0.62f, 0.6f, 0.28f, dim));
  // The fence in the middle.
  const uint16_t wood = hsvDim(0.07f, 0.45f, 0.7f, dim);
  for (int i = -1; i <= 1; i += 2) {
    fastdraw::wideLine(canvas, cx + i * R * 0.09f, ground + R * 0.02f, cx + i * R * 0.09f, ground - R * 0.2f, 6.0f, wood);
  }
  fastdraw::wideLine(canvas, cx - R * 0.15f, ground - R * 0.15f, cx + R * 0.15f, ground - R * 0.15f, 5.0f, wood);
  fastdraw::wideLine(canvas, cx - R * 0.15f, ground - R * 0.06f, cx + R * 0.15f, ground - R * 0.06f, 5.0f, wood);

  // The sheep: trots in from the left, hops the fence, trots off right.
  sheepT_ += dt / cross * (1.0f + 2.0f * hurry_);
  if (sheepT_ >= 1.0f) {
    sheepT_ = 0.0f;
    counted_ = false;
  }
  const float r = R * 0.13f;
  const float x = cx - R * 0.95f + sheepT_ * R * 1.9f;
  const float jumpHalf = R * 0.32f;
  const bool jumping = std::fabs(x - cx) < jumpHalf;
  const float lift =
      jumping ? std::sin(kPi * (x - (cx - jumpHalf)) / (2.0f * jumpHalf)) * R * (0.3f + 0.15f * hurry_) : 0.0f;
  const float bob = jumping ? 0.0f : std::fabs(std::sin(time_ * 7.0f)) * r * 0.08f;
  const float y = ground - r * 1.25f - lift - bob;
  drawSheep(canvas, x, y, r, time_ * 7.0f, jumping, dim);
  if (!counted_ && x > cx + jumpHalf) {
    counted_ = true;
    ++count_;
    hurry_ = 0.0f;
    popT_ = 1.0f;
    sound::play(fx::Sound::Ding, 0.75f);  // a soft "yes", low for bedtime
  }
  // Until the first tap: a soft ring round the sheep says "tap me".
  if (!tapped_ && time_ > 1.5f) {
    const float k = std::fmod(time_ * 0.8f, 1.0f);
    const float rr = r * (1.6f + 0.8f * k);
    for (int w = 0; w < 3; ++w) {
      canvas.drawCircle(static_cast<int>(x), static_cast<int>(y), static_cast<int>(rr) + w,
                        hsvDim(0.13f, 0.4f, 0.9f * (1.0f - k), dim));
    }
  }
  if (pets != nullptr) {
    pets->me.onSheep = true;
    pets->me.sheep = static_cast<uint16_t>(count_);
    pets->me.sheepPhase = sheepT_;
    pets->me.sheepSettle = settle;
  }
  if (together_) {
    char line[40];
    std::snprintf(line, sizeof(line), "counting with %s", friendName_[0] != '\0' ? friendName_ : "a friend");
    os::text(canvas, &fonts::FreeSans9pt7b, hsvDim(0.6f, 0.3f, 0.75f, dim), line, cx, cy + R * 0.68f);
  }
}
