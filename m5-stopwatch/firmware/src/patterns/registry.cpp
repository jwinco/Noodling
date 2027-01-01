#include "patterns/registry.h"

#include <cstring>
#include <new>
#include <utility>

#include "platform/Platform.h"

#include "patterns/AcidRingsPattern.h"
#include "patterns/AkashicRecordsPattern.h"
#include "patterns/AnalogVuPattern.h"
#include "patterns/BoiseArrivalsPattern.h"
#include "patterns/BreathePattern.h"
#include "patterns/ClockPattern.h"
#include "patterns/MeditatePattern.h"
#include "patterns/MollyMeditatePattern.h"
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
#include "patterns/LiquidLightPattern.h"
#include "patterns/FireflyJarPattern.h"
#include "patterns/KoiPondPattern.h"
#include "patterns/partypack/DevinFunMeterPattern.h"
#include "patterns/TouchCheckPattern.h"
#include "patterns/holiday/NutcrackerPattern.h"
#include "patterns/WatchLogPattern.h"
#include "patterns/dj/TurntablePattern.h"
#include "patterns/HelloNamePattern.h"
#include "patterns/dj/DjShows.h"
#ifdef TOTEM_MOLLY
#include "patterns/RadiancePattern.h"
#endif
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
#include "patterns/BardoReimaginedPattern.h"
#include "patterns/art/ArtShows.h"
#include "patterns/FaultlinePattern.h"
#include "patterns/DustyPattern.h"
#include "patterns/SnowmanGlobePattern.h"
#include "patterns/holiday/HolidayShows.h"
#include "patterns/celeste/CelesteShows.h"


// Every pattern lives in PSRAM, made once the first time the list is asked
// for: together they would otherwise take over 100 KB of the internal RAM the
// radios need (Tumble alone is 36 KB). Their code is unchanged.
template <typename T, typename... Args>
T& made(Args&&... args) {
  void* memory = platform::allocLarge(sizeof(T), alignof(T));
  return *new (memory) T(std::forward<Args>(args)...);
}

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
  static AcidRingsPattern& acidRings = made<AcidRingsPattern>();
  static FireworksPattern& fireworks = made<FireworksPattern>();
  static SpiralVortexPattern& spiralVortex = made<SpiralVortexPattern>();
  static LaserFanPattern& laserFan = made<LaserFanPattern>();
  static SacredGeometryPattern& sacredGeometry = made<SacredGeometryPattern>();
#ifdef TOTEM_MOLLY  // Molly's own shows (16 to 25) are only in her edition
  static RoseBloomPattern& roseBloom = made<RoseBloomPattern>();
  static TripleMoonPattern& tripleMoon = made<TripleMoonPattern>();
  static KundaliniPattern& kundalini = made<KundaliniPattern>();
  static HealingAuraPattern& healingAura = made<HealingAuraPattern>();
  static AkashicRecordsPattern& akashicRecords = made<AkashicRecordsPattern>();
  static GoldenSpiralPattern& goldenSpiral = made<GoldenSpiralPattern>();
  static OrchidPattern& orchid = made<OrchidPattern>();
  static SacredYoniPattern& sacredYoni = made<SacredYoniPattern>();
  static InnerPortalPattern& innerPortal = made<InnerPortalPattern>();
  static SriYantraPattern& sriYantra = made<SriYantraPattern>();
#endif
  static TheBurnPattern& theBurn = made<TheBurnPattern>();
  static BananaPattern& banana = made<BananaPattern>();
  static HotDogPattern& hotDog = made<HotDogPattern>();
#ifndef TOTEM_TAP  // the TAP friend build has nothing of Boise (update 48)
  static GateB14Pattern& gateB14 = made<GateB14Pattern>();
#endif
  static EyePattern& eye = made<EyePattern>();
#ifdef TOTEM_VISUALIZERS_ONLY
  // Only the light shows. Leaving the rest unmentioned keeps their code,
  // buffers and paintings out of this build altogether.
  // Devin's Fun Meter (update 64, the owner asked): last, so the others keep their places.
  static DevinFunMeterPattern& devinMeter = made<DevinFunMeterPattern>();
  // Update 71 (the owner's light show review): Orbits, Star Field, Acid
  // Rings and The Burn archived, and Name Plinko, Tumble and Marble Maze
  // moved to the full build's Games, so they're out of this build's list.
  // Their code stays (see m5-stopwatch/archive/light-shows/).
  static const std::vector<Pattern*> shows = {
      &plasma,       &discoBall,   &vuMeter,       &analogVu,     &warpTunnel,     &mandala,      &fireworks,
      &spiralVortex, &laserFan,    &sacredGeometry, &banana,      &hotDog,         &gateB14,      &eye,
      &devinMeter,
  };
  (void)orbits, (void)starField, (void)namePlinko, (void)tumble, (void)marbleMaze, (void)acidRings, (void)theBurn;
  // Update 44 took Molly's ten (16 to 25) out: they are in her edition only.
  static_assert(kVisualizerShows == 15, "the visualizers build lists the light shows by hand");
  return shows;
