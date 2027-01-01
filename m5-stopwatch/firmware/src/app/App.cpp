#include "app/App.h"

#include "app/TouchFix.h"
#include "patterns/DustyPattern.h"

#include "fx/battrun.h"
#include "fx/beat.h"

#include <cstdarg>

#include "app/Version.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <new>

#include "fx/sky.h"
#include "fx/swarm.h"
#include "os/AppKit.h"
#include "os/Theme.h"
#include "patterns/registry.h"
#include "patterns/WatchLogPattern.h"
#include "app/Buzz.h"
#include "fx/slow.h"
#include "patterns/rampage/RampageCues.h"
#include "patterns/newyear/NewYearDraw.h"
#include "platform/Platform.h"
#include "patterns/fastdraw.h"

namespace {
constexpr uint32_t kFrameIntervalMs = 16;  // cap at roughly 60 fps
constexpr uint32_t kCalmFrameIntervalMs = 33;  // update 69: calm screens, about 30 fps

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
// The menu groups hidden from home, one bit each. Update 52 regrouped the
// menus, so the bits start afresh under new names (everything shown).
#if defined(TOTEM_MOLLY)
constexpr char kHiddenKey[] = "hideCatsM5";  // update 71: Games group
#elif defined(TOTEM_TAP)
constexpr char kHiddenKey[] = "hideCatsT4";  // update 71: Games group
#else
constexpr char kHiddenKey[] = "hideCats8";  // update 71: Games group
#endif

// Holding A and B together this long asks the crew for help, or cancels it.
constexpr float kHelpHold = 2.0f;
// Update 61 (from the Kids Puck): held this long, both top buttons put the
// watch to sleep when let go (Settings, Battery and power, "Top buttons
// sleep"); then a help hold counts when they are let go before this.
constexpr float kOffHold = 4.0f;
constexpr float kOffShowAfter = 0.6f;     // the hold's ring shows after this
constexpr uint32_t kNoOffBeforeMs = 15000;  // never in the first 15 s

// The battery saver dims to this below kLowBattery percent.
constexpr int kSaverBrightness = 30;
constexpr int kFastChargeBrightness = 40;  // the most while fast charging (update 58)
constexpr int kLowBattery = 20;

// The menu's lists. kSettings shows page settingsPage_ of kPages.
enum MenuKind { kHome, kCategoryMenu, kSettings, kShowMenu, kFolderMenu };
// Update 60 (from the Kids Puck's update 28): Settings grouped by topic,
// each page holding its own switches, in place of one long Features page
// that had filled up (24 rows in Molly's edition). The saved keys,
// defaults and phone commands are unchanged; only where each row shows.
enum SettingItem {
  kItBrightness,
  // Screen
  kItTheme, kItBackdrop, kItPalette, kItClock, kItName, kItStart, kItShowMenu,
  // Sound and beat
  kItSensitivity, kItDeepBass, kItKeepTime, kItPetSounds, kItBell, kItEars, kItBuzz,
  // Crew
  kItSilent, kItSync, kItCrewAlerts, kItSwarm, kItFollow, kItDj, kItRampage, kItNewYear, kItNyOpen,
  // Safety
  kItHelp, kItFall, kItLost, kItLock, kItAuto, kItWater,
  // Battery and power
  kItPartyNight, kItBattery, kItSaver, kItLowOff, kItCalm, kItFast, kItPort, kItTopOff, kItTurnOff,
  // Connections
  kItBluetooth, kItWifi,
  // Gizmoth
  kItPetStage, kItPetFill, kItPetEgg,
  // Extras
  kItEggs, kItTorch, kItMistletoe, kItSpicy,
  // System checks
  kItTouch, kItWatchLog, kItSpeed, kItVersion, kItAbout,
  kItEnd,   // ends a page's list
  kItPage,  // + a page number: a row that opens that page
};
enum SettingPage {
  kPgTop, kPgScreen, kPgSound, kPgCrew, kPgSafety, kPgPower, kPgConnect, kPgPet, kPgExtras, kPgChecks, kPageCount
};
constexpr int kMaxPageRows = 16;
struct SettingsPage {
  const char* title;
  const char* about;  // its row's second line on the top page
  float hue;
  int items[kMaxPageRows];  // ends with kItEnd
};
constexpr SettingsPage kPages[kPageCount] = {
    {"Settings", "", 0.0f,
     {kItBrightness, kItPage + kPgScreen, kItPage + kPgSound, kItPage + kPgCrew, kItPage + kPgSafety,
      kItPage + kPgPower, kItPage + kPgConnect, kItPage + kPgPet, kItPage + kPgExtras, kItPage + kPgChecks, kItEnd}},
    {"Screen", "Theme, background, clock, menu", 0.70f,
     {kItTheme, kItBackdrop,
#ifdef TOTEM_MOLLY
      kItPalette,
#endif
      kItClock, kItName, kItStart, kItShowMenu, kItEnd}},
    {"Sound and beat", "Beat, pet sounds, ears, buzz", 0.92f,
     {kItSensitivity, kItDeepBass, kItKeepTime, kItPetSounds,
#ifdef TOTEM_MOLLY
      kItBell,
#endif
      kItEars, kItBuzz, kItEnd}},
    {"Crew", "Party night, silent, sync, cues", 0.45f,
     {kItPartyNight, kItSilent, kItSync, kItCrewAlerts, kItSwarm, kItFollow, kItDj, kItRampage, kItNewYear, kItNyOpen,
      kItEnd}},
    {"Safety", "Help, falls, lost, lock, water", 0.02f,
     {kItHelp, kItFall, kItLost, kItLock, kItAuto, kItWater, kItEnd}},
    {"Battery and power", "Saver, off at 3%, fast charge, sleep", 0.33f,
     {kItBattery, kItSaver, kItLowOff, kItCalm, kItFast, kItPort, kItTopOff, kItTurnOff, kItEnd}},
    {"Connections", "Bluetooth, Wi-Fi", 0.60f, {kItBluetooth, kItWifi, kItEnd}},
    {"Gizmoth", "Its stage, fill up, a new egg", 0.82f, {kItPetStage, kItPetFill, kItPetEgg, kItEnd}},
    {"Extras", "Surprises, flashlight, dares", 0.16f,
     {kItEggs, kItTorch, kItMistletoe, kItSpicy, kItEnd}},
    {"System checks", "Version, log, speed, battery, touch", 0.50f,
     {kItVersion, kItWatchLog, kItSpeed, kItBattery, kItTouch, kItAbout, kItEnd}},
};
// How many rows page `page` has.
constexpr int pageRows(int page) {
  int n = 0;
  while (n < kMaxPageRows && kPages[page].items[n] != kItEnd) ++n;
  return n;
}
constexpr bool pagesFit() {
  for (int p = 0; p < kPageCount; ++p) {
    if (pageRows(p) >= kMaxPageRows || pageRows(p) > MenuScreen::kMaxItems) return false;
  }
  return true;
}
static_assert(pagesFit(), "A Settings page has more rows than a menu can show");
// The row of page `page` that shows `item`, or 0.
int rowOf(int page, int item) {
  for (int r = 0; r < pageRows(page); ++r) {
    if (kPages[page].items[r] == item) return r;
  }
  return 0;
}
// The page that holds `item`, for going back to it.
int pageOf(int item) {
  for (int p = 0; p < kPageCount; ++p) {
    for (int r = 0; r < pageRows(p); ++r) {
      if (kPages[p].items[r] == item) return p;
    }
  }
  return kPgTop;
}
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
  // Update 67 (the owner): start on the last app used, unless Settings,
  // Screen, Start with says the Clock. Not after a crash, a freeze or a
  // start that stopped part way: then the Clock, so a show that crashed
  // can't crash it again at every start.
  startLast_ = platform::loadSetting(kStartLastKey, 1) != 0;
  hiddenCats_ = platform::loadSetting(kHiddenKey, 0);
  rebuildAllShown();
  const int last = platform::loadSetting(kLastAppKey, static_cast<int>(kClockApp));
  lastSaved_ = last;
  const char* why = platform::resetReason();
  const bool troubled = std::strcmp(why, "crash") == 0 || std::strncmp(why, "froze", 5) == 0 ||
                        platform::loadSetting("bootStep", 0) != 0;  // kBootStepKey, below
  selectPattern(startLast_ && !troubled && last >= 0 && static_cast<size_t>(last) < allPatterns().size()
                    ? static_cast<size_t>(last) : kClockApp);
#endif
  platform::logf("ready: %dx%d, %u patterns", w, h, static_cast<unsigned>(allPatterns().size()));
  beginWelcome();
  return true;
}

