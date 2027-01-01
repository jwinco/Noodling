#pragma once

#include <vector>

#include <M5GFX.h>

#include <cstddef>
#include <cstdint>

#include "app/BrightnessScreen.h"
#include "app/DjOverlay.h"
#include "app/NameEditScreen.h"
#include "app/Party.h"
#include "fx/audio.h"
#include "fx/lowbatt.h"
#include "fx/brightness.h"
#include "fx/button.h"
#include "fx/name.h"
#include "fx/tap.h"
#include "fx/touchfix.h"
#include "os/MenuScreen.h"
#include "os/Welcome.h"
#include "patterns/Pattern.h"
#include "platform/Platform.h"

// Owns the off-screen canvas, runs the active pattern and handles input.
//
// Buttons (see platform/Platform.h for the simulator's keys):
//   B, short press        next pattern
//   A, short press        previous pattern
//   B, press and hold     the brightness screen, and back again
// On the brightness screen a short press of B is brighter and of A dimmer.
// The pattern waits while that screen is up and carries on afterwards.
//
// Touch goes to the pattern, except on a Name pattern (patterns/NamePattern.h),
// where a tap opens the screen for typing a new name. There B saves what has
// been typed and A cancels, and the pattern waits as it does for brightness.
//
// It also owns the sound every pattern shares: it runs the microphone while
// the active pattern uses sound, and passes what it hears to the pattern.
//
// And the motion sensor: it reads it while the active pattern uses motion,
// and tells the pattern which way it is being pulled.
//
// And it owns the panel's brightness: it puts back the saved level at start
// and saves a new one when the brightness screen closes.
//
// And the night-out features (app/Party.h): the crew radio, the phone page,
// the ear guard, the dance meter, the set times and the flight tracker. For
// the dance meter it reads the motion sensor every frame, though patterns
// that don't use motion are still told the watch is upright and still.
//
// And Totem OS (the full build): it starts on the Clock, and a tap or a
// button there opens the home menu: the Clock, the categories of apps
// (registry.h) and Settings. In an app, B and A step through its category,
// holding A goes back to the category's menu and holding B is brightness.
// In the menus B and A move the highlight, holding B (or a tap) opens a row
// and holding A goes back. Built with TOTEM_VISUALIZERS_ONLY there are no
// menus and no night-out features: B and A step through the light shows.
//
// Totem OS also: holding A and B together for two seconds asks the crew for
// help (and again cancels it); pressing B B A A B A on the Clock or in the
// menus opens the secret; once the watch has fallen and lain still it shows
// who to return it to until a button is pressed. Apps that take the buttons
// themselves (Pattern::capturesButtons) get presses in FrameInfo::button.
//
// And the name the Name patterns show: it loads it at start, hands it to the
// pattern each frame, and saves a new one when it is typed in.
class App {
 public:
  // Allocates the canvas. Returns false (and shows a message) if that fails.
  bool begin();

  // Runs one frame: input, render, present, frame pacing.
  void update();

  // `byHand` is true when the buttons or the phone chose it, which the crew
  // hears about; false when it was copied from the crew.
  void selectPattern(size_t index, bool byHand = false);

  // Opens the brightness screen, as holding button B does.
  void showBrightness();

  // Opens the screen for typing a new name, as a tap on a Name pattern does.
  // `typed`, if given, is typed into it straight away.
  void showNameEditor(const char* typed = nullptr);

  // Makes `name` the name the Name patterns show and saves it, as typing it
  // in does. A name with nothing in it is ignored.
  void setName(const char* name);

  // Totem OS: opens the home menu, Settings, or the menu of the category
  // holding the app showing. Does nothing in the visualizers-only build.
  void showHome();
  void showSettings();
  void showCategory();

  size_t patternIndex() const { return index_; }
  uint32_t frameCount() const { return frame_; }
  M5Canvas& canvas() { return canvas_; }

 private:
  void drawNoMicrophone();
  void setListening(bool wanted);
  void hear();
  void closeBrightness();
  void applyBrightness(int percent);
  void closeNameEditor(bool save);
  void runParty(float dt);
  void openMenu(int kind, int highlight);
  void fillSettings();
  void menuPicked(int row);
  void menuBack();
  void stepApp(int step);
  void runPower();
  void drawHotDogRain(uint32_t now);
  void drawSwarmCue();
  void drawBackdrop(const FrameInfo& frame);
  void drawNewYear();

  // What is on the screen: the active pattern, or a screen over it.
  enum class Screen { Pattern, Brightness, NameEdit, Menu, Welcome };

  // The welcome and start-up steps (os/Welcome.h). The radios start while it
  // shows, one at a time, each written on screen first and noted in the
  // settings ("bootStep"), so a start that stops part way is known next
  // time: that start is then a safe one, radios off. So is holding A.
  void beginWelcome();
  void runWelcome(float dt, const platform::Input& input);
  void logSpeed(uint32_t now, uint32_t spent);
  void addWelcomeLine(uint16_t colour, const char* format, ...) __attribute__((format(printf, 3, 4)));
  static constexpr int kWelcomeLines = 8;
  os::WelcomeLine welcomeLines_[kWelcomeLines];
  int welcomeCount_ = 0;
  float welcomeFor_ = 0.0f;
  int welcomePhase_ = 0;
  bool safeStart_ = false;
  float runningFor_ = 0.0f;  // since start, until the start counts as good
  bool startGood_ = false;
  uint32_t speedFrom_ = 0, speedWorst_ = 0;
  int speedFrames_ = 0;

