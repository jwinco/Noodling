// Paws, Artemis's own pet (Kids Puck update 16). Included at the bottom of
// DustyPattern.cpp so it shares Dusty's helpers; it is the same pet
// underneath (care, growing up, tricks, visits) with its own look.
//
// Artemis's design (December 2026, kids-puck/artemis/PAWS.md): a cute black,
// orange and white cat with soft fur and black crow wings. Egg white with
// black freckles. Baby: short whiskers, green eyes. Growing up: bigger,
// whiskers longer. Grown-up: blue eyes, long whiskers, tufts at the tips of
// its ears. At bedtime it flies out of the watch and sleeps on her lap.
//
// Drawn from her concept pictures (artemis/paws-growth.png and
// paws-bedtime.png), made into sprites by tools/paws_sprites.py. On top of
// the pictures: breathing, a squash on the beat, a sway when it dances,
// wings that flap (grown-up and flying), blinking, happy closed eyes and a
// blush when stroked or giggling, a chewing mouth, and its little nest.

namespace {

// One pixel of a Paws sprite, 0 outside it (Lady and Timber have their own
// pick() in SheetSprite.h; the drawing below works for all of them). Since
// update 22 Paws is stored the same way, palette and row runs, to save flash.
inline uint16_t pick(const paws::Sprite& s, int x, int y) {
  if (static_cast<unsigned>(y) >= s.h) return 0;
  const int dx = x - s.rowX0[y];
  if (static_cast<unsigned>(dx) >= s.rowLen[y]) return 0;
  return s.palette[s.data[s.rowAt[y] + dx]];
}

// A 4 x 4 ordered dither, 0 to 15/16: two pictures drawn with opposite
// ranges of it dissolve smoothly into each other (Lady's pose changes).
inline float bayer(int x, int y) {
  static constexpr uint8_t kB[16] = {0, 8, 2, 10, 12, 4, 14, 6, 3, 11, 1, 9, 15, 7, 13, 5};
  return kB[(y & 3) * 4 + (x & 3)] * (1.0f / 16.0f);
}

// Draws a sprite: picture point P lands on the screen at
//   O + k * (rotate(ang) * (P - pivot) + pivot), its height also times ky.
// Nearest pixel, see-through where the sprite is 0. dim darkens it.
// Only pixels whose bayer() is in [lo, hi) are drawn.
template <class S>
void blitSprite(Pixels& px, const S& s, float ox, float oy, float k, float ky, float ang, float pivX, float pivY,
                float dim, float lo = 0.0f, float hi = 2.0f) {
  if (k <= 0.01f) return;
  const float ca = std::cos(ang), sa = std::sin(ang);
  float minX = 1e9f, minY = 1e9f, maxX = -1e9f, maxY = -1e9f;
  for (int i = 0; i < 4; ++i) {
    const float qx = s.x + ((i & 1) ? s.w : 0) - pivX, qy = s.y + ((i & 2) ? s.h : 0) - pivY;
    const float x = ox + k * (ca * qx - sa * qy + pivX), y = oy + k * ky * (sa * qx + ca * qy + pivY);
    minX = std::fmin(minX, x), maxX = std::fmax(maxX, x), minY = std::fmin(minY, y), maxY = std::fmax(maxY, y);
  }
  const int x0 = std::max(0, static_cast<int>(minX)), x1 = std::min(px.w - 1, static_cast<int>(maxX) + 1);
  const int y0 = std::max(0, static_cast<int>(minY)), y1 = std::min(px.h - 1, static_cast<int>(maxY) + 1);
  const float ik = 1.0f / k, iky = 1.0f / (k * ky);
  const bool full = dim >= 0.999f;
  for (int y = y0; y <= y1; ++y) {
    const float qy = (y + 0.5f - oy) * iky - pivY;
    uint16_t* row = px.buf + y * px.w;
    for (int x = x0; x <= x1; ++x) {
      const float qx = (x + 0.5f - ox) * ik - pivX;
      const int sx = static_cast<int>(std::floor(ca * qx + sa * qy + pivX)) - s.x;
      const int sy = static_cast<int>(std::floor(-sa * qx + ca * qy + pivY)) - s.y;
      const uint16_t v = pick(s, sx, sy);
      if (v == 0) continue;
      if (hi < 1.5f) {
        const float b = bayer(x, y);
        if (b < lo || b >= hi) continue;
      }
      if (full) {
        row[x] = v;
      } else {
        const uint16_t c = swap16(v);
        const int r = static_cast<int>((c >> 11) * dim), g = static_cast<int>(((c >> 5) & 63) * dim),
                  b = static_cast<int>((c & 31) * dim);
        row[x] = swap16(static_cast<uint16_t>(r << 11 | g << 5 | b));
      }
    }
  }
}

// The colour of a sprite's pixel (its fur round the eyes, for blinking).
template <class S>
Rgb spriteColour(const S& s, float x, float y) {
  const uint16_t c = swap16(pick(s, static_cast<int>(x) - s.x, static_cast<int>(y) - s.y));
  if (c == 0) return {0.9f, 0.85f, 0.8f};
  return {(c >> 11) / 31.0f, ((c >> 5) & 63) / 63.0f, (c & 31) / 31.0f};
}

// A closed eye: a soft curve of lashes, smiling up (happy) or down (asleep).
void closedEye(M5Canvas& c, float x, float y, float r, bool happy, uint16_t ink) {
  float lx = x - r, ly = y;
  for (int k = 1; k <= 8; ++k) {
    const float t = k / 8.0f * 2.0f - 1.0f;
    const float bend = r * 0.45f * (1.0f - t * t);
    const float nx = x + t * r, ny = y + (happy ? -bend : bend);
    fastdraw::wideLine(c, lx, ly, nx, ny, std::fmax(1.6f, r * 0.2f), ink);
    lx = nx, ly = ny;
  }
}

}  // namespace

