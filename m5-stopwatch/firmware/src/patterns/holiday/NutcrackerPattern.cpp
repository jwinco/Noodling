#include "patterns/holiday/NutcrackerPattern.h"

#include <cmath>
#include <cstring>

#include "patterns/holiday/NutcrackerArt.h"

// See the header. The pictures are JPEGs in flash (NutcrackerArt.h, made by
// art/nutcracker/make-art.py), opened once into PSRAM the first time the show
// starts and kept (about 1.1 MB): the whole badge, the jaw patch at three
// openings and the eye patch at four glances. Each frame copies the badge
// into the canvas, the jaw and eye patches over it, then adds the snow and
// the glints, pixel by pixel.

namespace {

constexpr int kSize = 466;
// Where things are in the picture, in its pixels (from the render's camera).
constexpr float kRingR = 209.0f;   // the gold rim's crest
constexpr float kSnowR = 190.0f;   // snow falls inside the row of beads
constexpr float kStarX = 233.0f, kStarY = 137.0f;  // the star on his hat

// One sheet in PSRAM holds every picture, stacked: the badge at the top,
// then the jaw patches, then the eye patches (one canvas object, not
// eight: each costs internal RAM).
constexpr int kJawTop = kSize;
constexpr int kEyeTop = kJawTop + nutart::kJaws * nutart::kJawH;
constexpr int kSheetH = kEyeTop + nutart::kEyes * nutart::kEyeH;

M5Canvas& sheet() {
  static M5Canvas c;
  return c;
}

// The canvas keeps RGB565 with its bytes swapped.
inline uint16_t swap16(uint16_t v) { return static_cast<uint16_t>((v >> 8) | (v << 8)); }

// Adds light to a pixel (0 to 255 a channel).
inline void addLight(uint16_t* px, int r, int g, int b) {
  const uint16_t c = swap16(*px);
  int cr = ((c >> 11) << 3) + r, cg = (((c >> 5) & 63) << 2) + g, cb = ((c & 31) << 3) + b;
  cr = cr > 255 ? 255 : cr;
  cg = cg > 255 ? 255 : cg;
  cb = cb > 255 ? 255 : cb;
  *px = swap16(static_cast<uint16_t>(((cr >> 3) << 11) | ((cg >> 2) << 5) | (cb >> 3)));
}

// Copies a w x h patch from the sheet (rows kSize apart) into the canvas,
// whose rows are `stride` apart.
void copyPatch(uint16_t* dst, int stride, const uint16_t* sheet, int top, int w, int h, int x0, int y0) {
  for (int y = 0; y < h; ++y) {
    std::memcpy(dst + (y0 + y) * stride + x0, sheet + (top + y) * kSize, static_cast<size_t>(w) * 2);
  }
}


// A four-pointed glint: a soft core and two thin rays.
void glint(uint16_t* buf, int w, int h, float cx, float cy, float size, float amount, int r, int g, int b) {
  if (amount <= 0.01f) return;
  const int reach = static_cast<int>(size * 3.2f) + 1;
  const int x0 = static_cast<int>(cx), y0 = static_cast<int>(cy);
  for (int dy = -reach; dy <= reach; ++dy) {
    const int y = y0 + dy;
    if (y < 0 || y >= h) continue;
    for (int dx = -reach; dx <= reach; ++dx) {
      const int x = x0 + dx;
      if (x < 0 || x >= w) continue;
      const float fx = x - cx, fy = y - cy;
      const float d2 = fx * fx + fy * fy;
      float l = std::exp(-d2 / (size * size * 0.5f));                 // core
      const float ax = std::fabs(fx), ay = std::fabs(fy);
      if (ay < 1.2f) l += 0.8f * (1.0f - ax / reach) * (1.2f - ay) / 1.2f;  // across ray
      if (ax < 1.2f) l += 0.8f * (1.0f - ay / reach) * (1.2f - ax) / 1.2f;  // up ray
      l *= amount;
      if (l < 0.02f) continue;
      addLight(buf + y * w + x, static_cast<int>(r * l), static_cast<int>(g * l), static_cast<int>(b * l));
    }
  }
}

}  // namespace

