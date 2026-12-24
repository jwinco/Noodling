#include "patterns/DustyPattern.h"

#include <cmath>
#include <cstring>
#include <cstdio>

#include "app/Buzz.h"
#include "app/Sound.h"
#include "fx/audio.h"
#include "fx/name.h"
#include "platform/Platform.h"
#include "patterns/DustyProps.h"
#include "patterns/holiday/HolidayArt.h"
#include "patterns/fastdraw.h"
#include "patterns/PartyInfo.h"
#include "patterns/paws/PawsSprites.h"
#include "patterns/bed/BedSprites.h"
#include "patterns/lady/LadySprites.h"
#include "patterns/timber/TimberSprites.h"
#include "patterns/woodies/WoodiesSprites.h"
#include "patterns/reveal/RevealSprites.h"

namespace {

constexpr float kPi = 3.14159265f;
constexpr float kTwoPi = 6.2831853f;
constexpr char kSaveKey[] = "dusty";
constexpr float kSaveEvery = 300.0f;  // seconds, while it is showing
constexpr float kReactFor = 2.6f;     // seconds a reaction shows
constexpr float kAwayToGreet = 3600.0f;

// One Dusty for the whole watch, kept while other apps show.
fx::Critter critter;
bool loaded = false;
bool everShown = false;
int64_t lastEpoch = 0;  // the clock when it last showed, 0 if unknown
uint32_t lastMs = 0;    // the app's time when it last showed
char reactText[48] = "";

// Update 5: its two weeks of growing up, saved beside it.
constexpr char kLifeKey[] = "dustyLife";
fx::DustyLife life;
// Set when the phone changes its age or starts a new egg while it shows, so
// whatever it was doing stops.
bool phoneChanged = false;
int32_t lifeDay = -1;          // "today" for its milestones and surprises
int lifeMonth = 0, lifeDom = 0;  // the date, when the watch knows it

void saveLife() {
  char text[400];
  fx::lifeEncode(life, text, sizeof(text));
  platform::saveText(kLifeKey, text);
}
void loadLife() {
  char text[400];
  if (platform::loadText(kLifeKey, text, sizeof(text))) fx::lifeDecode(text, life);
}

// Its voice: a baby is higher, a big moth a little lower.
float voiceOf(fx::CritterStage s) {
  return s == fx::CritterStage::Grub ? 1.3f : (s == fx::CritterStage::Elder ? 0.88f : 1.08f);
}

// The four care buttons, in an arc round the bottom of the screen, left to
// right: food, water, play, sleep. Each has its own colour, used for its
// ring (how full that need is) and its picture.
constexpr int kButtons = 4;
constexpr float kButtonAngle[kButtons] = {0.94f, 0.31f, -0.31f, -0.94f};  // from straight down, radians
constexpr float kButtonFrom = 0.70f;   // of the radius, from the middle
constexpr float kButtonSize = 0.15f;   // as drawn, of the radius
constexpr float kButtonReach = 0.32f;  // update 6: was 0.26;  // a tap this close counts: kids' fingers miss
constexpr float kButtonHue[kButtons] = {0.0f, 0.58f, 0.33f, 0.76f};  // red, blue, green, purple

void buttonAt(int i, float cx, float cy, float R, float* x, float* y) {
  *x = cx - std::sin(kButtonAngle[i]) * R * kButtonFrom;
  *y = cy + std::cos(kButtonAngle[i]) * R * kButtonFrom;
}

// The two songs it sings when you play with it, taking turns.
int nextSong = 0;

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
  prevX_ = prevY_ = -1;
  prop_ = Prop::None;
  propT_ = 0.0f;
  chewing_ = sipping_ = false;
  blanket_ = critter.asleep ? 1.0f : 0.0f;
  sunT_ = 0.0f;
  wasAsleep_ = critter.asleep;
  act_ = Act::None;
  actT_ = 0.0f;
  bookIdle_ = 0.0f;
  everShown = false;  // catch up on the first frame
  flyT_ = -1.0f;      // already asleep: simply curled up on the lap
  purred_ = true;
  // For recording a game in the simulator: STOPWATCH_SETTING_simGame=<n>
  // makes the play button start game n (0 peekaboo, 1 bubbles, 2 hide and
  // seek or Paws's yarn ball). Nothing on a watch saves this setting.
  const int g = platform::loadSetting("simGame", -1);
  if (g >= 0) nextGame_ = g, songNext_ = false;
}

namespace {
// Update 13: the pet's name, and whether the watch should ask for one.
constexpr char kPetNameKey[] = "petName";
char petNameText[fx::kMaxNameLength + 1] = "Dusty";
bool petNameLoaded = false;
bool petNamed = false;     // a name has been given (saved)
float askNameIn = -1.0f;   // seconds until the name screen opens after hatching
bool askNameNow = false;
// Update 26 (the owner: "remove name your pet as auto and just have it
// question would you like to with yes or no at first"): after hatching the
// pet asks, with a tick and a cross; only the tick opens the name screen.
bool nameQuestion = false;
// Update 27 (the owner: "the first log in to the pet app each day can have a
// wake scene"): the first time the pet screen opens on a new day, the pet is
// still tucked up asleep, then yawns and wakes as the sun comes up.
float wakeScene = 0.0f;    // seconds of it left
float wakeEnergy = 1.0f;   // its energy, put back when it wakes
int wakeDay = -1;          // the day it last woke on screen (saved "wakeDay")

// Update 16: which creature (DustyPattern::creature).
constexpr char kCreatureKey[] = "creature";
int creatureKind = -1;  // -1 until loaded

int loadCreature() {
  if (creatureKind < 0) {
    const int k = platform::loadSetting(kCreatureKey, 0);
    creatureKind = k >= 1 && k <= 3 ? k : 0;
  }
  return creatureKind;
}

void loadPetName() {
  if (petNameLoaded) return;
  petNameLoaded = true;
  char text[fx::kMaxNameLength + 1];
  if (platform::loadText(kPetNameKey, text, sizeof(text)) && text[0] != '\0') {
    std::snprintf(petNameText, sizeof(petNameText), "%s", text);
    petNamed = true;
  } else {
    std::snprintf(petNameText, sizeof(petNameText), "%s", DustyPattern::creatureName(loadCreature()));
  }
}

void saveCritter() {
  int64_t now = 0;
  if (!platform::clockNow(&now)) now = 0;
  char text[160];
  fx::critterEncode(critter, now, text, sizeof(text));
  platform::saveText(kSaveKey, text);
}

// Loads it for the grown-ups page, if Dusty hasn't shown since the watch
// started, catching up the time it was off.
void loadForGrownUps() {
  if (loaded) return;
  loaded = true;
  char text[160];
  int64_t savedAt = 0, now = 0;
  const bool clock = platform::clockNow(&now);
  if (platform::loadText(kSaveKey, text, sizeof(text)) && fx::critterDecode(text, critter, &savedAt)) {
    if (clock && savedAt > 0 && now > savedAt) fx::critterPass(critter, static_cast<float>(now - savedAt));
  }
  loadLife();
  // So its first showing catches up only from here.
  lastEpoch = clock ? now : 0;
  lastMs = platform::millis();
}

constexpr float kDay = 24.0f * 3600.0f;
}  // namespace

void DustyPattern::save() {
  saveCritter();
  sinceSave_ = 0.0f;
}

void DustyPattern::phoneStatus(char* out, size_t size) {
  loadForGrownUps();
  const fx::CritterStage stage = fx::critterStage(critter);
  auto pc = [](float v) { return static_cast<int>(v * 100.0f + 0.5f); };
  std::snprintf(out, size,
                "dusty stage=%s|days=%.1f|food=%d|water=%d|fun=%d|energy=%d|clean=%d|asleep=%d|tricks=%d|book=%d|lonely=%d|name=%s|kind=%s",
                fx::critterStageName(stage), critter.hatched ? critter.age / kDay : 0.0f, pc(critter.food),
                pc(critter.water), pc(critter.fun), pc(critter.energy), pc(critter.clean), critter.asleep ? 1 : 0,
                critter.hatched ? fx::tricksKnown(critter.age) : 0, __builtin_popcount(life.reached),
                fx::critterFeral(critter) ? 1 : 0, petName(), creature() == 4 ? "woodies" : creature() == 3 ? "timber" : (creature() == 2 ? "lady" : (creature() == 1 ? "paws" : "dusty")));
}

void DustyPattern::setAgeDays(float days) {
  loadForGrownUps();
  if (days < 0.0f) days = 0.0f;
  if (days > 365.0f) days = 365.0f;
  critter.hatched = true;
  critter.cracks = fx::kCritterHatchTaps;
  critter.age = days * kDay;
  if (!fx::critterBaby(critter)) critter.clean = 1.0f;
  fx::lifeCheck(life, critter, lifeDay, lifeMonth, lifeDom);
  fx::lifeQuiet(life);
  saveCritter();
  saveLife();
  phoneChanged = true;
}

void DustyPattern::fillUp() {
  loadForGrownUps();
  critter.food = critter.water = critter.fun = critter.energy = critter.clean = 1.0f;
  critter.neglect = 0.0f;
  critter.asleep = false;
  saveCritter();
}

const char* DustyPattern::petName() {
  loadPetName();
  return petNameText;
}

void DustyPattern::setPetName(const char* name) {
  loadPetName();
  char cleaned[fx::kMaxNameLength + 1];
  if (name == nullptr || !fx::cleanName(name, cleaned)) {
    std::snprintf(petNameText, sizeof(petNameText), "%s", creatureName(loadCreature()));
    petNamed = false;
    platform::saveText(kPetNameKey, "");
  } else {
    std::snprintf(petNameText, sizeof(petNameText), "%s", cleaned);
    petNamed = true;
    platform::saveText(kPetNameKey, petNameText);
  }
  std::snprintf(reactText, sizeof(reactText), "I'm %s!", petNameText);
  phoneChanged = true;
}

bool DustyPattern::wantsName() {
  const bool now = askNameNow;
  askNameNow = false;
  return now;
}

void DustyPattern::askForName() { askNameNow = true; }

// Update 26: "Would you like to name your pet?" over the bottom of the
// screen, a green tick (yes) and a red cross (no), big enough for Bjorn.
void DustyPattern::drawNameQuestion(M5Canvas& c, float cx, float cy, float R, float pulse) {
  const float top = cy + R * 0.1f;
  for (int y = static_cast<int>(top); y < c.height(); ++y) {
    const float k = clamp01((y - top) / (R * 0.12f));
    c.drawFastHLine(0, y, c.width(), os::hsv(0.72f, 0.5f, 0.12f * k));
  }
  os::text(c, &fonts::FreeSansBold12pt7b, TFT_WHITE, "Would you like to", cx, cy + R * 0.21f);
  char line[40];
  std::snprintf(line, sizeof(line), "name your %s?", "pet");
  os::text(c, &fonts::FreeSansBold12pt7b, TFT_WHITE, line, cx, cy + R * 0.33f);
  const float ay = cy + R * 0.55f, br = R * 0.14f * (1.0f + 0.04f * pulse);
  const float yx = cx - R * 0.3f, nx = cx + R * 0.3f;
  fastdraw::circle(c, yx, ay, br, os::hsv(0.33f, 0.75f, 0.75f));
  fastdraw::circle(c, nx, ay, br, os::hsv(0.0f, 0.75f, 0.8f));
  // The tick and the cross, thick white strokes.
  const float w = br * 0.22f;
  fastdraw::wideLine(c, yx - br * 0.45f, ay + br * 0.02f, yx - br * 0.1f, ay + br * 0.38f, w, TFT_WHITE);
  fastdraw::wideLine(c, yx - br * 0.1f, ay + br * 0.38f, yx + br * 0.5f, ay - br * 0.36f, w, TFT_WHITE);
  fastdraw::wideLine(c, nx - br * 0.4f, ay - br * 0.4f, nx + br * 0.4f, ay + br * 0.4f, w, TFT_WHITE);
  fastdraw::wideLine(c, nx + br * 0.4f, ay - br * 0.4f, nx - br * 0.4f, ay + br * 0.4f, w, TFT_WHITE);
  os::text(c, &fonts::FreeSans9pt7b, os::hsv(0.33f, 0.3f, 0.95f), "yes", yx, ay + br + R * 0.06f);
  os::text(c, &fonts::FreeSans9pt7b, os::hsv(0.0f, 0.3f, 0.95f), "no", nx, ay + br + R * 0.06f);
}

int DustyPattern::creature() { return loadCreature(); }

// Update 22: Dusty's sayings, without the moth's own lines ("my wings are
// sparkly", "I can fly! a little.", "I ate a moonbeam") for a pet with no
// wings: Lady, Timber and Woodies. Paws has its crow wings.
const char* DustyPattern::petSays(fx::CritterMood mood, fx::CritterStage stage, uint32_t n) const {
  const bool wings = kind_ == fx::kPetKindDusty || kind_ == fx::kPetKindPaws;
  const char* line = fx::critterSays(mood, stage, n);
  for (uint32_t i = 1; !wings && i < 8 && (std::strstr(line, "wing") || std::strstr(line, "fly") ||
                                           std::strstr(line, "moonbeam")); ++i) {
    line = fx::critterSays(mood, stage, n + i);
  }
  return line;
}

// Update 16: Paws eats Artemis's three foods in place of Dusty's fifteen.
int DustyPattern::foodShown(int food) const {
  if (kind_ == fx::kPetKindWoodies) {
    // Update 22: Woodies's canned cat food (WOODIES.md: what he eats), and
    // now and then (one time in three) a fish treat.
    return dustyprops::kWoodiesFood0 + (((food % 3) + 3) % 3 == 0 ? 1 : 0);
  }
  if (kind_ == fx::kPetKindTimber) {
    // Update 21: Timber's dog food, bone biscuit and carrot.
    return dustyprops::kTimberFood0 + ((food % dustyprops::kTimberFoods) + dustyprops::kTimberFoods) % dustyprops::kTimberFoods;
  }
  if (kind_ == fx::kPetKindLady) {
    // Update 20: Lady's cat food and fish treats (Bjorn's choice).
    return dustyprops::kLadyFood0 + ((food % dustyprops::kLadyFoods) + dustyprops::kLadyFoods) % dustyprops::kLadyFoods;
  }
  if (kind_ != fx::kPetKindPaws) return food;
  return dustyprops::kPawsFood0 + ((food % dustyprops::kPawsFoods) + dustyprops::kPawsFoods) % dustyprops::kPawsFoods;
}

const char* DustyPattern::foodName() const {
  static const char* const kPawsFoodNames[dustyprops::kPawsFoods] = {"pineapple", "pepperoni", "cat food hoagie"};
  if (kind_ == fx::kPetKindLady) return foodShown(critter.lastFood) == dustyprops::kLadyFood0 ? "cat food" : "fish treat";
  if (kind_ == fx::kPetKindWoodies) return foodShown(critter.lastFood) == dustyprops::kWoodiesFood0 ? "canned cat food" : "a fish treat";
  if (kind_ == fx::kPetKindTimber) {
    static const char* const kTimberFoodNames[dustyprops::kTimberFoods] = {"dog food", "a bone biscuit", "a carrot"};
    return kTimberFoodNames[foodShown(critter.lastFood) - dustyprops::kTimberFood0];
  }
  if (kind_ != fx::kPetKindPaws) return fx::critterLastFood(critter);
  return kPawsFoodNames[foodShown(critter.lastFood) - dustyprops::kPawsFood0];
}

const char* DustyPattern::creatureName(int kind) {
  if (kind == fx::kPetKindWoodies) return "Woodies";
  if (kind == fx::kPetKindTimber) return "Timber";
  return kind == fx::kPetKindLady ? "Lady" : (kind == fx::kPetKindPaws ? "Paws" : "Dusty");
}

void DustyPattern::setCreature(int kind) {
  kind = kind >= fx::kPetKindPaws && kind <= fx::kPetKindWoodies ? kind : 0;
  loadPetName();
  const bool defaultName = !petNamed;
  creatureKind = kind;
  platform::saveSetting(kCreatureKey, kind);
  if (defaultName) std::snprintf(petNameText, sizeof(petNameText), "%s", creatureName(kind));
  phoneChanged = true;
}

void DustyPattern::newEgg() {
  loadForGrownUps();
  setPetName(nullptr);  // update 13: a new egg gets a new name when it hatches
  const uint32_t seed = critter.seed;
  critter = fx::Critter();
  critter.seed = seed;
  life = fx::DustyLife();
  saveCritter();
  saveLife();
  phoneChanged = true;
}

void DustyPattern::catchUp(const FrameInfo& frame) {
  int64_t now = 0;
  const bool clock = platform::clockNow(&now);
  float away = 0.0f;
  if (!loaded) {
    loaded = true;
    char text[160];
    int64_t savedAt = 0;
    if (platform::loadText(kSaveKey, text, sizeof(text)) && fx::critterDecode(text, critter, &savedAt)) {
      if (clock && savedAt > 0 && now > savedAt) away = static_cast<float>(now - savedAt);
    }
    loadLife();
  } else if (clock && lastEpoch > 0 && now > lastEpoch) {
    away = static_cast<float>(now - lastEpoch);
  } else if (frame.timeMs > lastMs) {
    away = (frame.timeMs - lastMs) / 1000.0f;
  }
  if (away > 1.0f) {
    // Update 33 (the owner: no guilt): time away never leaves it sad. A need
    // fell while away stays no lower than 0.45, above the 0.3 "low" mark, so
    // it doesn't greet the child hungry, thirsty or bored.
    const float before[] = {critter.food, critter.water, critter.fun, critter.energy, critter.clean};
    fx::critterPass(critter, away);
    float* after[] = {&critter.food, &critter.water, &critter.fun, &critter.energy, &critter.clean};
    for (int i = 0; i < 5; ++i) {
      const float floor = before[i] < 0.45f ? before[i] : 0.45f;
      if (*after[i] < floor) *after[i] = floor;
    }
  }
  if (away > 60.0f) save();
  if (away >= kAwayToGreet && critter.hatched) {
    greet_ = 4.0f;
    critter.asleep = false;
    std::snprintf(reactText, sizeof(reactText), "hi %s!", frame.name);
    sound::play(voiced(fx::Sound::Hello), voiceOf(fx::critterStage(critter)));
    reaction_ = kReactFor + 1.0f;
    last_ = fx::CritterReaction::None;
  }
}