#else
  static CrewPattern& crew = made<CrewPattern>();
  static EarGuardPattern& earGuard = made<EarGuardPattern>();
  static DanceScorePattern& danceScore = made<DanceScorePattern>();
  static SetTimesPattern& setTimes = made<SetTimesPattern>();
#ifndef TOTEM_TAP
  static BoiseArrivalsPattern& boiseArrivals = made<BoiseArrivalsPattern>();
#endif
  static ClockPattern& clock = made<ClockPattern>();
  static BreathePattern& breathe = made<BreathePattern>();
  static MeditatePattern& meditate = made<MeditatePattern>();
  static LostPattern& lost = made<LostPattern>();
  static FindPattern& find = made<FindPattern>();
  static MessagesPattern& messages = made<MessagesPattern>();
  static TimersPattern& timers = made<TimersPattern>();
  static FunMeterPattern& funMeter = made<FunMeterPattern>();
  static BounceSeshPattern& bounceSesh = made<BounceSeshPattern>();
  static StopwatchPattern& stopwatch = made<StopwatchPattern>();
  static TallyPattern& tally = made<TallyPattern>();
  static MegaBananaPattern& megaBanana = made<MegaBananaPattern>();
  static SwarmPattern& swarm = made<SwarmPattern>();
  static LighterPattern& lighter = made<LighterPattern>();
  static BeesPattern& bees = made<BeesPattern>();
  static FlashlightPattern& flashlight = made<FlashlightPattern>();
  static LeaderPattern& leader = made<LeaderPattern>();
  static FirefliesPattern& fireflies = made<FirefliesPattern>();
  static HeartbeatPattern& heartbeat = made<HeartbeatPattern>();
  static MoodRingPattern& moodRing = made<MoodRingPattern>();
  static ConstellationPattern& constellation = made<ConstellationPattern>();
  static PotatoPattern& potato = made<PotatoPattern>();
  static BoxPattern& box = made<BoxPattern>();
  static OrnamentPattern& ornament = made<OrnamentPattern>();
  static YuleLogPattern& yuleLog = made<YuleLogPattern>();
  static SnowGlobePattern& snowGlobe = made<SnowGlobePattern>();
  static LightStrandPattern& lightStrand = made<LightStrandPattern>();
  static CandyCanePattern& candyCane = made<CandyCanePattern>();
  static KrampusPattern& krampus = made<KrampusPattern>();
  static GrinchHeartPattern& grinchHeart = made<GrinchHeartPattern>();
  static SweaterPattern& sweater = made<SweaterPattern>();
  static BellyPattern& belly = made<BellyPattern>();
  static StampedePattern& stampede = made<StampedePattern>();
  static UnwrapPattern& unwrap = made<UnwrapPattern>();
#ifndef TOTEM_TAP  // the Rampage route app is Boise's bar crawl; TAP has the rest (update 49)
  static RampagePattern& rampage = made<RampagePattern>();
#endif
  static NorthPolePattern& northPole = made<NorthPolePattern>();
  static MistletoePattern& mistletoe = made<MistletoePattern>();
  static NaughtyMeterPattern& naughtyMeter = made<NaughtyMeterPattern>();
  static DaresPattern& dares = made<DaresPattern>();
  static PotatoPattern& coal = made<PotatoPattern>(true);
  static HoHoPattern& hoHo = made<HoHoPattern>();
  static LegLampPattern& legLamp = made<LegLampPattern>();
  static NewYearPattern& newYear = made<NewYearPattern>();
#ifdef TOTEM_MOLLY
  static BardoPattern& bardo = made<BardoPattern>();
  static FaultlinePattern& faultline = made<FaultlinePattern>();
  static FaultlinePattern& livingFaultline = made<FaultlinePattern>(true);
