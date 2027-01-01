#include "app/Party.h"

#include "app/TouchFix.h"

#include "app/Version.h"

#include <cmath>
#include <cstdio>
#include <cstring>

#include "fx/beat.h"
#include "fx/btname.h"
#include "fx/name.h"
#include "fx/newyear.h"
#include "fx/color.h"
#include "fx/sky.h"
#include "os/Looks.h"
#include "patterns/Pattern.h"
#include "fx/rampage.h"
#include "fx/swarm.h"
#include "patterns/registry.h"
#include "platform/Platform.h"
#include "app/Buzz.h"
#include "fx/slow.h"
#include "patterns/WatchLogPattern.h"

namespace {

constexpr char kCrewKey[] = "crew";
constexpr char kSyncKey[] = "sync";
constexpr char kFlightKey[] = "flight";
constexpr char kWifiKey[] = "wifi";
constexpr char kBtNameKey[] = "btName";
constexpr char kSetsKey[] = "sets";
constexpr char kUtcKey[] = "utcOff";
constexpr char kEarsKey[] = "ears";
constexpr char kEarWarnKey[] = "earWarn";
constexpr char kSilentKey[] = "silent";
constexpr char kPhoneKey[] = "bt";
constexpr char kWifiOnKey[] = "wifiOn";
constexpr char kLightKey[] = "light";
constexpr char kBackdropKey[] = "backdrop";
constexpr char kPaletteKey[] = "palette";
constexpr char kClock24Key[] = "clock24";
constexpr char kFallKey[] = "fallOn";
constexpr char kCrewAlertsKey[] = "crewAlr";
constexpr char kSaverKey[] = "saver";
// Party night (update 69): on or off, and what it changed, a bit each.
constexpr char kPartyNightKey[] = "pNight";
constexpr char kPartyNightPrevKey[] = "pnPrev";
// Settings, Beat (update 39).
constexpr const char* kBeatSensKey = "beatSens";
constexpr const char* kDeepBassKey = "deepBass";
constexpr const char* kKeepTimeKey = "keepTime";
// The features that can be switched off, in Party::Feature order.
constexpr const char* kFeatureKeys[] = {"fSwarm", "fHelp", "fLost", "fWater", "fEggs", "fFollow", "fTorch", "fLock", "fAuto",
                                        "fRamp", "fMistle", "fSpicy", "fNewYr", "fPetSnd", "fBell", "fPort", "fDJ", "fName", "fFast",
                                        "fTopOff", "fBuzz", "fCalm", "fNyOpen"};
// Party mode, the accessory port's power and fast charge start off.
constexpr int kFeatureDefaults[] = {1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 0, 1, 1, 0, 1, 1, 1, 1};
constexpr int kFeatureCount = 23;
// The battery timer's save line (update 53), written only when a run starts or ends.
constexpr char kBatteryRunKey[] = "battRun";
static_assert(sizeof(kFeatureKeys) / sizeof(kFeatureKeys[0]) == kFeatureCount, "one key per feature");
static_assert(sizeof(kFeatureDefaults) / sizeof(kFeatureDefaults[0]) == kFeatureCount, "one default per feature");
constexpr char kLockCodeKey[] = "lockCode";
constexpr char kLockedKey[] = "locked";
constexpr char kAutoMinKey[] = "autoMin";
constexpr char kMoodKey[] = "mood";
constexpr char kLostKey[] = "lost";
constexpr char kTimersKey[] = "timers";
constexpr char kTallyKey[] = "tally";
constexpr char kBirthdaysKey[] = "bdays";
constexpr char kLatKey[] = "lat";
constexpr char kLonKey[] = "lon";
constexpr char kBounceCountKey[] = "bsn";
constexpr float kPhonePlaneFresh = 30.0f;  // seconds a position from the phone counts
constexpr float kLostAfter = 60.0f;        // seconds lying still after a fall
constexpr float kRadioAfterNews = 20.0f;   // seconds the radio stays on to deliver news
constexpr float kHelpEvery = 20.0f;        // seconds between help pop-ups
constexpr float kStrobeSeconds = 30.0f;

constexpr float kCrewSendEvery = 1.0f;     // seconds between messages to the crew
constexpr float kLookUpEvery = 10.0f;      // seconds between flight look-ups
constexpr float kAlertSeconds = 5.0f;
constexpr size_t kSetsText = 2048;

char setsText[kSetsText + 1];

}  // namespace

void Party::begin(const char* name, uint16_t pattern) {
  if (!platform::loadText(kCrewKey, crewCode_, sizeof(crewCode_))) {
    std::strcpy(crewCode_, PUCK_CREW_CODE);  // TAP watches are their own crew
  }
  uint8_t id[6];
  platform::crewId(id);
  crew_.reset(id, crewCode_, pattern);
  crew_.setSync(platform::loadSetting(kSyncKey, 0) != 0);
  std::memcpy(ownId_, id, 6);
  firefly_.setPhase(static_cast<float>(fx::idHash(id) % 1000) / 1000.0f);  // each starts out of step
  info_.mood = platform::loadSetting(kMoodKey, 0);
  crew_.setMood(info_.mood);

  // Warnings start off until the phone page sets the ear guard, or Settings,
  // Features turns them on (update 56: the default, 98, matched a phone).
  const int calibration = platform::loadSetting(kEarsKey, -1);
  earCalibrated_ = calibration > 0;
  if (earCalibrated_) ears_.setCalibration(static_cast<float>(calibration));
  earAlerts_ = platform::loadSetting(kEarWarnKey, earCalibrated_ ? 1 : 0) != 0;
  info_.earAlerts = earAlerts_;
  info_.silent = platform::loadSetting(kSilentKey, 0) != 0;
  info_.phoneOn = platform::loadSetting(kPhoneKey, 1) != 0;
  info_.wifiAllowed = platform::loadSetting(kWifiOnKey, 1) != 0;
  info_.lightTheme = platform::loadSetting(kLightKey, 0) != 0;
  info_.backdrop = platform::loadSetting(kBackdropKey, os::kDefaultBackdrop);
  if (info_.backdrop < 0 || info_.backdrop >= os::kBackdropCount) info_.backdrop = 0;
  info_.palette = platform::loadSetting(kPaletteKey, 0);
  if (info_.palette < 0 || info_.palette >= os::kPaletteCount) info_.palette = 0;
  info_.clock24 = platform::loadSetting(kClock24Key, 0) != 0;
  info_.fallAlert = platform::loadSetting(kFallKey, 1) != 0;
  info_.crewAlerts = platform::loadSetting(kCrewAlertsKey, 1) != 0;
  info_.batterySaver = platform::loadSetting(kSaverKey, 1) != 0;
  info_.partyNight = platform::loadSetting(kPartyNightKey, 0) != 0;
  applyBeat(platform::loadSetting(kBeatSensKey, fx::kBeatSensitivityNormal),
            platform::loadSetting(kDeepBassKey, 0) != 0, platform::loadSetting(kKeepTimeKey, 0) != 0);
  for (int f = 0; f < kFeatureCount; ++f) {
    const bool on = platform::loadSetting(kFeatureKeys[f], kFeatureDefaults[f]) != 0;
    setFeatureField(static_cast<Feature>(f), on);
  }
  loadLost();
  loadBounces();
  {
    // The battery timer carries on across a restart if the clock was set.
    char line[64];
    int64_t startUtc = 0;
    int startPercent = -1;
    if (platform::loadText(kBatteryRunKey, line, sizeof(line)) &&
        fx::batteryRunLoad(batteryRun_, line, &startUtc, &startPercent)) {
      int64_t utc = 0;
      if (startUtc > 0 && platform::clockNow(&utc) && utc >= startUtc) {
        batteryRun_.running = true;
        batteryRun_.fromStart = false;
        batteryRun_.start = static_cast<int64_t>(platform::millis() / 1000) - (utc - startUtc);
        batteryRun_.startPercent = startPercent;
      }
    }
  }
  // The lost lock outlasts turning the watch off and on.
  if (!platform::loadText(kLockCodeKey, lockCode_, sizeof(lockCode_))) lockCode_[0] = '\0';
  info_.lockCodeSet = lockCode_[0] != '\0';
  info_.autoLockMinutes = platform::loadSetting(kAutoMinKey, 30);
  if (info_.lockCodeSet && platform::loadSetting(kLockedKey, 0) != 0) {
    info_.lostMode = true;
    info_.locked = true;
    crew_.setLost(true);
  }
  {
    char text[600];
    int64_t now = 0;
    if (!platform::clockNow(&now)) now = 0;
    if (platform::loadText(kTimersKey, text, sizeof(text))) timers_.load(text, now);
    if (platform::loadText(kTallyKey, text, sizeof(text))) {
      long long when = 0;
      std::sscanf(text, "%d,%d,%d,%d,%lld", &tally_.water, &tally_.drinks, &tally_.given, &tally_.got, &when);
      // A new day (12 hours since the last tap) starts the counts again.
      if (now > 0 && when > 0 && now - when > 12 * 3600) tally_ = Tally();
    }
  }
  platform::loadText(kBirthdaysKey, birthdays_, sizeof(birthdays_));
  lat_ = platform::loadSetting(kLatKey, static_cast<int>(fx::kHomeLat * 1e6)) / 1e6;
  lon_ = platform::loadSetting(kLonKey, static_cast<int>(fx::kHomeLon * 1e6)) / 1e6;
  utcOffset_ = platform::loadSetting(kUtcKey, -420);  // Boise in winter until the phone says otherwise
  if (platform::loadText(kSetsKey, setsText, sizeof(setsText))) sets_.parse(setsText);
  platform::loadText(kFlightKey, flight_, sizeof(flight_));
  platform::loadText(kWifiKey, wifi_, sizeof(wifi_));
  flightWatch_.reset();

  info_.crew = &crew_;
  info_.roster = &roster_;
  info_.ears = &ears_;
  info_.dance = &dance_;
  info_.sets = &sets_;
  info_.flight = flight_;
  info_.timers = &timers_;
  info_.bounces = &bounces_;
  info_.tally = &tally_;
  info_.meet = meet_;

  // The phone finds the watch by this name.
  platform::loadText(kBtNameKey, btChosen_, sizeof(btChosen_));
  std::snprintf(lastName_, sizeof(lastName_), "%s", name);
  makeDeviceName(lastName_);
}

