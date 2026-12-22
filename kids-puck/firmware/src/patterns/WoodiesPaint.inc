// Woodies, the family's black cat (Kids Puck update 22). Included at the
// bottom of DustyPattern.cpp after TimberPaint.inc, so he shares Paws's,
// Lady's and Timber's helpers (blitSprite, blitRigged, eyelid, closedEye,
// the pose fades). The same pet underneath: care, growing up, tricks, visits.
//
// The owner's design (December 2026, kids-puck/woodies/WOODIES.md): sleek
// short black fur, tall pointed ears, a long tail, green eyes, painted in
// the stylized look of Lady, with charcoal highlights so he reads on the
// watch's black. As a kitten he peeks out of a cardboard box, puts his paws
// on the edge and pops out. He eats canned cat food, laps water straight
// from the bathroom faucet, meows a lot, slow-blinks, and naps in the sun on
// the back of the couch. He doesn't play much: a stretch, grooming, a cheek
// rub, a gentle tap at his yarn. At bedtime he curls up on the pillow by
// your head. Now and then, his relaxed "blep": eyes half shut, the tip of
// his pink tongue out, a slow blink while it's still out, body kept still.
//
// Drawn from the seven sheets in woodies/ (made into sprites by
// tools/pet_sprites.py woodies). He sits as a rigged picture (sheet 2); the
// slow blink and the meows are that same body with another face, so they
// bend with the same rig and only the face changes. Other poses dissolve in
// over a fifth of a second, as Lady's and Timber's do.

namespace {

enum WoodiesPose : int {
  kWSit, kWHalf, kWClosed, kWMeowA, kWMeowB, kWEat, kWEatClose, kWLick, kWFaucet, kWFaucetDrink, kWGroom,
  kWClimb, kWLie, kWNap, kWStretch, kWRub, kWToy, kWRelax, kWBlep, kWBlepBlink, kWStand, kWCount
};

// The sitting body: the rigged sit and its other faces (same size, lined up).
bool woodiesSits(int pose) { return pose <= kWMeowB; }

// His idle routines (spIdle_), each a few poses in a row, and how long each
// takes. Woodies is a quiet cat: these are most of what he does on his own.
enum WoodiesIdle : int { kWIBlep = 100, kWICouch, kWIBlink, kWIGroom, kWIStretch, kWIMeow, kWIStand };
float woodiesIdleFor(int idle) {
  switch (idle) {
    case kWIBlep: return 6.4f;
    case kWICouch: return 9.2f;
    case kWIBlink: return 2.2f;
    case kWIMeow: return 1.5f;
    case kWIStretch: return 2.4f;
    default: return 3.2f;
  }
}

// A slow blink, from sheet 2: half shut, shut and held, half, open.
int woodiesSlowBlink(float t) {
  if (t < 0.5f) return kWHalf;
  if (t < 1.5f) return kWClosed;
  if (t < 2.0f) return kWHalf;
  return kWSit;
}

int woodiesIdlePose(int idle, float t) {
  switch (idle) {
    case kWIBlep:
      // Body still: relaxed, the tongue peeks out, a slow blink with it
      // still out, open again, and the tongue goes back in.
      if (t < 1.2f) return kWRelax;
      if (t < 2.8f) return kWBlep;
      if (t < 4.4f) return kWBlepBlink;
      if (t < 5.6f) return kWBlep;
      return kWRelax;
    case kWICouch:
      // Up onto the back of the couch, settles, naps in the sun.
      if (t < 1.2f) return kWClimb;
      if (t < 2.8f) return kWLie;
      if (t < 8.0f) return kWNap;
      return kWLie;
    case kWIBlink: return woodiesSlowBlink(t);
    case kWIGroom: return kWGroom;
    case kWIStretch: return kWStretch;
    case kWIMeow: return t < 0.4f ? kWMeowA : (t < 0.9f ? kWMeowB : (t < 1.3f ? kWMeowA : kWSit));
    case kWIStand: return kWStand;
    default: return kWSit;
  }
}

// The kitten has fewer pictures: the sitting one (rigged), a walk, a meow
// and curled up asleep. He eats and drinks sitting, at his mouth.
const woodies::Sprite& woodiesSprite(int pose, bool kitten, bool grown) {
  if (kitten) {
    switch (pose) {
      case kWMeowA:
      case kWMeowB: return woodies::kKMeow;
      case kWClimb:
      case kWStretch:
      case kWRub:
      case kWToy:
      case kWStand: return woodies::kKWalk;
      case kWLie:
      case kWNap:
      case kWRelax:
      case kWBlep:
      case kWBlepBlink: return woodies::kKSleep;
      default: return woodies::kKitten;
    }
  }
  switch (pose) {
    case kWHalf: return woodies::kHalf;
    case kWClosed: return woodies::kClosed;
    case kWMeowA: return woodies::kMeowA;
    case kWMeowB: return woodies::kMeowB;
    case kWEat: return woodies::kEat;
    case kWEatClose: return woodies::kEatClose;
    case kWLick: return woodies::kLick;
    case kWFaucet: return woodies::kFaucet;
    case kWFaucetDrink: return woodies::kFaucetDrink;
    case kWGroom: return woodies::kGroom;
    case kWClimb: return woodies::kClimb;
    case kWLie: return woodies::kLie;
    case kWNap: return woodies::kNap;
    case kWStretch: return woodies::kStretch;
    case kWRub: return woodies::kRub;
    case kWToy: return woodies::kToy;
    case kWRelax: return woodies::kRelax;
    case kWBlep: return woodies::kBlep;
    case kWBlepBlink: return woodies::kBlepBlink;
    case kWStand: return grown ? woodies::kGrand : woodies::kYoung;  // the growth sheet's juvenile and grown-up
    default: return woodies::kAdult;
  }
}

// Where a pose's own dish or sink sits, as a share of its picture.
bool woodiesDish(int pose, bool kitten, float* u, float* v) {
  if (kitten) return false;
  switch (pose) {
    case kWEat: *u = 0.83f, *v = 0.93f; return true;
    case kWEatClose: *u = 0.8f, *v = 0.93f; return true;
    case kWFaucet: *u = 0.62f, *v = 0.84f; return true;
    case kWFaucetDrink: *u = 0.5f, *v = 0.86f; return true;
    default: return false;
  }
}

}  // namespace