#endif
  static BardoReimaginedPattern& bardoReimagined = made<BardoReimaginedPattern>();
  static DustyPattern& dusty = made<DustyPattern>();
  static SnowmanGlobePattern& snowmanGlobe = made<SnowmanGlobePattern>();
  static HollyPattern& holly = made<HollyPattern>();
  static CandlePattern& candle = made<CandlePattern>();
  static ArtPattern& irisArt = made<ArtPattern>(galleryRecipe(0));
  static ArtPattern& skullArt = made<ArtPattern>(galleryRecipe(1));
  static ArtPattern& moonJellyArt = made<ArtPattern>(galleryRecipe(2));
  static ArtPattern& crystalEggArt = made<ArtPattern>(galleryRecipe(3));
  static ArtPattern& alienGlowArt = made<ArtPattern>(galleryRecipe(4));
  static ArtPattern& obsidianArt = made<ArtPattern>(galleryRecipe(5));
  static ArtPattern& serpentArt = made<ArtPattern>(galleryRecipe(6));
  static ArtPattern& theManArt = made<ArtPattern>(galleryRecipe(7));
  static ArtPattern& flipLighterArt = made<ArtPattern>(galleryRecipe(8));
  static ArtPattern& honeybeeArt = made<ArtPattern>(galleryRecipe(9));
  static ArtPattern& mirrorBallArt = made<ArtPattern>(galleryRecipe(10));
  static ArtPattern& grillDogArt = made<ArtPattern>(galleryRecipe(11));
  static ArtPattern& ornamentArt = made<ArtPattern>(galleryRecipe(12));
  static ArtPattern& fireplaceArt = made<ArtPattern>(galleryRecipe(13));
#ifndef TOTEM_TAP  // Celeste's group is in the B14 and Molly builds only
  static DragonPiggyPattern& dragonPiggy = made<DragonPiggyPattern>();
  static ArtPattern& laserPiggyArt = made<ArtPattern>(celesteRecipe(0));
  static ArtPattern& fightForLoveArt = made<ArtPattern>(celesteRecipe(1));
  static ArtPattern& laserHaloArt = made<ArtPattern>(celesteRecipe(2));
  static ArtPattern& shadesDuoArt = made<ArtPattern>(celesteRecipe(3));
  static ArtPattern& teamCelesteArt = made<ArtPattern>(celesteRecipe(4));
  static ArtPattern& piggyBadgeArt = made<ArtPattern>(celesteRecipe(5));
  static ArtPattern& celesteLettersArt = made<ArtPattern>(celesteRecipe(6));
  static ArtPattern& piggyLettersArt = made<ArtPattern>(celesteRecipe(7));
#endif
#ifdef TOTEM_MOLLY
  static ArtPattern& moonArt = made<ArtPattern>(galleryRecipe(14));
  static ArtPattern& rosePetalArt = made<ArtPattern>(galleryRecipe(15));
  static ArtPattern& orchidPetalArt = made<ArtPattern>(galleryRecipe(16));
  static ArtPattern& tealSlateArt = made<ArtPattern>(galleryRecipe(17));
  static MollyMeditatePattern& mollyMeditate = made<MollyMeditatePattern>();  // update 51
#endif
  static LiquidLightPattern& liquidLight = made<LiquidLightPattern>();  // update 53, every full build
  static FireflyJarPattern& fireflyJar = made<FireflyJarPattern>();
  static KoiPondPattern& koiPond = made<KoiPondPattern>();
  static HelloNamePattern& helloName = made<HelloNamePattern>();  // update 54, every full build
  static DevinFunMeterPattern& devinFunMeter = made<DevinFunMeterPattern>();  // update 55, Devin's
  static TouchCheckPattern& touchCheck = made<TouchCheckPattern>();  // update 56, Settings opens it
  static WatchLogPattern& watchLog = made<WatchLogPattern>();  // update 65, from the Kids Puck
  static NutcrackerPattern& nutcracker = made<NutcrackerPattern>();  // update 66
  static TurntablePattern& turntable = made<TurntablePattern>();  // update 57: the DJ's deck
#ifndef TOTEM_TAP  // the DJ booth's shows are the B14 crew's (update 54)
  static N2NPattern& n2n = made<N2NPattern>();
  static RampageDjPattern& rampageDj = made<RampageDjPattern>();
  static SantaStripPattern& santaStrip = made<SantaStripPattern>();
#endif
#ifdef TOTEM_MOLLY
  static RadiancePattern& radiance = made<RadiancePattern>();  // update 54, hers only