void DustyPattern::react(fx::CritterReaction r) {
  using R = fx::CritterReaction;
  using fx::Sound;
  if (r == R::None) return;
  if (r != R::Play && r != R::Purr) singing_ = 0.0f;  // the song (and its ball) stops
  last_ = r;
  reaction_ = kReactFor;
  wobble_ = 1.0f;
  const uint32_t n = critter.seed;
  const float voice = voiceOf(fx::critterStage(critter));
  switch (r) {
    case R::Crack:
      std::snprintf(reactText, sizeof(reactText), "%s", kind_ == fx::kPetKindTimber || kind_ == fx::kPetKindWoodies ? "*rustle*" : (kind_ == fx::kPetKindLady ? "*wiggle*" : "*crack*"));
      sound::play(Sound::Crack, 1.0f, critter.cracks);
      break;
    case R::Hatch:
      std::snprintf(reactText, sizeof(reactText), "hello %s!", name_);
      hatchBurst_ = 0.001f;
      loadPetName();
      // Update 26: a moment after the hello, ask whether to name it (once).
      if (!petNamed) askNameIn = 2.5f;
      sound::play(Sound::Hatch, 1.3f);
      break;
    case R::Yum:
      std::snprintf(reactText, sizeof(reactText), "*munch* %s!", foodName());
      // The munches come with the bites (runProp).
      prop_ = Prop::Food, propT_ = 0.0f, propSounds_ = 0, propFood_ = foodShown(critter.lastFood);
      break;
    case R::Gulp:
      std::snprintf(reactText, sizeof(reactText), "*glug glug glug*");
      // The gulps come as the glass drains (runProp).
      prop_ = Prop::Glass, propT_ = 0.0f, propSounds_ = 0;
      break;
    case R::Bottle:
      fx::lifeReach(life, fx::Milestone::FirstBottle, critter, lifeDay);
      std::snprintf(reactText, sizeof(reactText), "*glug glug* milk!");
      prop_ = Prop::Bottle, propT_ = 0.0f, propSounds_ = 0;
      break;
    case R::Fresh:
      fx::lifeReach(life, fx::Milestone::FirstDiaper, critter, lifeDay);
      std::snprintf(reactText, sizeof(reactText), "all clean! ahhh");
      sound::play(Sound::Sparkle, voice);
      prop_ = Prop::Diaper, propT_ = 0.0f;
      break;
    case R::Full:
      if (fx::critterBaby(critter) && lastCare_ == 1) {
        std::snprintf(reactText, sizeof(reactText), "I'm already clean!");
        sound::play(voiced(Sound::Giggle), voice, n);
        break;
      }
      std::snprintf(reactText, sizeof(reactText), "I'm full!");
      sound::play(Sound::UhOh, voice);
      // What it turned down, shaking side to side.
      if (lastCare_ == 0) {
        prop_ = Prop::FoodNo, propT_ = 0.0f, propFood_ = foodShown(static_cast<int>(n % dustyprops::kFoods));
      } else if (lastCare_ == 1) {
        prop_ = Prop::GlassNo, propT_ = 0.0f;
      }
      break;
    case R::Play: {
      // It sings and dances.
      static constexpr Sound kSongs[] = {Sound::JingleBells, Sound::Twinkle};
      const Sound song = kSongs[nextSong++ % 2];
      std::snprintf(reactText, sizeof(reactText), "%s", song == Sound::JingleBells ? "jingle bells! ~" : "twinkle twinkle ~");
      sound::play(song, voice);
      singing_ = 1.0f;
      fx::lifeReach(life, fx::Milestone::FirstSong, critter, lifeDay);
      break;
    }
    case R::Purr:
      std::snprintf(reactText, sizeof(reactText), "%s", critter.asleep ? "*snuggle*" : "prrrrrr");
      if (!sound::busy()) sound::play(Sound::Purr, voice, n);
      break;
    case R::Giggle:
      std::snprintf(reactText, sizeof(reactText), "hee hee! that tickles!");
      grin_ = 1.4f;
      sound::play(voiced(Sound::Giggle), voice, n);
      break;
    case R::Snore:
      std::snprintf(reactText, sizeof(reactText), "night night");
      sound::play(Sound::Lullaby, 1.0f);
      break;
    case R::Grumpy:
      std::snprintf(reactText, sizeof(reactText), "*yawn* good morning!");
      sound::play(Sound::Yawn, voice, n);
      break;
    case R::None: break;
  }
  if (r != R::Crack && r != R::Purr && r != R::Giggle) {
    save();
    saveLife();
  }
}

void DustyPattern::handleTouch(const FrameInfo& frame, float cx, float cy, float R, float bx, float by, float rb) {
  const TouchInfo& t = frame.touch;
  if (act_ == Act::Routine && !nameQuestion) {  // update 27: the bedtime routine takes every touch
    routineTouch(frame, cx, cy, R, bx, by, rb);
    if (t.down) {
      prevX_ = t.x, prevY_ = t.y;
    } else {
      prevX_ = -1;
    }
    return;
  }
  if (nameQuestion) {
    // Only the two answers count while the question shows.
    if (touches_.tap()) {
      const float tx = touches_.x(), ty = touches_.y();
      const float ay = cy + R * 0.55f;
      if (std::hypot(tx - (cx - R * 0.3f), ty - ay) < R * 0.24f) {
        nameQuestion = false;
        askNameNow = true;  // App opens the name screen
        sound::play(fx::Sound::Ding, 1.0f);
      } else if (std::hypot(tx - (cx + R * 0.3f), ty - ay) < R * 0.24f) {
        nameQuestion = false;
        sound::play(fx::Sound::Pop, 1.0f);
      }
    }
    prevX_ = -1;
    return;
  }

  if (t.down) {
    idle_ = 0.0f;
    lookAt_ = 1.5f;
    lookX_ = t.x, lookY_ = t.y;
    hud_ = 6.0f;
    // A finger moving over the fur (or near it: small fingers wander)
    // strokes it.
    const float d = std::hypot(t.x - bx, t.y - by);
    const bool busy = act_ == Act::Book || act_ == Act::Game;
    if (prevX_ >= 0 && d < rb * 1.7f && critter.hatched && !busy && !petAway()) {
      strokeLen_ += std::hypot(static_cast<float>(t.x - prevX_), static_cast<float>(t.y - prevY_));
      rippleAt_ = fastAtan2(t.y - by, t.x - bx);
      if (strokeLen_ > 70.0f) {
        strokeLen_ = 0.0f;
        happy_ = 1.0f;
        const auto r = fx::critterStroke(critter);
        if (reaction_ <= 0.0f || last_ == fx::CritterReaction::Purr) react(r);
      }
    }
    // Update 17: rubbing or swiping the egg cracks it too, a crack for
    // each good swipe.
    if (prevX_ >= 0 && !critter.hatched) {
      eggStroke_ += std::hypot(static_cast<float>(t.x - prevX_), static_cast<float>(t.y - prevY_));
      if (eggStroke_ > 80.0f && eggCrackWait_ <= 0.0f) {
        eggStroke_ = 0.0f;
        eggCrackWait_ = 0.3f;
        wobble_ = 1.0f;
        react(fx::critterTapEgg(critter));
      }
    }
    prevX_ = t.x, prevY_ = t.y;
  } else {
    prevX_ = prevY_ = -1;
    strokeLen_ = 0.0f;
    eggStroke_ = 0.0f;
  }
  if (!touches_.tap()) return;
  const float tx = touches_.x(), ty = touches_.y();
  if (visitTouch(tx, ty, cx, cy, R, bx, by, rb)) return;
  // Update 17: the disco ball at the top turns the party on and off.
  if (discoShowing() && std::hypot(tx - cx, ty - (cy - R * 0.63f)) < R * 0.17f) {
    party_ = !party_;
    partyQuiet_ = 0.0f;
    if (party_) {
      act_ = Act::None;
      std::snprintf(reactText, sizeof(reactText), "%s", "disco party!");
      reaction_ = kReactFor;
      last_ = fx::CritterReaction::None;
      sound::play(fx::Sound::Sparkle, 1.0f);
    } else {
      sound::play(fx::Sound::Pop, 1.0f);
    }
    return;
  }
  if (critter.hatched && !hosting() && lifeTouch(tx, ty, cx, cy, R, bx, by, rb)) return;
  // The egg: a tap anywhere counts.
  if (!critter.hatched) {
    react(fx::critterTapEgg(critter));
    return;
  }
  // The nearest button, if the tap is anywhere near it.
  // Off the pet the reach is wider (taps near the bottom edge land loosely);
  // on its fur a tap is a pet unless it is right by a button.
  int best = -1;
  float bestD = R * (std::hypot(tx - bx, ty - by) > rb ? kButtonReach : 0.26f);
  for (int i = 0; i < kButtons && !playShowing(); ++i) {
    float x, y;
    buttonAt(i, cx, cy, R, &x, &y);
    const float d = std::hypot(tx - x, ty - y);
    if (d < bestD) best = i, bestD = d;
  }
  if (best >= 0) pressed_[best] = 0.35f;
  lastCare_ = best;
  switch (best) {
    // A baby has a bottle (food and drink at once) and a diaper instead.
    case 0: react(fx::critterBaby(critter) ? fx::critterBottle(critter) : fx::critterFeed(critter)); break;
    case 1: react(fx::critterBaby(critter) ? fx::critterChange(critter) : fx::critterWater(critter)); break;
    case 2:
      // Play: a song, then a game, in turn (once it knows a game).
      if (!critter.asleep && !songNext_ && !hosting() && fx::petGamesKnown(critter.age) > 0) {
        fx::critterPlay(critter);
        startAct(Act::Game, nextGame_++ % fx::petGamesKnown(critter.age));
      } else {
        react(fx::critterPlay(critter));
      }
      songNext_ = !songNext_;
      break;
    case 3: react(fx::critterSleep(critter)); break;
    default: react(fx::critterPet(critter)); break;  // a tap anywhere else pets it
  }
  // A guest gets what the host's pet gets, and its own watch hears of it.
  if (hosting() && best >= 0 && best <= 2) pets_->careForGuest(best);
}