// How the rig bends this frame. Angles in radians (positive turns
// clockwise on the screen), moves in sprite pixels.
struct PawsPose {
  float headAng = 0.0f, headDX = 0.0f, headDY = 0.0f;
  float partAng[paws::kRigParts] = {};
  float jawDY = 0.0f;
  float sway = 0.0f;  // the whole cat leans, about its feet
};

namespace {

// Draws a rigged sprite bent by `pose`: each screen pixel looks back into the
// picture through the head's and its part's turns, weighted by the rig's soft
// maps, so everything bends smoothly with no seams (update 16).
template <class S>
void blitRigged(Pixels& px, const S& s, const paws::Rig& rig, float ox, float oy, float k, float ky,
                const PawsPose& pose, float dim, float lo = 0.0f, float hi = 2.0f) {
  const float footX = s.w * 0.5f, footY = static_cast<float>(s.h);
  const float cs = std::cos(pose.sway), ss = std::sin(pose.sway);
  const float ch = std::cos(pose.headAng), sh = std::sin(pose.headAng);
  float cp[paws::kRigParts], sp[paws::kRigParts];
  for (int i = 0; i < paws::kRigParts; ++i) cp[i] = std::cos(pose.partAng[i]), sp[i] = std::sin(pose.partAng[i]);
  const float margin = s.w * 0.22f;
  const int x0 = std::max(0, static_cast<int>(ox - margin * k));
  const int x1 = std::min(px.w - 1, static_cast<int>(ox + (s.w + margin) * k));
  const int y0 = std::max(0, static_cast<int>(oy - margin * k * ky));
  const int y1 = std::min(px.h - 1, static_cast<int>(oy + s.h * k * ky + 2.0f));
  const float ik = 1.0f / k, iky = 1.0f / (k * ky);
  const bool full = dim >= 0.999f;
  for (int y = y0; y <= y1; ++y) {
    const float ry = (y + 0.5f - oy) * iky - footY;
    uint16_t* row = px.buf + y * px.w;
    for (int x = x0; x <= x1; ++x) {
      const float rx = (x + 0.5f - ox) * ik - footX;
      // Undo the lean.
      float qx = cs * rx + ss * ry + footX, qy = -ss * rx + cs * ry + footY;
      const int mx = static_cast<int>(qx * 0.5f), my = static_cast<int>(qy * 0.5f);
      if (static_cast<unsigned>(mx) < rig.mw && static_cast<unsigned>(my) < rig.mh) {
        const int m = my * rig.mw + mx;
        const float wh = rig.head[m] * (1.0f / 255.0f);
        if (wh > 0.0f) {  // undo the head's turn and move
          const float dx = qx - rig.neckX - pose.headDX, dy = qy - rig.neckY - pose.headDY;
          const float hx = ch * dx + sh * dy + rig.neckX, hy = -sh * dx + ch * dy + rig.neckY;
          qx += wh * (hx - qx), qy += wh * (hy - qy);
        }
        const uint8_t pb = rig.part[m];
        if (pb != 0) {
          const int id = (pb >> 5) - 1;
          const float wp = (pb & 31) * (1.0f / 31.0f);
          if (id == 2) {
            qy -= wp * pose.jawDY;
          } else if (pose.partAng[id] != 0.0f) {
            const float dx = qx - rig.pivX[id], dy = qy - rig.pivY[id];
            const float tx = cp[id] * dx + sp[id] * dy + rig.pivX[id], ty = -sp[id] * dx + cp[id] * dy + rig.pivY[id];
            qx += wp * (tx - qx), qy += wp * (ty - qy);
          }
        }
      }
      const uint16_t v = pick(s, static_cast<int>(std::floor(qx)), static_cast<int>(std::floor(qy)));
      if (v == 0) continue;
      if (hi < 1.5f) {
        const float b = bayer(x, y);
        if (b < lo || b >= hi) continue;
      }
      if (full) {
        row[x] = v;
      } else {
        const uint16_t c = swap16(v);
        const int r = static_cast<int>((c >> 11) * dim), g = static_cast<int>(((c >> 5) & 63) * dim),
                  b = static_cast<int>((c & 31) * dim);
        row[x] = swap16(static_cast<uint16_t>(r << 11 | g << 5 | b));
      }
    }
  }
}

// Where a point of the picture lands after the head's turn and the lean
// (for the eyes, drawn on top).
template <class S>
void rigPoint(const S& s, const paws::Rig& rig, const PawsPose& pose, float x, float y, float* ox,
              float* oy) {
  const float dx = x - rig.neckX, dy = y - rig.neckY;
  const float ch = std::cos(pose.headAng), sh = std::sin(pose.headAng);
  x = ch * dx - sh * dy + rig.neckX + pose.headDX, y = sh * dx + ch * dy + rig.neckY + pose.headDY;
  const float fx = x - s.w * 0.5f, fy = y - s.h;
  const float cs = std::cos(pose.sway), ss = std::sin(pose.sway);
  *ox = cs * fx - ss * fy + s.w * 0.5f, *oy = ss * fx + cs * fy + s.h;
}

// An eyelid closing over a painted eye: fur from above slides down to
// `close` (0 open, 1 shut), with a line of lashes at its edge. Soft edged.
void eyelid(Pixels& px, float ex, float ey, float rx, float ry, float tilt, float close, Rgb fur, Rgb lash) {
  if (close <= 0.02f) return;
  const float edge = -1.15f + 2.3f * close;  // the lid's edge, in eye units, top -1.15 to bottom 1.15
  const float ct = std::cos(tilt), st = std::sin(tilt);
  const int bx = static_cast<int>(rx * 1.3f) + 2, by = static_cast<int>(ry * 1.3f) + 2;
  for (int y = static_cast<int>(ey) - by; y <= static_cast<int>(ey) + by; ++y) {
    for (int x = static_cast<int>(ex) - bx; x <= static_cast<int>(ex) + bx; ++x) {
      const float dx = x + 0.5f - ex, dy = y + 0.5f - ey;
      const float u = (ct * dx + st * dy) / rx, v = (-st * dx + ct * dy) / ry;
      const float d = std::sqrt(u * u + v * v);
      const float inside = clamp01((1.18f - d) * rx * 0.6f);
      if (inside <= 0.0f) continue;
      // The lid bulges: its edge curves down in the middle.
      const float lidV = edge + 0.25f * (1.0f - u * u) * close;
      const float lid = clamp01((lidV - v) * ry * 0.7f);
      if (lid > 0.0f) px.blend(x, y, fur, lid * inside);
      const float onLine = clamp01(1.0f - std::fabs(v - lidV) * ry / 1.6f) * clamp01((1.1f - d) * rx * 0.5f);
      if (onLine > 0.0f) px.blend(x, y, lash, onLine * (0.4f + 0.6f * close));
    }
  }
}

}  // namespace