// ------------------------------------------------------------- welcome ---

namespace {
constexpr const char* kBootStepKey = "bootStep";
// Update 61: how the watch was last turned off, shown on the next welcome:
// 1 both top buttons, 2 Settings, Turn off.
[[maybe_unused]] constexpr const char* kOffByKey = "offBy";  // 1 top buttons, 2 Settings, 4 low battery (update 70)
[[maybe_unused]] constexpr const char* kLowOffKey = "lowOff";  // update 70: off at 3%, on by default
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
  // Update 61 (from the Kids Puck): always say why it last restarted,
  // orange when that was trouble, and how it was turned off last time.
  addWelcomeLine(trouble ? warnOrange() : grey(), "Last restart: %s", reason);
  platform::trail("start: %s", reason);
#ifndef TOTEM_VISUALIZERS_ONLY
  // Update 65 (from the Kids Puck's update 29): after a crash or a freeze,
  // keep what led to it (the trail of the run before, and the crash area's
  // summary) for the Watch log and the phone page. Only the newest is kept.
  const char* dump = platform::crashDump();
  if (trouble || dump[0] != '\0') {
    constexpr size_t kLogSize = 2300;
    static char* log = static_cast<char*>(platform::allocLarge(kLogSize, 1));  // PSRAM, once
    const int crashes = platform::loadSetting("crashes", 0) + 1;
    platform::saveSetting("crashes", crashes);
    if (log != nullptr) {
      std::snprintf(log, kLogSize, "ver=%s|why=%s|crashes so far=%d|dump=%s|before it:;%s", PARTY_PUCK_UPDATE_TEXT,
                    reason, crashes, dump[0] != '\0' ? dump : "none", platform::lastTrail());
      platform::saveText(WatchLogPattern::kCrashKey, log);
    }
    addWelcomeLine(warnOrange(), "Saved: Settings, System checks, " PUCK_CAP " log");
  }
  const int offBy = platform::loadSetting(kOffByKey, 0);
  if (offBy != 0) {
    addWelcomeLine(grey(), "Last time: turned off by %s",
                   offBy == 1   ? "both top buttons"
                   : offBy == 4 ? "itself (battery low, to keep the time)"
                                : "Settings");
    platform::saveSetting(kOffByKey, 0);
  }
  lowBattOn_ = platform::loadSetting(kLowOffKey, 1) != 0;
  const int last = platform::loadSetting(kBootStepKey, kBootDone);
  if (last != kBootDone) {
    safeStart_ = true;
    addWelcomeLine(warnOrange(), "Last start stopped at %s", bootStepName(last));
    addWelcomeLine(warnOrange(), "Safe start: radios off this time");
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

  index_ = index % patterns.size();
  pattern_ = patterns[index_];
  platform::trail("open %u%s", static_cast<unsigned>(index_), byHand ? "" : " (auto)");  // update 65
#ifndef TOTEM_VISUALIZERS_ONLY
  // Opened from elsewhere (the phone, the crew): its own category.
  bool inCategory = false;
  if (category_ >= 0) {
    for (size_t app : appsOf(category_)) inCategory = inCategory || app == index_;
  }
  if (!inCategory) category_ = categoryOf(index_);
  if (screen_ == Screen::Menu) screen_ = Screen::Pattern;
  clockTap_.reset();
  // Remembered for Start with (update 67: only when it changes, to spare
  // the flash; Settings' own tools are never started on).
  if (startLast_ && index_ != kTouchCheckApp && index_ != kWatchLogApp && static_cast<int>(index_) != lastSaved_) {
    lastSaved_ = static_cast<int>(index_);
    platform::saveSetting(kLastAppKey, lastSaved_);
  }
#endif
  platform::logf("pattern %u: %s", static_cast<unsigned>(index_), pattern_->name());
#ifndef TOTEM_VISUALIZERS_ONLY
  // Any other show may load its own painting over the background's.
  if (index_ != kClockApp) backdropLoaded_ = -1;
#endif
  setListening(pattern_->usesAudio());
  nameTap_.reset();
  nameHold_ = 0.0f, nameHoldDone_ = true, nameHint_ = 0.0f;  // a finger already down must lift first  // a finger that is down as the pattern changes is not a tap
  pattern_->begin(canvas_.width(), canvas_.height());
#ifndef TOTEM_VISUALIZERS_ONLY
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
    selectPattern(index_ + count + step, true);
    return;
  }
  const std::vector<size_t>& apps = appsOf(category_);
  if (apps.empty()) return;
  size_t at = 0;
  for (size_t i = 0; i < apps.size(); ++i) {
    if (apps[i] == index_) at = i;
  }
  selectPattern(apps[(at + apps.size() + step) % apps.size()], true);
}

void App::openMenu(int kind, int highlight) {
  platform::logf("menu %d, row %d", kind, highlight);
  screen_ = Screen::Menu;
  menuKind_ = kind;
  setListening(false);
  const auto& categories = allCategories();
  if (kind == kHome) {
    // The Clock, the groups and folders not hidden, then Settings, last.
    homeCount_ = 0;
    for (size_t i = 0; i < categories.size(); ++i) {
      if (categories[i].parent < 0 && !hidden(static_cast<int>(i))) homeCats_[homeCount_++] = static_cast<int>(i);
    }
    const int ny = nyRow();
    const int count = homeCount_ + 2 + ny;
    menu_.open(PARTY_PUCK_HOME_TITLE, count, highlight < count ? highlight : count - 1);
    menu_.setItem(0, "Clock", "Time and date", 0.60f);
    if (ny) menu_.setItem(1, "New Year's Eve", "Countdown to midnight", 0.13f);
    for (int r = 0; r < homeCount_; ++r) {
      const Category& c = categories[homeCats_[r]];
      menu_.setItem(r + 1 + ny, c.name, c.blurb, c.hue);
    }
    menu_.setItem(count - 1, "Settings", "Light, sound, features", 0.0f);
  } else if (kind == kFolderMenu) {
    // A folder's groups not hidden (Light Shows: All Light Shows first).
    folderCount_ = 0;
    for (size_t i = 0; i < categories.size(); ++i) {
      if (categories[i].parent == folder_ && !hidden(static_cast<int>(i))) folderCats_[folderCount_++] = static_cast<int>(i);
    }
    menu_.open(categories[folder_].name, folderCount_, highlight);
    for (int r = 0; r < folderCount_; ++r) {
      const Category& c = categories[folderCats_[r]];
      menu_.setItem(r, c.name, c.blurb, c.hue);
    }
  } else if (kind == kCategoryMenu) {
    const Category& c = categories[category_];
    menu_.open(c.name, static_cast<int>(c.apps.size()), highlight);
    for (size_t i = 0; i < c.apps.size(); ++i) {
      const Pattern* p = allPatterns()[c.apps[i]];
      menu_.setItem(static_cast<int>(i), p->name(), "", c.hue + 0.03f * i);
    }
  } else if (kind == kShowMenu) {
    // Every group and folder but All Light Shows, which shows what the rest do.
    showCount_ = 0;
    for (size_t i = 0; i < categories.size(); ++i) {
      if (!categories[i].all) showCats_[showCount_++] = static_cast<int>(i);
    }
    menu_.open("Show in menu", showCount_, highlight);
    fillSettings();
  } else {
    offArmed_ = false;
    eggArmed_ = false;
    menu_.open(kPages[settingsPage_].title, pageRows(settingsPage_), highlight);
    fillSettings();
  }
}