void Party::makeDeviceName(const char* name) {
  uint8_t id[6];
  platform::crewId(id);
  fx::bluetoothName(PUCK_BLUETOOTH_PREFIX, btChosen_, name, fx::kDefaultName, id, deviceName_, sizeof(deviceName_));
  std::snprintf(info_.puckName, sizeof(info_.puckName), "%s", deviceName_);  // for the clock (update 56)
}

void Party::setBluetoothName(const char* chosen) {
  fx::cleanBluetoothName(chosen, btChosen_, sizeof(btChosen_));
  platform::saveText(kBtNameKey, btChosen_);
  makeDeviceName(lastName_);
  if (phoneStarted_) platform::phoneRename(deviceName_);
}

void Party::nameChanged(const char* name) {
  std::snprintf(lastName_, sizeof(lastName_), "%s", name);
  char before[sizeof(deviceName_)];
  std::memcpy(before, deviceName_, sizeof(before));
  makeDeviceName(lastName_);
  if (phoneStarted_ && std::strcmp(before, deviceName_) != 0) platform::phoneRename(deviceName_);
}

void Party::startPhone() {
  if (info_.phoneOn && !phoneStarted_) {
    platform::phoneStart(deviceName_);
    phoneStarted_ = true;
  }
}

// ------------------------------------------------------------ settings ---

void Party::setSilent(bool on) {
  info_.silent = on;
  platform::saveSetting(kSilentKey, on ? 1 : 0);
  if (on) alertFor_ = 0.0f;
}

void Party::setPhoneOn(bool on) {
  if (on == info_.phoneOn) return;
  info_.phoneOn = on;
  platform::saveSetting(kPhoneKey, on ? 1 : 0);
  if (on) {
    if (radiosAllowed_ && !phoneStarted_) {
      platform::phoneStart(deviceName_);
      phoneStarted_ = true;
    }
  } else if (phoneStarted_) {
    platform::phoneStop();
    phoneStarted_ = false;
  }
}

void Party::setWifiAllowed(bool on) {
  info_.wifiAllowed = on;
  platform::saveSetting(kWifiOnKey, on ? 1 : 0);
}

void Party::setLightTheme(bool on) {
  info_.lightTheme = on;
  platform::saveSetting(kLightKey, on ? 1 : 0);
}

void Party::setBackdrop(int backdrop) {
  info_.backdrop = backdrop >= 0 && backdrop < os::kBackdropCount ? backdrop : 0;
  platform::saveSetting(kBackdropKey, info_.backdrop);
}

void Party::setPalette(int palette) {
  info_.palette = palette >= 0 && palette < os::kPaletteCount ? palette : 0;
  platform::saveSetting(kPaletteKey, info_.palette);
}

void Party::setClock24(bool on) {
  info_.clock24 = on;
  platform::saveSetting(kClock24Key, on ? 1 : 0);
}

void Party::setEarAlerts(bool on) {
  earAlerts_ = info_.earAlerts = on;
  platform::saveSetting(kEarWarnKey, on ? 1 : 0);
}

void Party::setSync(bool on) {
  crew_.setSync(on);
  platform::saveSetting(kSyncKey, on ? 1 : 0);
  crewSendIn_ = 0.0f;
}

void Party::setFallAlert(bool on) {
  info_.fallAlert = on;
  platform::saveSetting(kFallKey, on ? 1 : 0);
  fall_.reset();
}

void Party::setCrewAlerts(bool on) {
  info_.crewAlerts = on;
  platform::saveSetting(kCrewAlertsKey, on ? 1 : 0);
}

void Party::setFeatureField(Feature feature, bool on) {
  switch (feature) {
    case Feature::SwarmCues: info_.swarmCues = on; break;
    case Feature::HelpButton: info_.helpButton = on; break;
    case Feature::LostScreen: info_.lostScreen = on; break;
    case Feature::WaterReminder: info_.waterReminder = on; break;
    case Feature::EasterEggs: info_.easterEggs = on; break;
    case Feature::FollowLeader: info_.followLeader = on; break;
    case Feature::FlashlightKey: info_.flashlightKey = on; break;
    case Feature::LostLock: info_.lostLock = on; break;
    case Feature::AutoLock: info_.autoLock = on; break;
    case Feature::RampageCues: info_.rampageCues = on; break;
    case Feature::Mistletoe: info_.mistletoe = on; break;
    case Feature::SpicyDares: info_.spicyDares = on; break;
    case Feature::NewYear: info_.newYearPopUp = on; break;
    case Feature::PetSounds: info_.petSounds = on; break;
    case Feature::MeditationBell: info_.meditationBell = on; break;
    case Feature::DjBooth: info_.djBooth = on; break;
    case Feature::NameOnClock: info_.nameOnClock = on; break;
    case Feature::FastCharge: info_.fastCharge = on; break;  // Party::update applies it
    case Feature::TopButtonsSleep: info_.topButtonsSleep = on; break;  // update 61, App reads it
    case Feature::CalmScreens: info_.calmScreens = on; break;  // update 69, App reads it
    case Feature::NewYearOpen: info_.newYearOpen = on; break;  // update 72, App reads it
    case Feature::AlertBuzz:  // update 65
      info_.alertBuzz = on;
      buzz::setOn(on);
      break;
    case Feature::PortPower:
      // Update 53: nothing uses the accessory port yet, so its 5 V stays off
      // unless switched on in Features (the boost behind it costs battery).
      info_.portPower = on;
      platform::setPortPower(on);
      break;
  }
}

void Party::setFeature(Feature feature, bool on) {
  setFeatureField(feature, on);
  platform::saveSetting(kFeatureKeys[static_cast<int>(feature)], on ? 1 : 0);
  if (feature == Feature::SwarmCues && !on) info_.cue = 0;
  if (feature == Feature::RampageCues && !on && fx::isRampageCue(info_.cue)) info_.cue = 0;
  if (feature == Feature::HelpButton && !on && info_.helpOn) toggleHelp();
  if (feature == Feature::LostScreen && !on && info_.lostMode) found();
}

// Hands the beat settings to every beat tracker and to the microphone.
void Party::applyBeat(int sensitivity, bool deepBass, bool keepTime) {
  if (sensitivity < 1 || sensitivity > fx::kBeatSensitivityLevels) sensitivity = fx::kBeatSensitivityNormal;
  info_.beatSensitivity = sensitivity;
  info_.deepBass = deepBass;
  info_.keepTime = keepTime;
  fx::beatTuning().sensitivity = sensitivity;
  fx::beatTuning().keepTime = keepTime;
  platform::setDeepBass(deepBass);
}

