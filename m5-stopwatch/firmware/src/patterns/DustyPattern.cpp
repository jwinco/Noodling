#include "patterns/DustyPattern.h"

#include <cmath>
#include <cstdio>

#include "patterns/PartyInfo.h"
#include "platform/Platform.h"
#include "patterns/fastdraw.h"

namespace {

constexpr float kPi = 3.14159265f;
constexpr float kTwoPi = 6.2831853f;
constexpr char kSaveKey[] = "dusty";
constexpr float kSaveEvery = 300.0f;  // seconds, while it is showing
constexpr float kReactFor = 2.6f;     // seconds a reaction shows
constexpr uint8_t kSoundVolume = 150;  // of 255: M5Unified starts at 64, which is hard to hear
constexpr float kAwayToGreet = 3600.0f;
// Back within this long, it carries on exactly where it was (update 32).
constexpr uint32_t kResumeMs = 10u * 60u * 1000u;
// A friend says hello after this many seconds away.
constexpr float kFriendGreetsAfter = 90.0f;

// One Dusty for the whole watch, kept while other apps show.
fx::Critter critter;
bool loaded = false;
bool everShown = false;
int64_t lastEpoch = 0;  // the clock when it last showed, 0 if unknown
uint32_t lastMs = 0;    // the app's time when it last showed
char reactText[48] = "";

// Fur: how long each strand round the body is, and the fine texture of the
// strands. The same every time, so it is always the same Dusty.
// Kept as bytes to spare the watch's internal memory.
uint8_t strandB[512];
uint8_t fineB[1024];
bool tablesReady = false;

inline float strand(int i) { return strandB[i & 511] * (1.0f / 255.0f); }
inline float fine(int i) { return fineB[i & 1023] * (1.0f / 255.0f); }

uint32_t hash(uint32_t x) {
  x ^= x >> 16;
  x *= 0x7feb352du;
  x ^= x >> 15;
  x *= 0x846ca68bu;
  x ^= x >> 16;
  return x;
}

void buildTables() {
  if (tablesReady) return;
  tablesReady = true;
  float raw[512];
  for (int i = 0; i < 512; ++i) raw[i] = (hash(i * 7919u + 17u) & 0xffff) / 65535.0f;
  // Smooth the strand lengths a little so tufts clump together.
  for (int i = 0; i < 512; ++i) {
    strandB[i] = static_cast<uint8_t>(255.0f * (0.25f * raw[(i + 511) & 511] + 0.5f * raw[i] + 0.25f * raw[(i + 1) & 511]));
  }
  for (int i = 0; i < 1024; ++i) fineB[i] = static_cast<uint8_t>(hash(i * 104729u + 3u) >> 24);
}

inline uint16_t swap16(uint16_t v) { return static_cast<uint16_t>((v << 8) | (v >> 8)); }

inline float clamp01(float v) { return v < 0.0f ? 0.0f : (v > 1.0f ? 1.0f : v); }

inline float smooth(float a, float b, float x) {
  const float t = clamp01((x - a) / (b - a));
  return t * t * (3.0f - 2.0f * t);
}

int I(float v) { return static_cast<int>(std::lround(v)); }

// Fast enough for every pixel of the fur, and close enough to see no seams.
inline float fastAtan2(float y, float x) {
  const float ax = std::fabs(x), ay = std::fabs(y);
  const float mx = ax > ay ? ax : ay, mn = ax > ay ? ay : ax;
  if (mx < 1e-9f) return 0.0f;
  const float a = mn / mx, s = a * a;
  float r = ((-0.0464964749f * s + 0.15931422f) * s - 0.327622764f) * s * a + a;
  if (ay > ax) r = 1.57079637f - r;
  if (x < 0) r = kPi - r;
  if (y < 0) r = -r;
  return r;
}

struct Rgb {
  float r, g, b;
};

Rgb hsvf(float h, float s, float v) {
  h -= std::floor(h);
  const float k = h * 6.0f;
  const int i = static_cast<int>(k) % 6;
  const float f = k - std::floor(k);
  const float p = v * (1 - s), q = v * (1 - s * f), t = v * (1 - s * (1 - f));
  switch (i) {
    case 0: return {v, t, p};
    case 1: return {q, v, p};
    case 2: return {p, v, t};
    case 3: return {p, q, v};
    case 4: return {t, p, v};
    default: return {v, p, q};
  }
}

// Reading and writing the canvas's pixels directly (they are stored with
// their two bytes swapped).
struct Pixels {
  uint16_t* buf;
  int w, h;

  bool in(int x, int y) const {
    return static_cast<unsigned>(x) < static_cast<unsigned>(w) && static_cast<unsigned>(y) < static_cast<unsigned>(h);
  }
  Rgb get(int x, int y) const {
    const uint16_t c = swap16(buf[y * w + x]);
    return {(c >> 11) / 31.0f, ((c >> 5) & 63) / 63.0f, (c & 31) / 31.0f};
  }
  void set(int x, int y, Rgb c) {
    const int r = static_cast<int>(clamp01(c.r) * 31.0f + 0.5f), g = static_cast<int>(clamp01(c.g) * 63.0f + 0.5f),
              b = static_cast<int>(clamp01(c.b) * 31.0f + 0.5f);
    buf[y * w + x] = swap16(static_cast<uint16_t>(r << 11 | g << 5 | b));
  }
  // Paints `c` over what is there, `a` of the way.
  void blend(int x, int y, Rgb c, float a) {
    if (!in(x, y) || a <= 0.0f) return;
    if (a >= 1.0f) return set(x, y, c);
    const Rgb o = get(x, y);
    set(x, y, {o.r + (c.r - o.r) * a, o.g + (c.g - o.g) * a, o.b + (c.b - o.b) * a});
  }
  // Adds light.
  void add(int x, int y, Rgb c) {
    if (!in(x, y)) return;
    const Rgb o = get(x, y);
    set(x, y, {o.r + c.r, o.g + c.g, o.b + c.b});
  }
  // A soft round glow of light.
  void glow(float cx, float cy, float radius, Rgb c) {
    const int r = static_cast<int>(radius) + 1;
    for (int y = static_cast<int>(cy) - r; y <= static_cast<int>(cy) + r; ++y) {
      for (int x = static_cast<int>(cx) - r; x <= static_cast<int>(cx) + r; ++x) {
        const float d2 = ((x - cx) * (x - cx) + (y - cy) * (y - cy)) / (radius * radius);
        if (d2 >= 1.0f) continue;
        const float k = (1.0f - d2) * (1.0f - d2);
        add(x, y, {c.r * k, c.g * k, c.b * k});
      }
    }
  }
};

Pixels pixelsOf(M5Canvas& c) { return {static_cast<uint16_t*>(c.getBuffer()), c.width(), c.height()}; }

uint16_t to565(Rgb c) {
  return static_cast<uint16_t>(static_cast<int>(clamp01(c.r) * 31) << 11 | static_cast<int>(clamp01(c.g) * 63) << 5 |
                               static_cast<int>(clamp01(c.b) * 31));
}

}  // namespace

void DustyPattern::begin(int width, int height) {
  (void)width;
  (void)height;
  buildTables();
  beat_.reset();
  shake_.reset();
  touches_.reset();
  prevX_ = prevY_ = -1;
  strokeLen_ = 0.0f;
  tickleFlips_ = 0, tickleDir_ = 0;
  tickleFor_ = tickleRun_ = 0.0f;
  everShown = false;  // catch up on the first frame
  // Back soon: it is just as you left it, mid-dance, mid-nap or mid-giggle.
  if (lastMs != 0 && platform::millis() - lastMs < kResumeMs) return;
  time_ = 0.0f;
  sinceBeat_ = 99.0f;
  dizzy_ = reaction_ = hatchBurst_ = wobble_ = 0.0f;
  last_ = fx::CritterReaction::None;
  sinceSave_ = mutterAt_ = 0.0f;
  hud_ = 6.0f;
  posX_ = velX_ = stride_ = 0.0f;
  gazeX_ = gazeY_ = lookAt_ = 0.0f;
  strokeLen_ = happy_ = idle_ = doze_ = greet_ = 0.0f;
  blinkAt_ = 2.0f, blinkT_ = -1.0f;
  lazyAt_ = 5.0f, lazy_ = 0.0f;
  membraneAt_ = 9.0f, membraneT_ = -1.0f;
  grinAt_ = 25.0f, grin_ = 0.0f;
  flutter_ = wingsOpen_ = 0.0f;
  giggle_ = 0.0f;
  for (Heart& h : hearts_) h.life = 0.0f;
}

