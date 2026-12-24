// Lady, Bjorn's own pet (Kids Puck update 20). Included at the bottom of
// DustyPattern.cpp after PawsPaint.inc, so it shares Paws's helpers
// (blitSprite, blitRigged, eyelid, closedEye). The same pet underneath:
// care, growing up, tricks, visits.
//
// Bjorn's design (December 2026, kids-puck/bjorn/LADY.md): an orange house
// cat, lighter as a kitten and darker grown up, with a small white chest
// blaze and green eyes. Eats cat food and treats, drinks water. Loves kitty
// kisses, licking her fur and playing pounce. Meows (a two-syllable
// "mow-mow" that sounds like "hello") and purrs. A good jumper who loves
// people. Pops out from under a rug. Sleeps on Bjorn's legs.
//
// Drawn from the six sheets in bjorn/ (made into sprites by
// tools/lady_sprites.py). She sits as a rigged picture, like Paws (head
// tilt, ears, tail, jaw, blinking), and for what she does she changes pose,
// the old pose dissolving into the new over a fifth of a second.

namespace {

// Her poses. The kitten has fewer pictures, so some share one.
enum LadyPose : int {
  kLSit, kLEat, kLDrink, kLPurr, kLYawn, kLAsk, kLGroom, kLLeap, kLPounce, kLCatch, kLBatL, kLBatR, kLMeow,
  kLStretch, kLRest, kLWalk, kLKiss, kLNibble, kLCurl, kLRub, kLCount
};

// Since update 21 she is drawn from the owner's stylized pictures; since
// update 37 (four more stylized sheets: care, play, jumping, kitten) nearly
// every pose has its own picture again.
const lady::Sprite& ladySprite(int pose, bool kitten) {
  if (kitten) {
    switch (pose) {
      case kLEat:
      case kLDrink: return lady::kKMilk;  // lapping from her little bowl
      case kLYawn:
      case kLRest:
      case kLCurl: return lady::kKCurl;  // curled up, eyes shut
      case kLLeap:
      case kLCatch: return lady::kKJump;
      case kLPounce:
      case kLBatL:
      case kLBatR: return lady::kKYarn;  // batting her ball of yarn
      case kLWalk:
      case kLStretch: return lady::kKWalk;
      case kLPurr:
      case kLMeow:
      case kLKiss:
      case kLRub: return lady::kKHappy;
      default: return lady::kKitten;
    }
  }
  switch (pose) {
    case kLEat: return lady::kEat;
    case kLDrink: return lady::kDrink;
    case kLPurr: return lady::kContent;
    case kLYawn: return lady::kYawn;
    case kLAsk: return lady::kAsk;
    case kLGroom: return lady::kGroom;
    case kLLeap: return lady::kLeap;
    case kLPounce: return lady::kPounce;
    case kLCatch: return lady::kCatch;
    case kLBatL: return lady::kBatL;
    case kLBatR: return lady::kBatR;
    case kLMeow: return lady::kMeow;
    case kLStretch: return lady::kStretch;
    case kLWalk: return lady::kWalk;
    case kLKiss: return lady::kKiss;
    case kLNibble: return lady::kNibble;
    case kLRub: return lady::kRub;
    case kLRest:
    case kLCurl: return lady::kCurl;
    default: return lady::kAdult;  // sitting: the rig moves her
  }
}

// Where a pose's own food sits, as a share of its picture: the treat in
// her paw, and since update 37 the bowls in her eating and drinking
// pictures (the food or water flies into them).
bool ladyDish(int pose, bool kitten, float* u, float* v) {
  if (kitten) {
    if (pose == kLEat || pose == kLDrink) return *u = 0.45f, *v = 0.86f, true;
    return false;
  }
  switch (pose) {
    case kLNibble: *u = 0.66f, *v = 0.43f; return true;
    case kLEat:
    case kLDrink: *u = 0.18f, *v = 0.9f; return true;
    default: return false;
  }
}

}  // namespace