bool App::hidden(int category) const { return (hiddenCats_ >> category) & 1; }

// The home menu's row for a group, or for the folder it is in: 1 + its
// place among those shown, or the first row if it is hidden.
// Update 72: on the 31st and the 1st, New Year sits on home just under the
// Clock, so it's easy to find (the rest of the year it's in Seasonal).
int App::nyRow() const { return party_.info().newYearDays ? 1 : 0; }

int App::homeRowOf(int category) const {
  if (category >= 0 && allCategories()[category].parent >= 0) category = allCategories()[category].parent;
  int r = nyRow();
  const auto& categories = allCategories();
  for (size_t i = 0; i < categories.size(); ++i) {
    if (categories[i].parent >= 0 || hidden(static_cast<int>(i))) continue;
    ++r;
    if (static_cast<int>(i) == category) return r;
  }
  return 1;
}

// The row a group has in its folder's menu.
int App::folderRowOf(int category) const {
  const auto& categories = allCategories();
  if (category < 0) return 0;
  int r = 0;
  for (size_t i = 0; i < categories.size(); ++i) {
    if (categories[i].parent != categories[category].parent || hidden(static_cast<int>(i))) continue;
    if (static_cast<int>(i) == category) return r;
    ++r;
  }
  return 0;
}

const std::vector<size_t>& App::appsOf(int category) const {
  const Category& c = allCategories()[category];
  return c.all ? allShown_ : c.apps;
}

// All Light Shows without the groups hidden in Show in menu. Since update
// 62 the holiday shows are in the Seasonal folder, so never in it.
void App::rebuildAllShown() {
  const auto& categories = allCategories();
  allShown_.clear();
  for (size_t i = 0; i < categories.size(); ++i) {
    if (!categories[i].all) continue;
    for (size_t g = 0; g < categories.size(); ++g) {
      const bool inFolder = categories[g].parent == categories[i].parent && !categories[g].all;
#ifdef TOTEM_MOLLY
      const bool hers = g == 0;  // For Molly, first in her All Light Shows
#else
      const bool hers = false;
#endif
      if ((inFolder || hers) && !hidden(static_cast<int>(g)))
        allShown_.insert(allShown_.end(), categories[g].apps.begin(), categories[g].apps.end());
    }
    break;
  }
  if (allShown_.empty()) allShown_.push_back(kClockApp);
}

// Opens a group from a menu: its list, or straight into its show when it
// has one, or All Light Shows (too long for a list), where B and A step.
void App::openGroup(int category) {
  category_ = category;
  const std::vector<size_t>& apps = appsOf(category);
  if (allCategories()[category].all || apps.size() == 1) {
    size_t pick = apps[0];
    for (size_t a : apps) pick = a == index_ ? a : pick;  // carry on from the show showing
    selectPattern(pick, true);
  } else {
    openMenu(kCategoryMenu, 0);
  }
}