void Party::setBeatSensitivity(int level) {
  applyBeat(level, info_.deepBass, info_.keepTime);
  platform::saveSetting(kBeatSensKey, info_.beatSensitivity);
}

void Party::setDeepBass(bool on) {
  applyBeat(info_.beatSensitivity, on, info_.keepTime);
  platform::saveSetting(kDeepBassKey, on ? 1 : 0);
}

void Party::setKeepTime(bool on) {
  applyBeat(info_.beatSensitivity, info_.deepBass, on);
  platform::saveSetting(kKeepTimeKey, on ? 1 : 0);
}

void Party::setBatterySaver(bool on) {
  info_.batterySaver = on;
  platform::saveSetting(kSaverKey, on ? 1 : 0);
}

void Party::setPartyNight(bool on) {
  if (on == info_.partyNight) return;
  if (on) {
    const int before = (info_.silent ? 1 : 0) | (info_.fallAlert ? 2 : 0) | (info_.crewAlerts ? 4 : 0) |
                       (info_.alertBuzz ? 8 : 0) | (info_.batterySaver ? 16 : 0) | (info_.autoLock ? 32 : 0);
    platform::saveSetting(kPartyNightPrevKey, before);
    if (info_.silent) setSilent(false);
    if (!info_.fallAlert) setFallAlert(true);
    if (!info_.crewAlerts) setCrewAlerts(true);
    if (!info_.alertBuzz) setFeature(Feature::AlertBuzz, true);
    if (!info_.batterySaver) setBatterySaver(true);
    if (!info_.autoLock) setFeature(Feature::AutoLock, true);  // locks only once a lock code is set
  } else {
    const int before = platform::loadSetting(kPartyNightPrevKey, 2 | 4 | 8 | 16);
    if (info_.silent != ((before & 1) != 0)) setSilent((before & 1) != 0);
    if (info_.fallAlert != ((before & 2) != 0)) setFallAlert((before & 2) != 0);
    if (info_.crewAlerts != ((before & 4) != 0)) setCrewAlerts((before & 4) != 0);
    if (info_.alertBuzz != ((before & 8) != 0)) setFeature(Feature::AlertBuzz, (before & 8) != 0);
    if (info_.batterySaver != ((before & 16) != 0)) setBatterySaver((before & 16) != 0);
    if (info_.autoLock != ((before & 32) != 0)) setFeature(Feature::AutoLock, (before & 32) != 0);
  }
  info_.partyNight = on;
  platform::saveSetting(kPartyNightKey, on ? 1 : 0);
  platform::logf("party night %s", on ? "on" : "off");
}

// "Name|phone|email|camp" into its four parts.
void Party::loadLost() {
  if (!platform::loadText(kLostKey, lost_, sizeof(lost_))) lost_[0] = '\0';
  splitLost();
}

// "name|phone|email|camp" into its four parts.
void Party::splitLost() {
  const char* p = lost_;
  for (int i = 0; i < 4; ++i) {
    const char* bar = std::strchr(p, '|');
    const size_t n = bar != nullptr ? static_cast<size_t>(bar - p) : std::strlen(p);
    std::snprintf(lostFields_[i], sizeof(lostFields_[i]), "%.*s", static_cast<int>(n), p);
    p = bar != nullptr ? bar + 1 : p + n;
  }
  info_.lostName = lostFields_[0];
  info_.lostPhone = lostFields_[1];
  info_.lostEmail = lostFields_[2];
  info_.lostCamp = lostFields_[3];
}

// The sessions are kept one to a setting, the newest in slot (total - 1) % 40.
void Party::loadBounces() {
  bounceTotal_ = platform::loadSetting(kBounceCountKey, 0);
  bounces_.clear();
  const int first = bounceTotal_ > fx::BounceLog::kMax ? bounceTotal_ - fx::BounceLog::kMax : 0;
  for (int n = first; n < bounceTotal_; ++n) {
    char key[8], text[96];
    std::snprintf(key, sizeof(key), "bs%d", n % fx::BounceLog::kMax);
    fx::BounceSession session;
    if (platform::loadText(key, text, sizeof(text)) && fx::decodeSession(text, &session)) bounces_.add(session);
  }
}

void Party::saveBounce(int newestFirst) {
  if (newestFirst < 0 || newestFirst >= bounces_.count()) return;
  char key[8], text[96];
  std::snprintf(key, sizeof(key), "bs%d", (bounceTotal_ - 1 - newestFirst) % fx::BounceLog::kMax);
  fx::encodeSession(bounces_.session(newestFirst), text, sizeof(text));
  platform::saveText(key, text);
}

void Party::saveTally() {
  int64_t now = 0;
  if (!platform::clockNow(&now)) now = 0;
  char text[64];
  std::snprintf(text, sizeof(text), "%d,%d,%d,%d,%lld", tally_.water, tally_.drinks, tally_.given, tally_.got,
                static_cast<long long>(now));
  platform::saveText(kTallyKey, text);
}

void Party::phoneAlert(const char* text) {
  if (!info_.phoneConnected) return;
  char line[80];
  std::snprintf(line, sizeof(line), "alert %s", text);
  platform::phoneWrite(line);
}

void Party::toggleHelp() {
  crew_.setHelp(!crew_.help());
  info_.helpOn = crew_.help();
  radioFor_ = kRadioAfterNews;
  crewSendIn_ = 0.0f;
  platform::logf(info_.helpOn ? "help asked for" : "help called off");
  phoneAlert(info_.helpOn ? "You asked your crew for help" : "Help called off");
}

void Party::found() {
  if (!info_.lostMode || info_.locked) return;
  info_.lostMode = false;
  crew_.setLost(false);
  sinceFall_ = -1.0f;
}

void Party::lock() {
  if (info_.locked || !info_.lockCodeSet) return;
  info_.locked = true;
  codeEntry_.reset();
  info_.lockPresses = 0;
  platform::saveSetting(kLockedKey, 1);
  platform::logf("locked");
  phoneAlert("Your " PUCK_WORD " locked itself");
}

void Party::unlock() {
  if (!info_.locked) return;
  info_.locked = false;
  info_.lockPresses = 0;
  info_.lockHint = 0.0f;
  platform::saveSetting(kLockedKey, 0);
  platform::logf("unlocked");
  found();
  still_.reset();
  sincePhone_ = 0.0f;
  showAlert("UNLOCKED", "Welcome back", fx::hsv565(0.33f, 0.8f, 1.0f));
}

void Party::lockPress(char button) {
  if (!info_.locked) return;
  info_.lockHint = 4.0f;
  if (codeEntry_.press(button, lockCode_)) {
    unlock();
    return;
  }
  info_.lockPresses = static_cast<int>(codeEntry_.count());
}

const char* Party::wifiName(char* out, size_t size) const {
  const char* bar = std::strchr(wifi_, '|');
  const size_t n = bar != nullptr ? static_cast<size_t>(bar - wifi_) : std::strlen(wifi_);
  std::snprintf(out, size, "%.*s", static_cast<int>(n), wifi_);
  return out;
}

