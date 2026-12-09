#include "patterns/registry.h"

#include "patterns/AcidRingsPattern.h"
#include "patterns/AkashicRecordsPattern.h"
#include "patterns/AnalogVuPattern.h"
#include "patterns/BoiseArrivalsPattern.h"
#include "patterns/BreathePattern.h"
#include "patterns/ClockPattern.h"
#include "patterns/MeditatePattern.h"
#include "patterns/CrewPattern.h"
#include "patterns/DanceScorePattern.h"
#include "patterns/EarGuardPattern.h"
#include "patterns/SetTimesPattern.h"
#include "patterns/BananaPattern.h"
#include "patterns/DiscoBallPattern.h"
#include "patterns/EyePattern.h"
#include "patterns/FireworksPattern.h"
#include "patterns/GoldenSpiralPattern.h"
#include "patterns/HealingAuraPattern.h"
#include "patterns/GateB14Pattern.h"
#include "patterns/HotDogPattern.h"
#include "patterns/InnerPortalPattern.h"
#include "patterns/KundaliniPattern.h"
#include "patterns/LaserFanPattern.h"
#include "patterns/MandalaPattern.h"
#include "patterns/MarbleMazePattern.h"
#include "patterns/NamePlinkoPattern.h"
#include "patterns/OrbitsPattern.h"
#include "patterns/OrchidPattern.h"
#include "patterns/PlasmaPattern.h"
#include "patterns/RoseBloomPattern.h"
#include "patterns/SacredGeometryPattern.h"
#include "patterns/SacredYoniPattern.h"
#include "patterns/SpiralVortexPattern.h"
#include "patterns/SriYantraPattern.h"
#include "patterns/StarFieldPattern.h"
#include "patterns/TheBurnPattern.h"
#include "patterns/TripleMoonPattern.h"
#include "patterns/TumblePattern.h"
#include "patterns/VuMeterPattern.h"
#include "patterns/WarpTunnelPattern.h"
#include "patterns/LostPattern.h"
#include "patterns/FindPattern.h"
#include "patterns/MessagesPattern.h"
#include "patterns/TimersPattern.h"
#include "patterns/FunMeterPattern.h"
#include "patterns/BounceSeshPattern.h"
#include "patterns/StopwatchPattern.h"
#include "patterns/TallyPattern.h"
#include "patterns/MegaBananaPattern.h"
#include "patterns/SwarmPattern.h"
#include "patterns/LighterPattern.h"
#include "patterns/BeesPattern.h"
#include "patterns/FlashlightPattern.h"
#include "patterns/LeaderPattern.h"
#include "patterns/FirefliesPattern.h"
#include "patterns/HeartbeatPattern.h"
#include "patterns/MoodRingPattern.h"
#include "patterns/ConstellationPattern.h"
#include "patterns/PotatoPattern.h"
#include "patterns/rampage/RampageApps.h"
#include "patterns/rampage/RampageShows.h"
#include "patterns/newyear/NewYearPattern.h"
#include "patterns/BardoPattern.h"
#include "patterns/FaultlinePattern.h"
#ifndef TOTEM_VISUALIZERS_ONLY
#include "patterns/gpt/BardoGalleryPattern.h"
#include "patterns/gpt/PelagicPattern.h"
#include "patterns/gpt/PucklingPattern.h"
#include "patterns/gpt/SignaturePatterns.h"
#include "patterns/gpt/GalleryVariant.h"
#include "patterns/gpt/LocalExperiences.h"
#include "patterns/gpt/NatureGalleryPattern.h"
#endif

