#pragma once

#include "fx/buzz.h"

#include <M5GFX.h>

#include <cstddef>
#include <cstdint>

#include "fx/command.h"
#include "fx/battrun.h"
#include "fx/fastcharge.h"
#include "fx/bounce.h"
#include "fx/crew.h"
#include "fx/fall.h"
#include "fx/flight.h"
#include "fx/lock.h"
#include "fx/party.h"
#include "fx/rampage.h"
#include "fx/timers.h"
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
//   fallOn   the fall alert              crewAlr  crew radio always on for alerts
//   saver    battery saver               lost     "if lost": name|phone|email|camp
//   timers   the timers (fx::TimerList)  tally    water,drinks,given,got,when
//   bdays    birthdays                   lat lon  where, in millionths of a degree
//   mood     the mood colour, 0 for none
//   lockCode the lost lock's code (A and B)  locked   1 while locked
//   autoMin  party mode's minutes before it locks
//   bsn, bs0 to bs39  Bounce Sesh: how many sessions ever, and the last 40
class Party {
 public:
  const char* chosenName() const { return btChosen_; }  // update 71: the phone's Bluetooth name card, "" if none
  // What the phone asked the app to do, read after update().
  struct Asks {
    int pattern = -1;        // select this pattern
    int step = 0;            // +1 next, -1 previous
    int brightness = -1;     // percent
    const char* name = nullptr;
    int follow = -1;         // the leader's pattern: select it without telling the crew
  };

  void begin(const char* name, uint16_t pattern);

  // The radios stay off after begin() until these are called, so the watch
  // has drawn its first frames before any of them start (App's welcome).
  // startPhone() turns on Bluetooth for the phone page if it is switched on;
  // allowRadios() then lets the crew radio and Wi-Fi start when wanted.
  // A safe start (radios off for this session) calls neither.
  void startPhone();
  void allowRadios() { radiosAllowed_ = true; }
  // Starts the crew radio now rather than on the next frame that wants it.
  void startCrewRadio();
  bool radiosAllowed() const { return radiosAllowed_; }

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
  const PartyInfo& info() const { return info_; }
  // Acts on what the pattern asked for during the frame.
  void afterFrame();

  // Banners over the pattern: a crew member calling, an ear warning, a
  // fall, a message, a call for help. Then this watch's own state over that:
  // strobing to be found, or asking for help.
  void drawAlerts(M5Canvas& canvas);

  // Help, as holding both buttons asks for or calls off.
  void toggleHelp();
  void stopStrobe() { info_.strobe = 0.0f; }  // ends "HERE!" early
  // Someone pressed a button: lost mode ends, unless it is locked.
  void found();
  // A press of A or B on the locked screen, toward the unlock code.
  void lockPress(char button);
  // Over a pattern, a pop-up for a few seconds (Easter eggs use it).
  void showAlert(const char* line1, const char* line2, uint16_t colour);
  void buzzFor(fx::Buzz b, bool urgent = false);  // update 65

  // The system settings, which Settings changes. Each is saved.
  void setSilent(bool on);
  void setPhoneOn(bool on);
  // The Bluetooth name (update 50): `chosen` from the phone page ("" for the
  // default), and the name typed on the watch, which it falls back on.
  void setBluetoothName(const char* chosen);
  void nameChanged(const char* name);
  const char* bluetoothName() const { return deviceName_; }
  void setWifiAllowed(bool on);
  void setLightTheme(bool on);
  // Settings, Background and (Molly's edition) Colours; update 44.
  void setBackdrop(int backdrop);
  void setPalette(int palette);
  void setClock24(bool on);
  void setEarAlerts(bool on);
  void setSync(bool on);
  void setFallAlert(bool on);
  void setCrewAlerts(bool on);
  void setBatterySaver(bool on);
  // Update 69: Party night, one switch for a night out: Silent off, fall
  // alert, crew alerts, buzz, battery saver and party mode auto-lock on.
  // Turning it off puts back what each was before.
  void setPartyNight(bool on);
  // Settings, Beat: sensitivity 1 to 5 (3 is normal), deep bass mic, keep time.
  void setBeatSensitivity(int level);
  void setDeepBass(bool on);
  void setKeepTime(bool on);
  // Switches a feature on or off (Settings, Features), and saves it.
  enum class Feature {
    SwarmCues, HelpButton, LostScreen, WaterReminder, EasterEggs, FollowLeader, FlashlightKey, LostLock, AutoLock,
    RampageCues, Mistletoe, SpicyDares, NewYear, PetSounds, MeditationBell, PortPower,
    DjBooth, NameOnClock, FastCharge, TopButtonsSleep, AlertBuzz, CalmScreens, NewYearOpen
  };
  void setFeature(Feature feature, bool on);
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
  void heardPlane(const fx::Aircraft& plane);
  void runSafety(float dt, const fx::Vec3& gravity);
  void hearCrew(float dt);
  void addToInbox(const char* name, const char* text);
  void runSky();
  void runRampage(float dt);
  void runNewYear(float dt);
  void loadLost();
  void splitLost();
  void loadBounces();
  void saveBounce(int newestFirst);
  void saveTally();
  void phoneAlert(const char* text);