void Party::update(float dt, const Pattern& showing, uint16_t patternIndex, const char* name, float rms,
                   const fx::Vec3& gravity) {
  time_ += dt;
  asks_ = Asks();
  info_.justLanded = false;
  statusPattern_ = patternIndex;

  listenToPhone(name);
  runSafety(dt, gravity);
  radioFor_ -= dt;
  runCrew(dt,
          crew_.sync() || showing.usesCrew() || info_.crewAlerts || info_.helpOn || info_.lostMode ||
              crew_.leading() || crew_.potato().playing() || radioFor_ > 0.0f,
          name);
  hearCrew(dt);
  runSwarm(dt, patternIndex);
  if (info_.cue != 0) {
    info_.cueAge += dt;
    info_.cueRank = crew_.rank();
    info_.cueSize = crew_.size();
    if (info_.cueAge > fx::cueLength(static_cast<fx::Cue>(info_.cue), info_.cueSize)) info_.cue = 0;
  }
  if (cueOpen_ >= 0) {
    asks_.pattern = cueOpen_;
    cueOpen_ = -1;
  }

  if (rms >= 0.0f) {
    ears_.update(dt, rms);
    // A warning each time another half of the night's safe dose is used,
    // and when it has been very loud for a while.
    if (earAlerts_ && ears_.dose() >= earWarnedAt_ + 0.5f) {
      earWarnedAt_ = std::floor(ears_.dose() * 2.0f) * 0.5f;
      char line[40];
      std::snprintf(line, sizeof(line), "%d%% of tonight's safe dose", static_cast<int>(earWarnedAt_ * 100.0f));
      showAlert("EAR CHECK", line, fx::hsv565(0.08f, 0.9f, 1.0f));
    }
    loudFor_ = ears_.level() >= 105.0f ? loudFor_ + dt : 0.0f;
    if (earAlerts_ && loudFor_ > 20.0f) {
      loudFor_ = -600.0f;  // not again for ten minutes
      showAlert("REALLY LOUD", "Earplugs time?", fx::hsv565(0.0f, 0.9f, 1.0f));
    }
  }
  dance_.update(dt, gravity);

  info_.battery = platform::batteryPercent(&info_.charging);
  updateBatteryRun(dt);
  // Fast charge (update 58): 425 mA only while plugged in and below 80%.
  if (fx::fastChargeUpdate(fastCharge_, info_.fastCharge, info_.charging, info_.battery, dt)) {
    platform::setFastCharge(fastCharge_.fast);
  }
  info_.fastCharging = fastCharge_.fast;
  info_.phoneConnected = info_.phoneOn && platform::phoneConnected();

  int64_t utc = 0;
  info_.timeKnown = platform::clockNow(&utc);
  if (info_.timeKnown) {
    const int64_t local = utc + static_cast<int64_t>(utcOffset_) * 60;
    info_.local = fx::localTimeOf(local);
    info_.localSeconds = local;
    info_.minuteOfWeek = fx::minuteOfWeek(local);
    info_.hour = (info_.minuteOfWeek / 60) % 24;
    info_.minute = info_.minuteOfWeek % 60;
  }

  runFlight(dt, showing.usesInternet());
  runSky();
  runRampage(dt);
  runNewYear(dt);

  // Timers run whatever is showing.
  if (timers_.update(dt) > 0) {
    while (const char* who = timers_.nextDone()) {
      char line[40];
      std::snprintf(line, sizeof(line), "%s", who);
      showAlert(line, "Time's up!", fx::hsv565(0.12f, 0.9f, 1.0f));
      buzzFor(fx::Buzz::Alarm);
      std::snprintf(line, sizeof(line), "Timer: %s, time's up", who);
      phoneAlert(line);
    }
  }
  if (timers_.changed()) {
    char text[600];
    timers_.save(text, sizeof(text), info_.timeKnown ? utc : 0);
    platform::saveText(kTimersKey, text);
    timers_.saved();
  }

  // A reminder to drink water, once the tally is in use.
  sinceWater_ += dt;
  if (info_.waterReminder && tally_.water + tally_.drinks > 0 && sinceWater_ > waterNagIn_) {
    waterNagIn_ = sinceWater_ + 3600.0f;
    showAlert("WATER?", "An hour since the last one", fx::hsv565(0.55f, 0.8f, 1.0f));
  }

  // Easter egg: eleven watches together.
  if (crew_.count() >= 10 && !crowd11_) {
    crowd11_ = true;
    showAlert("THIS ONE", "GOES TO 11", fx::hsv565(0.0f, 0.9f, 1.0f));
  } else if (crew_.count() < 8) {
    crowd11_ = false;
  }

  for (int i = 0; i < info_.inboxCount; ++i) info_.inbox[i].age += dt;
  if (info_.strobe > 0.0f) info_.strobe -= dt;

  if (const char* caller = crew_.newCall()) {
    char line[40];
    std::snprintf(line, sizeof(line), "%s", caller);
    showAlert(line, "is looking for the crew!", fx::hsv565(0.83f, 0.8f, 1.0f));
    buzzFor(fx::Buzz::Long);
  }
  if (alertFor_ > 0.0f) alertFor_ -= dt;
  if (info_.silent && !urgent_) alertFor_ = 0.0f;
}

// A swarm cue, started here or by the crew: show it, and open the app it
// asks for.
void Party::playCue(int cue, int hue, float age, const char* from) {
  if (cue <= 0 || cue > fx::kCueCount || info_.locked) return;
  if (fx::isRampageCue(cue) && !info_.rampageCues) return;
  if (fx::isDjCue(cue)) {
    // The DJ booth: open a show, or pass a live command to the DJ shows.
    // Nothing is drawn over the screen.
    if (!info_.djBooth || info_.lostMode) return;
    if (cue == static_cast<int>(fx::Cue::Show)) {
      if (hue >= 0 && static_cast<size_t>(hue) < allPatterns().size()) cueOpen_ = hue;
    } else {
      info_.djCommand = hue;
      ++info_.djCount;
    }
    platform::logf("dj booth: %s %d from %s", cue == static_cast<int>(fx::Cue::Show) ? "show" : "command", hue, from);
    return;
  }
  std::snprintf(cueFrom_, sizeof(cueFrom_), "%s", from);
  info_.cue = cue;
  info_.cueHue = hue;
  info_.cueAge = age;
  info_.cueFrom = cueFrom_;
  info_.cueRank = crew_.rank();
  info_.cueSize = crew_.size();
  if (info_.lostMode) return;
  if (cue == static_cast<int>(fx::Cue::Lighters)) cueOpen_ = static_cast<int>(kLighterApp);
  if (cue == static_cast<int>(fx::Cue::Bees)) cueOpen_ = static_cast<int>(kBeesApp);
}

void Party::changedPattern(uint16_t pattern) {
  pattern = static_cast<uint16_t>(crewPatternId(pattern));
  crew_.changedPattern(pattern);
  crewSendIn_ = 0.0f;  // tell the crew at once
  // Changing pattern by hand while following leaves the leader, until they
  // lead again.
  const int leader = crew_.leader();
  if (leader >= 0 && !crew_.leading() && crew_.member(leader).pattern != pattern) {
    declinedLeader_ = fx::idHash(crew_.member(leader).id);
    declinedLeads_ = crew_.member(leader).leads;
  }
}

uint32_t Party::seed() {
  uint32_t h = platform::millis() * 2654435761u;
  return h ^ fx::idHash(ownId_) ^ (h >> 15);
}

// The swarm, which runs whatever is showing: the firefly clock, following the
// leader, and the hot potato's end.
void Party::runSwarm(float dt, uint16_t patternIndex) {
  const uint16_t shared = static_cast<uint16_t>(crewPatternId(patternIndex));
  crew_.setShowing(shared);
  if (patternIndex != lastShowing_) {
    if (crew_.leading()) crewSendIn_ = 0.0f;  // followers hear at once
    lastShowing_ = patternIndex;
  }

  // Fireflies: pulled toward the friends showing Fireflies too.
  float others[fx::Crew::kMaxMembers];
  int n = 0;
  for (int i = 0; i < crew_.count(); ++i) {
    const fx::CrewMember& m = crew_.member(i);
    if (m.pattern != kFirefliesApp || m.sinceHeard > 3.0f) continue;
    const float p = m.phase + m.sinceHeard / fx::FireflyClock::kPeriod;  // where it will be by now
    others[n++] = p - std::floor(p);
  }
  info_.fireflyBlink = firefly_.update(dt, others, n);
  info_.fireflyPhase = firefly_.phase();
  crew_.setPhase(firefly_.phase());

  // Follow the leader.
  info_.leader = crew_.leader();
  info_.leading = crew_.leading();
  info_.following = false;
  if (info_.leader >= 0 && !info_.leading && info_.followLeader && info_.swarmCues && !info_.lostMode) {
    const fx::CrewMember& lead = crew_.member(info_.leader);
    const bool declined = fx::idHash(lead.id) == declinedLeader_ && lead.leads == declinedLeads_;
    if (!declined) {
      info_.following = true;
      if (lead.pattern != shared && lead.pattern < allPatterns().size()) asks_.follow = lead.pattern;
    }
  }

  // Hot potato: the moment it burns someone.
  const fx::Potato& potato = crew_.potato();
  if (potato.game == potatoGame_ && potatoPlaying_ && !potato.playing() && info_.swarmCues) {
    const char* who = crew_.potatoHolder();
    char line[40];
    const bool coal = patternIndex == kCoalApp;  // the same game, dressed as a lump of coal
    const char* thing = coal ? "the coal" : "the hot potato";
    if (std::strcmp(who, "You") == 0) {
      std::snprintf(line, sizeof(line), "You got %s!", thing);
    } else {
      std::snprintf(line, sizeof(line), "%s got %s!", who[0] != '\0' ? who : "Someone", thing);
    }
    showAlert(coal ? "NAUGHTY!" : "BOOM!", line, fx::hsv565(0.05f, 0.95f, 1.0f));
    buzzFor(fx::Buzz::Long);
  }
  potatoGame_ = potato.game;
  potatoPlaying_ = potato.playing();
}

