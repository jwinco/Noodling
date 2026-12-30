#include "app/App.h"

#include "app/TouchFix.h"

#include <cstdarg>

#include "app/Version.h"

#include <cmath>
#include <cstdio>
#include <cstring>
#include <new>

#include "fx/sky.h"
#include "fx/swarm.h"
#include "os/AppKit.h"
#include "os/Theme.h"
#include "os/Looks.h"
#include "patterns/registry.h"
#include "patterns/DustyPattern.h"
#include "patterns/WatchLogPattern.h"
#include "app/Buzz.h"
#include "app/Sound.h"
#include "fx/slow.h"
#include "patterns/newyear/NewYearDraw.h"
#include "platform/Platform.h"
#include "patterns/fastdraw.h"

namespace {
constexpr uint32_t kFrameIntervalMs = 16;  // cap at roughly 60 fps
constexpr uint32_t kCalmFrameMs = 50;      // update 19: menus at rest, 20 fps

// Sound is captured at the rate the watch's audio codec is set up for. It
// gives patterns frequencies up to 8 kHz.
constexpr uint32_t kAudioSampleRate = 16000;
// Samples taken from the microphone at a time, and how many lots a frame.
// Together they cover far more than a frame's worth of sound.
constexpr size_t kAudioChunk = 256;
constexpr int kAudioChunksPerFrame = 8;

// The name the brightness is saved under, as a percentage.
constexpr char kBrightnessKey[] = "brightness";

// The name the user's name is saved under.
constexpr char kNameKey[] = "name";

// Totem OS: start on the last app rather than the Clock, and which it was.
constexpr char kStartLastKey[] = "startLast";
constexpr char kLastAppKey[] = "lastApp";
constexpr char kHiddenKey[] = "hideCats";  // the menu groups hidden from home, one bit each

// Update 13: held this long, both buttons turn the watch off (the grip case
// covers the power button). A moon fills up from kOffShowAfter, so a child
// can see it coming and let go. (Update 14: no help button on the kids'
// watches, so both buttons only ever turn it off.)
constexpr float kOffShowAfter = 1.0f;
constexpr float kOffHold = 4.0f;

// The battery saver dims to this below kLowBattery percent.
constexpr int kSaverBrightness = 30;
constexpr int kFastChargeBrightness = 40;  // the most while fast charging (update 13)
constexpr int kLowBattery = 20;

// The menu's lists, and the rows of Settings.
enum MenuKind { kHome, kCategoryMenu, kSettings, kShowMenu, kGate };  // kSettings: page settingsPage_

// The picture for a group on the Kids Puck's home, found by its name.
PictureHome::Icon homeIcon(const char* name) {
  struct Pair { const char* name; PictureHome::Icon icon; };
  static constexpr Pair kIcons[] = {
      {"Pet", PictureHome::Moth},        {"Learn", PictureHome::Learn},
      {"Games", PictureHome::Games},       {"Holidays", PictureHome::Tree},
      {"Dance Party", PictureHome::Note},  {"Pretty Lights", PictureHome::Flower},
      {"Flashlight", PictureHome::Torch}, {"Bedtime", PictureHome::Moon},
      {"Grown-ups", PictureHome::Timer},   {"Kind Words", PictureHome::Sun},
      {"Fire", PictureHome::Flame},
  };
  for (const Pair& p : kIcons) {
    if (std::strcmp(p.name, name) == 0) return p.icon;
  }
  return PictureHome::Flower;
}
// Update 28: Settings grouped by topic (the owner: "the most logical and
// organized menu layout"), each page holding its own switches; the long
// Features page is gone. The saved keys, defaults and phone commands are
// unchanged. The Party Puck's crew switches (crew sync, swarm cues, follow
// the leader, fall alert, water reminder) are not shown and are kept off
// (Party::setFeatureField, setSync, setFallAlert): the owner doesn't want
// the crew things on the kids' watches.
enum SettingItem {
  kItBrightness, kItTheme, kItBackdrop, kItPalette, kItClock, kItStart, kItShowMenu,
  kItSounds, kItLoud, kItBuzz, kItEars, kItSilent,
  kItPet, kItPetName,
  kItLost, kItLock, kItAuto,
  kItBatteryNow, kItSaver, kItLowOff, kItFast, kItRadio, kItTurnOff,
  kItBluetooth, kItWifi,
  kItTorch, kItNewYear, kItEggs,
  kItTouch, kItBatteryTest, kItWatchLog, kItAbout, kItSpeed, kItVersion,
  kItPage,  // + a page number: a row that opens that page
};
enum SettingPage { kPgTop, kPgGrown, kPgScreen, kPgSound, kPgPet, kPgSafety, kPgPower, kPgConnect, kPgExtras, kPgChecks, kPageCount };
struct SettingsPage {
  const char* title;
  const char* about;  // its row's second line on the top page
  float hue;
  int items[12];
  int count;
};
constexpr SettingsPage kPages[kPageCount] = {
    // Update 36 (the owner: "seperate kids settings from adult settings.
    // They should have a level of autonomy"): the first page is the
    // child's own, no code; the grown-ups' pages are one level in, behind
    // the code 1983.
    {"Settings", "", 0.0f,
     {kItBrightness, kItBackdrop, kItPalette, kItTheme, kItLoud, kItPetName, kItPage + kPgGrown}, 7},
    {"Grown-ups", "Ask a grown-up", 0.08f,
     {kItPage + kPgScreen, kItPage + kPgSound, kItPage + kPgPet, kItPage + kPgSafety, kItPage + kPgPower,
      kItPage + kPgConnect, kItPage + kPgExtras, kItPage + kPgChecks},
     8},
    {"Screen", "Clock, start with, show in menu", 0.70f, {kItClock, kItStart, kItShowMenu}, 3},
    {"Sound", "Sounds, buzz, ears, silent", 0.98f, {kItSounds, kItBuzz, kItEars, kItSilent}, 4},
    {"Pet", "Which pet", 0.03f, {kItPet}, 1},
    {"Safety", "Lost screen, lost lock, auto-lock", 0.62f, {kItLost, kItLock, kItAuto}, 3},
    {"Battery and power", "Battery, saver, off at 3%, fast charge, radio", 0.33f,
     {kItBatteryNow, kItSaver, kItLowOff, kItFast, kItRadio, kItTurnOff}, 6},
    {"Connections", "Bluetooth, Wi-Fi", 0.60f, {kItBluetooth, kItWifi}, 2},
    {"Extras", "Flashlight shortcut, New Year, surprises", 0.16f, {kItTorch, kItNewYear, kItEggs}, 3},
    {"System checks", "Version, puck log, speed, battery, touch", 0.50f,
     {kItVersion, kItWatchLog, kItSpeed, kItBatteryNow, kItBatteryTest, kItTouch, kItAbout}, 7},
};
constexpr bool pagesFit() {
  for (const SettingsPage& p : kPages) {
    if (p.count > MenuScreen::kMaxItems || p.count > 12) return false;
  }
  return true;
}
static_assert(pagesFit(), "A Settings page has more rows than a menu can show");
// The row of page `page` that shows `item`, or 0.
int rowOf(int page, int item) {
  for (int r = 0; r < kPages[page].count; ++r) {
    if (kPages[page].items[r] == item) return r;
  }
  return 0;
}
// (Update 5: Dusty's grown-ups page moved to the phone page.)
// Kids Puck: sound on or off, and three loudnesses.
constexpr char kSoundsKey[] = "sounds";
constexpr char kLoudKey[] = "loud";
// Update 10: gentle buzzes on or off.
constexpr char kBuzzKey[] = "buzz";
constexpr const char* kLoudNames[] = {"Quiet", "Medium", "Loud"};
constexpr uint8_t kLoudLevels[] = {70, 150, 230};
}  // namespace

App& app() {
  // In PSRAM: the App is 28 KB, mostly menus and buffers, and internal RAM
  // is kept for the radios.
  static App& instance = *new (platform::allocLarge(sizeof(App), alignof(App))) App();
  return instance;
}

bool App::begin() {
  auto& display = platform::display();
  const int w = display.width();
  const int h = display.height();

  savedBrightness_ = fx::clampBrightness(
      platform::loadSetting(kBrightnessKey, fx::kDefaultBrightnessPercent));
  applyBrightness(savedBrightness_);

  char savedName[sizeof(name_)];
  if (!platform::loadText(kNameKey, savedName, sizeof(savedName)) || !fx::cleanName(savedName, name_)) {
    fx::cleanName(fx::kDefaultName, name_);
  }

  // A full-screen 16-bit canvas is too big for internal RAM on the device,
  // so it lives in PSRAM. On the simulator this is ordinary heap memory.
  canvas_.setColorDepth(16);
  canvas_.setPsram(true);
  if (canvas_.createSprite(w, h) == nullptr) {
    display.fillScreen(TFT_BLACK);
    display.setTextDatum(middle_center);
    display.drawString("Canvas allocation failed", w / 2, h / 2);
    platform::logf("canvas %dx%d allocation failed", w, h);
    return false;
  }

  startMs_ = platform::millis();
  lastFrameMs_ = startMs_;
  ready_ = true;
#ifdef TOTEM_VISUALIZERS_ONLY
  selectPattern(0);
#else
  party_.begin(name_, 0);
  startLast_ = platform::loadSetting(kStartLastKey, 0) != 0;
  hiddenCats_ = platform::loadSetting(kHiddenKey, 0);
  sound::setOn(platform::loadSetting(kSoundsKey, 1) != 0);
  loudness_ = platform::loadSetting(kLoudKey, 1);
  if (loudness_ < 0 || loudness_ > 2) loudness_ = 1;
  sound::setVolume(kLoudLevels[loudness_]);
  // Update 15: no background sound warm-up at start (update 12) until the
  // restart on the watch is understood; each sound is made when first played,
  // as in update 5, which ran well on the watch.
  buzz::setOn(platform::loadSetting(kBuzzKey, 1) != 0);
  const int last = platform::loadSetting(kLastAppKey, static_cast<int>(kClockApp));
  selectPattern(startLast_ && last >= 0 && static_cast<size_t>(last) < allPatterns().size()
                    ? static_cast<size_t>(last) : kClockApp);
#endif
  platform::logf("ready: %dx%d, %u patterns", w, h, static_cast<unsigned>(allPatterns().size()));
  beginWelcome();
  return true;
}

// ------------------------------------------------------------- welcome ---