// What he's doing now, as a pose.
int DustyPattern::woodiesPoseNow() const {
  if (critter.asleep) return kWClosed;
  switch (prop_) {
    case Prop::Food:
      // Canned food from his dish (looking, then eyes shut eating), a lick
      // of the lips after; a fish treat at his mouth, then the lick.
      if (propFood_ == dustyprops::kWoodiesFood0) return propT_ < 0.9f ? kWEat : (propT_ < 2.2f ? kWEatClose : kWLick);
      return propT_ < 2.0f ? kWSit : kWLick;
    case Prop::Glass:
    case Prop::Bottle: return propT_ < 0.8f ? kWFaucet : kWFaucetDrink;  // up on the sink, then lapping
    default: break;
  }
  if (act_ == Act::Trick) {
    // His tricks, cat style: a stretch, a slow blink, a meow, a tap at his yarn.
    switch (actWhich_ % 4) {
      case 0: return kWStretch;
      case 1: return woodiesSlowBlink(actT_);
      case 2: return woodiesIdlePose(kWIMeow, actT_);
      default: return kWToy;
    }
  }
  if (play_ >= 0) {
    static constexpr int kPlays[fx::kPetPlays] = {kWHalf, kWToy, kWStretch, kWToy};
    return kPlays[play_ % fx::kPetPlays];
  }
  if (act_ != Act::None) return kWSit;
  // A song: he's not one for games; a tap at his yarn, a groom between.
  if (singing_ > 0.0f) {
    static constexpr int kSong[4] = {kWToy, kWSit, kWGroom, kWSit};
    return kSong[static_cast<int>(time_ / 1.6f) % 4];
  }
  // Someone singing: he meows along (WOODIES.md: "meows a lot").
  if (singAlong_ > 0.3f) return std::fmod(time_, 1.0f) < 0.5f ? kWMeowA : kWMeowB;
  if (music_) {
    // Music: he sits and sways, half shut with pleasure now and then.
    static constexpr int kDance[4] = {kWSit, kWHalf, kWSit, kWSit};
    return kDance[static_cast<int>(std::floor(danceT_ / kPi)) & 3];
  }
  if (reaction_ > 0.0f && last_ == fx::CritterReaction::Giggle) return kWRub;
  if (happy_ > 0.6f) return kWRub;   // stroked: a cheek rub
  if (happy_ > 0.35f) return kWHalf;  // and contented, half shut
  if (greet_ > 0.0f) return std::fmod(time_, 1.0f) < 0.5f ? kWMeowA : kWMeowB;  // a meow hello
  if (spIdle_ >= kWIBlep) return woodiesIdlePose(spIdle_, spIdleT_);
  return kWSit;
}