// Writes Settings' rows as things stand now.
void App::fillSettings() {
  const PartyInfo& info = party_.info();
  char text[48];
  if (menuKind_ == kShowMenu) {
    const auto& categories = allCategories();
    for (int r = 0; r < showCount_; ++r) {
      const Category& c = categories[showCats_[r]];
      const bool off = hidden(showCats_[r]);
      if (c.parent >= 0) {
        std::snprintf(text, sizeof(text), "%s - in %s", off ? "Hidden" : "Shown", categories[c.parent].name);
      } else {
        std::snprintf(text, sizeof(text), "%s", off ? "Hidden" : "Shown");
      }
      menu_.setItem(r, c.name, text, c.hue);
    }
    return;
  }
  auto onOff = [](bool on, const char* what) { return on ? what : "Off"; };
  const SettingsPage& page = kPages[settingsPage_];
  for (int row = 0; row < pageRows(settingsPage_); ++row) {
    const int item = page.items[row];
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
      // Screen
      case kItTheme: menu_.setItem(row, "Theme", info.lightTheme ? "Light" : "Dark", 0.70f); break;
      case kItBackdrop: {
        // Update 44: the background behind the menus and clock (and in
        // Molly's edition living art ones), and Molly's colours.
        const os::Backdrop& backdrop = os::kBackdrops[info.backdrop];
        std::snprintf(text, sizeof(text), "%s%s - tap to change", backdrop.name, backdrop.art >= 0 ? " (living art)" : "");
        menu_.setItem(row, "Background", text, backdrop.art >= 0 || backdrop.sat > 0.0f ? backdrop.hue : 0.6f);
        break;
      }
      case kItPalette:
        std::snprintf(text, sizeof(text), "%s - tap to change", os::kPalettes[info.palette].name);
        menu_.setItem(row, "Colours", text, os::kPalettes[info.palette].hue);
        break;
      case kItClock: menu_.setItem(row, "Clock", info.clock24 ? "24-hour" : "12-hour", 0.55f); break;
      case kItName: menu_.setItem(row, "Name on clock", onOff(info.nameOnClock, "On - see whose " PUCK_WORD " it is"), 0.60f); break;
      case kItStart: menu_.setItem(row, "Start with", startLast_ ? "The last app" : "The Clock", 0.30f); break;
      case kItShowMenu: {
        int shown = 0;
        int groups = 0;
        for (size_t c = 0; c < allCategories().size(); ++c) {
          if (allCategories()[c].all) continue;
          ++groups;
          shown += hidden(static_cast<int>(c)) ? 0 : 1;
        }
        std::snprintf(text, sizeof(text), "%d of %d groups shown", shown, groups);
        menu_.setItem(row, "Show in menu", text, 0.75f);
        break;
      }
      // Sound and beat
      case kItSensitivity: {
        static constexpr const char* kLevelWords[] = {"", "fewest flashes", "fewer flashes", "normal", "more flashes",
                                                      "most flashes"};
        std::snprintf(text, sizeof(text), "%d of 5 - %s", info.beatSensitivity, kLevelWords[info.beatSensitivity]);
        menu_.setItem(row, "Beat sensitivity", text, 0.92f);
        break;
      }
      case kItDeepBass:
        menu_.setItem(row, "Deep bass mic", info.deepBass ? "On - hears under 200 Hz" : "Off - normal", 0.70f);
        break;
      case kItKeepTime:
        menu_.setItem(row, "Keep time", info.keepTime ? "On - fills missed kicks" : "Off - normal", 0.50f);
        break;
      case kItPetSounds:
        menu_.setItem(row, "Pet sounds", onOff(info.petSounds, "On - Gizmoth chirps (not when Silent)"), 0.30f);
        break;
      case kItBuzz:  // update 65
        menu_.setItem(row, "Buzz for alerts", onOff(info.alertBuzz, "On - messages and alerts vibrate"), 0.70f);
        break;
      case kItBell:
        menu_.setItem(row, "Meditation bell", onOff(info.meditationBell, "On - a bowl rings (not when Silent)"), 0.80f);
        break;
      case kItEars:
        menu_.setItem(row, "Ear warnings",
                      info.earAlerts ? "On - \"earplugs?\" when it's loud"
                                     : (party_.earCalibrated() ? "Off" : "Off - set for 98, as a phone reads"),
                      0.58f);
        break;
      // Crew
      case kItSilent:
        menu_.setItem(row, "Silent", info.silent ? "On - no pop-ups or cues" : "Off - crew calls pop up", 0.95f);
        break;
      case kItSync:
        menu_.setItem(row, "Crew sync", party_.sync() ? "On - lights change with the crew" : "Off", 0.45f);
        break;
      case kItCrewAlerts:
        menu_.setItem(row, "Crew messages",
                      info.crewAlerts ? "On - radio stays on (uses battery)" : "Off - only in crew apps", 0.42f);
        break;
      case kItSwarm: menu_.setItem(row, "Swarm cues", onOff(info.swarmCues, "On - join the crew's cues"), 0.13f); break;
      case kItFollow:
        menu_.setItem(row, "Follow the leader", onOff(info.followLeader, "On - copy the crew's leader"), 0.10f);
        break;
      case kItDj: menu_.setItem(row, "DJ booth", onOff(info.djBooth, "On - the DJ can change shows"), 0.88f); break;
      case kItRampage:
        menu_.setItem(row, PUCK_CUES_WORD " cues", onOff(info.rampageCues, "On - Ho Ho Ho, Snowstorm, ..."), 0.98f);
        break;
      case kItNewYear:
        menu_.setItem(row, "New Year countdown", onOff(info.newYearPopUp, "On - every " PUCK_WORD " at midnight"), 0.13f);
        break;
      case kItNyOpen:
        menu_.setItem(row, "New Year at 11:50", onOff(info.newYearOpen, "On - opens the countdown on the 31st"), 0.13f);
        break;
      // Safety
      case kItHelp: menu_.setItem(row, "Help button", onOff(info.helpButton, "On - hold A + B for help"), 0.0f); break;
      case kItFall: menu_.setItem(row, "Fall alert", onOff(info.fallAlert, "On - tells the crew if it falls"), 0.02f); break;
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
        menu_.setItem(row, "Party mode auto-lock", info.autoLock ? text : "Off", 0.70f);
        break;
      case kItWater: menu_.setItem(row, "Water reminder", onOff(info.waterReminder, "On - every hour"), 0.55f); break;
      // Battery and power
      case kItBattery:
        if (info.battery < 0) {
          std::snprintf(text, sizeof(text), "Unknown");
        } else {
          // The battery timer (update 53): how long since it came off the
          // charger, or while charging how long the last full run lasted.
          char run[16];
          if (info.charging) {
            if (info.lastBatteryRun > 0) {
              fx::formatRunTime(info.lastBatteryRun, run, sizeof(run));
              std::snprintf(text, sizeof(text), "%d%% - charging, last run %s", info.battery, run);
            } else {
              std::snprintf(text, sizeof(text), info.fastCharging ? "%d%% - fast charging" : "%d%% - charging",
                            info.battery);
            }
          } else if (info.batteryRun > 0) {
            fx::formatRunTime(info.batteryRun, run, sizeof(run));
            std::snprintf(text, sizeof(text), info.batteryRunFromStart ? "%d%% - on for %s" : "%d%% - %s off charger",
                          info.battery, run);
          } else {
            std::snprintf(text, sizeof(text), "%d%%", info.battery);
          }
        }
        menu_.setItem(row, "Battery", text, 0.33f);
        break;
      case kItSaver: menu_.setItem(row, "Battery saver", onOff(info.batterySaver, "On - dims below 20%"), 0.36f); break;
      case kItLowOff:  // update 70, from the Kids Puck
        menu_.setItem(row, "Off at 3%", onOff(lowBattOn_, "On - keeps the clock's time"), 0.02f);
        break;
      case kItPartyNight:  // update 69
        menu_.setItem(row, "Party night", onOff(info.partyNight, "On - alerts, buzz, saver, auto-lock"), 0.90f);
        break;
      case kItCalm:  // update 69
        menu_.setItem(row, "Calm screens", onOff(info.calmScreens, "On - slower, saves battery"), 0.40f);
        break;
      case kItFast:
        menu_.setItem(row, "Fast charge",
                      info.fastCharging ? "On - fast charging now"
                      : info.fastCharge ? "On - faster to 80%, dims while charging"
                                        : "Off - normal, gentlest on the battery",
                      0.30f);
        break;
      case kItPort:
        menu_.setItem(row, "Port power",
                      info.portPower ? "On - for an add-on (uses battery)" : "Off - nothing plugged in", 0.58f);
        break;
      case kItTopOff:
        // Update 61 (from the Kids Puck).
        menu_.setItem(row, "Top buttons sleep",
                      info.topButtonsSleep ? "On - hold both 4 s, let go" : "Off - top buttons stay awake", 0.62f);
        break;
      case kItTurnOff:
        menu_.setItem(row, "Turn off", offArmed_ ? "Tap again to turn off" : "Tap twice to turn off", 0.02f);
        break;
      // Connections
      case kItBluetooth:
        if (!info.phoneOn) {
          std::snprintf(text, sizeof(text), "Off");
        } else {
          // Its name, so you know which one to pick on the phone (update 50).
          std::snprintf(text, sizeof(text), "%s - %s", party_.bluetoothName(), info.phoneConnected ? "connected" : "on");
        }
        menu_.setItem(row, "Bluetooth", text, 0.60f);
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
      // Gizmoth (update 50)
      case kItPetStage:
        DustyPattern::describe(text, sizeof(text));
        menu_.setItem(row, "Stage", text, 0.80f);
        break;
      case kItPetFill: menu_.setItem(row, "Fill up", "Food, water, fun and rest all full", 0.33f); break;
      case kItPetEgg:
        menu_.setItem(row, "New egg", eggArmed_ ? "Tap again to start over" : "Start again from an egg", 0.0f);
        break;
      // Extras
      case kItEggs: menu_.setItem(row, "Easter eggs", onOff(info.easterEggs, "On - surprises"), 0.83f); break;
      case kItTorch:
        menu_.setItem(row, "Flashlight shortcut", onOff(info.flashlightKey, "On - hold A on the clock"), 0.16f);
        break;
      case kItMistletoe:
        menu_.setItem(row, "Mistletoe", onOff(info.mistletoe, "On - drops on two close " PUCK_WORDS), 0.36f);
        break;
      case kItSpicy:
        menu_.setItem(row, "Spicy dares", info.spicyDares ? "On - naughty deck in" : "Off - mild dares only", 0.94f);
        break;
      // System checks
      case kItTouch: {
        // Update 56 (from the Kids Puck): tap five dots to fix where taps land.
        // Update 61: every watch starts on the built-in fix; "Own fix" once
        // this watch's own Touch check has been saved.
        menu_.setItem(row, "Touch check", touchfix::ownFix() ? "Own fix - tap to check again" : "Built-in fix - tap to check", 0.50f);
        break;
      }
      case kItWatchLog: {  // update 65, from the Kids Puck
        char saved[8];
        const bool crash = platform::loadText(WatchLogPattern::kCrashKey, saved, sizeof(saved)) && saved[0] != '\0';
        menu_.setItem(row, PUCK_CAP " log", crash ? "A crash is saved - tap to read" : "What it did lately, and crashes", 0.08f);
        break;
      }
      // Update 67 (from the Kids Puck's update 31): every check in one place.
      case kItSpeed: menu_.setItem(row, "Speed check", "The slowest moments since it started", 0.12f); break;
      case kItVersion: menu_.setItem(row, "This " PUCK_WORD " has", PARTY_PUCK_UPDATE_TEXT, 0.40f); break;
      case kItAbout:
#ifdef TOTEM_MOLLY
        menu_.setItem(row, "About", "Made for Molly, on Justin's Stopwatch", 0.48f);
#else
        menu_.setItem(row, "About", PARTY_PUCK_EDITION ", on Justin's Stopwatch", 0.83f);
#endif
        break;
      default: break;
    }
  }
}


void App::showHome() {
  if (!ready_) return;
  if (screen_ == Screen::Brightness) closeBrightness();
  openMenu(kHome, category_ >= 0 && screen_ != Screen::Menu ? homeRowOf(category_) : 1);
}