void Party::afterFrame() {
  if (info_.toggleSync) {
    setSync(!crew_.sync());
  }
  if (info_.callCrew) {
    crew_.call();
    crewSendIn_ = 0.0f;
  }
  if (info_.toggleHelp) toggleHelp();
  if (info_.shoutMember >= 0) {
    crew_.shout(info_.shoutMember);
    radioFor_ = kRadioAfterNews;
    crewSendIn_ = 0.0f;
  }
  if (info_.noteMember >= -1) {
    crew_.sendNote(info_.noteMember, info_.noteIndex);
    radioFor_ = kRadioAfterNews;
    crewSendIn_ = 0.0f;
  }
  if (info_.funChanged) crew_.setFun(info_.funLevel);
  if (info_.sendCue > 0) startCue(info_.sendCue, info_.sendCueHue);
  if (info_.toggleLead) {
    crew_.setLeading(!crew_.leading());
    info_.leading = crew_.leading();
    crewSendIn_ = 0.0f;
  }
  if (info_.followAgain) declinedLeader_ = 0;
  if (info_.startPotato) {
    crew_.startPotato(seed());
    crewSendIn_ = 0.0f;
  }
  if (info_.throwPotato && crew_.throwPotato(seed())) {
    crewSendIn_ = 0.0f;
    cueBurst_ = 2;  // a throw must not be missed
  }
  if (info_.moodChanged) {
    crew_.setMood(info_.mood);
    platform::saveSetting(kMoodKey, info_.mood);
    crewSendIn_ = 0.0f;
  }
  crew_.setBpm(info_.bpm);
  info_.bpm = 0;
  info_.toggleLead = info_.followAgain = info_.startPotato = info_.throwPotato = info_.moodChanged = false;
  if (info_.tallyChanged) {
    if (info_.tally->water > 0) {
      sinceWater_ = 0.0f;
      waterNagIn_ = 3600.0f;
    }
    saveTally();
  }
  if (info_.bounceAdded && bounces_.count() > 0) {
    // A new session: it takes the next slot.
    ++bounceTotal_;
    platform::saveSetting(kBounceCountKey, bounceTotal_);
    saveBounce(0);
  }
  if (info_.bounceSaved >= 0) saveBounce(info_.bounceSaved);
  info_.bounceAdded = false;
  info_.toggleSync = info_.callCrew = info_.toggleHelp = false;
  info_.timersChanged = info_.tallyChanged = info_.funChanged = false;
  info_.shoutMember = -1;
  info_.noteMember = -2;
  info_.bounceSaved = -1;
  info_.sendCue = 0;
}

// This watch starts a swarm cue: the crew is told at once, a few times over.
void Party::startCue(int cue, int hue) {
  crew_.startCue(static_cast<uint8_t>(cue), static_cast<uint8_t>(hue));
  radioFor_ = kRadioAfterNews;
  crewSendIn_ = 0.0f;
  cueBurst_ = 3;
  playCue(cue, hue, 0.0f, "You");
}

// ------------------------------------------------------------ safety ---

// The fall alert and lost mode.
void Party::runSafety(float dt, const fx::Vec3& gravity) {
  // Party mode: left still with no phone for the chosen minutes, it locks.
  sincePhone_ = info_.phoneConnected ? 0.0f : sincePhone_ + dt;
  if (info_.lockHint > 0.0f) info_.lockHint -= dt;
  if (info_.autoLock && info_.lockCodeSet && !info_.lostMode &&
      fx::autoLockDue(still_.seconds(), sincePhone_, info_.autoLockMinutes)) {
    info_.lostMode = true;
    info_.lostByFall = false;
    crew_.setLost(true);
    platform::logf("party mode: lost mode");
    lock();
  }
  if (info_.fallAlert && fall_.update(dt, gravity)) {
    platform::logf("fall");
    crew_.fell();
    radioFor_ = kRadioAfterNews;
    crewSendIn_ = 0.0f;
    sinceFall_ = 0.0f;
    still_.reset();
    phoneAlert("Your " PUCK_WORD " fell!");
  }
  still_.update(dt, gravity);
  if (sinceFall_ >= 0.0f) {
    sinceFall_ += dt;
    if (info_.lostScreen && still_.seconds() > kLostAfter && !info_.lostMode) {
      info_.lostMode = true;
      info_.lostByFall = true;
      crew_.setLost(true);
      platform::logf("lost mode");
      if (info_.lostLock) lock();
    }
    // Picked up and worn again within the minute: it wasn't lost.
    if (!info_.lostMode && sinceFall_ > 5.0f && still_.seconds() < 0.5f && sinceFall_ > kLostAfter + 5.0f) {
      sinceFall_ = -1.0f;
    }
  }
}

void Party::addToInbox(const char* name, const char* text) {
  for (int i = PartyInfo::kInbox - 1; i > 0; --i) info_.inbox[i] = info_.inbox[i - 1];
  InboxNote& n = info_.inbox[0];
  std::snprintf(n.name, sizeof(n.name), "%s", name);
  std::snprintf(n.text, sizeof(n.text), "%s", text);
  n.age = 0.0f;
  if (info_.inboxCount < PartyInfo::kInbox) ++info_.inboxCount;
}

// What the crew said. Calls for help get through even when silent.
void Party::hearCrew(float dt) {
  fx::CrewEvent e;
  char line[48];
  while (crew_.nextEvent(&e)) {
    switch (e.kind) {
      case fx::CrewEvent::Kind::Fell:
        std::snprintf(line, sizeof(line), "%s's " PUCK_WORD, e.name);
        showAlert(line, "fell! Find shows how close", fx::hsv565(0.08f, 0.9f, 1.0f));
        buzzFor(fx::Buzz::Long);
        std::snprintf(line, sizeof(line), "%s's " PUCK_WORD " fell", e.name);
        phoneAlert(line);
        break;
      case fx::CrewEvent::Kind::Shout:
        info_.strobe = kStrobeSeconds;
        buzzFor(fx::Buzz::Alarm);
        break;
      case fx::CrewEvent::Kind::Note:
        addToInbox(e.name, e.text);
        showAlert(e.name, e.text, fx::hsv565(0.50f, 0.8f, 1.0f));
        std::snprintf(line, sizeof(line), "%s: %s", e.name, e.text);
        phoneAlert(line);
        break;
      case fx::CrewEvent::Kind::Meet:
        std::snprintf(meet_, sizeof(meet_), "%s", e.text);
        std::snprintf(line, sizeof(line), "Meet: %s", e.text);
        addToInbox(e.name, line);
        showAlert("MEET UP", e.text, fx::hsv565(0.75f, 0.7f, 1.0f));
        phoneAlert(line);
        break;
      case fx::CrewEvent::Kind::Help:
        helpAlertIn_ = 0.0f;
        std::snprintf(line, sizeof(line), "%s needs help", e.name);
        phoneAlert(line);
        break;
      case fx::CrewEvent::Kind::HelpOver:
        showAlert(e.name, "is OK now", fx::hsv565(0.33f, 0.7f, 1.0f));
        break;
      case fx::CrewEvent::Kind::Cue:
        if (!info_.silent && info_.swarmCues) playCue(e.cue, e.cueArg, e.cueAge, e.name);
        break;
    }
  }
  // While anyone needs help, say so every few seconds, with how close.
  helpAlertIn_ -= dt;
  for (int i = 0; i < crew_.count(); ++i) {
    const fx::CrewMember& m = crew_.member(i);
    if (!m.help || helpAlertIn_ > 0.0f) continue;
    helpAlertIn_ = kHelpEvery;
    std::snprintf(line, sizeof(line), "%s NEEDS HELP", m.name);
    char where[40];
    std::snprintf(where, sizeof(where), "%s - open Find", fx::closenessName(fx::closenessOf(m.rssi)));
    showAlert(line, where, fx::hsv565(0.0f, 1.0f, 1.0f));
    urgent_ = true;
    buzzFor(fx::Buzz::Alarm, true);
  }
}

// --------------------------------------------------------------- sky ---

// Sunrise, sunset, the moon and the special days, worked out once a minute.
// Santa Rampage: who in the crew has been seen tonight, and a warning ten
// minutes before the sleigh leaves each bar.
void Party::runRampage(float dt) {
  roster_.update(dt, crew_);
  if (info_.timeKnown) {
    int stop = 0;
    if (lastLocal_ != 0 && info_.rampageCues && fx::sleighWarning(lastLocal_, info_.localSeconds, 10, &stop)) {
      char line[40];
      std::snprintf(line, sizeof(line), "Next: %s", fx::routeStop(stop + 1).name);
      showAlert("Sleigh leaves in 10!", line, fx::hsv565(0.98f, 0.9f, 1.0f));
    }
    lastLocal_ = info_.localSeconds;
  }
}

