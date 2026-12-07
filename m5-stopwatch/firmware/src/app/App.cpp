#include "app/App.h"

#include <cstdio>
#include <cstring>

#include "os/Theme.h"
#include "patterns/registry.h"
#include "platform/Platform.h"

namespace {
constexpr uint32_t kFrameIntervalMs = 16;  // cap at roughly 60 fps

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

// The menu's lists, and the rows of Settings.
enum MenuKind { kHome, kCategoryMenu, kSettings };
enum SettingRow {
  kRowBrightness, kRowTheme, kRowSilent, kRowBluetooth, kRowWifi, kRowSync, kRowEars,
  kRowClock, kRowStart, kRowBattery, kRowAbout, kSettingRows
};
}  // namespace

App& app() {
  static App instance;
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
  const int last = platform::loadSetting(kLastAppKey, static_cast<int>(kClockApp));
  selectPattern(startLast_ && last >= 0 && static_cast<size_t>(last) < allPatterns().size()
                    ? static_cast<size_t>(last) : kClockApp);
#endif
  platform::logf("ready: %dx%d, %u patterns", w, h, static_cast<unsigned>(allPatterns().size()));
  return true;
}

void App::selectPattern(size_t index, bool byHand) {
  const auto& patterns = allPatterns();
  if (!ready_ || patterns.empty()) return;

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
  const std::vector<size_t>& apps = allCategories()[category_].apps;
  size_t at = 0;
  for (size_t i = 0; i < apps.size(); ++i) {
    if (apps[i] == index_) at = i;
  }
  selectPattern(apps[(at + apps.size() + step) % apps.size()], true);
}

void App::openMenu(int kind, int highlight) {
  screen_ = Screen::Menu;
  menuKind_ = kind;
  setListening(false);
  const auto& categories = allCategories();
  if (kind == kHome) {
    // The Clock, the categories, then Settings.
    const int count = static_cast<int>(categories.size()) + 2;
    menu_.open("Totem", count, highlight);
    menu_.setItem(0, "Clock", "Time and date", 0.60f);
    for (size_t i = 0; i < categories.size(); ++i) {
      menu_.setItem(static_cast<int>(i) + 1, categories[i].name, categories[i].blurb, categories[i].hue);
    }
    menu_.setItem(count - 1, "Settings", "Light, sound, Bluetooth", 0.0f);
  } else if (kind == kCategoryMenu) {
    const Category& c = categories[category_];
    menu_.open(c.name, static_cast<int>(c.apps.size()), highlight);
    for (size_t i = 0; i < c.apps.size(); ++i) {
      const Pattern* p = allPatterns()[c.apps[i]];
      menu_.setItem(static_cast<int>(i), p->name(), "", c.hue + 0.03f * i);
    }
  } else {
    menu_.open("Settings", kSettingRows, highlight);
    fillSettings();
  }
}

// Writes Settings' rows as things stand now.
void App::fillSettings() {
  const PartyInfo& info = party_.info();
  char text[48];
  std::snprintf(text, sizeof(text), "%d%% - tap to change", savedBrightness_);
  menu_.setItem(kRowBrightness, "Brightness", text, 0.14f);
  menu_.setItem(kRowTheme, "Theme", info.lightTheme ? "Light" : "Dark", 0.70f);
  menu_.setItem(kRowSilent, "Silent", info.silent ? "On - no pop-ups" : "Off - crew calls pop up", 0.95f);
  menu_.setItem(kRowBluetooth, "Bluetooth",
                !info.phoneOn ? "Off" : (info.phoneConnected ? "On - phone connected" : "On - waiting for phone"), 0.60f);
  char network[40];
  party_.wifiName(network, sizeof(network));
  if (!info.wifiAllowed) {
    std::snprintf(text, sizeof(text), "Off");
  } else if (network[0] == '\0') {
    std::snprintf(text, sizeof(text), "On - none set up yet");
  } else {
    std::snprintf(text, sizeof(text), "On - %s", network);
  }
  menu_.setItem(kRowWifi, "Wi-Fi", text, 0.50f);
  std::snprintf(text, sizeof(text), party_.sync() ? "On - crew %s" : "Off - crew %s", party_.crewCode());
  menu_.setItem(kRowSync, "Crew sync", text, 0.45f);
  menu_.setItem(kRowEars, "Ear warnings",
                !party_.earCalibrated() ? "Set up on the phone page" : (info.earAlerts ? "On" : "Off"), 0.08f);
  menu_.setItem(kRowClock, "Clock", info.clock24 ? "24-hour" : "12-hour", 0.55f);
  menu_.setItem(kRowStart, "Start with", startLast_ ? "The last app" : "The Clock", 0.30f);
  if (info.battery < 0) {
    std::snprintf(text, sizeof(text), "Unknown");
  } else {
    std::snprintf(text, sizeof(text), "%d%%%s", info.battery, info.charging ? " - charging" : "");
  }
  menu_.setItem(kRowBattery, "Battery", text, 0.33f);
  menu_.setItem(kRowAbout, "About", "Totem OS, on Justin Belcher's Stopwatch", 0.83f);
}