void App::showSettings() {
  if (!ready_) return;
  settingsPage_ = kPgTop;
  openMenu(kSettings, 0);
}

// A category with only one app has no menu of its own: back to home.
// So does All Light Shows, which goes back to the Light Shows folder.
void App::showCategory() {
  if (!ready_) return;
  if (category_ >= 0 && (allCategories()[category_].all || appsOf(category_).size() < 2) &&
      allCategories()[category_].parent >= 0) {
    folder_ = allCategories()[category_].parent;
    openMenu(kFolderMenu, folderRowOf(category_));
    return;
  }
  if (category_ < 0 || appsOf(category_).size() < 2) {
    openMenu(kHome, category_ >= 0 ? homeRowOf(category_) : 0);
    return;
  }
  const std::vector<size_t>& apps = appsOf(category_);
  int at = 0;
  for (size_t i = 0; i < apps.size(); ++i) {
    if (apps[i] == index_) at = static_cast<int>(i);
  }
  openMenu(kCategoryMenu, at);
}

void App::menuPicked(int row) {
  const auto& categories = allCategories();
  if (menuKind_ == kHome) {
    const int ny = nyRow();
    if (row == 0) {
      category_ = -1;
      selectPattern(kClockApp, true);
    } else if (ny && row == 1) {
      category_ = -1;
      selectPattern(kNewYearApp, true);
    } else if (row == homeCount_ + 1 + ny) {
      settingsPage_ = kPgTop;
      openMenu(kSettings, 0);
    } else {
      const int picked = homeCats_[row - 1 - ny];
      if (categories[picked].folder) {
        folder_ = picked;
        openMenu(kFolderMenu, 0);
      } else {
        openGroup(picked);
      }
    }
  } else if (menuKind_ == kFolderMenu) {
    openGroup(folderCats_[row]);
  } else if (menuKind_ == kCategoryMenu) {
    selectPattern(appsOf(category_)[row], true);
  } else if (menuKind_ == kShowMenu) {
    hiddenCats_ ^= 1 << showCats_[row];
    platform::saveSetting(kHiddenKey, hiddenCats_);
    rebuildAllShown();
    fillSettings();
  } else {
    PartyInfo& info = party_.info();
    const int item = kPages[settingsPage_].items[row];
    if (item != kItTurnOff) offArmed_ = false;
    if (item != kItPetEgg) eggArmed_ = false;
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
      // Screen
      case kItTheme: party_.setLightTheme(!info.lightTheme); break;
      case kItBackdrop: party_.setBackdrop((info.backdrop + 1) % os::kBackdropCount); break;
#ifdef TOTEM_MOLLY
      case kItPalette: party_.setPalette((info.palette + 1) % os::kPaletteCount); break;
#endif
      case kItClock: party_.setClock24(!info.clock24); break;
      case kItName: party_.setFeature(Party::Feature::NameOnClock, !info.nameOnClock); break;
      case kItStart:
        startLast_ = !startLast_;
        platform::saveSetting(kStartLastKey, startLast_ ? 1 : 0);
        if (startLast_) {
          lastSaved_ = static_cast<int>(index_);
          platform::saveSetting(kLastAppKey, lastSaved_);
        }
        break;
      case kItShowMenu: openMenu(kShowMenu, 0); return;
      // Sound and beat
      case kItSensitivity: party_.setBeatSensitivity(info.beatSensitivity % fx::kBeatSensitivityLevels + 1); break;
      case kItDeepBass: party_.setDeepBass(!info.deepBass); break;
      case kItKeepTime: party_.setKeepTime(!info.keepTime); break;
      case kItPetSounds: party_.setFeature(Party::Feature::PetSounds, !info.petSounds); break;
      case kItBuzz:
        party_.setFeature(Party::Feature::AlertBuzz, !info.alertBuzz);
        if (!info.alertBuzz) buzz::play(fx::Buzz::Twice);  // was off, now on: a sample to feel
        break;
#ifdef TOTEM_MOLLY
      case kItBell: party_.setFeature(Party::Feature::MeditationBell, !info.meditationBell); break;
#endif
      case kItEars:
        // Update 56: 98 matched a phone's meter, so warnings can go on
        // without setting it on the phone page first.
        party_.setEarAlerts(!info.earAlerts);
        break;
      // Crew
      case kItSilent: party_.setSilent(!info.silent); break;
      case kItSync: party_.setSync(!party_.sync()); break;
      case kItCrewAlerts: party_.setCrewAlerts(!info.crewAlerts); break;
      case kItSwarm: party_.setFeature(Party::Feature::SwarmCues, !info.swarmCues); break;
      case kItFollow: party_.setFeature(Party::Feature::FollowLeader, !info.followLeader); break;
      case kItDj: party_.setFeature(Party::Feature::DjBooth, !info.djBooth); break;
      case kItRampage: party_.setFeature(Party::Feature::RampageCues, !info.rampageCues); break;
      case kItNewYear: party_.setFeature(Party::Feature::NewYear, !info.newYearPopUp); break;
      case kItNyOpen: party_.setFeature(Party::Feature::NewYearOpen, !info.newYearOpen); break;
      // Safety
      case kItHelp: party_.setFeature(Party::Feature::HelpButton, !info.helpButton); break;
      case kItFall: party_.setFallAlert(!info.fallAlert); break;
      case kItLost: party_.setFeature(Party::Feature::LostScreen, !info.lostScreen); break;
      case kItLock: party_.setFeature(Party::Feature::LostLock, !info.lostLock); break;
      case kItAuto: party_.setFeature(Party::Feature::AutoLock, !info.autoLock); break;
      case kItWater: party_.setFeature(Party::Feature::WaterReminder, !info.waterReminder); break;
      // Battery and power
      case kItSaver: party_.setBatterySaver(!info.batterySaver); break;
      case kItLowOff:
        lowBattOn_ = !lowBattOn_;
        platform::saveSetting(kLowOffKey, lowBattOn_ ? 1 : 0);
        break;
      case kItPartyNight:
        party_.setPartyNight(!info.partyNight);
        if (info.partyNight) buzz::play(fx::Buzz::Twice);  // now on: a buzz to feel
        break;
      case kItCalm: party_.setFeature(Party::Feature::CalmScreens, !info.calmScreens); break;
      case kItFast: party_.setFeature(Party::Feature::FastCharge, !info.fastCharge); break;
      case kItPort: party_.setFeature(Party::Feature::PortPower, !info.portPower); break;
      case kItTopOff: party_.setFeature(Party::Feature::TopButtonsSleep, !info.topButtonsSleep); break;
      case kItTurnOff:
        if (offArmed_) {
          // Saved settings are already saved; the pet saves itself now.
          platform::logf("turning off");
          platform::saveSetting(kOffByKey, 2);
          platform::powerOff();
        }
        offArmed_ = true;
        break;
      // Connections
      case kItBluetooth: party_.setPhoneOn(!info.phoneOn); break;
      case kItWifi: party_.setWifiAllowed(!info.wifiAllowed); break;
      // Gizmoth
      case kItPetStage: DustyPattern::nextStage(); break;
      case kItPetFill: DustyPattern::fillUp(); break;
      case kItPetEgg:
        if (eggArmed_) {
          DustyPattern::newEgg();
          eggArmed_ = false;
        } else {
          eggArmed_ = true;
        }
        break;
      // Extras
      case kItEggs: party_.setFeature(Party::Feature::EasterEggs, !info.easterEggs); break;
      case kItTorch: party_.setFeature(Party::Feature::FlashlightKey, !info.flashlightKey); break;
      case kItMistletoe: party_.setFeature(Party::Feature::Mistletoe, !info.mistletoe); break;
      case kItSpicy: party_.setFeature(Party::Feature::SpicyDares, !info.spicyDares); break;
      // System checks
      case kItTouch:
        category_ = -1;
        selectPattern(kTouchCheckApp, true);
        return;
      case kItWatchLog:  // update 65
        WatchLogPattern::openOn(0);
        category_ = -1;
        selectPattern(kWatchLogApp, true);
        return;
      case kItSpeed:  // update 67: the watch log's speed page
        WatchLogPattern::openOn(2);
        category_ = -1;
        selectPattern(kWatchLogApp, true);
        return;
      default: break;
    }
    fillSettings();
  }
}

