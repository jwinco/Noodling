#include "app/Party.h"

#include "app/Buzz.h"

#include <cmath>
#include <cstdio>
#include <cstring>

#include "fx/name.h"

#include "fx/newyear.h"
#include "fx/petlink.h"
#include "fx/color.h"
#include "fx/holiday.h"
#include "fx/sky.h"
#include "patterns/Pattern.h"
#include "fx/rampage.h"
#include "fx/swarm.h"
#include "os/Looks.h"
#include "patterns/registry.h"
#include "platform/Platform.h"

namespace {

constexpr char kCrewKey[] = "crew";
constexpr char kBackdropKey[] = "backdrop";  // update 13
constexpr char kPaletteKey[] = "palette";
constexpr char kSyncKey[] = "sync";
constexpr char kFlightKey[] = "flight";
constexpr char kWifiKey[] = "wifi";
constexpr char kSetsKey[] = "sets";
constexpr char kUtcKey[] = "utcOff";
constexpr char kEarsKey[] = "ears";
constexpr char kEarWarnKey[] = "earWarn";
constexpr char kSilentKey[] = "silent";
constexpr char kPhoneKey[] = "bt";
constexpr char kWifiOnKey[] = "wifiOn";
constexpr char kLightKey[] = "light";
constexpr char kClock24Key[] = "clock24";
constexpr char kFallKey[] = "fallOn";
constexpr char kCrewAlertsKey[] = "crewAlr2";  // update 19: new key, so every watch starts with it off
constexpr char kSaverKey[] = "saver";
// The features that can be switched off, in Party::Feature order.
constexpr const char* kFeatureKeys[] = {"fSwarm", "fHelp", "fLost", "fWater", "fEggs", "fFollow", "fTorch", "fLock", "fAuto",
                                        "fRamp", "fMistle", "fSpicy", "fNewYr", "fFast"};
// Kids Puck: party mode, Rampage cues, Mistletoe and Spicy dares start off
// (and the last three stay off: see setFeature); so do following the leader,
// so a grown-up's Puck nearby never changes what a child is watching, the
// water reminder, and the lost lock, so a child can't lock themselves out.
// Fast charge (update 13, from the Party Puck's update 58) starts off too.
constexpr int kFeatureDefaults[] = {1, 1, 1, 0, 1, 0, 1, 0, 0, 0, 0, 0, 1, 0};
constexpr int kFeatureCount = 14;
constexpr char kLockCodeKey[] = "lockCode";
constexpr char kLockedKey[] = "locked";
constexpr char kAutoMinKey[] = "autoMin";
constexpr char kMoodKey[] = "mood";
constexpr char kLostKey[] = "lost";
constexpr char kTimersKey[] = "timers";
constexpr char kTallyKey[] = "tally";
constexpr char kLatKey[] = "lat";
constexpr char kLonKey[] = "lon";
constexpr char kBounceCountKey[] = "bsn";
constexpr float kPhonePlaneFresh = 30.0f;  // seconds a position from the phone counts
constexpr float kLostAfter = 60.0f;        // seconds lying still after a fall
constexpr float kRadioAfterNews = 20.0f;   // seconds the radio stays on to deliver news
constexpr float kHelpEvery = 20.0f;        // seconds between help pop-ups
constexpr float kStrobeSeconds = 30.0f;

constexpr char kPetHeartsKey[] = "petHearts";
constexpr float kPetSendEvery = 0.3f;     // seconds between pet beacons, while wanted
constexpr float kCrewSendEvery = 1.0f;     // seconds between messages to the crew
constexpr float kLookUpEvery = 10.0f;      // seconds between flight look-ups
constexpr float kAlertSeconds = 5.0f;
constexpr size_t kSetsText = 2048;

char setsText[kSetsText + 1];

}  // namespace