#endif

// Molly's shows keep their numbers in every full build, so the crew radio
// and the categories mean the same everywhere. In everyone else's (update
// 44) each number holds a show they do have instead: if Molly's watch is
// followed, a friend's shows something like hers.
#ifdef TOTEM_MOLLY
#define MOLLY(hers, standIn) &hers
#else
#define MOLLY(hers, standIn) &standIn
#endif
// The same for the TAP friend build (update 48): no Boise, B14, Santa
// Rampage or Celeste, each number holding a show TAP has.
#ifdef TOTEM_TAP
#define NOT_TAP(ours, standIn) &standIn
#else
#define NOT_TAP(ours, standIn) &ours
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
      MOLLY(roseBloom, mandala),
      MOLLY(tripleMoon, starField),
      MOLLY(kundalini, spiralVortex),
      MOLLY(healingAura, plasma),
      MOLLY(akashicRecords, warpTunnel),
      MOLLY(goldenSpiral, spiralVortex),
      MOLLY(orchid, mandala),
      MOLLY(sacredYoni, sacredGeometry),
      MOLLY(innerPortal, warpTunnel),
      MOLLY(sriYantra, sacredGeometry),
      &theBurn,
      &banana,
      &hotDog,
      NOT_TAP(gateB14, eye),
      &eye,
      &crew,
      &earGuard,
      &danceScore,
      &setTimes,
      NOT_TAP(boiseArrivals, crew),
      &clock,
      &breathe,
      MOLLY(mollyMeditate, meditate),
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
      NOT_TAP(rampage, swarm),
      &northPole,
      &mistletoe,
      &naughtyMeter,
      &dares,
      &coal,
      &hoHo,
      &legLamp,
      &newYear,
      MOLLY(bardo, paintedBardo),
      MOLLY(faultline, paintedFaultline),
      MOLLY(livingFaultline, paintedFaultline),
      &bardoReimagined,
      &paintedBardo,
      &paintedFaultline,
      &paintedRose,
      &jellyfishArt,
      &myceliumArt,
      &paintedKundalini,
      &paintedBurn,
      &paintedDiscoBall,
      &sacredLotusArt,
      &dusty,
      &snowmanGlobe,
      &holly,
      &candle,
      &irisArt,
      &skullArt,
      &moonJellyArt,
      &crystalEggArt,
      &alienGlowArt,
      &obsidianArt,
      &serpentArt,
      &theManArt,
      &flipLighterArt,
      &honeybeeArt,
      &mirrorBallArt,
      &grillDogArt,
      &ornamentArt,
      &fireplaceArt,
      MOLLY(moonArt, moonJellyArt),
      MOLLY(rosePetalArt, paintedRose),
      MOLLY(orchidPetalArt, paintedRose),
      MOLLY(tealSlateArt, obsidianArt),
      NOT_TAP(teamCelesteArt, fireworks),  // 114: drawn Team Celeste until update 46, ChatGPT's picture since 47
      NOT_TAP(dragonPiggy, banana),
      NOT_TAP(piggyBadgeArt, banana),  // 116: Dance Commander until update 46, Piggy Badge since 47
      NOT_TAP(laserPiggyArt, discoBall),
      NOT_TAP(fightForLoveArt, mandala),
      NOT_TAP(laserHaloArt, laserFan),
      NOT_TAP(shadesDuoArt, warpTunnel),
      NOT_TAP(celesteLettersArt, fireworks),
      NOT_TAP(piggyLettersArt, banana),
      &liquidLight,  // 123, update 53
      &fireflyJar,   // 124
      &koiPond,      // 125
      NOT_TAP(n2n, laserFan),          // 126, update 54
      NOT_TAP(rampageDj, hoHo),        // 127
      NOT_TAP(santaStrip, hoHo),       // 128
      &helloName,                      // 129
      MOLLY(radiance, liquidLight),    // 130
      &devinFunMeter,                  // 131, update 55
      &touchCheck,                     // 132, update 56: Settings, Touch check
      &turntable,                      // 133, update 57
      &watchLog,                       // 134, update 65: Settings, System checks, Watch log
      &nutcracker,                     // 135, update 66: Nutcracker Badge
  };
  return patterns;
#undef MOLLY
#undef NOT_TAP
#endif
}