// Hold A: back one level. A group goes back to its folder (Light Shows) or
// home, a Settings page to Settings, a folder and Settings to home, home to
// the Clock.
void App::menuBack() {
  if (menuKind_ == kHome) {
    category_ = -1;
    selectPattern(kClockApp, true);
  } else if (menuKind_ == kSettings && settingsPage_ != kPgTop) {
    // A page goes back to Settings, on the row that opened it.
    const int from = settingsPage_;
    settingsPage_ = kPgTop;
    openMenu(kSettings, rowOf(kPgTop, kItPage + from));
  } else if (menuKind_ == kSettings) {
    openMenu(kHome, homeCount_ + 1 + nyRow());
  } else if (menuKind_ == kShowMenu) {
    settingsPage_ = kPgScreen;
    openMenu(kSettings, rowOf(kPgScreen, kItShowMenu));
  } else if (menuKind_ == kFolderMenu) {
    openMenu(kHome, homeRowOf(folder_));
  } else if (category_ >= 0 && allCategories()[category_].parent >= 0) {
    folder_ = allCategories()[category_].parent;  // a group in a folder: back to the folder
    openMenu(kFolderMenu, folderRowOf(category_));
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
  // Update 72: at 11:50 pm on the 31st the New Year app opens itself (Settings,
  // Crew, "New Year at 11:50"), unless the Puck is locked or lost.
  if (party_.info().newYearOpenCount != nyOpenSeen_) {
    nyOpenSeen_ = party_.info().newYearOpenCount;
    if (!party_.info().locked && !party_.info().lostMode && pattern_ != allPatterns()[kNewYearApp]) {
      category_ = -1;
      selectPattern(kNewYearApp, true);
    }
  }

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
    audioFill_ = 0;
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
    // A read can return a partial block. Keep the analyzer current for all
    // patterns and hand every complete 16 ms block to the pattern (Devin's
    // change from his PartyPack branch, update 55).
    size_t offset = 0;
    while (offset < count) {
      const size_t space = kAudioChunk - audioFill_;
      const size_t take = count - offset < space ? count - offset : space;
      audio_.push(samples + offset, take);
      offset += take;
      audioFill_ += take;
      if (audioFill_ == kAudioChunk) {
        if (pattern_ != nullptr) {
          pattern_->audioBlock(static_cast<float>(kAudioChunk) / kAudioSampleRate, audio_);
        }
        audioFill_ = 0;
      }
    }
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
  nameHold_ = 0.0f, nameHoldDone_ = true, nameHint_ = 0.0f;  // a finger already down must lift first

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
  nameEdit_.open(canvas_.width(), canvas_.height());
  nameEdit_.type(typed);
  platform::logf("name screen open");
}

// With nothing typed there is nothing to save, so the name stays as it was.
void App::closeNameEditor(bool save) {
  if (screen_ != Screen::NameEdit) return;
  screen_ = Screen::Pattern;
  nameTap_.reset();
  nameHold_ = 0.0f, nameHoldDone_ = true, nameHint_ = 0.0f;  // a finger already down must lift first
  if (save) setName(nameEdit_.text());
  if (pattern_ != nullptr) setListening(pattern_->usesAudio());
}

// Saves only a name that is new, because every save wears the flash a little.
void App::setName(const char* name) {
  char cleaned[sizeof(name_)];
  if (!fx::cleanName(name, cleaned) || std::strcmp(cleaned, name_) == 0) return;

  std::memcpy(name_, cleaned, sizeof(name_));
  platform::saveText(kNameKey, name_);
  platform::logf("name saved: %s", name_);
#ifndef TOTEM_VISUALIZERS_ONLY
  party_.nameChanged(name_);  // the Bluetooth name may follow it
#endif

  // A Name pattern starts again, to show the new name from the beginning.
  if (pattern_ != nullptr && pattern_->usesName()) pattern_->begin(canvas_.width(), canvas_.height());
}

// Update 71: the name a Name pattern shows. One typed on the Puck (or sent
// from the phone's Crew card) comes first; with none, the name chosen on the
// phone's Bluetooth name card; else the default.
const char* App::shownName() const {
#ifndef TOTEM_VISUALIZERS_ONLY
  if (std::strcmp(name_, fx::kDefaultName) == 0) {
    const char* chosen = party_.chosenName();
    if (chosen[0] != '\0') {
      static char shown[fx::kMaxNameLength + 1];
      std::snprintf(shown, sizeof(shown), "%s", chosen);
      size_t n = std::strlen(shown);
      while (n > 0 && shown[n - 1] == ' ') shown[--n] = '\0';
      if (n > 0) return shown;
    }
  }
#endif
  return name_;
}

// Update 71: on a Name pattern, a ring fills while a finger is held, and a
// tap says to hold.
void App::drawNameHold() {
  const int w = canvas_.width(), cx = w / 2, cy = canvas_.height() / 2;
  const bool holding = nameHold_ > 0.15f && !nameHoldDone_;
  if (holding) {
    const float share = std::min(1.0f, nameHold_ / kNameHold);
    canvas_.fillArc(cx, cy, w / 2, w / 2 - 14, 0, 360, lgfx::color565(40, 40, 48));
    canvas_.fillArc(cx, cy, w / 2, w / 2 - 14, 270, 270 + 360.0f * share, lgfx::color565(255, 210, 60));
  }
  if (holding || nameHint_ > 0.0f) {
    canvas_.setFont(&fonts::FreeSansBold9pt7b);
    canvas_.setTextDatum(middle_center);
    const char* line = "Hold to change the name";
    const int tw = canvas_.textWidth(line) + 24;
    const int y = static_cast<int>(canvas_.height() * 0.86f);
    canvas_.fillRoundRect(cx - tw / 2, y - 16, tw, 32, 16, lgfx::color565(30, 30, 36));
    canvas_.setTextColor(TFT_WHITE);
    canvas_.drawString(line, cx, y);
  }
}

// Says why a pattern that uses sound is not reacting to any.
void App::drawNoMicrophone() {
  canvas_.setFont(&fonts::Font4);
  canvas_.setTextDatum(middle_center);
  canvas_.setTextColor(TFT_WHITE, TFT_BLACK);
  canvas_.drawString("No microphone", canvas_.width() / 2, canvas_.height() / 2);
}

#ifndef TOTEM_VISUALIZERS_ONLY
// Update 61: while both top buttons are held (and may end in sleep), a ring
// round the edge fills over 4 s and says what letting go will do.
// Update 70, copied from the Kids Puck's update 43: at 3% or less for 20 s,
// not charging, a "charge me" picture for 10 s, then off, so the clock chip
// keeps the time on the charge that's left (its own backup is a tiny
// capacitor). Plugging in stops it. Settings, Battery and power, "Off at
// 3%" switches it off.
void App::runLowBattery(float dt) {
  const PartyInfo& info = party_.info();
  const bool wasWarning = lowBattWarn_ > 0.0f;
  const fx::LowBattState st = lowBatt_.update(dt, info.battery, info.charging, lowBattOn_);
  lowBattWarn_ = st == fx::LowBattState::Warning ? std::fmax(0.001f, lowBatt_.warning()) : 0.0f;
  if (lowBattWarn_ > 0.0f && !wasWarning) {
    platform::logf("battery %d%%: turning off in %d s unless plugged in", info.battery, static_cast<int>(fx::kLowBattWarn));
    platform::trail("battery low %d%%", info.battery);
    buzz::play(fx::Buzz::Twice);
  }
  if (st == fx::LowBattState::TurnOff) lowBattNow_ = true;
}

// The picture: an empty red battery with a plug going into it, a ring of
// dots running out.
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
  canvas_.drawString("Turning off", static_cast<int>(cx), static_cast<int>(cy + R * 0.29f));
  canvas_.drawString("to keep the time", static_cast<int>(cx), static_cast<int>(cy + R * 0.40f));
}

