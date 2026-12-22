// Timber, the family's dog (Kids Puck update 21). Included at the bottom of
// DustyPattern.cpp after LadyPaint.inc, so he shares Paws's and Lady's
// helpers (blitSprite, blitRigged, eyelid, closedEye, the pose fades). The
// same pet underneath: care, growing up, tricks, visits.
//
// The owner's design (December 2026, kids-puck/timber/TIMBER.md): an 80 lb
// dog, mostly black, tan brow spots and cheeks, cream chest and paws, warm
// brown eyes, floppy black ears, a muzzle that greys with age, and his red
// paisley bandanna at every age. He pops out of a cardboard box as a puppy.
// Eats dog food and snacks, chews carrots. Fetches balls, flying discs and
// sticks. His wild rumpus: bouncing, pouncing, the play bow. He howls with
// his people and jumps up so they can hold his front paws. When he listens
// his ear bases perk while the tips stay floppy, then he tilts his head to
// his own left (the viewer's right). Bedtime: curled up on his grey bed.
//
// Drawn from the six sheets in timber/ (made into sprites by
// tools/pet_sprites.py timber). He sits as a rigged picture (head tilt,
// ears, tail, jaw, blinking) and changes pose for what he does, the old
// pose dissolving into the new over a fifth of a second, as Lady does.

namespace {

enum TimberPose : int {
  kTSit, kTListen, kTEat, kTDrink, kTCarrot, kTSnack, kTRun, kTChase, kTBall, kTDisc, kTStick, kTStickDrop,
  kTCouch, kTBounce, kTBow, kTPawsUp, kTHush, kTHowl, kTStand, kTPerk, kTTilt, kTCount
};

bool timberSits(int pose) { return pose == kTSit || pose == kTListen; }

// The puppy has fewer pictures, so some share one. Eating and drinking he
// does sitting, with the food at his mouth.
const timber::Sprite& timberSprite(int pose, bool puppy, bool grown) {
  if (puppy) {
    switch (pose) {
      case kTRun:
      case kTChase:
      case kTCouch:
      case kTBounce:
      case kTStand: return timber::kPWalk;
      case kTBall:
      case kTDisc:
      case kTStick:
      case kTStickDrop:
      case kTBow: return timber::kPBall;
      case kTPawsUp:
      case kTHush:
      case kTHowl: return timber::kPHowl;
      default: return timber::kPuppy;
    }
  }
  switch (pose) {
    case kTEat: return timber::kEat;
    case kTDrink: return timber::kDrink;
    case kTCarrot: return timber::kCarrot;
    case kTSnack: return timber::kSnack;
    case kTRun: return timber::kRun;
    case kTChase: return timber::kChase;
    case kTBall: return timber::kBallMouth;
    case kTDisc: return timber::kDisc;
    case kTStick: return timber::kStick;
    case kTStickDrop: return timber::kStickDrop;
    case kTCouch: return timber::kCouch;
    case kTBounce: return timber::kBounce;
    case kTBow: return timber::kBow;
    case kTPawsUp: return timber::kPawsUp;
    case kTHush: return timber::kHush;
    case kTHowl: return timber::kHowl;
    case kTStand: return grown ? timber::kStand : timber::kYoung;  // his grey muzzle once grown
    case kTPerk: return timber::kPerk;  // the owner's motion keys (sheet 5)
    case kTTilt: return timber::kTilt;
    default: return timber::kAdult;
  }
}

// Where a pose's own food or dish sits, as a share of its picture.
bool timberDish(int pose, bool puppy, float* u, float* v) {
  if (puppy) return false;
  switch (pose) {
    case kTEat: *u = 0.25f, *v = 0.88f; return true;
    case kTDrink: *u = 0.26f, *v = 0.88f; return true;
    case kTCarrot: *u = 0.36f, *v = 0.6f; return true;
    case kTSnack: *u = 0.55f, *v = 0.05f; return true;
    default: return false;
  }
}

constexpr float kListenFor = 2.6f;  // a listen: ears up, head on one side, back

}  // namespace