void DustyPattern::save() {
  int64_t now = 0;
  if (!platform::clockNow(&now)) now = 0;
  char text[200];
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
    char text[200];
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
  const bool friendly = fx::critterBond(critter) >= fx::CritterBond::Friend;
  if (critter.hatched && (away >= kAwayToGreet || (friendly && away >= kFriendGreetsAfter))) {
    greet_ = friendly ? 4.0f : 2.5f;
    critter.asleep = false;
    std::snprintf(reactText, sizeof(reactText), "%s",
                  fx::critterGreet(critter, away, hash(static_cast<uint32_t>(away) + critter.seed)));
    if (friendly) heartsFrom_ = 1.5f;
    chirp(fx::critterIsGremlin(critter) ? fx::PetSound::Cackle : fx::PetSound::Hello);
    save();
    reaction_ = kReactFor + 1.0f;
    last_ = fx::CritterReaction::None;
  }
}

void DustyPattern::chirp(fx::PetSound sound) {
  if (!soundOn_) return;
  // A purr carries on rather than starting over each time it's stroked.
  if (sound == fx::PetSound::Purr && platform::soundPlaying()) return;
  soundBuf_ ^= 1;
  int8_t* buf = sound_[soundBuf_];
  const float growl = fx::critterIsGremlin(critter) ? 1.0f : 0.0f;
  const size_t n = fx::renderPetSound(sound, buf, fx::kChirpMaxSamples,
                                      hash(static_cast<uint32_t>(time_ * 1000.0f)), growl);
  platform::playSound(buf, n, fx::kChirpRate, kSoundVolume);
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
      std::snprintf(reactText, sizeof(reactText), "hello. hello. hello.");
      hatchBurst_ = 0.001f;
      break;
    case R::Yum: std::snprintf(reactText, sizeof(reactText), "*munch* %s", fx::critterLastFood(critter)); break;
    case R::Gulp: std::snprintf(reactText, sizeof(reactText), "*glug glug glug*"); break;
    case R::Full: std::snprintf(reactText, sizeof(reactText), "no."); break;
    case R::Play:
      std::snprintf(reactText, sizeof(reactText), "%s", n % 3 == 0 ? "again" : (n % 3 == 1 ? "wheee" : "I win"));
      break;
    case R::Purr: std::snprintf(reactText, sizeof(reactText), "%s", critter.asleep ? "*snrk*" : "prrrrrr"); break;
    case R::Bite:
      std::snprintf(reactText, sizeof(reactText), "*nip*");
      grin_ = 1.2f;
      break;
    case R::Snore: std::snprintf(reactText, sizeof(reactText), "fine. night."); break;
    case R::Grumpy: std::snprintf(reactText, sizeof(reactText), "WHAT. I was asleep"); break;
    case R::Gremlin:
      std::snprintf(reactText, sizeof(reactText), "%s", n % 2 ? "uh oh. it's after midnight" : "you fed me after MIDNIGHT");
      changeT_ = 0.001f;
      grin_ = 2.0f;
      break;
    case R::Multiply:
      std::snprintf(reactText, sizeof(reactText), "%s", n % 2 ? "I SAID KEEP ME DRY" : "uh oh.");
      spawnMinis();
      break;
    case R::Dazzled:
      std::snprintf(reactText, sizeof(reactText), "%s", fx::critterIsGremlin(critter) ? "AAAH! LIGHT! it BURNS" : "BRIGHT LIGHT!");
      dazzle_ = 2.6f;
      flash_ = 0.45f;
      break;
    case R::Giggle: {
      static const char* const kSay[] = {"hee hee hee", "STOP. no. more.", "*squeak*", "hehehe not there"};
      std::snprintf(reactText, sizeof(reactText), "%s", kSay[n % 4]);
      giggle_ = 1.6f;
      happy_ = 1.0f;
      break;
    }
    case R::None: break;
  }
  using S = fx::PetSound;
  const bool gremlin = fx::critterIsGremlin(critter);
  switch (r) {
    case R::Crack: chirp(S::Nip); break;
    case R::Hatch: chirp(S::Hatch); break;
    case R::Yum: chirp(S::Munch); break;
    case R::Gulp: chirp(S::Slurp); break;
    case R::Full: chirp(S::Sulk); break;
    case R::Play: chirp(gremlin ? S::Cackle : S::Yay); break;
    case R::Purr: chirp(S::Purr); break;
    case R::Bite: chirp(S::Nip); break;
    case R::Snore: chirp(S::Yawn); break;
    case R::Grumpy: chirp(S::Sulk); break;
    case R::Gremlin: chirp(S::Transform); break;
    case R::Multiply: chirp(S::Splash); break;
    case R::Dazzled: chirp(S::Ouch); break;
    case R::Giggle: chirp(gremlin ? S::Cackle : S::Giggle); break;
    case R::None: break;
  }
  // Once it trusts you, hearts float up when you're sweet to it.
  if ((r == R::Purr || r == R::Giggle || r == R::Play || r == R::Yum) &&
      fx::critterBond(critter) >= fx::CritterBond::Buddy) {
    heartsFrom_ = r == R::Purr ? 0.25f : 0.6f;
  }
  if (r != R::Crack && r != R::Purr && r != R::Bite && r != R::Giggle) save();
}

void DustyPattern::handleTouch(const FrameInfo& frame, float cx, float cy, float R, float bx, float by, float rb) {
  const TouchInfo& t = frame.touch;
  const float rowY = cy + R * 0.68f;
  const float btnX[4] = {-0.47f, -0.16f, 0.16f, 0.47f};
  if (t.down) {
    idle_ = 0.0f;
    lookAt_ = 1.5f;
    lookX_ = t.x, lookY_ = t.y;
    // A finger moving over the fur strokes it.
    const float d = std::hypot(t.x - bx, t.y - by);
    if (prevX_ >= 0 && d < rb * 1.3f && critter.hatched) {
      strokeLen_ += std::hypot(static_cast<float>(t.x - prevX_), static_cast<float>(t.y - prevY_));
      rippleAt_ = fastAtan2(t.y - by, t.x - bx);
      // Quick little rubs back and forth tickle it.
      const int dx = t.x - prevX_;
      if (std::abs(dx) >= 2) {
        const int dir = dx > 0 ? 1 : -1;
        tickleRun_ += std::abs(dx);
        if (dir != tickleDir_) {
          if (tickleDir_ != 0 && tickleRun_ >= 6.0f && tickleRun_ < rb * 1.2f) {
            ++tickleFlips_;
            tickleFor_ = 0.5f;
          }
          tickleDir_ = dir;
          tickleRun_ = 0.0f;
        }
      }
      if (tickleFlips_ >= 4) {
        tickleFlips_ = 0;
        strokeLen_ = 0.0f;
        react(fx::critterTickle(critter));
      }
      if (strokeLen_ > 70.0f) {
        strokeLen_ = 0.0f;
        happy_ = 1.0f;
        const auto r = fx::critterStroke(critter);
        if (reaction_ <= 0.0f || last_ == fx::CritterReaction::Purr) react(r);
      }
    }
    prevX_ = t.x, prevY_ = t.y;
  } else {
    prevX_ = prevY_ = -1;
    strokeLen_ = 0.0f;
  }
  // Too slow between rubs: it was a stroke, not a tickle.
  if (tickleFor_ > 0.0f) {
    tickleFor_ -= dt_;
    if (tickleFor_ <= 0.0f) tickleFlips_ = 0;
  }
  // Hold a finger on the empty space round it: a camera flash.
  if (touches_.hold() && critter.hatched && std::hypot(touches_.x() - bx, touches_.y() - by) > rb * 1.3f) {
    react(fx::critterFlash(critter));
    return;
  }
  if (!touches_.tap()) return;
  const float tx = touches_.x(), ty = touches_.y();
  // A tap on one of its little copies pops it.
  for (Mini& m : minis_) {
    if (m.life > 0.0f && std::hypot(tx - m.x, ty - m.y) < rb * 0.35f) {
      m.life = 0.0f;
      m.pop = 0.35f;
      chirp(fx::PetSound::Pop);
      return;
    }
  }
  if (!critter.hatched) {
    react(fx::critterTapEgg(critter));
    return;
  }
  if (hud_ > 0.0f && std::fabs(ty - rowY) < R * 0.11f) {
    int best = 0;
    for (int i = 1; i < 4; ++i) {
      if (std::fabs(tx - (cx + btnX[i] * R)) < std::fabs(tx - (cx + btnX[best] * R))) best = i;
    }
    switch (best) {
      case 0: react(fx::critterFeed(critter, localHour_)); break;
      case 1: react(fx::critterWater(critter)); break;
      case 2: react(fx::critterPlay(critter)); break;
      default: react(fx::critterSleep(critter)); break;
    }
    hud_ = 6.0f;
  } else if (std::hypot(tx - bx, ty - by) < rb * 1.2f) {
    react(fx::critterPet(critter));
  } else {
    hud_ = 7.0f;
  }
}

void DustyPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  soundOn_ = frame.party != nullptr && frame.party->petSounds && !frame.party->silent;
  if (!everShown) {
    catchUp(frame);
    everShown = true;
  }
  const float dt = frame.dt;
  dt_ = dt;
  time_ += dt;
  beat_.update(dt, frame.audio);
  touches_.update(dt, frame.touch);
  sinceBeat_ = beat_.beat() ? 0.0f : sinceBeat_ + dt;
  const bool music = sinceBeat_ < 2.5f;
  const float pulse = beat_.pulse();

  fx::critterPass(critter, dt, music ? 1.0f : 0.0f);
  localHour_ = frame.party != nullptr && frame.party->timeKnown ? frame.party->local.hour : -1;
  localMinute_ = localHour_ >= 0 ? frame.party->local.minute : 0;
  december_ = frame.party != nullptr && frame.party->timeKnown && frame.party->local.month == 12;
  int64_t now = 0;
  lastEpoch = platform::clockNow(&now) ? now : 0;
  lastMs = frame.timeMs;
  sinceSave_ += dt;
  if (sinceSave_ > kSaveEvery) save();

  const float cx = canvas.width() * 0.5f, cy = canvas.height() * 0.5f;
  const float R = cx < cy ? cx : cy;
  const fx::CritterStage stage = fx::critterStage(critter);
  const float scale = stage == fx::CritterStage::Grub ? 0.78f : (stage == fx::CritterStage::Elder ? 1.05f : 1.0f);
  const float rb = R * 0.3f * scale;

  // Walking to the low side when the watch is tilted, at a steady pace.
  const bool awake = critter.hatched && !critter.asleep && doze_ < 0.5f;
  const float target = awake ? std::fmax(-0.7f, std::fmin(0.7f, frame.gravity.x)) * R * 0.42f : 0.0f;
  const float step = (target - posX_) * std::fmin(1.0f, dt * 1.6f);
  const float maxStep = R * 0.5f * dt;
  posX_ += std::fmax(-maxStep, std::fmin(maxStep, step));
  velX_ = dt > 0.0f ? step / dt : 0.0f;
  stride_ += std::fabs(velX_) * dt * 0.05f;

  float bx = cx + posX_, by = cy + R * 0.08f;
  lastBx_ = bx, lastBy_ = by;
  handleTouch(frame, cx, cy, R, bx, by, rb);

  // Shaken: dizzy for a bit.
  if (shake_.update(dt, frame.gravity) > 0.6f && critter.hatched) {
    if (dizzy_ <= 0.0f) {
      std::snprintf(reactText, sizeof(reactText), "%s", critter.asleep ? "huh? HUH?" : "stop. that.");
      reaction_ = kReactFor;
      last_ = fx::CritterReaction::None;
      critter.asleep = false;
    }
    dizzy_ = 3.0f;
    idle_ = 0.0f;
  }

  // Timers.
  auto down = [dt](float& v, float rate = 1.0f) { v = v > 0.0f ? v - dt * rate : 0.0f; };
  down(dizzy_);
  down(reaction_);
  down(wobble_, 2.0f);
  down(hud_);
  down(lookAt_);
  down(happy_, 0.4f);
  down(greet_);
  down(grin_);
  down(giggle_);
  down(dazzle_);
  down(flash_);
  if (changeT_ > 0.0f) changeT_ = changeT_ < 1.6f ? changeT_ + dt : 0.0f;
  updateMinis(dt, frame, cx, cy, R);
  // Hearts rise one at a time while there are some to send.
  if (heartsFrom_ > 0.0f) {
    heartsFrom_ -= dt;
    heartGap_ -= dt;
    if (heartGap_ <= 0.0f) {
      heartGap_ = 0.18f;
      for (Heart& h : hearts_) {
        if (h.life > 0.0f) continue;
        const uint32_t k = hash(static_cast<uint32_t>(time_ * 1000.0f));
        h.life = 1.0f;
        h.x = ((k % 200) / 100.0f - 1.0f) * rb * 0.7f;
        h.y = -rb * 0.9f;
        h.drift = ((k / 200 % 100) / 100.0f - 0.5f) * 30.0f;
        break;
      }
    }
  }
  for (Heart& h : hearts_) {
    if (h.life <= 0.0f) continue;
    h.life -= dt * 0.55f;
    h.y -= dt * 60.0f;
    h.x += dt * h.drift;
  }
  if (hatchBurst_ > 0.0f) hatchBurst_ = hatchBurst_ < 1.4f ? hatchBurst_ + dt : 0.0f;
  idle_ = music ? 0.0f : idle_ + dt;
  doze_ += ((idle_ > 40.0f && !critter.asleep) ? 0.3f : -2.0f) * dt;
  doze_ = clamp01(doze_);
  if (time_ > blinkAt_ && blinkT_ < 0.0f) blinkT_ = 0.0f;
  if (blinkT_ >= 0.0f) {
    blinkT_ += dt;
    if (blinkT_ > 0.22f) {
      blinkT_ = -1.0f;
      blinkAt_ = time_ + 2.0f + (hash(static_cast<uint32_t>(time_ * 977.0f)) % 4000) / 1000.0f;
    }
  }
  if (time_ > membraneAt_ && membraneT_ < 0.0f) membraneT_ = 0.0f;
  if (membraneT_ >= 0.0f) {
    membraneT_ += dt;
    if (membraneT_ > 0.7f) {
      membraneT_ = -1.0f;
      membraneAt_ = time_ + 9.0f + (hash(static_cast<uint32_t>(time_ * 613.0f)) % 9000) / 1000.0f;
    }
  }
  if (time_ > lazyAt_) {
    lazy_ += dt * 0.5f;
    if (lazy_ > 1.6f) {
      lazy_ = 0.0f;
      lazyAt_ = time_ + 5.0f + (hash(static_cast<uint32_t>(time_ * 331.0f)) % 7000) / 1000.0f;
    }
  }
  if (time_ > grinAt_ && critter.hatched && !critter.asleep) {
    grin_ = 1.6f;
    grinAt_ = time_ + 20.0f + (hash(static_cast<uint32_t>(time_ * 101.0f)) % 25000) / 1000.0f;
  }
  // Wings open and flutter with the music, at a steady rate.
  const float wantOpen = critter.asleep || doze_ > 0.5f ? 0.0f : (music || greet_ > 0.0f ? 1.0f : (happy_ > 0.2f ? 0.7f : 0.4f));
  wingsOpen_ += (wantOpen - wingsOpen_) * std::fmin(1.0f, dt * 2.0f);
  flutter_ += dt * (music || greet_ > 0.0f ? 7.0f : 1.3f);

  // Where it looks: at a finger, or wandering about.
  float gx = 0.55f * std::sin(time_ * 0.31f) + 0.2f * std::sin(time_ * 1.13f);
  float gy = 0.35f * std::sin(time_ * 0.23f + 1.0f);
  if (lookAt_ > 0.0f) {
    gx = clamp01((lookX_ - bx) / (R * 0.8f) * 0.5f + 0.5f) * 2.0f - 1.0f;
    gy = clamp01((lookY_ - by) / (R * 0.8f) * 0.5f + 0.5f) * 2.0f - 1.0f;
  }
  gazeX_ += (gx - gazeX_) * std::fmin(1.0f, dt * 6.0f);
  gazeY_ += (gy - gazeY_) * std::fmin(1.0f, dt * 6.0f);

  // What it mutters changes every so often.
  if (time_ >= mutterAt_) {
    mutter_ = hash(static_cast<uint32_t>(time_ * 1000.0f) + critter.seed);
    mutterAt_ = time_ + 12.0f;
    // Now and then a mutter comes with a sound: a hum, a cackle, a whimper.
    const fx::CritterMood m = fx::critterMood(critter);
    if (critter.hatched && doze_ <= 0.5f && reaction_ <= 0.0f) {
      const bool asksFav = fx::critterFavourite(critter) != nullptr && mutter_ % 4 == 0;
      if (m == fx::CritterMood::Content && mutter_ % 5 == 0 && !asksFav && stage != fx::CritterStage::Grub) {
        chirp(fx::PetSound::Hum);
      } else if (m == fx::CritterMood::Gremlin && mutter_ % 3 == 0) {
        chirp(fx::PetSound::Cackle);
      } else if (m == fx::CritterMood::Feral && mutter_ % 3 == 0) {
        chirp(fx::PetSound::Sulk);
      }
    }
  }

  canvas.fillScreen(TFT_BLACK);
  if (canvas.getBuffer() == nullptr) return;

  if (!critter.hatched) {
    drawEgg(canvas, cx, by + rb * 0.1f, rb * 1.1f, pulse);
  } else {
    // A steady sway while there's music, a hop while greeting; the beat
    // squashes it and lifts its light.
    const bool asleep = critter.asleep;
    if (music && !asleep) bx += std::sin(time_ * 2.2f) * rb * 0.1f;
    bx += std::sin(time_ * 31.0f) * rb * 0.05f * wobble_;
    // Giggling: a fast wriggle that settles.
    // A gremlin headbangs to the music.
    if (fx::critterIsGremlin(critter) && music && !asleep) by += std::fabs(std::sin(time_ * 6.0f)) * rb * 0.12f;
    if (giggle_ > 0.0f) {
      const float g = std::fmin(1.0f, giggle_);
      bx += std::sin(time_ * 24.0f) * rb * 0.09f * g;
      by -= std::fabs(std::sin(time_ * 12.0f)) * rb * 0.08f * g;
    }
    if (greet_ > 0.0f) by -= std::fabs(std::sin(time_ * 7.0f)) * rb * 0.25f;
    by += rb * (asleep || doze_ > 0.5f ? 0.12f : 0.0f) + std::sin(time_ * 1.7f) * rb * 0.02f;
    drawMotes(canvas, bx, by, rb, pulse);
    drawWings(canvas, bx, by, rb, pulse);
    drawLegs(canvas, bx, by, rb);
    drawFur(canvas, bx, by, rb, pulse);
    drawFace(canvas, bx, by, rb, pulse);
    drawAntennae(canvas, bx, by, rb, pulse);
    if (december_) drawSantaHat(canvas, bx, by, rb);
    if (changeT_ > 0.0f) {
      // Turning gremlin: a burst of green sparks.
      Pixels px = pixelsOf(canvas);
      for (int i = 0; i < 16; ++i) {
        const float a = i * kTwoPi / 16.0f + changeT_ * 2.0f;
        const float d = rb * (0.4f + 1.6f * changeT_);
        const float fade = 1.0f - changeT_ / 1.6f;
        px.glow(bx + std::cos(a) * d, by + std::sin(a) * d, 8.0f, {0.15f * fade, 0.9f * fade, 0.2f * fade});
      }
    }
    drawMinis(canvas, rb, pulse);
    if (hatchBurst_ > 0.0f) {
      Pixels px = pixelsOf(canvas);
      for (int i = 0; i < 12; ++i) {
        const float a = i * kTwoPi / 12.0f + 0.3f;
        const float d = rb * (0.6f + 2.4f * hatchBurst_);
        const float x = bx + std::cos(a) * d, y = by + std::sin(a) * d + 120.0f * hatchBurst_ * hatchBurst_;
        const float fade = 1.0f - hatchBurst_ / 1.4f;
        px.glow(x, y, 7.0f, {0.6f * fade, 0.55f * fade, 0.8f * fade});
      }
    }
    drawHearts(canvas, bx, by, pulse);
    drawMeters(canvas, cx, cy, R);
    if (hud_ > 0.0f) drawButtons(canvas, cx, cy, R, pulse);
  }

  // What it says, quietly at the top: a reaction, or a mutter for a few
  // seconds after each new one.
  const fx::CritterMood mood = fx::critterMood(critter);
  const char* says = nullptr;
  if (reaction_ > 0.0f) {
    says = reactText;
  } else if (!critter.hatched) {
    says = critter.cracks == 0 ? "tap the egg" : "keep tapping";
  } else if (mutterAt_ - time_ > 7.0f || hud_ > 0.0f) {
    const char* fav = fx::critterFavourite(critter);
    if (doze_ > 0.5f) {
      says = "zzz";
    } else if (localHour_ == 23 && localMinute_ >= 45 && !fx::critterIsGremlin(critter)) {
      says = mutter_ % 2 ? "almost midnight. no more snacks" : "it's nearly midnight...";
    } else if (fav != nullptr && mood == fx::CritterMood::Content && mutter_ % 4 == 0) {
      // It remembers what you do together and asks for it.
      std::snprintf(favText_, sizeof(favText_), "%s %s?", mutter_ % 8 == 0 ? "more" : "um. any", fav);
      says = favText_;
    } else {
      says = fx::critterSays(mood, stage, mutter_);
    }
  }
  if (says) {
    os::text(canvas, &fonts::FreeSans9pt7b, last_ == fx::CritterReaction::Bite && reaction_ > 0.0f
                                                ? os::hsv(0.97f, 0.6f, 1.0f)
                                                : os::hsv(0.75f, 0.15f, 0.85f),
             says, cx, cy - R * 0.62f);
  }
  if (hud_ > 0.0f && critter.hatched) {
    char title[40];
    std::snprintf(title, sizeof(title), "Gizmoth  -  %s  -  %s%s",
                  fx::critterIsGremlin(critter) ? "GREMLIN" : fx::critterStageName(stage),
                  fx::critterBondName(fx::critterBond(critter)), fx::critterFeral(critter) ? " (sulking)" : "");
    os::text(canvas, &fonts::Font2, os::hsv(0.75f, 0.2f, 0.55f), title, cx, cy - R * 0.74f);
  }
  // A camera flash: the whole screen white, fading fast.
  if (flash_ > 0.0f) {
    const uint8_t v = static_cast<uint8_t>(255.0f * std::fmin(1.0f, flash_ / 0.3f));
    canvas.fillCircle(I(cx), I(cy), I(R), canvas.color565(v, v, v));
  }
}

