// Included at the end of DustyPattern.cpp (after HiddenStart.inc).
//
// Update 27 (the owner: "bed could be specific to their pet whichever is
// selected. Bathe, brush teeth, read book, bed, count sheep" and "the tooth
// brushing could just be a toothbrush on the face of the pet without the
// mouth layout icon there ... It's just a quick activity for the game"):
// a bedtime routine with whichever pet lives on the watch, in its own
// pictures. Bedtime (112) runs every step and then opens Sleepy Sheep;
// Brush Teeth (99) is just the brushing. Each step is a few taps or rubs and
// moves on by itself if nobody does anything.
//
// Steps (actWhich_): 0 bath, 1 brush, 2 story, 3 bed.

namespace {

constexpr int kBathBubbles = 8;
constexpr float kBathMax = 12.0f;    // seconds before the bath ends by itself
constexpr float kBrushNeeds = 4.0f;  // seconds of scrubbing
constexpr float kBrushMax = 8.0f;
constexpr float kPageFor = 4.0f;     // seconds a story page waits for a tap
constexpr int kPages = 3;
constexpr float kBedFor = 6.0f;

int routineAsk = -1;       // the step to start on, asked by App
bool routineBrushOnly = false;
bool routineOnly = false;  // this run is only the brushing
bool sheepAsk = false;     // the routine is done: App opens Sleepy Sheep
// Bath bubbles: where each sits (as a share of the body) and when it popped.
float bubbleU[kBathBubbles] = {-0.9f, -0.45f, 0.0f, 0.5f, 0.95f, -0.65f, 0.25f, 0.75f};
float bubbleV[kBathBubbles] = {0.35f, 0.15f, 0.3f, 0.12f, 0.38f, -0.25f, -0.4f, -0.15f};
float bubblePop[kBathBubbles];
constexpr float kTallBubbleDrop = 0.15f;  // update 29: the taller pets' tub is lower
float scrubbed = 0.0f;     // brushing done, seconds
constexpr float kTowelFor = 2.0f;   // update 37: seconds in the towel after the bath
constexpr float kStoryIntro = 2.2f; // seconds with the book before the pages
constexpr float kYawnFor = 2.4f;    // seconds yawning before asleep
int page = 0;
float pageT = 0.0f;

}  // namespace

void DustyPattern::startRoutine(bool brushOnly) {
  routineAsk = brushOnly ? 1 : 0;
  routineBrushOnly = brushOnly;
}

bool DustyPattern::wantsSheep() {
  const bool now = sheepAsk;
  sheepAsk = false;
  return now;
}

// Called each frame from render: starts a step asked for.
void DustyPattern::runRoutineAsk() {
  if (routineAsk < 0) return;
  const int step = routineAsk;
  routineAsk = -1;
  if (!critter.hatched) {
    std::snprintf(reactText, sizeof(reactText), "hatch me first!");
    reaction_ = 3.0f;
    return;
  }
  critter.asleep = false;
  blanket_ = 0.0f;
  routineOnly = routineBrushOnly;
  startRoutineStep(step);
}

void DustyPattern::startRoutineStep(int step) {
  startAct(Act::Routine, step);
  reaction_ = 4.0f;
  const float voice = voiceOf(fx::critterStage(critter));
  switch (step) {
    case 0:
      towelAt_ = -1.0f;
      for (float& p : bubblePop) p = -1.0f;
      std::snprintf(reactText, sizeof(reactText), "bath time! pop the bubbles");
      sound::play(fx::Sound::Pop, 1.0f);
      break;
    case 1:
      scrubbed = 0.0f;
      std::snprintf(reactText, sizeof(reactText), "brush brush! rub my teeth");
      sound::play(voiced(fx::Sound::Chirp), voice, critter.seed);
      break;
    case 2:
      page = 0, pageT = 0.0f;
      std::snprintf(reactText, sizeof(reactText), "a story!");
      break;
    default:
      std::snprintf(reactText, sizeof(reactText), "night night!");
      react(fx::critterSleep(critter));
      std::snprintf(reactText, sizeof(reactText), "night night, %s!", name_);
      break;
  }
}

