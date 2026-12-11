#include "fx/badge.h"

namespace fx {

namespace {
constexpr uint32_t kCycle = (kDanceRanks - 1) * kBeatsPerRank + kTopRankBeats;
constexpr const char* kNames[kDanceRanks] = {"Cadet",   "Corporal", "Sergeant", "Lieutenant",     "Captain",
                                             "Major",   "Colonel",  "General",  "Dance Commander"};
}  // namespace

int danceRank(uint32_t beats) {
  const uint32_t b = beats % kCycle;
  const uint32_t rank = b / kBeatsPerRank;
  return rank >= kDanceRanks - 1 ? kDanceRanks - 1 : static_cast<int>(rank);
}

const char* danceRankName(int rank) {
  if (rank < 0) rank = 0;
  if (rank >= kDanceRanks) rank = kDanceRanks - 1;
  return kNames[rank];
}

uint32_t beatsIntoRank(uint32_t beats) {
  const uint32_t b = beats % kCycle;
  const int rank = danceRank(beats);
  return b - static_cast<uint32_t>(rank) * kBeatsPerRank;
}

}  // namespace fx