void Party::begin(const char* name, uint16_t pattern) {
  // Update 12: the kids' own channel. A watch still on the grown-ups' "B14"
  // (the old default) moves over, so no party notes or cues reach it.
  info_.backdrop = platform::loadSetting(kBackdropKey, os::kDefaultBackdrop);
  if (info_.backdrop < 0 || info_.backdrop >= os::kBackdropCount) info_.backdrop = 0;
  info_.palette = platform::loadSetting(kPaletteKey, 0);
  if (info_.palette < 0 || info_.palette >= os::kPaletteCount) info_.palette = 0;
  if (!platform::loadText(kCrewKey, crewCode_, sizeof(crewCode_)) || fx::crewHash(crewCode_) == fx::crewHash("B14")) {
    std::strcpy(crewCode_, fx::kDefaultCrewCode);
  }
  uint8_t id[6];
  platform::crewId(id);
  crew_.reset(id, crewCode_, pattern);
  crew_.setSync(false);  // update 28: no crew sync on a Kids Puck (the owner: no crew things)
  pets_.reset(id, fx::crewHash(crewCode_));
  pets_.setHearts(static_cast<uint8_t>(platform::loadSetting(kPetHeartsKey, 0)));
  info_.pets = &pets_;
  std::memcpy(ownId_, id, 6);
  firefly_.setPhase(static_cast<float>(fx::idHash(id) % 1000) / 1000.0f);  // each starts out of step
  info_.mood = platform::loadSetting(kMoodKey, 0);
  parental_.begin();
  info_.birthdays = parental_.birthdays();  // update 23
  info_.countdowns = parental_.countdowns();
  crew_.setMood(info_.mood);

  // Warnings only once the ear guard has been calibrated on the phone page:
  // an uncalibrated guess could nag all night.
  const int calibration = platform::loadSetting(kEarsKey, -1);
  earCalibrated_ = calibration > 0;
  if (earCalibrated_) ears_.setCalibration(static_cast<float>(calibration));
  earAlerts_ = platform::loadSetting(kEarWarnKey, earCalibrated_ ? 1 : 0) != 0;
  info_.earAlerts = earAlerts_;
  info_.silent = platform::loadSetting(kSilentKey, 0) != 0;
  info_.phoneOn = platform::loadSetting(kPhoneKey, 1) != 0;
  info_.wifiAllowed = platform::loadSetting(kWifiOnKey, 1) != 0;
  info_.lightTheme = platform::loadSetting(kLightKey, 0) != 0;
  info_.clock24 = platform::loadSetting(kClock24Key, 0) != 0;
  info_.fallAlert = platform::loadSetting(kFallKey, 1) != 0;
  info_.crewAlerts = platform::loadSetting(kCrewAlertsKey, 0) != 0;  // off by default since update 19
  info_.batterySaver = platform::loadSetting(kSaverKey, 1) != 0;
  for (int f = 0; f < kFeatureCount; ++f) {
    const bool on = platform::loadSetting(kFeatureKeys[f], kFeatureDefaults[f]) != 0;
    setFeatureField(static_cast<Feature>(f), on);
  }
  loadLost();
  loadBounces();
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
  nameBluetooth(name);
}

// Update 15: "Kids Puck Bjorn" once the child's name is set, else "Kids
// Puck". Renamed live when the name changes (on the watch or the phone).
void Party::nameBluetooth(const char* name) {
  const bool named = name != nullptr && name[0] != '\0' && std::strcmp(name, fx::kDefaultName) != 0;
  std::snprintf(info_.kidName, sizeof(info_.kidName), "%s", named ? name : "");
  // Update 27: until a name is set, the watch's own code tells two apart
  // ("Kids Puck 3F7A", the same code as on its clock).
  std::snprintf(info_.puckCode, sizeof(info_.puckCode), "%02X%02X", ownId_[4], ownId_[5]);
  if (named) {
    std::snprintf(deviceName_, sizeof(deviceName_), "Kids Puck %s", name);
  } else {
    std::snprintf(deviceName_, sizeof(deviceName_), "Kids Puck %s", info_.puckCode);
  }
  if (phoneStarted_) platform::phoneRename(deviceName_);
  platform::logf("Bluetooth name: %s", deviceName_);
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

void Party::setClock24(bool on) {
  info_.clock24 = on;
  platform::saveSetting(kClock24Key, on ? 1 : 0);
}

void Party::setEarAlerts(bool on) {
  earAlerts_ = info_.earAlerts = on;
  platform::saveSetting(kEarWarnKey, on ? 1 : 0);
}

void Party::setSync(bool on) {
  (void)on;  // update 28: never on a Kids Puck
  crew_.setSync(false);
  platform::saveSetting(kSyncKey, 0);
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
    // Update 28: the owner doesn't want the Party Puck's crew things on the
    // kids' watches: no swarm cues, no follow the leader, no water reminder.
    case Feature::SwarmCues: info_.swarmCues = false; (void)on; break;
    // Update 14: no help button on the kids' watches (the owner: "they don't
    // need it", and holding both top buttons now turns the watch off).
    case Feature::HelpButton: info_.helpButton = false; (void)on; break;
    case Feature::LostScreen: info_.lostScreen = on; break;
    case Feature::WaterReminder: info_.waterReminder = false; break;
    case Feature::EasterEggs: info_.easterEggs = on; break;
    case Feature::FollowLeader: info_.followLeader = false; break;
    case Feature::FlashlightKey: info_.flashlightKey = on; break;
    case Feature::LostLock: info_.lostLock = on; break;
    case Feature::AutoLock: info_.autoLock = on; break;
    // Never on a Kids Puck, whatever was saved.
    case Feature::RampageCues: info_.rampageCues = false; break;
    case Feature::Mistletoe: info_.mistletoe = false; break;
    case Feature::SpicyDares: info_.spicyDares = false; break;
    case Feature::NewYear: info_.newYearPopUp = on; break;
    case Feature::FastCharge: info_.fastCharge = on; break;  // Party::update applies it
  }
}