// Its little copies, after it got wet: they bounce about the screen, roll
// with the tilt, and pop when tapped; after a while they scurry off.
void DustyPattern::spawnMinis() {
  int made = 0;
  for (Mini& m : minis_) {
    if (m.life > 0.0f || made >= 4) continue;
    const float a = (hash(static_cast<uint32_t>(time_ * 1000.0f) + made * 77) % 628) / 100.0f;
    m.x = lastBx_ + std::cos(a) * 20.0f, m.y = lastBy_ + std::sin(a) * 20.0f;
    m.vx = std::cos(a) * 160.0f, m.vy = std::sin(a) * 160.0f - 80.0f;
    m.life = 28.0f + made * 3.0f;
    m.phase = a;
    m.pop = 0.0f;
    ++made;
  }
}

void DustyPattern::updateMinis(float dt, const FrameInfo& frame, float cx, float cy, float R) {
  for (Mini& m : minis_) {
    if (m.pop > 0.0f) m.pop -= dt;
    if (m.life <= 0.0f) continue;
    m.life -= dt;
    m.phase += dt * 9.0f;
    m.vx += frame.gravity.x * 260.0f * dt;
    m.vy += frame.gravity.y * 260.0f * dt;
    m.vx *= 1.0f - 0.6f * dt, m.vy *= 1.0f - 0.6f * dt;
    m.x += m.vx * dt, m.y += m.vy * dt;
    const float dx = m.x - cx, dy = m.y - cy, d = std::sqrt(dx * dx + dy * dy), lim = R * 0.82f;
    if (d > lim && d > 0.0f) {
      const float ux = dx / d, uy = dy / d;
      m.x = cx + ux * lim, m.y = cy + uy * lim;
      const float dot = m.vx * ux + m.vy * uy;
      if (dot > 0.0f) m.vx -= 1.7f * dot * ux, m.vy -= 1.7f * dot * uy;
      // A little hop off the floor now and then.
      if (uy > 0.6f && std::fabs(m.vy) < 40.0f) m.vy -= 120.0f + 60.0f * std::sin(m.phase);
    }
  }
}