namespace {
constexpr const char* kBootStepKey = "bootStep";
constexpr const char* kOffByKey = "offBy";  // update 15: 1 both buttons, 2 Settings, 3 itself, 4 low battery (update 43)
constexpr const char* kLowOffKey = "lowOff";  // update 43: off at 3%, on by default
// Update 15: the top buttons can't turn the watch off in its first 15 s.
constexpr uint32_t kNoOffBeforeMs = 15000;
constexpr float kDoubleWindow = 0.45f;  // update 27 (0.35), 41: seconds for a second press of A
// What "bootStep" holds while start-up is under way; 0 once it went well.
enum BootStep { kBootDone = 0, kBootBluetooth = 1, kBootCrewRadio = 2, kBootFirstSeconds = 3 };
[[maybe_unused]] const char* bootStepName(int step) {
  switch (step) {
    case kBootBluetooth: return "starting Bluetooth";
    case kBootCrewRadio: return "starting the crew radio";
    case kBootFirstSeconds: return "the first seconds";
    default: return "start-up";
  }
}
constexpr float kWelcomeSeconds = 3.2f;
constexpr float kGoodAfter = 12.0f;  // seconds of running that count as a good start
uint16_t grey() { return lgfx::color565(150, 150, 160); }
uint16_t okGreen() { return lgfx::color565(90, 220, 120); }
uint16_t warnOrange() { return lgfx::color565(255, 150, 40); }
}  // namespace

void App::addWelcomeLine(uint16_t colour, const char* format, ...) {
  if (welcomeCount_ == kWelcomeLines) {
    for (int i = 1; i < kWelcomeLines; ++i) welcomeLines_[i - 1] = welcomeLines_[i];
    --welcomeCount_;
  }
  os::WelcomeLine& line = welcomeLines_[welcomeCount_++];
  va_list args;
  va_start(args, format);
  std::vsnprintf(line.text, sizeof(line.text), format, args);
  va_end(args);
  line.colour = colour;
  platform::logf("start: %s", line.text);
}

void App::beginWelcome() {
  welcomeCount_ = 0;
  welcomeFor_ = 0.0f;
  welcomePhase_ = 0;
  const int ram = platform::freeInternalKB();
  if (ram >= 0) {
    addWelcomeLine(grey(), "Memory: %d KB fast, %d KB big", ram, platform::freePsramKB());
  } else {
    addWelcomeLine(grey(), "Screen ready");
  }
  const char* reason = platform::resetReason();
  const bool trouble = std::strcmp(reason, "crash") == 0 || std::strncmp(reason, "froze", 5) == 0 ||
                       std::strncmp(reason, "low power", 9) == 0;
  // Update 15: every reason shows (the owner's looping watch showed none,
  // so it was not a crash), plus how the last run ended if it turned off.
  addWelcomeLine(trouble ? warnOrange() : grey(), "Last restart: %s", reason);
  platform::trail("start: %s", reason);
#ifndef TOTEM_VISUALIZERS_ONLY
  // Update 29: after a crash or a freeze, keep what led to it (the trail
  // of the run before, and the crash area's summary) for the Watch log and
  // the phone page. Only the newest is kept.
  const char* dump = platform::crashDump();
  if (trouble || dump[0] != '\0') {
    constexpr size_t kLogSize = 2300;
    static char* log = static_cast<char*>(platform::allocLarge(kLogSize, 1));  // PSRAM, once
    const int crashes = platform::loadSetting("crashes", 0) + 1;
    platform::saveSetting("crashes", crashes);
    if (log != nullptr) std::snprintf(log, kLogSize, "ver=%s|why=%s|crashes so far=%d|dump=%s|before it:;%s", PARTY_PUCK_UPDATE_TEXT,
                  reason, crashes, dump[0] != '\0' ? dump : "none", platform::lastTrail());
    if (log != nullptr) platform::saveText(WatchLogPattern::kCrashKey, log);
    addWelcomeLine(warnOrange(), "Saved: Settings, System checks, Puck log");
  }
#endif
#ifndef TOTEM_VISUALIZERS_ONLY
  const int offBy = platform::loadSetting(kOffByKey, 0);
  if (offBy != 0) {
    addWelcomeLine(grey(), "Last time: turned off by %s",
                   offBy == 1   ? "both buttons"
                   : offBy == 2 ? "Settings"
                   : offBy == 4 ? "itself (battery low, to keep the time)"
                                : "itself (nobody using it)");
    platform::saveSetting(kOffByKey, 0);
  }
  lowBattOn_ = platform::loadSetting(kLowOffKey, 1) != 0;
#endif
#ifndef TOTEM_VISUALIZERS_ONLY
  const int last = platform::loadSetting(kBootStepKey, kBootDone);
  if (last != kBootDone) {
    safeStart_ = true;
    // One line, so the restart reason above stays on the screen.
    addWelcomeLine(warnOrange(), "Stopped at %s: safe start", bootStepName(last));
    buzz::setOn(false);  // update 15: the motor is newer than update 5
  }
#endif
  if (!platform::showWelcome()) {
    // Screenshots and GIFs: straight to the pattern, radios as usual.
#ifndef TOTEM_VISUALIZERS_ONLY
    party_.startPhone();
    party_.allowRadios();
#endif
    startGood_ = true;
    return;
  }
  screen_ = Screen::Welcome;
}

// One step per frame, so each line is on the screen before its step runs
// (a step that hangs or crashes leaves its line showing).
void App::runWelcome(float dt, const platform::Input& input) {
  welcomeFor_ += dt;
#ifndef TOTEM_VISUALIZERS_ONLY
  if (welcomeFor_ < 0.6f && input.buttonA && !safeStart_) {
    safeStart_ = true;
    addWelcomeLine(warnOrange(), "A held: safe start, radios off");
    buzz::setOn(false);
  }
  switch (welcomePhase_) {
    case 0:
      if (welcomeFor_ >= 0.6f) {
        if (safeStart_) {
          welcomePhase_ = 5;
        } else if (party_.info().phoneOn) {
          addWelcomeLine(TFT_WHITE, "Starting Bluetooth...");
          welcomePhase_ = 1;
        } else {
          welcomePhase_ = 2;
        }
      }
      return;
    case 1:
      platform::saveSetting(kBootStepKey, kBootBluetooth);
      party_.startPhone();
      welcomeLines_[welcomeCount_ - 1] = os::WelcomeLine();
      --welcomeCount_;
      if (platform::freeInternalKB() >= 0) {
        addWelcomeLine(okGreen(), "Bluetooth on - %d KB fast free", platform::freeInternalKB());
      } else {
        addWelcomeLine(okGreen(), "Bluetooth on");
      }
      welcomePhase_ = 2;
      return;
    case 2:
      if (welcomeFor_ >= 1.0f) {
        addWelcomeLine(TFT_WHITE, "Starting crew radio...");
        welcomePhase_ = 3;
      }
      return;
    case 3:
      platform::saveSetting(kBootStepKey, kBootCrewRadio);
      party_.allowRadios();
      party_.startCrewRadio();
      welcomeLines_[welcomeCount_ - 1] = os::WelcomeLine();
      --welcomeCount_;
      if (platform::freeInternalKB() >= 0) {
        addWelcomeLine(okGreen(), "Crew radio on - %d KB fast free", platform::freeInternalKB());
      } else {
        addWelcomeLine(okGreen(), "Crew radio on");
      }
      welcomePhase_ = 5;
      return;
    default:
      break;
  }
  if (welcomePhase_ == 5) {
    platform::saveSetting(kBootStepKey, kBootFirstSeconds);
    addWelcomeLine(okGreen(), safeStart_ ? "Ready (radios off)" : "Ready");
    welcomePhase_ = 6;
  }
#else
  (void)input;
  if (welcomePhase_ == 0 && welcomeFor_ >= 0.6f) {
    addWelcomeLine(okGreen(), "Ready");
    welcomePhase_ = 6;
  }
#endif
  const bool skip = welcomeFor_ > 1.5f && (input.touching || input.buttonA || input.buttonB);
  if (welcomePhase_ == 6 && (welcomeFor_ >= kWelcomeSeconds || skip)) {
    screen_ = Screen::Pattern;
    buttonA_.reset();
    buttonB_.reset();
    platform::logf("welcome done");
  }
}

void App::selectPattern(size_t index, bool byHand) {
  const auto& patterns = allPatterns();
  if (!ready_ || patterns.empty()) return;
  swipeArmed_ = false;  // update 27: see clockSwipe
  platform::trail("open %u%s", static_cast<unsigned>(index), byHand ? "" : " (auto)");

#ifndef TOTEM_VISUALIZERS_ONLY
  // Kids Puck: an app the parental controls don't allow doesn't open. While
  // it rests, the rest screen shows instead; otherwise it says no.
  if (!appAllowed(index % patterns.size())) {
    if (pattern_ == nullptr) {
      index = kClockApp;
    } else if (party_.parental().resting()) {
      index = kRestApp;
    } else {
      sound::play(fx::Sound::UhOh);
      return;
    }
  }
#endif
  index_ = index % patterns.size();
  pattern_ = patterns[index_];
#ifndef TOTEM_VISUALIZERS_ONLY
  // Opened from elsewhere (the phone, the crew): its own category.
  bool inCategory = false;
  if (category_ >= 0) {
    for (size_t app : allCategories()[category_].apps) inCategory = inCategory || app == index_;
  }
  if (!inCategory) category_ = categoryOf(index_);
  if (screen_ == Screen::Menu) screen_ = Screen::Pattern;
  clockTap_.reset();
  if (startLast_) platform::saveSetting(kLastAppKey, static_cast<int>(index_));
#endif
  platform::logf("pattern %u: %s", static_cast<unsigned>(index_), pattern_->name());
  setListening(pattern_->usesAudio());
  nameTap_.reset();  // a finger that is down as the pattern changes is not a tap
  const uint32_t beginAt = platform::micros();
  pattern_->begin(canvas_.width(), canvas_.height());
  beginUs_ = platform::micros() - beginAt;  // counted into its first frame's time
#ifndef TOTEM_VISUALIZERS_ONLY
  // Update 27: Bedtime (112) and Brush Teeth (99) are the pet itself, doing
  // its bedtime routine or just brushing its teeth.
  if (index_ == kRoutineApp) DustyPattern::startRoutine(false);
  if (index_ == kBrushApp) DustyPattern::startRoutine(true);
  if (byHand) party_.changedPattern(static_cast<uint16_t>(index_));
#else
  (void)byHand;
#endif
}

#ifdef TOTEM_VISUALIZERS_ONLY
void App::showHome() {}
void App::showSettings() {}
void App::showCategory() {}
void App::stepApp(int step) {
  const size_t count = allPatterns().size();
  selectPattern(index_ + count + step, true);
}
#else
// B and A step through the category the app was opened from; the Clock and
// anything in no category step through everything.
void App::stepApp(int step) {
  if (category_ < 0) {
    const size_t count = allPatterns().size();
    for (size_t k = 1; k < count; ++k) {
      const size_t next = (index_ + count + step * k) % count;
      if (appAllowed(next)) {
        selectPattern(next, true);
        return;
      }
    }
    return;
  }
  const std::vector<size_t>& apps = allCategories()[category_].apps;
  const size_t n = apps.size();
  size_t at = 0;
  for (size_t i = 0; i < n; ++i) {
    if (apps[i] == index_) at = i;
  }
  for (size_t k = 1; k <= n; ++k) {
    const size_t next = apps[(at + n * k + step * k) % n];
    if (appAllowed(next)) {
      if (next != index_) selectPattern(next, true);
      return;
    }
  }
}