void DustyPattern::render(M5Canvas& canvas, const FrameInfo& frame) {
  if (!everShown) {
    catchUp(frame);
    everShown = true;
  }
  const float dt = frame.dt;
  dt_ = dt;
  // Update 26: until the grown-ups give the child's name, the default
  // "Name" read as "hello Name!"; say "friend" instead.
  name_ = std::strcmp(frame.name, fx::kDefaultName) == 0 ? "friend" : frame.name;
  kind_ = static_cast<uint8_t>(loadCreature());
  time_ += dt;
  beat_.update(dt, frame.audio);
  touches_.update(dt, frame.touch);
  sinceBeat_ = beat_.beat() ? 0.0f : sinceBeat_ + dt;
  runParty(frame);
  // Singing, it dances to its own song: the microphone is paused meanwhile.
  if (singing_ > 0.0f && !sound::busy()) singing_ = 0.0f;
  const bool music = sinceBeat_ < 2.5f || singing_ > 0.0f || (party_ && loud_ > 0.2f);
  const float pulse = singing_ > 0.0f ? std::pow(0.5f + 0.5f * std::cos(time_ * kTwoPi * 1.5f), 3.0f) : beat_.pulse();

  fx::critterPass(critter, dt, music ? 1.0f : 0.0f);
  if (phoneChanged) {
    phoneChanged = false;
    act_ = Act::None;
    prop_ = Prop::None;
    reaction_ = 0.0f;
  }
  runRoutineAsk();  // update 27
  runLife(frame);
  music_ = music;
  danceT_ += dt * 2.2f;
  runVisits(frame);
  runBedtime(frame);
  if (askNameIn >= 0.0f) {
    askNameIn -= dt;
    if (askNameIn < 0.0f) nameQuestion = true;
  }
  // Update 10: a gentle double buzz when a need first runs low (the moment
  // its button starts to bounce), once until it is looked after again.
  {
    const bool baby = fx::critterBaby(critter);
    const float levels[kButtons] = {baby ? std::fmin(critter.food, critter.water) : critter.food,
                                    baby ? critter.clean : critter.water, critter.fun, critter.energy};
    const bool canNeed = critter.hatched && !critter.asleep && !petAway();
    bool newlyLow = false;
    for (int i = 0; i < kButtons; ++i) {
      if (levels[i] < 0.3f && !needLow_[i]) {
        needLow_[i] = true;
        newlyLow = newlyLow || (needsKnown_ && canNeed);
      } else if (levels[i] > 0.4f) {
        needLow_[i] = false;
      }
    }
    needsKnown_ = true;
    // Update 33 (the owner: no guilt, nothing to pull the kids back): no buzz
    // when a need runs low; the buttons' rings show it when they look.
    (void)newlyLow;
  }
  int64_t now = 0;
  lastEpoch = platform::clockNow(&now) ? now : 0;
  lastMs = frame.timeMs;
  sinceSave_ += dt;
  if (sinceSave_ > kSaveEvery) save();

  const float cx = canvas.width() * 0.5f, cy = canvas.height() * 0.5f;
  const float R = cx < cy ? cx : cy;
  const fx::CritterStage stage = fx::critterStage(critter);
  const float scale = stage == fx::CritterStage::Grub ? 0.88f : (stage == fx::CritterStage::Elder ? 1.05f : 1.0f);
  float rb = R * 0.37f * scale;  // big, for small eyes and fingers

  // Walking to the low side when the watch is tilted, at a steady pace.
  const bool awake = critter.hatched && !critter.asleep && doze_ < 0.5f;
  const float target = awake ? std::fmax(-0.7f, std::fmin(0.7f, frame.gravity.x)) * R * 0.42f : 0.0f;
  const float step = (target - posX_) * std::fmin(1.0f, dt * 1.6f);
  const float maxStep = R * 0.5f * dt;
  posX_ += std::fmax(-maxStep, std::fmin(maxStep, step));
  velX_ = dt > 0.0f ? step / dt : 0.0f;
  stride_ += std::fabs(velX_) * dt * 0.05f;

  float bx = cx + posX_, by = cy - R * 0.1f;
  handleTouch(frame, cx, cy, R, bx, by, rb);

  // Shaken: dizzy for a bit (not while brushing: a wiggle brushes, update 27).
  const float shook = shake_.update(dt, frame.gravity);
  moved_ = shook > 0.25f ? 0.2f : std::fmax(0.0f, moved_ - dt);
  if (shook > 0.6f && critter.hatched && act_ != Act::Routine) {
    if (dizzy_ <= 0.0f) {
      std::snprintf(reactText, sizeof(reactText), "%s", critter.asleep ? "huh? what?" : "whoa! wheee!");
      sound::play(fx::Sound::Dizzy, voiceOf(stage));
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
  for (float& p : pressed_) down(p);
  down(lookAt_);
  down(happy_, 0.4f);
  down(greet_);
  down(grin_);
  down(eggCrackWait_);
  down(hop_, 3.0f);
  if (hatchBurst_ > 0.0f) hatchBurst_ = hatchBurst_ < 1.4f ? hatchBurst_ + dt : 0.0f;
  down(sunT_);
  {
    const PartyInfo* info = frame.party;
    if (wakeDay < 0) wakeDay = platform::loadSetting("wakeDay", 0);
    if (info != nullptr && info->timeKnown && wakeScene <= 0.0f) {
      const int today = info->local.year * 400 + info->local.month * 32 + info->local.day;
      if (today != wakeDay) {
        wakeDay = today;
        platform::saveSetting("wakeDay", today);
        if (critter.hatched && !critter.asleep && !info->bedtime && !petAway() && !hosting() && act_ == Act::None &&
            info->local.hour >= 5) {
          wakeScene = 2.8f;
          wakeEnergy = critter.energy;
          critter.asleep = true;
          wasAsleep_ = true;
          blanket_ = 1.0f;
        }
      }
    }
    if (wakeScene > 0.0f) {
      wakeScene -= dt;
      critter.asleep = true;
      if (critter.energy > 0.9f) critter.energy = 0.9f;  // or it would wake by itself
      if (wakeScene <= 0.0f) {
        critter.asleep = false;
        critter.energy = wakeEnergy;
        std::snprintf(reactText, sizeof(reactText), "*yawn* good morning!");
        reaction_ = 2.5f;
        sound::play(fx::Sound::Yawn, voiceOf(stage));
      }
    }
  }
  if (wasAsleep_ && !critter.asleep) sunT_ = 3.0f;  // good morning!
  // Update 16: Paws flies off to the lap as it falls asleep on screen, and
  // purrs once it has settled there.
  if (!critter.asleep) {
    flyT_ = -1.0f;
  } else if (!wasAsleep_) {
    flyT_ = 0.0f, purred_ = false;
  } else if (flyT_ >= 0.0f) {
    flyT_ += dt;
  }
  if (cat() && critter.asleep && !purred_ && flyT_ > 3.6f && !sound::busy()) {
    purred_ = true;
    sound::play(fx::Sound::Purr, voiceOf(stage));
  }
  wasAsleep_ = critter.asleep;
  blanket_ += (critter.asleep ? 1.0f : -1.6f) * dt;
  blanket_ = clamp01(blanket_);
  runProp(cx, cy, R, bx, by, rb);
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
  // (The Party Puck's Dusty also blinks sideways and lets one eye wander:
  // left out here, for small children.)
  if (false && time_ > membraneAt_ && membraneT_ < 0.0f) membraneT_ = 0.0f;
  if (membraneT_ >= 0.0f) {
    membraneT_ += dt;
    if (membraneT_ > 0.7f) {
      membraneT_ = -1.0f;
      membraneAt_ = time_ + 9.0f + (hash(static_cast<uint32_t>(time_ * 613.0f)) % 9000) / 1000.0f;
    }
  }
  if (false && time_ > lazyAt_) {
    lazy_ += dt * 0.5f;
    if (lazy_ > 1.6f) {
      lazy_ = 0.0f;
      lazyAt_ = time_ + 5.0f + (hash(static_cast<uint32_t>(time_ * 331.0f)) % 7000) / 1000.0f;
    }
  }
  if (time_ > grinAt_ && critter.hatched && !critter.asleep && !sound::busy() && !party_) {
    sound::play(voiced(fx::Sound::Chirp), voiceOf(stage), static_cast<uint32_t>(time_));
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
    mutterAt_ = time_ + 15.0f;
    // It says it out loud in its own babble (not while asleep, and not
    // over a song or another sound).
    if (critter.hatched && !critter.asleep && doze_ < 0.5f && !sound::busy() && time_ > 2.0f && !party_) {
      sound::say(petSays(fx::critterMood(critter), stage, mutter_), voiceOf(stage));
    }
  }
  // Snoring now and then while it sleeps.
  if (critter.asleep && time_ > snoreAt_ && !sound::busy()) {
    snoreAt_ = time_ + 14.0f;
    sound::play(fx::Sound::Snore, voiceOf(stage));
  }
  if (false) {
  }

  canvas.fillScreen(TFT_BLACK);
  if (canvas.getBuffer() == nullptr) return;

  // The sky behind it: night while it sleeps, the sun when it wakes.
  dustyprops::night(canvas, cx, cy, R, blanket_, time_);
  dustyprops::sun(canvas, cx + R * 0.5f, cy - R * 0.48f, R * 0.1f, clamp01(sunT_ / 0.8f) * clamp01((3.0f - sunT_) / 0.5f), time_);
  if (critter.hatched) drawDisco(canvas, cx, cy, R, pulse, false);
  if (!critter.hatched) {
    drawEgg(canvas, cx, by + rb * 0.1f, rb * 1.1f, pulse);
  } else {
    // A steady sway while there's music, a hop while greeting; the beat
    // squashes it and lifts its light.
    const bool asleep = critter.asleep;
    // (danceT_: a sway clock kept in step with the friend's pet, update 9.)
    if (music && !asleep) bx += std::sin(danceT_) * rb * (together_ || party_ ? 0.14f : 0.1f);
    if (party_ && !asleep) by -= hop_ * hop_ * rb * 0.16f;  // update 17: a hop on each beat
    bx += std::sin(time_ * 31.0f) * rb * 0.05f * wobble_;
    if (greet_ > 0.0f) by -= std::fabs(std::sin(time_ * 7.0f)) * rb * 0.25f;
    by += rb * (asleep || doze_ > 0.5f ? 0.12f : 0.0f) + std::sin(time_ * 1.7f) * rb * 0.02f;
    if (act_ == Act::Book) {
      drawBook(canvas, cx, cy, R);
      return;
    }
    bool actRan = false;
    if (act_ == Act::Routine && actWhich_ == 2) {  // update 27: the bedtime story
      runAct(cx, cy, R, &bx, &by, &rb);  // its pages turn here
      actRan = true;  // update 37: not twice (the pet with its book showed a frame early)
      if (act_ == Act::Routine && actWhich_ == 2 && routinePose() < 0) {
        drawStory(canvas, cx, cy, R);
        return;
      }
    }
    if (!actRan) runAct(cx, cy, R, &bx, &by, &rb);
    const float baseY = by;
    const bool here = placeForVisit(cx, cy, R, &bx, &by, &rb);
    if (!here) drawNest(canvas, cx, cy, R, pulse);
    drawActBehind(canvas, cx, cy, R, bx, by, rb);
    const bool bedArt = here && rb > 2.0f && routinePose() >= 0;  // update 37
    if (bedArt) drawBedPose(canvas, bx, by, rb, pulse);
    const bool onLap = here && (bedArt || drawPawsBedtime(canvas, cx, cy, R, bx, by, rb, pulse) ||
                                drawLadyBedtime(canvas, cx, cy, R, bx, by, rb, pulse) ||
                                drawTimberBedtime(canvas, cx, cy, R, bx, by, rb, pulse) ||
                                drawWoodiesBedtime(canvas, cx, cy, R, bx, by, rb, pulse));
    inNest_ = act_ == Act::None && !hosting();
    if (here && !onLap && rb > 2.0f) drawDusty(canvas, bx, by, rb, pulse);
    inNest_ = false;
    // Paws's food and drink go to its mouth, wherever its picture puts it.
    if (here && !onLap && spritePet() && rb > 2.0f) {
      drawProps(canvas, cx, cy, R, mouthX_, mouthY_ - rb * 0.4f, rb);
    } else if (here && !onLap) {
      drawProps(canvas, cx, cy, R, bx, by, rb);
    }
    drawActFront(canvas, cx, cy, R, bx, by, rb);
    if (act_ == Act::Routine && here) drawRoutineFront(canvas, cx, cy, R, bx, by, rb);
    lastGuestY_ = baseY;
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
    // Update 17: singing along, notes float up from it.
    if (here && !onLap && singAlong_ > 0.3f) {
      for (int i = 0; i < 3; ++i) {
        const float k = std::fmod(time_ * 0.6f + i / 3.0f, 1.0f);
        dustyprops::note(canvas, bx + rb * (0.7f + 0.25f * std::sin(time_ * 2.0f + i)), by - rb * (0.2f + k * 1.3f),
                         R * 0.05f, std::fmod(0.1f + i * 0.3f + time_ * 0.05f, 1.0f), (1.0f - k) * singAlong_);
      }
    }
    // Update 20 (the owner's idea): during a visit the four play-together
    // buttons take the care buttons' place at the bottom, leaving the top
    // free for the disco ball and room for bigger pets.
    if (!petAway() && act_ != Act::Routine) {  // update 27: not during the bedtime routine
      if (!playShowing()) drawButtons(canvas, cx, cy, R, pulse);
      if (!hosting()) drawLifeButtons(canvas, cx, cy, R, bx, by, rb);
    }
    if (act_ != Act::Routine) drawDisco(canvas, cx, cy, R, pulse, true);
  }
  drawVisitFront(canvas, cx, cy, R, pulse, critter.hatched ? lastGuestY_ : cy - R * 0.1f);
  if (nameQuestion) drawNameQuestion(canvas, cx, cy, R, pulse);

  // What it says, quietly at the top: a reaction, or a mutter for a few
  // seconds after each new one.
  const fx::CritterMood mood = fx::critterMood(critter);
  const char* says = nullptr;
  if (reaction_ > 0.0f || act_ == Act::Routine) {  // update 27: the routine's words stay up
    says = reactText;
  } else if (!critter.hatched) {
    says = kind_ == fx::kPetKindTimber || kind_ == fx::kPetKindWoodies
               ? (critter.cracks == 0 ? "tap the box" : critter.cracks < 3 ? "what's in there?" : critter.cracks == 3 ? "peekaboo!" : "he's popping out!")
         : kind_ == fx::kPetKindLady ? (critter.cracks == 0 ? "tap the rug" : critter.cracks < 3 ? "what's under there?" : critter.cracks == 3 ? "peekaboo!" : "she's coming out!")
                                     : (critter.cracks == 0 ? "tap the egg" : "keep tapping");
  } else if (mutterAt_ - time_ > 7.0f) {
    says = doze_ > 0.5f ? "zzz" : petSays(mood, stage, mutter_);
  }
  if (says) {
    os::text(canvas, &fonts::FreeSans9pt7b, last_ == fx::CritterReaction::Giggle && reaction_ > 0.0f
                                                ? os::hsv(0.97f, 0.6f, 1.0f)
                                                : os::hsv(0.75f, 0.15f, 0.85f),
             says, cx, cy - R * 0.82f);
  }
}

void DustyPattern::drawButtons(M5Canvas& c, float cx, float cy, float R, float pulse) {
  // Always there, big, and each its own colour with a picture that needs no
  // reading: a red apple (food), a blue water drop, a green music note (play:
  // it sings) and a purple night with a moon (bedtime), or a sun to wake it.
  // The ring round each shows how full that need is; a button that's needed
  // bounces and its ring flashes.
  const bool baby = fx::critterBaby(critter);
  const float levels[kButtons] = {baby ? std::fmin(critter.food, critter.water) : critter.food,
                                  baby ? critter.clean : critter.water, critter.fun, critter.energy};
  const float bright = 0.78f + 0.22f * clamp01(hud_ / 0.6f);
  for (int i = 0; i < kButtons; ++i) {
    float x, y;
    buttonAt(i, cx, cy, R, &x, &y);
    const float r = R * kButtonSize;
    const bool low = levels[i] < 0.3f;
    if (low) y -= std::fabs(std::sin(time_ * 4.0f + i)) * r * 0.25f;
    const float press = pressed_[i] > 0.0f ? 1.0f + 0.15f * std::sin(pressed_[i] / 0.35f * kPi) : 1.0f;
    const float h = kButtonHue[i];
    const float k = bright * (0.9f + 0.1f * pulse);
    fastdraw::circle(c, I(x), I(y), I(r * press), os::hsv(h, 0.75f, 0.32f * k));
    // Its ring: dim all round, bright as far as the need is met.
    const int ro = I(r * press + 7), ri = I(r * press + 2);
    c.fillArc(I(x), I(y), ro, ri, 0.0f, 360.0f, os::hsv(h, 0.6f, 0.15f));
    const bool flash = low && std::fmod(time_, 0.8f) < 0.4f;
    const float span = 360.0f * clamp01(levels[i]);
    if (span > 1.0f) {
      c.fillArc(I(x), I(y), ro, ri, -90.0f, -90.0f + span, flash ? os::hsv(h, 0.2f, 1.0f) : os::hsv(h, 0.8f, 0.95f * k));
    }
    drawIcon(c, i, x, y, r * press, k);
  }
}

void DustyPattern::drawIcon(M5Canvas& c, int which, float x, float y, float r, float k) {
  switch (which) {
    case 0:
      if (fx::critterBaby(critter)) {  // a baby's bottle of milk
        const uint16_t milk = os::hsv(0.1f, 0.08f, 1.0f * k);
        c.fillRoundRect(I(x - r * 0.26f), I(y - r * 0.3f), I(r * 0.52f), I(r * 0.9f), I(r * 0.14f), milk);
        c.fillRect(I(x - r * 0.3f), I(y - r * 0.42f), I(r * 0.6f), I(r * 0.16f), os::hsv(0.58f, 0.45f, 1.0f * k));
        c.fillEllipse(I(x), I(y - r * 0.56f), I(r * 0.13f), I(r * 0.18f), os::hsv(0.08f, 0.4f, 1.0f * k));
        for (int line = 0; line < 2; ++line) {
          c.drawFastHLine(I(x - r * 0.1f), I(y + r * (0.05f + 0.22f * line)), I(r * 0.2f), os::hsv(0.58f, 0.5f, 0.8f * k));
        }
        break;
      }
      {  // a red apple with a green leaf
      const uint16_t apple = os::hsv(0.99f, 0.85f, 0.95f * k);
      fastdraw::circle(c, I(x - r * 0.22f), I(y + r * 0.08f), I(r * 0.48f), apple);
      fastdraw::circle(c, I(x + r * 0.22f), I(y + r * 0.08f), I(r * 0.48f), apple);
      fastdraw::circle(c, I(x - r * 0.3f), I(y - r * 0.1f), I(r * 0.13f), os::hsv(0.0f, 0.25f, 1.0f * k));
      fastdraw::wideLine(c, x, y - r * 0.3f, x + r * 0.06f, y - r * 0.68f, r * 0.12f, os::hsv(0.08f, 0.6f, 0.55f * k));
      c.fillEllipse(I(x + r * 0.32f), I(y - r * 0.58f), I(r * 0.26f), I(r * 0.12f), os::hsv(0.33f, 0.8f, 0.85f * k));
      break;
    }
    case 1:
      if (fx::critterBaby(critter)) {  // a diaper
        const uint16_t white = os::hsv(0.6f, 0.04f, 1.0f * k);
        c.fillTriangle(I(x - r * 0.5f), I(y - r * 0.3f), I(x + r * 0.5f), I(y - r * 0.3f), I(x), I(y + r * 0.45f), white);
        c.fillRoundRect(I(x - r * 0.52f), I(y - r * 0.42f), I(r * 1.04f), I(r * 0.36f), I(r * 0.1f), white);
        fastdraw::circle(c, I(x - r * 0.5f), I(y - r * 0.28f), I(r * 0.1f), os::hsv(0.58f, 0.6f, 1.0f * k));
        fastdraw::circle(c, I(x + r * 0.5f), I(y - r * 0.28f), I(r * 0.1f), os::hsv(0.58f, 0.6f, 1.0f * k));
        fastdraw::circle(c, I(x), I(y - r * 0.08f), I(r * 0.08f), os::hsv(0.95f, 0.5f, 1.0f * k));
        break;
      }
      {  // a blue water drop
      const uint16_t drop = os::hsv(0.57f, 0.7f, 1.0f * k);
      fastdraw::circle(c, I(x), I(y + r * 0.2f), I(r * 0.46f), drop);
      c.fillTriangle(I(x), I(y - r * 0.68f), I(x - r * 0.42f), I(y + r * 0.04f), I(x + r * 0.42f), I(y + r * 0.04f), drop);
      fastdraw::circle(c, I(x - r * 0.16f), I(y + r * 0.1f), I(r * 0.12f), os::hsv(0.57f, 0.1f, 1.0f * k));
      break;
    }
    case 2: {  // a green music note
      const uint16_t note = os::hsv(0.33f, 0.7f, 1.0f * k);
      c.fillEllipse(I(x - r * 0.2f), I(y + r * 0.4f), I(r * 0.27f), I(r * 0.19f), note);
      fastdraw::wideLine(c, x + r * 0.05f, y + r * 0.38f, x + r * 0.05f, y - r * 0.6f, r * 0.12f, note);
      fastdraw::wideLine(c, x + r * 0.05f, y - r * 0.6f, x + r * 0.46f, y - r * 0.32f, r * 0.14f, note);
      break;
    }
    default: {
      if (critter.asleep) {  // a sun, to wake it
        const uint16_t sun = os::hsv(0.13f, 0.85f, 1.0f * k);
        fastdraw::circle(c, I(x), I(y), I(r * 0.32f), sun);
        for (int ray = 0; ray < 8; ++ray) {
          const float a = ray * kTwoPi / 8.0f;
          fastdraw::wideLine(c, x + std::cos(a) * r * 0.46f, y + std::sin(a) * r * 0.46f, x + std::cos(a) * r * 0.68f,
                             y + std::sin(a) * r * 0.68f, r * 0.09f, sun);
        }
      } else {  // a yellow moon on the purple night, and a star
        fastdraw::circle(c, I(x - r * 0.06f), I(y + r * 0.04f), I(r * 0.52f), os::hsv(0.14f, 0.45f, 1.0f * k));
        fastdraw::circle(c, I(x + r * 0.2f), I(y - r * 0.14f), I(r * 0.46f), os::hsv(0.76f, 0.75f, 0.32f * k));
        fastdraw::circle(c, I(x + r * 0.42f), I(y + r * 0.36f), I(r * 0.07f), os::hsv(0.14f, 0.2f, 1.0f * k));
      }
      break;
    }
  }
}

void DustyPattern::drawEgg(M5Canvas& c, float x, float y, float r, float pulse) {
  if (kind_ == fx::kPetKindPaws) return drawPawsEgg(c, x, y, r, pulse);
  if (drawHiddenStart(c, x, y, r, pulse)) return;  // update 26: Lady's rug, Timber's and Woodies's boxes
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
      // Update 12: in 2 x 2 squares, like the fur.
      for (int py = I(ly) - reach; py <= I(ly) + reach; py += 2) {
        for (int pxi = I(lx) - reach; pxi <= I(lx) + reach; pxi += 2) {
          const float dx = pxi + 0.5f - lx, dy = py + 0.5f - ly;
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
          const float wa = clamp01((1.0f - d) * 6.0f) * 0.85f;
          px.blend(pxi, py, col, wa), px.blend(pxi + 1, py, col, wa);
          px.blend(pxi, py + 1, col, wa), px.blend(pxi + 1, py + 1, col, wa);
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
  const bool feral = fx::critterFeral(critter);
  const bool elder = stage == fx::CritterStage::Elder;
  const float sx = rb * (1.0f + 0.06f * pulse) * (1.0f + 0.02f * std::sin(time_ * 1.9f));
  const float sy = rb * (1.0f - 0.05f * pulse) * (1.0f - 0.02f * std::sin(time_ * 1.9f)) *
                   (critter.asleep || doze_ > 0.5f ? 0.9f : 1.0f);
  const float shaggy = feral ? 0.3f : 0.17f;
  const float dim = critter.asleep ? 0.65f : 1.0f - 0.25f * doze_;
  const float tipHue = 0.78f + 0.06f * std::sin(time_ * 0.07f);
  const float reach = 1.35f;
  const int x0 = I(x - sx * reach), x1 = I(x + sx * reach), y0 = I(y - sy * reach), y1 = I(y + sy * reach);
  const float invSx = 1.0f / sx, invSy = 1.0f / sy;
  // Update 12: worked out once per 2 x 2 square of pixels (the fur was the
  // heaviest thing on the watch, about 54,000 pixels a frame).
  auto add4 = [&](int qx, int qy, Rgb g) {
    px.add(qx, qy, g), px.add(qx + 1, qy, g), px.add(qx, qy + 1, g), px.add(qx + 1, qy + 1, g);
  };
  auto blend4 = [&](int qx, int qy, Rgb g, float k) {
    px.blend(qx, qy, g, k), px.blend(qx + 1, qy, g, k), px.blend(qx, qy + 1, g, k), px.blend(qx + 1, qy + 1, g, k);
  };
  for (int py = y0; py <= y1; py += 2) {
    if (py < -1 || py >= px.h) continue;
    const float v = (py + 0.5f - y) * invSy;
    for (int pxi = x0; pxi <= x1; pxi += 2) {
      if (pxi < -1 || pxi >= px.w) continue;
      const float u = (pxi + 0.5f - x) * invSx;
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
          add4(pxi, py, {g.r * k, g.g * k, g.b * k});
        }
        continue;
      }
      // Lit from above left, as a ball.
      const float w = r2 < 1.0f ? std::sqrt(1.0f - r2) : 0.0f;
      const float diff = clamp01(-0.42f * u - 0.55f * v + 0.72f * w);
      // Warm amber at the heart of the fur, violet towards the tips.
      const float outer = smooth(0.15f, 0.95f, nr);
      // (heartHue_: Dusty's amber, or a visiting pet's own colour.)
      float toTip = tipHue - heartHue_;
      toTip -= std::floor(toTip + 0.5f);
      const float hue = heartHue_ + toTip * outer;  // the short way round to the tips' violet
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
      blend4(pxi, py, col, alpha);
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
  if (feral) lid = std::fmax(lid, 0.28f);
  if (mood == fx::CritterMood::Sleepy) lid = std::fmax(lid, 0.4f);
  const float membrane = membraneT_ >= 0.0f ? std::sin(membraneT_ / 0.7f * kPi) : 0.0f;
  // Two big matching eyes, a little apart, as a baby animal's.
  const float erL = rb * (grub ? 0.42f : 0.37f), erR = erL;
  drawEye(c, x - rb * 0.4f, y - rb * 0.04f, erL, pulse, 0.55f, gazeX_, gazeY_, lid, membrane, true);
  drawEye(c, x + rb * 0.4f, y - rb * 0.04f, erR, pulse, 0.55f, gazeX_, gazeY_, lid, membrane, false);
  // Closed, the eyes are soft curved lines of lashes.
  if (lid > 0.8f) {
    const float ex[2] = {x - rb * 0.4f, x + rb * 0.4f}, eyy[2] = {y - rb * 0.04f, y - rb * 0.04f};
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
  // The mouth: a small soft "w", or a big open smile when it giggles,
  // sings or is happy.
  Pixels px = pixelsOf(c);
  const float my = y + rb * 0.4f;
  const uint16_t ink = to565({0.06f, 0.02f, 0.05f});
  const bool sings = singing_ > 0.0f || singAlong_ > 0.3f;  // update 17: or sings along
  const bool grinning = (grin_ > 0.0f || sings || greet_ > 0.0f) && !asleep;
  if (grinning) {
    const float open = sings ? 0.55f + 0.45f * std::fabs(std::sin(time_ * 9.0f)) : 1.0f;
    const float w = rb * 0.36f, depth = rb * 0.2f * open;
    for (int k = 0; k <= 30; ++k) {
      const float t = k / 30.0f * 2.0f - 1.0f;
      const float mx = x + t * w * 0.5f;
      const float top = my - rb * 0.04f;
      const float bottom = top + depth * std::sqrt(std::fmax(0.0f, 1.0f - t * t));
      c.drawFastVLine(I(mx), I(top), I(bottom - top) + 1, to565({0.22f, 0.03f, 0.08f}));
      // A little pink tongue.
      if (std::fabs(t) < 0.45f && bottom - top > 5.0f) {
        c.drawFastVLine(I(mx), I(bottom - (bottom - top) * 0.4f), I((bottom - top) * 0.4f), to565({0.95f, 0.45f, 0.6f}));
      }
    }
  } else if (chewing_ || sipping_) {
    const float open = sipping_ ? 0.7f : 0.5f + 0.5f * std::sin(time_ * 18.0f);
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

// --------------------------------------------------------------- props ---

namespace {
constexpr float kBiteAt[3] = {0.7f, 1.3f, 1.9f};  // seconds after it is given
constexpr float kFoodFor = 2.6f;
constexpr float kGulpAt[2] = {1.0f, 1.7f};
constexpr float kGlassFor = 2.8f;
constexpr float kNoFor = 2.2f;

float ease(float t) {
  t = clamp01(t);
  return t * t * (3.0f - 2.0f * t);
}
}  // namespace

// Moves the food or the glass along, with its sounds, and has it watched.
void DustyPattern::runProp(float cx, float cy, float R, float bx, float by, float rb) {
  chewing_ = sipping_ = false;
  if (prop_ == Prop::None) return;
  propT_ += dt_;
  const float voice = voiceOf(fx::critterStage(critter));
  float lookX = bx, lookY = by + rb * 0.6f;
  switch (prop_) {
    case Prop::Food:
      if (propSounds_ < 3 && propT_ >= kBiteAt[propSounds_]) {
        sound::play(fx::Sound::Munch, 1.0f + 0.05f * propSounds_, critter.seed + propSounds_);
        ++propSounds_;
      }
      chewing_ = propT_ > kBiteAt[0] - 0.1f && propT_ < kFoodFor - 0.2f;
      if (propT_ > kFoodFor) prop_ = Prop::None;
      break;
    case Prop::Diaper:
      lookX = bx, lookY = by + rb * 0.9f;
      if (propT_ > 1.8f) prop_ = Prop::None;
      break;
    case Prop::Bottle:
    case Prop::Glass:
      if (propSounds_ < 2 && propT_ >= kGulpAt[propSounds_]) {
        sound::play(fx::Sound::Gulp, voice, critter.seed + propSounds_);
        ++propSounds_;
      }
      sipping_ = propT_ > 0.8f && propT_ < 2.2f;
      lookX = bx + rb * 0.6f, lookY = by + rb * 0.2f;
      if (propT_ > kGlassFor) prop_ = Prop::None;
      break;
    default:
      lookX = bx + rb * 0.8f, lookY = by + rb * 0.4f;
      if (propT_ > kNoFor) prop_ = Prop::None;
      break;
  }
  (void)cx, (void)cy, (void)R;
  // It watches what it is given.
  if (propT_ < 1.2f) lookAt_ = std::fmax(lookAt_, 0.3f), lookX_ = lookX, lookY_ = lookY;
}

void DustyPattern::drawProps(M5Canvas& c, float cx, float cy, float R, float bx, float by, float rb) {
  // Tucked in for the night.
  dustyprops::blanket(c, bx, by, rb, ease(blanket_), time_);

  // A ball bouncing on its head while it sings, in time with the song.
  if (singing_ > 0.0f) {
    const float br = rb * 0.24f;
    const float hop = std::fabs(std::sin(time_ * kPi * 1.5f));
    const float squash = hop < 0.2f ? 0.22f * (1.0f - hop / 0.2f) : 0.0f;
    dustyprops::ball(c, bx, by - rb * 1.02f - br - hop * rb * 0.45f, br, time_ * 3.0f, squash);
    // And music notes floating up round it.
    for (int i = 0; i < 3; ++i) {
      const float k = std::fmod(time_ * 0.45f + i / 3.0f, 1.0f);
      const float side = i == 1 ? 1.0f : -1.0f;
      dustyprops::note(c, bx + side * rb * (1.15f + 0.25f * k) + std::sin(time_ * 3.0f + i) * rb * 0.08f,
                       by - rb * (0.1f + 0.9f * k), rb * 0.17f, 0.33f + 0.25f * i, std::sin(k * kPi));
    }
  }

  // Hearts when it's petted.
  if (reaction_ > 0.0f && (last_ == fx::CritterReaction::Purr || last_ == fx::CritterReaction::Giggle)) {
    const float t = (kReactFor - reaction_) / kReactFor;
    for (int i = 0; i < 3; ++i) {
      const float k = clamp01(t * 1.4f - i * 0.15f);
      if (k <= 0.0f || k >= 1.0f) continue;
      const float side = (i - 1) * 0.6f;
      dustyprops::heart(c, bx + side * rb + std::sin(k * 7.0f + i) * rb * 0.08f, by - rb * (0.8f + 0.9f * k),
                        rb * (0.13f + 0.04f * i), 0.95f + 0.03f * i, std::sin(k * kPi));
    }
  }

  if (prop_ == Prop::None) return;
  // Update 20: Lady eats and drinks from her own bowl (in her picture): the
  // food or water flies from its button into the bowl and is gone.
  if ((kind_ == fx::kPetKindLady || kind_ == fx::kPetKindTimber || kind_ == fx::kPetKindWoodies) && spDish_ && (prop_ == Prop::Food || prop_ == Prop::Glass || prop_ == Prop::Bottle)) {
    if (propT_ > 0.55f) return;
    float fromX, fromY;
    const bool food = prop_ == Prop::Food;
    buttonAt(food || prop_ == Prop::Bottle ? 0 : 1, cx, cy, R, &fromX, &fromY);
    const float t = ease(propT_ / 0.5f);
    const float x = fromX + (spDishX_ - fromX) * t;
    const float y = fromY + (spDishY_ - fromY) * t - std::sin(t * kPi) * rb * 0.6f;
    const float fade = clamp01((0.55f - propT_) / 0.15f);
    if (food) {
      dustyprops::food(c, propFood_, x, y, rb * 0.3f * (1.0f - 0.4f * t), 0, 0.0f, fade);
    } else {
      dustyprops::glass(c, x, y, rb * 0.32f * (1.0f - 0.3f * t), 0.0f, 0.85f, fade, nullptr, nullptr, prop_ == Prop::Bottle);
    }
    return;
  }
  const float my = by + rb * 0.4f;  // its mouth
  switch (prop_) {
    case Prop::Food: {
      // Flies up from the food button to its mouth, then is eaten in three
      // bites, crumbs flying.
      float fromX, fromY;
      buttonAt(0, cx, cy, R, &fromX, &fromY);
      const float toX = bx, toY = my + rb * 0.36f;
      const float t = ease(propT_ / 0.45f);
      const float x = fromX + (toX - fromX) * t;
      const float y = fromY + (toY - fromY) * t - std::sin(t * kPi) * rb * 0.5f;
      const float r = rb * 0.42f * (0.6f + 0.4f * t);
      int bites = 0;
      for (float at : kBiteAt) bites += propT_ >= at ? 1 : 0;
      dustyprops::food(c, propFood_, x, y, r, bites, 0.15f * std::sin(propT_ * 3.0f));
      for (int b = 0; b < bites; ++b) {
        const float s = propT_ - kBiteAt[b];
        if (s > 0.8f) continue;
        for (int k = 0; k < 7; ++k) {
          const uint32_t h = hash(b * 31u + k * 7u + static_cast<uint32_t>(propFood_));
          const float a = -kPi * 0.5f + ((h & 255) / 255.0f - 0.5f) * 2.6f;
          const float speed = rb * (1.2f + ((h >> 8) & 255) / 255.0f * 1.4f);
          const float px = toX + std::cos(a) * speed * s;
          const float py = toY - r * 0.6f + std::sin(a) * speed * s + rb * 4.0f * s * s;
          fastdraw::circle(c, px, py, 2.0f + (h >> 16) % 3, dustyprops::foodCrumb(propFood_, k));
        }
      }
      break;
    }
    case Prop::Diaper: {
      // Flies up from the diaper button and onto its bottom, then sparkles.
      float fromX, fromY;
      buttonAt(1, cx, cy, R, &fromX, &fromY);
      const float toX = bx, toY = by + rb * 0.78f;
      const float t = ease(propT_ / 0.5f);
      const float x = fromX + (toX - fromX) * t;
      const float y = fromY + (toY - fromY) * t - std::sin(t * kPi) * rb * 0.4f;
      const float fade = clamp01((1.8f - propT_) / 0.4f);
      dustyprops::diaper(c, x, y, rb * (0.32f + 0.12f * t), 0.3f * (1.0f - t), fade);
      if (propT_ > 0.45f) {
        const float s = propT_ - 0.45f;
        for (int k = 0; k < 8; ++k) {
          const float a = k * kTwoPi / 8.0f + 0.3f;
          const float d = rb * (0.3f + 0.9f * s);
          const float tw = clamp01(1.0f - s / 1.2f);
          fastdraw::circle(c, toX + std::cos(a) * d, toY + std::sin(a) * d * 0.7f, 2.0f + 2.5f * tw,
                           os::hsv(0.12f + 0.1f * (k % 3), 0.3f, tw));
        }
      }
      break;
    }
    case Prop::Bottle:
    case Prop::Glass: {
      // Slides up from the water button, tips towards its mouth and drains,
      // a stream of drops running in, then stands up again, empty.
      const bool bottle = prop_ == Prop::Bottle;  // a baby's milk, from the red button
      float fromX, fromY;
      buttonAt(bottle ? 0 : 1, cx, cy, R, &fromX, &fromY);
      const float h = rb * 0.46f;
      const float t = ease(propT_ / 0.45f);
      const float restX = bx + rb * 0.78f, restY = my - rb * 0.1f;
      float x = fromX + (restX - fromX) * t, y = fromY + (restY - fromY) * t;
      const float tilt = 1.05f * ease((propT_ - 0.4f) / 0.5f) + 0.55f * ease((propT_ - 0.9f) / 1.2f) -
                         1.6f * ease((propT_ - 2.15f) / 0.35f);
      const float fill = 0.85f * (1.0f - ease((propT_ - 0.85f) / 1.3f));
      const float fade = clamp01((kGlassFor - propT_) / 0.3f);
      // Tipped, it leans in so its lip reaches the mouth.
      x -= rb * 0.3f * clamp01(tilt);
      y -= rb * 0.18f * clamp01(tilt);
      float lipX = x, lipY = y;
      y += rb * (bottle ? 0.4f : 0.2f) * clamp01(tilt);  // the teat or the rim to its mouth
      dustyprops::glass(c, x, y, h, tilt, fill, fade, &lipX, &lipY, bottle);
      if (!bottle && tilt > 0.8f && fill > 0.03f) {
        const uint16_t drop = to565({0.45f, 0.75f, 1.0f});
        for (int k = 0; k < 5; ++k) {
          const float s = std::fmod(propT_ * 3.0f + k / 5.0f, 1.0f);
          const float px = lipX + (bx + rb * 0.06f - lipX) * s;
          const float py = lipY + (my - lipY) * s + std::sin(s * kPi) * rb * 0.06f;
          fastdraw::circle(c, px, py, 2.5f, drop);
        }
      }
      break;
    }
    case Prop::FoodNo:
    case Prop::GlassNo: {
      // Held up beside it, shaken "no thank you", fading away.
      const float k = clamp01(propT_ / 0.25f) * clamp01((kNoFor - propT_) / 0.5f);
      const float shake = 0.35f * std::sin(propT_ * 16.0f) * clamp01(1.5f - propT_);
      const float x = bx + rb * 0.95f, y = my + rb * 0.05f;
      if (prop_ == Prop::FoodNo) {
        dustyprops::food(c, propFood_, x, y, rb * 0.36f, 0, shake, k);
      } else {
        dustyprops::glass(c, x, y, rb * 0.4f, shake * 0.5f, 0.9f, k, nullptr, nullptr, fx::critterBaby(critter));
      }
      break;
    }
    case Prop::None: break;
  }
}

// ----------------------------------------------------------------------------
// Update 5: growing up over two weeks. Tricks, games, parties for its
// milestones, a surprise a day and its book (fx/dustylife.h has the rules).

namespace {

constexpr float kTrickFor = 2.6f;
constexpr float kPartyFor = 3.6f;
constexpr float kSurpriseFor = 4.5f;
constexpr float kBubblesFor = 12.0f;
constexpr int kPeekRounds = 3, kHideRounds = 3;

// Where the star (tricks), the book and the day's present sit.
void starAt(float cx, float cy, float R, float* x, float* y) { *x = cx + R * 0.6f, *y = cy - R * 0.55f; }
void bookAt(float cx, float cy, float R, float* x, float* y) { *x = cx - R * 0.6f, *y = cy - R * 0.55f; }
void presentAt(float cx, float cy, float R, float* x, float* y) { *x = cx + R * 0.5f, *y = cy + R * 0.1f; }
void bushAt(int i, float cx, float cy, float R, float* x, float* y) { *x = cx + (i - 1) * R * 0.52f, *y = cy + R * 0.02f; }

// A wrapped present, `open` 0 shut to 1 lid flown off.
void drawPresent(M5Canvas& c, float x, float y, float r, float open) {
  const uint16_t box = os::hsv(0.97f, 0.75f, 0.9f), ribbon = os::hsv(0.13f, 0.7f, 1.0f);
  c.fillRoundRect(I(x - r), I(y - r * 0.6f), I(2 * r), I(r * 1.5f), I(r * 0.15f), box);
  c.fillRect(I(x - r * 0.16f), I(y - r * 0.6f), I(r * 0.32f), I(r * 1.5f), ribbon);
  const float lift = open * r * 2.2f, tilt = open * r * 0.6f;
  const float ly = y - r * 0.6f - lift;
  c.fillRoundRect(I(x - r * 1.12f + tilt), I(ly - r * 0.36f), I(r * 2.24f), I(r * 0.42f), I(r * 0.12f), box);
  c.fillRect(I(x - r * 0.16f + tilt), I(ly - r * 0.36f), I(r * 0.32f), I(r * 0.42f), ribbon);
  fastdraw::circle(c, x - r * 0.3f + tilt, ly - r * 0.5f, r * 0.26f, ribbon);
  fastdraw::circle(c, x + r * 0.3f + tilt, ly - r * 0.5f, r * 0.26f, ribbon);
  fastdraw::circle(c, x + tilt, ly - r * 0.42f, r * 0.14f, os::hsv(0.1f, 0.8f, 0.85f));
}

// A soap bubble: a thin bright ring with a shine.
void drawBubble(M5Canvas& c, float x, float y, float r, float hue) {
  c.drawCircle(I(x), I(y), I(r), os::hsv(hue, 0.55f, 1.0f));
  c.drawCircle(I(x), I(y), I(r) - 1, os::hsv(hue + 0.15f, 0.55f, 0.9f));
  c.drawCircle(I(x), I(y), I(r) - 2, os::hsv(hue + 0.3f, 0.5f, 0.6f));
  fastdraw::circle(c, x - r * 0.35f, y - r * 0.35f, r * 0.18f, os::hsv(0.0f, 0.0f, 1.0f));
}

// A leafy bush to hide behind.
void drawBush(M5Canvas& c, float x, float y, float r) {
  const uint16_t dark = os::hsv(0.36f, 0.75f, 0.45f), light = os::hsv(0.33f, 0.7f, 0.75f);
  fastdraw::circle(c, x - r * 0.5f, y + r * 0.15f, r * 0.6f, dark);
  fastdraw::circle(c, x + r * 0.5f, y + r * 0.15f, r * 0.6f, dark);
  fastdraw::circle(c, x, y - r * 0.2f, r * 0.7f, dark);
  fastdraw::circle(c, x - r * 0.25f, y - r * 0.35f, r * 0.3f, light);
  fastdraw::circle(c, x + r * 0.4f, y, r * 0.22f, light);
  fastdraw::circle(c, x - r * 0.55f, y + r * 0.2f, r * 0.2f, light);
}

// A rainbow arching over (x, y), `k` of the way grown.
void drawRainbow(M5Canvas& c, float x, float y, float r, float k) {
  static constexpr float kHues[6] = {0.0f, 0.07f, 0.14f, 0.33f, 0.58f, 0.76f};
  const float span = 180.0f * clamp01(k);
  if (span < 1.0f) return;
  for (int i = 0; i < 6; ++i) {
    const float ro = r * (1.0f - i * 0.09f);
    c.fillArc(I(x), I(y), I(ro), I(ro - r * 0.09f), 180.0f, 180.0f + span, os::hsv(kHues[i], 0.75f, 1.0f));
  }
}

}  // namespace

void DustyPattern::drawDusty(M5Canvas& c, float x, float y, float rb, float pulse) {
  if (kind_ == fx::kPetKindPaws) return drawPaws(c, x, y, rb, pulse);
  if (kind_ == fx::kPetKindLady) return drawLady(c, x, y, rb, pulse);
  if (kind_ == fx::kPetKindTimber) return drawTimber(c, x, y, rb, pulse);
  if (kind_ == fx::kPetKindWoodies) return drawWoodies(c, x, y, rb, pulse);
  drawMotes(c, x, y, rb, pulse);
  drawWings(c, x, y, rb, pulse);
  drawLegs(c, x, y, rb);
  drawFur(c, x, y, rb, pulse);
  drawFace(c, x, y, rb, pulse);
  drawAntennae(c, x, y, rb, pulse);
}

void DustyPattern::runLife(const FrameInfo& frame) {
  const PartyInfo* info = frame.party;
  const bool clock = info != nullptr && info->timeKnown;
  lifeDay = fx::lifeToday(critter, clock, clock ? info->localSeconds : 0);
  lifeMonth = clock ? info->local.month : 0;
  lifeDom = clock ? info->local.day : 0;
  fx::lifeCheck(life, critter, lifeDay, lifeMonth, lifeDom);
  lifeSaveIn_ -= dt_;
  // A party for anything new, when it isn't busy.
  if (act_ == Act::None && critter.hatched && !critter.asleep && reaction_ <= 0.0f && prop_ == Prop::None &&
      !petAway() && !hosting() &&
      hatchBurst_ <= 0.0f && greet_ <= 0.0f && time_ > 1.5f) {
    int m = fx::lifeNextParty(life);
    if (m == static_cast<int>(fx::Milestone::Hatched)) m = fx::lifeNextParty(life);  // hatching was its party
    if (m >= 0) startAct(Act::Party, m);
    if (lifeSaveIn_ <= 0.0f) {
      saveLife();
      lifeSaveIn_ = 60.0f;
    }
  }
}

void DustyPattern::startAct(Act a, int which) {
  act_ = a;
  actT_ = 0.0f;
  actWhich_ = which;
  singing_ = 0.0f;
  prop_ = Prop::None;
  const float voice = voiceOf(fx::critterStage(critter));
  last_ = fx::CritterReaction::None;
  reaction_ = kReactFor;
  idle_ = 0.0f;
  using fx::Sound;
  switch (a) {
    case Act::Trick: {
      const auto t = static_cast<fx::Trick>(which);
      std::snprintf(reactText, sizeof(reactText), "watch me %s!", fx::trickName(t));
      static constexpr Sound kSounds[fx::kTrickCount] = {Sound::Giggle, Sound::Boing,   Sound::Pop,     Sound::Sparkle,
                                                         Sound::Chirp,  Sound::Sparkle, Sound::Sparkle, Sound::Sparkle};
      // Update 21: Timber's third trick is his howl (TimberPaint.inc).
      const bool howl = kind_ == fx::kPetKindTimber && which % 4 == 2;
      // Update 22: Woodies's tricks are quiet cat things: a stretch, a slow
      // blink (a purr), a meow, a tap at his toy (WoodiesPaint.inc).
      static constexpr Sound kWoodies[4] = {Sound::Purr, Sound::Purr, Sound::MeowHello, Sound::Meow};
      if (kind_ == fx::kPetKindWoodies) {
        sound::play(kWoodies[which % 4], voice, critter.seed);
      } else {
        sound::play(howl ? Sound::Howl : voiced(kSounds[which % fx::kTrickCount]), voice, critter.seed);
      }
      reaction_ = kTrickFor;
      break;
    }
    case Act::Game:
      fx::lifeReach(life, fx::Milestone::FirstGame, critter, lifeDay);
      round_ = 0, roundT_ = 0.0f, popped_ = 0, spawnAt_ = 0.0f, found_ = false, shook_ = -1;
      for (Bubble& b : bubbles_) b.live = false;
      hideAt_ = static_cast<int>(hash(static_cast<uint32_t>(time_ * 1000.0f) + critter.seed) % 3);
      if (which == static_cast<int>(fx::PetGame::Peekaboo)) {
        std::snprintf(reactText, sizeof(reactText), "where's %s?", petName());
      } else if (which == static_cast<int>(fx::PetGame::CatchBubbles)) {
        std::snprintf(reactText, sizeof(reactText), "pop the bubbles!");
        sound::play(Sound::Pop, voice);
      } else if (kind_ == fx::kPetKindWoodies) {
        // Update 22: Woodies's yarn ball is under a bush.
        std::snprintf(reactText, sizeof(reactText), "where's my yarn?");
        sound::play(fx::Sound::Meow, voice, critter.seed);
      } else if (kind_ == fx::kPetKindTimber) {
        // Update 21: Timber's game of fetch: find his ball.
        std::snprintf(reactText, sizeof(reactText), "where's my ball?");
        sound::play(fx::Sound::Woof, voice, critter.seed);
      } else if (kind_ == fx::kPetKindLady) {
        // Update 20: Lady's game of pounce: find her toy mouse.
        std::snprintf(reactText, sizeof(reactText), "where's my mouse?");
        sound::play(fx::Sound::Meow, voice, critter.seed);
      } else if (kind_ == fx::kPetKindPaws) {
        // Update 16: Paws's Find the Yarn Ball. It always knows where the
        // ball is (Artemis: "it knows where anything is at any time").
        std::snprintf(reactText, sizeof(reactText), "where's my yarn ball?");
        sound::play(voiced(Sound::Chirp), voice, critter.seed);
      } else {
        std::snprintf(reactText, sizeof(reactText), "I'll hide! one... two... three...");
        sound::play(voiced(Sound::Giggle), voice, critter.seed);
      }
      reaction_ = 60.0f;
      break;
    case Act::Party: {
      const auto m = static_cast<fx::Milestone>(which);
      fx::milestoneText(m, reactText, sizeof(reactText));
      if (spritePet() && m == fx::Milestone::BigMoth) std::snprintf(reactText, sizeof(reactText), "I'm all grown up!");
      const bool birthday = m == fx::Milestone::OneWeek || m == fx::Milestone::BigMoth;
      sound::play(birthday ? Sound::Birthday : Sound::Tada, birthday ? 1.0f : voice);
      reaction_ = kPartyFor;
      break;
    }
    case Act::Surprise:
      actWhich_ = fx::surpriseOpen(life, critter, lifeDay, lifeMonth, lifeDom);
      std::snprintf(reactText, sizeof(reactText), "%s", fx::surpriseText(actWhich_));
      sound::play(actWhich_ == fx::kChristmasSurprise ? Sound::JingleBells : Sound::Sparkle, voice);
      reaction_ = kSurpriseFor;
      saveLife();
      break;
    case Act::Book: {
      fx::Milestone pages[fx::kMilestoneCount];
      const int n = fx::lifePages(life, pages, fx::kMilestoneCount);
      page_ = n > 0 ? n - 1 : 0;  // the newest first
      bookIdle_ = 0.0f;
      reaction_ = 0.0f;
      sound::play(Sound::Pop, voice);
      break;
    }
    case Act::None: break;
  }
}

bool DustyPattern::lifeTouch(float tx, float ty, float cx, float cy, float R, float bx, float by, float rb) {
  (void)bx, (void)by, (void)rb;
  const float voice = voiceOf(fx::critterStage(critter));
  auto near = [&](float x, float y, float reach) { return std::hypot(tx - x, ty - y) < reach; };
  if (act_ == Act::Book) {
    bookIdle_ = 0.0f;
    fx::Milestone pages[fx::kMilestoneCount];
    const int n = fx::lifePages(life, pages, fx::kMilestoneCount);
    if (near(cx, cy + R * 0.72f, R * 0.2f)) {
      act_ = Act::None;
      sound::play(fx::Sound::Tick);
    } else if (tx < cx && page_ > 0) {
      --page_;
      sound::play(fx::Sound::Tick);
    } else if (tx >= cx && page_ < n - 1) {
      ++page_;
      sound::play(fx::Sound::Tick);
    }
    return true;
  }
  if (act_ == Act::Game) {
    if (actWhich_ == static_cast<int>(fx::PetGame::Peekaboo)) {
      if (roundT_ < 1.4f) roundT_ = 1.39f;  // a tap makes it peek
    } else if (actWhich_ == static_cast<int>(fx::PetGame::CatchBubbles)) {
      int best = -1;
      float bestD = 1e9f;
      for (int i = 0; i < kBubbles; ++i) {
        const Bubble& b = bubbles_[i];
        if (!b.live) continue;
        const float y = b.y - (time_ - b.born) * R * 0.22f;
        const float x = b.x + std::sin((time_ - b.born) * 2.5f + i) * R * 0.05f;
        const float d = std::hypot(tx - x, ty - y);
        if (d < std::fmax(b.r * 2.2f, R * 0.15f) && d < bestD) best = i, bestD = d;  // small fingers miss
      }
      if (best >= 0) {
        bubbles_[best].live = false;
        ++popped_;
        std::snprintf(reactText, sizeof(reactText), "pop! %d", popped_);
        sound::play(fx::Sound::Pop, 1.0f + 0.05f * (popped_ % 5));
      }
    } else if (roundT_ > 1.8f && !found_) {
      for (int i = 0; i < 3; ++i) {
        float x, y;
        bushAt(i, cx, cy, R, &x, &y);
        if (!near(x, y, R * 0.26f)) continue;
        if (i == hideAt_) {
          found_ = true;
          roundT_ = 1.81f;
          if (kind_ == fx::kPetKindWoodies) {
            std::snprintf(reactText, sizeof(reactText), "tap tap... my yarn!");
            sound::play(fx::Sound::Purr, voice);
          } else if (kind_ == fx::kPetKindTimber) {
            std::snprintf(reactText, sizeof(reactText), "got it! my ball!");
            sound::play(fx::Sound::Ruff, voice, critter.seed);
          } else if (kind_ == fx::kPetKindLady) {
            std::snprintf(reactText, sizeof(reactText), "pounce! got my mouse!");
            sound::play(fx::Sound::Purr, voice);
          } else if (kind_ == fx::kPetKindPaws) {
            std::snprintf(reactText, sizeof(reactText), "purrr... my yarn ball!");
            sound::play(fx::Sound::Purr, voice);
          } else {
            std::snprintf(reactText, sizeof(reactText), "you found me!");
            sound::play(voiced(fx::Sound::Giggle), voice, critter.seed + round_);
          }
        } else {
          shook_ = i, shakeT_ = 0.5f;
          std::snprintf(reactText, sizeof(reactText), spritePet() ? "not that bush!" : "not there!");
          sound::play(fx::Sound::Boing, 1.2f);
        }
      }
    }
    return true;
  }
  // A trick, party or surprise can be cut short by the book or the star;
  // the present waits until it's done.
  float x, y;
  bookAt(cx, cy, R, &x, &y);
  if (near(x, y, R * 0.17f)) {
    startAct(Act::Book, 0);
    return true;
  }
  starAt(cx, cy, R, &x, &y);
  const int known = fx::tricksKnown(critter.age);
  if (known > 0 && near(x, y, R * 0.17f)) {
    if (critter.asleep) {
      std::snprintf(reactText, sizeof(reactText), "shh... sleeping");
      reaction_ = kReactFor;
      last_ = fx::CritterReaction::None;
    } else {
      startAct(Act::Trick, nextTrick_++ % known);
    }
    return true;
  }
  presentAt(cx, cy, R, &x, &y);
  if (act_ == Act::None && fx::surpriseReady(life, critter, lifeDay) && !critter.asleep && near(x, y, R * 0.17f)) {
    startAct(Act::Surprise, 0);
    return true;
  }
  return false;
}

void DustyPattern::runAct(float cx, float cy, float R, float* bx, float* by, float* rb) {
  if (act_ == Act::None) return;
  actT_ += dt_;
  const float t = actT_;
  const float voice = voiceOf(fx::critterStage(critter));
  auto finish = [&]() {
    act_ = Act::None;
    reaction_ = std::fmin(reaction_, 1.5f);
    saveLife();
  };
  switch (act_) {
    case Act::Routine:
      runRoutine(brushRub_ > 0.0f || moved_ > 0.0f ? 1.0f : 0.0f);
      brushRub_ = std::fmax(0.0f, brushRub_ - dt_);
      return;
    case Act::Trick: {
      const auto trick = static_cast<fx::Trick>(actWhich_);
      const float k = clamp01(t / kTrickFor);
      switch (trick) {
        case fx::Trick::Wiggle: *bx += std::sin(t * 22.0f) * *rb * 0.12f * (1.0f - k); break;
        case fx::Trick::Jump: {
          const float hop = t < 1.1f ? std::sin(kPi * t / 1.1f) : (t < 1.8f ? 0.4f * std::sin(kPi * (t - 1.1f) / 0.7f) : 0.0f);
          *by -= hop * *rb * 0.9f;
          break;
        }
        case fx::Trick::Loop: {
          const float p = ease(clamp01(t / 2.2f));
          const float a = kPi * 0.5f + kTwoPi * p, lr = R * 0.16f;
          const float ox = *bx, oy = *by - lr;
          *bx = ox + std::cos(a) * lr;
          *by = oy + std::sin(a) * lr;
          wingsOpen_ = 1.0f;
          flutter_ += dt_ * 10.0f;
          break;
        }
        case fx::Trick::Dance: {
          *bx += std::sin(t * 6.0f) * *rb * 0.25f;
          *by -= std::fabs(std::sin(t * 6.0f)) * *rb * 0.2f;
          const int step = static_cast<int>(t * 6.0f / kPi);
          if (step != round_) {
            round_ = step;
            static constexpr float kNotes[4] = {1.0f, 1.25f, 1.5f, 1.25f};
            sound::play(voiced(fx::Sound::Chirp), voice * kNotes[step & 3], 3u);
          }
          break;
        }
        case fx::Trick::Shrink: {
          *rb *= 1.0f - 0.8f * std::sin(kPi * clamp01(t / 2.0f));
          if (t >= 2.0f && t - dt_ < 2.0f) sound::play(fx::Sound::Tada, voice);
          break;
        }
        default: *by -= std::fabs(std::sin(t * 3.0f)) * *rb * 0.05f; break;
      }
      if (t > kTrickFor) {
        round_ = 0;
        finish();
      }
      break;
    }
    case Act::Party:
      *by -= std::fabs(std::sin(t * 7.0f)) * *rb * 0.2f * clamp01((kPartyFor - t) / 0.5f);
      wingsOpen_ = 1.0f;
      if (t > kPartyFor) finish();
      break;
    case Act::Surprise:
      *by -= std::fabs(std::sin(t * 5.0f)) * *rb * 0.08f;
      if (t > kSurpriseFor) finish();
      break;
    case Act::Game: {
      roundT_ += dt_;
      const auto game = static_cast<fx::PetGame>(actWhich_);
      if (game == fx::PetGame::Peekaboo) {
        if (roundT_ >= 1.4f && roundT_ - dt_ < 1.4f) {
          std::snprintf(reactText, sizeof(reactText), "peekaboo!");
          sound::play(voiced(fx::Sound::Giggle), voice, critter.seed + round_);
          grin_ = 1.2f;
        }
        if (roundT_ > 1.4f) *by -= std::fabs(std::sin((roundT_ - 1.4f) * 6.0f)) * *rb * 0.12f;
        if (roundT_ > 2.5f) {
          roundT_ = 0.0f;
          std::snprintf(reactText, sizeof(reactText), "where's %s?", petName());
          if (++round_ >= kPeekRounds) {
            std::snprintf(reactText, sizeof(reactText), "again! again! hee hee");
            finish();
          }
        }
      } else if (game == fx::PetGame::CatchBubbles) {
        // Bubbles float up from its mouth; the child pops them.
        if (t < kBubblesFor && t >= spawnAt_) {
          spawnAt_ = t + 0.7f;
          for (Bubble& b : bubbles_) {
            if (b.live) continue;
            const uint32_t h = hash(static_cast<uint32_t>(t * 1000.0f));
            b = {*bx + ((h & 255) / 255.0f - 0.5f) * *rb * 1.4f, *by + *rb * 0.3f, R * (0.085f + 0.04f * ((h >> 8) & 255) / 255.0f),
                 time_, true};
            break;
          }
        }
        for (Bubble& b : bubbles_) {
          if (b.live && b.y - (time_ - b.born) * R * 0.22f < cy - R * 0.95f) b.live = false;
        }
        if (t >= kBubblesFor && t - dt_ < kBubblesFor) {
          std::snprintf(reactText, sizeof(reactText), "you popped %d bubbles!", popped_);
          sound::play(fx::Sound::Tada, voice);
          for (Bubble& b : bubbles_) b.live = false;
        }
        if (t > kBubblesFor + 2.5f) finish();
      } else {
        // Hide and seek: it shrinks away while counting, then hides behind
        // a bush with its antennae peeking out.
        if (spritePet()) {
          // Paws sits up at the top, watching, and looks at the bush the
          // ball is behind: its special power. Found, it pounces (drawn by
          // the bush, with the ball).
          const float k = ease(clamp01(roundT_ / 0.8f));
          if (found_) {
            *rb = 0.0f;
          } else {
            *by += (cy - R * 0.43f - *by) * k;
            *bx += (cx - *bx) * k;
            *rb *= 1.0f - 0.5f * k;
            if (roundT_ >= 1.8f) {
              float hx, hy;
              bushAt(hideAt_, cx, cy, R, &hx, &hy);
              gazeX_ = std::fmax(-1.0f, std::fmin(1.0f, (hx - *bx) / (R * 0.4f)));
              gazeY_ = 0.9f;
            }
          }
          if (roundT_ >= 1.8f - dt_ && roundT_ < 1.8f) std::snprintf(reactText, sizeof(reactText), "follow my eyes!");
        } else if (roundT_ < 1.8f && !found_) {
          *rb *= 1.0f - clamp01((roundT_ - 1.0f) / 0.6f);
          if (roundT_ >= 1.8f - dt_) std::snprintf(reactText, sizeof(reactText), "find me!");
        } else {
          *rb = 0.0f;  // hidden; drawn behind its bush
        }
        if (shakeT_ > 0.0f) shakeT_ -= dt_;
        if (found_ && roundT_ > 3.4f) {
          found_ = false;
          roundT_ = 0.0f;
          shook_ = -1;
          hideAt_ = (hideAt_ + 1 + static_cast<int>(hash(static_cast<uint32_t>(t * 977.0f)) % 2)) % 3;
          if (++round_ >= kHideRounds) {
            std::snprintf(reactText, sizeof(reactText), "you're so good at this!");
            sound::play(fx::Sound::Tada, voice);
            finish();
          } else {
            std::snprintf(reactText, sizeof(reactText), "%s", spritePet() ? "again! I'll hide it..." : "again! one... two... three...");
          }
        }
      }
      break;
    }
    default: break;
  }
  (void)cx;
}

void DustyPattern::drawActBehind(M5Canvas& c, float cx, float cy, float R, float bx, float by, float rb) {
  (void)cx, (void)cy, (void)R;
  if (act_ == Act::Trick && actWhich_ == static_cast<int>(fx::Trick::Rainbow)) {
    drawRainbow(c, bx, by + rb * 0.3f, rb * 1.9f, ease(actT_ / 1.2f) * clamp01((kTrickFor - actT_) / 0.4f + 0.0f) +
                                                   (actT_ < kTrickFor - 0.4f ? 0.0f : 0.0f));
  }
}

void DustyPattern::drawActFront(M5Canvas& c, float cx, float cy, float R, float bx, float by, float rb) {
  const float t = actT_;
  Pixels px = pixelsOf(c);
  switch (act_) {
    case Act::Trick: {
      const auto trick = static_cast<fx::Trick>(actWhich_);
      if (trick == fx::Trick::Bubbles) {
        for (int i = 0; i < 7; ++i) {
          const float s = t - i * 0.25f;
          if (s < 0.0f || s > 2.0f) continue;
          const float x = bx + (i % 2 ? 1.0f : -1.0f) * s * rb * 0.35f + std::sin(s * 3.0f + i) * rb * 0.15f;
          drawBubble(c, x, by + rb * 0.35f - s * R * 0.3f, R * (0.035f + 0.015f * (i % 3)), 0.5f + 0.1f * i);
        }
      } else if (trick == fx::Trick::Juggle) {
        for (int i = 0; i < 3; ++i) {
          const float a = t * 5.0f + i * kTwoPi / 3.0f;
          dustyprops::picture(c, fx::Picture::Star, bx + std::cos(a) * rb * 0.8f, by - rb * 1.1f + std::sin(a) * rb * 0.3f,
                              rb * 0.2f);
        }
      } else if (trick == fx::Trick::Shrink || trick == fx::Trick::Loop || trick == fx::Trick::Rainbow) {
        for (int i = 0; i < 10; ++i) {
          const float a = i * kTwoPi / 10.0f + t * 2.0f;
          const float tw = 0.5f + 0.5f * std::sin(t * 9.0f + i * 1.7f);
          px.glow(bx + std::cos(a) * R * 0.25f, by + std::sin(a) * R * 0.25f, 5.0f + 3.0f * tw,
                  {0.6f * tw, 0.55f * tw, 0.3f * tw});
        }
      } else if (trick == fx::Trick::Dance) {
        for (int i = 0; i < 3; ++i) {
          const float k = std::fmod(t * 0.6f + i / 3.0f, 1.0f);
          dustyprops::note(c, bx + (i - 1) * rb * 1.1f, by - rb * (0.2f + 0.9f * k), rb * 0.17f, 0.3f * i, std::sin(k * kPi));
        }
      }
      break;
    }
    case Act::Party:
      // Confetti falling all over.
      for (int i = 0; i < 48; ++i) {
        const uint32_t h = hash(static_cast<uint32_t>(i) * 2654435761u + 7u);
        const float x = cx + ((h & 1023) / 1023.0f - 0.5f) * R * 1.7f + std::sin(t * 3.0f + i) * R * 0.04f;
        const float y = cy - R + std::fmod(((h >> 10) & 1023) / 1023.0f * R * 0.6f + t * R * (0.35f + ((h >> 20) & 255) / 600.0f), R * 1.9f);
        c.fillRect(I(x), I(y), 5, 8, os::hsv(((h >> 3) & 255) / 255.0f, 0.75f, 1.0f));
      }
      break;
    case Act::Surprise: {
      float x, y;
      presentAt(cx, cy, R, &x, &y);
      const float open = ease(clamp01((t - 0.3f) / 0.5f));
      const float fade = clamp01((kSurpriseFor - t) / 0.5f);
      if (fade > 0.05f) drawPresent(c, x, y, R * 0.11f * fade, open);
      const float rise = ease(clamp01((t - 0.5f) / 0.9f));
      if (rise > 0.0f) {
        dustyprops::picture(c, fx::surprisePicture(actWhich_), x - rise * R * 0.08f, y - rise * R * 0.32f, R * 0.15f * (0.4f + 0.6f * rise));
        for (int i = 0; i < 8; ++i) {
          const float a = i * kTwoPi / 8.0f + t;
          const float tw = 0.5f + 0.5f * std::sin(t * 8.0f + i);
          px.glow(x - rise * R * 0.08f + std::cos(a) * R * 0.2f, y - rise * R * 0.32f + std::sin(a) * R * 0.2f, 4.0f + 3.0f * tw,
                  {0.55f * tw, 0.5f * tw, 0.25f * tw});
        }
      }
      break;
    }
    case Act::Game: {
      const auto game = static_cast<fx::PetGame>(actWhich_);
      if (game == fx::PetGame::Peekaboo && roundT_ < 1.4f && rb > 2.0f) {
        // Its fluffy paws over its eyes.
        for (int e = 0; e < 2; ++e) {
          const float ex = bx + (e ? 0.4f : -0.4f) * rb, ey = by - rb * 0.04f;
          fastdraw::circle(c, ex, ey, rb * 0.46f, os::hsv(0.86f, 0.45f, 0.75f));
          fastdraw::circle(c, ex - rb * 0.1f, ey - rb * 0.12f, rb * 0.2f, os::hsv(0.9f, 0.3f, 0.92f));
        }
      } else if (game == fx::PetGame::CatchBubbles) {
        for (int i = 0; i < kBubbles; ++i) {
          const Bubble& b = bubbles_[i];
          if (!b.live) continue;
          const float age = time_ - b.born;
          drawBubble(c, b.x + std::sin(age * 2.5f + i) * R * 0.05f, b.y - age * R * 0.22f, b.r, 0.45f + 0.07f * i);
        }
      } else if (game == fx::PetGame::HideSeek && (roundT_ >= 1.8f || found_)) {
        for (int i = 0; i < 3; ++i) {
          float x, y;
          bushAt(i, cx, cy, R, &x, &y);
          if (i == hideAt_ && spritePet()) {
            if (found_) {
              // The ball rolls out, and Paws pounces on it, purring.
              const float out = ease(clamp01((roundT_ - 1.8f) / 0.5f));
              drawBush(c, x, y, R * 0.2f);
              (void)out;
              // Update 16: Artemis's own picture of Paws pouncing on its yarn.
              if (kind_ == fx::kPetKindWoodies) {
                drawWoodiesToy(c, x, y + R * 0.24f, R * 0.55f, roundT_ - 1.8f);
              } else if (kind_ == fx::kPetKindTimber) {
                drawTimberFetch(c, x, y + R * 0.24f, R * 0.55f, roundT_ - 1.8f);
              } else if (kind_ == fx::kPetKindLady) {
                drawLadyPounce(c, x, y + R * 0.24f, R * 0.55f, roundT_ - 1.8f);
              } else {
                drawPawsPounce(c, x, y + R * 0.24f, R * 0.62f, roundT_ - 1.8f);
              }
              continue;
            }
            const float w = std::sin(time_ * 3.0f) * R * 0.01f;
            if (kind_ == fx::kPetKindWoodies) {
              // His red yarn ball peeks out from under its bush.
              fastdraw::circle(c, x + R * 0.15f + w, y + R * 0.13f, R * 0.045f, os::hsv(0.99f, 0.6f, 0.85f));
            } else if (kind_ == fx::kPetKindTimber) {
              // His yellow-green ball peeks out from under its bush.
              fastdraw::circle(c, x + R * 0.15f + w, y + R * 0.13f, R * 0.045f, os::hsv(0.2f, 0.75f, 0.95f));
            } else if (kind_ == fx::kPetKindLady) {
              // The toy mouse's pink tail peeks out from under its bush.
              const uint16_t pink = os::hsv(0.95f, 0.45f, 0.95f);
              fastdraw::wideLine(c, x + R * 0.08f, y + R * 0.13f, x + R * 0.17f + w, y + R * 0.15f, 2.0f, pink);
              fastdraw::wideLine(c, x + R * 0.17f + w, y + R * 0.15f, x + R * 0.23f, y + R * 0.1f + w, 2.0f, pink);
            } else {
              // A loop of loose yarn peeks out from under its bush.
              fastdraw::wideLine(c, x + R * 0.05f, y + R * 0.12f, x + R * 0.16f + w, y + R * 0.17f, 2.2f, os::hsv(0.97f, 0.6f, 0.95f));
              fastdraw::wideLine(c, x + R * 0.16f + w, y + R * 0.17f, x + R * 0.21f, y + R * 0.13f, 2.2f, os::hsv(0.97f, 0.6f, 0.95f));
            }
          } else if (i == hideAt_) {
            if (found_) {
              // Popped up from behind its bush.
              const float up = ease(clamp01((roundT_ - 1.8f) / 0.4f));
              drawBush(c, x, y, R * 0.2f);
              drawDusty(c, x, y - R * 0.08f - up * R * 0.12f, R * 0.17f, 0.0f);
              continue;
            }
            // Its antennae peek over the top, wiggling.
            const float w = std::sin(time_ * 6.0f) * R * 0.015f;
            for (int a = -1; a <= 1; a += 2) {
              fastdraw::wideLine(c, x + a * R * 0.04f, y - R * 0.12f, x + a * R * 0.07f + w, y - R * 0.27f, 2.5f,
                                 os::hsv(0.1f, 0.3f, 0.8f));
              px.glow(x + a * R * 0.07f + w, y - R * 0.28f, 6.0f, {0.8f, 0.5f, 0.9f});
            }
          }
          const float shake = i == shook_ && shakeT_ > 0.0f ? std::sin(shakeT_ * 40.0f) * R * 0.03f : 0.0f;
          drawBush(c, x + shake, y, R * 0.2f);
        }
      }
      break;
    }
    default: break;
  }
}

void DustyPattern::drawLifeButtons(M5Canvas& c, float cx, float cy, float R, float bx, float by, float rb) {
  (void)bx, (void)by, (void)rb;
  if (act_ == Act::Game) return;
  const float r = R * 0.1f;
  float x, y;
  // The book: always there once it has hatched.
  bookAt(cx, cy, R, &x, &y);
  fastdraw::circle(c, x, y, r + 4.0f, os::hsv(0.58f, 0.7f, 0.9f));
  fastdraw::circle(c, x, y, r, os::hsv(0.58f, 0.6f, 0.3f));
  c.fillRoundRect(I(x - r * 0.62f), I(y - r * 0.45f), I(r * 0.6f), I(r * 0.95f), 3, os::hsv(0.95f, 0.5f, 1.0f));
  c.fillRoundRect(I(x + r * 0.02f), I(y - r * 0.45f), I(r * 0.6f), I(r * 0.95f), 3, os::hsv(0.12f, 0.5f, 1.0f));
  c.drawFastVLine(I(x), I(y - r * 0.45f), I(r * 0.95f), os::hsv(0.0f, 0.0f, 0.2f));
  // The star: once it knows a trick. It twinkles when there's a new one.
  if (fx::tricksKnown(critter.age) > 0) {
    starAt(cx, cy, R, &x, &y);
    fastdraw::circle(c, x, y, r + 4.0f, os::hsv(0.12f, 0.8f, 1.0f));
    fastdraw::circle(c, x, y, r, os::hsv(0.1f, 0.6f, 0.3f));
    // Update 12: painted once and copied; it bobs instead of growing.
    dustyprops::pictureCached(c, fx::Picture::Star, x, y + std::sin(time_ * 4.0f) * r * 0.05f, r * 0.8f);
  }
  // Today's present, bouncing, until it is opened.
  if (act_ == Act::None && fx::surpriseReady(life, critter, lifeDay) && !critter.asleep) {
    presentAt(cx, cy, R, &x, &y);
    drawPresent(c, x, y - std::fabs(std::sin(time_ * 3.0f)) * R * 0.03f, R * 0.1f, 0.0f);
  }
}

void DustyPattern::drawBook(M5Canvas& c, float cx, float cy, float R) {
  bookIdle_ += dt_;
  if (bookIdle_ > 40.0f) act_ = Act::None;
  fx::Milestone pages[fx::kMilestoneCount];
  const int n = fx::lifePages(life, pages, fx::kMilestoneCount);
  {
    char title[32];
    std::snprintf(title, sizeof(title), "%s's book", petName());
    os::text(c, &fonts::FreeSansBold12pt7b, os::hsv(0.92f, 0.5f, 1.0f), title, cx, cy - R * 0.78f);
  }
  if (n == 0) {
    os::text(c, &fonts::FreeSans12pt7b, os::hsv(0.6f, 0.1f, 0.85f), "nothing yet!", cx, cy - R * 0.1f);
  } else {
    if (page_ >= n) page_ = n - 1;
    const fx::Milestone m = pages[page_];
    const int i = static_cast<int>(m);
    const float px = cx, py = cy - R * 0.3f, pr = R * 0.22f;
    // Each page's picture.
    switch (m) {
      case fx::Milestone::Hatched: dustyprops::pictureCached(c, fx::Picture::Egg, px, py, pr); break;
      case fx::Milestone::FirstBottle: dustyprops::glass(c, px, py, pr * 0.8f, 0.0f, 0.8f, 1.0f, nullptr, nullptr, true); break;
      case fx::Milestone::FirstDiaper: dustyprops::diaper(c, px, py, pr, 0.0f, 1.0f); break;
      case fx::Milestone::FirstSong: dustyprops::note(c, px, py, pr, 0.33f, 1.0f); break;
      case fx::Milestone::FirstGame: dustyprops::pictureCached(c, fx::Picture::Ball, px, py, pr); break;
      case fx::Milestone::FirstSurprise: drawPresent(c, px, py + pr * 0.2f, pr * 0.7f, 0.0f); break;
      case fx::Milestone::Wings: drawDusty(c, px, py, pr * 0.8f, 0.0f); break;
      case fx::Milestone::OneWeek: dustyprops::pictureCached(c, fx::Picture::Cake, px, py, pr); break;
      case fx::Milestone::BigMoth: dustyprops::pictureCached(c, fx::Picture::Moon, px, py, pr); break;
      case fx::Milestone::Christmas: dustyprops::pictureCached(c, fx::Picture::Tree, px, py, pr); break;
      default:
        if (m == fx::trickMilestone(fx::Trick::Rainbow)) {
          drawRainbow(c, px, py + pr * 0.5f, pr * 1.2f, 1.0f);
        } else {
          dustyprops::pictureCached(c, fx::Picture::Star, px, py, pr);
        }
        break;
    }
    char text[64];
    fx::milestoneText(m, text, sizeof(text));
    if (spritePet() && m == fx::Milestone::BigMoth) std::snprintf(text, sizeof(text), "I'm all grown up!");
    os::text(c, &fonts::FreeSansBold12pt7b, TFT_WHITE, text, cx, cy + R * 0.08f);
    char when[48];
    if (life.date[i] >= 0) {
      const fx::LocalTime d = fx::localTimeOf(static_cast<int64_t>(life.date[i]) * 86400);
      std::snprintf(when, sizeof(when), "day %d  -  %s %d", life.ageDay[i] + 1, fx::monthName(d.month), d.day);
    } else {
      std::snprintf(when, sizeof(when), "day %d", life.ageDay[i] + 1);
    }
    os::text(c, &fonts::FreeSans9pt7b, os::hsv(0.6f, 0.15f, 0.8f), when, cx, cy + R * 0.22f);
    // Turning the pages: arrows each side, and which page it is.
    for (int side = -1; side <= 1; side += 2) {
      const bool can = side < 0 ? page_ > 0 : page_ < n - 1;
      const float ax = cx + side * R * 0.6f, ay = cy + R * 0.42f, ar = R * 0.1f;
      fastdraw::circle(c, ax, ay, ar, os::hsv(0.58f, 0.6f, can ? 0.6f : 0.15f));
      c.fillTriangle(I(ax + side * ar * 0.45f), I(ay), I(ax - side * ar * 0.3f), I(ay - ar * 0.45f), I(ax - side * ar * 0.3f),
                     I(ay + ar * 0.45f), can ? TFT_WHITE : os::hsv(0.0f, 0.0f, 0.35f));
    }
    std::snprintf(text, sizeof(text), "%d of %d", page_ + 1, n);
    os::text(c, &fonts::FreeSans9pt7b, os::hsv(0.6f, 0.15f, 0.7f), text, cx, cy + R * 0.42f);
  }
  // Close: a big red X at the bottom.
  const float xr = R * 0.11f, xx = cx, xy = cy + R * 0.72f;
  fastdraw::circle(c, xx, xy, xr, os::hsv(0.0f, 0.75f, 0.85f));
  fastdraw::wideLine(c, xx - xr * 0.45f, xy - xr * 0.45f, xx + xr * 0.45f, xy + xr * 0.45f, 5.0f, TFT_WHITE);
  fastdraw::wideLine(c, xx - xr * 0.45f, xy + xr * 0.45f, xx + xr * 0.45f, xy - xr * 0.45f, 5.0f, TFT_WHITE);
}

// ------------------------------------------------------------ visits ---
// Update 8: Dusty visits the other kid's watch, and has visitors. The
// radio and the rules are fx::PetLink, run by Party; this is what the
// children see and tap.
namespace {

constexpr float kFriendX = -0.78f, kFriendY = -0.06f, kFriendR = 0.15f;  // the friend bubble, of R
constexpr float kPickerGoY = -0.28f;                                    // the picker's "go visit" button
constexpr float kStickerY = 0.24f, kStickerGap = 0.31f, kStickerR = 0.13f;
constexpr float kNestY = 0.2f;
// Update 20: with the care buttons swapped for the play buttons during a
// visit, both pets can be bigger (were 0.31 smaller, at -0.34 and +0.36 R).
constexpr float kHostShrink = 0.18f, kHostX = 0.38f, kGuestX = 0.38f;

float easeInOut(float t) {
  t = clamp01(t);
  return t * t * (3.0f - 2.0f * t);
}

// A visiting pet's age, for its size and stage: a stand-in critter.
float ageOfStage(uint8_t stage) {
  constexpr float kDay = 24.0f * 3600.0f;
  switch (static_cast<fx::CritterStage>(stage)) {
    case fx::CritterStage::Grub: return 1.0f * kDay;
    case fx::CritterStage::Elder: return 20.0f * kDay;
    default: return 6.0f * kDay;
  }
}

}  // namespace

// Update 13: bedtime (the grown-ups' pet bedtime, or the quiet hours). At
// bedtime it yawns and goes to bed; woken, it yawns and goes back after a
// little while; it stays asleep however rested it is; at wake-up time it
// wakes with the sun. Not while it is visiting or still an egg.
void DustyPattern::runBedtime(const FrameInfo& frame) {
  const bool bedtime = frame.party != nullptr && frame.party->bedtime;
  const bool home = critter.hatched && !petAway() && act_ != Act::Party;
  if (bedtime && home) {
    if (critter.asleep) {
      awakeAtBedtime_ = 0.0f;
      if (critter.energy > 0.95f) critter.energy = 0.95f;  // or critterPass would wake it
    } else {
      awakeAtBedtime_ += frame.dt;
      if (!wasBedtime_ && awakeAtBedtime_ < 1.0f) {
        std::snprintf(reactText, sizeof(reactText), "*yawn* bedtime!");
        reaction_ = 2.0f;
      }
      // Asleep at once when bedtime comes on screen, else after 25 s awake.
      if ((!wasBedtime_ || awakeAtBedtime_ > 25.0f) && act_ == Act::None && prop_ == Prop::None) {
        awakeAtBedtime_ = 0.0f;
        react(fx::critterSleep(critter));
        std::snprintf(reactText, sizeof(reactText), "night night!");
      } else if (awakeAtBedtime_ > 12.0f && awakeAtBedtime_ - frame.dt <= 12.0f) {
        std::snprintf(reactText, sizeof(reactText), "*yawn* so sleepy...");
        reaction_ = 2.0f;
      }
    }
  } else if (!bedtime && wasBedtime_ && home && critter.asleep) {
    critter.asleep = false;  // good morning: the sun comes up (sunT_)
    std::snprintf(reactText, sizeof(reactText), "good morning!");
    reaction_ = 2.5f;
  }
  wasBedtime_ = bedtime;
}

bool DustyPattern::petAway() const {
  return pets_ != nullptr && pets_->mine() == fx::PetLink::Mine::Away;
}

bool DustyPattern::hosting() const {
  return pets_ != nullptr && pets_->guest() != fx::PetLink::Guest::None;
}

void DustyPattern::runVisits(const FrameInfo& frame) {
  // Update 26: the sounds the pet screen uses most, made ahead on the other
  // core one at a time, so no button waits for its sound (the dance song
  // first: made on the spot it froze the watch).
  if (time_ > 1.5f) {
    static const fx::Sound kAhead[] = {fx::Sound::Twinkle, fx::Sound::Ding, fx::Sound::Pop, fx::Sound::Sparkle,
                                       fx::Sound::Munch, fx::Sound::Gulp, fx::Sound::Boing, fx::Sound::Tada,
                                       fx::Sound::Yawn, fx::Sound::Crack, fx::Sound::Hatch};
    for (fx::Sound s : kAhead) sound::prepare(s);
  }
  pets_ = frame.party != nullptr ? frame.party->pets : nullptr;
  if (pets_ == nullptr) return;
  using Mine = fx::PetLink::Mine;
  using Guest = fx::PetLink::Guest;
  const fx::CritterStage stage = fx::critterStage(critter);
  pets_->me.stage = static_cast<uint8_t>(stage);
  pets_->me.hue = 0;
  pets_->me.kind = kind_;
  pets_->me.asleep = critter.asleep;
  pets_->me.canVisit = critter.hatched && !critter.asleep;
  const float voice = voiceOf(stage);
  const fx::PetLink::Friend& f = pets_->friendWatch();
  const char* friendName = f.last.owner[0] != '\0' ? f.last.owner : "your friend";

  // My pet setting off, and coming back.
  const Mine mine = pets_->mine();
  if (mine != lastMine_) {
    if (mine == Mine::Leaving) {
      act_ = Act::None;
      prop_ = Prop::None;
      singing_ = 0.0f;
      picker_ = false;
      std::snprintf(reactText, sizeof(reactText), "bye! off to see %s", friendName);
      reaction_ = kReactFor;
      last_ = fx::CritterReaction::None;
      sound::play(voiced(fx::Sound::Hello), voice);
    } else if (mine == Mine::Returning) {
      std::snprintf(reactText, sizeof(reactText), "%s", pets_->nobodyHome() ? "nobody home!" : "I'm home!");
      reaction_ = kReactFor;
      last_ = fx::CritterReaction::None;
      sound::play(pets_->nobodyHome() ? fx::Sound::UhOh : fx::Sound::Tada, voice);
      greet_ = 1.6f;
    }
    lastMine_ = mine;
  }
  // A guest arriving, and going.
  const Guest guest = pets_->guest();
  if (guest != lastGuest_) {
    const fx::PetBeacon& g = pets_->guestInfo();
    if (guest == Guest::Arriving) {
      act_ = Act::None;
      picker_ = false;
      std::snprintf(reactText, sizeof(reactText), "%s's pet is here!", g.owner[0] != '\0' ? g.owner : "a friend");
      reaction_ = kReactFor;
      last_ = fx::CritterReaction::None;
      sound::play(voiced(fx::Sound::Hello), voice * 1.15f);
      buzz::play(fx::Buzz::Twice);
      greet_ = 1.6f;
    } else if (guest == Guest::Leaving) {
      std::snprintf(reactText, sizeof(reactText), "bye bye!");
      reaction_ = kReactFor;
      last_ = fx::CritterReaction::None;
      sound::play(voiced(fx::Sound::Chirp), voice);
    }
    lastGuest_ = guest;
  }

  // Care it got over there counts here too (no pictures: it's away).
  int kind = -1;
  while (pets_->caredFor(&kind)) {
    const bool baby = fx::critterBaby(critter);
    switch (kind) {
      case 0: baby ? fx::critterBottle(critter) : fx::critterFeed(critter); break;
      case 1: baby ? fx::critterChange(critter) : fx::critterWater(critter); break;
      case 2: fx::critterPlay(critter); break;
      default: fx::critterPet(critter); break;
    }
  }
  int which = -1;
  if (pets_->stickerArrived(&which)) {
    stickerIn_ = which;
    stickerInT_ = 0.0f;
    std::snprintf(stickerFrom_, sizeof(stickerFrom_), "%s", friendName);
    sound::play(fx::Sound::Sparkle, 1.0f);
    buzz::play(fx::Buzz::Tap);
  }
  if (pets_->bumped()) wobble_ = 1.0f;
  // Update 17: playing together, started over there or here.
  int game = -1;
  if (pets_->togetherStarted(&game)) startPlay(game);
  if (play_ >= 0) {
    playT_ += dt_;
    // The sounds of each game, at their moments.
    static constexpr float kCues[fx::kPetPlays][4] = {
        {1.4f, 99.0f, 99.0f, 99.0f}, {0.95f, 1.85f, 2.75f, 3.65f}, {99.0f, 99.0f, 99.0f, 99.0f}, {1.3f, 2.0f, 2.7f, 3.4f}};
    while (playPops_ < 4 && playT_ > kCues[play_][playPops_]) {
      const fx::Sound cue = play_ == 0 ? fx::Sound::Giggle : (play_ == 1 ? fx::Sound::Boing : fx::Sound::Pop);
      sound::play(voiced(cue), voice * (playPops_ % 2 ? 1.15f : 1.0f), static_cast<uint32_t>(playPops_));
      ++playPops_;
    }
    if (playT_ > 4.5f || !pets_->visitOn()) {
      if (play_ == 2) sound::stop();
      play_ = -1;
    }
  }

  // Goodnight together (update 9): the friend's pet went to bed, so this one
  // yawns and goes too.
  if (pets_->friendFellAsleep() && critter.hatched && !critter.asleep && mine == Mine::Home) {
    act_ = Act::None;
    prop_ = Prop::None;
    react(fx::critterSleep(critter));
    std::snprintf(reactText, sizeof(reactText), "night night, %s!", friendName);
  }
  // Dancing in step (update 9): both dancing, close by; the watch with the
  // lower id keeps time and the other eases its sway onto it.
  const bool dancing = music_ && critter.hatched && !critter.asleep && doze_ < 0.5f && mine == Mine::Home;
  pets_->me.dancing = dancing;
  pets_->me.dancePhase = danceT_ / kTwoPi;
  float lead = 0.0f;
  if (pets_->danceLead(&lead)) {
    float d = lead - danceT_ / kTwoPi;
    d -= std::floor(d + 0.5f);
    danceT_ += d * kTwoPi * std::fmin(1.0f, dt_ * 3.0f);
  }
  const bool together = dancing && pets_->friendHere() && pets_->friendWatch().last.dancing;
  if (together && !together_) {
    std::snprintf(reactText, sizeof(reactText), "dancing with %s!", friendName);
    reaction_ = kReactFor;
    last_ = fx::CritterReaction::None;
  }
  together_ = together;

  // The friend's watch has come close: a little hello.
  const bool friendHere = pets_->friendHere() && critter.hatched;
  if (friendHere && !friendWasHere_ && mine == Mine::Home && guest == Guest::None) {
    if (!sound::busy()) sound::play(voiced(fx::Sound::Chirp), voice * 1.1f);
    buzz::play(fx::Buzz::Tap);
  }
  friendWasHere_ = friendHere;

  pickerT_ += dt_;
  if (picker_ && (pickerT_ > 10.0f || !friendHere || mine != Mine::Home)) picker_ = false;
  if (stickerIn_ >= 0 && (stickerInT_ += dt_) > 3.4f) stickerIn_ = -1;
  if (stickerOut_ >= 0 && (stickerOutT_ += dt_) > 1.3f) stickerOut_ = -1;
  guestHearts_ = guestHearts_ > 0.0f ? guestHearts_ - dt_ : 0.0f;
  const float wantShift = guest == Guest::None ? 0.0f : 1.0f;
  hostShift_ += (wantShift - hostShift_) * std::fmin(1.0f, dt_ * 2.5f);
  // Flying: wings wide and fast.
  if (mine == Mine::Leaving || mine == Mine::Returning) {
    wingsOpen_ = 1.0f;
    flutter_ += dt_ * 14.0f;
  }
}

bool DustyPattern::placeForVisit(float cx, float cy, float R, float* bx, float* by, float* rb) {
  (void)cy;
  if (pets_ == nullptr) return true;
  using Mine = fx::PetLink::Mine;
  const Mine mine = pets_->mine();
  const float t = pets_->mineFor() / fx::PetLink::kFly;
  if (mine == Mine::Away) return false;
  if (mine == Mine::Leaving) {
    // Up and away off the top, with a little swerve.
    const float k = easeInOut(t);
    *by -= R * 1.6f * k * k;
    *bx += std::sin(t * 6.0f) * R * 0.08f;
  } else if (mine == Mine::Returning) {
    const float k = easeInOut(t);
    *by -= R * 1.6f * (1.0f - k) * (1.0f - k);
    *bx -= std::sin(t * 6.0f) * R * 0.08f;
  }
  // Moved over to the left, a little smaller, to make room for a guest.
  if (hostShift_ > 0.001f) {
    *bx += (cx - R * kHostX - *bx) * hostShift_;
    *rb *= 1.0f - kHostShrink * hostShift_;
  }
  if (play_ >= 0 && hosting()) {
    float ldx, lhop, rdx, rhop;
    playOffsets(&ldx, &lhop, &rdx, &rhop);
    *bx += ldx * R * 0.7f;
    *by -= lhop * *rb;
  }
  return true;
}

void DustyPattern::guestAt(float cx, float cy, float R, float by, float* x, float* y, float* rb) const {
  (void)cy;
  const fx::PetBeacon& g = pets_->guestInfo();
  const auto st = static_cast<fx::CritterStage>(g.stage);
  const float scale = st == fx::CritterStage::Grub ? 0.88f : (st == fx::CritterStage::Elder ? 1.05f : 1.0f);
  *rb = R * 0.37f * (1.0f - kHostShrink) * scale;
  *x = cx + R * kGuestX;
  *y = by + std::sin(time_ * 1.5f + 1.0f) * *rb * 0.04f;
  if (party_) *y -= hop_ * hop_ * *rb * 0.16f;  // update 20: the guest hops at the disco too
  if (play_ >= 0 && pets_->guest() == fx::PetLink::Guest::Here) {
    float ldx, lhop, rdx, rhop;
    playOffsets(&ldx, &lhop, &rdx, &rhop);
    *x += rdx * R * 0.7f;
    *y -= rhop * *rb;
  }
  const float t = pets_->guestFor() / fx::PetLink::kFly;
  if (pets_->guest() == fx::PetLink::Guest::Arriving) {
    const float k = easeInOut(t);
    *y -= R * 1.6f * (1.0f - k) * (1.0f - k);
    *x += std::sin(t * 6.0f) * R * 0.08f;
  } else if (pets_->guest() == fx::PetLink::Guest::Leaving) {
    const float k = easeInOut(t);
    *y -= R * 1.6f * k * k;
  }
}

// Another watch's pet, drawn with the same painting as Dusty: a stand-in
// critter of its stage and its own fur colour, looking at `lookX` (-1 to 1).
void DustyPattern::drawOtherPet(M5Canvas& c, float x, float y, float rb, float pulse, const fx::PetBeacon& who,
                                float lookX) {
  const fx::Critter saved = critter;
  const float savedHue = heartHue_, savedGaze = gazeX_, savedDoze = doze_, savedWings = wingsOpen_;
  const float savedBlanket = blanket_;
  fx::Critter g;
  g.hatched = true;
  g.age = ageOfStage(who.stage);
  g.asleep = who.asleep;
  g.food = g.water = g.energy = g.fun = g.clean = 1.0f;
  g.seed = 777;
  critter = g;
  // Its own colour; one that matches this watch's pet is drawn rose, so two
  // Dustys can be told apart.
  heartHue_ = who.hue == 0 ? 0.93f : who.hue / 255.0f;
  gazeX_ = lookX;
  doze_ = 0.0f;
  blanket_ = 0.0f;
  wingsOpen_ = who.asleep ? 0.0f : 0.8f;
  const uint8_t savedKind = kind_;
  kind_ = who.kind;
  if (spritePet()) heartHue_ = savedHue;  // a picture pet keeps its own coat
  drawingGuest_ = true;
  drawDusty(c, x, y, rb, pulse);
  drawingGuest_ = false;
  kind_ = savedKind;
  critter = saved;
  heartHue_ = savedHue, gazeX_ = savedGaze, doze_ = savedDoze, wingsOpen_ = savedWings, blanket_ = savedBlanket;
}

void DustyPattern::drawSticker(M5Canvas& c, int which, float x, float y, float r, float k) {
  switch (which) {
    case 0: dustyprops::heart(c, x, y, r, 0.97f, k); break;
    case 1: dustyprops::picture(c, fx::Picture::Star, x, y, r * k); break;
    case 2: {
      // A flower: five pink petals round a yellow middle.
      for (int i = 0; i < 5; ++i) {
        const float a = i * kTwoPi / 5.0f - kPi * 0.5f;
        fastdraw::circle(c, x + std::cos(a) * r * 0.5f * k, y + std::sin(a) * r * 0.5f * k, r * 0.38f * k,
                         os::hsv(0.9f, 0.55f, k));
      }
      fastdraw::circle(c, x, y, r * 0.3f * k, os::hsv(0.13f, 0.85f, k));
      break;
    }
    default: {
      // A rainbow: bands from red outside to violet inside, and a cloud each end.
      static constexpr float kBands[6] = {0.0f, 0.08f, 0.15f, 0.33f, 0.58f, 0.78f};
      const float r0 = r * k, band = r0 * 0.11f;
      for (int i = 0; i < 6; ++i) {
        c.fillArc(I(x), I(y + r0 * 0.35f), I(r0 - band * i), I(r0 - band * (i + 1)), 180.0f, 360.0f,
                  os::hsv(kBands[i], 0.8f, k));
      }
      for (int s = -1; s <= 1; s += 2) {
        fastdraw::circle(c, x + s * r0 * 0.72f, y + r0 * 0.38f, r0 * 0.2f, os::hsv(0.6f, 0.05f, k));
        fastdraw::circle(c, x + s * r0 * 0.9f, y + r0 * 0.42f, r0 * 0.15f, os::hsv(0.6f, 0.05f, k));
      }
      break;
    }
  }
}

void DustyPattern::drawNest(M5Canvas& c, float cx, float cy, float R, float pulse) {
  // An empty nest where it sits, woven and soft, gently glowing to be tapped,
  // and a thought bubble with both pets together: where it's gone.
  const float nx = cx, ny = cy + R * kNestY;
  const float glow = 0.75f + 0.25f * std::sin(time_ * 3.0f);
  c.fillEllipse(I(nx), I(ny), I(R * 0.34f), I(R * 0.13f), os::hsv(0.07f, 0.6f, 0.38f * glow));
  c.fillEllipse(I(nx), I(ny - R * 0.04f), I(R * 0.27f), I(R * 0.07f), os::hsv(0.07f, 0.5f, 0.12f));
  for (int i = 0; i < 9; ++i) {
    const float u = -0.3f + i * 0.075f;
    c.drawArc(I(nx + u * R), I(ny - R * 0.02f), I(R * 0.09f), I(R * 0.09f) - 3, 20.0f, 160.0f,
              os::hsv(0.08f, 0.55f, 0.6f * glow));
  }
  // The thought bubble.
  // (Update 20: bigger again, now the play buttons are at the bottom.)
  const float bx = cx, by = cy - R * 0.2f, br = R * 0.36f;
  fastdraw::circle(c, cx - R * 0.06f, by + br + R * 0.035f, R * 0.035f, os::hsv(0.6f, 0.15f, 0.5f));
  fastdraw::circle(c, bx, by, br, os::hsv(0.6f, 0.25f, 0.22f));
  const fx::PetLink::Friend& f = pets_->friendWatch();
  const float hop = play_ >= 0 ? 0.0f : std::fabs(std::sin(time_ * 3.0f)) * R * 0.03f;
  float ldx = 0.0f, lhop = 0.0f, rdx = 0.0f, rhop = 0.0f;
  if (play_ >= 0) playOffsets(&ldx, &lhop, &rdx, &rhop);
  const float pr = R * 0.135f, gap = R * 0.33f;
  drawOtherPet(c, bx + gap * 0.5f + rdx * gap, by + R * 0.06f - hop - rhop * pr, pr, pulse, f.last, -0.8f);
  // This watch's own pet, in its own colours.
  const float savedGaze = gazeX_;
  gazeX_ = 0.8f;
  drawDusty(c, bx - gap * 0.5f + ldx * gap, by + R * 0.06f - (R * 0.03f - hop) - lhop * pr, pr, pulse);
  gazeX_ = savedGaze;
  if (play_ >= 0) {
    drawPlayFx(c, bx - gap * 0.5f, bx + gap * 0.5f, by + R * 0.06f, pr);
  } else {
    dustyprops::heart(c, bx, by - R * 0.16f, R * 0.06f, 0.97f, 0.6f + 0.4f * std::sin(time_ * 4.0f));
  }
  char line[40];
  std::snprintf(line, sizeof(line), "at %s's", f.last.owner[0] != '\0' ? f.last.owner : "a friend's");
  os::text(c, &fonts::FreeSansBold9pt7b, os::hsv(0.75f, 0.2f, 0.95f), line, cx, ny + R * 0.22f);
  // (Update 20: above the bubble, clear of the play buttons.)
  os::text(c, &fonts::FreeSans9pt7b, os::hsv(0.75f, 0.15f, 0.7f), "tap the nest to call it home", cx,
           cy - R * 0.66f);
}

void DustyPattern::drawVisitFront(M5Canvas& c, float cx, float cy, float R, float pulse, float by) {
  if (pets_ == nullptr) return;
  using Guest = fx::PetLink::Guest;
  // The guest, next to this watch's pet, looking at it.
  if (pets_->guest() != Guest::None) {
    float gx, gy, grb;
    guestAt(cx, cy, R, by, &gx, &gy, &grb);
    const fx::PetBeacon& g = pets_->guestInfo();
    if (g.dancing && pets_->guest() == Guest::Here) gx += std::sin(danceT_) * grb * 0.12f;  // in step with its host
    drawOtherPet(c, gx, gy, grb, pulse, g, -0.7f);
    if (play_ >= 0 && pets_->guest() == Guest::Here) drawPlayFx(c, cx - R * kHostX, cx + R * kGuestX, lastGuestY_, grb);
    if (g.owner[0] != '\0' && pets_->guest() == Guest::Here) {
      char line[24];
      std::snprintf(line, sizeof(line), "%s's", g.owner);
      // (Update 20: just over its head, clear of the disco ball.)
      // A cat is taller, so its owner's name goes beside its head.
      const bool tallGuest = g.kind >= fx::kPetKindPaws && g.kind <= fx::kPetKindWoodies;
      os::text(c, &fonts::FreeSans9pt7b, os::hsv(0.93f, 0.3f, 0.85f), line, gx + grb * (tallGuest ? 1.05f : 0.3f),
               lastGuestY_ - grb * (tallGuest ? 0.95f : 1.3f));
    }
    // Now and then a heart floats up between them, and after a pat.
    const float cycle = std::fmod(time_, 4.0f);
    if (pets_->guest() == Guest::Here && (cycle < 1.5f || guestHearts_ > 0.0f)) {
      const float k = guestHearts_ > 0.0f ? guestHearts_ / 1.5f : cycle / 1.5f;
      dustyprops::heart(c, (cx - R * kHostX + gx) * 0.5f, gy - grb - k * R * 0.25f, R * 0.06f, 0.97f, 1.0f - k * 0.7f);
    }
  }
  if (playShowing()) drawPlayButtons(c, cx, cy, R, pulse);
  // The friend bubble: their pet waving from the left, and best-friend hearts.
  const bool home = pets_->mine() == fx::PetLink::Mine::Home;
  if (pets_->friendHere() && critter.hatched && home && pets_->guest() == Guest::None) {
    const float fx0 = cx + R * kFriendX, fy0 = cy + R * kFriendY, fr = R * kFriendR;
    const float bounce = 1.0f + 0.05f * std::sin(time_ * 4.0f);
    fastdraw::circle(c, fx0, fy0, fr * bounce + 3.0f, os::hsv(0.93f, 0.5f, 0.75f));
    fastdraw::circle(c, fx0, fy0, fr * bounce, os::hsv(0.62f, 0.45f, 0.25f));
    const fx::PetBeacon& fw = pets_->friendWatch().last;
    const float sway = fw.dancing ? std::sin(together_ ? danceT_ : (fw.dancePhase / 256.0f) * kTwoPi) * fr * 0.12f : 0.0f;
    drawOtherPet(c, fx0 + sway, fy0 + fr * 0.05f, fr * 0.48f, pulse, fw, 0.6f);
    if (together_) {
      // Notes floating up between the two dancers.
      const float k = std::fmod(time_ * 0.7f, 1.0f);
      dustyprops::note(c, fx0 + fr * 1.1f, fy0 - fr * (0.2f + k * 1.4f), R * 0.05f, 0.33f, 1.0f - k);
    }
    const int hearts = pets_->hearts() < 5 ? pets_->hearts() : 5;
    for (int i = 0; i < hearts; ++i) {
      dustyprops::heart(c, fx0 + (i - (hearts - 1) * 0.5f) * R * 0.065f, fy0 + fr + R * 0.07f, R * 0.035f, 0.97f, 1.0f);
    }
  }
  // The picker: go visit, or send a sticker.
  if (picker_) {
    fastdraw::circle(c, cx, cy, R * 0.72f, os::hsv(0.62f, 0.4f, 0.1f));
    c.drawCircle(I(cx), I(cy), I(R * 0.72f), os::hsv(0.62f, 0.4f, 0.4f));
    const float gx = cx, gy = cy + R * kPickerGoY;
    fastdraw::circle(c, gx, gy, R * 0.22f, os::hsv(0.33f, 0.55f, 0.35f));
    const float fly = std::fmod(time_ * 0.6f, 1.0f);
    // This pet flying over to the friend's: a dotted arc, and both pets.
    for (int i = 0; i < 5; ++i) {
      const float u = (i + fly) / 5.0f;
      fastdraw::circle(c, gx - R * 0.1f + u * R * 0.2f, gy - R * 0.06f - std::sin(u * kPi) * R * 0.08f, 2.5f,
                       os::hsv(0.15f, 0.3f, 1.0f));
    }
    const float savedGaze = gazeX_;
    gazeX_ = 0.8f;
    drawDusty(c, gx - R * 0.11f, gy + R * 0.05f, R * 0.07f, pulse);
    gazeX_ = savedGaze;
    drawOtherPet(c, gx + R * 0.11f, gy + R * 0.05f, R * 0.07f, pulse, pets_->friendWatch().last, -0.8f);
    for (int i = 0; i < fx::kPetStickers; ++i) {
      const float sx = cx + (i - 1.5f) * R * kStickerGap, sy = cy + R * kStickerY;
      fastdraw::circle(c, sx, sy, R * kStickerR, os::hsv(0.62f, 0.3f, 0.22f));
      drawSticker(c, i, sx, sy, R * kStickerR * 0.72f, 1.0f);
    }
  }
  // A sticker just sent floats up and away; one arriving floats down, big.
  if (stickerOut_ >= 0) {
    const float k = stickerOutT_ / 1.3f;
    drawSticker(c, stickerOut_, cx + (stickerOut_ - 1.5f) * R * kStickerGap * (1.0f - k),
                cy + R * kStickerY - k * R * 1.3f, R * 0.1f, 1.0f - 0.3f * k);
  }
  if (stickerIn_ >= 0) {
    const float fall = easeInOut(stickerInT_ / 0.8f);
    const float fade = clamp01((3.4f - stickerInT_) / 0.5f);
    const float y = cy - R * 1.2f + fall * R * 1.15f + std::sin(time_ * 3.0f) * R * 0.02f;
    Pixels px = pixelsOf(c);
    for (int i = 0; i < 8; ++i) {
      const float a = i * kTwoPi / 8.0f + time_;
      px.glow(cx + std::cos(a) * R * 0.3f, y + std::sin(a) * R * 0.3f, 6.0f, {0.6f * fade, 0.55f * fade, 0.3f * fade});
    }
    drawSticker(c, stickerIn_, cx, y, R * 0.24f, fade);
    char line[40];
    std::snprintf(line, sizeof(line), "from %s", stickerFrom_);
    os::text(c, &fonts::FreeSansBold9pt7b, os::hsv(0.93f, 0.35f, fade), line, cx, y + R * 0.33f);
  }
}

bool DustyPattern::visitTouch(float tx, float ty, float cx, float cy, float R, float bx, float by, float rb) {
  (void)bx;
  (void)rb;
  if (pets_ == nullptr) return false;
  if (playTouch(tx, ty, cx, cy, R)) return true;
  using Mine = fx::PetLink::Mine;
  const Mine mine = pets_->mine();
  if (mine != Mine::Home) {
    // Away (or flying): the only thing to tap is the nest, to call it home.
    if (mine == Mine::Away && std::hypot(tx - cx, ty - (cy + R * kNestY)) < R * 0.5f) {
      pets_->callHome();
    }
    return true;
  }
  if (picker_) {
    picker_ = false;
    if (std::hypot(tx - cx, ty - (cy + R * kPickerGoY)) < R * 0.27f) {
      if (!pets_->visit()) sound::play(fx::Sound::UhOh, 1.0f);
      return true;
    }
    for (int i = 0; i < fx::kPetStickers; ++i) {
      const float sx = cx + (i - 1.5f) * R * kStickerGap, sy = cy + R * kStickerY;
      if (std::hypot(tx - sx, ty - sy) < R * (kStickerGap * 0.5f)) {
        if (pets_->sendSticker(i)) {
          stickerOut_ = i;
          stickerOutT_ = 0.0f;
          sound::play(fx::Sound::Pop, 1.0f);
        }
        return true;
      }
    }
    return true;  // a tap anywhere else just closes it
  }
  if (pets_->friendHere() && critter.hatched && pets_->guest() == fx::PetLink::Guest::None &&
      std::hypot(tx - (cx + R * kFriendX), ty - (cy + R * kFriendY)) < R * (kFriendR + 0.08f)) {
    picker_ = true;
    pickerT_ = 0.0f;
    sound::play(fx::Sound::Tick, 1.0f);
    return true;
  }
  // A pat for the guest.
  if (pets_->guest() == fx::PetLink::Guest::Here) {
    float gx, gy, grb;
    guestAt(cx, cy, R, by, &gx, &gy, &grb);
    if (std::hypot(tx - gx, ty - gy) < grb * 1.3f) {
      pets_->careForGuest(3);
      guestHearts_ = 1.5f;
      sound::play(fx::Sound::Purr, 1.15f);
      return true;
    }
  }
  return false;
}


// --------------------------------------------- update 17: play together ---
namespace {
constexpr float kPlayFor = 4.5f;
constexpr float kPlayHue[fx::kPetPlays] = {0.95f, 0.08f, 0.78f, 0.52f};  // hug, catch, dance, bubbles
const char* const kPlaySay[fx::kPetPlays] = {"a big hug!", "catch!", "dance party!", "bubbles!"};

float smooth01(float t) {
  t = clamp01(t);
  return t * t * (3.0f - 2.0f * t);
}
// A hop: up and down over `len` seconds from `at`.
float hopAt(float t, float at, float len) {
  const float u = (t - at) / len;
  return u > 0.0f && u < 1.0f ? std::sin(u * kPi) : 0.0f;
}
}  // namespace

void DustyPattern::startPlay(int kind) {
  if (kind < 0 || kind >= fx::kPetPlays) return;
  play_ = kind;
  playT_ = 0.0f;
  playPops_ = 0;
  act_ = Act::None;
  picker_ = false;
  happy_ = 1.0f;
  std::snprintf(reactText, sizeof(reactText), "%s", kPlaySay[kind]);
  reaction_ = kReactFor;
  last_ = fx::CritterReaction::None;
  const float voice = voiceOf(fx::critterStage(critter));
  switch (kind) {
    case 0: sound::play(fx::Sound::Purr, voice); break;
    case 1: sound::play(voiced(fx::Sound::Hello), voice); break;
    case 2: sound::play(fx::Sound::Twinkle, 1.0f); break;
    default: sound::play(fx::Sound::Sparkle, 1.0f); break;
  }
  // Playing is fun for both: the host's own pet here, the guest through its
  // own watch (as care, like a pat or a game).
  if (hosting()) {
    fx::critterPlay(critter);
    pets_->careForGuest(kind == 0 ? 3 : 2);
  }
}

bool DustyPattern::playShowing() const {
  if (pets_ == nullptr || !pets_->visitOn()) return false;
  return pets_->guest() == fx::PetLink::Guest::Here || petAway();
}

void DustyPattern::playOffsets(float* leftDx, float* leftHop, float* rightDx, float* rightHop) const {
  *leftDx = *leftHop = *rightDx = *rightHop = 0.0f;
  const float t = playT_;
  switch (play_) {
    case 0: {  // they run together and hug, rocking, then back
      const float e = smooth01(t / 0.6f) * smooth01((kPlayFor - t) / 0.6f);
      const float rock = std::sin(t * 5.0f) * 0.03f * e;
      *leftDx = 0.2f * e + rock;
      *rightDx = -0.2f * e + rock;
      *leftHop = *rightHop = 0.05f * e * std::fabs(std::sin(t * 5.0f));
      break;
    }
    case 1:  // catch: whoever catches gives a little hop
      for (int i = 0; i < 4; ++i) {
        const float caught = 0.95f + 0.9f * i;
        float& hop = (i % 2 == 0) ? *rightHop : *leftHop;
        hop = std::fmax(hop, 0.35f * hopAt(t, caught - 0.1f, 0.4f));
      }
      break;
    case 2: {  // dancing side to side in step, hopping in turn
      const float e = smooth01(t / 0.4f) * smooth01((kPlayFor - t) / 0.4f);
      *leftDx = *rightDx = 0.1f * std::sin(t * 5.0f) * e;
      *leftHop = 0.3f * e * std::fmax(0.0f, std::sin(t * 10.0f));
      *rightHop = 0.3f * e * std::fmax(0.0f, -std::sin(t * 10.0f));
      break;
    }
    default:  // bubbles: a gentle sway, watching them go up
      *leftDx = 0.03f * std::sin(t * 2.0f);
      *rightDx = -0.03f * std::sin(t * 2.0f);
      break;
  }
}

void DustyPattern::drawPlayFx(M5Canvas& c, float xl, float xr, float y, float rb) {
  const float t = playT_, mid = (xl + xr) * 0.5f;
  const float fade = clamp01((kPlayFor - t) / 0.4f);
  switch (play_) {
    case 0:  // hearts rising from the hug
      if (t < 0.5f) break;
      for (int i = 0; i < 5; ++i) {
        const float k = std::fmod((t - 0.5f) * 0.7f + i * 0.2f, 1.0f);
        dustyprops::heart(c, mid + std::sin(i * 2.1f + t * 2.0f) * rb * 0.35f, y - rb * (0.9f + k * 1.4f),
                          rb * (0.2f - 0.08f * k), i % 2 ? 0.93f : 0.98f, (1.0f - k) * fade);
      }
      break;
    case 1: {  // a ball thrown back and forth in an arc
      const int i = std::min(3, std::max(0, static_cast<int>((t - 0.05f) / 0.9f)));
      const float u = clamp01((t - 0.05f - 0.9f * i) / 0.9f);
      const float l = xl + rb * 0.55f, r = xr - rb * 0.55f;  // from beside each, not over its face
      const float from = i % 2 == 0 ? l : r, to = i % 2 == 0 ? r : l;
      const float x = from + (to - from) * u;
      const float yy = y - rb * 1.0f - rb * 0.45f * 4.0f * u * (1.0f - u);
      dustyprops::ball(c, x, yy, rb * 0.24f, t * 8.0f, u > 0.92f ? 0.2f : 0.0f);
      break;
    }
    case 2: {  // notes and coloured lights round the dancers
      Pixels px = pixelsOf(c);
      for (int i = 0; i < 8; ++i) {
        const float a = i * kTwoPi / 8.0f + t * 1.5f;
        const float h = std::fmod(i * 0.125f + t * 0.2f, 1.0f);
        const float r = 0.5f + 0.5f * std::cos(kTwoPi * h), g = 0.5f + 0.5f * std::cos(kTwoPi * (h - 0.33f)),
                    b = 0.5f + 0.5f * std::cos(kTwoPi * (h - 0.67f));
        const float k = 0.6f * fade * (0.6f + 0.4f * std::sin(t * 10.0f + i));
        px.glow(mid + std::cos(a) * rb * 2.2f, y - rb * 0.3f + std::sin(a) * rb * 1.1f, rb * 0.14f + 2.0f,
                {r * k, g * k, b * k});
      }
      for (int i = 0; i < 3; ++i) {
        const float k = std::fmod(t * 0.8f + i / 3.0f, 1.0f);
        dustyprops::note(c, mid + (i - 1) * rb * 0.7f, y - rb * (0.8f + k * 1.2f), rb * 0.18f,
                         std::fmod(0.1f + i * 0.3f, 1.0f), (1.0f - k) * fade);
      }
      break;
    }
    default:  // bubbles drifting up from between them, popping at the top
      for (int i = 0; i < 6; ++i) {
        const float u = (t - 0.2f - i * 0.45f) / 1.5f;
        if (u <= 0.0f || u >= 1.0f) continue;
        const float bx = mid + std::sin(u * 5.0f + i * 1.7f) * rb * 0.4f + (i % 3 - 1) * rb * 0.3f;
        const float by = y - rb * 0.3f - u * rb * 2.2f;
        const float br = rb * (0.18f + 0.07f * (i % 3)) * (0.6f + 0.4f * u);
        const uint16_t edge = os::hsv(std::fmod(0.5f + u * 0.4f + i * 0.1f, 1.0f), 0.45f, 0.95f);
        c.drawCircle(I(bx), I(by), I(br), edge);
        c.drawCircle(I(bx), I(by), I(br) - 1, os::hsv(0.55f, 0.3f, 0.5f));
        fastdraw::circle(c, bx - br * 0.35f, by - br * 0.35f, br * 0.18f + 0.5f, os::hsv(0.0f, 0.0f, 1.0f));
      }
      break;
  }
}

void DustyPattern::drawPlayButtons(M5Canvas& c, float cx, float cy, float R, float pulse) {
  // Update 20: where the care buttons are, and as big.
  const float r = R * kButtonSize;
  for (int i = 0; i < fx::kPetPlays; ++i) {
    float x, y;
    buttonAt(i, cx, cy, R, &x, &y);
    const bool on = play_ == i;
    const float grow = on ? 1.0f + 0.12f * std::fabs(std::sin(playT_ * 6.0f)) : 1.0f + 0.04f * pulse;
    const float h = kPlayHue[i];
    fastdraw::circle(c, x, y, r * grow + 4.0f, os::hsv(h, on ? 0.3f : 0.6f, on ? 1.0f : 0.8f));
    fastdraw::circle(c, x, y, r * grow, os::hsv(h, 0.65f, 0.3f));
    const float ir = r * grow;
    switch (i) {
      case 0: dustyprops::heart(c, x, y + ir * 0.05f, ir * 0.55f, 0.97f, 1.0f); break;
      case 1: dustyprops::ball(c, x, y, ir * 0.55f, time_ * (on ? 6.0f : 0.5f), 0.0f); break;
      case 2:
        dustyprops::note(c, x - ir * 0.22f, y + ir * 0.05f, ir * 0.42f, 0.78f, 1.0f);
        dustyprops::note(c, x + ir * 0.3f, y - ir * 0.15f, ir * 0.34f, 0.12f, 1.0f);
        break;
      default:
        for (int b = 0; b < 3; ++b) {
          const float bx = x + (b - 1) * ir * 0.38f, by = y + (b == 1 ? -ir * 0.28f : ir * 0.2f);
          const float br = ir * (b == 1 ? 0.32f : 0.24f);
          c.drawCircle(I(bx), I(by), I(br), os::hsv(0.52f, 0.35f, 1.0f));
          c.drawCircle(I(bx), I(by), I(br) - 1, os::hsv(0.52f, 0.35f, 0.7f));
          fastdraw::circle(c, bx - br * 0.35f, by - br * 0.35f, br * 0.2f + 0.5f, os::hsv(0.0f, 0.0f, 1.0f));
        }
        break;
    }
  }
}

bool DustyPattern::playTouch(float tx, float ty, float cx, float cy, float R) {
  if (!playShowing()) return false;
  for (int i = 0; i < fx::kPetPlays; ++i) {
    float x, y;
    buttonAt(i, cx, cy, R, &x, &y);
    if (std::hypot(tx - x, ty - y) < R * kButtonReach) {
      if (play_ < 0 || playT_ > 1.0f) {
        if (pets_->playTogether(i)) startPlay(i);
      }
      return true;
    }
  }
  return false;
}

// ------------------------------------------------ update 17: disco party ---
bool DustyPattern::discoShowing() const {
  // Update 20: a guest can come to the disco too (the top is free now).
  return critter.hatched && !critter.asleep && !petAway() && act_ != Act::Game &&
         act_ != Act::Book && flyT_ < 0.0f;
}

void DustyPattern::runParty(const FrameInfo& frame) {
  const float dt = frame.dt;
  if (party_ && !discoShowing()) party_ = false;
  // How loud it is, 0 (a quiet room) to 1 (singing right at it, loud music).
  const float rms = frame.audio.rms();
  const float db = 20.0f * std::log10(rms + 1e-5f);
  const float level = clamp01((db + 52.0f) / 30.0f);
  loud_ += (level - loud_) * std::fmin(1.0f, dt * 8.0f);
  if (!party_) {
    discoDrop_ = std::fmax(0.0f, discoDrop_ - dt * 2.0f);
    singAlong_ = std::fmax(0.0f, singAlong_ - dt * 3.0f);
    return;
  }
  discoDrop_ = std::fmin(1.0f, discoDrop_ + dt * 1.2f);
  if (beat_.beat()) hop_ = 1.0f;
  // Voices with no beat: someone is singing, so it sings along.
  const bool singing = loud_ > 0.3f && sinceBeat_ > 1.2f && !sound::busy();
  singAlong_ += ((singing ? 1.0f : 0.0f) - singAlong_) * std::fmin(1.0f, dt * 3.0f);
  partyQuiet_ = (loud_ < 0.12f && sinceBeat_ > 2.0f) ? partyQuiet_ + dt : 0.0f;
  if (partyQuiet_ > 90.0f) party_ = false;
  idle_ = 0.0f;
  hud_ = 0.0f;
}

void DustyPattern::drawDisco(M5Canvas& c, float cx, float cy, float R, float pulse, bool front) {
  const float e = smooth01(discoDrop_);
  const float ballY = cy - R * (1.05f - 0.34f * e) + std::sin(time_ * 1.3f) * R * 0.01f * e;
  if (!front) {
    // Spots of coloured light thrown round the room, turning, flashing on the beat.
    if (e < 0.05f) return;
    Pixels px = pixelsOf(c);
    const float flash = 0.6f + 0.6f * pulse;
    for (int i = 0; i < 18; ++i) {
      const float a = i * 2.399f + time_ * (0.35f + 0.1f * (i % 3));
      const float d = R * (0.25f + 0.62f * std::fmod(i * 0.381f, 1.0f));
      const float x = cx + std::cos(a) * d, y = cy + R * 0.05f + std::sin(a) * d * 0.85f;
      if (std::hypot(x - cx, y - cy) > R * 0.95f) continue;
      const float h = std::fmod(i * 0.137f + time_ * 0.04f, 1.0f);
      const float r = 0.5f + 0.5f * std::cos(kTwoPi * h), g = 0.5f + 0.5f * std::cos(kTwoPi * (h - 0.33f)),
                  b = 0.5f + 0.5f * std::cos(kTwoPi * (h - 0.67f));
      const float k = 1.6f * e * flash * (0.7f + 0.3f * std::sin(time_ * 3.0f + i));
      px.glow(x, y, R * 0.075f + 5.0f * pulse, {r * k, g * k, b * k});
    }
    return;
  }
  if (!discoShowing() && e < 0.01f) return;
  // Off: a small disco ball in a bubble at the top, to tap.
  if (e < 0.99f && discoShowing()) {
    const float k = 1.0f - e;
    const float bx = cx, by = cy - R * 0.63f, br = R * 0.085f;
    fastdraw::circle(c, bx, by, br + 3.0f, os::hsv(0.8f, 0.5f, 0.75f * k));
    fastdraw::circle(c, bx, by, br, os::hsv(0.75f, 0.5f, 0.25f * k));
    fastdraw::circle(c, bx, by, br * 0.62f, os::hsv(0.62f, 0.15f, 0.7f * k));
    for (int j = -1; j <= 1; ++j) {
      for (int i = -1; i <= 1; ++i) {
        const bool lit = ((i + j + static_cast<int>(time_ * 3.0f)) & 3) == 0;
        c.fillRect(I(bx + i * br * 0.36f - br * 0.13f), I(by + j * br * 0.36f - br * 0.13f), I(br * 0.26f) + 1,
                   I(br * 0.26f) + 1, os::hsv(0.6f + 0.1f * i, lit ? 0.1f : 0.25f, (lit ? 1.0f : 0.55f) * k));
      }
    }
  }
  if (e < 0.02f) return;
  // On: it drops down on its string, spinning, glittering.
  const float r = R * 0.1f;
  c.drawFastVLine(I(cx), I(cy - R), I(ballY - r - (cy - R)), os::hsv(0.0f, 0.0f, 0.6f));
  fastdraw::circle(c, cx, ballY, r, os::hsv(0.62f, 0.2f, 0.35f));
  const float spin = time_ * 1.2f;
  for (int j = -3; j <= 3; ++j) {
    const float v = j * 0.27f;
    const float w = std::sqrt(std::fmax(0.0f, 1.0f - v * v));
    const int n = 8;
    for (int k = 0; k < n; ++k) {
      const float a = (k + 0.5f * (j & 1)) * kTwoPi / n + spin;
      const float z = std::cos(a);
      if (z < 0.0f) continue;  // the back of the ball
      const float x = cx + std::sin(a) * w * r * 0.92f, y = ballY + v * r;
      const uint32_t hsh = hash(static_cast<uint32_t>((j + 4) * 31 + k * 7 + static_cast<int>(time_ * 6.0f) * 131));
      const bool glint = (hsh % 9) == 0;
      const float lv = 0.35f + 0.55f * z + (glint ? 0.4f : 0.0f) + 0.2f * pulse;
      const float sz = r * 0.2f * (0.5f + 0.5f * z) * w + 1.0f;
      c.fillRect(I(x - sz * 0.5f), I(y - r * 0.1f), I(sz), I(r * 0.2f), os::hsv(std::fmod(0.55f + hsh % 100 * 0.004f, 1.0f),
                                                                           glint ? 0.0f : 0.25f, std::fmin(1.0f, lv)));
    }
  }
  if (pulse > 0.4f) {
    Pixels px = pixelsOf(c);
    px.glow(cx - r * 0.35f, ballY - r * 0.4f, r * 0.5f * pulse, {0.7f * pulse, 0.7f * pulse, 0.8f * pulse});
  }
}

#include "patterns/PawsPaint.inc"
#include "patterns/LadyPaint.inc"
#include "patterns/TimberPaint.inc"
#include "patterns/WoodiesPaint.inc"
#include "patterns/HiddenStart.inc"
#include "patterns/RoutinePaint.inc"