void DustyPattern::drawMinis(M5Canvas& c, float rb, float pulse) {
  const bool gremlin = fx::critterIsGremlin(critter);
  for (const Mini& m : minis_) {
    if (m.pop > 0.0f) {
      // Pop: a puff of fluff.
      const float k = 1.0f - m.pop / 0.35f;
      for (int i = 0; i < 8; ++i) {
        const float a = i * kTwoPi / 8.0f;
        fastdraw::circle(c, m.x + std::cos(a) * rb * 0.4f * k, m.y + std::sin(a) * rb * 0.4f * k, 2.5f * (1.0f - k) + 1.0f,
                         os::hsv(gremlin ? 0.3f : 0.8f, 0.4f, 1.0f - k));
      }
    }
    if (m.life <= 0.0f) continue;
    const float shrink = m.life < 2.0f ? m.life / 2.0f : 1.0f;
    const float r = rb * 0.24f * shrink * (1.0f + 0.08f * pulse);
    const float hue = gremlin ? 0.3f : 0.82f;
    // Fuzzy body: a dark ball with lighter tufts round it.
    fastdraw::circle(c, m.x, m.y, r, os::hsv(hue, 0.55f, 0.45f));
    for (int t = 0; t < 10; ++t) {
      const float a = t * kTwoPi / 10.0f + std::sin(m.phase + t) * 0.2f;
      fastdraw::circle(c, m.x + std::cos(a) * r * 0.95f, m.y + std::sin(a) * r * 0.95f, r * 0.28f,
                       os::hsv(hue + 0.04f, 0.45f, 0.75f + 0.25f * pulse));
    }
    // Two big eyes.
    for (int e = -1; e <= 1; e += 2) {
      const float ex = m.x + e * r * 0.38f, ey = m.y - r * 0.15f;
      fastdraw::circle(c, ex, ey, r * 0.32f, gremlin ? os::hsv(0.0f, 0.9f, 0.9f) : os::hsv(0.0f, 0.0f, 0.95f));
      fastdraw::circle(c, ex + m.vx * 0.004f, ey + m.vy * 0.004f, r * 0.15f, TFT_BLACK);
    }
    // Tiny feet, scurrying.
    for (int f = -1; f <= 1; f += 2) {
      const float fy = m.y + r * 1.05f + std::sin(m.phase + f) * 2.0f;
      c.drawFastHLine(I(m.x + f * r * 0.35f - 3), I(fy), 6, os::hsv(hue, 0.4f, 0.6f));
    }
  }
}

// In December, a little Santa hat, cocked to one side.
void DustyPattern::drawSantaHat(M5Canvas& c, float x, float y, float rb) {
  const float bx = x + rb * 0.15f, by = y - rb * 0.86f;
  const uint16_t red = c.color565(205, 25, 45), white = c.color565(240, 240, 248);
  const float droop = std::sin(time_ * 1.4f) * rb * 0.04f;
  c.fillTriangle(I(bx - rb * 0.32f), I(by), I(bx + rb * 0.3f), I(by - rb * 0.05f), I(bx + rb * 0.42f + droop),
                 I(by - rb * 0.52f), red);
  c.fillRoundRect(I(bx - rb * 0.38f), I(by - rb * 0.06f), I(rb * 0.76f), I(rb * 0.13f), I(rb * 0.06f), white);
  fastdraw::circle(c, bx + rb * 0.44f + droop, by - rb * 0.54f, rb * 0.08f, white);
}

// Little pink hearts floating up from its head, brighter on the beat.
void DustyPattern::drawHearts(M5Canvas& c, float x, float y, float pulse) {
  for (const Heart& h : hearts_) {
    if (h.life <= 0.0f) continue;
    const float s = 6.0f + 5.0f * (1.0f - h.life);
    const float hx = x + h.x, hy = y + h.y;
    const uint16_t col = os::hsv(0.95f, 0.55f, std::fmin(1.0f, h.life * 1.4f) * (0.8f + 0.2f * pulse));
    c.fillCircle(I(hx - s * 0.5f), I(hy), I(s * 0.55f), col);
    c.fillCircle(I(hx + s * 0.5f), I(hy), I(s * 0.55f), col);
    c.fillTriangle(I(hx - s * 1.02f), I(hy + s * 0.15f), I(hx + s * 1.02f), I(hy + s * 0.15f), I(hx), I(hy + s * 1.2f),
                   col);
  }
}

void DustyPattern::drawMeters(M5Canvas& c, float cx, float cy, float R) {
  const float levels[4] = {critter.food, critter.water, critter.energy, critter.fun};
  const float hues[4] = {0.07f, 0.55f, 0.75f, 0.9f};
  const char* names[4] = {"food", "water", "sleep", "fun"};
  const float show = hud_ > 0.0f ? 1.0f : 0.45f;
  for (int i = 0; i < 4; ++i) {
    const float a0 = 216.0f + i * 28.0f, span = 25.0f;
    const bool low = levels[i] < 0.25f;
    const bool flash = low && std::fmod(time_, 1.0f) < 0.5f;
    c.fillArc(I(cx), I(cy), I(R * 0.975f), I(R * 0.945f), a0, a0 + span, os::hsv(hues[i], 0.7f, 0.12f * show));
    c.fillArc(I(cx), I(cy), I(R * 0.975f), I(R * 0.945f), a0, a0 + span * levels[i],
              flash ? os::hsv(0.0f, 0.9f, 1.0f) : os::hsv(hues[i], 0.75f, 0.85f * show));
    if (hud_ > 0.0f) {
      const float mid = (a0 + span * 0.5f) * kTwoPi / 360.0f;
      os::text(c, &fonts::Font2, os::hsv(hues[i], 0.4f, low ? 1.0f : 0.7f), names[i], cx + std::cos(mid) * R * 0.87f,
               cy + std::sin(mid) * R * 0.87f);
    }
  }
}

void DustyPattern::drawButtons(M5Canvas& c, float cx, float cy, float R, float pulse) {
  const float rowY = cy + R * 0.68f;
  const float btnX[4] = {-0.47f, -0.16f, 0.16f, 0.47f};
  // After midnight the Feed button dares you.
  const bool midnight = fx::critterAfterMidnight(localHour_);
  const char* labels[4] = {midnight ? "Feed?!" : "Feed", "Water", "Play", critter.asleep ? "Wake" : "Sleep"};
  const float hues[4] = {0.07f, 0.55f, 0.9f, 0.75f};
  const float fade = clamp01(hud_ / 0.6f);
  for (int i = 0; i < 4; ++i) {
    const float x = cx + btnX[i] * R, w = R * 0.29f, h = R * 0.17f;
    c.drawRoundRect(I(x - w / 2), I(rowY - h / 2), I(w), I(h), I(h / 2), os::hsv(hues[i], 0.6f, 0.7f * fade));
    os::text(c, &fonts::FreeSansBold9pt7b, os::hsv(hues[i], 0.35f, (0.85f + 0.15f * pulse) * fade), labels[i], x,
             rowY);
  }
}

void DustyPattern::drawEgg(M5Canvas& c, float x, float y, float r, float pulse) {
  Pixels px = pixelsOf(c);
  const float tilt = std::sin(time_ * 2.2f) * 0.04f + std::sin(time_ * 23.0f) * 0.07f * wobble_;
  const float rx = r * 0.72f * (1.0f + 0.04f * pulse), ry = r * 0.95f * (1.0f - 0.03f * pulse);
  const float cracked = critter.cracks / static_cast<float>(fx::kCritterHatchTaps);
  for (int py = I(y - ry - 2); py <= I(y + ry + 2); ++py) {
    for (int pxi = I(x - rx - 8); pxi <= I(x + rx + 8); ++pxi) {
      float u = (pxi - x) / rx, v = (py - y) / ry;
      u += v * tilt;
      const float wide = v < 0 ? 1.0f - 0.12f * (-v) : 1.0f;  // pointier at the top
      u /= wide;
      const float d2 = u * u + v * v;
      if (d2 >= 1.0f) continue;
      const float w = std::sqrt(1.0f - d2);
      const float diff = clamp01(-0.45f * u - 0.55f * v + 0.7f * w);
      const float spec = std::pow(clamp01(-0.3f * u - 0.4f * v + 0.87f * w), 24.0f);
      // Pearly shell with dusty speckles and a faint oily sheen.
      const float mottle = std::sin(u * 13.0f + v * 7.0f) * std::sin(v * 11.0f - u * 5.0f) +
                           0.5f * std::sin(u * 29.0f - v * 23.0f) * std::sin(v * 31.0f + u * 17.0f);
      const float speck = 0.82f + 0.12f * mottle;
      const Rgb sheen = hsvf(0.62f + 0.3f * u + 0.1f * time_ * 0.1f, 0.35f, 1.0f);
      const float base = (0.12f + 0.55f * diff) * speck;
      Rgb col{base * (0.7f + 0.2f * sheen.r), base * (0.6f + 0.2f * sheen.g), base * (0.85f + 0.2f * sheen.b)};
      col.r += spec * 0.6f, col.g += spec * 0.6f, col.b += spec * 0.7f;
      // Light from inside leaks through as it cracks.
      const float inner = cracked * (0.25f + 0.5f * pulse) * (1.0f - d2);
      col.r += inner * 0.5f, col.g += inner * 0.3f, col.b += inner * 0.7f;
      px.blend(pxi, py, col, clamp01((1.0f - d2) * rx * 0.5f));
    }
  }
  // Cracks, more with each tap, glowing from inside.
  float cxr = x - rx * 0.1f, cyr = y - ry * 0.7f;
  for (int i = 0; i < critter.cracks * 2; ++i) {
    const float nx = cxr + ((i % 2) ? 1.0f : -1.0f) * rx * 0.16f, ny = cyr + ry * 0.15f;
    fastdraw::wideLine(c, cxr, cyr, nx, ny, 2.5f, to565({0.05f, 0.03f, 0.06f}));
    px.glow((cxr + nx) / 2, (cyr + ny) / 2, 5.0f + 4.0f * pulse, {0.15f + 0.2f * pulse, 0.08f, 0.25f + 0.25f * pulse});
    cxr = nx, cyr = ny;
  }
}