bool App::appAllowed(size_t app) { return party_.parental().allows(static_cast<int>(app)); }

bool App::categoryOpen(int category) {
  for (size_t app : allCategories()[category].apps) {
    if (appAllowed(app)) return true;
  }
  return false;
}

// Kids Puck: a group opens straight into its first app that may open (the
// one last shown, if it was in this group); B then steps through the group.
// Nothing to read on the way.
void App::openCategory(int category) {
  const std::vector<size_t>& apps = allCategories()[category].apps;
  size_t pick = apps.size();
  for (size_t i = 0; i < apps.size(); ++i) {
    if (apps[i] == index_ && category == category_ && appAllowed(apps[i])) pick = i;
  }
  for (size_t i = 0; i < apps.size() && pick == apps.size(); ++i) {
    if (appAllowed(apps[i])) pick = i;
  }
  if (pick == apps.size()) {
    sound::play(fx::Sound::UhOh);
    return;
  }
  category_ = category;
  sound::play(fx::Sound::Ding);
  selectPattern(apps[pick], true);
}

// The picture home's padlocks, as the parental controls stand now.
void App::refreshHomeLocks() {
  if (menuKind_ != kHome) return;
  const auto& categories = allCategories();
  for (int r = 0; r < homeCount_; ++r) {
    const Category& c = categories[homeCats_[r]];
    home_.setItem(r + 1, c.name, c.hue, homeIcon(c.name), !categoryOpen(homeCats_[r]));
  }
}

void App::openMenu(int kind, int highlight) {
  screen_ = Screen::Menu;
  menuKind_ = kind;
  offArmed_ = false;
  aPending_ = 0.0f;  // update 36: a press of A waiting belongs to the screen before
  setListening(false);
  const auto& categories = allCategories();
  if (kind == kHome) {
    // The Clock, the categories not hidden, then Settings.
    homeCount_ = 0;
    for (size_t i = 0; i < categories.size(); ++i) {
      if (static_cast<int>(i) == kClockCategory) continue;  // update 27: the Clock's pages
      if (!hidden(static_cast<int>(i))) homeCats_[homeCount_++] = static_cast<int>(i);
    }
    const int count = homeCount_ + 2;
    home_.open(count, highlight < count ? highlight : count - 1);
    home_.setItem(0, "Clock", 0.58f, PictureHome::Clock, false);
    refreshHomeLocks();
    home_.setItem(count - 1, "Settings", 0.0f, PictureHome::Gear, false);
  } else if (kind == kCategoryMenu) {
    const Category& c = categories[category_];
    menu_.open(c.name, static_cast<int>(c.apps.size()), highlight);
    for (size_t i = 0; i < c.apps.size(); ++i) {
      const Pattern* p = allPatterns()[c.apps[i]];
      menu_.setItem(static_cast<int>(i), p->name(), "", c.hue + 0.03f * i);
    }
  } else if (kind == kShowMenu) {
    menu_.open("Show in menu", kClockCategory, highlight);  // update 27: not the Clock's pages
    fillSettings();
  } else if (kind == kGate) {
    // Update 7: a code, 1983, on a number pad (it was a times sum).
    codePad_.open();
  } else {
    menu_.open(kPages[settingsPage_].title, kPages[settingsPage_].count, highlight);
    fillSettings();
  }
}

bool App::hidden(int category) const { return (hiddenCats_ >> category) & 1; }

// The home menu's row for a category: 1 + its place among those shown, or
// the first row if it is hidden.
int App::homeRowOf(int category) const {
  for (int r = 0; r < homeCount_; ++r) {
    if (homeCats_[r] == category) return r + 1;
  }
  return 1;
}

// Writes the Settings page's rows as things stand now.
void App::fillSettings() {
  const PartyInfo& info = party_.info();
  if (menuKind_ == kShowMenu) {
    const auto& categories = allCategories();
    for (size_t i = 0; i < static_cast<size_t>(kClockCategory); ++i) {
      menu_.setItem(static_cast<int>(i), categories[i].name, hidden(static_cast<int>(i)) ? "Hidden" : "Shown",
                    categories[i].hue);
    }
    return;
  }
  auto onOff = [](bool on, const char* what) { return on ? what : "Off"; };
  const SettingsPage& page = kPages[settingsPage_];
  for (int row = 0; row < page.count; ++row) {
    const int item = page.items[row];
    char text[64];
    text[0] = '\0';
    if (item >= kItPage) {
      const SettingsPage& sub = kPages[item - kItPage];
      menu_.setItem(row, sub.title, sub.about, sub.hue);
      continue;
    }
    switch (item) {
      case kItBrightness:
        std::snprintf(text, sizeof(text), "%d%% - tap to change", savedBrightness_);
        menu_.setItem(row, "Brightness", text, 0.14f);
        break;
      case kItTheme: menu_.setItem(row, "Theme", info.lightTheme ? "Light" : "Dark", 0.70f); break;
      case kItBackdrop: {  // update 13, from Molly's edition: backgrounds and colours
        const os::Backdrop& backdrop = os::kBackdrops[info.backdrop];
        std::snprintf(text, sizeof(text), "%s%s - tap to change", backdrop.name, backdrop.art >= 0 ? " (picture)" : "");
        menu_.setItem(row, "Background", text, backdrop.art >= 0 || backdrop.sat > 0.0f ? backdrop.hue : 0.6f);
        break;
      }
      case kItPalette: {
        const os::Palette& palette = os::kPalettes[info.palette];
        std::snprintf(text, sizeof(text), "%s - tap to change", palette.name);
        menu_.setItem(row, "Colours", text, palette.hue >= 0.0f ? palette.hue : 0.1f);
        break;
      }
      case kItClock: menu_.setItem(row, "Clock", info.clock24 ? "24-hour" : "12-hour", 0.55f); break;
      case kItStart: menu_.setItem(row, "Start with", startLast_ ? "The last app" : "The Clock", 0.30f); break;
      case kItShowMenu: {
        int shown = 0;
        for (int i = 0; i < kClockCategory; ++i) shown += hidden(i) ? 0 : 1;
        std::snprintf(text, sizeof(text), "%d of %d groups shown", shown, kClockCategory);
        menu_.setItem(row, "Show in menu", text, 0.75f);
        break;
      }
      case kItSounds: menu_.setItem(row, "Sounds", onOff(sound::on(), "On - the pet talks and sings"), 0.98f); break;
      case kItLoud: menu_.setItem(row, "Loudness", kLoudNames[loudness_], 0.36f); break;
      case kItBuzz:
        menu_.setItem(row, "Buzz", onOff(buzz::on(), "On - a gentle buzz for timers and visits"), 0.80f);
        break;
      case kItEars:
        menu_.setItem(row, "Ear warnings",
                      !party_.earCalibrated() ? "Set up on the phone page" : (info.earAlerts ? "On" : "Off"), 0.58f);
        break;
      case kItSilent:
        menu_.setItem(row, "Silent", info.silent ? "On - no pop-ups" : "Off - holiday pop-ups show", 0.95f);
        break;
      case kItPet: {
        static const char* const kPets[5] = {"Dusty, the moth", "Paws, the cat with crow wings", "Lady, the orange cat",
                                             "Timber, the dog", "Woodies, the black cat"};
        menu_.setItem(row, "Pet", kPets[DustyPattern::creature() % 5], 0.03f);
        break;
      }
      case kItPetName: menu_.setItem(row, "Pet name", DustyPattern::petName(), 0.08f); break;
      case kItLost:
        menu_.setItem(row, "Lost screen", onOff(info.lostScreen, "On - shows If Lost after a fall"), 0.08f);
        break;
      case kItLock:
        menu_.setItem(row, "Lost lock",
                      !info.lostLock ? "Off" : (info.lockCodeSet ? "On - locks until your code" : "On - set a code on the phone"),
                      0.62f);
        break;
      case kItAuto:
        std::snprintf(text, sizeof(text), "On - locks after %d min still", info.autoLockMinutes);
        menu_.setItem(row, "Auto-lock", info.autoLock ? text : "Off", 0.70f);
        break;
      case kItBatteryNow:
        if (info.battery < 0) {
          std::snprintf(text, sizeof(text), "Unknown");
        } else {
          std::snprintf(text, sizeof(text), "%d%%%s", info.battery,
                        info.charging ? (info.fastCharging ? ", fast charging" : ", charging") : "");
        }
        menu_.setItem(row, "Battery", text, 0.33f);
        break;
      case kItSaver: menu_.setItem(row, "Battery saver", onOff(info.batterySaver, "On - dims below 20%"), 0.36f); break;
      case kItLowOff:
        menu_.setItem(row, "Off at 3%", onOff(lowBattOn_, "On - keeps the clock's time"), 0.02f);
        break;
      case kItFast:
        menu_.setItem(row, "Fast charge",
                      info.fastCharging ? "On - fast charging now"
                      : info.fastCharge ? "On - faster to 80%, dims while charging"
                                        : "Off - normal, gentlest on the battery",
                      0.30f);
        break;
      case kItRadio:
        menu_.setItem(row, "Radio always on",
                      info.crewAlerts ? "On - uses much more battery" : "Off - only for pet visits", 0.42f);
        break;
      case kItTurnOff:
        menu_.setItem(row, "Turn off",
                      offArmed_ ? "Tap again to turn off" : "Tap twice. Hold both top buttons to wake", 0.0f);
        break;
      case kItBluetooth:
        menu_.setItem(row, "Bluetooth",
                      !info.phoneOn ? "Off" : (info.phoneConnected ? "On - phone connected" : "On - waiting for phone"),
                      0.60f);
        break;
      case kItWifi: {
        char network[40];
        party_.wifiName(network, sizeof(network));
        if (!info.wifiAllowed) {
          std::snprintf(text, sizeof(text), "Off");
        } else if (network[0] == '\0') {
          std::snprintf(text, sizeof(text), "On - none set up yet");
        } else {
          std::snprintf(text, sizeof(text), "On - %s", network);
        }
        menu_.setItem(row, "Wi-Fi", text, 0.50f);
        break;
      }
      case kItTorch:
        menu_.setItem(row, "Flashlight shortcut", onOff(info.flashlightKey, "On - hold A on the clock"), 0.16f);
        break;
      case kItNewYear:
        menu_.setItem(row, "New Year countdown", onOff(info.newYearPopUp, "On - at midnight"), 0.13f);
        break;
      case kItEggs: menu_.setItem(row, "Easter eggs", onOff(info.easterEggs, "On - surprises"), 0.83f); break;
      case kItTouch: {
        const fx::TouchCal& cal = touchfix::current();
        const bool fixed = cal.sx != 1.0f || cal.sy != 1.0f || cal.ox != 0.0f || cal.oy != 0.0f;
        menu_.setItem(row, "Touch check", fixed ? "Fixed - tap to check again" : "Tap the dots to fix taps", 0.50f);
        break;
      }
      case kItBatteryTest: menu_.setItem(row, "Battery test", "Tap to measure the battery", 0.33f); break;
      case kItWatchLog: {  // update 29
        char saved[8];
        const bool crash = platform::loadText(WatchLogPattern::kCrashKey, saved, sizeof(saved)) && saved[0] != '\0';
        menu_.setItem(row, "Puck log", crash ? "A crash is saved - tap to read" : "What it did lately, and crashes", 0.08f);
        break;
      }
      case kItSpeed: menu_.setItem(row, "Speed check", "The slowest moments since it started", 0.12f); break;
      case kItVersion: menu_.setItem(row, "This puck has", PARTY_PUCK_UPDATE_TEXT, 0.40f); break;  // update 31
      case kItAbout:
        menu_.setItem(row, "About", "Kids Puck, from the Party Puck and Justin's Stopwatch", 0.83f);
        break;
      default: break;
    }
  }
}

