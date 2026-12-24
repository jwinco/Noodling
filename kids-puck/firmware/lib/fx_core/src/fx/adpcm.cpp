#include "fx/adpcm.h"

namespace fx {

namespace {

constexpr int16_t kStep[89] = {
    7,     8,     9,     10,    11,    12,    13,    14,    16,    17,    19,    21,    23,    25,    28,
    31,    34,    37,    41,    45,    50,    55,    60,    66,    73,    80,    88,    97,    107,   118,
    130,   143,   157,   173,   190,   209,   230,   253,   279,   307,   337,   371,   408,   449,   494,
    544,   598,   658,   724,   796,   876,   963,   1060,  1166,  1282,  1411,  1552,  1707,  1878,  2066,
    2272,  2499,  2749,  3024,  3327,  3660,  4026,  4428,  4871,  5358,  5894,  6484,  7132,  7845,  8630,
    9493,  10442, 11487, 12635, 13899, 15289, 16818, 18500, 20350, 22385, 24623, 27086, 29794, 32767};
constexpr int8_t kIndex[16] = {-1, -1, -1, -1, 2, 4, 6, 8, -1, -1, -1, -1, 2, 4, 6, 8};

struct State {
  int predictor = 0;
  int index = 0;

  int16_t take(int code) {
    const int step = kStep[index];
    int diff = step >> 3;
    if (code & 1) diff += step >> 2;
    if (code & 2) diff += step >> 1;
    if (code & 4) diff += step;
    predictor += (code & 8) ? -diff : diff;
    if (predictor > 32767) predictor = 32767;
    if (predictor < -32768) predictor = -32768;
    index += kIndex[code & 15];
    if (index < 0) index = 0;
    if (index > 88) index = 88;
    return static_cast<int16_t>(predictor);
  }
};

}  // namespace

size_t adpcmDecode(const uint8_t* in, size_t samples, int16_t* out) {
  State s;
  for (size_t i = 0; i < samples; ++i) {
    const uint8_t b = in[i >> 1];
    out[i] = s.take((i & 1) ? (b >> 4) : (b & 15));
  }
  return samples;
}

size_t adpcmEncode(const int16_t* in, size_t samples, uint8_t* out) {
  State s;
  for (size_t i = 0; i < samples; ++i) {
    const int step = kStep[s.index];
    int diff = in[i] - s.predictor;
    int code = 0;
    if (diff < 0) code = 8, diff = -diff;
    if (diff >= step) code |= 4, diff -= step;
    if (diff >= (step >> 1)) code |= 2, diff -= step >> 1;
    if (diff >= (step >> 2)) code |= 1;
    s.take(code);
    if (i & 1) {
      out[i >> 1] = static_cast<uint8_t>(out[i >> 1] | (code << 4));
    } else {
      out[i >> 1] = static_cast<uint8_t>(code);
    }
  }
  return (samples + 1) / 2;
}

}  // namespace fx