  M5Canvas canvas_;
  fx::TouchSmoother touchSmooth_;  // update 56
  fx::Button buttonA_;
  fx::Button buttonB_;
  Screen screen_ = Screen::Pattern;
  bool calmFrame_ = false;  // update 69: this frame was a calm screen (30 a second)
  BrightnessScreen brightness_;
  int savedBrightness_ = fx::kDefaultBrightnessPercent;  // as last saved
  int shownBrightness_ = -1;   // as the panel is set now; -1 before the first time
  NameEditScreen nameEdit_;
  fx::TapDetector nameTap_;    // taps on a Name pattern (a tap shows the hint, update 71)
  static constexpr float kNameHold = 1.0f;  // update 71: seconds held to open the name screen
  float nameHold_ = 0.0f, nameHint_ = 0.0f;
  bool nameHoldDone_ = true;
  const char* shownName() const;
  void drawNameHold();
  char name_[fx::kMaxNameLength + 1] = "";  // set in begin(); never empty after it
#ifndef TOTEM_VISUALIZERS_ONLY
  Party party_;
  DjOverlay dj_;  // the DJ booth over shows that aren't DJ shows (update 57)
#endif
  MenuScreen menu_;
  int menuKind_ = 0;           // which list the menu shows (App.cpp)
  bool eggArmed_ = false;      // Settings, Gizmoth: New egg tapped once
  bool offArmed_ = false;      // Settings: Turn off tapped once
  // Update 70 (the Kids Puck's update 43): off at 3% so the clock keeps the time.
  fx::LowBattery lowBatt_;
  float lowBattWarn_ = 0.0f;   // 0 to 1 through the "charge me" picture
  bool lowBattNow_ = false;
  bool lowBattOn_ = true;      // Settings, Battery and power, Off at 3% ("lowOff")
  void runLowBattery(float dt);
  void drawLowBattery();
  int settingsPage_ = 0;
  uint32_t lastTrailOkMs_ = 0;  // update 65: the watch log's "ok" lines       // which Settings page shows (App.cpp, update 60)
  int category_ = -1;          // the category the app showing was opened from
  int hiddenCats_ = 0;         // menu groups hidden from home (Settings, Show in menu), a bit each
  int homeCats_[32] = {};      // the categories home lists, in order
  int homeCount_ = 0;
  int nyRow() const;           // update 72: 1 when New Year is on home (31 Dec, 1 Jan), else 0
  uint32_t nyOpenSeen_ = 0;    // Party's newYearOpenCount last acted on
  int folder_ = -1;            // the folder open (Light Shows), update 52
  int folderCats_[32] = {};    // the groups that folder lists, in order
  int folderCount_ = 0;
  int showCats_[32] = {};      // Show in menu's rows: the groups and folders
  int showCount_ = 0;
  std::vector<size_t> allShown_;  // All Light Shows less the hidden groups
  bool hidden(int category) const;
  int homeRowOf(int category) const;
  int folderRowOf(int category) const;
  const std::vector<size_t>& appsOf(int category) const;
  void rebuildAllShown();
  void openGroup(int category);
  bool brightnessFromMenu_ = false;
  bool startLast_ = true;      // start on the last app instead of the Clock (on since update 67)
  int lastSaved_ = -1;         // the last app as saved, so it is written only when it changes
  fx::TapDetector clockTap_;   // taps on the Clock
  float bothFor_ = 0.0f;       // seconds A and B have both been held
  bool ignoreTouch_ = false;   // a touch that stopped the strobe, until lifted
  bool helpToggled_ = false;   // this hold of both has already asked for help
  // Update 61: both top buttons put it to sleep (from the Kids Puck).
  bool bothUpSinceStart_ = false;  // both let go at least once since starting
  bool bothCanSleep_ = false;      // this hold of both can end in sleep
  bool offHeld_ = false;           // held past kOffHold: sleeps when let go
  bool sleepNow_ = false;          // let go: sleep after this frame
  void drawTopButtonHold();
  char presses_[8] = "";       // the latest presses, for the secret code
  bool wasLost_ = false;
  int backdropLoaded_ = -1;  // which living art background is open, or -1
  bool lowWarned_ = false;     // the 10% battery warning has shown
  fx::Vec3 gravity_ = {0.0f, 1.0f, 0.0f};  // the motion sensor's last reading
  fx::AudioAnalyzer audio_;
  bool listening_ = false;
  size_t audioFill_ = 0;  // samples in the current 16 ms block (audioBlock)     // the microphone is running
  bool micMissing_ = false;    // the pattern wants it, but it would not start
  Pattern* pattern_ = nullptr;
  size_t index_ = 0;
  uint32_t frame_ = 0;
  uint32_t startMs_ = 0;
  uint32_t lastFrameMs_ = 0;
  bool ready_ = false;
};

// The single app instance, shared by the device and simulator entry points.
App& app();