void App::showHome() {
  if (!ready_) return;
  if (screen_ == Screen::Brightness) closeBrightness();
  openMenu(kHome, category_ >= 0 && screen_ != Screen::Menu ? homeRowOf(category_) : 1);
  sound::play(fx::Sound::Tick);
}

void App::showSettings() {
  if (!ready_) return;
  settingsPage_ = kPgTop;
  openMenu(kSettings, 0);
}

// A category with only one app has no menu of its own: back to home.
void App::showCategory() {
  if (!ready_) return;
  if (category_ < 0 || allCategories()[category_].apps.size() < 2) {
    openMenu(kHome, category_ >= 0 ? homeRowOf(category_) : 0);
    return;
  }
  const std::vector<size_t>& apps = allCategories()[category_].apps;
  int at = 0;
  for (size_t i = 0; i < apps.size(); ++i) {
    if (apps[i] == index_) at = static_cast<int>(i);
  }
  openMenu(kCategoryMenu, at);
}

void App::menuPicked(int row) {
  const auto& categories = allCategories();
  if (menuKind_ == kHome) {
    if (row == 0) {
      category_ = kClockCategory;  // update 27: its pages
      selectPattern(kClockApp, true);
    } else if (row == homeCount_ + 1) {
      settingsPage_ = kPgTop;  // update 36: the child's own page, no code
      openMenu(kSettings, 0);
    } else {
      openCategory(homeCats_[row - 1]);
    }
  } else if (menuKind_ == kCategoryMenu) {
    selectPattern(categories[category_].apps[row], true);
  } else if (menuKind_ == kShowMenu) {
    hiddenCats_ ^= 1 << row;
    platform::saveSetting(kHiddenKey, hiddenCats_);
    fillSettings();
  } else {
    PartyInfo& info = party_.info();
    const int item = kPages[settingsPage_].items[row];
    if (item != kItTurnOff) offArmed_ = false;
    if (item == kItPage + kPgGrown) {
      openMenu(kGate, 0);  // update 36: the grown-ups' pages need the code
      return;
    }
    if (item >= kItPage) {
      settingsPage_ = item - kItPage;
      openMenu(kSettings, 0);
      return;
    }
    switch (item) {
      case kItBrightness:
        brightnessFromMenu_ = true;
        screen_ = Screen::Pattern;  // showBrightness opens from a pattern
        showBrightness();
        return;
      case kItTheme: party_.setLightTheme(!info.lightTheme); break;
      case kItBackdrop: party_.setBackdrop((info.backdrop + 1) % os::kBackdropCount); break;
      case kItPalette: party_.setPalette((info.palette + 1) % os::kPaletteCount); break;
      case kItClock: party_.setClock24(!info.clock24); break;
      case kItStart:
        startLast_ = !startLast_;
        platform::saveSetting(kStartLastKey, startLast_ ? 1 : 0);
        if (startLast_) platform::saveSetting(kLastAppKey, static_cast<int>(index_));
        break;
      case kItShowMenu: openMenu(kShowMenu, 0); return;
      case kItSounds:
        sound::setOn(!sound::on());
        platform::saveSetting(kSoundsKey, sound::on() ? 1 : 0);
        if (sound::on()) sound::play(fx::Sound::Chirp);
        break;
      case kItLoud:
        loudness_ = (loudness_ + 1) % 3;
        platform::saveSetting(kLoudKey, loudness_);
        sound::setVolume(kLoudLevels[loudness_]);
        sound::play(fx::Sound::Chirp);
        break;
      case kItBuzz:
        buzz::setOn(!buzz::on());
        platform::saveSetting(kBuzzKey, buzz::on() ? 1 : 0);
        buzz::play(fx::Buzz::Twice);  // a sample, so it can be felt
        break;
      case kItEars:
        if (party_.earCalibrated()) party_.setEarAlerts(!info.earAlerts);
        break;
      case kItSilent: party_.setSilent(!info.silent); break;
      case kItPet:  // update 16: Dusty or Paws (Artemis's own); update 20 Lady (Bjorn's); update 21 Timber
        DustyPattern::setCreature((DustyPattern::creature() + 1) % 5);  // Dusty, Paws, Lady, Timber, Woodies
        break;
      case kItPetName:
        category_ = -1;
        DustyPattern::askForName();
        selectPattern(kDustyApp, true);
        return;
      case kItLost: party_.setFeature(Party::Feature::LostScreen, !info.lostScreen); break;
      case kItLock: party_.setFeature(Party::Feature::LostLock, !info.lostLock); break;
      case kItAuto: party_.setFeature(Party::Feature::AutoLock, !info.autoLock); break;
      case kItSaver: party_.setBatterySaver(!info.batterySaver); break;
      case kItLowOff:
        lowBattOn_ = !lowBattOn_;
        platform::saveSetting(kLowOffKey, lowBattOn_ ? 1 : 0);
        break;
      case kItFast: party_.setFeature(Party::Feature::FastCharge, !info.fastCharge); break;
      case kItRadio: party_.setCrewAlerts(!info.crewAlerts); break;
      case kItTurnOff:
        if (offArmed_) {
          platform::logf("turning off");
          platform::saveSetting(kOffByKey, 2);
          platform::powerOff();
        }
        offArmed_ = true;
        break;
      case kItBluetooth: party_.setPhoneOn(!info.phoneOn); break;
      case kItWifi: party_.setWifiAllowed(!info.wifiAllowed); break;
      case kItTorch: party_.setFeature(Party::Feature::FlashlightKey, !info.flashlightKey); break;
      case kItNewYear: party_.setFeature(Party::Feature::NewYear, !info.newYearPopUp); break;
      case kItEggs: party_.setFeature(Party::Feature::EasterEggs, !info.easterEggs); break;
      case kItTouch:
        category_ = -1;
        selectPattern(kTouchCheckApp, true);
        return;
      case kItBatteryTest:  // update 19: the battery test
        category_ = -1;
        selectPattern(kBatteryTestApp, true);
        return;
      case kItSpeed:  // update 31: the watch log's speed page
        WatchLogPattern::openOn(2);
        category_ = -1;
        selectPattern(kWatchLogApp, true);
        return;
      case kItWatchLog:  // update 29: the watch log
        WatchLogPattern::openOn(0);
        category_ = -1;
        selectPattern(kWatchLogApp, true);
        return;
      default: break;
    }
    fillSettings();
  }
}

// Hold A: a Settings page goes back to Settings; Settings and a category to
// home; home to the Clock.
void App::menuBack() {
  if (menuKind_ == kHome) {
    category_ = -1;
    selectPattern(kClockApp, true);
  } else if (menuKind_ == kSettings && settingsPage_ != kPgTop) {
    const int from = settingsPage_;
    settingsPage_ = from == kPgGrown ? kPgTop : kPgGrown;  // update 36: pages sit in Grown-ups
    openMenu(kSettings, rowOf(settingsPage_, kItPage + from));
  } else if (menuKind_ == kSettings) {
    openMenu(kHome, homeCount_ + 1);
  } else if (menuKind_ == kShowMenu) {
    settingsPage_ = kPgScreen;
    openMenu(kSettings, rowOf(kPgScreen, kItShowMenu));
  } else if (menuKind_ == kGate) {
    settingsPage_ = kPgTop;  // update 36: back to the child's page
    openMenu(kSettings, rowOf(kPgTop, kItPage + kPgGrown));
  } else {
    openMenu(kHome, homeRowOf(category_));
  }
}
#endif

// Runs the night-out features for a frame and does what the phone or the
// crew asked.
void App::runParty(float dt) {
#ifdef TOTEM_VISUALIZERS_ONLY
  (void)dt;
  if (pattern_->usesMotion()) platform::readGravity(&gravity_);
  return;
#else
  platform::readGravity(&gravity_);
  const float rms = listening_ && screen_ == Screen::Pattern ? audio_.rms() : -1.0f;
  party_.setStatus(static_cast<uint16_t>(index_), savedBrightness_);
  party_.update(dt, *pattern_, static_cast<uint16_t>(index_), name_, rms, gravity_);

  // Kids Puck: the parental controls. Time on screen counts as play; when an
  // app stops being allowed (time up, quiet hours, a parent's "rest") the
  // rest screen takes over, and when resting ends the Clock comes back.
  const bool awake = screen_ == Screen::Pattern || screen_ == Screen::Menu || screen_ == Screen::Brightness;
  party_.parental().update(dt, static_cast<int>(index_), awake && screen_ != Screen::Menu, party_.info());
  if (screen_ == Screen::Pattern && !party_.info().lostMode) {
    if (!appAllowed(index_)) {
      category_ = -1;
      selectPattern(party_.parental().resting() ? kRestApp : kClockApp);
    } else if (index_ == kRestApp && !party_.parental().resting()) {
      category_ = -1;
      selectPattern(kClockApp);
    }
  }
  if (screen_ == Screen::Menu) refreshHomeLocks();

  const Party::Asks& asks = party_.asks();
  const size_t count = allPatterns().size();
  if (asks.pattern >= 0) {
    selectPattern(static_cast<size_t>(asks.pattern) % count, true);
  } else if (asks.step != 0) {
    selectPattern(index_ + count + asks.step, true);
  }
  if (asks.brightness >= 0) {
    savedBrightness_ = fx::clampBrightness(asks.brightness);
    applyBrightness(savedBrightness_);
    platform::saveSetting(kBrightnessKey, savedBrightness_);
  }
  if (asks.name != nullptr) setName(asks.name);
  if (asks.follow >= 0 && static_cast<size_t>(asks.follow) < count && asks.pattern < 0) {
    platform::logf("following the leader to pattern %d", asks.follow);
    selectPattern(static_cast<size_t>(asks.follow));
  }

  uint16_t follow = 0;
  if (party_.followPattern(&follow) && follow < count && follow != crewPatternId(index_)) {
    platform::logf("following the crew to pattern %u", static_cast<unsigned>(follow));
    selectPattern(follow);
  }
#endif
}