const std::vector<Pattern*>& allPatterns() {
  static OrbitsPattern orbits;
  static PlasmaPattern plasma;
  static DiscoBallPattern discoBall;
  static VuMeterPattern vuMeter;
  static AnalogVuPattern analogVu;
  static StarFieldPattern starField;
  static NamePlinkoPattern namePlinko;
  static TumblePattern tumble;
  static MarbleMazePattern marbleMaze;
  static WarpTunnelPattern warpTunnel;
  static MandalaPattern mandala;
  static AcidRingsPattern acidRings;
  static FireworksPattern fireworks;
  static SpiralVortexPattern spiralVortex;
  static LaserFanPattern laserFan;
  static SacredGeometryPattern sacredGeometry;
  static RoseBloomPattern roseBloom;
  static TripleMoonPattern tripleMoon;
  static KundaliniPattern kundalini;
  static HealingAuraPattern healingAura;
  static AkashicRecordsPattern akashicRecords;
  static GoldenSpiralPattern goldenSpiral;
  static OrchidPattern orchid;
  static SacredYoniPattern sacredYoni;
  static InnerPortalPattern innerPortal;
  static SriYantraPattern sriYantra;
  static TheBurnPattern theBurn;
  static BananaPattern banana;
  static HotDogPattern hotDog;
  static GateB14Pattern gateB14;
  static EyePattern eye;
  static CrewPattern crew;
  static EarGuardPattern earGuard;
  static DanceScorePattern danceScore;
  static SetTimesPattern setTimes;
  static BoiseArrivalsPattern boiseArrivals;
  static ClockPattern clock;
  static BreathePattern breathe;
  static MeditatePattern meditate;
  static LostPattern lost;
  static FindPattern find;
  static MessagesPattern messages;
  static TimersPattern timers;
  static FunMeterPattern funMeter;
  static BounceSeshPattern bounceSesh;
  static StopwatchPattern stopwatch;
  static TallyPattern tally;
  static MegaBananaPattern megaBanana;
  static SwarmPattern swarm;
  static LighterPattern lighter;
  static BeesPattern bees;
  static FlashlightPattern flashlight;
  static LeaderPattern leader;
  static FirefliesPattern fireflies;
  static HeartbeatPattern heartbeat;
  static MoodRingPattern moodRing;
  static ConstellationPattern constellation;
  static PotatoPattern potato;
  static BoxPattern box;
  static OrnamentPattern ornament;
  static YuleLogPattern yuleLog;
  static SnowGlobePattern snowGlobe;
  static LightStrandPattern lightStrand;
  static CandyCanePattern candyCane;
  static KrampusPattern krampus;
  static GrinchHeartPattern grinchHeart;
  static SweaterPattern sweater;
  static BellyPattern belly;
  static StampedePattern stampede;
  static UnwrapPattern unwrap;
  static RampagePattern rampage;
  static NorthPolePattern northPole;
  static MistletoePattern mistletoe;
  static NaughtyMeterPattern naughtyMeter;
  static DaresPattern dares;
  static PotatoPattern coal(true);
  static HoHoPattern hoHo;
  static LegLampPattern legLamp;
  static NewYearPattern newYear;
  static BardoPattern bardo;
  static FaultlinePattern faultline;
  static FaultlinePattern livingFaultline(true);
#ifndef TOTEM_VISUALIZERS_ONLY
  static gpt::BardoGalleryPattern bardoGPT;
  static gpt::PelagicPattern pelagic;
  static gpt::PucklingPattern puckling;
  static gpt::RoseGalleryPattern roseGPT;
  static gpt::FaultlineGalleryPattern faultlineGPT(false);
  static gpt::FaultlineGalleryPattern livingFaultlineGPT(true);
  static gpt::KundaliniGalleryPattern kundaliniGPT;
  static gpt::GalleryVariant burnGPT(theBurn, "The Burn GPT");
  static gpt::GalleryVariant lighterGPT(lighter, "Lighter GPT");
  static gpt::GalleryVariant beesGPT(bees, "Bees GPT");
  static gpt::GalleryVariant firefliesGPT(fireflies, "Fireflies GPT");
  static gpt::GalleryVariant discoGPT(discoBall, "Disco Ball GPT");
  static gpt::NatureGalleryPattern mycelium(gpt::NatureGalleryPattern::Scene::Mycelium);
  static gpt::NatureGalleryPattern entanglement(gpt::NatureGalleryPattern::Scene::Entanglement);
  static gpt::NatureGalleryPattern ember(gpt::NatureGalleryPattern::Scene::Ember);
  static gpt::DanceBattlePattern danceBattle;
  static gpt::PassportPattern passport;
  static gpt::EventPacksPattern eventPacks;
  static gpt::GiftBadgesPattern giftBadges;
#endif

  static const std::vector<Pattern*> patterns = {
      &orbits,
      &plasma,
      &discoBall,
      &vuMeter,
      &analogVu,
      &starField,
      &namePlinko,
      &tumble,
      &marbleMaze,
      &warpTunnel,
      &mandala,
      &acidRings,
      &fireworks,
      &spiralVortex,
      &laserFan,
      &sacredGeometry,
      &roseBloom,
      &tripleMoon,
      &kundalini,
      &healingAura,
      &akashicRecords,
      &goldenSpiral,
      &orchid,
      &sacredYoni,
      &innerPortal,
      &sriYantra,
      &theBurn,
      &banana,
      &hotDog,
      &gateB14,
      &eye,
      &crew,
      &earGuard,
      &danceScore,
      &setTimes,
      &boiseArrivals,
      &clock,
      &breathe,
      &meditate,
      &lost,
      &find,
      &messages,
      &timers,
      &funMeter,
      &bounceSesh,
      &stopwatch,
      &tally,
      &megaBanana,
      &swarm,
      &lighter,
      &bees,
      &flashlight,
      &leader,
      &fireflies,
      &heartbeat,
      &moodRing,
      &constellation,
      &potato,
      &box,
      &ornament,
      &yuleLog,
      &snowGlobe,
      &lightStrand,
      &candyCane,
      &krampus,
      &grinchHeart,
      &sweater,
      &belly,
      &stampede,
      &unwrap,
      &rampage,
      &northPole,
      &mistletoe,
      &naughtyMeter,
      &dares,
      &coal,
      &hoHo,
      &legLamp,
      &newYear,
      &bardo,
      &faultline,
      &livingFaultline,
#ifndef TOTEM_VISUALIZERS_ONLY
      &bardoGPT,
      &pelagic,
      &puckling,
      &roseGPT,
      &faultlineGPT,
      &livingFaultlineGPT,
      &kundaliniGPT,
      &burnGPT,
      &lighterGPT,
      &beesGPT,
      &firefliesGPT,
      &discoGPT,
      &mycelium,
      &entanglement,
      &ember,
      &danceBattle,
      &passport,
      &eventPacks,
      &giftBadges,
#endif
  };
#ifdef TOTEM_VISUALIZERS_ONLY
  static const std::vector<Pattern*> shows(patterns.begin(), patterns.begin() + kLightShowCount);
  return shows;
#else
  return patterns;
#endif
}

