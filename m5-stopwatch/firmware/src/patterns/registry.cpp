#include "patterns/registry.h"

#include "patterns/AcidRingsPattern.h"
#include "patterns/AkashicRecordsPattern.h"
#include "patterns/AnalogVuPattern.h"
#include "patterns/BoiseArrivalsPattern.h"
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
  };
  return patterns;
}
