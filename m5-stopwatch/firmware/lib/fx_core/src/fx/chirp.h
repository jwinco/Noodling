// Gizmoth's voice: short chirps, giggles and growls made from a handful of
// notes at the moment they are needed, so no recordings are kept in flash.
// Each sound is a few hundred bytes of note table and is drawn into a buffer
// as signed 8-bit samples, which the watch's speaker plays (platform::playSound).
#pragma once

#include <cstddef>
#include <cstdint>

namespace fx {

enum class PetSound : uint8_t {
  Hello,      // a rising two-note chirp: hi!
  Purr,       // a soft rolling purr while it is stroked
  Giggle,     // tickled: quick high hee-hee-hee
  Munch,      // eating: three crunchy nibbles
  Slurp,      // drinking: a rising slurp
  Yay,        // playing: a happy little arpeggio
  Yawn,       // going to sleep: a slow falling yawn
  Nip,        // a quick sharp "tik"
  Hatch,      // the egg cracks and out comes a peep
  Ouch,       // the camera flash: eek!
  Cackle,     // a gremlin laughing
  Transform,  // fed after midnight: a growl that rises into a cackle
  Pop,        // a mini popped
  Splash,     // watered when full: splash, then bubbly squeaks
  Hum,        // a little hmm-hmm-hmmm tune
  Sulk,       // neglected: a sad falling whimper
  kCount
};

constexpr uint32_t kChirpRate = 16000;           // samples a second
constexpr size_t kChirpMaxSamples = 20000;       // 1.25 s: the longest sound fits

// The sound's name, for logs and tests.
const char* petSoundName(PetSound sound);

// Draws `sound` into `out` (room for `max` samples) and returns how many
// samples it wrote. `seed` nudges the pitch and timing a little, so the same
// sound is never quite the same twice; the same seed gives the same samples.
// `growl` (0 to 1) roughens the voice, as a gremlin's is.
size_t renderPetSound(PetSound sound, int8_t* out, size_t max, uint32_t seed, float growl = 0.0f);

}  // namespace fx