  fx::Crew crew_;
  bool crewRadio_ = false;
  uint32_t radioOtherCrews_ = 0;  // messages heard from watches with another crew code
  uint32_t radioUnreadable_ = 0;  // radio messages that weren't a crew message we read
  bool radiosAllowed_ = false;
  bool phoneStarted_ = false;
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
  char btChosen_[24] = "";
  char lastName_[24] = "";  // the name typed on the watch  // the Bluetooth name chosen on the phone page, "" if none
  void makeDeviceName(const char* name);
  fx::FlightWatch flightWatch_;

  fx::LineReader phone_;
  Asks asks_;
  PartyInfo info_;
  uint16_t statusPattern_ = 0;
  int statusBrightness_ = 0;

  fx::FallDetector fall_;
  fx::StillMeter still_;
  float sinceFall_ = -1.0f;    // seconds since this watch fell; -1 for not
  float radioFor_ = 0.0f;      // seconds to keep the radio on, to deliver news
  float helpAlertIn_ = 0.0f;
  char cueFrom_[fx::kCrewNameLength + 1] = "";
  int cueBurst_ = 0;           // quick repeats of a new cue, in case one is missed
  int cueOpen_ = -1;           // an app a cue opens, asked for next frame
  void playCue(int cue, int hue, float age, const char* from);
  void setFeatureField(Feature feature, bool on);
  void applyBeat(int sensitivity, bool deepBass, bool keepTime);
  void startCue(int cue, int hue);
  void runSwarm(float dt, uint16_t patternIndex);
  void lock();
  void unlock();
  char lockCode_[12] = "";
  fx::CodeEntry codeEntry_;
  float sincePhone_ = 0.0f;   // seconds since a phone was last connected
  uint32_t seed();
  fx::FireflyClock firefly_;
  fx::Roster roster_;
  int64_t lastLocal_ = 0;
  int64_t nySecond_ = 0;  // the clock's second when newYearFrac started
  int64_t nyLast_ = 0;    // the time last frame, to catch midnight
  bool nyOpened_ = false; // the app was opened at 11:50 this year (update 72)
  static constexpr float kNewYearCheer = 60.0f;  // seconds of the midnight pop-up
  uint16_t lastShowing_ = 0xFFFF;
  uint32_t declinedLeader_ = 0;  // the leader whose lead was left by hand
  uint16_t declinedLeads_ = 0;   // and their lead count then
  uint16_t potatoGame_ = 0;
  bool potatoPlaying_ = false;
  uint8_t ownId_[6] = {};
  bool crowd11_ = false;
  char lost_[160] = "";
  char lostFields_[4][64] = {};
  fx::TimerList timers_;
  fx::BatteryRun batteryRun_;  // the battery timer (update 53)
  fx::FastCharge fastCharge_;  // Features, Fast charge (update 58)
  void updateBatteryRun(float dt);
  fx::BounceLog bounces_;
  int bounceTotal_ = 0;        // sessions ever saved
  Tally tally_;
  float sinceWater_ = 0.0f;
  float waterNagIn_ = 3600.0f;
  char birthdays_[200] = "";
  char birthday_[24] = "";
  char meet_[fx::kMeetLength + 1] = "";
  double lat_ = 0.0, lon_ = 0.0;
  int skyMinute_ = -1;

  char alert1_[40] = "";
  char alert2_[40] = "";
  uint16_t alertColour_ = 0;
  float alertFor_ = 0.0f;
  bool urgent_ = false;        // the alert shows even when silent
  float time_ = 0.0f;
};