// New Year's Eve: the last ten seconds and the first minute of the year
// over every screen (App::drawNewYear), on every Puck whose clock is set.
void Party::runNewYear(float dt) {
  info_.newYearCount = -1;
  if (info_.newYearCheer > 0.0f) {
    info_.newYearCheer -= dt;
    info_.newYearSince += dt;
  }
  if (!info_.timeKnown) return;
  if (info_.localSeconds != nySecond_) {
    nySecond_ = info_.localSeconds;
    info_.newYearFrac = 0.0f;
  } else {
    info_.newYearFrac += dt;
    if (info_.newYearFrac > 0.999f) info_.newYearFrac = 0.999f;
  }
  const fx::NewYearStatus s = fx::newYearStatus(info_.localSeconds);
  info_.newYearYear = s.year;
  // Update 72: New Year on the home menu on the 31st and the 1st, the time
  // left on the clock on the 31st, and the app opening itself at 11:50 pm.
  {
    const fx::LocalTime& lt = info_.local;
    info_.newYearDays = (lt.month == 12 && lt.day == 31) || (lt.month == 1 && lt.day == 1);
    const bool eve = s.phase == fx::NewYearStatus::Phase::Counting && s.secondsLeft <= 86400;
    info_.newYearLeft = eve ? s.secondsLeft : -1;
    if (!eve || s.secondsLeft > 600) {
      nyOpened_ = false;
    } else if (!nyOpened_ && s.secondsLeft > 11) {
      nyOpened_ = true;
      if (info_.newYearOpen && !info_.silent) ++info_.newYearOpenCount;
    }
  }
  if (!info_.newYearPopUp) {
    info_.newYearCheer = 0.0f;
    nyLast_ = info_.localSeconds;
    return;
  }
  if (s.phase == fx::NewYearStatus::Phase::Counting && s.secondsLeft <= 10) {
    info_.newYearCount = static_cast<int>(s.secondsLeft);
  }
  if (nyLast_ != 0 && fx::newYearStruck(nyLast_, info_.localSeconds)) {
    info_.newYearCheer = kNewYearCheer;
    info_.newYearSince = 0.0f;
  }
  nyLast_ = info_.localSeconds;
}

void Party::runSky() {
  if (!info_.timeKnown || info_.minute == skyMinute_) return;
  skyMinute_ = info_.minute;
  const fx::LocalTime& t = info_.local;
  const int now = t.hour * 60 + t.minute;
  int rise = 0, set = 0;
  info_.sunKnown = fx::sunTimes(t.year, t.month, t.day, lat_, lon_, utcOffset_, &rise, &set);
  if (info_.sunKnown) {
    if (now < rise) {
      info_.sunRiseNext = true, info_.sunAt = rise, info_.sunMinutes = rise - now;
    } else if (now < set) {
      info_.sunRiseNext = false, info_.sunAt = set, info_.sunMinutes = set - now;
    } else {
      info_.sunRiseNext = true, info_.sunAt = rise, info_.sunMinutes = rise + 24 * 60 - now;
    }
  }
  int64_t utc = 0;
  if (platform::clockNow(&utc)) info_.moon = fx::moonPhase(utc);
  const bool wasBirthday = birthday_[0] != '\0';
  if (!fx::birthdayToday(birthdays_, t.month, t.day, birthday_, sizeof(birthday_))) birthday_[0] = '\0';
  info_.birthday = birthday_;
  if (birthday_[0] != '\0' && !wasBirthday) {
    showAlert("HAPPY BIRTHDAY", birthday_, fx::hsv565(0.90f, 0.7f, 1.0f));
  }
  info_.burnNight = info_.easterEggs && fx::isBurnNight(t.year, t.month, t.day);
  info_.july4 = info_.easterEggs && t.month == 7 && t.day == 4;
}

// ---------------------------------------------------------------- crew ---

void Party::startCrewRadio() {
  if (!radiosAllowed_ || crewRadio_) return;
  crewRadio_ = platform::crewStart();
  radioOtherCrews_ = radioUnreadable_ = 0;
  platform::logf(crewRadio_ ? "crew radio on" : "crew radio would not start");
}

void Party::runCrew(float dt, bool wanted, const char* name) {
  wanted = wanted && radiosAllowed_;
  if (wanted && !crewRadio_) {
    crewRadio_ = platform::crewStart();
    radioOtherCrews_ = radioUnreadable_ = 0;
    platform::logf(crewRadio_ ? "crew radio on" : "crew radio would not start");
  } else if (!wanted && crewRadio_) {
    platform::crewStop();
    crewRadio_ = false;
    platform::logf("crew radio off");
  }
  crew_.update(dt);
  const platform::CrewRadioStats stats = platform::crewStats();
  info_.crewCode = crewCode_;
  info_.radioOn = stats.on;
  info_.radioChannel = stats.channel;
  info_.radioSent = stats.sent;
  info_.radioFailed = stats.failed;
  info_.radioOut = stats.out;
  info_.radioAwake = stats.awake;
  info_.radioHeard = stats.heard;
  info_.radioOtherCrews = radioOtherCrews_;
  info_.radioUnreadable = radioUnreadable_;
  if (!crewRadio_) return;

  uint8_t data[fx::kCrewPacketMax], from[6];
  int rssi = 0;
  for (int i = 0; i < 16; ++i) {
    const size_t n = platform::crewReceive(data, sizeof(data), from, &rssi);
    if (n == 0) break;
    fx::CrewMessage message;
    if (!fx::decodeCrew(data, n, &message)) {
      ++radioUnreadable_;
    } else if (!crew_.hear(from, rssi, message) && message.crew != fx::crewHash(crewCode_)) {
      ++radioOtherCrews_;
    }
  }
  crewSendIn_ -= dt;
  if (crewSendIn_ <= 0.0f) {
    crewSendIn_ = kCrewSendEvery;
    if (cueBurst_ > 0) {
      --cueBurst_;
      crewSendIn_ = 0.15f;
    }
    const size_t n = fx::encodeCrew(crew_.message(name), data, sizeof(data));
    platform::crewSend(data, n);
  }
}

// -------------------------------------------------------------- flight ---

void Party::runFlight(float dt, bool wanted) {
  info_.wifiSetUp = wifi_[0] != '\0';
  phonePlaneAge_ += dt;
  info_.viaPhone = phonePlaneAge_ < kPhonePlaneFresh;
  // The phone's positions save the watch its Wi-Fi, and the phone its hotspot.
  wanted = wanted && radiosAllowed_ && info_.wifiSetUp && info_.wifiAllowed && !info_.viaPhone;
  if (wanted && !wifiOn_) {
    char ssid[64];
    const char* bar = std::strchr(wifi_, '|');
    const size_t n = bar != nullptr ? static_cast<size_t>(bar - wifi_) : std::strlen(wifi_);
    std::snprintf(ssid, sizeof(ssid), "%.*s", static_cast<int>(n), wifi_);
    platform::wifiStart(ssid, bar != nullptr ? bar + 1 : "");
    wifiOn_ = true;
    lookUpIn_ = 0.0f;
    platform::logf("wifi on: %s", ssid);
  } else if (!wanted && wifiOn_) {
    platform::wifiStop();
    wifiOn_ = false;
    platform::logf("wifi off");
  }
  info_.wifiConnected = wifiOn_ && platform::wifiConnected();
  info_.sinceFlightSeen += dt;
  if (!info_.wifiConnected) return;

  const platform::FetchState state = platform::fetchState();
  if (state == platform::FetchState::Done && !answerRead_) {
    answerRead_ = true;
    size_t length = 0;
    const char* json = platform::fetchResult(&length);
    if (length > 0) {
      fx::Aircraft planes[12];
      const int n = fx::parseAircraft(json, length, planes, 12);
      int pick = -1;
      if (flight_[0] != '\0') {
        for (int i = 0; i < n; ++i) {
          if (std::strcmp(planes[i].callSign, flight_) == 0) pick = i;
        }
      } else {
        pick = fx::nextToLand(planes, n);
      }
      if (pick >= 0) heardPlane(planes[pick]);
    }
  }
  lookUpIn_ -= dt;
  if (lookUpIn_ <= 0.0f && state != platform::FetchState::Busy) {
    char url[128];
    if (flight_[0] != '\0') {
      std::snprintf(url, sizeof(url), "https://api.adsb.lol/v2/callsign/%s", flight_);
    } else {
      std::snprintf(url, sizeof(url), "https://api.adsb.lol/v2/point/%.4f/%.4f/40", fx::kBoiseLat, fx::kBoiseLon);
    }
    if (platform::fetchStart(url)) {
      lookUpIn_ = kLookUpEvery;
      answerRead_ = false;
    }
  }
}

