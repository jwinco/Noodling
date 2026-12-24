#pragma once

#include <vector>

#include "patterns/Pattern.h"

// Every pattern the app can show, in selection order. To add a pattern, create
// its class under src/patterns/ and add one line in registry.cpp.
//
// In the visualizers-only build (TOTEM_VISUALIZERS_ONLY) it holds just the
// light shows, 0 to kLightShowCount - 1, and the buttons step through them
// all, as Justin's firmware does. The full build (Totem OS) adds the apps
// after them and groups everything into the categories below.
const std::vector<Pattern*>& allPatterns();

// The light shows come first: patterns 0 to 30.
constexpr size_t kLightShowCount = 31;

// Where some of the apps are in allPatterns().
constexpr size_t kClockApp = 36;
constexpr size_t kLostApp = 39;
constexpr size_t kMegaBanana = 47;  // the secret: in no category
constexpr size_t kSwarmApp = 48;
constexpr size_t kLighterApp = 49;
constexpr size_t kBeesApp = 50;
constexpr size_t kFlashlightApp = 51;
constexpr size_t kRestApp = 93;      // Kids Puck: the resting screen (parental controls)
constexpr size_t kWordsApp = 94;
constexpr size_t kNumbersApp = 95;
constexpr size_t kCopyMeApp = 96;
constexpr size_t kSleepySheepApp = 98;  // update 7: Bedtime
constexpr size_t kBrushApp = 99;        // update 11: Bedtime
constexpr size_t kFishTankApp = 100;    // update 11: Pretty Lights
// 101 to 106 (update 12): Snowman Globe, Holly, Candle, Liquid Light, Firefly Jar, Koi Pond.
constexpr size_t kTouchCheckApp = 97;  // update 6: Settings, Touch check
constexpr size_t kBatteryTestApp = 107;
constexpr size_t kKindWordsApp = 114;  // update 34
constexpr size_t kWatchLogApp = 113;  // update 29: Settings, System checks
constexpr size_t kDigitalClockApp = 110;  // update 27: the Clock's pages
constexpr size_t kCalendarApp = 111;
constexpr int kClockCategory = 10;  // update 34: Kind Words went before it
constexpr size_t kRoutineApp = 112;  // update 27: Bedtime, the pet's routine          // update 27: the last category  // update 19: Settings, Battery
constexpr size_t kCountdownApp = 108;    // update 23: Holidays
constexpr size_t kHolidaysApp = 109;
constexpr size_t kLeaderApp = 52;
constexpr size_t kFirefliesApp = 53;
constexpr size_t kHeartbeatApp = 54;
constexpr size_t kMoodRingApp = 55;
constexpr size_t kConstellationApp = 56;
constexpr size_t kPotatoApp = 57;
// Santa Rampage (src/patterns/rampage/): twelve light shows, then the tools.
constexpr size_t kFirstRampageShow = 58;  // 58 to 69
constexpr size_t kRampageApp = 70;
constexpr size_t kNorthPoleApp = 71;
constexpr size_t kMistletoeApp = 72;
constexpr size_t kNaughtyMeterApp = 73;
constexpr size_t kDaresApp = 74;
constexpr size_t kCoalApp = 75;
constexpr size_t kHoHoShow = 76;  // update 20: a light show, after the apps
constexpr size_t kNewYearApp = 78;   // update 21
constexpr size_t kBardoShow = 79;    // update 22, for Molly
constexpr size_t kFaultlineShow = 80;
constexpr size_t kLivingFaultlineShow = 81;
constexpr size_t kBardoReimaginedShow = 82;
constexpr size_t kFirstArtShow = 83;  // Living Art: 83 to 91
constexpr size_t kDustyApp = 92;       // the pet

// A group of apps in the Totem OS menu. Its apps are indices into
// allPatterns(), in the order the buttons step through them.
struct Category {
  const char* name;
  const char* blurb;  // a few words under the name
  float hue;          // its colour in the menu
  std::vector<size_t> apps;
};

// The menu's categories, top to bottom. Every app is in at least one,
// except Mega Banana, which only the secret code opens.
const std::vector<Category>& allCategories();

// The first category holding `app`, or -1.
int categoryOf(size_t app);

// A picture background (update 13), or nullptr for none.
Pattern* backdropPattern(int art);

// The pattern number to tell the crew. Patterns 0 to 81 are shared by every
// version of the Party Puck; ours from 82 on are sent as the nearest shared
// one (Painted Bardo as Bardo, Sacred Lotus as Sri Yantra...), so a friend's
// watch on another version (ChatGPT's uses its own 82 and up) never jumps to
// an unrelated pattern. ChatGPT's version does the same with its own.
constexpr size_t kLastSharedPattern = 81;
size_t crewPatternId(size_t local);