void DustyPattern::drawPaws(M5Canvas& c, float x, float y, float rb, float pulse) {
  Pixels px = pixelsOf(c);
  const fx::CritterStage stage = fx::critterStage(critter);
  const bool asleep = critter.asleep;
  const float dim = asleep ? 0.75f : 1.0f - 0.2f * doze_;
  // Baby and growing-up both use the sitting baby picture (the middle one a
  // little bigger, with longer whiskers drawn on); grown-up its own.
  const bool grown = stage == fx::CritterStage::Elder;
  const paws::Sprite& body = grown ? paws::kAdult : paws::kBaby;
  const paws::Rig& rig = grown ? paws::kAdultRig : paws::kBabyRig;
  const paws::Face& face = grown ? paws::kAdultFace : paws::kBabyFace;
  const bool middle = stage == fx::CritterStage::Moth;
  const float tall = grown ? 3.0f : (middle ? 2.75f : 2.5f);  // its height, in body radii

  // Sitting where Dusty's feet are, breathing, squashed a little on the beat.
  const float feetY = y + rb * 1.4f;
  const float k = rb * tall / body.h * (1.0f + 0.02f * pulse);
  const float ky = 1.0f + 0.02f * std::sin(time_ * 1.9f) - 0.045f * pulse;
  const float ox = x - k * body.w * 0.5f, oy = feetY - k * ky * body.h;

  // Its pose: a head that tilts toward what it's looking at and bobs to the
  // beat, ears that twitch, a tail that swishes, wings that flutter, a jaw
  // that chews. Everything eased; nothing jumps.
  PawsPose pose;
  const float awake = asleep ? 0.0f : 1.0f;
  const bool giggle = reaction_ > 0.0f && last_ == fx::CritterReaction::Giggle;
  pose.sway = music_ && !asleep ? 0.05f * std::sin(danceT_) : 0.012f * std::sin(time_ * 0.7f);
  pose.headAng = awake * (0.06f * std::sin(time_ * 0.83f) + 0.1f * gazeX_ + (music_ ? 0.08f * std::sin(danceT_ * 2.0f) : 0.0f) +
                          (giggle ? 0.07f * std::sin(time_ * 14.0f) : 0.0f) + 0.06f * happy_ * std::sin(time_ * 3.0f));
  if (asleep) pose.headAng = 0.06f;
  pose.headDY = awake * (-3.0f * pulse + 1.5f * std::sin(time_ * 1.9f)) + (asleep ? 3.0f : 0.0f);
  // An ear twitch every few seconds, one ear at a time.
  const float tw = std::fmod(time_, 5.3f), tw2 = std::fmod(time_ + 2.1f, 7.1f);
  const float twitchL = tw < 0.3f ? std::sin(tw / 0.3f * kPi) : 0.0f;
  const float twitchR = tw2 < 0.3f ? std::sin(tw2 / 0.3f * kPi) : 0.0f;
  pose.partAng[0] = awake * (-0.28f * twitchL - 0.06f * pulse);
  pose.partAng[1] = awake * (0.28f * twitchR + 0.06f * pulse);
  const float tailSpeed = 1.5f + (music_ ? 2.0f : 0.0f) + 3.0f * happy_;
  pose.partAng[3] = (grown ? 0.07f : 0.2f) * std::sin(time_ * tailSpeed) * (asleep ? 0.3f : 1.0f);
  const float flap = asleep ? 0.0f : (grown ? 0.06f : 0.1f) + 0.22f * clamp01(wingsOpen_);
  const float wingNow = flap * (0.5f + 0.5f * std::sin(flutter_));
  pose.partAng[4] = wingNow, pose.partAng[5] = -wingNow;
  if (!asleep && (chewing_ || sipping_ || singing_ > 0.0f || singAlong_ > 0.3f)) {
    pose.jawDY = singing_ > 0.0f || singAlong_ > 0.3f ? 3.0f + 2.0f * std::fabs(std::sin(time_ * 9.0f))
                                 : (chewing_ ? 2.0f + 2.0f * std::sin(time_ * 18.0f) : 2.0f);
  }

  // Its nest, behind it.
  if (inNest_) {
    c.fillEllipse(I(x), I(feetY - rb * 0.05f), I(rb * 1.05f), I(rb * 0.28f),
                  to565({0.3f * dim, 0.18f * dim, 0.08f * dim}));
    c.fillEllipse(I(x), I(feetY - rb * 0.08f), I(rb * 0.85f), I(rb * 0.16f),
                  to565({0.1f * dim, 0.06f * dim, 0.03f * dim}));
  }
  blitRigged(px, body, rig, ox, oy, k, ky, pose, dim);
  auto at = [&](float fx, float fy, float* sx, float* sy) {
    float rx, ry;
    rigPoint(body, rig, pose, fx, fy, &rx, &ry);
    *sx = ox + k * rx, *sy = oy + k * ky * ry;
  };

  // Growing up: its whiskers have got longer (drawn on, from its muzzle).
  if (middle) {
    const uint16_t wh = to565({0.95f * dim, 0.9f * dim, 0.85f * dim});
    for (int side = -1; side <= 1; side += 2) {
      float mx, my;
      at(face.mouthX + side * 18.0f, face.mouthY - 12.0f, &mx, &my);
      for (int i = 0; i < 3; ++i) {
        const float a = (side < 0 ? kPi : 0.0f) + side * (-0.25f + i * 0.22f) + 0.03f * std::sin(time_ * 2.0f + i);
        const float len = rb * (0.75f + 0.08f * i);
        const float mxx = mx + std::cos(a) * len * 0.55f, myy = my + std::sin(a) * len * 0.55f - rb * 0.03f;
        fastdraw::wideLine(c, mx, my, mxx, myy, 1.6f, wh);
        fastdraw::wideLine(c, mxx, myy, mx + std::cos(a) * len, my + std::sin(a) * len + rb * 0.02f, 1.3f, wh);
      }
    }
  }

  // The nest's woven front, over its toes.
  if (inNest_) {
    const float fy = feetY + rb * 0.02f;
    c.fillEllipse(I(x), I(fy), I(rb * 1.08f), I(rb * 0.16f), to565({0.42f * dim, 0.26f * dim, 0.11f * dim}));
    for (int i = 0; i < 15; ++i) {
      const float u = -1.0f + i * 0.143f;
      const float h = std::sqrt(std::fmax(0.0f, 1.0f - u * u)) * rb * 0.13f;
      const uint16_t twig = to565({(0.6f + 0.1f * (i % 3)) * dim, (0.4f + 0.05f * (i % 2)) * dim, 0.18f * dim});
      fastdraw::wideLine(c, x + u * rb, fy - h, x + (u + (i % 2 ? 0.2f : -0.2f)) * rb, fy + h, 1.8f, twig);
    }
    fastdraw::wideLine(c, x - rb * 1.0f, fy - rb * 0.1f, x + rb * 1.0f, fy - rb * 0.12f, 2.2f,
                       to565({0.7f * dim, 0.5f * dim, 0.25f * dim}));
  }

  float mx, my;
  at(face.mouthX, face.mouthY + pose.jawDY, &mx, &my);
  mouthX_ = mx, mouthY_ = my;

  // Eyes: lids that slide down for a blink, droop when dozy, close in a
  // happy smile when it's stroked or giggling, and shut asleep.
  const float blink = blinkT_ >= 0.0f ? std::sin(clamp01(blinkT_ / 0.22f) * kPi) : 0.0f;
  const bool happyEyes = !asleep && (happy_ > 0.35f || giggle);
  float close = std::fmax(blink, 0.55f * clamp01(doze_ / 0.8f));
  if (happyEyes || asleep) close = 1.0f;
  for (int e = 0; e < 2; ++e) {
    float ex, ey;
    at(face.eyeX[e], face.eyeY[e], &ex, &ey);
    const float rx = face.eyeRX[e] * k, ry = face.eyeRY[e] * k * ky;
    // Lid fur: the colour just above the eye in the picture.
    Rgb fur = spriteColour(body, face.eyeX[e], face.eyeY[e] - face.eyeRY[e] * 1.5f);
    fur = {fur.r * dim, fur.g * dim, fur.b * dim};
    const bool darkFur = fur.r + fur.g + fur.b < 0.9f;
    const Rgb lash = darkFur ? Rgb{0.85f * dim, 0.7f * dim, 0.65f * dim} : Rgb{0.18f * dim, 0.1f * dim, 0.1f * dim};
    eyelid(px, ex, ey, rx, ry, pose.headAng + pose.sway, close, fur, lash);
    if (close >= 0.999f) {
      // Shut: a smiling "^" when happy, a sleepy curve when asleep.
      closedEye(c, ex, ey + (happyEyes ? ry * 0.15f : ry * 0.1f), rx * 0.8f, happyEyes, to565(lash));
    }
  }
  // A happy pink blush when it's stroked.
  if (happy_ > 0.1f && !asleep) {
    for (int e = 0; e < 2; ++e) {
      float ex, ey;
      at(face.eyeX[e], face.eyeY[e], &ex, &ey);
      const float er = face.eyeRX[e] * k, h = clamp01(happy_);
      px.glow(ex + (e == 0 ? -er * 0.45f : er * 0.45f), ey + er * 1.35f, er * 0.85f, {0.35f * h, 0.08f * h, 0.15f * h});
    }
  }
  if (doze_ > 0.5f && !asleep) {
    for (int i = 0; i < 3; ++i) {
      const float t = std::fmod(time_ * 0.3f + i / 3.0f, 1.0f);
      os::text(c, t < 0.5f ? &fonts::FreeSans9pt7b : &fonts::FreeSans12pt7b, os::hsv(0.6f, 0.3f, 0.9f * (1.0f - t)),
               "z", x + rb * (0.9f + 0.5f * t), y - rb * (0.9f + 1.0f * t));
    }
  }
}

