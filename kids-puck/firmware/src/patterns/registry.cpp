#include "patterns/fire/FirePattern.h"
#include "patterns/holiday/KidHolidays.h"
#include "patterns/BrushTeethPattern.h"
#include "patterns/registry.h"

#include <new>
#include <utility>

#include "platform/Platform.h"

#include "patterns/AcidRingsPattern.h"
#include "patterns/AnalogVuPattern.h"
#include "patterns/BreathePattern.h"
#include "patterns/ClockPattern.h"
#include "patterns/ClockPages.h"
#include "patterns/DanceScorePattern.h"
#include "patterns/TouchCheckPattern.h"
#include "patterns/BatteryTestPattern.h"
#include "patterns/WatchLogPattern.h"
#include "patterns/DiscoBallPattern.h"
#include "patterns/FireworksPattern.h"
#include "patterns/GoldenSpiralPattern.h"
#include "patterns/FishTankPattern.h"
#include "patterns/SleepySheepPattern.h"
#include "patterns/MeditatePattern.h"
#include "patterns/art/ArtShows.h"
#include "patterns/SnowmanGlobePattern.h"
#include "patterns/holiday/HolidayShows.h"
#include "patterns/LiquidLightPattern.h"
#include "patterns/FireflyJarPattern.h"
#include "patterns/KoiPondPattern.h"
#include "patterns/LaserFanPattern.h"
#include "patterns/MandalaPattern.h"
#include "patterns/MarbleMazePattern.h"
#include "patterns/NamePlinkoPattern.h"
#include "patterns/OrbitsPattern.h"
#include "patterns/PlasmaPattern.h"
#include "patterns/RoseBloomPattern.h"
#include "patterns/SacredGeometryPattern.h"
#include "patterns/SpiralVortexPattern.h"
#include "patterns/StarFieldPattern.h"
#include "patterns/TumblePattern.h"
#include "patterns/VuMeterPattern.h"
#include "patterns/WarpTunnelPattern.h"
#include "patterns/LostPattern.h"
#include "patterns/TimersPattern.h"
#include "patterns/StopwatchPattern.h"
#include "patterns/BeesPattern.h"
#include "patterns/FlashlightPattern.h"
#include "patterns/FirefliesPattern.h"
#include "patterns/MoodRingPattern.h"
#include "patterns/PotatoPattern.h"
#include "patterns/rampage/RampageShows.h"
#include "patterns/newyear/NewYearPattern.h"
#include "patterns/DustyPattern.h"
#include "patterns/learn/LearnGames.h"
#include "patterns/kind/KindWordsPattern.h"


// Every pattern lives in PSRAM, made once the first time the list is asked
// for: together they would otherwise take over 100 KB of the internal RAM the
// radios need (Tumble alone is 36 KB). Their code is unchanged.
template <typename T, typename... Args>
T& made(Args&&... args) {
  void* memory = platform::allocLarge(sizeof(T), alignof(T));
  return *new (memory) T(std::forward<Args>(args)...);
}

