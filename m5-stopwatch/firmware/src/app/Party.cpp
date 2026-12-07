#include "app/Party.h"

#include <cmath>
#include <cstdio>
#include <cstring>

#include "fx/color.h"
#include "patterns/Pattern.h"
#include "patterns/registry.h"
#include "platform/Platform.h"

namespace {

constexpr char kCrewKey[] = "crew";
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
constexpr float kPhonePlaneFresh = 30.0f;  // seconds a position from the phone counts

constexpr float kCrewSendEvery = 1.0f;     // seconds between messages to the crew
constexpr float kLookUpEvery = 10.0f;      // seconds between flight look-ups
constexpr float kAlertSeconds = 5.0f;
constexpr size_t kSetsText = 2048;

char setsText[kSetsText + 1];

}  // namespace

void Party::begin(const char* name, uint16_t pattern) {
  if (!platform::loadText(kCrewKey, crewCode_, sizeof(crewCode_))) {
    std::strcpy(crewCode_, fx::kDefaultCrewCode);
  }
  uint8_t id[6];
  platform::crewId(id);
  crew_.reset(id, crewCode_, pattern);
  crew_.setSync(platform::loadSetting(kSyncKey, 0) != 0);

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
  utcOffset_ = platform::loadSetting(kUtcKey, -420);  // Boise in winter until the phone says otherwise
  if (platform::loadText(kSetsKey, setsText, sizeof(setsText))) sets_.parse(setsText);
  platform::loadText(kFlightKey, flight_, sizeof(flight_));
  platform::loadText(kWifiKey, wifi_, sizeof(wifi_));
  flightWatch_.reset();

  info_.crew = &crew_;
  info_.ears = &ears_;
  info_.dance = &dance_;
  info_.sets = &sets_;
  info_.flight = flight_;

  // The phone finds the watch by this name.
  std::snprintf(deviceName_, sizeof(deviceName_), "Totem %s", name);
  if (info_.phoneOn) platform::phoneStart(deviceName_);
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
    platform::phoneStart(deviceName_);
  } else {
    platform::phoneStop();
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
  crew_.setSync(on);
  platform::saveSetting(kSyncKey, on ? 1 : 0);
  crewSendIn_ = 0.0f;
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
  runCrew(dt, crew_.sync() || showing.usesCrew(), name);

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
  info_.phoneConnected = info_.phoneOn && platform::phoneConnected();

  int64_t utc = 0;
  info_.timeKnown = platform::clockNow(&utc);
  if (info_.timeKnown) {
    const int64_t local = utc + static_cast<int64_t>(utcOffset_) * 60;
    info_.local = fx::localTimeOf(local);
    info_.minuteOfWeek = fx::minuteOfWeek(local);
    info_.hour = (info_.minuteOfWeek / 60) % 24;
    info_.minute = info_.minuteOfWeek % 60;
  }

  runFlight(dt, showing.usesInternet());

  if (const char* caller = crew_.newCall()) {
    char line[40];
    std::snprintf(line, sizeof(line), "%s", caller);
    showAlert(line, "is looking for the crew!", fx::hsv565(0.83f, 0.8f, 1.0f));
  }
  if (alertFor_ > 0.0f) alertFor_ -= dt;
  if (info_.silent) alertFor_ = 0.0f;
}

void Party::changedPattern(uint16_t pattern) {
  crew_.changedPattern(pattern);
  crewSendIn_ = 0.0f;  // tell the crew at once
}

void Party::afterFrame() {
  if (info_.toggleSync) {
    setSync(!crew_.sync());
  }
  if (info_.callCrew) {
    crew_.call();
    crewSendIn_ = 0.0f;
  }
  info_.toggleSync = info_.callCrew = false;
}

// ---------------------------------------------------------------- crew ---

void Party::runCrew(float dt, bool wanted, const char* name) {
  if (wanted && !crewRadio_) {
    crewRadio_ = platform::crewStart();
    platform::logf(crewRadio_ ? "crew radio on" : "crew radio would not start");
  } else if (!wanted && crewRadio_) {
    platform::crewStop();
    crewRadio_ = false;
    platform::logf("crew radio off");
  }
  crew_.update(dt);
  if (!crewRadio_) return;

  uint8_t data[64], from[6];
  int rssi = 0;
  for (int i = 0; i < 16; ++i) {
    const size_t n = platform::crewReceive(data, sizeof(data), from, &rssi);
    if (n == 0) break;
    fx::CrewMessage message;
    if (fx::decodeCrew(data, n, &message)) crew_.hear(from, rssi, message);
  }
  crewSendIn_ -= dt;
  if (crewSendIn_ <= 0.0f) {
    crewSendIn_ = kCrewSendEvery;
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
  wanted = wanted && info_.wifiSetUp && info_.wifiAllowed && !info_.viaPhone;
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
  switch (c.type) {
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
      crew_.reset(id, crewCode_, statusPattern_);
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
    case fx::CommandType::Status: break;
    case fx::CommandType::Unknown:
      platform::phoneWrite("error unknown command");
      return;
  }
  sendStatus(name);
}

// Tells the phone page how the watch is set up, a line for each part.
void Party::sendStatus(const char* name) {
  char line[256];
  std::snprintf(line, sizeof(line), "status name=%s|crew=%s|sync=%d|pattern=%u|bright=%d|flight=%s|wifi=%d|sets=%d",
                name, crewCode_, crew_.sync() ? 1 : 0, static_cast<unsigned>(statusPattern_), statusBrightness_,
                flight_, wifi_[0] != '\0' ? 1 : 0, sets_.count());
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
  platform::logf("alert: %s %s", line1, line2);
}

void Party::drawAlerts(M5Canvas& canvas) {
  if (alertFor_ <= 0.0f || info_.silent) return;
  const int w = canvas.width(), h = canvas.height();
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