void Party::heardPlane(const fx::Aircraft& plane) {
  info_.plane = plane;
  if (flightWatch_.update(plane)) info_.justLanded = true;
  info_.arrival = flightWatch_.arrival();
  info_.landed = flightWatch_.landed();
  info_.flightSeen = true;
  info_.sinceFlightSeen = 0.0f;
}

// --------------------------------------------------------------- phone ---

void Party::listenToPhone(const char* name) {
  char data[256];
  for (int i = 0; i < 8; ++i) {
    const size_t n = platform::phoneRead(data, sizeof(data));
    if (n == 0) break;
    size_t at = 0;
    while (at < n) {
      size_t used = 0;
      if (phone_.add(data + at, n - at, &used)) {
        obey(fx::parseCommand(phone_.line()), name);
      }
      at += used;
    }
  }
}

void Party::obey(const fx::Command& c, const char* name) {
  // Locked: the phone may only unlock it (or set the clock, or ask how it is).
  if (info_.locked && c.type != fx::CommandType::Unlock && c.type != fx::CommandType::Time &&
      c.type != fx::CommandType::Status) {
    phoneAlert("Your " PUCK_WORD " is locked: unlock it first");
    return;
  }
  switch (c.type) {
    case fx::CommandType::LockCode: {
      char code[12];
      if (c.text[0] == '\0') {
        lockCode_[0] = '\0';
        platform::saveText(kLockCodeKey, lockCode_);
        info_.lockCodeSet = false;
        phoneAlert("Unlock code cleared: lost mode won't lock");
      } else if (fx::parseLockCode(c.text, code, sizeof(code))) {
        std::snprintf(lockCode_, sizeof(lockCode_), "%s", code);
        platform::saveText(kLockCodeKey, lockCode_);
        info_.lockCodeSet = true;
        phoneAlert("Unlock code saved");
      } else {
        phoneAlert("The code must be 4 to 8 presses of A and B");
      }
      break;
    }
    case fx::CommandType::TouchReset:
      // Update 56: undo the Settings Touch check's fix from the phone.
      touchfix::reset();
      phoneAlert("Touch fix undone: back to the built-in fix");
      break;
    case fx::CommandType::Speed: {
      // Update 67 (from the Kids Puck): "speed=frame:120/16/3,draw:..." for
      // the phone page's watch log file (worst ms / newest ms / times slow).
      char line[200] = "speed=";
      fx::slowLine(line + 6, sizeof(line) - 6);
      platform::phoneWrite(line);
      break;
    }
    case fx::CommandType::Log: {
      // Update 65 (from the Kids Puck's update 29): the watch log for the
      // phone page (Show, Download): the crash saved at the last start after
      // a crash or freeze, then the trail of this run. "log clear" forgets
      // the saved crash.
      if (c.text != nullptr && std::strcmp(c.text, "clear") == 0) {
        platform::saveText(WatchLogPattern::kCrashKey, "");
        platform::phoneWrite("crashlog=");
        break;
      }
      constexpr size_t kLine = 2600, kText = 2400;
      static char* line = static_cast<char*>(platform::allocLarge(kLine, 1));  // PSRAM, kept
      static char* text = static_cast<char*>(platform::allocLarge(kText, 1));
      if (line == nullptr || text == nullptr) break;
      if (!platform::loadText(WatchLogPattern::kCrashKey, text, kText)) text[0] = '\0';
      std::snprintf(line, kLine, "crashlog=%s", text);
      platform::phoneWrite(line);
      platform::trailNow(text, kText);
      std::snprintf(line, kLine, "trail=%s|ver=%s|up=%u", text, PARTY_PUCK_UPDATE_TEXT,
                    static_cast<unsigned>(platform::millis() / 1000));
      platform::phoneWrite(line);
      break;
    }
    case fx::CommandType::Unlock:
      if (info_.locked) {
        unlock();
        phoneAlert("Unlocked");
      }
      break;
    case fx::CommandType::AutoLock:
      if (c.number > 0) {
        info_.autoLockMinutes = static_cast<int>(c.number);
        platform::saveSetting(kAutoMinKey, info_.autoLockMinutes);
      }
      setFeature(Feature::AutoLock, c.number > 0);
      break;
    case fx::CommandType::Next: asks_.step = 1; break;
    case fx::CommandType::Previous: asks_.step = -1; break;
    case fx::CommandType::Pattern: asks_.pattern = static_cast<int>(c.number); break;
    case fx::CommandType::Brightness: asks_.brightness = static_cast<int>(c.number); break;
    case fx::CommandType::Name: asks_.name = c.text; break;
    case fx::CommandType::Crew: {
      std::snprintf(crewCode_, sizeof(crewCode_), "%s", c.text);
      platform::saveText(kCrewKey, crewCode_);
      uint8_t id[6];
      platform::crewId(id);
      const bool sync = crew_.sync();
      crew_.reset(id, crewCode_, static_cast<uint16_t>(crewPatternId(statusPattern_)));
      crew_.setSync(sync);
      break;
    }
    case fx::CommandType::Sync:
      crew_.setSync(c.number != 0);
      platform::saveSetting(kSyncKey, c.number != 0 ? 1 : 0);
      break;
    case fx::CommandType::Call:
      crew_.call();
      crewSendIn_ = 0.0f;
      break;
    case fx::CommandType::Time:
      platform::clockSet(c.number);
      if (c.number2 != utcOffset_) {
        utcOffset_ = static_cast<int>(c.number2);
        platform::saveSetting(kUtcKey, utcOffset_);
      }
      break;
    case fx::CommandType::Sets:
      std::snprintf(setsText, sizeof(setsText), "%s", c.text);
      sets_.parse(setsText);
      platform::saveText(kSetsKey, setsText);
      break;
    case fx::CommandType::Flight:
      if (c.text[0] == '\0' || !fx::toCallSign(c.text, flight_, sizeof(flight_))) flight_[0] = '\0';
      platform::saveText(kFlightKey, flight_);
      flightWatch_.reset();
      info_.flightSeen = info_.landed = false;
      lookUpIn_ = 0.0f;
      break;
    case fx::CommandType::Wifi:
      std::snprintf(wifi_, sizeof(wifi_), "%s|%s", c.text, c.text2);
      platform::saveText(kWifiKey, wifi_);
      if (wifiOn_) {
        platform::wifiStop();
        wifiOn_ = false;  // rejoins with the new one
      }
      break;
    case fx::CommandType::Ears:
      ears_.setCalibration(static_cast<float>(c.number));
      earAlerts_ = info_.earAlerts = true;
      platform::saveSetting(kEarsKey, static_cast<int>(c.number));
      break;
    case fx::CommandType::Plane: {
      fx::Aircraft plane;
      if (fx::parsePlane(c.text, &plane) && (flight_[0] == '\0' || std::strcmp(plane.callSign, flight_) == 0)) {
        phonePlaneAge_ = 0.0f;
        heardPlane(plane);
      }
      return;  // positions come every few seconds: no status answer
    }
    case fx::CommandType::Lost:
      std::snprintf(lost_, sizeof(lost_), "%s", c.text);
      platform::saveText(kLostKey, lost_);
      splitLost();
      break;
    case fx::CommandType::Timer:
      timers_.add(c.text, static_cast<int>(c.number) * 60);
      break;
    case fx::CommandType::Birthdays:
      std::snprintf(birthdays_, sizeof(birthdays_), "%s", c.text);
      platform::saveText(kBirthdaysKey, birthdays_);
      skyMinute_ = -1;
      break;
    case fx::CommandType::Meet:
      std::snprintf(meet_, sizeof(meet_), "%s", c.text);
      crew_.setMeet(meet_);
      radioFor_ = kRadioAfterNews;
      crewSendIn_ = 0.0f;
      break;
    case fx::CommandType::Where:
      lat_ = c.number / 1e6;
      lon_ = c.number2 / 1e6;
      platform::saveSetting(kLatKey, static_cast<int>(c.number));
      platform::saveSetting(kLonKey, static_cast<int>(c.number2));
      skyMinute_ = -1;
      break;
    case fx::CommandType::Shout:
      info_.strobe = kStrobeSeconds;
      break;
    case fx::CommandType::Swarm: {
      fx::Cue cue = fx::Cue::None;
      if (fx::parseCue(c.text, &cue)) startCue(static_cast<int>(cue), static_cast<int>(c.number) & 255);
      break;
    }
    case fx::CommandType::Bounce: {
      char line[160], text[96];
      int index = 0, emoji = 0, used = 0;
      if (std::strncmp(c.text, "list", 4) == 0) {
        for (int i = 0; i < bounces_.count(); ++i) {
          fx::encodeSession(bounces_.session(i), text, sizeof(text));
          std::snprintf(line, sizeof(line), "bounce %d,%s", i, text);
          platform::phoneWrite(line);
        }
        platform::phoneWrite("bounce end");
        return;
      }
      if (std::sscanf(c.text, "note %d %d %n", &index, &emoji, &used) >= 2 && index >= 0 &&
          index < bounces_.count()) {
        fx::BounceSession& session = bounces_.session(index);
        if (emoji >= -1 && emoji < fx::kBounceEmojiCount) session.emoji = emoji;
        if (used > 0) std::snprintf(session.comment, sizeof(session.comment), "%s", c.text + used);
        saveBounce(index);
      }
      return;
    }
    case fx::CommandType::BtName: {
      setBluetoothName(c.text);
      char said[64];
      std::snprintf(said, sizeof(said), "Bluetooth name: %s", deviceName_);
      phoneAlert(said);
      break;
    }
    case fx::CommandType::Status: break;
    case fx::CommandType::Unknown:
      platform::phoneWrite("error unknown command");
      return;
  }
  sendStatus(name);
}