// What he's doing now, as a pose.
int DustyPattern::timberPoseNow() const {
  if (critter.asleep) return kTSit;
  switch (prop_) {
    case Prop::Food:
      // Dog food from his bowl, a carrot held in his paws, and a snack he
      // catches out of the air, then chews.
      if (propFood_ == dustyprops::kTimberFood0) return kTEat;
      if (propFood_ == dustyprops::kTimberFood0 + 2) return kTCarrot;
      return propT_ < 0.8f ? kTSnack : kTSit;
    case Prop::Glass:
    case Prop::Bottle: return kTDrink;
    default: break;
  }
  if (act_ == Act::Trick) {
    // His tricks: paws up to hold, the play bow, a howl, a disc catch.
    switch (actWhich_ % 4) {
      case 0: return kTPawsUp;
      case 1: return kTBow;
      case 2: return actT_ < 0.7f ? kTHush : kTHowl;  // lips in a little "oo" first
      default: return kTDisc;
    }
  }
  if (play_ >= 0) {
    // Update 25: on a visit he sits for the hug and catches a disc, his
    // fuller pictures, so he isn't skinny beside the others' big bodies.
    static constexpr int kPlays[fx::kPetPlays] = {kTSit, kTDisc, kTBounce, kTChase};
    return kPlays[play_ % fx::kPetPlays];
  }
  if (act_ != Act::None) return kTSit;
  // Fetch while he sings: off after it, the catch, and back with it.
  if (singing_ > 0.0f) {
    static constexpr int kFetch[6] = {kTRun, kTChase, kTBall, kTDisc, kTStick, kTStickDrop};
    return kFetch[static_cast<int>(time_ / 0.8f) % 6];
  }
  // Someone singing: he howls along (TIMBER.md: "howls with his owners").
  if (singAlong_ > 0.3f) return std::fmod(time_, 4.0f) < 0.6f ? kTHush : kTHowl;
  if (party_ && hop_ > 0.55f) return kTBounce;  // the disco: he bounces on the beat
  if (listenT_ >= 0.0f) {
    // Grown, from the owner's keys: the ear bases perk, then his head goes
    // over to his own left, then back through the perk. The puppy bends
    // its one sitting picture the same way.
    if (fx::critterStage(critter) == fx::CritterStage::Grub) return kTListen;
    if (listenT_ < 0.45f || listenT_ > kListenFor - 0.45f) return kTPerk;
    return kTTilt;
  }
  if (music_) {
    // His wild rumpus to music: a bounce, the play bow, up on his paws.
    static constexpr int kDance[4] = {kTSit, kTBounce, kTBow, kTPawsUp};
    return kDance[static_cast<int>(std::floor(danceT_ / kPi)) & 3];
  }
  if (reaction_ > 0.0f && last_ == fx::CritterReaction::Giggle) return kTBow;
  if (greet_ > 0.0f) return kTPawsUp;
  if (spIdle_ >= 0) return spIdle_;
  return kTSit;
}