// Runs the microphone only while the active pattern uses sound, since
// listening costs power. Patterns that don't use it are left with silence.
void App::setListening(bool wanted) {
  if (wanted && !listening_) {
    audio_.reset(kAudioSampleRate);
    listening_ = platform::micStart(kAudioSampleRate);
    platform::logf(listening_ ? "microphone on" : "microphone would not start");
  } else if (!wanted && listening_) {
    platform::micStop();
    audio_.reset(kAudioSampleRate);
    listening_ = false;
    platform::logf("microphone off");
  }
  micMissing_ = wanted && !listening_;
}

// Passes on what the microphone has captured since the last frame.
void App::hear() {
  int16_t samples[kAudioChunk];
  for (int i = 0; i < kAudioChunksPerFrame; ++i) {
    const size_t count = platform::micRead(samples, kAudioChunk);
    if (count == 0) break;
    audio_.push(samples, count);
  }
}

void App::applyBrightness(int percent) {
  if (percent == shownBrightness_) return;
  shownBrightness_ = percent;
  platform::setBrightness(fx::panelBrightness(percent));
}

// The pattern waits while the brightness screen is up, so the microphone is
// switched off until it closes.
void App::showBrightness() {
  if (!ready_ || screen_ != Screen::Pattern) return;
  screen_ = Screen::Brightness;
  setListening(false);
  brightness_.open(canvas_.width(), canvas_.height(), savedBrightness_);
  platform::logf("brightness screen open at %d%%", savedBrightness_);
}

// Saves the level only now, and only if it changed, because every save wears
// the flash a little.
void App::closeBrightness() {
  if (screen_ != Screen::Brightness) return;
  screen_ = Screen::Pattern;
  nameTap_.reset();

  const int chosen = brightness_.percent();
  applyBrightness(chosen);
  if (chosen != savedBrightness_) {
    savedBrightness_ = chosen;
    platform::saveSetting(kBrightnessKey, chosen);
    platform::logf("brightness saved at %d%%", chosen);
  }
#ifndef TOTEM_VISUALIZERS_ONLY
  if (brightnessFromMenu_) {
    brightnessFromMenu_ = false;
    settingsPage_ = kPgTop;
    openMenu(kSettings, rowOf(kPgTop, kItBrightness));
    return;
  }
#endif
  if (pattern_ != nullptr) setListening(pattern_->usesAudio());
}

// The pattern waits while a name is typed, as it does for brightness.
void App::showNameEditor(const char* typed) {
  if (!ready_ || screen_ != Screen::Pattern) return;
  screen_ = Screen::NameEdit;
  setListening(false);
  namingPet_ = false;
  nameEdit_.setPrompt(nullptr);
  nameEdit_.open(canvas_.width(), canvas_.height());
  nameEdit_.type(typed);
  platform::logf("name screen open");
}

// Update 13: after hatching, or from Settings, Pet name. B saves the pet's
// name; A keeps the one it has.
void App::showPetNameEditor() {
  if (!ready_ || screen_ != Screen::Pattern) return;
  showNameEditor();
  namingPet_ = true;
  nameEdit_.setPrompt("Name your pet");
  sound::play(fx::Sound::Chirp, 1.2f);
  platform::logf("pet name screen open");
}

// With nothing typed there is nothing to save, so the name stays as it was.
void App::closeNameEditor(bool save) {
  if (screen_ != Screen::NameEdit) return;
  screen_ = Screen::Pattern;
  nameTap_.reset();
  if (save && namingPet_) {
    if (nameEdit_.text()[0] != '\0') DustyPattern::setPetName(nameEdit_.text());
  } else if (save) {
    setName(nameEdit_.text());
  }
  namingPet_ = false;
  if (pattern_ != nullptr) setListening(pattern_->usesAudio());
}

// Saves only a name that is new, because every save wears the flash a little.
void App::setName(const char* name) {
  char cleaned[sizeof(name_)];
  if (!fx::cleanName(name, cleaned) || std::strcmp(cleaned, name_) == 0) return;

  std::memcpy(name_, cleaned, sizeof(name_));
  platform::saveText(kNameKey, name_);
  platform::logf("name saved: %s", name_);

  // A Name pattern starts again, to show the new name from the beginning.
  if (pattern_ != nullptr && pattern_->usesName()) pattern_->begin(canvas_.width(), canvas_.height());
}

// Says why a pattern that uses sound is not reacting to any.
void App::drawNoMicrophone() {
  canvas_.setFont(&fonts::Font4);
  canvas_.setTextDatum(middle_center);
  canvas_.setTextColor(TFT_WHITE, TFT_BLACK);
  canvas_.drawString("No microphone", canvas_.width() / 2, canvas_.height() / 2);
}

#ifndef TOTEM_VISUALIZERS_ONLY
// The panel's brightness each frame: full while strobing to be found, dimmed
// by the battery saver when low, otherwise as set. Warns once at 10%.
void App::runPower() {
  if (screen_ == Screen::Brightness) return;
  const PartyInfo& info = party_.info();
  int level = savedBrightness_;
  const bool low = info.battery >= 0 && info.battery < kLowBattery && !info.charging;
  if (info.batterySaver && low && level > kSaverBrightness) level = kSaverBrightness;
  // Fast charge: a dimmer screen keeps the watch cooler at 425 mA.
  if (info.fastCharging && level > kFastChargeBrightness) level = kFastChargeBrightness;
  if (info.strobe > 0.0f) level = 100;
  if (screen_ == Screen::Pattern && pattern_ != nullptr && pattern_->wantsFullBrightness()) level = 100;
  if (screen_ == Screen::Pattern && pattern_ != nullptr && pattern_->brightnessOverride() >= 0) {
    level = pattern_->brightnessOverride();  // update 19: the battery test
  }
  // Update 27: the screen is dim while the screen lock is on (the owner's plan:
  // dim, then off after 2 minutes); a tap or button lights it a little more.
  if (party_.parental().resting()) level = std::min(level, stillFor_ < 5.0f ? 40 : 20);
  // Update 27: dimming down while it says it's going to sleep.
  if (autoOffWarn_ > 0.0f) level = static_cast<int>(level * (1.0f - 0.7f * std::fmin(1.0f, autoOffWarn_ * 3.0f)));
  applyBrightness(level);
  if (info.battery >= 0 && info.battery <= 10 && !info.charging) {
    if (!lowWarned_) party_.showAlert("Battery 10%", "Charge me soon", os::hsv(0.0f, 0.9f, 0.8f));
    lowWarned_ = true;
  } else if (info.battery > 15 || info.charging) {
    lowWarned_ = false;
  }
}

// The Fourth of July: for ten seconds at the top of each hour, hot dogs rain
// down over whatever is showing.
void App::drawHotDogRain(uint32_t now) {
  if (true) return;  // update 7: no hot dogs on the Kids Puck (the owner)
  const PartyInfo& info = party_.info();
  if (!info.july4 || !info.timeKnown || info.minute != 0 || info.local.second >= 10) return;
  const float t = (now - startMs_) * 0.001f;
  const float W = static_cast<float>(canvas_.width()), H = static_cast<float>(canvas_.height());
  for (int i = 0; i < 14; ++i) {
    const float speed = 0.25f + 0.05f * (i % 5);
    const float x = W * std::fmod(0.07f + i * 0.381f, 1.0f);
    const float y = std::fmod(t * speed * H + i * H * 0.27f, H * 1.2f) - H * 0.1f;
    const float tilt = 0.4f * std::sin(t * 2.0f + i);
    const float r = W * 0.05f;
    const float dx = r * std::cos(tilt), dy = r * std::sin(tilt);
    fastdraw::wideLine(canvas_, x - dx, y - dy, x + dx, y + dy, r * 0.7f, os::hsv(0.08f, 0.6f, 0.85f));   // the bun
    fastdraw::wideLine(canvas_, x - dx * 1.25f, y - dy * 1.25f, x + dx * 1.25f, y + dy * 1.25f, r * 0.35f,
                         os::hsv(0.01f, 0.85f, 0.75f));                                             // the dog
    fastdraw::wideLine(canvas_, x - dx * 0.8f, y - dy * 0.8f, x + dx * 0.8f, y + dy * 0.8f, r * 0.08f,
                         os::hsv(0.14f, 0.95f, 1.0f));                                              // mustard
  }
}
#endif

#ifndef TOTEM_VISUALIZERS_ONLY
// A swarm cue from this watch or the crew, over whatever is showing: the
// flashes, the countdown, or the whole screen in one colour.
// New Year's Eve over whatever is showing: the last ten seconds, then a
// minute of fireworks and kisses, on every Puck whose clock is set. The New
// Year app draws its own; Silent keeps it away.
// Update 13 (from Molly's edition): a picture background behind the clock
// and the menus. It shares the art engine's memory with nothing else here,
// but is opened again when the choice changes.
void App::drawBackdrop(const FrameInfo& frame) {
  const int art = os::kBackdrops[party_.info().backdrop].art;
  Pattern* backdrop = art >= 0 ? backdropPattern(art) : nullptr;
  if (backdrop == nullptr) return;
  if (backdropLoaded_ != art) {
    backdrop->begin(canvas_.width(), canvas_.height());
    backdropLoaded_ = art;
  }
  backdrop->render(canvas_, frame);
}

// Update 13: both buttons held. A dark circle with a sleepy moon whose ring
// fills up; when full, "Zzz" and it turns off as soon as they let go.
void App::drawTurningOff() {
  if (!offHeld_ && bothFor_ < kOffShowAfter) return;
  const float cx = canvas_.width() * 0.5f, cy = canvas_.height() * 0.5f, R = cx < cy ? cx : cy;
  const float p = offHeld_ ? 1.0f : std::fmin(1.0f, (bothFor_ - kOffShowAfter) / (kOffHold - kOffShowAfter));
  fastdraw::circle(canvas_, cx, cy, R * 0.62f, fx::hsv565(0.66f, 0.6f, 0.12f));
  constexpr int kDots = 48;
  for (int i = 0; i < kDots; ++i) {
    const float a = -1.5707963f + 6.2831853f * i / kDots;
    const bool lit = static_cast<float>(i) / kDots < p;
    fastdraw::circle(canvas_, cx + std::cos(a) * R * 0.52f, cy + std::sin(a) * R * 0.52f, lit ? R * 0.035f : R * 0.018f,
                     lit ? fx::hsv565(0.14f, 0.5f, 1.0f) : fx::hsv565(0.66f, 0.3f, 0.4f));
  }
  // The moon: a pale circle with a bite out of it.
  const float mr = R * 0.24f;
  fastdraw::circle(canvas_, cx, cy, mr, fx::hsv565(0.13f, 0.35f, 0.6f + 0.4f * p));
  fastdraw::circle(canvas_, cx + mr * 0.55f, cy - mr * 0.35f, mr * 0.85f, fx::hsv565(0.66f, 0.6f, 0.12f));
  if (offHeld_) {
    canvas_.setTextDatum(middle_center);
    canvas_.setFont(&fonts::FreeSansBold12pt7b);
    canvas_.setTextColor(TFT_WHITE);
    canvas_.drawString("Zzz", static_cast<int>(cx + R * 0.16f), static_cast<int>(cy - R * 0.2f));
  }
}