const std::vector<Category>& allCategories() {
  static const std::vector<Category> categories = {
      {"Santa Rampage", "Route, North Pole, mistletoe", 0.99f, {70, 71, 72, 73, 74, 75}},
      {"Naughty Lights", "Christmas, but make it a rave", 0.36f, {76, 77, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69}},
      {"Beat Shows", "Lights that hit on the kick", 0.83f, {9, 10, 11, 12, 13, 14, 15}},
      {"Just for Fun", "Burn, banana, hot dog, eye", 0.12f, {26, 27, 28, 30}},
      {"For Molly", "Roses, moons, lotuses", 0.93f, {16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 79, 80, 81}},
      {"Justin's Originals", "Where it all started", 0.55f, {0, 1, 2, 3, 4, 5, 6, 7, 8}},
      {"Crew", "Find, message, help", 0.45f, {31, 40, 41, 39}},
      {"Swarm", "All the crew at once", 0.13f, {48, 52, 53, 54, 55, 56, 57, 49, 50}},
      {"Party Games", "Fun meter, dance, bounce", 0.30f, {43, 33, 44}},
      {"Festival", "New Year, set times, tally", 0.75f, {78, 34, 46}},
      {"Utilities", "Flashlight, timers, stopwatch", 0.16f, {51, 42, 45}},
      {"Wellness", "Breathe, meditate, ears", 0.50f, {37, 38, 32}},
      {"Boise", "Flights and gate B14", 0.08f, {35, 29}},
      {"GPT Gallery", "Experimental visual art", 0.77f, {kBardoGPTShow, kPelagicGPTShow, kPucklingGPTApp, kRoseGPTShow, kFaultlineGPTShow,
        kLivingFaultlineGPTShow, kKundaliniGPTShow, kBurnGPTShow, kLighterGPTShow, kBeesGPTShow,
        kFirefliesGPTShow, kDiscoGPTShow, kMyceliumGPTShow, kEntanglementGPTShow, kEmberGPTShow}},
      {"GPT Extras", "Dance, stamps, and palettes", 0.51f, {kDanceBattleGPTApp, kPassportGPTApp, kEventPacksGPTApp, kGiftBadgesGPTApp}},
  };
  return categories;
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
