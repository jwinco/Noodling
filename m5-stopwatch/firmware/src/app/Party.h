#pragma once

#include <M5GFX.h>

#include <cstddef>
#include <cstdint>

#include "fx/command.h"
#include "fx/crew.h"
#include "fx/flight.h"
#include "fx/party.h"
#include "patterns/PartyInfo.h"

class Pattern;

// The night-out features that run alongside the patterns: the crew radio,
// the phone page, the ear guard, the dance meter, the set times and the
// flight tracker. App owns one and calls it each frame.
//
// Settings it keeps (platform::saveSetting / saveText):
//   crew     the crew code              sync     crew sync on or off
//   flight   the flight to follow       wifi     "network|password"
//   sets     the set times              utcOff   minutes local time is ahead of UTC
//   ears     the ear guard's calibration; warnings are off until it is set
//   earWarn  ear warnings on or off      silent   no pop-up alerts
//   bt       Bluetooth on or off         wifiOn   Wi-Fi allowed
//   light    light theme                 clock24  24-hour clock
class Party {
 public:
  // What the phone asked the app to do, read after update().
  struct Asks {
    int pattern = -1;        // select this pattern
    int step = 0;            // +1 next, -1 previous
    int brightness = -1;     // percent
    const char* name = nullptr;
  };

  void begin(const char* name, uint16_t pattern);

  // Runs a frame. `rms` is the microphone's level, or a negative number when
  // it is off. `gravity` is the motion sensor's reading.
  void update(float dt, const Pattern& showing, uint16_t patternIndex, const char* name, float rms,
              const fx::Vec3& gravity);

  // The buttons or the phone changed the pattern: tell the crew.
  void changedPattern(uint16_t pattern);

  // A newer pattern change from the crew to copy, once.
  bool followPattern(uint16_t* pattern) { return crew_.followPattern(pattern); }

  const Asks& asks() const { return asks_; }

  // For the pattern, which may also set its asks.
  PartyInfo& info() { return info_; }
  // Acts on what the pattern asked for during the frame.
  void afterFrame();

  // Banners over the pattern: a crew member calling, an ear warning.
  void drawAlerts(M5Canvas& canvas);

  // The system settings, which Settings changes. Each is saved.
  void setSilent(bool on);
  void setPhoneOn(bool on);
  void setWifiAllowed(bool on);
  void setLightTheme(bool on);
  void setClock24(bool on);
  void setEarAlerts(bool on);
  void setSync(bool on);
  bool sync() const { return crew_.sync(); }
  const char* crewCode() const { return crewCode_; }
  const char* wifiName(char* out, size_t size) const;
  bool earCalibrated() const { return earCalibrated_; }

  // The app's own state, for the phone's status answer.
  void setStatus(uint16_t pattern, int brightness) {
    statusPattern_ = pattern;
    statusBrightness_ = brightness;
  }

 private:
  void listenToPhone(const char* name);
  void obey(const fx::Command& command, const char* name);
  void sendStatus(const char* name);
  void runCrew(float dt, bool wanted, const char* name);
  void runFlight(float dt, bool wanted);
  void showAlert(const char* line1, const char* line2, uint16_t colour);
  void heardPlane(const fx::Aircraft& plane);

  fx::Crew crew_;
  bool crewRadio_ = false;
  float crewSendIn_ = 0.0f;
  char crewCode_[fx::kCrewCodeLength + 1] = "";

  fx::EarGuard ears_;
  bool earAlerts_ = false;     // warnings are on
  bool earCalibrated_ = false;
  float earWarnedAt_ = 0.0f;   // the dose at the last warning
  float loudFor_ = 0.0f;       // seconds above 105 dB in a row

  fx::DanceMeter dance_;

  fx::SetTimes sets_;
  int utcOffset_ = 0;          // minutes

  bool wifiOn_ = false;
  char wifi_[96] = "";         // "network|password"
  char flight_[fx::kCallSignLength + 1] = "";
  float lookUpIn_ = 0.0f;
  bool answerRead_ = true;      // the last answer has been read
  float phonePlaneAge_ = 1e9f;  // seconds since the phone last sent a position
  char deviceName_[32] = "";
  fx::FlightWatch flightWatch_;

  fx::LineReader phone_;
  Asks asks_;
  PartyInfo info_;
  uint16_t statusPattern_ = 0;
  int statusBrightness_ = 0;

  char alert1_[40] = "";
  char alert2_[40] = "";
  uint16_t alertColour_ = 0;
  float alertFor_ = 0.0f;
  float time_ = 0.0f;
};