void DustyPattern::drawWings(M5Canvas& c, float x, float y, float rb, float pulse) {
  if (fx::critterStage(critter) == fx::CritterStage::Grub) return;
  Pixels px = pixelsOf(c);
  const float flap = wingsOpen_ * (0.75f + 0.25f * std::sin(flutter_));
  for (int s = -1; s <= 1; s += 2) {
    for (int lobe = 0; lobe < 2; ++lobe) {
      const float lx = x + s * rb * (lobe == 0 ? 0.95f : 0.8f) * (0.7f + 0.55f * flap);
      const float ly = y + rb * (lobe == 0 ? -0.38f : 0.32f);
      const float rx = rb * (lobe == 0 ? 0.8f : 0.55f) * (0.45f + 0.55f * flap), ry = rb * (lobe == 0 ? 0.55f : 0.4f);
      const float ang = s * (lobe == 0 ? -0.45f : 0.55f);
      const float ca = std::cos(ang), sa = std::sin(ang);
      const int reach = I(std::fmax(rx, ry)) + 2;
      for (int py = I(ly) - reach; py <= I(ly) + reach; ++py) {
        for (int pxi = I(lx) - reach; pxi <= I(lx) + reach; ++pxi) {
          const float dx = pxi - lx, dy = py - ly;
          const float u = (dx * ca + dy * sa) / rx, v = (-dx * sa + dy * ca) / ry;
          const float d2 = u * u + v * v;
          if (d2 >= 1.0f) continue;
          const float d = std::sqrt(d2);
          // Iridescent scales, veins fanning from the body, and an eyespot.
          const float a = fastAtan2(v, u * s);
          const float vein = std::fabs(std::sin(a * 4.0f)) < 0.07f ? 0.35f : 0.0f;
          const Rgb irid = hsvf(0.55f + 0.32f * d + 0.03f * time_ + 0.08f * lobe, 0.6f, 1.0f);
          float k = (0.22f + 0.3f * (1.0f - d)) * (0.85f + 0.35f * pulse);
          Rgb col{irid.r * k + vein * 0.2f, irid.g * k + vein * 0.18f, irid.b * k + vein * 0.25f};
          const float eu = u - s * 0.25f * (lobe == 0 ? 1.0f : 0.0f), ev = v;
          const float e = std::sqrt(eu * eu + ev * ev);
          if (lobe == 0 && e < 0.36f) {
            if (e < 0.2f) {
              col = {0.02f, 0.02f, 0.04f};
            } else if (e < 0.27f) {
              col = {0.75f + 0.25f * pulse, 0.55f + 0.2f * pulse, 0.25f};
            } else {
              col = {0.1f, 0.05f, 0.15f};
            }
            if (e < 0.08f && eu < 0 && ev < 0) col = {0.8f, 0.8f, 0.85f};  // its glint
          }
          px.blend(pxi, py, col, clamp01((1.0f - d) * 6.0f) * 0.85f);
        }
      }
    }
  }
}

void DustyPattern::drawLegs(M5Canvas& c, float x, float y, float rb) {
  const fx::CritterStage stage = fx::critterStage(critter);
  if (stage == fx::CritterStage::Grub) return;
  const bool asleep = critter.asleep || doze_ > 0.5f;
  // Spindly legs with one joint too many.
  for (int s = -1; s <= 1; s += 2) {
    const float ph = stride_ * kTwoPi + (s > 0 ? kPi : 0.0f);
    const float lift = std::fabs(velX_) > 4.0f ? std::fmax(0.0f, std::sin(ph)) * rb * 0.1f : 0.0f;
    const float tuck = asleep ? 0.5f : 1.0f;
    const float hx = x + s * rb * 0.3f, hy = y + rb * 0.7f;
    const float k1x = x + s * rb * 0.58f, k1y = y + rb * (0.7f + 0.22f * tuck) - lift;
    const float k2x = x + s * rb * 0.42f, k2y = y + rb * (0.7f + 0.42f * tuck) - lift;
    const float fx = x + s * rb * (0.6f + 0.06f * std::cos(ph)), fy = y + rb * (0.7f + 0.6f * tuck) - lift * 0.5f;
    const uint16_t dark = os::hsv(0.76f, 0.45f, 0.32f), lit = os::hsv(0.76f, 0.25f, 0.62f);
    fastdraw::wideLine(c, hx, hy, k1x, k1y, rb * 0.07f, dark);
    fastdraw::wideLine(c, k1x, k1y, k2x, k2y, rb * 0.055f, dark);
    fastdraw::wideLine(c, k2x, k2y, fx, fy, rb * 0.045f, dark);
    fastdraw::wideLine(c, hx - s, hy - 1, k1x - s, k1y - 1, 1.0f, lit);
    fastdraw::wideLine(c, k1x - 1, k1y - 1, k2x - 1, k2y - 1, 1.0f, lit);
    fastdraw::circle(c, I(k1x), I(k1y), I(rb * 0.05f), lit);
    fastdraw::circle(c, I(k2x), I(k2y), I(rb * 0.04f), lit);
    c.fillEllipse(I(fx + s * rb * 0.06f), I(fy), I(rb * 0.12f), I(rb * 0.045f), dark);
  }
}

void DustyPattern::drawFur(M5Canvas& c, float x, float y, float rb, float pulse) {
  Pixels px = pixelsOf(c);
  const fx::CritterStage stage = fx::critterStage(critter);
  const bool gremlin = fx::critterIsGremlin(critter);
  const bool feral = fx::critterFeral(critter) || gremlin;
  const bool elder = stage == fx::CritterStage::Elder && !gremlin;
  const float sx = rb * (1.0f + 0.06f * pulse) * (1.0f + 0.02f * std::sin(time_ * 1.9f));
  const float sy = rb * (1.0f - 0.05f * pulse) * (1.0f - 0.02f * std::sin(time_ * 1.9f)) *
                   (critter.asleep || doze_ > 0.5f ? 0.9f : 1.0f);
  const float shaggy = gremlin ? 0.38f : (feral ? 0.3f : 0.17f);
  const float dim = critter.asleep ? 0.65f : 1.0f - 0.25f * doze_;
  // A gremlin goes green and spiky.
  const float tipHue = gremlin ? 1.3f + 0.03f * std::sin(time_ * 0.3f) : 0.78f + 0.06f * std::sin(time_ * 0.07f);
  const float reach = 1.35f;
  const int x0 = I(x - sx * reach), x1 = I(x + sx * reach), y0 = I(y - sy * reach), y1 = I(y + sy * reach);
  const float invSx = 1.0f / sx, invSy = 1.0f / sy;
  for (int py = y0; py <= y1; ++py) {
    if (py < 0 || py >= px.h) continue;
    const float v = (py - y) * invSy;
    for (int pxi = x0; pxi <= x1; ++pxi) {
      if (pxi < 0 || pxi >= px.w) continue;
      const float u = (pxi - x) * invSx;
      const float r2 = u * u + v * v;
      if (r2 > reach * reach) continue;
      const float rho = std::sqrt(r2);
      const float a = fastAtan2(v, u);
      const float af = (a + kPi) * (512.0f / kTwoPi);
      const int ai = static_cast<int>(af) & 511;
      // How far the fur reaches at this angle: tufts, breathing, and ripples
      // running round from where it was stroked.
      float len = 1.0f + shaggy * strand(ai) + 0.03f * std::sin(a * 3.0f + time_ * 0.7f);
      if (feral) len += 0.12f * ((strand(ai * 3) > 0.7f) ? strand(ai * 5) : 0.0f);
      if (happy_ > 0.0f) {
        float da = a - rippleAt_;
        da -= kTwoPi * std::floor((da + kPi) / kTwoPi);
        len += 0.08f * happy_ * std::cos(da * 2.0f) * std::sin(rho * 9.0f - time_ * 10.0f);
      }
      const float nr = rho / len;
      const float tex = fine(static_cast<int>(af * 3.0f + rho * 7.0f));
      if (nr >= 1.0f) {
        // A faint glow just past the tips.
        if (nr < 1.22f) {
          const float k = (1.0f - (nr - 1.0f) / 0.22f) * 0.07f * (0.6f + 0.8f * pulse) * dim;
          const Rgb g = hsvf(tipHue, 0.6f, 1.0f);
          px.add(pxi, py, {g.r * k, g.g * k, g.b * k});
        }
        continue;
      }
      // Lit from above left, as a ball.
      const float w = r2 < 1.0f ? std::sqrt(1.0f - r2) : 0.0f;
      const float diff = clamp01(-0.42f * u - 0.55f * v + 0.72f * w);
      // Warm amber at the heart of the fur, violet towards the tips.
      const float outer = smooth(0.15f, 0.95f, nr);
      const float hue = gremlin ? 0.27f + 0.06f * outer : 0.06f + (tipHue - 1.0f - 0.06f) * outer;
      const float sat = elder ? 0.4f - 0.25f * outer : 0.62f;
      const float val = (0.16f + 0.72f * diff) * (0.6f + 0.4f * tex) * dim * (feral ? 0.85f : 1.0f);
      Rgb col = hsvf(hue, sat, val);
      // Glowing tips, flaring on the beat.
      const float tip = smooth(0.62f, 0.98f, nr) * tex;
      const Rgb tc = elder ? Rgb{0.85f, 0.85f, 0.95f} : hsvf(tipHue + 0.1f * std::sin(a + time_ * 0.15f), 0.55f, 1.0f);
      const float tk = tip * (0.35f + 0.5f * pulse + 0.15f * happy_) * dim;
      col.r += tc.r * tk, col.g += tc.g * tk, col.b += tc.b * tk;
      // Strands thin out towards the tips, so the edge is soft.
      const float alpha = nr < 0.78f ? 1.0f : clamp01((1.0f - nr) / 0.22f * (0.45f + 0.8f * tex));
      px.blend(pxi, py, col, alpha);
    }
  }
}