void Party::setBackdrop(int backdrop) {
  info_.backdrop = backdrop >= 0 && backdrop < os::kBackdropCount ? backdrop : 0;
  platform::saveSetting(kBackdropKey, info_.backdrop);
}

void Party::setPalette(int palette) {
  info_.palette = palette >= 0 && palette < os::kPaletteCount ? palette : 0;
  platform::saveSetting(kPaletteKey, info_.palette);
}

void Party::setFeature(Feature feature, bool on) {
  setFeatureField(feature, on);
  platform::saveSetting(kFeatureKeys[static_cast<int>(feature)], on ? 1 : 0);
  if (feature == Feature::SwarmCues && !on) info_.cue = 0;
  if (feature == Feature::RampageCues && !on && info_.cue > fx::kBasicCueCount) info_.cue = 0;
  if (feature == Feature::HelpButton && !on && info_.helpOn) toggleHelp();
  if (feature == Feature::LostScreen && !on && info_.lostMode) found();
}

void Party::setBatterySaver(bool on) {
  info_.batterySaver = on;
  platform::saveSetting(kSaverKey, on ? 1 : 0);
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
  phoneAlert("Your Puck locked itself");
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

  {
    const bool named = name != nullptr && std::strcmp(name, fx::kDefaultName) != 0;
    if (std::strcmp(info_.kidName, named ? name : "") != 0) nameBluetooth(name);
  }
  listenToPhone(name);
  runSafety(dt, gravity);
  radioFor_ -= dt;
  // Pet visits (update 8): a hard bump or shake on the pet screen counts,
  // once, until it settles.
  const bool onPet = patternIndex == kDustyApp;
  if (!onPet) pets_.me.dancing = false;
  if (patternIndex != kSleepySheepApp) pets_.me.onSheep = false;
  pets_.update(dt, onPet);
  if (onPet) {
    const float s = petShake_.update(dt, gravity);
    if (s > 1.3f && !petShook_) pets_.bump();
    petShook_ = s > 1.3f || (petShook_ && s > 0.6f);
  } else {
    petShake_.reset();
    petShook_ = false;
  }
  if (pets_.heartsChanged()) platform::saveSetting(kPetHeartsKey, pets_.hearts());
  // Update 19: the radio is the biggest steady drain, so it now runs only
  // where it is needed (the pet and Sleepy Sheep, the crew apps, help or
  // lost, a leader or hot potato) unless Features, Crew radio always on is
  // switched on (off by default since update 19). The battery test can
  // force it either way.
  bool radio = crew_.sync() || showing.usesCrew() || info_.crewAlerts || info_.helpOn || info_.lostMode ||
               crew_.leading() || crew_.potato().playing() || radioFor_ > 0.0f || pets_.active();
  if (showing.radioOverride() >= 0) radio = showing.radioOverride() == 1;
  runCrew(dt, radio, name);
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
  // Fast charge (update 13, from the Party Puck): 425 mA only while plugged
  // in and below 80%.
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
      buzz::play(fx::Buzz::Alarm);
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
  }
  if (alertFor_ > 0.0f) alertFor_ -= dt;
  if (info_.silent && !urgent_) alertFor_ = 0.0f;
}