void App::drawTopButtonHold() {
  if (!bothCanSleep_ || (bothFor_ < kOffShowAfter && !offHeld_)) return;
  const PartyInfo& info = party_.info();
  const int w = canvas_.width(), cx = w / 2, cy = canvas_.height() / 2;
  const float share = std::min(1.0f, bothFor_ / kOffHold);
  const bool help = bothFor_ >= kHelpHold && !offHeld_ && info.helpButton;
  const uint16_t lit = offHeld_ ? lgfx::color565(90, 150, 255)
                       : help   ? lgfx::color565(255, 150, 40)
                                : lgfx::color565(150, 150, 160);
  canvas_.fillCircle(cx, cy, w * 0.30f, TFT_BLACK);
  canvas_.fillArc(cx, cy, w / 2, w / 2 - 16, 0, 360, lgfx::color565(40, 40, 48));
  if (share > 0.0f) canvas_.fillArc(cx, cy, w / 2, w / 2 - 16, 270, 270 + 360.0f * share, lit);
  canvas_.setTextDatum(middle_center);
  canvas_.setTextColor(lit, TFT_BLACK);
  canvas_.setFont(&fonts::FreeSansBold12pt7b);
  if (offHeld_) {
    canvas_.drawString("Let go to sleep", cx, cy - 16);
    canvas_.setFont(&fonts::FreeSans9pt7b);
    canvas_.setTextColor(TFT_WHITE, TFT_BLACK);
    canvas_.drawString("A top button wakes it", cx, cy + 20);
  } else if (help) {
    canvas_.drawString(info.helpOn ? "Let go: stop help" : "Let go: call for help", cx, cy - 16);
    canvas_.setFont(&fonts::FreeSans9pt7b);
    canvas_.setTextColor(TFT_WHITE, TFT_BLACK);
    canvas_.drawString("Keep holding to sleep", cx, cy + 20);
  } else {
    canvas_.drawString("Keep holding...", cx, cy - 16);
    canvas_.setFont(&fonts::FreeSans9pt7b);
    canvas_.setTextColor(TFT_WHITE, TFT_BLACK);
    canvas_.drawString(info.helpButton ? "2 s help, 4 s sleep" : "4 s to sleep", cx, cy + 20);
  }
}