void DustyPattern::nextRoutineStep() {
  const int step = actWhich_;
  if (routineOnly || step >= 3) {
    act_ = Act::None;
    saveLife();
    if (!routineOnly) sheepAsk = true;
    if (routineOnly) {
      std::snprintf(reactText, sizeof(reactText), "sparkly teeth!");
      reaction_ = 3.0f;
      sound::play(fx::Sound::Tada, 1.0f);
      fx::critterPlay(critter);  // a little fun for it
    }
    return;
  }
  sound::play(fx::Sound::Ding, 1.0f);
  startRoutineStep(step + 1);
}

// The step's own time: advances and ends it.
void DustyPattern::runRoutine(float moved) {
  const float t = actT_;
  switch (actWhich_) {
    case 0: {
      int popped = 0;
      for (float p : bubblePop) popped += p >= 0.0f ? 1 : 0;
      if (popped >= kBathBubbles || t > kBathMax) {
        // Update 37: the pets drawn from pictures dry off in a towel first.
        if (spritePet() && towelAt_ < 0.0f && t > 0.6f) {
          towelAt_ = t;
          std::snprintf(reactText, sizeof(reactText), "all dry and cosy!");
          sound::play(fx::Sound::Ding, 1.2f);
        }
        if (t > 0.6f && (!spritePet() || t > towelAt_ + kTowelFor)) {
          critter.clean = 1.0f;
          nextRoutineStep();
        }
      }
      break;
    }
    case 1:
      // Rubbing the screen or wiggling the watch brushes; slowly by itself
      // too, so it always ends.
      scrubbed += dt_ * (moved > 0.0f ? 1.0f : 0.5f);
      if (scrubbed >= kBrushNeeds || t > kBrushMax) nextRoutineStep();
      break;
    case 2:
      if (spritePet() && t < kStoryIntro) break;  // update 37: the book opens first
      pageT += dt_;
      if (pageT > kPageFor) {
        pageT = 0.0f;
        if (++page >= kPages) {
          nextRoutineStep();
        } else {
          sound::play(fx::Sound::Tick, 1.0f);
        }
      }
      break;
    default:
      if (t > kBedFor) nextRoutineStep();
      break;
  }
}

// Taps and rubs for the step. Returns true if it took the touch.
bool DustyPattern::routineTouch(const FrameInfo& frame, float cx, float cy, float R, float bx, float by, float rb) {
  (void)cx, (void)cy;
  const TouchInfo& t = frame.touch;
  if (actWhich_ == 1 && t.down && prevX_ >= 0) {
    if (std::hypot(static_cast<float>(t.x - prevX_), static_cast<float>(t.y - prevY_)) > 1.5f) brushRub_ = 0.15f;
  }
  if (!touches_.tap()) return true;
  const float tx = touches_.x(), ty = touches_.y();
  switch (actWhich_) {
    case 0: {
      // The nearest bubble still there pops (small fingers: generous reach).
      int best = -1;
      float bestD = R * 0.36f;  // update 30: bigger bubbles, bigger reach
      for (int i = 0; i < kBathBubbles; ++i) {
        if (bubblePop[i] >= 0.0f) continue;
        const float d = std::hypot(tx - (bx + bubbleU[i] * rb), ty - (by + (bubbleV[i] + (spritePet() ? kTallBubbleDrop : 0.0f)) * rb));
        if (d < bestD) bestD = d, best = i;
      }
      if (best >= 0) {
        bubblePop[best] = actT_;
        platform::trail("bath pop %d", best);
        sound::play(fx::Sound::Pop, 0.9f + 0.05f * best);
        buzz::play(fx::Buzz::Tap);
      }
      break;
    }
    case 2:
      if (spritePet() && actT_ < kStoryIntro) break;
      pageT = kPageFor;  // the next page now
      break;
    default:
      break;
  }
  (void)R;
  return true;
}

