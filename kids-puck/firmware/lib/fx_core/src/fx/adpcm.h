#pragma once

#include <cstddef>
#include <cstdint>

// Kids Puck update 34: IMA ADPCM, four bits a sample, for the owner's
// recorded voice (Kind Words). A quarter of the size of plain 16-bit sound,
// and quick to unpack: a few adds and shifts a sample.
//
// Two samples a byte, the first in the low four bits. Each clip starts from
// silence (predictor 0, step index 0). tools/voice_to_header.py packs the
// same way.
namespace fx {

// Unpacks `samples` samples from `in` (samples / 2 bytes, rounded up) into
// `out`. Returns how many were written.
size_t adpcmDecode(const uint8_t* in, size_t samples, int16_t* out);

// Packs `samples` samples into `out` (samples / 2 bytes, rounded up). Used
// by the tests; the clips are packed on the computer.
size_t adpcmEncode(const int16_t* in, size_t samples, uint8_t* out);

}  // namespace fx