// Kids Puck: the same numbering as the Party Puck, so the crew radio's
// pattern numbers mean the same on both, but only what suits Bjorn (4) and
// Artemis (7) is on this watch. Every other number shows Orbits instead, and
// is in no menu, so it can only be reached by a number from the radio.
const std::vector<Pattern*>& allPatterns() {
  static OrbitsPattern& orbits = made<OrbitsPattern>();
  static PlasmaPattern& plasma = made<PlasmaPattern>();
  static DiscoBallPattern& discoBall = made<DiscoBallPattern>();
  static VuMeterPattern& vuMeter = made<VuMeterPattern>();
  static AnalogVuPattern& analogVu = made<AnalogVuPattern>();
  static StarFieldPattern& starField = made<StarFieldPattern>();
  static NamePlinkoPattern& namePlinko = made<NamePlinkoPattern>();
  static TumblePattern& tumble = made<TumblePattern>();
  static MarbleMazePattern& marbleMaze = made<MarbleMazePattern>();
  static WarpTunnelPattern& warpTunnel = made<WarpTunnelPattern>();
  static MandalaPattern& mandala = made<MandalaPattern>();
  static AcidRingsPattern& rainbowRings = made<AcidRingsPattern>();
  static FireworksPattern& fireworks = made<FireworksPattern>();
  static SpiralVortexPattern& spiralVortex = made<SpiralVortexPattern>();
  static LaserFanPattern& laserFan = made<LaserFanPattern>();
  static SacredGeometryPattern& sacredGeometry = made<SacredGeometryPattern>();
  static RoseBloomPattern& roseBloom = made<RoseBloomPattern>();
  static GoldenSpiralPattern& goldenSpiral = made<GoldenSpiralPattern>();
  static DanceScorePattern& danceScore = made<DanceScorePattern>();
  static ClockPattern& clock = made<ClockPattern>();
  static BreathePattern& breathe = made<BreathePattern>();
  static MeditatePattern& meditate = made<MeditatePattern>();  // back in update 13
  static LostPattern& lost = made<LostPattern>();
  static TimersPattern& timers = made<TimersPattern>();
  static StopwatchPattern& stopwatch = made<StopwatchPattern>();
  static BeesPattern& bees = made<BeesPattern>();
  static FlashlightPattern& flashlight = made<FlashlightPattern>();
  static FirefliesPattern& fireflies = made<FirefliesPattern>();
  static MoodRingPattern& moodRing = made<MoodRingPattern>();
  static PotatoPattern& potato = made<PotatoPattern>();
  static OrnamentPattern& ornament = made<OrnamentPattern>();
  static YuleLogPattern& yuleLog = made<YuleLogPattern>();
  static SnowGlobePattern& snowGlobe = made<SnowGlobePattern>();
  static LightStrandPattern& lightStrand = made<LightStrandPattern>();
  static CandyCanePattern& candyCane = made<CandyCanePattern>();
  static SweaterPattern& sweater = made<SweaterPattern>();
  static BellyPattern& belly = made<BellyPattern>();
  static StampedePattern& stampede = made<StampedePattern>();
  static UnwrapPattern& unwrap = made<UnwrapPattern>();
  static NewYearPattern& newYear = made<NewYearPattern>();
  static DustyPattern& dusty = made<DustyPattern>();
  static RestPattern& rest = made<RestPattern>();
  static WordsPattern& words = made<WordsPattern>();
  static NumbersPattern& numbers = made<NumbersPattern>();
  static CopyMePattern& copyMe = made<CopyMePattern>();
  static TouchCheckPattern& touchCheck = made<TouchCheckPattern>();
  static SleepySheepPattern& sleepySheep = made<SleepySheepPattern>();
  // Update 27: Brush Teeth (99) is now the pet itself (RoutinePaint.inc).
  static FishTankPattern& fishTank = made<FishTankPattern>();
  // Update 12: from the Party Puck (its updates 33, 42, 53, 54).
  static SnowmanGlobePattern& snowmanGlobe = made<SnowmanGlobePattern>();
  static HollyPattern& holly = made<HollyPattern>();
  static CandlePattern& candle = made<CandlePattern>();
  static LiquidLightPattern& liquidLight = made<LiquidLightPattern>();
  static FireflyJarPattern& fireflyJar = made<FireflyJarPattern>();
  static KoiPondPattern& koiPond = made<KoiPondPattern>();
  static BatteryTestPattern& batteryTest = made<BatteryTestPattern>();
  static CountdownPattern& countdown = made<CountdownPattern>();  // update 23
  static HolidaysPattern& holidays = made<HolidaysPattern>();
  static DigitalClockPattern& digitalClock = made<DigitalClockPattern>();  // update 27
  static CalendarPattern& calendar = made<CalendarPattern>();
  static WatchLogPattern& watchLog = made<WatchLogPattern>();  // update 29
  static KindWordsPattern& kindWords = made<KindWordsPattern>();  // update 34
  static FirePattern& fireCandle = made<FirePattern>(FirePattern::Kind::Candle);  // update 40, for Bjorn
  static FirePattern& lighter = made<FirePattern>(FirePattern::Kind::Lighter);
  Pattern* const none = &orbits;  // a number not on this watch

  static const std::vector<Pattern*> patterns = {
      &orbits, &plasma, &discoBall, &vuMeter, &analogVu, &starField, &namePlinko, &tumble, &marbleMaze,  // 0-8
      &warpTunnel, &mandala, &rainbowRings, &fireworks, &spiralVortex, &laserFan, &sacredGeometry,     // 9-15
      &roseBloom, none, none, none, none, &goldenSpiral, none, none, none, none,  // 16-25 (17, 19 off in update 12)
      none, none, none, none, none,  // 26-30 (Banana, 27, off in update 6; Hot Dog, 28, in update 7)
      none, none, &danceScore, none, none,                                                             // 31-35
      &clock, &breathe, &meditate, &lost, none, none, &timers, none, none, &stopwatch, none,  // 36-46 (Bounce Sesh, 44, off in update 12)
      none, none, none, &bees, &flashlight, none, &fireflies, none, &moodRing, none, &potato,  // 47-57
      none, &ornament, &yuleLog, &snowGlobe, &lightStrand, &candyCane, none, none, &sweater, &belly,  // 58-67
      &stampede, &unwrap,                                                                              // 68-69
      none, none, none, none, none, none, none, none, &newYear,                                        // 70-78
      none, none, none, none, none, none, none, none, none, none, none, none, none,                    // 79-91
      &dusty,                                                                                          // 92
      &rest, &words, &numbers, &copyMe,                                                                // 93-96 (Kids Puck)
      &touchCheck,                                                                                     // 97 (update 6)
      &sleepySheep,                                                                                    // 98 (update 7)
      &dusty, &fishTank,  // 99 Brush Teeth (update 27: the pet with a toothbrush; App starts it), 100 (update 11)
      &snowmanGlobe, &holly, &candle, &liquidLight, &fireflyJar, &koiPond,                             // 101-106 (update 12)
      &batteryTest,                                                                                    // 107 (update 19)
      &countdown, &holidays,                                                                           // 108-109 (update 23)
      &digitalClock, &calendar,                                                                        // 110-111 (update 27)
      &dusty,  // 112 Bedtime: the pet's bedtime routine (update 27; App starts it)
      &watchLog,  // 113 Settings, System checks, Watch log (update 29)
      &kindWords,  // 114 Kind Words (update 34)
      &fireCandle, &lighter,  // 115-116 Fire (update 40)
  };
  return patterns;
}