// What she's doing now, as a pose.
int DustyPattern::ladyPoseNow() const {
  // For previews (STOPWATCH_SETTING_ladyPoses=1, never saved on a watch):
  // every pose in turn, 1.6 s each, from 2 s in.
  static const int poses = platform::loadSetting("ladyPoses", 0);
  if (poses > 0 && time_ > 2.0f) return static_cast<int>((time_ - 2.0f) / 1.6f) % kLCount;
  if (critter.asleep) return kLCurl;  // a nap, curled up (bedtime has its own)
  switch (prop_) {
    case Prop::Food:
      // Cat food from her bowl; a treat she asks for, paw up, then nibbles
      // from her paw.
      if (propFood_ == dustyprops::kLadyFood0) return kLEat;
      return propT_ < 0.8f ? kLAsk : kLNibble;
    case Prop::Glass:
    case Prop::Bottle: return kLDrink;
    default: break;
  }
  if (act_ == Act::Trick) {
    static constexpr int kTricks[4] = {kLLeap, kLPounce, kLStretch, kLCatch};
    return kTricks[actWhich_ % 4];
  }
  if (play_ >= 0) {
    static constexpr int kPlays[fx::kPetPlays] = {kLKiss, kLCatch, kLLeap, kLBatL};
    return kPlays[play_ % fx::kPetPlays];
  }
  if (act_ != Act::None) return kLSit;
  // Playing with her ball while she sings: batting it, reaching up for it.
  if (singing_ > 0.0f) {
    static constexpr int kBall[3] = {kLBatL, kLCatch, kLBatR};
    return kBall[static_cast<int>(time_ / 0.8f) % 3];
  }
  if (party_ && hop_ > 0.55f) return kLLeap;  // the disco: she jumps on the beat
  if (music_) {
    // Dancing: sitting and swaying, a paw out to the left, then the right.
    static constexpr int kDance[4] = {kLSit, kLBatL, kLSit, kLBatR};
    return kDance[static_cast<int>(std::floor(danceT_ / kPi)) & 3];
  }
  if (reaction_ > 0.0f && last_ == fx::CritterReaction::Giggle) return kLMeow;
  if (happy_ > 0.35f) return kLRub;   // stroked: she rubs her cheek on you
  if (greet_ > 0.0f) return kLKiss;   // hello with a kitty kiss
  if (doze_ > 0.5f) return std::fmod(time_, 9.0f) < 2.2f ? kLYawn : kLSit;
  if (spIdle_ >= 0) return spIdle_;
  return kLSit;
}

