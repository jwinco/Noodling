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

constexpr int kClipCount = 52;
constexpr size_t kLongestSamples = 16000 * 6;  // no clip is longer than 6 s
extern const Clip kClips[kClipCount];

}  // namespace kindvoice