// The bath in front of the pet and the toothbrush at its mouth (the story
// is drawn over everything; bed is the pet's own bedtime).
void DustyPattern::drawRoutineFront(M5Canvas& c, float cx, float cy, float R, float bx, float by, float rb) {
  const float t = actT_;
  Pixels px = pixelsOf(c);
  switch (actWhich_) {
    case 0: {
      // A tub across its middle: white with a blue rim, water on top.
      // Update 29 (the owner: "the bathtub doesn't cover the pet's feet"):
      // the pets drawn from pictures stand with their feet at by + 1.4 rb,
      // so their tub sits lower and deeper than Dusty's.
      const bool tall = spritePet();
      const bool drawn = spritePet();  // update 37: its own picture has the tub
      const float tw = rb * (tall ? 1.45f : 1.35f), top = by + rb * (tall ? 0.45f : 0.25f),
                  bot = by + rb * (tall ? 1.55f : 1.3f);
      for (int y = static_cast<int>(top); !drawn && y < static_cast<int>(bot); ++y) {
        const float k = (y - top) / (bot - top);
        const float half = tw * (1.0f - 0.25f * k * k);
        const uint16_t col = y < top + rb * 0.08f ? fx::hsv565(0.55f, 0.6f, 0.9f) : fx::hsv565(0.6f, 0.05f, 0.95f - 0.25f * k);
        c.drawFastHLine(static_cast<int>(bx - half), y, static_cast<int>(half * 2.0f), col);
      }
      if (!drawn) {  // feet
        fastdraw::circle(c, bx - tw * 0.7f, bot + rb * 0.04f, rb * 0.07f, fx::hsv565(0.12f, 0.6f, 0.85f));
        fastdraw::circle(c, bx + tw * 0.7f, bot + rb * 0.04f, rb * 0.07f, fx::hsv565(0.12f, 0.6f, 0.85f));
      }
      for (int i = 0; i < kBathBubbles; ++i) {
        if (towelAt_ >= 0.0f && bubblePop[i] < 0.0f) continue;  // drying off
        const float bxi = bx + bubbleU[i] * rb + std::sin(t * 1.3f + i) * rb * 0.04f;
        const float byi = by + (bubbleV[i] + (spritePet() ? kTallBubbleDrop : 0.0f)) * rb + std::sin(t * 1.7f + i * 2.0f) * rb * 0.03f;
        if (bubblePop[i] < 0.0f) {
          const float grow = clamp01((t - i * 0.15f) / 0.4f);
          drawBubble(c, bxi, byi, rb * (0.26f + 0.04f * (i % 3)) * grow, 0.5f + 0.06f * i);
        } else {
          const float s = t - bubblePop[i];
          if (s < 0.35f) {  // a pop: a ring of droplets
            for (int k = 0; k < 6; ++k) {
              const float a = k * kTwoPi / 6.0f;
              px.glow(bxi + std::cos(a) * rb * (0.1f + s * 0.8f), byi + std::sin(a) * rb * (0.1f + s * 0.8f), 4.0f,
                      {0.5f * (1.0f - s * 2.8f), 0.7f * (1.0f - s * 2.8f), 0.9f * (1.0f - s * 2.8f)});
            }
          }
        }
      }
      break;
    }
    case 1: {
      // The toothbrush, scrubbing side to side at its mouth.
      // Update 37: the pets drawn from pictures hold their own brush.
      const bool drawn = spritePet();
      const float mx = drawn ? mouthX_ : bx, my = drawn ? mouthY_ : by + rb * 0.2f;
      const bool rubbing = brushRub_ > 0.0f || moved_ > 0.0f;
      const float wig = std::sin(t * (rubbing ? 22.0f : 7.0f)) * rb * (rubbing ? 0.12f : 0.05f);
      const float hx = mx + wig, hy = my;
      if (!drawn) {
      fastdraw::wideLine(c, hx + rb * 0.1f, hy + rb * 0.02f, hx + rb * 0.85f, hy + rb * 0.32f, rb * 0.09f,
                         fx::hsv565(0.55f, 0.65f, 0.95f));
      c.fillRoundRect(static_cast<int>(hx - rb * 0.18f), static_cast<int>(hy - rb * 0.07f), static_cast<int>(rb * 0.32f),
                      static_cast<int>(rb * 0.1f), 3, fx::hsv565(0.55f, 0.65f, 0.95f));
      for (int i = 0; i < 6; ++i) {  // bristles
        c.drawFastVLine(static_cast<int>(hx - rb * 0.15f + i * rb * 0.05f), static_cast<int>(hy - rb * 0.15f),
                        static_cast<int>(rb * 0.08f), TFT_WHITE);
      }
      }
      // Foam grows as it's brushed.
      const float foam = clamp01(scrubbed / kBrushNeeds);
      for (int i = 0; !drawn && i < 7; ++i) {
        if (i > foam * 7.0f) break;
        const float a = i * 1.7f + t * 0.8f;
        drawBubble(c, mx + std::cos(a) * rb * 0.22f, my + std::sin(a) * rb * 0.12f, rb * (0.05f + 0.02f * (i % 3)), 0.55f);
      }
      // How far: a row of stars filling in.
      for (int i = 0; i < 5; ++i) {
        const bool lit = foam * 5.0f > i + 0.5f;
        fastdraw::circle(c, cx + (i - 2) * R * 0.11f, cy + R * 0.62f, lit ? R * 0.035f : R * 0.02f,
                         lit ? fx::hsv565(0.13f, 0.7f, 1.0f) : fx::hsv565(0.6f, 0.15f, 0.4f));
      }
      break;
    }
    default: break;
  }
}