// Found the yarn ball: Paws pounces on it (Artemis's picture of the
// growing kitten with its yarn), springing up and landing with a squash.
void DustyPattern::drawPawsPounce(M5Canvas& c, float x, float y, float size, float t) {
  Pixels px = pixelsOf(c);
  const paws::Sprite& s = paws::kKitten;
  const float hop = std::sin(clamp01(t / 0.6f) * kPi);
  const float land = t > 0.6f ? std::exp(-(t - 0.6f) * 6.0f) * std::sin((t - 0.6f) * 20.0f) : 0.0f;
  const float k = size / s.h;
  const float ky = 1.0f - 0.08f * land + 0.05f * hop;
  const float ox = x - k * s.w * 0.5f, oy = y - k * ky * s.h - hop * size * 0.35f;
  const float tilt = -0.15f * hop + 0.04f * std::sin(time_ * 3.0f);
  blitSprite(px, s, ox, oy, k, ky, tilt, s.w * 0.5f, static_cast<float>(s.h), 1.0f);
}

// Its egg, white with black freckles, in its nest (from Artemis's picture),
// wobbling, and cracking with a warm glow as it's tapped.
void DustyPattern::drawPawsEgg(M5Canvas& c, float x, float y, float r, float pulse) {
  Pixels px = pixelsOf(c);
  const paws::Sprite& s = paws::kEgg;
  const float tilt = std::sin(time_ * 2.2f) * 0.04f + std::sin(time_ * 23.0f) * 0.07f * wobble_;
  const float k = r * 2.3f / s.h * (1.0f + 0.02f * pulse);
  const float bottom = y + r * 1.05f;
  const float ox = x - k * s.w * 0.5f, oy = bottom - k * s.h;
  blitSprite(px, s, ox, oy, k, 1.0f, tilt, s.w * 0.5f, s.h * 0.8f, 1.0f);
  float cxr = x - r * 0.05f, cyr = oy + k * s.h * 0.18f;
  for (int i = 0; i < critter.cracks * 2; ++i) {
    const float nx = cxr + ((i % 2) ? 1.0f : -1.0f) * r * 0.12f, ny = cyr + r * 0.13f;
    fastdraw::wideLine(c, cxr, cyr, nx, ny, 2.5f, to565({0.05f, 0.03f, 0.03f}));
    px.glow((cxr + nx) / 2, (cyr + ny) / 2, 5.0f + 4.0f * pulse, {0.3f + 0.2f * pulse, 0.18f, 0.05f});
    cxr = nx, cyr = ny;
  }
}