// A swarm cue, started here or by the crew: show it, and open the app it
// asks for.
void Party::playCue(int cue, int hue, float age, const char* from) {
  if (cue <= 0 || cue > fx::kCueCount || info_.locked) return;
  if (cue > fx::kBasicCueCount && !info_.rampageCues) return;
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
    showAlert(coal ? "COAL!" : "BOOM!", line, fx::hsv565(0.05f, 0.95f, 1.0f));
    buzz::play(fx::Buzz::Long);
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
  if (info_.toggleHelp && info_.helpButton) toggleHelp();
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
    // Update 28: the fall still starts the Lost screen's clock and tells the
    // phone, but no longer tells the other kids' watches (no crew things).
    sinceFall_ = 0.0f;
    still_.reset();
    phoneAlert("Your Puck fell!");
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
        std::snprintf(line, sizeof(line), "%s's Puck", e.name);
        showAlert(line, "fell! Find shows how close", fx::hsv565(0.08f, 0.9f, 1.0f));
        std::snprintf(line, sizeof(line), "%s's Puck fell", e.name);
        phoneAlert(line);
        break;
      case fx::CrewEvent::Kind::Shout:
        info_.strobe = kStrobeSeconds;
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
  if (!fx::birthdayToday(parental_.birthdays(), t.month, t.day, birthday_, sizeof(birthday_))) birthday_[0] = '\0';
  info_.birthday = birthday_;
  if (birthday_[0] != '\0' && !wasBirthday) {
    showAlert("HAPPY BIRTHDAY", birthday_, fx::hsv565(0.90f, 0.7f, 1.0f));
  }
  // Update 23: today's holiday (a greeting and its picture on the clock,
  // and a pop-up as it starts), and birthdays coming up within a week.
  const int wasHoliday = info_.holiday;
  info_.holiday = fx::holidayOn(t.year, t.month, t.day);
  if (info_.holiday >= 0 && info_.holiday != wasHoliday) {
    const fx::HolidayInfo& h = fx::holidayInfo(static_cast<fx::Holiday>(info_.holiday));
    // Update 44: at midnight on New Year the midnight show is the greeting,
    // so the pop-up would only cover the cork popping.
    const bool nyShow = info_.holiday == static_cast<int>(fx::Holiday::NewYear) && info_.newYearPopUp;
    if (!nyShow) showAlert(h.greeting, "", fx::hsv565(h.hue, 0.7f, 1.0f));
  }
  if (!fx::birthdaySoon(parental_.birthdays(), t.year, t.month, t.day, 7, soonName_, sizeof(soonName_), &info_.soonSleeps)) {
    soonName_[0] = '\0';
  }
  info_.birthdaySoon = soonName_;
  info_.burnNight = info_.easterEggs && fx::isBurnNight(t.year, t.month, t.day);
  info_.july4 = info_.easterEggs && t.month == 7 && t.day == 4;
}

// ---------------------------------------------------------------- crew ---

void Party::startCrewRadio() {
  if (!radiosAllowed_ || crewRadio_) return;
  crewRadio_ = platform::crewStart();
  platform::logf(crewRadio_ ? "crew radio on" : "crew radio would not start");
}