// Update 27 (the owner: "no activity or physical movement for like 10
// minutes it turns off"; during the screen lock, 2 minutes). Nothing keeps
// counting while something must not be cut off: a visit, a running timer, a
// sound playing, the battery test. A top button wakes it, as after the
// both-buttons turn-off.
void App::runAutoOff(float dt, bool active) {
  const PartyInfo& info = party_.info();
  bool keep = screen_ != Screen::Pattern && screen_ != Screen::Menu;  // name screens, the code pad
  // (Its own yawn mustn't count as a sound playing.)
  keep = keep || index_ == kBatteryTestApp || (platform::soundBusy() && autoOffWarn_ <= 0.0f) || offHeld_ ||
         bothFor_ > 0.0f;
  if (info.pets != nullptr && (info.pets->visitOn() || info.pets->mine() != fx::PetLink::Mine::Home)) keep = true;
  if (info.timers != nullptr) {
    for (int i = 0; i < info.timers->count(); ++i) keep = keep || info.timers->timer(i).running;
  }
  const int minutes = party_.parental().autoOffMinutes();
  float limit = minutes * 60.0f;
  if (minutes > 0 && party_.parental().resting()) limit = fx::kAutoOffRestMin * 60.0f;
  const bool wasWarning = autoOffWarn_ > 0.0f;
  const fx::AutoOffState st = autoOff_.update(dt, limit, active, keep, gravity_.x, gravity_.y, gravity_.z);
  autoOffWarn_ = st == fx::AutoOffState::Warning ? std::fmax(0.001f, autoOff_.warning(limit)) : 0.0f;
  if (autoOffWarn_ > 0.0f && !wasWarning) {
    platform::logf("going to sleep in %d s unless something happens", static_cast<int>(fx::kAutoOffWarn));
    sound::play(fx::Sound::Yawn, 1.0f);
  }
  if (st == fx::AutoOffState::TurnOff) autoOffNow_ = true;
}

// Update 43 (the owner: battery protection for the kids' pucks): at 3% or
// less for 20 s, not charging, a "charge me" picture for 10 s, then off,
// so the clock chip keeps the time on what charge is left (its own backup
// is a tiny capacitor). Plugging in stops it. Grown-ups, Battery and
// power, "Off at 3%" switches it off.
void App::runLowBattery(float dt) {
  const PartyInfo& info = party_.info();
  const bool wasWarning = lowBattWarn_ > 0.0f;
  const fx::LowBattState st = lowBatt_.update(dt, info.battery, info.charging, lowBattOn_);
  lowBattWarn_ = st == fx::LowBattState::Warning ? std::fmax(0.001f, lowBatt_.warning()) : 0.0f;
  if (lowBattWarn_ > 0.0f && !wasWarning) {
    platform::logf("battery %d%%: turning off in %d s unless plugged in", info.battery, static_cast<int>(fx::kLowBattWarn));
    platform::trail("battery low %d%%", info.battery);
    sound::play(fx::Sound::Yawn, 1.0f);
  }
  if (st == fx::LowBattState::TurnOff) lowBattNow_ = true;
}

// The picture: an empty red battery with a plug going into it, a ring of
// dots running out. Pictures first: the four-year-old can't read.
void App::drawLowBattery() {
  if (lowBattWarn_ <= 0.0f) return;
  const float cx = canvas_.width() * 0.5f, cy = canvas_.height() * 0.5f, R = cx < cy ? cx : cy;
  const float p = lowBattWarn_;
  fastdraw::circle(canvas_, cx, cy, R * 0.70f, fx::hsv565(0.0f, 0.5f, 0.10f));
  constexpr int kDots = 48;
  for (int i = 0; i < kDots; ++i) {
    const float a = -1.5707963f + 6.2831853f * i / kDots;
    const bool left = static_cast<float>(i) / kDots >= p;
    fastdraw::circle(canvas_, cx + std::cos(a) * R * 0.64f, cy + std::sin(a) * R * 0.64f, left ? R * 0.03f : R * 0.015f,
                     left ? fx::hsv565(0.02f, 0.7f, 1.0f) : fx::hsv565(0.0f, 0.3f, 0.3f));
  }
  // The battery, on its side: outline, cap, one red sliver that blinks.
  const uint16_t white = fx::hsv565(0.0f, 0.0f, 0.95f), bg = fx::hsv565(0.0f, 0.5f, 0.10f);
  const int t = static_cast<int>(R * 0.03f) + 1;
  const int bw = static_cast<int>(R * 0.42f), bh = static_cast<int>(R * 0.24f);
  const int bx = static_cast<int>(cx - R * 0.38f), by = static_cast<int>(cy - R * 0.2f - bh * 0.5f);
  canvas_.fillRoundRect(bx, by, bw, bh, t * 2, white);
  canvas_.fillRoundRect(bx + t, by + t, bw - 2 * t, bh - 2 * t, t, bg);
  const int capW = t * 2, capX = bx + bw;
  canvas_.fillRect(capX, by + bh / 3, capW, bh - 2 * (bh / 3), white);
  const bool blinkOn = (platform::millis() / 400) % 2 == 0;
  if (blinkOn) canvas_.fillRect(bx + 2 * t, by + 2 * t, bw / 7, bh - 4 * t, fx::hsv565(0.0f, 0.9f, 1.0f));
  // The plug, two prongs pointing at the cap, sliding in and out a little.
  const float pull = 0.5f + 0.5f * std::sin(platform::millis() * 0.006f);
  const int prong = static_cast<int>(R * 0.06f);
  const int px = capX + capW + static_cast<int>(R * (0.03f + 0.05f * pull)) + prong;
  const int pw = static_cast<int>(R * 0.12f), ph = static_cast<int>(R * 0.15f);
  const int mid = by + bh / 2, py = mid - ph / 2;
  const uint16_t green = fx::hsv565(0.33f, 0.7f, 0.9f);
  canvas_.fillRect(px - prong, mid - ph / 4 - t / 2, prong, t, white);
  canvas_.fillRect(px - prong, mid + ph / 4 - t / 2, prong, t, white);
  canvas_.fillRoundRect(px, py, pw, ph, t, green);
  const int cordEnd = static_cast<int>(cx + R * 0.52f);
  if (cordEnd > px + pw) canvas_.fillRect(px + pw, mid - t / 2, cordEnd - px - pw, t, green);
  canvas_.setTextDatum(middle_center);
  canvas_.setTextColor(TFT_WHITE);
  canvas_.setFont(&fonts::FreeSansBold12pt7b);
  canvas_.drawString("Charge me!", static_cast<int>(cx), static_cast<int>(cy + R * 0.12f));
  canvas_.setFont(&fonts::FreeSans9pt7b);
  canvas_.setTextColor(fx::hsv565(0.0f, 0.2f, 0.8f));
  canvas_.drawString("Going to sleep", static_cast<int>(cx), static_cast<int>(cy + R * 0.29f));
  canvas_.drawString("to keep the time", static_cast<int>(cx), static_cast<int>(cy + R * 0.40f));
}

// The warning: a sleepy moon and "going to sleep", a ring running out.
void App::drawAutoOff() {
  if (autoOffWarn_ <= 0.0f) return;
  const float cx = canvas_.width() * 0.5f, cy = canvas_.height() * 0.5f, R = cx < cy ? cx : cy;
  const float p = autoOffWarn_;
  fastdraw::circle(canvas_, cx, cy, R * 0.62f, fx::hsv565(0.66f, 0.6f, 0.12f));
  constexpr int kDots = 48;
  for (int i = 0; i < kDots; ++i) {
    const float a = -1.5707963f + 6.2831853f * i / kDots;
    const bool left = static_cast<float>(i) / kDots >= p;
    fastdraw::circle(canvas_, cx + std::cos(a) * R * 0.52f, cy + std::sin(a) * R * 0.52f, left ? R * 0.03f : R * 0.015f,
                     left ? fx::hsv565(0.14f, 0.5f, 1.0f) : fx::hsv565(0.66f, 0.3f, 0.35f));
  }
  const float mr = R * 0.2f, my = cy - R * 0.12f;
  fastdraw::circle(canvas_, cx, my, mr, fx::hsv565(0.13f, 0.35f, 1.0f));
  fastdraw::circle(canvas_, cx + mr * 0.55f, my - mr * 0.35f, mr * 0.85f, fx::hsv565(0.66f, 0.6f, 0.12f));
  canvas_.setTextDatum(middle_center);
  canvas_.setTextColor(TFT_WHITE);
  canvas_.setFont(&fonts::FreeSansBold12pt7b);
  canvas_.drawString("Zzz", static_cast<int>(cx + R * 0.16f), static_cast<int>(my - R * 0.12f));
  canvas_.setFont(&fonts::FreeSans12pt7b);
  canvas_.drawString("Going to sleep", static_cast<int>(cx), static_cast<int>(cy + R * 0.2f));
  canvas_.setFont(&fonts::FreeSans9pt7b);
  canvas_.setTextColor(fx::hsv565(0.6f, 0.2f, 0.8f));
  canvas_.drawString("tap to stay awake", static_cast<int>(cx), static_cast<int>(cy + R * 0.34f));
}

// Update 27: a sideways swipe on the Clock's pages: +1 to the next (finger
// moved left), -1 to the one before, 2 for a tap, 0 for none. Read when the
// finger lifts; a swipe is never also a tap.
int App::clockSwipe(const TouchInfo& touch) {
  int result = 0;
  // A finger already down when the page opened (the tap that chose it in
  // the menu) counts for nothing until it lifts.
  if (!touch.down) swipeArmed_ = true;
  if (!swipeArmed_) {
    swipeDown_ = false;
    return 0;
  }
  if (touch.down && !swipeDown_) {
    swipeDown_ = true;
    swipeX0_ = swipeX1_ = touch.x, swipeY0_ = swipeY1_ = touch.y;
    swipedOff_ = false;
  } else if (touch.down) {
    swipeX1_ = touch.x, swipeY1_ = touch.y;
    const float dx = swipeX1_ - swipeX0_, dy = swipeY1_ - swipeY0_;
    if (std::fabs(dx) > 40.0f || std::fabs(dy) > 40.0f) swipedOff_ = true;  // too far for a tap
  } else if (swipeDown_) {
    swipeDown_ = false;
    const float dx = swipeX1_ - swipeX0_, dy = swipeY1_ - swipeY0_;
    if (std::fabs(dx) > 80.0f && std::fabs(dx) > 2.0f * std::fabs(dy)) {
      result = dx < 0 ? 1 : -1;
    } else if (!swipedOff_) {
      result = 2;
    }
    swipeX1_ = swipeX0_, swipeY1_ = swipeY0_;
  }
  return result;
}