// ------------------------------------------------------- bedtime on a lap ---

namespace {
constexpr float kFlapFor = 1.0f;  // flapping, rising
constexpr float kFlyFor = 1.4f;   // flying across and off the edge
constexpr float kLapIn = 0.9f;    // then found asleep on the lap
}  // namespace

// The bedtime scene (Artemis's picture): Paws takes off and flies, wings
// beating, off the edge of the watch; then it's curled up asleep on a lap on
// a starry pillow, purring. flyT_ is seconds since it fell asleep on
// screen. Returns true when it drew the pet (in place of the usual drawing).
bool DustyPattern::drawPawsBedtime(M5Canvas& c, float cx, float cy, float R, float bx, float by, float rb,
                                   float pulse) {
  if (!critter.asleep || kind_ != fx::kPetKindPaws) return false;
  if (fx::critterStage(critter) == fx::CritterStage::Egg) return false;
  Pixels px = pixelsOf(c);
  const float t = flyT_;
  if (t >= 0.0f && t < kFlapFor + kFlyFor) {
    const paws::Sprite& s = paws::kFly;
    float x = bx, y = by + rb * 0.3f, k = rb * 2.6f / s.h;
    if (t < kFlapFor) {
      y -= ease(t / kFlapFor) * R * 0.15f;  // up it goes
    } else {
      const float f = ease((t - kFlapFor) / kFlyFor);
      x += f * R * 1.5f;
      y -= R * 0.15f + f * R * 0.55f;
      k *= 1.0f - 0.35f * f;
    }
    const float beat = std::sin(time_ * 15.0f);
    const float ox = x - k * s.w * 0.5f, oy = y - k * s.h * 0.5f + beat * k * 6.0f;
    blitSprite(px, paws::kFlyWing1, ox, oy, k, 1.0f, -0.35f * beat, paws::kFlyWing1.px, paws::kFlyWing1.py, 1.0f);
    blitSprite(px, paws::kFlyWing0, ox, oy, k, 1.0f, 0.4f * beat, paws::kFlyWing0.px, paws::kFlyWing0.py, 1.0f);
    blitSprite(px, s, ox, oy, k, 1.0f, -0.08f, s.w * 0.5f, s.h * 0.5f, 1.0f);
    return true;
  }
  // On the lap: it drops in from above and settles, then breathes slowly.
  const float since = t < 0.0f ? 99.0f : t - (kFlapFor + kFlyFor);
  const paws::Sprite& s = paws::kCurl;
  const float in = ease(clamp01(since / kLapIn));
  const float k = R * 1.3f / s.w;
  const float breathe = 1.0f + 0.015f * std::sin(time_ * 1.4f) + 0.01f * pulse;
  const float bottom = cy + R * 0.42f;
  const float ox = cx - k * s.w * 0.5f;
  const float oy = bottom - k * breathe * s.h - (1.0f - in) * R * 0.4f;
  blitSprite(px, s, ox, oy, k, breathe, 0.0f, s.w * 0.5f, static_cast<float>(s.h), 0.55f + 0.45f * in);
  if (in >= 1.0f) {
    for (int i = 0; i < 3; ++i) {
      const float w = std::fmod(time_ * 0.3f + i / 3.0f, 1.0f);
      os::text(c, w < 0.5f ? &fonts::FreeSans9pt7b : &fonts::FreeSans12pt7b, os::hsv(0.6f, 0.3f, 0.9f * (1.0f - w)),
               "z", cx + R * (0.25f + 0.1f * w), oy - R * (0.02f + 0.25f * w));
    }
  }
  return true;
}

