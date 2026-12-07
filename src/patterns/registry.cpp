#include "patterns/registry.h"

#include "patterns/AcidRingsPattern.h"
#include "patterns/AnalogVuPattern.h"
#include "patterns/DiscoBallPattern.h"
#include "patterns/FireworksPattern.h"
#include "patterns/LaserFanPattern.h"
#include "patterns/MandalaPattern.h"
#include "patterns/MarbleMazePattern.h"
#include "patterns/NamePlinkoPattern.h"
#include "patterns/OrbitsPattern.h"
#include "patterns/PlasmaPattern.h"
#include "patterns/SacredGeometryPattern.h"
#include "patterns/SpiralVortexPattern.h"
#include "patterns/StarFieldPattern.h"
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
  };
  return patterns;
}
