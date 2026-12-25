#pragma once

#include <cstddef>
#include <cstdint>

// The owner's recorded voice for Kind Words (Kids Puck update 34), packed
// by tools/voice_to_header.py: clip i says fx::kindLine(i), IMA ADPCM
// (fx/adpcm.h) at 16 kHz.
namespace kindvoice {

struct Clip {
  const uint8_t* data;
  size_t samples;
};

constexpr int kClipCount = 73;  // update 42
constexpr size_t kLongestSamples = 16000 * 12;  // no clip is longer than 12 s (update 42: Twinkle is 11)
extern const Clip kClips[kClipCount];

}  // namespace kindvoice
