// The Dance Commander badge's ranks (update 45, for Celeste): the wearer is
// promoted every 16 beats, from Cadet up to Dance Commander, holds the top
// rank for two promotions' worth of beats, then starts over. No hardware or
// graphics, so it unit-tests on the host.
#pragma once

#include <cstdint>

namespace fx {

constexpr int kDanceRanks = 9;           // Cadet ... Dance Commander
constexpr uint32_t kBeatsPerRank = 16;
constexpr uint32_t kTopRankBeats = 32;   // how long Dance Commander lasts

// The rank after `beats` beats: 0 Cadet to kDanceRanks - 1 Dance Commander.
int danceRank(uint32_t beats);

// Its name, as shown on the badge ("Sergeant").
const char* danceRankName(int rank);

// Beats into the current rank (0 to 15, or to 31 at the top), for the
// chevrons that fill as the next promotion nears.
uint32_t beatsIntoRank(uint32_t beats);

}  // namespace fx
