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
constexpr size_t kBardoGPTShow = 82;
constexpr size_t kPelagicGPTShow = 83;
constexpr size_t kPucklingGPTApp = 84;

constexpr size_t kRoseGPTShow = 85;
constexpr size_t kFaultlineGPTShow = 86;
constexpr size_t kLivingFaultlineGPTShow = 87;
constexpr size_t kKundaliniGPTShow = 88;
constexpr size_t kBurnGPTShow = 89;
constexpr size_t kLighterGPTShow = 90;
constexpr size_t kBeesGPTShow = 91;
constexpr size_t kFirefliesGPTShow = 92;
constexpr size_t kDiscoGPTShow = 93;
constexpr size_t kMyceliumGPTShow = 94;
constexpr size_t kEntanglementGPTShow = 95;
constexpr size_t kEmberGPTShow = 96;
constexpr size_t kDanceBattleGPTApp = 97;
constexpr size_t kPassportGPTApp = 98;
constexpr size_t kEventPacksGPTApp = 99;
constexpr size_t kGiftBadgesGPTApp = 100;

// ESP-NOW advertises the baseline equivalent. Local selection and the
// negotiated phone pattern list retain the actual GPT IDs.
constexpr size_t crewPatternId(size_t index) {
  switch (index) {
    case kBardoGPTShow: return kBardoShow;
    case kPelagicGPTShow:
    case kPucklingGPTApp: return 19;  // Healing Aura
    case kRoseGPTShow: return 16;
    case kFaultlineGPTShow: return kFaultlineShow;
    case kLivingFaultlineGPTShow: return kLivingFaultlineShow;
    case kKundaliniGPTShow: return 18;
    case kBurnGPTShow: return 26;
    case kLighterGPTShow: return kLighterApp;
    case kBeesGPTShow: return kBeesApp;
    case kFirefliesGPTShow: return kFirefliesApp;
    case kDiscoGPTShow: return 2;
    case kMyceliumGPTShow:
    case kEntanglementGPTShow: return 19;
    case kEmberGPTShow: return kLighterApp;
    case kDanceBattleGPTApp: return 33;
    case kPassportGPTApp:
    case kEventPacksGPTApp:
    case kGiftBadgesGPTApp: return kClockApp;
    default: return index;
  }
}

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