// A ball of yarn: rose pink, wound round and round, with a loose end.
void DustyPattern::drawYarn(M5Canvas& c, float x, float y, float r, float spin) {
  fastdraw::circle(c, x, y, r + 1.0f, to565({0.5f, 0.15f, 0.25f}));
  fastdraw::circle(c, x, y, r, to565({0.95f, 0.35f, 0.5f}));
  const uint16_t strand = to565({1.0f, 0.65f, 0.75f});
  for (int k = 0; k < 4; ++k) {
    const float a = spin + k * 0.8f;
    const float ca = std::cos(a), sa = std::sin(a);
    float lx = x + ca * r * 0.9f, ly = y + sa * r * 0.9f;
    for (int i = 1; i <= 8; ++i) {
      const float t = i / 8.0f * kPi;
      const float u = std::cos(t) * r * 0.9f, v = std::sin(t) * r * 0.35f * (k % 2 ? 1.0f : -1.0f);
      const float nx = x + ca * u - sa * v, ny = y + sa * u + ca * v;
      fastdraw::wideLine(c, lx, ly, nx, ny, 1.2f, strand);
      lx = nx, ly = ny;
    }
  }
  fastdraw::wideLine(c, x + r * 0.7f, y + r * 0.7f, x + r * 1.6f, y + r * 1.1f, 1.6f, to565({0.95f, 0.35f, 0.5f}));
}
