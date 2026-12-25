#pragma once

#include <cstddef>
#include <cstdint>

// Little sounds for the watch's speaker, made from scratch: no recordings, so
// nothing to store and nothing copied. Each one is worked out sample by
// sample into a buffer, which the speaker then plays (see sound::play in
// src/app/Sound.h). Everything here is plain arithmetic, so the unit tests,
// the simulator and the watch make exactly the same sounds.
//
// The tunes are old songs that belong to everyone (public domain): Jingle
// Bells (1857), Twinkle Twinkle Little Star, Brahms' Lullaby (1868) and
// Happy Birthday.
namespace fx {

// The rate every sound is made at, in samples a second. The watch's speaker
// is small, so higher would add nothing but size.
constexpr uint32_t kSoundRate = 16000;

enum class Sound : uint8_t {
  Chirp,      // a happy little two-note tweet
  Hello,      // "hi-yaa!": up, then up again
  Purr,       // a soft, low rumble that rolls
  Giggle,     // a run of quick "hee hee hee"s
  Munch,      // three crunchy bites
  Gulp,       // glug glug glug
  Yawn,       // a long sleepy slide up and down
  Snore,      // breathing in and out, slowly
  Boing,      // a spring
  Crack,      // the egg cracks
  Hatch,      // sparkles, then a first chirp
  Whimper,    // a sad little wobble downwards
  Dizzy,      // a woozy wobble
  Pop,        // a bubble popping
  Sparkle,    // a shimmer of high notes
  Tada,       // "you did it!": bells running up to a high ring (update 16)
  UhOh,       // two notes, down
  Tick,       // a soft click
  JingleBells,
  Twinkle,
  Lullaby,
  Birthday,
  Ding,       // "yes!": two bells, up, the second ringing on (update 16)
  Meow,       // "mee-ow": up, then a slide down (update 20, Lady)
  MeowHello,  // Lady's two-syllable "mow-mow" that sounds like "hel-lo"
  Woof,       // a friendly big-dog "woof!" (update 21, Timber)
  Ruff,       // two quick happy little barks, "ruff ruff!"
  Howl,       // "ooo-AROOOO": starts in a little O, opens up, rises, fades
  Puff,       // blowing out a candle: a soft breath "fffoo" (update 40)
  Flick,      // a lighter: the wheel's click and rasp, then the flame's soft whoomp
  kCount
};

// The longest any sound runs, in samples at kSoundRate, so a buffer this big
// holds any of them.
size_t soundMaxLength();

// How long `s` runs, in samples at kSoundRate, at `pitch` 1 (higher pitches
// run a little shorter).
size_t soundLength(Sound s);

// Makes `s` into `out`, up to `max` samples, and returns how many it wrote.
// `pitch` raises (above 1) or lowers (below 1) the whole sound: a small
// creature can sound higher than a big one. `seed` varies the details, so
// the same sound isn't quite the same every time. The loudest moments come
// to about two thirds of full scale, leaving room so nothing clips.
size_t renderSound(Sound s, float pitch, uint32_t seed, int16_t* out, size_t max);

// "Talking" in a creature's own babble: a chirpy blip for each syllable of
// `text`, rising and falling like speech, the way cartoon animals talk.
// Letters choose the blips, so the same words always sound the same.
// Returns the samples written; about a tenth of a second a syllable.
size_t renderBabble(const char* text, float pitch, int16_t* out, size_t max);

// A short name for the sound, for logs and the simulator: "chirp", "purr"...
const char* soundName(Sound s);

}  // namespace fx