// The bedtime story: three pages, a tap turns each.
void DustyPattern::drawStory(M5Canvas& c, float cx, float cy, float R) {
  c.fillScreen(fx::hsv565(0.67f, 0.7f, 0.12f));
  for (int i = 0; i < 20; ++i) {
    uint32_t h = static_cast<uint32_t>(i) * 2654435761u + 7u;
    h ^= h >> 13;
    const float a = (h & 1023) / 1024.0f * kTwoPi, d = R * (0.3f + 0.6f * ((h >> 10) & 255) / 255.0f);
    const float tw = 0.4f + 0.6f * std::fabs(std::sin(time_ * (0.7f + (h >> 20 & 7) * 0.2f) + i));
    fastdraw::circle(c, cx + std::cos(a) * d, cy + std::sin(a) * d, 1.0f + 1.5f * tw, fx::hsv565(0.13f, 0.3f, tw));
  }
  const float in = clamp01(pageT / 0.4f);
  char line[48];
  const char* a = "";
  const char* b = "";
  switch (page) {
    case 0:
      dustyprops::sleepyMoon(c, cx, cy - R * 0.2f, R * 0.28f * (0.8f + 0.2f * in), time_);
      a = "The moon came out";
      b = "and yawned a big yawn.";
      break;
    case 1:
      for (int i = 0; i < 5; ++i) {
        const float sa = -kPi * 0.5f + (i - 2) * 0.5f;
        holidayart::star(c, cx + std::cos(sa) * R * 0.38f, cy - R * 0.05f + std::sin(sa) * R * 0.38f,
                         R * (0.07f + 0.02f * std::sin(time_ * 3.0f + i)) * in, time_ * 0.3f,
                         fx::hsv565(0.13f, 0.6f, 1.0f));
      }
      a = "The stars sang";
      b = "a soft little song.";
      break;
    default:
      dustyprops::heart(c, cx, cy - R * 0.2f, R * 0.22f * (0.85f + 0.1f * std::sin(time_ * 2.5f)) * in, 0.95f, 1.0f);
      std::snprintf(line, sizeof(line), "Sweet dreams,");
      a = line;
      b = petNameText;
      break;
  }
  os::text(c, &fonts::FreeSansBold12pt7b, TFT_WHITE, a, cx, cy + R * 0.3f);
  os::text(c, &fonts::FreeSansBold12pt7b, fx::hsv565(0.13f, 0.4f, 1.0f), b, cx, cy + R * 0.45f);
  for (int i = 0; i < kPages; ++i) {
    fastdraw::circle(c, cx + (i - 1) * R * 0.09f, cy + R * 0.66f, i == page ? R * 0.03f : R * 0.018f,
                     i == page ? fx::hsv565(0.13f, 0.6f, 1.0f) : fx::hsv565(0.6f, 0.15f, 0.5f));
  }
}

// Update 37: the owner's bedtime sheets, one per pet (Lady, Paws, Timber,
// Woodies): bath, toothbrush, towel, story, yawn, asleep. Which one shows
// now, or -1 (Dusty, a guest, or not in the routine).
int DustyPattern::routinePose() const {
  if (act_ != Act::Routine || !spritePet() || drawingGuest_) return -1;
  if (fx::critterStage(critter) == fx::CritterStage::Egg) return -1;
  switch (actWhich_) {
    case 0: return towelAt_ >= 0.0f ? 2 : 0;
    case 1: return 1;
    case 2: return actT_ < kStoryIntro ? 3 : -1;
    default: return actT_ < kYawnFor ? 4 : 5;
  }
}