bool NutcrackerPattern::load() {
  M5Canvas& c = sheet();
  if (c.getBuffer() != nullptr) return true;
  c.setPsram(true);
  c.setColorDepth(16);
  if (c.createSprite(kSize, kSheetH) == nullptr) return false;
  c.fillSprite(TFT_BLACK);
  c.drawJpg(nutart::kBadge, nutart::kBadgeSize, 0, 0);
  for (int i = 0; i < nutart::kJaws; ++i) c.drawJpg(nutart::kJaw[i], nutart::kJawSize[i], 0, kJawTop + i * nutart::kJawH);
  for (int i = 0; i < nutart::kEyes; ++i) c.drawJpg(nutart::kEye[i], nutart::kEyeSize[i], 0, kEyeTop + i * nutart::kEyeH);
  // near-black to pure black: the snow falls only on pure black, and the
  // round screen's edge vanishes
  auto* px = static_cast<uint16_t*>(c.getBuffer());
  for (int i = 0; i < kSize * kSheetH; ++i) {
    const uint16_t v = static_cast<uint16_t>((px[i] >> 8) | (px[i] << 8));
    if ((v >> 11) < 2 && ((v >> 5) & 63) < 4 && (v & 31) < 2) px[i] = 0;
  }
  return true;
}

uint32_t NutcrackerPattern::rand() {
  seed_ ^= seed_ << 13;
  seed_ ^= seed_ >> 17;
  seed_ ^= seed_ << 5;
  return seed_;
}

void NutcrackerPattern::newFlake(Flake& f, bool anywhere) {
  f.x = kSize * 0.5f + (rand01() * 2.0f - 1.0f) * kSnowR;
  f.y = anywhere ? kSize * 0.5f + (rand01() * 2.0f - 1.0f) * kSnowR : kSize * 0.5f - kSnowR - rand01() * 30.0f;
  f.size = 1.2f + rand01() * 1.7f;      // nearer flakes are bigger...
  f.speed = 14.0f + f.size * 9.0f;      // ...and fall faster
  f.phase = rand01() * 6.2832f;
}

void NutcrackerPattern::begin(int width, int height) {
  (void)width;
  (void)height;
  load();
  beat_.reset();
  touches_.reset();
  time_ = 0.0f;
  chompAge_ = 9.0f;
  sinceBeat_ = 9.0f;
  nextIdleChomp_ = 2.5f;
  gaze_ = gazeTarget_ = 0.0f;
  nextGlance_ = 2.0f;
  starFlash_ = 0.0f;
  for (Flake& f : flakes_) newFlake(f, true);
}

void NutcrackerPattern::chomp() {
  if (chompAge_ > 0.22f) chompAge_ = 0.0f;
}

void NutcrackerPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  const float dt = frame.dt > 0.1f ? 0.1f : frame.dt;
  time_ += dt;
  beat_.update(frame.dt, frame.audio);
  touches_.update(frame.dt, frame.touch);
  const float pulse = beat_.pulse();

  // The jaw: down on the kick; in quiet music now and then by itself.
  sinceBeat_ += dt;
  if (beat_.beat()) {
    sinceBeat_ = 0.0f;
    chomp();
    if (beat_.count() % 4 == 0) starFlash_ = 1.0f;
  }
  if (sinceBeat_ > 3.0f) {
    nextIdleChomp_ -= dt;
    if (nextIdleChomp_ <= 0.0f) {
      chomp();
      nextIdleChomp_ = 3.0f + rand01() * 4.5f;
    }
  }
  if (touches_.tap()) {
    chomp();
    gazeTarget_ = touches_.x() < kSize * 0.45f ? -1.0f : touches_.x() > kSize * 0.55f ? 1.0f : 0.0f;
    nextGlance_ = 2.5f;
    starFlash_ = 1.0f;
  }
  chompAge_ += dt;
  // drops fast, holds a moment, closes a little slower
  float open = 0.0f;
  if (chompAge_ < 0.06f) open = chompAge_ / 0.06f;
  else if (chompAge_ < 0.11f) open = 1.0f;
  else if (chompAge_ < 0.30f) open = 1.0f - (chompAge_ - 0.11f) / 0.19f;
  const int jaw = static_cast<int>(open * nutart::kJaws + 0.5f);  // 0 shut .. kJaws wide

  // The eyes: a glance one way or the other every few seconds, then back.
  nextGlance_ -= dt;
  if (nextGlance_ <= 0.0f) {
    const float pick = rand01();
    gazeTarget_ = gazeTarget_ != 0.0f ? 0.0f : (pick < 0.5f ? -1.0f : 1.0f) * (pick < 0.2f || pick > 0.8f ? 0.5f : 1.0f);
    nextGlance_ = gazeTarget_ == 0.0f ? 2.5f + rand01() * 4.0f : 0.8f + rand01() * 1.6f;
  }
  const float step = dt * 9.0f;  // a quick, steady turn of the eyes
  gaze_ += gazeTarget_ > gaze_ ? (gazeTarget_ - gaze_ < step ? gazeTarget_ - gaze_ : step)
                               : (gazeTarget_ - gaze_ > -step ? gazeTarget_ - gaze_ : -step);
  // -1, -0.5, 0, 0.5, 1 -> eye pictures 0, 1, (the badge's own), 2, 3
  const int g = static_cast<int>(std::floor(gaze_ * 2.0f + 0.5f));

  // Update 74: on a Puck the canvas is the panel's 480 x 480 (the
  // simulator's 466), and this used to draw nothing there. The badge is now
  // drawn in a 466 square in the middle: `buf` is that square's top left
  // corner and `w` the canvas's row length.
  auto* base = static_cast<uint16_t*>(canvas.getBuffer());
  const int w = canvas.width();
  const int h = kSize;
  const auto* art = static_cast<const uint16_t*>(sheet().getBuffer());
  if (base == nullptr || art == nullptr || w < kSize || canvas.height() < kSize) {
    canvas.fillScreen(TFT_BLACK);  // no room for the pictures
    return;
  }
  if (w != kSize || canvas.height() != kSize) canvas.fillScreen(TFT_BLACK);  // the edge round the square
  auto* buf = base + (canvas.height() - kSize) / 2 * w + (w - kSize) / 2;
  for (int y = 0; y < kSize; ++y) std::memcpy(buf + y * w, art + y * kSize, static_cast<size_t>(kSize) * 2);
  if (jaw > 0)
    copyPatch(buf, w, art, kJawTop + (jaw - 1) * nutart::kJawH, nutart::kJawW, nutart::kJawH, nutart::kJawX, nutart::kJawY);
  if (g != 0)
    copyPatch(buf, w, art, kEyeTop + (g < 0 ? g + 2 : g + 1) * nutart::kEyeH, nutart::kEyeW, nutart::kEyeH, nutart::kEyeX,
              nutart::kEyeY);

  // Snow, behind him: only on the black of the background.
  const float glow = 0.8f + 0.2f * pulse;
  for (Flake& f : flakes_) {
    f.y += f.speed * dt;
    f.x += std::sin(time_ * 0.9f + f.phase) * 6.0f * dt;
    const float dx = f.x - kSize * 0.5f, dy = f.y - kSize * 0.5f;
    if (f.y > kSize * 0.5f + kSnowR || dx * dx + dy * dy > (kSnowR + 30.0f) * (kSnowR + 30.0f)) {
      newFlake(f, false);
      continue;
    }
    if (dx * dx + dy * dy > kSnowR * kSnowR) continue;  // above the badge's window, not yet in
    const int reach = static_cast<int>(f.size * 1.6f) + 1;
    for (int yy = -reach; yy <= reach; ++yy) {
      const int y = static_cast<int>(f.y) + yy;
      if (y < 0 || y >= h) continue;
      for (int xx = -reach; xx <= reach; ++xx) {
        const int x = static_cast<int>(f.x) + xx;
        if (x < 0 || x >= kSize) continue;
        uint16_t* px = buf + y * w + x;
        if (*px != 0) continue;  // he and the badge are in front of the snow
        const float ex = x - f.x, ey = y - f.y;
        const float l = glow * std::exp(-(ex * ex + ey * ey) / (f.size * f.size * 0.6f));
        if (l < 0.03f) continue;
        addLight(px, static_cast<int>(235 * l), static_cast<int>(240 * l), static_cast<int>(255 * l));
      }
    }
  }

  // A glint running round the rim (a turn every 9 s, steady), brighter on
  // the beat, and a flash on the hat's star.
  const float a = time_ * 6.2832f / 9.0f - 1.2f;
  glint(buf, w, h, kSize * 0.5f + std::cos(a) * kRingR, kSize * 0.5f + std::sin(a) * kRingR,
        3.2f + 2.0f * pulse, 0.55f + 0.45f * pulse, 255, 230, 170);
  const float b = a + 3.1416f;
  glint(buf, w, h, kSize * 0.5f + std::cos(b) * kRingR, kSize * 0.5f + std::sin(b) * kRingR, 2.2f, 0.35f * pulse,
        255, 230, 170);
  if (starFlash_ > 0.0f) {
    glint(buf, w, h, kStarX + 9.0f, kStarY - 11.0f, 3.0f + 3.0f * starFlash_, starFlash_, 255, 240, 200);
    starFlash_ -= dt * 2.2f;
  }
}