void DustyPattern::drawLady(M5Canvas& c, float x, float y, float rb, float pulse) {
  Pixels px = pixelsOf(c);
  const fx::CritterStage stage = fx::critterStage(critter);
  const bool asleep = critter.asleep;
  const float dim = asleep ? 0.75f : 1.0f - 0.2f * doze_;
  const bool kitten = stage == fx::CritterStage::Grub;
  const lady::Sprite& sit = kitten ? lady::kKitten : lady::kAdult;
  const paws::Rig& rig = kitten ? lady::kKittenRig : lady::kAdultRig;
  const paws::Face& face = kitten ? lady::kKittenFace : lady::kAdultFace;
  // Her height sitting, in body radii: a kitten, growing, then grown up.
  const float tall = kitten ? 2.45f : (stage == fx::CritterStage::Moth ? 2.5f : 2.75f);
  const float feetY = y + rb * 1.4f;
  // One scale for every pose, so they all come out the same size.
  const float k = rb * tall / sit.h * (1.0f + 0.02f * pulse);

  // Pose changes, and now and then something to do on her own: grooming,
  // a stretch, a look about, a meow.
  if (!drawingGuest_) {
    if (spIdle_ >= 0) {
      spIdleT_ += dt_;
      if (spIdleT_ > 3.2f) spIdle_ = -1;
    } else if (time_ > spIdleAt_ && !music_ && act_ == Act::None && prop_ == Prop::None && !asleep) {
      static constexpr int kIdles[4] = {kLGroom, kLStretch, kLRest, kLYawn};
      const uint32_t h = hash(static_cast<uint32_t>(time_ * 10.0f) + critter.seed);
      spIdle_ = kIdles[h % 4], spIdleT_ = 0.0f;
      spIdleAt_ = time_ + 14.0f + (h >> 8) % 10;
    }
    const int want = ladyPoseNow();
    if (want != spPose_) {
      spFrom_ = spFade_ >= 0.5f ? spPose_ : spFrom_;
      spPose_ = want, spFade_ = 0.0f;
    }
    spFade_ = clamp01(spFade_ + dt_ / 0.2f);
  }
  // A visiting Lady joins in whatever the two pets play together.
  static constexpr int kGuestPlays[fx::kPetPlays] = {kLKiss, kLCatch, kLLeap, kLBatL};
  const int guestPose = asleep ? kLCurl : (play_ >= 0 ? kGuestPlays[play_ % fx::kPetPlays] : kLSit);
  const int now = drawingGuest_ ? guestPose : spPose_;
  const int was = drawingGuest_ ? guestPose : spFrom_;
  const float fade = drawingGuest_ ? 1.0f : spFade_;

  // The sitting pose bends like Paws's: head toward what she looks at and
  // bobbing to the beat, ears that twitch, a tail that swishes, a jaw that
  // chews.
  PawsPose pose;
  const float awake = asleep ? 0.0f : 1.0f;
  const bool giggle = reaction_ > 0.0f && last_ == fx::CritterReaction::Giggle;
  pose.sway = music_ && !asleep ? 0.05f * std::sin(danceT_) : 0.012f * std::sin(time_ * 0.7f);
  pose.headAng = awake * (0.06f * std::sin(time_ * 0.83f) + 0.1f * gazeX_ +
                          (music_ ? 0.08f * std::sin(danceT_ * 2.0f) : 0.0f) + 0.06f * happy_ * std::sin(time_ * 3.0f));
  if (asleep) pose.headAng = 0.06f;
  pose.headDY = awake * (-3.0f * pulse + 1.5f * std::sin(time_ * 1.9f)) + (asleep ? 3.0f : 0.0f);
  const float tw = std::fmod(time_, 5.3f), tw2 = std::fmod(time_ + 2.1f, 7.1f);
  pose.partAng[0] = awake * (-0.25f * (tw < 0.3f ? std::sin(tw / 0.3f * kPi) : 0.0f) - 0.05f * pulse);
  pose.partAng[1] = awake * (0.25f * (tw2 < 0.3f ? std::sin(tw2 / 0.3f * kPi) : 0.0f) + 0.05f * pulse);
  const float tailSpeed = 1.3f + (music_ ? 2.0f : 0.0f) + 3.0f * happy_;
  pose.partAng[3] = (kitten ? 0.18f : 0.08f) * std::sin(time_ * tailSpeed) * (asleep ? 0.3f : 1.0f);
  if (!asleep && (chewing_ || singAlong_ > 0.3f)) {
    pose.jawDY = singAlong_ > 0.3f ? 3.0f + 2.0f * std::fabs(std::sin(time_ * 9.0f)) : 2.0f + 2.0f * std::sin(time_ * 18.0f);
  }
  const float breathe = 1.0f + 0.02f * std::sin(time_ * 1.9f) - 0.045f * pulse;

  // Her cushion on top of her cat tower, under her.
  if (inNest_) {
    const float w = rb * (kitten ? 1.0f : 1.15f);
    c.fillEllipse(I(x), I(feetY), I(w), I(rb * 0.2f), to565({0.18f * dim, 0.3f * dim, 0.42f * dim}));
    c.fillEllipse(I(x), I(feetY - rb * 0.04f), I(w * 0.92f), I(rb * 0.13f), to565({0.3f * dim, 0.5f * dim, 0.68f * dim}));
  }

  // Draws one pose, only where the dither is in [lo, hi).
  float dishX = 0.0f, dishY = 0.0f;
  bool dish = false;
  auto drawPose = [&](int p, float lo, float hi) {
    const lady::Sprite& s = ladySprite(p, kitten);
    float ky = breathe, lift = 0.0f, ang = 0.0f;
    switch (p) {
      case kLLeap: lift = 0.25f * std::fabs(std::sin(time_ * 4.0f)); ky = 1.0f; break;  // springing about
      case kLPounce: lift = 0.12f * std::fabs(std::sin(time_ * 5.0f)); ky = 1.0f - 0.03f * std::sin(time_ * 10.0f); break;
      case kLCatch: lift = 0.06f * std::fabs(std::sin(time_ * 6.0f)); break;
      case kLBatL:
      case kLBatR: ang = (p == kLBatL ? -0.05f : 0.05f) * std::sin(time_ * 7.0f); break;
      case kLPurr: ang = 0.03f * std::sin(time_ * 2.0f); break;
      case kLRub: ang = 0.05f * std::sin(time_ * 3.0f); break;  // rubbing side to side
      case kLKiss: ky = breathe + 0.02f * std::fabs(std::sin(time_ * 2.5f)); break;
      case kLCurl: ky = 1.0f + 0.02f * std::sin(time_ * 1.4f); break;
      case kLMeow: ky = breathe + 0.03f * std::fabs(std::sin(time_ * 5.0f)); break;
      case kLGroom: ang = 0.02f * std::sin(time_ * 6.0f); break;
      default: break;
    }
    const float ox = x - k * s.w * 0.5f, oy = feetY - k * ky * s.h - lift * rb;
    if (&s == &sit) {
      blitRigged(px, s, rig, ox, oy, k, ky, pose, dim, lo, hi);
    } else {
      blitSprite(px, s, ox, oy, k, ky, ang, s.w * 0.5f, static_cast<float>(s.h), dim, lo, hi);
    }
    float u, v;
    if (ladyDish(p, kitten, &u, &v)) dish = true, dishX = ox + k * u * s.w, dishY = oy + k * ky * v * s.h;
  };
  if (fade < 1.0f && &ladySprite(was, kitten) != &ladySprite(now, kitten)) {
    drawPose(was, 0.0f, 1.0f - fade);
    drawPose(now, 1.0f - fade, 1.01f);
  } else {
    drawPose(now, 0.0f, 2.0f);
  }
  if (!drawingGuest_) spDish_ = dish && fade > 0.3f, spDishX_ = dishX, spDishY_ = dishY;

  // Her mouth, for the food and treats that go to it.
  const bool sitting = &ladySprite(now, kitten) == &sit && (fade >= 1.0f || &ladySprite(was, kitten) == &sit);
  if (sitting) {
    float rx, ry;
    rigPoint(sit, rig, pose, face.mouthX, face.mouthY + pose.jawDY, &rx, &ry);
    mouthX_ = x - k * sit.w * 0.5f + k * rx, mouthY_ = feetY - k * breathe * sit.h + k * breathe * ry;
  } else {
    mouthX_ = x, mouthY_ = feetY - k * sit.h * 0.68f;
  }

  // Eyes on the sitting pose: blinks, happy "^", dozy lids, shut asleep.
  if (!sitting) return;
  const float ox = x - k * sit.w * 0.5f, oy = feetY - k * breathe * sit.h;
  const float blink = blinkT_ >= 0.0f ? std::sin(clamp01(blinkT_ / 0.22f) * kPi) : 0.0f;
  const bool happyEyes = !asleep && (happy_ > 0.35f || giggle);
  float close = std::fmax(blink, 0.55f * clamp01(doze_ / 0.8f));
  if (happyEyes || asleep) close = 1.0f;
  for (int e = 0; e < 2; ++e) {
    float rx, ry;
    rigPoint(sit, rig, pose, face.eyeX[e], face.eyeY[e], &rx, &ry);
    const float ex = ox + k * rx, ey = oy + k * breathe * ry;
    const float erx = face.eyeRX[e] * k, ery = face.eyeRY[e] * k * breathe;
    Rgb fur = spriteColour(sit, face.eyeX[e], face.eyeY[e] - face.eyeRY[e] * 1.6f);
    fur = {fur.r * dim, fur.g * dim, fur.b * dim};
    const Rgb lash{0.35f * dim, 0.16f * dim, 0.06f * dim};
    eyelid(px, ex, ey, erx, ery, pose.headAng + pose.sway, close, fur, lash);
    if (close >= 0.999f) closedEye(c, ex, ey + ery * 0.12f, erx * 0.8f, happyEyes, to565(lash));
    if (happy_ > 0.1f && !asleep) {
      const float h = clamp01(happy_);
      px.glow(ex + (e == 0 ? -erx * 0.45f : erx * 0.45f), ey + erx * 1.35f, erx * 0.85f, {0.35f * h, 0.08f * h, 0.15f * h});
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

// (Her rug, before she is "hatched": HiddenStart.inc, since update 26.)

// Found the toy mouse: Lady crouches, springs, and lands with a paw on it.
void DustyPattern::drawLadyPounce(M5Canvas& c, float x, float y, float size, float t) {
  Pixels px = pixelsOf(c);
  const bool kitten = fx::critterStage(critter) == fx::CritterStage::Grub;
  const lady::Sprite& sit = kitten ? lady::kKitten : lady::kAdult;
  const float k = size / sit.h;
  // Update 37: her own crouch, spring and landing pictures (the kitten
  // pounces on her yarn).
  const int pose = t < 0.35f ? 0 : (t < 0.8f ? 1 : 2);
  const lady::Sprite& s = kitten ? (pose == 1 ? lady::kKJump : lady::kKYarn)
                                 : (pose == 0 ? lady::kCrouch : (pose == 1 ? lady::kSpring : lady::kLand));
  const float hop = pose == 1 ? std::sin(clamp01((t - 0.35f) / 0.45f) * kPi) : 0.0f;
  const float land = t > 0.8f ? std::exp(-(t - 0.8f) * 6.0f) * std::sin((t - 0.8f) * 20.0f) : 0.0f;
  const float ky = 1.0f - 0.06f * land;
  const float ox = x - k * s.w * 0.5f, oy = y - k * ky * s.h - hop * size * 0.35f;
  blitSprite(px, s, ox, oy, k, ky, 0.0f, s.w * 0.5f, static_cast<float>(s.h), 1.0f);
}

// --------------------------------------------------- bedtime on his legs ---

namespace {
constexpr float kLadyCrouch = 0.5f, kLadyLaunch = 0.45f, kLadyUp = 0.6f;  // a jump off the screen's top
constexpr float kLadyBedIn = 0.9f, kLadyCurl = 0.8f;  // landing on the bed, then curling up
}  // namespace

// Bedtime (Bjorn's picture): Lady crouches, jumps up and off the top of the
// watch, lands on the bed with the blue quilt over his legs, and curls up
// there asleep, purring. flyT_ is seconds since she fell asleep on screen.
bool DustyPattern::drawLadyBedtime(M5Canvas& c, float cx, float cy, float R, float bx, float by, float rb,
                                   float pulse) {
  if (!critter.asleep || kind_ != fx::kPetKindLady) return false;
  if (fx::critterStage(critter) == fx::CritterStage::Egg) return false;
  Pixels px = pixelsOf(c);
  const bool kitten = fx::critterStage(critter) == fx::CritterStage::Grub;
  const float t = flyT_;
  if (t >= 0.0f && t < kLadyCrouch + kLadyLaunch + kLadyUp) {
    const float k = rb * (kitten ? 2.45f : 2.75f) / (kitten ? lady::kKitten.h : lady::kAdult.h);
    const float feetY = by + rb * 1.4f;
    // Update 37: her own crouch and spring pictures (the kitten's jump).
    const lady::Sprite* s = kitten ? (t < kLadyCrouch ? &lady::kKitten : &lady::kKJump)
                                   : (t < kLadyCrouch ? &lady::kCrouch : &lady::kSpring);
    float x = bx, y = feetY, ky = 1.0f, spin = -0.1f;
    if (t < kLadyCrouch) {
      ky = 1.0f - 0.08f * ease(t / kLadyCrouch);  // getting ready
    } else if (t < kLadyCrouch + kLadyLaunch) {
      const float f = ease((t - kLadyCrouch) / kLadyLaunch);
      x += f * R * 0.25f, y -= f * R * 0.35f, spin = -0.1f - 0.15f * f;
    } else {
      const float f = ease((t - kLadyCrouch - kLadyLaunch) / kLadyUp);
      x += R * 0.25f + f * R * 0.35f, y -= R * 0.35f + f * R * 1.0f, spin = -0.25f;
    }
    blitSprite(px, *s, x - k * s->w * 0.5f, y - k * ky * s->h, k, ky, spin, s->w * 0.5f,
               static_cast<float>(s->h), 1.0f);
    return true;
  }
  // On the bed: she drops in, a moment on her feet, then curls up asleep.
  const float since = t < 0.0f ? 99.0f : t - (kLadyCrouch + kLadyLaunch + kLadyUp);
  const float in = ease(clamp01(since / kLadyBedIn * 2.0f));
  // Update 21: the kitten has her own pictures, a hop onto the quilt and a
  // smaller curl on it.
  // Since update 21 both ages land on the blanket with the stylized
  // pictures: the hop onto it, then curled up on it.
  const lady::Sprite& jumpS = lady::kKBedHop;
  const lady::Sprite& sleepS = lady::kKBedSleep;
  const float k = R * (kitten ? 1.05f : 1.35f) / sleepS.w;
  const float breathe = 1.0f + 0.015f * std::sin(time_ * 1.4f) + 0.01f * pulse;
  const float bottom = cy + R * 0.45f;
  const float curl = clamp01((since - kLadyBedIn) / kLadyCurl);
  auto put = [&](const lady::Sprite& s, float ky, float drop, float lo, float hi) {
    blitSprite(px, s, cx - k * s.w * 0.5f, bottom - k * ky * s.h - drop, k, ky, 0.0f, s.w * 0.5f,
               static_cast<float>(s.h), 0.6f + 0.4f * in, lo, hi);
  };
  const float drop = (1.0f - in) * R * 0.35f;
  if (curl <= 0.0f) {
    put(jumpS, 1.0f, drop, 0.0f, 2.0f);
  } else if (curl < 1.0f) {
    put(jumpS, 1.0f, 0.0f, 0.0f, 1.0f - curl);
    put(sleepS, breathe, 0.0f, 1.0f - curl, 1.01f);
  } else {
    put(sleepS, breathe, 0.0f, 0.0f, 2.0f);
    for (int i = 0; i < 3; ++i) {
      const float w = std::fmod(time_ * 0.3f + i / 3.0f, 1.0f);
      os::text(c, w < 0.5f ? &fonts::FreeSans9pt7b : &fonts::FreeSans12pt7b, os::hsv(0.6f, 0.3f, 0.9f * (1.0f - w)),
               "z", cx + R * (0.22f + 0.1f * w), bottom - k * sleepS.h * 0.75f - R * 0.25f * w);
    }
  }
  return true;
}