void DustyPattern::drawTimber(M5Canvas& c, float x, float y, float rb, float pulse) {
  Pixels px = pixelsOf(c);
  const fx::CritterStage stage = fx::critterStage(critter);
  const bool asleep = critter.asleep;
  const float dim = asleep ? 0.75f : 1.0f - 0.2f * doze_;
  const bool puppy = stage == fx::CritterStage::Grub;
  const bool grown = stage == fx::CritterStage::Elder;
  const timber::Sprite& sit = puppy ? timber::kPuppy : timber::kAdult;
  const paws::Rig& rig = puppy ? timber::kPuppyRig : timber::kAdultRig;
  const paws::Face& face = puppy ? timber::kPuppyFace : timber::kAdultFace;
  // Update 25 (the owner: "Timber is too small next to the other animals ...
  // mostly during the visits"): his standing play poses were slim, so on a
  // visit, as host or guest, he sits for the hug and is drawn 1.12 times; at home a little bigger (1.08).
  const float visitBig = drawingGuest_ || hosting() ? 1.12f : 1.08f;
  const float tall = visitBig * (puppy ? 2.45f : (stage == fx::CritterStage::Moth ? 2.35f : 2.5f));
  const float feetY = y + rb * 1.4f;
  const float k = rb * tall / sit.h * (1.0f + 0.02f * pulse);

  if (!drawingGuest_) {
    // He listens when music starts, and now and then on his own; between,
    // a stand and a look about, or up on the couch.
    if (music_ && !heardMusic_ && listenT_ < 0.0f && !asleep) listenT_ = 0.0f;
    heardMusic_ = music_;
    if (listenT_ >= 0.0f) {
      listenT_ += dt_;
      if (listenT_ > kListenFor || asleep || act_ != Act::None || prop_ != Prop::None) listenT_ = -1.0f;
    }
    if (spIdle_ >= 0) {
      spIdleT_ += dt_;
      if (spIdleT_ > 3.2f) spIdle_ = -1;
    } else if (time_ > spIdleAt_ && !music_ && act_ == Act::None && prop_ == Prop::None && !asleep) {
      const uint32_t h = hash(static_cast<uint32_t>(time_ * 10.0f) + critter.seed);
      static constexpr int kIdles[4] = {kTListen, kTStand, kTCouch, kTListen};
      const int idle = kIdles[h % 4];
      if (idle == kTListen) {
        listenT_ = 0.0f;
      } else {
        spIdle_ = idle, spIdleT_ = 0.0f;
      }
      spIdleAt_ = time_ + 14.0f + (h >> 8) % 10;
    }
    const int want = timberPoseNow();
    if (want != spPose_) {
      spFrom_ = spFade_ >= 0.5f ? spPose_ : spFrom_;
      spPose_ = want, spFade_ = 0.0f;
    }
    spFade_ = clamp01(spFade_ + dt_ / 0.2f);
  }
  // A visiting Timber joins in whatever the two pets play together.
  static constexpr int kGuestPlays[fx::kPetPlays] = {kTSit, kTDisc, kTBounce, kTChase};
  const int guestPose = play_ >= 0 && !asleep ? kGuestPlays[play_ % fx::kPetPlays] : kTSit;
  const int now = drawingGuest_ ? guestPose : spPose_;
  const int was = drawingGuest_ ? guestPose : spFrom_;
  const float fade = drawingGuest_ ? 1.0f : spFade_;

  // The sitting pose bends: head toward what he looks at, bobbing to the
  // beat, a tail that wags (faster when he's happy), a jaw that chews. For
  // a listen (TIMBER.md), the torso stays still: the ear bases lift first,
  // then the head goes over to his left, the viewer's right.
  PawsPose pose;
  const float awake = asleep ? 0.0f : 1.0f;
  const bool giggle = reaction_ > 0.0f && last_ == fx::CritterReaction::Giggle;
  const float lt = drawingGuest_ || !puppy ? -1.0f : listenT_;
  const float out = lt >= 0.0f ? clamp01((kListenFor - lt) / 0.45f) : 0.0f;
  const float perk = lt >= 0.0f ? ease(clamp01(lt / 0.35f)) * out : 0.0f;
  const float tilt = lt >= 0.0f ? ease(clamp01((lt - 0.3f) / 0.5f)) * out : 0.0f;
  pose.sway = music_ && !asleep ? 0.04f * std::sin(danceT_) : 0.01f * std::sin(time_ * 0.7f);
  pose.sway *= 1.0f - tilt;
  pose.headAng = awake * ((0.05f * std::sin(time_ * 0.83f) + 0.08f * gazeX_ +
                           (music_ ? 0.07f * std::sin(danceT_ * 2.0f) : 0.0f)) * (1.0f - tilt) +
                          -0.24f * tilt);
  if (asleep) pose.headAng = 0.05f;
  pose.headDY = awake * (-3.0f * pulse + 1.5f * std::sin(time_ * 1.9f) - 3.0f * perk) + (asleep ? 3.0f : 0.0f);
  const float tw = std::fmod(time_, 6.1f), tw2 = std::fmod(time_ + 2.7f, 7.3f);
  pose.partAng[0] = awake * (-0.12f * (tw < 0.3f ? std::sin(tw / 0.3f * kPi) : 0.0f) - 0.03f * pulse + 0.28f * perk);
  pose.partAng[1] = awake * (0.12f * (tw2 < 0.3f ? std::sin(tw2 / 0.3f * kPi) : 0.0f) + 0.03f * pulse - 0.28f * perk);
  const float wag = 2.0f + (music_ ? 3.0f : 0.0f) + 8.0f * happy_ + (greet_ > 0.0f ? 6.0f : 0.0f);
  pose.partAng[3] = (puppy ? 0.22f : 0.14f) * std::sin(time_ * wag) * (asleep ? 0.2f : 1.0f);
  if (!asleep && (chewing_ || singAlong_ > 0.3f)) {
    pose.jawDY = singAlong_ > 0.3f ? 3.0f + 2.0f * std::fabs(std::sin(time_ * 5.0f)) : 2.0f + 2.0f * std::sin(time_ * 16.0f);
  }
  const float breathe = 1.0f + 0.02f * std::sin(time_ * 1.9f) - 0.045f * pulse + 0.02f * happy_ * std::sin(time_ * 9.0f);

  // His grey bed under him, at home.
  if (inNest_) {
    const float w = rb * (puppy ? 1.05f : 1.25f);
    c.fillEllipse(I(x), I(feetY), I(w), I(rb * 0.22f), to565({0.22f * dim, 0.22f * dim, 0.25f * dim}));
    c.fillEllipse(I(x), I(feetY - rb * 0.04f), I(w * 0.9f), I(rb * 0.14f), to565({0.38f * dim, 0.37f * dim, 0.4f * dim}));
  }

  float dishX = 0.0f, dishY = 0.0f;
  bool dish = false;
  auto drawPose = [&](int p, float lo, float hi) {
    const timber::Sprite& s = timberSprite(p, puppy, grown);
    float ky = breathe, lift = 0.0f, ang = 0.0f;
    switch (p) {
      case kTBounce: lift = 0.28f * std::fabs(std::sin(time_ * 4.5f)); ky = 1.0f; break;  // boing, boing
      case kTRun:
      case kTChase: lift = 0.08f * std::fabs(std::sin(time_ * 8.0f)); ang = 0.03f * std::sin(time_ * 8.0f); break;
      case kTDisc: lift = 0.18f * std::fabs(std::sin(time_ * 3.0f)); ky = 1.0f; break;
      case kTPawsUp: ang = 0.03f * std::sin(time_ * 3.0f); break;
      case kTBow: ky = breathe - 0.03f * std::fabs(std::sin(time_ * 4.0f)); ang = 0.02f * std::sin(time_ * 4.0f); break;
      case kTHowl: ky = breathe + 0.025f * std::sin(time_ * 3.0f); break;  // the long "aroooo"
      case kTBall:
      case kTStick: ang = 0.04f * std::sin(time_ * 6.0f); break;  // a proud shake
      default: break;
    }
    const float ox = x - k * s.w * 0.5f, oy = feetY - k * ky * s.h - lift * rb;
    if (timberSits(p) && &s == &sit) {
      blitRigged(px, s, rig, ox, oy, k, ky, pose, dim, lo, hi);
    } else {
      blitSprite(px, s, ox, oy, k, ky, ang, s.w * 0.5f, static_cast<float>(s.h), dim, lo, hi);
    }
    float u, v;
    if (timberDish(p, puppy, &u, &v)) dish = true, dishX = ox + k * u * s.w, dishY = oy + k * ky * v * s.h;
  };
  if (fade < 1.0f && was != now && !(timberSits(was) && timberSits(now))) {
    drawPose(was, 0.0f, 1.0f - fade);
    drawPose(now, 1.0f - fade, 1.01f);
  } else {
    drawPose(now, 0.0f, 2.0f);
  }
  if (!drawingGuest_) spDish_ = dish && fade > 0.3f, spDishX_ = dishX, spDishY_ = dishY;

  const bool sitting = timberSits(now) && (fade >= 1.0f || timberSits(was));
  if (sitting) {
    float rx, ry;
    rigPoint(sit, rig, pose, face.mouthX, face.mouthY + pose.jawDY, &rx, &ry);
    mouthX_ = x - k * sit.w * 0.5f + k * rx, mouthY_ = feetY - k * breathe * sit.h + k * breathe * ry;
  } else {
    mouthX_ = x, mouthY_ = feetY - k * sit.h * 0.7f;
  }

  // Eyes on the sitting pose: blinks, happy "^", dozy lids, shut asleep.
  if (!sitting) return;
  const float ox = x - k * sit.w * 0.5f, oy = feetY - k * breathe * sit.h;
  const float blink = blinkT_ >= 0.0f ? std::sin(clamp01(blinkT_ / 0.22f) * kPi) : 0.0f;
  const bool happyEyes = !asleep && (happy_ > 0.5f || giggle);
  float close = std::fmax(blink, 0.55f * clamp01(doze_ / 0.8f));
  if (happyEyes || asleep) close = 1.0f;
  for (int e = 0; e < 2; ++e) {
    float rx, ry;
    rigPoint(sit, rig, pose, face.eyeX[e], face.eyeY[e], &rx, &ry);
    const float ex = ox + k * rx, ey = oy + k * breathe * ry;
    const float erx = face.eyeRX[e] * k, ery = face.eyeRY[e] * k * breathe;
    if (close > 0.0f) {
      Rgb fur = spriteColour(sit, face.eyeX[e], face.eyeY[e] - face.eyeRY[e] * 1.6f);
      fur = {fur.r * dim, fur.g * dim, fur.b * dim};
      const Rgb lash{0.08f * dim, 0.06f * dim, 0.05f * dim};
      eyelid(px, ex, ey, erx, ery, pose.headAng + pose.sway, close, fur, lash);
      if (close >= 0.999f) closedEye(c, ex, ey + ery * 0.12f, erx * 0.8f, happyEyes, to565({0.55f * dim, 0.42f * dim, 0.3f * dim}));
    }
    if (happy_ > 0.1f && !asleep) {
      const float h = clamp01(happy_);
      px.glow(ex + (e == 0 ? -erx * 0.6f : erx * 0.6f), ey + erx * 1.6f, erx * 0.9f, {0.3f * h, 0.07f * h, 0.12f * h});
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

// Before he's "hatched": a cardboard box with a puppy peeking over the top
// (TIMBER.md). It wiggles, more with every tap, and halfway there he pops
// up with his paws on the edge.
void DustyPattern::drawTimberBox(M5Canvas& c, float x, float y, float r, float pulse) {
  Pixels px = pixelsOf(c);
  const float pushed = critter.cracks / static_cast<float>(fx::kCritterHatchTaps);
  const float wig = std::sin(time_ * 2.0f) * 0.02f + std::sin(time_ * 23.0f) * (0.05f + 0.05f * pushed) * wobble_;
  const timber::Sprite& peek = timber::kBoxPeek;
  const float k = r * 3.0f / peek.w * (1.0f + 0.02f * pulse);
  const float bottom = y + r * 1.1f;
  const float ky = 1.0f + 0.04f * wobble_ * std::fabs(std::sin(time_ * 17.0f));
  // Halfway: the peek dissolves into the pop over a third of a second.
  const float pop = clamp01((pushed - 0.45f) * 6.0f);
  auto put = [&](const timber::Sprite& s, float lo, float hi) {
    blitSprite(px, s, x - k * s.w * 0.5f, bottom - k * ky * s.h, k, ky, wig, s.w * 0.5f, static_cast<float>(s.h), 1.0f,
               lo, hi);
  };
  if (pop <= 0.0f) {
    put(peek, 0.0f, 2.0f);
  } else if (pop < 1.0f) {
    put(peek, 0.0f, 1.0f - pop);
    put(timber::kBoxPop, 1.0f - pop, 1.01f);
  } else {
    put(timber::kBoxPop, 0.0f, 2.0f);
  }
}

// Found his ball behind the bush: he dashes for it, and comes up with it.
void DustyPattern::drawTimberFetch(M5Canvas& c, float x, float y, float size, float t) {
  Pixels px = pixelsOf(c);
  const bool puppy = fx::critterStage(critter) == fx::CritterStage::Grub;
  const bool grown = fx::critterStage(critter) == fx::CritterStage::Elder;
  const timber::Sprite& sit = puppy ? timber::kPuppy : timber::kAdult;
  const float k = size / sit.h;
  const int pose = t < 0.45f ? kTChase : kTBall;
  const timber::Sprite& s = timberSprite(pose, puppy, grown);
  const float hop = pose == kTChase ? std::sin(clamp01(t / 0.45f) * kPi) : 0.0f;
  const float land = t > 0.45f ? std::exp(-(t - 0.45f) * 6.0f) * std::sin((t - 0.45f) * 20.0f) : 0.0f;
  const float ky = 1.0f - 0.06f * land;
  const float ox = x - k * s.w * 0.5f, oy = y - k * ky * s.h - hop * size * 0.25f;
  blitSprite(px, s, ox, oy, k, ky, 0.0f, s.w * 0.5f, static_cast<float>(s.h), 1.0f);
}

// --------------------------------------------------------- his grey bed ---

namespace {
constexpr float kTimberIn = 0.9f, kTimberCurl = 0.9f;  // onto the bed, then curling up
}  // namespace

// Bedtime (the owner's sheet): he steps onto his big grey bed, turns, and
// curls up there asleep. The puppy trots in and curls up on a small one.
// flyT_ is seconds since he fell asleep on screen.
bool DustyPattern::drawTimberBedtime(M5Canvas& c, float cx, float cy, float R, float bx, float by, float rb,
                                     float pulse) {
  if (!critter.asleep || kind_ != fx::kPetKindTimber) return false;
  if (fx::critterStage(critter) == fx::CritterStage::Egg) return false;
  (void)bx, (void)by, (void)rb;
  Pixels px = pixelsOf(c);
  const bool puppy = fx::critterStage(critter) == fx::CritterStage::Grub;
  const float t = flyT_ < 0.0f ? 99.0f : flyT_;
  const float in = ease(clamp01(t / kTimberIn));
  const float curl = clamp01((t - kTimberIn) / kTimberCurl);
  const float breathe = 1.0f + 0.015f * std::sin(time_ * 1.4f) + 0.01f * pulse;
  const float bottom = cy + R * 0.45f;
  const timber::Sprite& standS = puppy ? timber::kPWalk : timber::kBedStand;
  const timber::Sprite& sleepS = puppy ? timber::kPSleep : timber::kBedSleep;
  const float k = (puppy ? R * 0.95f : R * 1.35f) / sleepS.w;
  if (puppy) {
    // His little bed.
    c.fillEllipse(I(cx), I(bottom - R * 0.04f), I(R * 0.55f), I(R * 0.13f), to565({0.22f, 0.22f, 0.25f}));
    c.fillEllipse(I(cx), I(bottom - R * 0.07f), I(R * 0.48f), I(R * 0.08f), to565({0.38f, 0.37f, 0.4f}));
  }
  auto put = [&](const timber::Sprite& s, float ky, float dx, float lo, float hi) {
    const float sk = &s == &standS && puppy ? k * 0.75f : k;
    blitSprite(px, s, cx + dx - sk * s.w * 0.5f, bottom - R * (puppy ? 0.05f : 0.0f) - sk * ky * s.h, sk, ky, 0.0f,
               s.w * 0.5f, static_cast<float>(s.h), 0.6f + 0.4f * in, lo, hi);
  };
  // The puppy trots in from the right; the grown-up's bed is already there
  // and he settles onto it, fading in.
  const float dx = puppy ? (1.0f - in) * R * 0.8f : 0.0f;
  if (curl <= 0.0f) {
    put(standS, 1.0f, dx, puppy ? 0.0f : 1.0f - in, 2.0f);
  } else if (curl < 1.0f) {
    put(standS, 1.0f, 0.0f, 0.0f, 1.0f - curl);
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