// Update 52 (the owner: "simpler and easier to navigate"): home holds the
// Clock, a few groups, the Light Shows folder and Settings, last. Light Shows
// opens on "All Light Shows" (B and A step through every show) and then its
// groups, with similar old groups put together. Keep each list at or below
// MenuScreen::kMaxItems (24); All Light Shows has no list of its own.
namespace {
#ifdef TOTEM_MOLLY
constexpr int kLightShows = 1;  // the folder's place in the list below (after For Molly)
#else
constexpr int kLightShows = 0;  // the folder's place in the list below
#endif
constexpr int kSeasonalMark = -2;  // in the Seasonal folder, wherever it lands (update 62)
}

const std::vector<Category>& allCategories() {
  static const std::vector<Category> categories = [] {
    std::vector<Category> c = {
#ifdef TOTEM_MOLLY  // her own shows keep their place at the top of her home
        {"For Molly", "Roses, moons, lotuses", 0.48f,
         {110, 130, 17, 18, 19, 20, 21, 22, 23, 24, 25, 79, 80, 81, 111, 112, 113}},
#endif
        {"Light Shows", "Every show, sorted into groups", 0.83f, {}, -1, true},
        {"All Light Shows", "Every show - B and A step through", 0.92f, {}, kLightShows, false, true},
        {"Beat Shows", "Hit on the kick, and Justin's originals", 0.83f,
         {9, 10, 12, 13, 14, 15, 131, 1, 2, 3, 4}, kLightShows},  // update 71: 0, 5, 11 archived; 6, 7, 8, 123 to 125 to Games  // 131 Devin's meter here too (update 63)
        {"Living Art", "Paintings that dance", 0.80f,
         {83, 84, 85, 86, 87, 89, 91, 96, 97, 98, 99, 101, 107}, kLightShows},  // update 71: 88, 90, 100, 102 to 106 archived
#ifdef TOTEM_TAP
        {"Just for Fun", "Banana, hot dog, eye, name tag", 0.12f, {27, 28, 30, 129, 133}, kLightShows},
#else
        {"Just for Fun", "Banana, hot dog, gate B14, name tag", 0.12f, {27, 28, 29, 30, 129}, kLightShows},  // update 71: 26 archived
        {"Dragon Piggy", "Celeste's name signs and photos", 0.90f, {121, 122, 117, 118, 119, 120},  // update 73: 115, 114, 116 archived
         kLightShows},
        {"DJ Booth", "N2N and the Turntable", 0.78f, {126, 133}, kLightShows},
#endif
        {"Crew", "Find, message, swarm together", 0.45f, {31, 40, 41, 39, 48, 52, 53, 54, 55, 56, 57, 49, 50}},
        {"Party", "Gizmoth, fun meter, set times", 0.30f, {43, 131, 33, 44, 92, 34, 46}},
        // Update 71 (the owner: "interactive games of sorts"): tilt, shake
        // and touch toys, out of Beat Shows.
        {"Games", "Tilt, shake and touch toys", 0.08f, {8, 7, 6, 123, 124, 125}},
#ifdef TOTEM_TAP
        {"Tools", "Flashlight, timers, stopwatch", 0.16f, {51, 42, 45}},
#else
        {"Tools", "Flashlight, timers, flights", 0.16f, {51, 42, 45, 35}},
#endif
        {"Wellness", "Breathe, meditate, ears", 0.50f, {37, 38, 32}},
        // Update 62 (the owner, after the Rampage): the holidays in a folder
        // of their own at the bottom, out of All Light Shows.
#ifdef TOTEM_TAP
        {"Seasonal", "New Year, holiday lights, North Pole", 0.99f, {}, -1, true},
        {"New Year", "The countdown to midnight", 0.14f, {78}, kSeasonalMark},
        {"Seasonal Lights", "Snowmen, Santas, Christmas raves", 0.02f,
         {93, 76, 77, 58, 59, 61, 62, 64, 68}, kSeasonalMark},  // update 71: the rest archived
        {"North Pole", "Cues, mistletoe, dares", 0.99f, {71, 72, 73, 74, 75}, kSeasonalMark},
#else
        {"Seasonal", "New Year, holiday lights, Rampage", 0.99f, {}, -1, true},
        {"New Year", "The countdown to midnight", 0.14f, {78}, kSeasonalMark},
        {"Holiday Lights", "Snowmen, Santas, Christmas raves", 0.02f,
         {93, 76, 77, 58, 59, 61, 62, 64, 68, 128}, kSeasonalMark},  // update 71: the rest archived
        {"Santa Rampage", "Route, North Pole, mistletoe", 0.99f, {70, 71, 72, 73, 74, 75}, kSeasonalMark},
#endif
    };
    // The Seasonal folder's groups point at it.
    int seasonal = -1;
    for (size_t i = 0; i < c.size(); ++i) {
      if (c[i].folder && std::strcmp(c[i].name, "Seasonal") == 0) seasonal = static_cast<int>(i);
    }
    for (Category& g : c) {
      if (g.parent == kSeasonalMark) g.parent = seasonal;
    }
    // All Light Shows: every group in its folder, in menu order (in Molly's
    // edition her own shows first).
    for (Category& all : c) {
      if (!all.all) continue;
#ifdef TOTEM_MOLLY
      all.apps = c[0].apps;
#endif
      for (const Category& g : c) {
        if (&g != &all && !g.all && g.parent == all.parent) all.apps.insert(all.apps.end(), g.apps.begin(), g.apps.end());
      }
    }
    return c;
  }();
  return categories;
}