void DustyPattern::drawWoodies(M5Canvas& c, float x, float y, float rb, float pulse) {
  Pixels px = pixelsOf(c);
  const fx::CritterStage stage = fx::critterStage(critter);
  const bool asleep = critter.asleep;
  const float dim = asleep ? 0.75f : 1.0f - 0.2f * doze_;
  const bool kitten = stage == fx::CritterStage::Grub;
  const bool grown = stage == fx::CritterStage::Elder;
  const woodies::Sprite& sit = kitten ? woodies::kKitten : woodies::kAdult;
  const paws::Rig& rig = kitten ? woodies::kKittenRig : woodies::kAdultRig;
  const paws::Face& face = kitten ? woodies::kKittenFace : woodies::kAdultFace;
  const float tall = kitten ? 2.3f : (stage == fx::CritterStage::Moth ? 2.3f : 2.5f);
  const float feetY = y + rb * 1.4f;
  const float k = rb * tall / sit.h * (1.0f + 0.015f * pulse);

  if (!drawingGuest_) {
    // His quiet routines, every 12 to 20 s: the blep, a nap on the couch, a
    // slow blink, a groom, a stretch, a meow, standing to look about.
    // For previews (STOPWATCH_SETTING_woodIdle=<n>, never saved on a watch):
    // the routines from kIdles[n] on, in order, the first after 3 s.
    static const int scripted = platform::loadSetting("woodIdle", -1);
    static int scriptedNext = scripted;
    if (scripted >= 0 && spIdleAt_ > 13.0f && time_ < 3.0f) spIdleAt_ = 3.0f;
    if (spIdle_ >= kWIBlep) {
      spIdleT_ += dt_;
      if (spIdleT_ > woodiesIdleFor(spIdle_) || asleep || act_ != Act::None || prop_ != Prop::None) spIdle_ = -1;
    } else if (time_ > spIdleAt_ && !music_ && act_ == Act::None && prop_ == Prop::None && !asleep) {
      const uint32_t h = hash(static_cast<uint32_t>(time_ * 10.0f) + critter.seed);
      static constexpr int kIdles[8] = {kWIBlep, kWICouch, kWIBlink, kWIGroom, kWIMeow, kWIBlep, kWIStretch, kWIStand};
      int idle = scripted >= 0 ? kIdles[scriptedNext++ % 8] : kIdles[h % 8];
      if (kitten && idle == kWIBlep) idle = kWIBlink;  // the blep is a grown-up's
      spIdle_ = idle, spIdleT_ = 0.0f;
      if (idle == kWIMeow && !party_) sound::play(fx::Sound::Meow, voiceOf(stage), critter.seed);
      spIdleAt_ = time_ + (scripted >= 0 ? 1.5f : 12.0f + (h >> 8) % 9);
    }
    const int want = woodiesPoseNow();
    if (want != spPose_) {
      spFrom_ = spFade_ >= 0.5f ? spPose_ : spFrom_;
      spPose_ = want, spFade_ = 0.0f;
    }
    spFade_ = clamp01(spFade_ + dt_ / 0.2f);
  }
  // A visiting Woodies joins in whatever the two pets play together (a hug
  // is his contented half-shut look: the cheek rub has a person's leg in it).
  static constexpr int kGuestPlays[fx::kPetPlays] = {kWHalf, kWToy, kWStretch, kWToy};
  const int guestPose = play_ >= 0 && !asleep ? kGuestPlays[play_ % fx::kPetPlays] : kWSit;
  const int now = drawingGuest_ ? guestPose : spPose_;
  const int was = drawingGuest_ ? guestPose : spFrom_;
  const float fade = drawingGuest_ ? 1.0f : spFade_;

  // The sitting body bends a little: his head toward what he looks at, a
  // slow sway, ear twitches, the tip of his long tail, a jaw that chews.
  // He holds very still for the slow blink and the meows.
  PawsPose pose;
  const float awake = asleep ? 0.0f : 1.0f;
  const bool giggle = reaction_ > 0.0f && last_ == fx::CritterReaction::Giggle;
  const float still = now == kWHalf || now == kWClosed ? 0.3f : 1.0f;
  pose.sway = (music_ && !asleep ? 0.035f * std::sin(danceT_) : 0.008f * std::sin(time_ * 0.6f)) * still;
  pose.headAng = awake * still * (0.04f * std::sin(time_ * 0.7f) + 0.07f * gazeX_ + (music_ ? 0.06f * std::sin(danceT_ * 2.0f) : 0.0f));
  if (asleep) pose.headAng = 0.04f;
  pose.headDY = awake * still * (-2.5f * pulse + 1.2f * std::sin(time_ * 1.7f)) + (asleep ? 3.0f : 0.0f);
  const float tw = std::fmod(time_, 5.3f), tw2 = std::fmod(time_ + 2.2f, 6.7f);
  pose.partAng[0] = awake * (-0.14f * (tw < 0.25f ? std::sin(tw / 0.25f * kPi) : 0.0f) - 0.02f * pulse);
  pose.partAng[1] = awake * (0.14f * (tw2 < 0.25f ? std::sin(tw2 / 0.25f * kPi) : 0.0f) + 0.02f * pulse);
  const float flick = 1.2f + (music_ ? 1.5f : 0.0f) + 3.0f * happy_;
  pose.partAng[3] = (kitten ? 0.2f : 0.12f) * std::sin(time_ * flick) * (asleep ? 0.2f : 1.0f);
  if (!asleep && (chewing_ || singAlong_ > 0.3f) && now == kWSit) {
    pose.jawDY = singAlong_ > 0.3f ? 2.5f + 1.5f * std::fabs(std::sin(time_ * 5.0f)) : 1.5f + 1.5f * std::sin(time_ * 16.0f);
  }
  const float breathe = 1.0f + 0.015f * std::sin(time_ * 1.6f) - 0.035f * pulse + 0.015f * happy_ * std::sin(time_ * 9.0f);

  // A soft cushion under him, at home.
  if (inNest_) {
    const float w = rb * (kitten ? 0.95f : 1.15f);
    c.fillEllipse(I(x), I(feetY), I(w), I(rb * 0.2f), to565({0.3f * dim, 0.1f * dim, 0.2f * dim}));
    c.fillEllipse(I(x), I(feetY - rb * 0.04f), I(w * 0.9f), I(rb * 0.13f), to565({0.48f * dim, 0.18f * dim, 0.32f * dim}));
  }

  float dishX = 0.0f, dishY = 0.0f;
  bool dish = false;
  auto drawPose = [&](int p, float lo, float hi) {
    const woodies::Sprite& s = woodiesSprite(p, kitten, grown);
    float ky = breathe, ang = 0.0f;
    switch (p) {
      case kWStretch: ky = breathe - 0.02f * std::sin(time_ * 2.0f); break;  // a long, slow stretch
      case kWToy: ang = 0.02f * std::sin(time_ * 5.0f); break;               // a gentle tap
      case kWRub: ang = 0.025f * std::sin(time_ * 3.0f); break;              // the cheek rub
      case kWGroom: ky = breathe + 0.01f * std::sin(time_ * 7.0f); break;
      case kWFaucetDrink:
      case kWEatClose:
      case kWNap:
      case kWRelax:
      case kWBlep:
      case kWBlepBlink: ky = 1.0f + 0.008f * std::sin(time_ * 1.4f); break;  // the body kept still
      default: break;
    }
    const float ox = x - k * s.w * 0.5f, oy = feetY - k * ky * s.h;
    if (woodiesSits(p) && s.w == sit.w && s.h == sit.h) {
      blitRigged(px, s, rig, ox, oy, k, ky, pose, dim, lo, hi);  // same body, same bend: only the face changes
    } else {
      blitSprite(px, s, ox, oy, k, ky, ang, s.w * 0.5f, static_cast<float>(s.h), dim, lo, hi);
    }
    float u, v;
    if (woodiesDish(p, kitten, &u, &v)) dish = true, dishX = ox + k * u * s.w, dishY = oy + k * ky * v * s.h;
  };
  // (Two poses on one picture, as the kitten's sit and slow blink, don't dissolve.)
  if (fade < 1.0f && &woodiesSprite(was, kitten, grown) != &woodiesSprite(now, kitten, grown)) {
    drawPose(was, 0.0f, 1.0f - fade);
    drawPose(now, 1.0f - fade, 1.01f);
  } else {
    drawPose(now, 0.0f, 2.0f);
  }
  if (!drawingGuest_) spDish_ = dish && fade > 0.3f, spDishX_ = dishX, spDishY_ = dishY;

  // His mouth (for food at his mouth), from the rig while he sits.
  const bool sitting = woodiesSits(now) && (fade >= 1.0f || woodiesSits(was));
  if (sitting) {
    float rx, ry;
    rigPoint(sit, rig, pose, face.mouthX, face.mouthY + pose.jawDY, &rx, &ry);
    mouthX_ = x - k * sit.w * 0.5f + k * rx, mouthY_ = feetY - k * breathe * sit.h + k * breathe * ry;
  } else {
    mouthX_ = x, mouthY_ = feetY - k * sit.h * 0.7f;
  }

  // Drawn eyelids only on his open-eyed sit (the sheets draw the rest): a
  // quick blink, dozy lids, happy "^", shut asleep. The kitten's slow blink
  // is drawn this way too, as he has no picture for it.
  const bool lids = now == kWSit || (kitten && (now == kWHalf || now == kWClosed));
  if (!sitting || !lids) return;
  const woodies::Sprite& shown = woodiesSprite(now, kitten, grown);
  if (&shown != &sit) return;
  const float ox = x - k * sit.w * 0.5f, oy = feetY - k * breathe * sit.h;
  const float blink = blinkT_ >= 0.0f ? std::sin(clamp01(blinkT_ / 0.22f) * kPi) : 0.0f;
  const bool happyEyes = !asleep && giggle;
  float close = std::fmax(blink, 0.55f * clamp01(doze_ / 0.8f));
  if (kitten && now == kWHalf) close = std::fmax(close, 0.55f);
  if (kitten && now == kWClosed) close = 1.0f;
  if (happyEyes || asleep) close = 1.0f;
  for (int e = 0; e < 2; ++e) {
    float rx, ry;
    rigPoint(sit, rig, pose, face.eyeX[e], face.eyeY[e], &rx, &ry);
    const float ex = ox + k * rx, ey = oy + k * breathe * ry;
    const float erx = face.eyeRX[e] * k, ery = face.eyeRY[e] * k * breathe;
    if (close > 0.0f) {
      // Black fur over a green eye: the lid takes the charcoal of the fur
      // just above, so it reads as a lid, not a hole.
      Rgb fur = spriteColour(sit, face.eyeX[e], face.eyeY[e] - face.eyeRY[e] * 1.6f);
      fur = {std::fmax(fur.r, 0.16f) * dim, std::fmax(fur.g, 0.15f) * dim, std::fmax(fur.b, 0.18f) * dim};
      const Rgb lash{0.03f * dim, 0.03f * dim, 0.04f * dim};
      eyelid(px, ex, ey, erx, ery, pose.headAng + pose.sway, close, fur, lash);
      if (close >= 0.999f) closedEye(c, ex, ey + ery * 0.12f, erx * 0.8f, happyEyes, to565({0.45f * dim, 0.45f * dim, 0.5f * dim}));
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

// Before he's "hatched": a kitten in a cardboard box (WOODIES.md). At first
// just his ears and eyes over the edge; after a couple of taps his paws are
// on the edge; on the last ones he hops out over it. The box wiggles more
// with every tap. The three pictures are lined up on the box.
void DustyPattern::drawWoodiesBox(M5Canvas& c, float x, float y, float r, float pulse) {
  Pixels px = pixelsOf(c);
  const float pushed = critter.cracks / static_cast<float>(fx::kCritterHatchTaps);
  const float wig = std::sin(time_ * 2.0f) * 0.015f + std::sin(time_ * 23.0f) * (0.04f + 0.04f * pushed) * wobble_;
  const woodies::Sprite& peek = woodies::kBoxPeek;
  const float k = r * 2.4f / peek.w * (1.0f + 0.02f * pulse);
  const float bottom = y + r * 1.1f;
  const float ky = 1.0f + 0.03f * wobble_ * std::fabs(std::sin(time_ * 17.0f));
  auto put = [&](const woodies::Sprite& s, float lo, float hi) {
    blitSprite(px, s, x - k * s.w * 0.5f, bottom - k * ky * s.h, k, ky, wig, s.w * 0.5f, static_cast<float>(s.h), 1.0f,
               lo, hi);
  };
  // Each step dissolves into the next over about a sixth of a tap.
  const float paws = clamp01((pushed - 0.3f) * 6.0f), hop = clamp01((pushed - 0.7f) * 6.0f);
  if (hop > 0.0f) {
    if (hop < 1.0f) put(woodies::kBoxPaws, 0.0f, 1.0f - hop);
    put(woodies::kBoxHop, hop < 1.0f ? 1.0f - hop : 0.0f, 2.0f);
  } else if (paws > 0.0f) {
    if (paws < 1.0f) put(peek, 0.0f, 1.0f - paws);
    put(woodies::kBoxPaws, paws < 1.0f ? 1.0f - paws : 0.0f, 2.0f);
  } else {
    put(peek, 0.0f, 2.0f);
  }
}

// Found his yarn under the bush: a little pounce, then a gentle tap at it.
void DustyPattern::drawWoodiesToy(M5Canvas& c, float x, float y, float size, float t) {
  Pixels px = pixelsOf(c);
  const bool kitten = fx::critterStage(critter) == fx::CritterStage::Grub;
  const woodies::Sprite& sit = kitten ? woodies::kKitten : woodies::kAdult;
  const float k = size / sit.h;
  const woodies::Sprite& s = woodiesSprite(kWToy, kitten, false);
  const float hop = std::sin(clamp01(t / 0.4f) * kPi);
  const float ox = x - k * s.w * 0.5f, oy = y - k * s.h - hop * size * 0.15f;
  blitSprite(px, s, ox, oy, k, 1.0f, 0.02f * std::sin(t * 6.0f), s.w * 0.5f, static_cast<float>(s.h), 1.0f);
}

// ------------------------------------------------------ his pillow, at bed ---

namespace {
constexpr float kWoodiesIn = 0.9f, kWoodiesCurl = 0.9f;  // onto the pillow, then curling up
// The pillow's middle in each bedtime picture, as a share of its width, and
// its width in sprite pixels (pet_sprites.py sizes the two pillows to match).
constexpr float kStandPillowU = 0.556f, kSleepPillowU = 0.498f, kPillowW = 277.0f;
}  // namespace

// Bedtime (the owner's sheet): he steps onto the pillow by your head and
// curls up there asleep. The kitten walks in and curls up on a drawn one.
// flyT_ is seconds since he fell asleep on screen.
bool DustyPattern::drawWoodiesBedtime(M5Canvas& c, float cx, float cy, float R, float bx, float by, float rb,
                                      float pulse) {
  if (!critter.asleep || kind_ != fx::kPetKindWoodies) return false;
  if (fx::critterStage(critter) == fx::CritterStage::Egg) return false;
  (void)bx, (void)by, (void)rb;
  Pixels px = pixelsOf(c);
  const bool kitten = fx::critterStage(critter) == fx::CritterStage::Grub;
  const float t = flyT_ < 0.0f ? 99.0f : flyT_;
  const float in = ease(clamp01(t / kWoodiesIn));
  const float curl = clamp01((t - kWoodiesIn) / kWoodiesCurl);
  const float breathe = 1.0f + 0.015f * std::sin(time_ * 1.4f) + 0.01f * pulse;
  const float bottom = cy + R * 0.45f;
  const woodies::Sprite& standS = kitten ? woodies::kKWalk : woodies::kBedStand;
  const woodies::Sprite& sleepS = kitten ? woodies::kKSleep : woodies::kBedSleep;
  const float k = kitten ? R * 0.85f / sleepS.w : R * 1.0f / kPillowW;
  if (kitten) {
    // A plum pillow, like the grown-up's.
    c.fillEllipse(I(cx), I(bottom - R * 0.05f), I(R * 0.55f), I(R * 0.14f), to565({0.32f, 0.08f, 0.18f}));
    c.fillEllipse(I(cx), I(bottom - R * 0.09f), I(R * 0.5f), I(R * 0.1f), to565({0.5f, 0.15f, 0.3f}));
  }
  auto put = [&](const woodies::Sprite& s, float u, float ky, float dx, float lo, float hi) {
    const float sk = kitten && &s == &standS ? k * 0.8f : k;
    blitSprite(px, s, cx + dx - sk * s.w * u, bottom - R * (kitten ? 0.07f : 0.0f) - sk * ky * s.h, sk, ky, 0.0f,
               s.w * u, static_cast<float>(s.h), 0.6f + 0.4f * in, lo, hi);
  };
  const float su = kitten ? 0.5f : kStandPillowU, lu = kitten ? 0.5f : kSleepPillowU;
  // The kitten walks in from the right; the grown-up fades in on his pillow.
  const float dx = kitten ? (1.0f - in) * R * 0.8f : 0.0f;
  if (curl <= 0.0f) {
    put(standS, su, 1.0f, dx, kitten ? 0.0f : 1.0f - in, 2.0f);
  } else if (curl < 1.0f) {
    put(standS, su, 1.0f, 0.0f, 0.0f, 1.0f - curl);
    put(sleepS, lu, breathe, 0.0f, 1.0f - curl, 1.01f);
  } else {
    put(sleepS, lu, breathe, 0.0f, 0.0f, 2.0f);
    for (int i = 0; i < 3; ++i) {
      const float w = std::fmod(time_ * 0.3f + i / 3.0f, 1.0f);
      os::text(c, w < 0.5f ? &fonts::FreeSans9pt7b : &fonts::FreeSans12pt7b, os::hsv(0.6f, 0.3f, 0.9f * (1.0f - w)),
               "z", cx + R * (0.22f + 0.1f * w), bottom - k * sleepS.h * 0.75f - R * 0.25f * w);
    }
  }
  return true;
}