void DustyPattern::drawEye(M5Canvas& c, float x, float y, float er, float pulse, float irisHue, float gazeX,
                           float gazeY, float lid, float membrane, bool innerOnRight) {
  Pixels px = pixelsOf(c);
  const int reach = I(er * 1.3f) + 2;
  const float pupil = 0.4f + 0.12f * pulse + 0.1f * doze_ + (lookAt_ > 0.0f ? 0.08f : 0.0f);
  const float lidY = -1.15f + 2.3f * clamp01(lid);
  for (int py = I(y) - reach; py <= I(y) + reach; ++py) {
    for (int pxi = I(x) - reach; pxi <= I(x) + reach; ++pxi) {
      if (!px.in(pxi, py)) continue;
      const float u = (pxi - x) / er, v = (py - y) / er;
      const float d2 = u * u + v * v;
      if (d2 > 1.69f) continue;
      const float d = std::sqrt(d2);
      if (d >= 1.0f) {
        // A soft dark socket in the fur round the eye, fading as it closes.
        const float k = 1.0f - (0.45f * (1.0f - clamp01(lid))) * (1.0f - smooth(1.0f, 1.3f, d));
        Rgb o = px.get(pxi, py);
        px.set(pxi, py, {o.r * k, o.g * k, o.b * k});
        continue;
      }
      if (v < lidY) {
        // The upper lid is the fur itself, drawn down over the eye, a little
        // shaded, with a dark line of lashes at its edge.
        const Rgb f = px.get(pxi, py);
        const float edge = smooth(lidY - 0.16f, lidY, v);
        const float k = 0.8f * (1.0f - 0.85f * edge);
        px.set(pxi, py, {f.r * k + 0.02f * edge, f.g * k, f.b * k + 0.03f * edge});
        continue;
      }
      // The eye is mostly iris, as a young animal's: deep and glossy.
      const float iu = u - gazeX * 0.22f, iv = v - gazeY * 0.18f;
      const float id = std::sqrt(iu * iu + iv * iv);
      Rgb col;
      if (dizzy_ > 0.0f) {
        const float ang = fastAtan2(iv, iu) + id * 14.0f - time_ * 8.0f;
        const float band = std::sin(ang * 1.0f);
        col = band > 0.3f ? Rgb{0.85f, 0.85f, 0.9f} : Rgb{0.03f, 0.03f, 0.05f};
      } else if (id < pupil) {
        col = {0.01f, 0.01f, 0.03f};
      } else if (id < 0.82f) {
        const float ia = fastAtan2(iv, iu);
        const float fib = fine(static_cast<int>((ia + kPi) * 80.0f));
        const float t = (id - pupil) / (0.82f - pupil);
        const float bright = (0.35f + 0.45f * (1.0f - t) * fib + 0.25f * pulse) * (1.0f - smooth(0.75f, 1.0f, t) * 0.7f);
        col = hsvf(irisHue + 0.05f * fib, 0.75f, bright);
      } else {
        col = {0.03f, 0.02f, 0.06f};
      }
      // A wet, curved surface: a big soft highlight, a small one, and the
      // faint reflection of the sky along the bottom.
      const float h1 = std::exp(-((u + 0.32f) * (u + 0.32f) + (v + 0.38f) * (v + 0.38f)) / 0.045f);
      const float h2 = std::exp(-((u - 0.3f) * (u - 0.3f) + (v - 0.34f) * (v - 0.34f)) / 0.009f);
      const float sky = smooth(0.55f, 0.95f, v) * smooth(1.0f, 0.75f, d) * 0.12f;
      col.r += 0.75f * h1 + 0.8f * h2 + sky * 0.6f;
      col.g += 0.75f * h1 + 0.8f * h2 + sky * 0.5f;
      col.b += 0.8f * h1 + 0.85f * h2 + sky;
      // The sideways inner lid, sweeping across from the inner corner: milky
      // and half see-through.
      if (membrane > 0.0f) {
        const float edgeU = innerOnRight ? 1.05f - 2.2f * membrane : -1.05f + 2.2f * membrane;
        const bool covered = innerOnRight ? u > edgeU : u < edgeU;
        if (covered) {
          col.r = col.r * 0.45f + 0.42f, col.g = col.g * 0.45f + 0.4f, col.b = col.b * 0.45f + 0.48f;
        }
      }
      px.blend(pxi, py, col, clamp01((1.0f - d) * er * 0.6f));
    }
  }
}