void App::showHome() {
  if (!ready_) return;
  if (screen_ == Screen::Brightness) closeBrightness();
  openMenu(kHome, category_ >= 0 && screen_ != Screen::Menu ? category_ + 1 : 1);
}

void App::showSettings() {
  if (!ready_) return;
  openMenu(kSettings, 0);
}

// A category with only one app has no menu of its own: back to home.
void App::showCategory() {
  if (!ready_) return;
  if (category_ < 0 || allCategories()[category_].apps.size() < 2) {
    openMenu(kHome, category_ >= 0 ? category_ + 1 : 0);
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
      category_ = -1;
      selectPattern(kClockApp, true);
    } else if (row == static_cast<int>(categories.size()) + 1) {
      openMenu(kSettings, 0);
    } else {
      category_ = row - 1;
      if (categories[category_].apps.size() == 1) {
        selectPattern(categories[category_].apps[0], true);
      } else {
        openMenu(kCategoryMenu, 0);
      }
    }
  } else if (menuKind_ == kCategoryMenu) {
    selectPattern(categories[category_].apps[row], true);
  } else {
    PartyInfo& info = party_.info();
    switch (row) {
      case kRowBrightness:
        brightnessFromMenu_ = true;
        screen_ = Screen::Pattern;  // showBrightness opens from a pattern
        showBrightness();
        return;
      case kRowTheme: party_.setLightTheme(!info.lightTheme); break;
      case kRowSilent: party_.setSilent(!info.silent); break;
      case kRowBluetooth: party_.setPhoneOn(!info.phoneOn); break;
      case kRowWifi: party_.setWifiAllowed(!info.wifiAllowed); break;
      case kRowSync: party_.setSync(!party_.sync()); break;
      case kRowEars:
        if (party_.earCalibrated()) party_.setEarAlerts(!info.earAlerts);
        break;
      case kRowClock: party_.setClock24(!info.clock24); break;
      case kRowStart:
        startLast_ = !startLast_;
        platform::saveSetting(kStartLastKey, startLast_ ? 1 : 0);
        if (startLast_) platform::saveSetting(kLastAppKey, static_cast<int>(index_));
        break;
      default: break;
    }
    fillSettings();
  }
}

// Hold A: Settings and a category go back to home, home to the Clock.
void App::menuBack() {
  if (menuKind_ == kHome) {
    category_ = -1;
    selectPattern(kClockApp, true);
  } else if (menuKind_ == kSettings) {
    openMenu(kHome, static_cast<int>(allCategories().size()) + 1);
  } else {
    openMenu(kHome, category_ + 1);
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

  uint16_t follow = 0;
  if (party_.followPattern(&follow) && follow < count && follow != index_) {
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
    openMenu(kSettings, kRowBrightness);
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

void App::update() {
  if (!ready_ || pattern_ == nullptr) {
    platform::delay(50);
    return;
  }

  const uint32_t now = platform::millis();
  const float dt = (now - lastFrameMs_) * 0.001f;
  lastFrameMs_ = now;

  const platform::Input input = platform::pollInput();
  const fx::ButtonEvent a = buttonA_.update(dt, input.buttonA);
  const fx::ButtonEvent b = buttonB_.update(dt, input.buttonB);
  const TouchInfo touch = {input.touching, input.touchX, input.touchY};

  switch (screen_) {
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
      const bool nameTapped = pattern_->usesName() && nameTap_.update(dt, touch.down);
#ifndef TOTEM_VISUALIZERS_ONLY
      // On the Clock a tap or a press opens the home menu.
      const bool clockTapped = index_ == kClockApp && clockTap_.update(dt, touch.down);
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

  switch (screen_) {
    case Screen::Brightness:
      brightness_.render(canvas_);
      break;
    case Screen::NameEdit:
      nameEdit_.render(canvas_);
      break;
    case Screen::Menu:
#ifndef TOTEM_VISUALIZERS_ONLY
      menu_.render(canvas_, os::themeFor(party_.info().lightTheme), party_.info());
      party_.drawAlerts(canvas_);
#endif
      break;
    case Screen::Pattern: {
      // Upright and still for a pattern that does not use motion.
      const fx::Vec3 gravity = pattern_->usesMotion() ? gravity_ : fx::Vec3{0.0f, 1.0f, 0.0f};

#ifdef TOTEM_VISUALIZERS_ONLY
      const FrameInfo info = {now - startMs_, dt, frame_, touch, audio_, name_, gravity, nullptr};
      pattern_->render(canvas_, info);
      if (micMissing_) drawNoMicrophone();
#else
      const FrameInfo info = {now - startMs_, dt, frame_, touch, audio_, name_, gravity, &party_.info()};
      pattern_->render(canvas_, info);
      party_.afterFrame();
      if (micMissing_) drawNoMicrophone();
      party_.drawAlerts(canvas_);
#endif
      break;
    }
  }
  platform::present(canvas_);
  ++frame_;

  const uint32_t spent = platform::millis() - now;
  platform::delay(spent < kFrameIntervalMs ? kFrameIntervalMs - spent : 1);
}