void Party::runCrew(float dt, bool wanted, const char* name) {
  wanted = wanted && radiosAllowed_;
  if (wanted && !crewRadio_) {
    crewRadio_ = platform::crewStart();
    platform::logf(crewRadio_ ? "crew radio on" : "crew radio would not start");
    platform::trail(crewRadio_ ? "radio on" : "radio would not start");
    radioLogIn_ = 10.0f;  // the first count soon after it starts
  } else if (!wanted && crewRadio_) {
    platform::crewStop();
    crewRadio_ = false;
    platform::logf("crew radio off");
    platform::trail("radio off: sent %u, heard %u", static_cast<unsigned>(petTx_), static_cast<unsigned>(petRx_));
  }
  crew_.update(dt);
  if (!crewRadio_) return;

  uint8_t data[fx::kCrewPacketMax], from[6];
  int rssi = 0;
  for (int i = 0; i < 16; ++i) {
    const size_t n = platform::crewReceive(data, sizeof(data), from, &rssi);
    if (n == 0) break;
    fx::CrewMessage message;
    fx::PetBeacon pet;
    if (fx::decodeCrew(data, n, &message)) {
      crew_.hear(from, rssi, message);
    } else if (fx::decodePet(data, n, &pet)) {
      pets_.hear(from, rssi, pet);
      ++petRx_;
      if (!friendSeen_) {
        friendSeen_ = true;
        platform::trail("pet radio: heard a friend %d dBm", rssi);
      }
    } else {
      ++badRx_;  // a packet this puck can't read (another version?)
    }
  }
  logRadio(dt);
  // The pet beacon: a few times a second while the pet screen shows or a
  // visit is on, and at once when something changes.
  petSendIn_ -= dt;
  const bool petNow = pets_.sendNow();
  if (pets_.active() && (petNow || petSendIn_ <= 0.0f)) {
    petSendIn_ = kPetSendEvery;
    // Update 26: the child's name, or nothing (the friend's watch then says
    // "a friend"); never the default "Name", which showed as "Name's".
    const fx::PetBeacon b = pets_.beacon(info_.kidName, pets_.me.stage, pets_.me.hue, pets_.me.asleep, pets_.me.kind);
    const size_t n = fx::encodePet(b, data, sizeof(data));
    platform::crewSend(data, n);
    ++petTx_;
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

// Update 39 (the owner: the pucks "weren't seeing each other ... to have the
// pets play. Would it be on the error log?"): what the pets' radio did, in
// the Puck log, so one log from each puck shows whether the radio started,
// whether anything arrived, and how strong it was.
void Party::logRadio(float dt) {
  const bool here = pets_.friendHere();
  if (here != friendHereLogged_) {
    friendHereLogged_ = here;
    platform::trail(here ? "pet radio: friend close" : "pet radio: friend gone");
  }
  radioLogIn_ -= dt;
  if (radioLogIn_ > 0.0f) return;
  radioLogIn_ = 60.0f;  // once a minute: the log keeps only 24 lines
  uint32_t errors = 0, dropped = 0;
  int channel = 0;
  platform::crewStats(&errors, &dropped, &channel);
  const fx::PetLink::Friend& f = pets_.friendWatch();
  const char* where = !f.known ? "none" : (f.close ? (f.last.onPet ? "close" : "offpet") : "far");
  if (errors == 0 && dropped == 0 && badRx_ == 0 && channel == 1) {
    platform::trail("radio tx%u rx%u %ddB %s", static_cast<unsigned>(petTx_), static_cast<unsigned>(petRx_),
                    f.known ? static_cast<int>(f.rssi) : 0, where);
  } else {  // something odd: the counts that say what
    platform::trail("radio tx%u rx%u e%u d%u b%u c%d %s", static_cast<unsigned>(petTx_), static_cast<unsigned>(petRx_),
                    static_cast<unsigned>(errors), static_cast<unsigned>(dropped), static_cast<unsigned>(badRx_), channel,
                    where);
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
  // The parents' page: its own PIN, and it answers for itself.
  if (c.type == fx::CommandType::Parent) {
    parental_.obey(const_cast<char*>(c.text), info_);
    if (const char* n = parental_.takeName()) asks_.name = n;  // update 15
    skyMinute_ = -1;  // update 23: birthdays may have changed
    return;
  }
  // Locked: the phone may only unlock it (or set the clock, or ask how it is).
  if (info_.locked && c.type != fx::CommandType::Unlock && c.type != fx::CommandType::Time &&
      c.type != fx::CommandType::Status) {
    phoneAlert("Your Puck is locked: unlock it first");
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
      const uint8_t hearts = pets_.hearts();
      const fx::PetLink::Me me = pets_.me;
      pets_.reset(id, fx::crewHash(crewCode_));
      pets_.setHearts(hearts);
      pets_.me = me;
      break;
    }
    case fx::CommandType::Sync:
      setSync(false);  // update 28: never on a Kids Puck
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
      parental_.setBirthdays(c.text);  // update 23: Parental keeps the list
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
    case fx::CommandType::Status: break;
    case fx::CommandType::Parent: return;  // handled above
    case fx::CommandType::Unknown:
      platform::phoneWrite("error unknown command");
      return;
  }
  sendStatus(name);
}

// Tells the phone page how the watch is set up, a line for each part.
void Party::sendStatus(const char* name) {
  char line[256];
  std::snprintf(line, sizeof(line), "status name=%s|crew=%s|sync=%d|pattern=%u|bright=%d|flight=%s|wifi=%d|sets=%d|lockcode=%d|locked=%d|autolock=%d",
                name, crewCode_, crew_.sync() ? 1 : 0, static_cast<unsigned>(statusPattern_), statusBrightness_,
                flight_, wifi_[0] != '\0' ? 1 : 0, sets_.count(), info_.lockCodeSet ? 1 : 0, info_.locked ? 1 : 0,
                info_.autoLock ? info_.autoLockMinutes : 0);
  platform::phoneWrite(line);
  // The pattern names, a few to a line so no line is long.
  const auto& patterns = allPatterns();
  size_t i = 0;
  while (i < patterns.size()) {
    int n = std::snprintf(line, sizeof(line), "patterns %u", static_cast<unsigned>(i));
    for (int k = 0; k < 8 && i < patterns.size(); ++k, ++i) {
      n += std::snprintf(line + n, sizeof(line) - n, "|%s", patterns[i]->name());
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