// The panel's brightness each frame: full while strobing to be found, dimmed
// by the battery saver when low, otherwise as set. Warns once at 10%.
void App::runPower() {
  if (screen_ == Screen::Brightness) return;
  const PartyInfo& info = party_.info();
  int level = savedBrightness_;
  const bool low = info.battery >= 0 && info.battery < kLowBattery && !info.charging;
  if (info.batterySaver && low && level > kSaverBrightness) level = kSaverBrightness;
  // Fast charge (update 58): a dimmer screen keeps the watch cooler while it
  // charges at 425 mA.
  if (info.fastCharging && level > kFastChargeBrightness) level = kFastChargeBrightness;
  if (info.strobe > 0.0f) level = 100;
  if (screen_ == Screen::Pattern && pattern_ != nullptr && pattern_->wantsFullBrightness()) level = 100;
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
  if (fx::isDjCue(info.cue)) return;  // the DJ booth's draw nothing
  if (fx::isRampageCue(info.cue)) {  // the Santa Rampage's cues draw themselves
    rampage::drawCue(canvas_, info);
    return;
  }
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
  const float dt = (now - lastFrameMs_) * 0.001f;
  lastFrameMs_ = now;
  // Update 65 (from the Kids Puck): the watch log. A frame that took long,
  // and every 20 s that all is well with the free fast memory (a leak shows
  // as it falling).
  if (dt > 0.5f && frame_ > 0) platform::trail("long frame %u ms", static_cast<unsigned>(dt * 1000.0f));
  if (now - lastTrailOkMs_ >= 20000) {
    lastTrailOkMs_ = now;
    platform::trail("ok, %d KB fast free", platform::freeInternalKB());
  }

  const platform::Input input = platform::pollInput();
  buzz::service();  // update 65: the motor's on and off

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
#if defined(TOTEM_VISUALIZERS_ONLY)
                    "Light shows - " PARTY_PUCK_UPDATE_TEXT,
#elif defined(TOTEM_TAP)
                    PARTY_PUCK_UPDATE_TEXT,  // TAP is already written big above
#else
                    PARTY_PUCK_EDITION " - " PARTY_PUCK_UPDATE_TEXT,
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
  // Update 56 (from the Kids Puck): one press stays one press when the chip
  // loses the finger for a moment (it does near the bottom edge), a wobble
  // isn't a drag, and the Touch check's correction moves the point where it
  // belongs.
  touchSmooth_.update(dt, input.touching, input.touchX, input.touchY);
  TouchInfo touch = {touchSmooth_.down(), touchSmooth_.x(), touchSmooth_.y()};
  fx::touchCalApply(touchfix::current(), canvas_.width(), &touch.x, &touch.y);
  int captured = 0;  // a press handed to an app that takes them: 1 for B, -1 for A

#ifndef TOTEM_VISUALIZERS_ONLY
  // Both buttons held together: the help button. Neither counts on its own
  // until both are let go.
  // Update 61 (from the Kids Puck): with "Top buttons sleep" on, help
  // counts when they are let go between 2 and 4 s, and past 4 s letting go
  // puts the watch to sleep (not while locked, nor in the first 15 s, nor
  // before both have been up once since it started, so the press that woke
  // it can't turn it off again).
  if (!input.buttonA && !input.buttonB) bothUpSinceStart_ = true;
  const bool canSleep = party_.info().topButtonsSleep && !party_.info().locked && bothUpSinceStart_ &&
                        now > kNoOffBeforeMs;
  if (input.buttonA && input.buttonB) {
    buttonA_.reset();
    buttonB_.reset();
    a = b = fx::ButtonEvent::None;
    bothFor_ += dt;
    bothCanSleep_ = canSleep;
    if (!canSleep && bothFor_ >= kHelpHold && !helpToggled_ && party_.info().helpButton) {
      helpToggled_ = true;
      party_.toggleHelp();
    }
    if (canSleep && bothFor_ >= kOffHold && !offHeld_) {
      offHeld_ = true;
      buzz::play(fx::Buzz::Long);  // update 65: felt as well as seen
      platform::trail("both buttons: sleep when let go");
      platform::logf("both top buttons held: going to sleep when let go");
    }
  } else {
    if (bothFor_ > 0.0f && !input.buttonA && !input.buttonB) {
      if (offHeld_) {
        sleepNow_ = true;
      } else if (bothCanSleep_ && bothFor_ >= kHelpHold && !helpToggled_ && party_.info().helpButton) {
        party_.toggleHelp();
      }
    }
    if (!input.buttonA && !input.buttonB) offHeld_ = false;
    bothFor_ = 0.0f;
    helpToggled_ = false;
  }

  // The secret code, pressed on the Clock or in the menus.
  if ((screen_ == Screen::Menu || index_ == kClockApp) && screen_ != Screen::Brightness &&
      (a == fx::ButtonEvent::Click || b == fx::ButtonEvent::Click)) {
    const size_t n = std::strlen(presses_);
    if (n + 1 >= sizeof(presses_)) std::memmove(presses_, presses_ + 1, n);
    const size_t at = std::strlen(presses_);
    presses_[at] = a == fx::ButtonEvent::Click ? 'A' : 'B';
    presses_[at + 1] = '\0';
    if (party_.info().easterEggs && fx::secretCode(presses_)) {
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

  // Strobing "HERE!" after a SHOUT: a touch or either button stops it. That
  // press does nothing else, and a finger left on the screen counts for
  // nothing until it is lifted.
  if (party_.info().strobe > 0.0f && (input.touching || input.buttonA || input.buttonB)) {
    party_.stopStrobe();
    if (input.buttonA || input.buttonB) {
      buttonA_.reset();
      buttonB_.reset();
    }
    a = b = fx::ButtonEvent::None;
    if (input.touching) ignoreTouch_ = true;
  }
  if (!input.touching) ignoreTouch_ = false;
  if (ignoreTouch_) touch.down = false;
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
      const int step = (b == fx::ButtonEvent::Click ? 1 : 0) - (a == fx::ButtonEvent::Click ? 1 : 0);
      const int picked = menu_.update(dt, touch, step, b == fx::ButtonEvent::Hold);
      if (a == fx::ButtonEvent::Hold) {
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
      // Update 71 (the owner: "the slightest tap returns to the name entry
      // page"): a Name pattern opens the name screen on a hold of
      // kNameHold seconds; a tap only shows how.
      bool nameTapped = false;
      if (pattern_->usesName()) {
        if (nameTap_.update(dt, touch.down)) nameHint_ = 2.0f;
        if (touch.down && !nameHoldDone_) {
          nameHold_ += dt;
          if (nameHold_ >= kNameHold) nameHoldDone_ = nameTapped = true;
        } else if (!touch.down) {
          nameHold_ = 0.0f;
          nameHoldDone_ = false;
        }
      }
      if (nameHint_ > 0.0f) nameHint_ -= dt;
#ifndef TOTEM_VISUALIZERS_ONLY
      // An app typing or counting takes the presses itself; holding B is
      // still brightness.
      if (pattern_->capturesButtons() && b != fx::ButtonEvent::Hold) {
        captured = b == fx::ButtonEvent::Click ? 1 : (a != fx::ButtonEvent::None ? -1 : 0);
        break;
      }
      // The secret: any press goes back to the Clock.
      if (index_ == kMegaBanana && b != fx::ButtonEvent::Hold &&
          (a != fx::ButtonEvent::None || b != fx::ButtonEvent::None)) {
        selectPattern(kClockApp, true);
        break;
      }
      // On the Clock a tap or a press opens the home menu.
      const bool clockTapped = index_ == kClockApp && clockTap_.update(dt, touch.down);
      // Holding A on the Clock: the Flashlight, in a hurry.
      if (index_ == kClockApp && a == fx::ButtonEvent::Hold && party_.info().flashlightKey) {
        category_ = -1;
        selectPattern(kFlashlightApp, true);
        break;
      }
      if (index_ == kClockApp && b != fx::ButtonEvent::Hold &&
          (clockTapped || a != fx::ButtonEvent::None || b == fx::ButtonEvent::Click)) {
        showHome();
        break;
      }
      if (a == fx::ButtonEvent::Hold) {
        showCategory();
        break;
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
      }
      break;
    }
  }

  if (listening_ && screen_ == Screen::Pattern) hear();
  runParty(dt);
#ifndef TOTEM_VISUALIZERS_ONLY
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
        const FrameInfo info = {now - startMs_, dt, frame_, touch, audio_, shownName(), gravity_, &party_.info()};
        allPatterns()[kLostApp]->render(canvas_, info);
      } else {
        const FrameInfo info = {now - startMs_, dt, frame_, touch, audio_, shownName(), gravity_, &party_.info()};
        drawBackdrop(info);
        // Keep Settings' battery row (charge and the battery timer) current.
        static uint32_t settingsFilledAt = 0;
        if (menuKind_ == kSettings && now - settingsFilledAt > 5000) {
          settingsFilledAt = now;
          fillSettings();
        }
        menu_.render(canvas_, os::themeFor(party_.info()), party_.info());
      }
      party_.drawAlerts(canvas_);
#endif
      break;
    case Screen::Pattern: {
      // Upright and still for a pattern that does not use motion.
      const fx::Vec3 gravity = pattern_->usesMotion() ? gravity_ : fx::Vec3{0.0f, 1.0f, 0.0f};

#ifdef TOTEM_VISUALIZERS_ONLY
      (void)captured;  // no app takes the buttons in this build
      const FrameInfo info = {now - startMs_, dt, frame_, touch, audio_, shownName(), gravity, nullptr};
      pattern_->render(canvas_, info);
      if (micMissing_) drawNoMicrophone();
#else
      FrameInfo info = {now - startMs_, dt, frame_, touch, audio_, shownName(), gravity, &party_.info()};
      info.button = captured;
      if (lost) {
        allPatterns()[kLostApp]->render(canvas_, info);
      } else {
        if (index_ == kClockApp) drawBackdrop(info);
        const uint32_t drawAt = platform::millis();
        pattern_->render(canvas_, info);
        fx::noteSlow(fx::Slow::Draw, platform::millis() - drawAt);  // update 67: the Speed check
        if (micMissing_) drawNoMicrophone();
      }
      party_.afterFrame();
      drawHotDogRain(now);
      if (!lost) dj_.draw(canvas_, party_.info(), pattern_, dt);
      if (!lost) drawSwarmCue();
      if (!lost) drawNewYear();
      party_.drawAlerts(canvas_);
      // Update 69: a calm screen with nothing over it and no finger on it is
      // drawn 30 times a second, if Calm screens is on (battery).
      {
        const PartyInfo& pi = party_.info();
        calmFrame_ = !lost && pi.calmScreens && pattern_->isCalm() && !touch.down && pi.cue == 0 &&
                     pi.newYearCount < 0 && pi.newYearCheer <= 0.0f;
      }
#endif
      break;
    }
  }
  if (screen_ == Screen::Pattern && pattern_ != nullptr && pattern_->usesName()) drawNameHold();
#ifndef TOTEM_VISUALIZERS_ONLY
  drawTopButtonHold();
  drawLowBattery();
#endif
  platform::present(canvas_);
  ++frame_;
#ifndef TOTEM_VISUALIZERS_ONLY
  if (sleepNow_) {
    sleepNow_ = false;
    platform::saveSetting(kOffByKey, 1);
    platform::logf("asleep until a top button");
    platform::trail("asleep (top buttons)");
    platform::sleepUntilTopButton();
  }
  if (lowBattNow_) {
    lowBattNow_ = false;
    lowBatt_.reset();
    platform::logf("turning off: battery low");
    platform::trail("off: battery %d%%", party_.info().battery);
    platform::saveSetting(kOffByKey, 4);
    platform::powerOff();
  }
#endif

  const uint32_t spent = platform::millis() - now;
  fx::noteSlow(fx::Slow::Frame, spent);  // update 67 (from the Kids Puck): the Speed check
  logSpeed(now, spent);
  const uint32_t interval = calmFrame_ ? kCalmFrameIntervalMs : kFrameIntervalMs;
  calmFrame_ = false;
  platform::delay(spent < interval ? interval - spent : 1);
}

#ifndef TOTEM_VISUALIZERS_ONLY
// Molly's edition: her living art background behind the menus and the
// clock (update 44). The painting shares its memory with the Living Art
// shows, so it is opened again after one of them has shown.
void App::drawBackdrop(const FrameInfo& frame) {
#ifdef TOTEM_MOLLY
  const int art = os::kBackdrops[party_.info().backdrop].art;
  Pattern* backdrop = art >= 0 ? backdropPattern(art) : nullptr;
  if (backdrop == nullptr) return;
  if (backdropLoaded_ != art) {
    backdrop->begin(canvas_.width(), canvas_.height());
    backdropLoaded_ = art;
  }
  backdrop->render(canvas_, frame);
#else
  (void)frame;
#endif
}
#endif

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