namespace {

const sheet::Sprite& bedSprite(int kind, int pose) {
  static const sheet::Sprite* const kSets[4][6] = {
      {&bed::kPawsBath, &bed::kPawsBrush, &bed::kPawsTowel, &bed::kPawsStory, &bed::kPawsYawn, &bed::kPawsSleep},
      {&bed::kLadyBath, &bed::kLadyBrush, &bed::kLadyTowel, &bed::kLadyStory, &bed::kLadyYawn, &bed::kLadySleep},
      {&bed::kTimberBath, &bed::kTimberBrush, &bed::kTimberTowel, &bed::kTimberStory, &bed::kTimberYawn,
       &bed::kTimberSleep},
      {&bed::kWoodiesBath, &bed::kWoodiesBrush, &bed::kWoodiesTowel, &bed::kWoodiesStory, &bed::kWoodiesYawn,
       &bed::kWoodiesSleep}};
  return *kSets[kind - 1][pose];
}

}  // namespace

// Each sheet's yawn (a sit) was made 280 tall, as tall as the pet's own
// sitting picture, so one scale per pet and stage keeps them the size the
// pet always is. The old pose dissolves into the new over a fifth of a
// second, as the pets' other poses do.
void DustyPattern::drawBedPose(M5Canvas& c, float x, float y, float rb, float pulse) {
  Pixels px = pixelsOf(c);
  const int pose = routinePose();
  if (pose != bedPose_) {
    bedFrom_ = bedPose_ >= 0 && bedFade_ >= 0.5f ? bedPose_ : bedFrom_;
    bedPose_ = pose, bedFade_ = bedFrom_ >= 0 ? 0.0f : 1.0f;
  }
  bedFade_ = clamp01(bedFade_ + dt_ / 0.2f);
  const fx::CritterStage stage = fx::critterStage(critter);
  const int st = stage == fx::CritterStage::Grub ? 0 : (stage == fx::CritterStage::Moth ? 1 : 2);
  // The pet's sitting height, in body radii, by stage (as in its own Paint file).
  static constexpr float kTall[4][3] = {{2.5f, 2.75f, 3.0f}, {2.45f, 2.5f, 2.75f}, {2.45f, 2.35f, 2.5f},
                                        {2.3f, 2.3f, 2.5f}};
  const float k = rb * kTall[kind_ - 1][st] / 280.0f * (1.0f + 0.015f * pulse);
  const float feetY = y + rb * 1.4f;
  const float dim = 1.0f;
  auto one = [&](int p, float lo, float hi) {
    const sheet::Sprite& s = bedSprite(kind_, p);
    float ky = 1.0f + 0.015f * std::sin(time_ * 1.9f), ang = 0.0f, lift = 0.0f;
    switch (p) {
      case 0: lift = 0.02f * std::sin(time_ * 2.2f); break;  // bobbing in the bath
      case 1: ang = 0.02f * std::sin(time_ * (brushRub_ > 0.0f || moved_ > 0.0f ? 20.0f : 6.0f)); break;
      case 2: ang = 0.03f * std::sin(time_ * 9.0f) * clamp01(1.0f - (actT_ - towelAt_)); break;  // a shake dry
      case 4: ky = 1.0f + 0.03f * std::sin(clamp01(actT_ / kYawnFor) * kPi); break;  // a big stretchy yawn
      case 5: ky = 1.0f + 0.025f * std::sin(time_ * 1.3f); break;  // slow sleepy breaths
      default: break;
    }
    const float ox = x - k * s.w * 0.5f, oy = feetY - k * ky * s.h - lift * rb;
    blitSprite(px, s, ox, oy, k, ky, ang, s.w * 0.5f, static_cast<float>(s.h), dim, lo, hi);
    if (p == 1) mouthX_ = ox + k * s.w * 0.5f, mouthY_ = oy + k * ky * s.h * 0.3f;
  };
  if (bedFade_ < 1.0f && bedFrom_ >= 0 && bedFrom_ != pose) {
    one(bedFrom_, 0.0f, 1.0f - bedFade_);
    one(pose, 1.0f - bedFade_, 1.01f);
  } else {
    one(pose, 0.0f, 2.0f);
  }
  // Sleeping: a few soft Zzz drift up.
  if (pose == 5) {
    for (int i = 0; i < 3; ++i) {
      const float f = std::fmod(time_ * 0.4f + i / 3.0f, 1.0f);
      os::text(c, &fonts::FreeSansBold9pt7b, fx::hsv565(0.6f, 0.3f, 1.0f - f * 0.7f), "z",
               x + rb * (0.5f + f * 0.5f), feetY - rb * (1.3f + f * 0.9f));
    }
  }
}