void DustyPattern::drawFace(M5Canvas& c, float x, float y, float rb, float pulse) {
  const fx::CritterStage stage = fx::critterStage(critter);
  const fx::CritterMood mood = fx::critterMood(critter);
  const bool feral = fx::critterFeral(critter);
  const bool grub = stage == fx::CritterStage::Grub;
  const bool asleep = critter.asleep;
  const float blink = blinkT_ >= 0.0f ? std::sin(blinkT_ / 0.22f * kPi) : 0.0f;
  float lid = std::fmax(blink, doze_);
  if (asleep) lid = 1.0f;
  if (happy_ > 0.2f) lid = std::fmax(lid, 0.35f * happy_ + 0.1f);
  const bool gremlin = fx::critterIsGremlin(critter);
  if (feral || gremlin) lid = std::fmax(lid, 0.28f);
  if (dazzle_ > 0.0f) lid = 1.0f;  // BRIGHT LIGHT: eyes screwed shut
  if (mood == fx::CritterMood::Sleepy) lid = std::fmax(lid, 0.4f);
  const float membrane = membraneT_ >= 0.0f ? std::sin(membraneT_ / 0.7f * kPi) : 0.0f;
  // Its eyes don't quite match, and the right one wanders off now and then.
  const float erL = rb * (grub ? 0.42f : 0.36f), erR = rb * (grub ? 0.38f : 0.31f);
  const float drift = lazy_ > 0.0f ? std::sin(std::fmin(lazy_, 1.0f) * kPi * 0.5f) * (lazy_ < 1.4f ? 1.0f : (1.6f - lazy_) / 0.2f) : 0.0f;
  // A gremlin's eyes go red, both of them.
  drawEye(c, x - rb * 0.4f, y - rb * 0.06f, erL, pulse, gremlin ? 0.99f : 0.5f, gazeX_, gazeY_, lid, membrane, true);
  drawEye(c, x + rb * 0.4f, y - rb * 0.02f, erR, pulse, gremlin ? 0.01f : 0.08f, gazeX_ + 0.9f * drift, gazeY_ - 0.4f * drift,
          lid, membrane, false);
  if (stage == fx::CritterStage::Elder) {
    // A third eye opened on its cheek, of course.
    drawEye(c, x - rb * 0.66f, y + rb * 0.34f, rb * 0.1f, pulse, 0.85f, gazeY_, gazeX_, std::fmax(lid, 0.2f), 0.0f,
            true);
  }
  // Closed, the eyes are soft curved lines of lashes.
  if (lid > 0.8f) {
    const float ex[2] = {x - rb * 0.4f, x + rb * 0.4f}, eyy[2] = {y - rb * 0.06f, y - rb * 0.02f};
    const float ers[2] = {erL, erR};
    const uint16_t lash = to565({0.07f, 0.03f, 0.09f});
    for (int e = 0; e < 2; ++e) {
      float lx = ex[e] - ers[e] * 0.8f, ly = eyy[e];
      for (int k = 1; k <= 10; ++k) {
        const float t = k / 10.0f * 2.0f - 1.0f;
        const float nx = ex[e] + t * ers[e] * 0.8f, ny = eyy[e] + ers[e] * 0.28f * (1.0f - t * t);
        fastdraw::wideLine(c, lx, ly, nx, ny, 2.4f, lash);
        if (k % 3 == 0) fastdraw::wideLine(c, nx, ny, nx + t * ers[e] * 0.12f, ny + ers[e] * 0.2f, 1.4f, lash);
        lx = nx, ly = ny;
      }
    }
  }
  // The mouth: a small soft "w", a nip, or the smile with far too many teeth.
  Pixels px = pixelsOf(c);
  const float my = y + rb * 0.4f;
  const uint16_t ink = to565({0.06f, 0.02f, 0.05f});
  const bool grinning = (grin_ > 0.0f || gremlin) && !asleep && dazzle_ <= 0.0f;
  if (grinning) {
    const float w = rb * (gremlin ? 0.62f : 0.5f);
    const float depth = rb * (gremlin ? 0.2f : 0.17f * std::fmin(1.0f, grin_ * 3.0f));
    for (int k = 0; k <= 40; ++k) {
      const float t = k / 40.0f * 2.0f - 1.0f;
      const float mx = x + t * w * 0.5f;
      const float top = my - rb * 0.05f * (1.0f - t * t);
      const float bottom = top + depth * (1.0f - t * t);
      c.drawFastVLine(I(mx), I(top), I(bottom - top) + 1, to565({0.18f, 0.02f, 0.06f}));
      // Rows of tiny flat teeth, upper and lower.
      if (k % 3 == 0 && bottom - top > 4.0f) {
        c.fillRect(I(mx - 1), I(top), 3, I(std::fmin(5.0f, (bottom - top) * 0.35f)), to565({0.92f, 0.9f, 0.82f}));
        c.fillRect(I(mx - 1), I(bottom - std::fmin(4.0f, (bottom - top) * 0.3f)), 3,
                   I(std::fmin(4.0f, (bottom - top) * 0.3f)), to565({0.85f, 0.82f, 0.75f}));
      }
    }
  } else if (last_ == fx::CritterReaction::Yum && reaction_ > kReactFor - 1.5f) {
    const float open = 0.5f + 0.5f * std::sin(time_ * 18.0f);
    c.fillEllipse(I(x), I(my), I(rb * 0.09f), I(rb * (0.02f + 0.07f * open)), to565({0.15f, 0.02f, 0.05f}));
  } else if (asleep || doze_ > 0.5f) {
    fastdraw::circle(c, I(x), I(my), I(rb * 0.035f), ink);
  } else {
    const float s = rb * 0.1f;
    fastdraw::wideLine(c, x - 2 * s, my - s * 0.3f, x - s, my + s * 0.35f, 2.2f, ink);
    fastdraw::wideLine(c, x - s, my + s * 0.35f, x, my - s * 0.1f, 2.2f, ink);
    fastdraw::wideLine(c, x, my - s * 0.1f, x + s, my + s * 0.35f, 2.2f, ink);
    fastdraw::wideLine(c, x + s, my + s * 0.35f, x + 2 * s, my - s * 0.3f, 2.2f, ink);
    if (mood == fx::CritterMood::Thirsty) {
      c.fillEllipse(I(x + s * 0.5f), I(my + s * 0.9f), I(s * 0.55f), I(s * 0.8f), to565({0.95f, 0.45f, 0.6f}));
    }
  }
  // A blush that comes up when it's happy.
  if (happy_ > 0.1f) {
    px.glow(x - rb * 0.55f, y + rb * 0.28f, rb * 0.14f, {0.25f * happy_, 0.05f * happy_, 0.12f * happy_});
    px.glow(x + rb * 0.55f, y + rb * 0.3f, rb * 0.13f, {0.25f * happy_, 0.05f * happy_, 0.12f * happy_});
  }
  // Z's drifting up while it sleeps.
  if (asleep || doze_ > 0.5f) {
    for (int i = 0; i < 3; ++i) {
      const float k = std::fmod(time_ * 0.3f + i / 3.0f, 1.0f);
      os::text(c, k < 0.5f ? &fonts::FreeSans9pt7b : &fonts::FreeSans12pt7b, os::hsv(0.75f, 0.3f, 0.9f * (1.0f - k)),
               "z", x + rb * (0.8f + 0.5f * k), y - rb * (0.9f + 1.0f * k));
    }
  }
}

void DustyPattern::drawAntennae(M5Canvas& c, float x, float y, float rb, float pulse) {
  Pixels px = pixelsOf(c);
  const fx::CritterStage stage = fx::critterStage(critter);
  const float len = rb * (stage == fx::CritterStage::Grub ? 0.45f : (stage == fx::CritterStage::Elder ? 1.15f : 0.9f));
  const bool droop = critter.asleep || doze_ > 0.5f;
  for (int s = -1; s <= 1; s += 2) {
    const float bx = x + s * rb * 0.22f, by = y - rb * 0.82f;
    // Feathery, like a moth's: a curving shaft with barbs either side. They
    // sway, lag behind when it walks, and droop when it sleeps.
    const float sway = 0.1f * std::sin(time_ * 1.3f + s) - velX_ / (rb * 18.0f);
    const float base = s * 0.45f + sway + (droop ? s * 0.7f : 0.0f);
    float px0 = bx, py0 = by;
    constexpr int kSeg = 14;
    for (int i = 1; i <= kSeg; ++i) {
      const float t = static_cast<float>(i) / kSeg;
      const float ang = base + s * 0.55f * t * t;
      const float nx = px0 + std::sin(ang) * len / kSeg, ny = py0 - std::cos(ang) * len / kSeg;
      fastdraw::wideLine(c, px0, py0, nx, ny, 1.6f, os::hsv(0.12f, 0.35f, 0.55f));
      if (stage != fx::CritterStage::Grub) {
        const float barb = rb * 0.16f * (1.0f - t * 0.8f);
        for (int side = -1; side <= 1; side += 2) {
          const float ba = ang + side * 1.1f + 0.3f;
          c.drawLine(I(nx), I(ny), I(nx + std::sin(ba) * barb), I(ny - std::cos(ba) * barb * 0.6f),
                     os::hsv(0.1f, 0.3f, 0.32f));
        }
      }
      px0 = nx, py0 = ny;
    }
    // A glowing tip, flaring on the beat.
    const Rgb g = hsvf(0.78f + 0.15f * std::sin(time_ * 0.1f + s), 0.5f, 1.0f);
    const float k = droop ? 0.15f : 0.3f + 0.6f * pulse;
    px.glow(px0, py0, rb * (0.09f + 0.07f * pulse), {g.r * k, g.g * k, g.b * k});
  }
}

void DustyPattern::drawMotes(M5Canvas& c, float x, float y, float rb, float pulse) {
  Pixels px = pixelsOf(c);
  // Specks of playa dust drifting round it, glinting on the beat.
  for (int i = 0; i < 26; ++i) {
    const float sp = 0.05f + 0.03f * (i % 5);
    const float a = i * 2.39996f + time_ * sp;
    const float d = rb * (1.5f + 0.9f * std::fmod(i * 0.618f, 1.0f)) + std::sin(time_ * 0.4f + i) * rb * 0.15f;
    const float mx = x + std::cos(a) * d, my = y + std::sin(a) * d * 0.8f - rb * 0.1f;
    const float tw = 0.5f + 0.5f * std::sin(time_ * (1.0f + 0.13f * i) + i);
    const float k = (0.05f + 0.1f * tw + 0.25f * pulse * (i % 3 == 0 ? 1.0f : 0.3f));
    const Rgb g = hsvf(0.08f + 0.7f * (i % 2), 0.35f, 1.0f);
    px.glow(mx, my, 2.5f + 1.5f * tw, {g.r * k, g.g * k, g.b * k});
  }
}