// Tells the phone page how the watch is set up, a line for each part.
void Party::sendStatus(const char* name) {
  char line[320];
  std::snprintf(line, sizeof(line), "status name=%s|btname=%s|bt=%s|crew=%s|sync=%d|pattern=%u|bright=%d|flight=%s|wifi=%d|sets=%d|lockcode=%d|locked=%d|autolock=%d",
                name, btChosen_, deviceName_, crewCode_, crew_.sync() ? 1 : 0, static_cast<unsigned>(statusPattern_), statusBrightness_,
                flight_, wifi_[0] != '\0' ? 1 : 0, sets_.count(), info_.lockCodeSet ? 1 : 0, info_.locked ? 1 : 0,
                info_.autoLock ? info_.autoLockMinutes : 0);
  platform::phoneWrite(line);
  // The pattern names, a few to a line so no line is long.
  const auto& patterns = allPatterns();
  size_t i = 0;
  while (i < patterns.size()) {
    int n = std::snprintf(line, sizeof(line), "patterns %u", static_cast<unsigned>(i));
    for (int k = 0; k < 8 && i < patterns.size(); ++k, ++i) {
      // A stand-in for one of Molly's shows (the same show again, in no
      // group; update 44) is sent blank, so the list has no doubles.
      bool standIn = false;
      if (categoryOf(i) < 0) {
        for (size_t j = 0; j < patterns.size(); ++j) standIn = standIn || (j != i && patterns[j] == patterns[i]);
      }
      n += std::snprintf(line + n, sizeof(line) - n, "|%s", standIn ? "" : patterns[i]->name());
    }
    platform::phoneWrite(line);
  }
}

// -------------------------------------------------------------- alerts ---

void Party::showAlert(const char* line1, const char* line2, uint16_t colour) {
  std::snprintf(alert1_, sizeof(alert1_), "%s", line1);
  std::snprintf(alert2_, sizeof(alert2_), "%s", line2);
  alertColour_ = colour;
  alertFor_ = kAlertSeconds;
  urgent_ = false;
  platform::logf("alert: %s %s", line1, line2);
  platform::trail("alert: %s", line1);
  buzzFor(fx::Buzz::Twice);  // update 65: every pop-up buzzes; some buzz harder below
}

// Update 65 (the owner: "use vibration for if you get a message or alert"):
// the motor, unless "Buzz for alerts" is off, or Silent is on and it isn't
// urgent (Silent hides those pop-ups too).
void Party::buzzFor(fx::Buzz b, bool urgent) {
  if (!info_.alertBuzz || (info_.silent && !urgent)) return;
  buzz::play(b);
}

void Party::drawAlerts(M5Canvas& canvas) {
  const int w = canvas.width(), h = canvas.height();
  // Strobing to be found: the whole screen flashes bright colours.
  if (info_.strobe > 0.0f) {
    const int step = static_cast<int>(time_ * 8.0f);
    const uint16_t colours[] = {TFT_WHITE, fx::hsv565(0.83f, 1.0f, 1.0f), TFT_WHITE, fx::hsv565(0.5f, 1.0f, 1.0f)};
    canvas.fillScreen(step % 2 == 0 ? colours[(step / 2) % 4] : TFT_BLACK);
    canvas.setTextDatum(textdatum_t::middle_center);
    canvas.setTextSize(1);
    canvas.setFont(&fonts::FreeSansBold24pt7b);
    canvas.setTextColor(step % 2 == 0 ? TFT_BLACK : TFT_WHITE);
    canvas.drawString("HERE!", w / 2, h / 2);
    canvas.setFont(&fonts::FreeSansBold12pt7b);
    canvas.drawString("tap to stop", w / 2, h / 2 + 56);
  }
  // Asking for help: a red ring round everything, and how to call it off.
  if (info_.helpOn) {
    const bool on = std::fmod(time_, 1.0f) < 0.6f;
    const uint16_t red = fx::hsv565(0.0f, 1.0f, on ? 1.0f : 0.5f);
    canvas.fillArc(w / 2, h / 2, w / 2, w / 2 - 14, 0, 360, red);
    canvas.fillRoundRect(w / 2 - 120, h - 92, 240, 56, 16, red);
    canvas.setTextDatum(textdatum_t::middle_center);
    canvas.setTextSize(1);
    canvas.setFont(&fonts::FreeSansBold12pt7b);
    canvas.setTextColor(TFT_WHITE);
    canvas.drawString("HELP SENT", w / 2, h - 74);
    canvas.setFont(&fonts::FreeSans9pt7b);
    canvas.drawString("hold A + B to cancel", w / 2, h - 52);
  }
  if (alertFor_ <= 0.0f || (info_.silent && !urgent_)) return;
  // Flashing for the first two seconds, to catch the eye, then steady.
  const bool bright = alertFor_ < kAlertSeconds - 2.0f || std::fmod(alertFor_, 0.4f) < 0.2f;
  const int bw = w * 70 / 100, bh = h * 26 / 100;
  const int x = (w - bw) / 2, y = (h - bh) / 2;
  canvas.fillRoundRect(x - 4, y - 4, bw + 8, bh + 8, 22, bright ? alertColour_ : TFT_BLACK);
  canvas.fillRoundRect(x, y, bw, bh, 18, TFT_BLACK);
  canvas.setTextDatum(textdatum_t::middle_center);
  canvas.setTextSize(1);
  canvas.setFont(&fonts::FreeSansBold18pt7b);
  canvas.setTextColor(alertColour_);
  canvas.drawString(alert1_, w / 2, y + bh * 36 / 100);
  canvas.setFont(&fonts::FreeSans12pt7b);
  canvas.setTextColor(TFT_WHITE);
  canvas.drawString(alert2_, w / 2, y + bh * 72 / 100);
}

// The battery timer (update 53): how long since the watch came off the
// charger, and how long the last full run lasted. Saved only when a run
// starts or ends, to spare the flash.
void Party::updateBatteryRun(float dt) {
  const int64_t now = static_cast<int64_t>(platform::millis() / 1000);
  if (fx::batteryRunUpdate(batteryRun_, info_.charging, info_.battery, now, dt)) {
    int64_t utc = 0;
    const int64_t startUtc = platform::clockNow(&utc) ? utc - (now - batteryRun_.start) : 0;
    char line[64];
    fx::batteryRunSave(batteryRun_, startUtc, line, sizeof(line));
    platform::saveText(kBatteryRunKey, line);
    platform::logf("battery run: %s", line);
  }
  info_.batteryRun = fx::batteryRunElapsed(batteryRun_, now);
  info_.batteryRunFromStart = batteryRun_.fromStart;
  info_.lastBatteryRun = batteryRun_.lastRun;
  info_.lastBatteryUsed = batteryRun_.lastUsed;
}