size_t crewPatternId(size_t local) {
  // 82 Bardo Reimagined, 83 to 91 Living Art, 92 Gizmoth (was Dusty), 93 Snowman Globe (as
  // Justin's Tumble, whose squares swirl like snow when shaken), 94 Holly (as Light Strand),
  // 95 Candle (as Yule Log Inferno), then update 43's living art: 96 to 107 the
  // Gallery, 108 Ornament, 109 Fireplace, 110 to 113 Molly's (Moon, Rose Petal,
  // Orchid Petal, Teal Slate), then the Dragon Piggy series: Team Celeste (as
  // Beat Fireworks), Dragon Piggy (as Banana), Piggy Badge (as Banana),
  // and Celeste's living art: Laser Piggy (as Disco Ball), Fight For Love (as
  // Mandala), Laser Halo (as Laser Fan), Shades Duo (as Warp Tunnel), Celeste
  // Letters (as Beat Fireworks), Piggy Letters (as Banana). Update 53: Liquid
  // Light (as Plasma), Firefly Jar (as Fireflies), Koi Pond (as Star Field).
  // Update 54: N2N (as Laser Fan), Rampage DJ and Santa Strip (as Ho Ho Ho's),
  // Hello My Name Is (as Beat Fireworks), Radiance (as Molly's orchid, 22).
  // The DJ booth's Show cue sends our own numbers, not these.
  // Update 55: Devin's Fun Meter (as the Fun Meter, 43).
  // Update 56: Touch check (as the Clock, 36).
  // Update 57: Turntable (as Disco Ball, 2: it spins).
  // Update 65: Watch log (as the Clock, 36).
  // Update 66: Nutcracker Badge (as Ho Ho Ho's, 76: a figure for Christmas).
  static constexpr uint8_t kShared[] = {79, 79, 80, 16, 19, 21, 18, 26, 2, 25, 43, 7, 62, 60,
                                        10, 30, 13, 12, 5, 11, 9, 26, 26, 0, 2, 28, 59, 60, 17, 18, 22, 19,
                                        12, 27, 27, 2, 10, 14, 9, 12, 27, 1, 53, 5, 14, 76, 76, 12, 22, 43, 36, 2, 36, 76};
  if (local <= kLastSharedPattern) return local;
  const size_t i = local - (kLastSharedPattern + 1);
  // Update 68: a new show with no row yet goes out as the Clock (36), never
  // as its own number, which means something else on other editions.
  return i < sizeof(kShared) ? kShared[i] : 36;
}

#ifdef TOTEM_MOLLY
Pattern* backdropPattern(int art) {
  static ArtPattern* pieces[kBackdropPieces] = {};
  if (art < 0 || art >= kBackdropPieces) return nullptr;
  if (pieces[art] == nullptr) pieces[art] = &made<ArtPattern>(backdropRecipe(art));
  return pieces[art];
}

Pattern* meditationArt(int art) {
  static ArtPattern* pieces[kBackdropPieces] = {};
  if (art < 0 || art >= kBackdropPieces) return nullptr;
  if (pieces[art] == nullptr) pieces[art] = &made<ArtPattern>(meditationRecipe(art));
  return pieces[art];
}
#endif

int categoryOf(size_t app) {
  const auto& categories = allCategories();
  for (size_t c = 0; c < categories.size(); ++c) {
    if (categories[c].all) continue;  // its own group, not All Light Shows
    for (size_t a : categories[c].apps) {
      if (a == app) return static_cast<int>(c);
    }
  }
  return -1;
}