// The home menu lists the Clock, these and Settings, so keep the count at or
// below MenuScreen::kMaxItems - 2 (22); the longest category must fit too.
const std::vector<Category>& allCategories() {
  static const std::vector<Category> categories = {
      {"Pet", "Your pet", 0.80f, {92}},  // update 26: was "Dusty"
      {"Learn", "Words, numbers, copy me", 0.13f, {94, 95, 96}},
      {"Games", "Tilt, shake, dance, catch", 0.30f, {8, 7, 33, 57, 6}},
      {"Holidays", "Countdowns, every holiday, Christmas", 0.99f, {108, 109, 101, 102, 103, 61, 62, 59, 63, 60, 66, 67, 68, 69, 78}},
      {"Dance Party", "Lights that dance to music", 0.83f, {9, 10, 11, 12, 13, 14, 15, 0, 1, 2, 3, 4, 5}},
      {"Pretty Lights", "Fish, koi, fireflies, roses", 0.93f, {100, 106, 105, 104, 16, 21, 53, 50, 55}},
      {"Flashlight", "A night light", 0.14f, {51}},  // update 7: in Silly's place, so saved menu bits line up
      {"Bedtime", "Bath, brush, story, bed, sheep", 0.62f, {112, 99, 98, 37, 38}},
      // Update 27: Timers and Stopwatch moved to the Clock's pages.
      {"Grown-ups", "If lost", 0.45f, {39}},
      // Update 34: after the others, so the saved Show in menu bits line up.
      {"Kind Words", "Kind words in your grown-up's voice", 0.12f, {114}},
      // Update 40 (for Bjorn): after the others, so the saved Show in menu bits line up.
      {"Fire", "A candle and a lighter", 0.06f, {115, 116}},
      // Update 27: the Clock's pages (not on the home screen: the Clock is).
      {"Clock", "Clock, digital, calendar, timers", 0.58f, {36, 110, 111, 42, 45}},
  };
  return categories;
}

size_t crewPatternId(size_t local) {
  // 82 Bardo Reimagined, 83 to 91 Living Art, 92 Dusty; Kids Puck: 93 the
  // rest screen, 94 to 96 the learning games, 97 the Touch check, 98 Sleepy Sheep and 99 Brush Teeth, sent as the Clock; 100 Fish Tank as Fireflies;
  // update 12, from the Party Puck: 101 Snowman Globe as Tumble, 102 Holly as Light Strand,
  // 103 Candle as Yule Log, 104 Liquid Light as Plasma, 105 Firefly Jar as Fireflies, 106 Koi Pond as Star Field; 107 the battery test as the Clock;
  // update 23: 108 Countdown as the Clock, 109 Holidays as Fireworks; update 27: 110 and 111, the Clock pages, and 112 the bedtime routine, as the Clock; update 29: 113 the Watch log as the Clock; update 34: 114 Kind Words as the Clock; update 40: 115 and 116, Fire, as Yule Log.
  static constexpr uint8_t kShared[] = {79, 79, 80, 16, 19, 21, 18, 26, 2, 25, 43, 36, 36, 36, 36, 36, 36, 36, 53, 7, 62, 60, 1, 53, 5, 36, 36, 12, 36, 36, 36, 36, 36, 60, 60};
  if (local <= kLastSharedPattern) return local;
  const size_t i = local - (kLastSharedPattern + 1);
  return i < sizeof(kShared) ? kShared[i] : local;
}

// Update 13: the picture backgrounds, made in PSRAM the first time each is
// chosen (os::kBackdrops' art numbers).
Pattern* backdropPattern(int art) {
  static ArtPattern* pieces[kBackdropPieces] = {};
  if (art < 0 || art >= kBackdropPieces) return nullptr;
  if (pieces[art] == nullptr) pieces[art] = &made<ArtPattern>(backdropRecipe(art));
  return pieces[art];
}

int categoryOf(size_t app) {
  const auto& categories = allCategories();
  for (size_t c = 0; c < categories.size(); ++c) {
    for (size_t a : categories[c].apps) {
      if (a == app) return static_cast<int>(c);
    }
  }
  return -1;
}