// Update 27: which of the Clock's pages this is, as dots along the bottom.
void App::drawClockDots() {
  if (screen_ != Screen::Pattern || category_ != kClockCategory) return;
  const std::vector<size_t>& apps = allCategories()[kClockCategory].apps;
  const float cx = canvas_.width() * 0.5f, R = canvas_.width() * 0.5f, y = canvas_.height() * 0.5f + R * 0.94f;
  const int n = static_cast<int>(apps.size());
  for (int i = 0; i < n; ++i) {
    const bool here = apps[i] == index_;
    fastdraw::circle(canvas_, cx + (i - (n - 1) * 0.5f) * R * 0.075f, y, here ? R * 0.022f : R * 0.012f,
                     here ? fx::hsv565(0.12f, 0.6f, 1.0f) : fx::hsv565(0.6f, 0.15f, 0.5f));
  }
}

void App::drawNewYear() {
  const PartyInfo& info = party_.info();
  if (info.silent || pattern_ == allPatterns()[kNewYearApp]) return;
  // A beat of its own (124 a minute), since the pattern showing may not listen.
  const float t = platform::millis() * 0.001f;
  const float pulse = std::exp(-std::fmod(t, 60.0f / 124.0f) / 0.12f);
  if (info.newYearCount > 0) {
    newyear::drawFinalCount(canvas_, info.newYearCount, info.newYearFrac, info.newYearYear, pulse);
  } else if (info.newYearCheer > 0.0f) {
    newyear::drawCheer(canvas_, info.newYearSince, info.newYearYear, pulse);
  }
}

void App::drawSwarmCue() {
  const PartyInfo& info = party_.info();
  if (info.cue == 0) return;
  const fx::Cue cue = static_cast<fx::Cue>(info.cue);
  // The Santa Rampage's grown-up cues are never shown on a Kids Puck.
  if (info.cue > fx::kBasicCueCount) return;
  const fx::CueLook look = fx::cueLook(cue, info.cueAge, info.cueRank, info.cueSize);
  const float cx = canvas_.width() * 0.5f, cy = canvas_.height() * 0.5f;
  const float R = cx < cy ? cx : cy;
  float hue = 0.83f, sat = 0.2f;
  if (cue == fx::Cue::Colour) hue = info.cueHue / 255.0f, sat = 0.9f;
  if (cue == fx::Cue::Wave) hue = 0.55f, sat = 0.45f;
  if (cue == fx::Cue::Lighters) hue = 0.07f, sat = 0.8f;
  if (cue == fx::Cue::Bees) hue = 0.13f, sat = 0.9f;
  if (cue == fx::Cue::Colour) {
    if (look.flash > 0.02f) {
      const float breathe = 0.85f + 0.15f * std::sin(info.cueAge * 6.0f);
      canvas_.fillScreen(os::hsv(hue, sat, 0.9f * look.flash * breathe));
    }
  } else if (look.flash > 0.02f) {
    canvas_.fillCircle(static_cast<int>(cx), static_cast<int>(cy),
                       static_cast<int>(R * (0.35f + 0.75f * std::sqrt(look.flash))),
                       os::hsv(hue, sat, look.flash));
  }
  if (look.count > 0) {
    canvas_.fillCircle(static_cast<int>(cx), static_cast<int>(cy), static_cast<int>(R * 0.42f), TFT_BLACK);
    char digit[12];
    std::snprintf(digit, sizeof(digit), "%d", look.count);
    canvas_.setFont(&fonts::FreeSansBold24pt7b);
    canvas_.setTextSize(2.6f);
    canvas_.setTextDatum(textdatum_t::middle_center);
    canvas_.setTextColor(TFT_WHITE);
    canvas_.drawString(digit, static_cast<int>(cx), static_cast<int>(cy));
    canvas_.setTextSize(1);
  }
  if (info.cueAge < 1.6f || look.count > 0) {
    char line[40];
    std::snprintf(line, sizeof(line), "%s: %s", info.cueFrom, fx::cueName(cue));
    os::pill(canvas_, cx, cy - R * 0.74f, R * 1.0f, R * 0.17f, os::hsv(0.13f, 0.8f, 0.3f), TFT_WHITE, line,
             &fonts::FreeSansBold9pt7b);
  }
}

#endif

