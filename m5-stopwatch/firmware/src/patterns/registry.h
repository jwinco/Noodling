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
// The visualizers build has 21 of them (Molly's ten, 16 to 25, are in her
// edition only since update 44), plus Devin's Fun Meter last (update 64).
constexpr size_t kVisualizerShows = 15;  // 22 until update 71 (seven archived or moved to Games)

// Where some of the apps are in allPatterns().
constexpr size_t kClockApp = 36;
constexpr size_t kLostApp = 39;
constexpr size_t kMegaBanana = 47;  // the secret: in no category
constexpr size_t kSwarmApp = 48;
constexpr size_t kLighterApp = 49;
constexpr size_t kBeesApp = 50;
constexpr size_t kFlashlightApp = 51;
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
constexpr size_t kLegLampShow = 77;  // update 21
constexpr size_t kNewYearApp = 78;   // update 21
constexpr size_t kBardoShow = 79;    // update 22, for Molly
constexpr size_t kFaultlineShow = 80;
constexpr size_t kLivingFaultlineShow = 81;
constexpr size_t kBardoReimaginedShow = 82;
constexpr size_t kFirstArtShow = 83;  // Living Art: 83 to 91
constexpr size_t kDustyApp = 92;       // the pet
constexpr size_t kSnowmanGlobeShow = 93;
constexpr size_t kHollyShow = 94;      // update 42: Holiday, no beat
constexpr size_t kCandleShow = 95;
// Update 45: the Dragon Piggy series for Celeste, in every full build.
constexpr size_t kDragonPiggyShow = 115;
// Celeste's pictures as living art (update 45): 117 to 120.
constexpr size_t kCelesteArtFirst = 117;  // and 114, 116, 121, 122 since update 47
// Molly's shows: 16 to 25, 79 to 81 and 110 to 113. Only her edition
// (TOTEM_MOLLY, update 44) has them; the others' full builds hold stand-ins
// at those numbers, and her group, For Molly, is first in her menu.

// A group of apps in the Totem OS menu. Its apps are indices into
// allPatterns(), in the order the buttons step through them.
struct Category {
  const char* name;
  const char* blurb;  // a few words under the name
  float hue;          // its colour in the menu
  std::vector<size_t> apps;
  int parent = -1;     // the folder it is in, or -1 for the home menu (update 52)
  bool folder = false;  // a folder of groups (Light Shows): no apps of its own
  bool all = false;     // every show in its folder's groups, one after another
};

// The menu's groups and folders, top to bottom. Home lists those with no
// parent; a folder lists its own. Every app is in a group, except Mega
// Banana, which only the secret code opens.
const std::vector<Category>& allCategories();

#ifdef TOTEM_MOLLY
// Molly's living art backgrounds (os::kBackdrops' art), made the first time
// each is asked for. Not in the pattern list.
Pattern* backdropPattern(int art);
// The same pieces glowing 60 times a minute, for her Meditate (update 51).
Pattern* meditationArt(int art);
#endif

// The first category holding `app`, or -1.
int categoryOf(size_t app);

// The pattern number to tell the crew. Patterns 0 to 81 are shared by every
// version of the Party Puck; ours from 82 on are sent as the nearest shared
// one (Painted Bardo as Bardo, Sacred Lotus as Sri Yantra...), so a friend's
// watch on another version (ChatGPT's uses its own 82 and up) never jumps to
// an unrelated pattern. ChatGPT's version does the same with its own.
constexpr size_t kLastSharedPattern = 81;
// Settings, Touch check (update 56): in no menu, Settings opens it.
constexpr size_t kTouchCheckApp = 132;
// Settings, System checks, Watch log (update 65): in no menu either.
constexpr size_t kWatchLogApp = 134;
size_t crewPatternId(size_t local);