void App::update() {
  if (!ready_ || pattern_ == nullptr) {
    platform::delay(50);
    return;
  }

  const uint32_t now = platform::millis();
  const uint32_t workAt = platform::micros();  // update 26: fx/slow.h
  const float dt = (now - lastFrameMs_) * 0.001f;
  lastFrameMs_ = now;
  // Update 29: the watch log. A frame that took long, and every 20 s that
  // all is well with the free fast memory (a leak shows as it falling).
  if (dt > 0.5f && frame_ > 0) platform::trail("long frame %u ms", static_cast<unsigned>(dt * 1000.0f));
  if (now - lastTrailOkMs_ >= 20000) {
    lastTrailOkMs_ = now;
    platform::trail("ok, %d KB fast free", platform::freeInternalKB());
  }

  const platform::Input input = platform::pollInput();
  buzz::service();
  sound::service();  // update 26: plays sounds made on the other core

  // The start counts as good once the watch has run a while: clear the note.
  if (!startGood_) {
    runningFor_ += dt;
    if (runningFor_ >= kGoodAfter && screen_ != Screen::Welcome) {
#ifndef TOTEM_VISUALIZERS_ONLY
      platform::saveSetting(kBootStepKey, kBootDone);
#endif
      startGood_ = true;
      platform::logf("start went well");
    }
  }
  if (screen_ == Screen::Welcome) {
    runWelcome(dt, input);
    os::drawWelcome(canvas_, welcomeFor_,
#ifdef TOTEM_VISUALIZERS_ONLY
                    "Light shows - " PARTY_PUCK_UPDATE_TEXT,
#else
                    PARTY_PUCK_UPDATE_TEXT,
#endif
                    welcomeLines_, welcomeCount_);
    platform::present(canvas_);
    ++frame_;
    const uint32_t spent = platform::millis() - now;
    platform::delay(spent < kFrameIntervalMs ? kFrameIntervalMs - spent : 1);
    return;
  }
  fx::ButtonEvent a = buttonA_.update(dt, input.buttonA);
  fx::ButtonEvent b = buttonB_.update(dt, input.buttonB);
  // Update 6: one press stays one press when the chip loses the finger for a
  // moment (it does near the bottom edge), a wobble isn't a drag, and the
  // grown-ups' Touch check correction moves the point where it belongs.
  touchSmooth_.update(dt, input.touching, input.touchX, input.touchY);
  TouchInfo touch = {touchSmooth_.down(), touchSmooth_.x(), touchSmooth_.y()};
  fx::touchCalApply(touchfix::current(), canvas_.width(), &touch.x, &touch.y);
  int captured = 0;  // a press handed to an app that takes them: 1 for B, -1 for A

#ifndef TOTEM_VISUALIZERS_ONLY
  // Both buttons held together: turning off (update 13; no help button since
  // update 14). Neither counts on its own until both are let go.
  // Update 15: a hold only counts once both have been let go since start,
  // so the hold that woke the watch can't turn it straight off again.
  if (!input.buttonA && !input.buttonB) bothUpSinceStart_ = true;
  if (input.buttonA && input.buttonB && bothUpSinceStart_ && platform::millis() > kNoOffBeforeMs) {
    buttonA_.reset();
    buttonB_.reset();
    a = b = fx::ButtonEvent::None;
    bothFor_ += dt;
    if (bothFor_ >= kOffHold && !offHeld_) {
      offHeld_ = true;
      platform::trail("both buttons: off when let go");
      buzz::play(fx::Buzz::Long);
      platform::logf("both buttons held: turning off when let go");
    }
  } else {
    bothFor_ = 0.0f;
    if (offHeld_ && !input.buttonA && !input.buttonB) offNow_ = true;
  }

  // The secret code, pressed on the Clock or in the menus.
  if ((screen_ == Screen::Menu || index_ == kClockApp) && screen_ != Screen::Brightness &&
      (a == fx::ButtonEvent::Click || b == fx::ButtonEvent::Click)) {
    const size_t n = std::strlen(presses_);
    if (n + 1 >= sizeof(presses_)) std::memmove(presses_, presses_ + 1, n);
    const size_t at = std::strlen(presses_);
    presses_[at] = a == fx::ButtonEvent::Click ? 'A' : 'B';
    presses_[at + 1] = '\0';
    // Update 6: off on the Kids Puck, with the Banana show (the owner: "a bit too much").
    if (false && party_.info().easterEggs && fx::secretCode(presses_)) {
      presses_[0] = '\0';
      category_ = -1;
      selectPattern(kMegaBanana, true);
      a = b = fx::ButtonEvent::None;
    }
  }

  // Lost: the screen says who to return it to, and any button means found.
  // Locked, the presses go toward the owner's unlock code instead.
  if (party_.info().lostMode) {
    if (screen_ == Screen::Brightness) closeBrightness();
    if (screen_ == Screen::NameEdit) closeNameEditor(false);
    if (party_.info().locked) {
      if (a == fx::ButtonEvent::Click) party_.lockPress('A');
      if (b == fx::ButtonEvent::Click) party_.lockPress('B');
    } else if (a != fx::ButtonEvent::None || b != fx::ButtonEvent::None) {
      party_.found();
    }
    a = b = fx::ButtonEvent::None;
  }
#endif

  switch (screen_) {
    case Screen::Welcome:  // handled before this point
      break;
    case Screen::Brightness: {
      // Here touch and short presses set the level, and the panel follows.
      // B, the upper button, is brighter and A is dimmer.
      const int step = (b == fx::ButtonEvent::Click ? 1 : 0) - (a == fx::ButtonEvent::Click ? 1 : 0);
      const bool done = brightness_.update(touch, step);
      applyBrightness(brightness_.percent());
      if (done || b == fx::ButtonEvent::Hold) closeBrightness();
      break;
    }
    case Screen::NameEdit:
      // Here touch types. A press of A cancels and a press of B saves, whether
      // short or long.
      nameEdit_.update(dt, touch);
      if (a != fx::ButtonEvent::None) {
        closeNameEditor(false);
      } else if (b != fx::ButtonEvent::None) {
        closeNameEditor(true);
      }
      break;
#ifndef TOTEM_VISUALIZERS_ONLY
    case Screen::Menu: {
      if (party_.info().lostMode) break;
      if (menuKind_ == kGate) {
        // The grown-ups' code: right opens their pages, A goes back.
        const int code = codePad_.update(dt, touch);
        if (code == 1) {
          settingsPage_ = kPgGrown;  // update 36
          openMenu(kSettings, 0);
        } else if (a != fx::ButtonEvent::None) {
          menuBack();
        }
        break;
      }
      // Update 36 (the owner: the double press "doesnt work everywhere ...
      // in pets and settings"): in menus too, a second press of A soon after
      // the first goes back a level, like holding it; one press alone is
      // still up a row.
      int aStep = 0;
      if (a == fx::ButtonEvent::Click) {
        if (aPending_ > 0.0f) {
          aPending_ = 0.0f;
          menuBack();
          break;
        }
        aPending_ = kDoubleWindow;
      } else if (aPending_ > 0.0f && !input.buttonA) {  // update 41: not while a second press is still down
        aPending_ -= dt;
        if (aPending_ <= 0.0f) {
          aPending_ = 0.0f;
          aStep = -1;
        }
      }
      const int moved = (b == fx::ButtonEvent::Click ? 1 : 0) + aStep;
      const int picked = menuKind_ == kHome ? home_.update(dt, touch, moved, b == fx::ButtonEvent::Hold)
                                            : menu_.update(dt, touch, moved, b == fx::ButtonEvent::Hold);
      if (a == fx::ButtonEvent::Hold) {
        aPending_ = 0.0f;
        menuBack();
      } else if (picked >= 0) {
        menuPicked(picked);
      }
      break;
    }
#else
    case Screen::Menu:
      break;
#endif
    case Screen::Pattern: {
      const bool nameTapped = pattern_->usesName() && nameTap_.update(dt, touch.down);
#ifndef TOTEM_VISUALIZERS_ONLY
      // An app typing or counting takes the presses itself; holding B is
      // still brightness.
      if (pattern_->capturesButtons() && b != fx::ButtonEvent::Hold && a != fx::ButtonEvent::Hold) {  // update 41: hold A goes home here too
        captured = b == fx::ButtonEvent::Click ? 1 : (a != fx::ButtonEvent::None ? -1 : 0);
        break;
      }
      // The secret: any press goes back to the Clock.
      if (index_ == kMegaBanana && b != fx::ButtonEvent::Hold &&
          (a != fx::ButtonEvent::None || b != fx::ButtonEvent::None)) {
        selectPattern(kClockApp, true);
        break;
      }
      // Update 27: the Clock's pages (face, digital, calendar, Timers,
      // Stopwatch) are a group of their own, whichever way they were opened.
      const bool clockPage = categoryOf(index_) == kClockCategory;
      if (clockPage && category_ < 0) category_ = kClockCategory;
      // A swipe sideways on them turns the page (the owner: "a digital clock
      // section you could scroll to"). On the three faces a tap (counted as
      // the finger lifts, so it can't be the start of a swipe) opens home.
      const bool faceTap = index_ == kClockApp || index_ == kDigitalClockApp || index_ == kCalendarApp;
      bool clockTapped = false;
      if (category_ == kClockCategory) {
        const int swipe = clockSwipe(touch);
        if (swipe == 1 || swipe == -1) {
          stepApp(swipe);
          break;
        }
        clockTapped = faceTap && swipe == 2;
      }
      // The rest screen: a tap, as it lands.
      if (index_ == kRestApp) clockTapped = clockTap_.update(dt, touch.down);
      // Holding A on the Clock: the Flashlight, in a hurry.
      if (index_ == kClockApp && a == fx::ButtonEvent::Hold && party_.info().flashlightKey) {
        category_ = -1;
        selectPattern(kFlashlightApp, true);
        break;
      }
      // Resting, a tap is the flashlight when that still works (it says so).
      if (index_ == kRestApp && clockTapped && appAllowed(kFlashlightApp)) {
        category_ = -1;
        selectPattern(kFlashlightApp, true);
        break;
      }
      if (index_ == kRestApp && b != fx::ButtonEvent::Hold &&
          (clockTapped || a != fx::ButtonEvent::None || b == fx::ButtonEvent::Click)) {
        showHome();
        break;
      }
      if (clockTapped) {
        showHome();
        break;
      }
      // Update 27 (the owner: "single click a or b to scroll left or right
      // and double click a (yellow) OR hold to go back to home"): holding A
      // goes home; one press of A waits a moment for a second, which also
      // goes home, else it's the one before. B is the next one at once.
      if (a == fx::ButtonEvent::Hold) {
        aPending_ = 0.0f;
        showHome();
        break;
      }
      if (a == fx::ButtonEvent::Click) {
        if (aPending_ > 0.0f) {
          aPending_ = 0.0f;
          showHome();
          break;
        }
        aPending_ = kDoubleWindow;
        a = fx::ButtonEvent::None;
      } else if (aPending_ > 0.0f && !input.buttonA) {  // update 41: not while a second press is still down
        aPending_ -= dt;
        if (aPending_ <= 0.0f) {
          aPending_ = 0.0f;
          a = fx::ButtonEvent::Click;  // just the one: the one before
        }
      }
#endif
      if (b == fx::ButtonEvent::Hold) {
        showBrightness();
      } else if (b == fx::ButtonEvent::Click) {
        // Only the buttons switch patterns. Touch always goes to the pattern
        // that is showing, so touching the screen to see whether a pattern
        // reacts never changes it.
        stepApp(1);
      } else if (a == fx::ButtonEvent::Click) {
        stepApp(-1);
      } else if (nameTapped) {
        showNameEditor();
      } else if (pattern_ == allPatterns()[kDustyApp] && DustyPattern::wantsSheep()) {
        selectPattern(kSleepySheepApp, true);  // update 27: the routine ends counting sheep
      } else if (index_ == kDustyApp && DustyPattern::wantsName()) {
        showPetNameEditor();  // update 13: just hatched, or Settings, Pet name
      }
      break;
    }
  }

  if (listening_ && screen_ == Screen::Pattern) hear();
  runParty(dt);
#ifndef TOTEM_VISUALIZERS_ONLY
  runAutoOff(dt, input.touching || input.buttonA || input.buttonB);
  runLowBattery(dt);
  runPower();
  const bool lost = party_.info().lostMode;
  if (lost && !wasLost_) allPatterns()[kLostApp]->begin(canvas_.width(), canvas_.height());
  wasLost_ = lost;
#endif

  switch (screen_) {
    case Screen::Welcome:
      break;
    case Screen::Brightness:
      brightness_.render(canvas_);
      break;
    case Screen::NameEdit:
      nameEdit_.render(canvas_);
      break;
    case Screen::Menu:
#ifndef TOTEM_VISUALIZERS_ONLY
      if (lost) {
        const FrameInfo info = {now - startMs_, dt, frame_, touch, audio_, name_, gravity_, &party_.info()};
        allPatterns()[kLostApp]->render(canvas_, info);
      } else {
        const FrameInfo info = {now - startMs_, dt, frame_, touch, audio_, name_, gravity_, &party_.info()};
        if (menuKind_ == kGate) {
          codePad_.render(canvas_, os::themeFor(party_.info().lightTheme));
        } else if (menuKind_ == kHome) {
          drawBackdrop(info);
          home_.render(canvas_, os::themeFor(party_.info()), party_.info());
        } else {
          drawBackdrop(info);
          menu_.render(canvas_, os::themeFor(party_.info()), party_.info());
        }
      }
      party_.drawAlerts(canvas_);
#endif
      break;
    case Screen::Pattern: {
      // Upright and still for a pattern that does not use motion.
      const fx::Vec3 gravity = pattern_->usesMotion() ? gravity_ : fx::Vec3{0.0f, 1.0f, 0.0f};

#ifdef TOTEM_VISUALIZERS_ONLY
      (void)captured;  // no app takes the buttons in this build
      const FrameInfo info = {now - startMs_, dt, frame_, touch, audio_, name_, gravity, nullptr};
      pattern_->render(canvas_, info);
      if (micMissing_) drawNoMicrophone();
#else
      FrameInfo info = {now - startMs_, dt, frame_, touch, audio_, name_, gravity, &party_.info()};
      info.button = captured;
      if (lost) {
        allPatterns()[kLostApp]->render(canvas_, info);
      } else {
        const uint32_t drawAt = platform::micros();
        // Update 38: the clock's own pages too (they leave the picture to App;
        // without it they drew over the last frame, the owner's mixed-up text).
        if (index_ == kClockApp || index_ == kDigitalClockApp || index_ == kCalendarApp) drawBackdrop(info);
        pattern_->render(canvas_, info);
        fx::noteSlow(fx::Slow::Draw, (platform::micros() - drawAt) / 1000);
        platform::benchFrame(index_, platform::micros() - drawAt + beginUs_);
        beginUs_ = 0;
        if (micMissing_) drawNoMicrophone();
      }
      party_.afterFrame();
      drawHotDogRain(now);
      if (!lost) drawSwarmCue();
      if (!lost) drawNewYear();
      party_.drawAlerts(canvas_);
#endif
      break;
    }
  }
#ifndef TOTEM_VISUALIZERS_ONLY
  drawClockDots();
  drawAutoOff();
  drawLowBattery();
  drawTurningOff();
#endif
  platform::present(canvas_);
  fx::noteSlow(fx::Slow::Frame, (platform::micros() - workAt) / 1000);
  ++frame_;
#ifndef TOTEM_VISUALIZERS_ONLY
  if (offNow_) {
    offNow_ = offHeld_ = false;
    platform::logf("turning off");
    platform::trail("turning off (buttons)");
    platform::saveSetting(kOffByKey, 1);
    platform::powerOff();
  }
  if (lowBattNow_) {
    lowBattNow_ = false;
    lowBatt_.reset();
    platform::logf("turning off: battery low");
    platform::trail("off: battery %d%% %dmV", party_.info().battery, platform::batteryMilliVolts());
    platform::saveSetting(kOffByKey, 4);
    platform::powerOff();
  }
  if (autoOffNow_) {
    autoOffNow_ = false;
    autoOff_.reset();
    platform::logf("turning off: nothing happened for a while");
    platform::saveSetting(kOffByKey, 3);
    platform::powerOff();
  }
#endif

  // Update 19: calm screens draw fewer frames while nobody is touching the
  // watch, to save battery. A touch or a button brings back full speed at
  // once, and it stays a second after, so drags and presses feel the same.
  uint32_t interval = kFrameIntervalMs;
  if (input.touching || input.buttonA || input.buttonB) {
    stillFor_ = 0.0f;
  } else {
    stillFor_ += dt;
  }
  if (stillFor_ > 1.0f) {
    if (screen_ == Screen::Pattern) {
      interval = pattern_->calmFrameMs();
    } else if (screen_ == Screen::Menu) {
      interval = kCalmFrameMs;
    }
  }
  const uint32_t spent = platform::millis() - now;
  logSpeed(now, spent);
  platform::delay(spent < interval ? interval - spent : 1);
}

// Every 5 seconds, the serial log (the Chrome loader's "Logs & Console")
// gets how smooth the show is: frames a second, the slowest frame, and the
// memory left. Added in update 31 so a stutter can be pinned on a show.
void App::logSpeed(uint32_t now, uint32_t spent) {
  ++speedFrames_;
  if (spent > speedWorst_) speedWorst_ = spent;
  const uint32_t span = now - speedFrom_;
  if (span < 5000) return;
  platform::logf("speed: %s %.1f fps, slowest frame %u ms, %d KB fast free",
                 pattern_ != nullptr ? pattern_->name() : "-", speedFrames_ * 1000.0f / span,
                 static_cast<unsigned>(speedWorst_), platform::freeInternalKB());
  speedFrom_ = now;
  speedFrames_ = 0;
  speedWorst_ = 0;
}
