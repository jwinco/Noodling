#pragma once

#include <cstdint>

#include "fx/sound.h"

// The Kids Puck's sounds, for any pattern to play: sound::play(Sound::Giggle)
// and the speaker does the rest. One plays at a time; a new one cuts off the
// last. The sounds are made from scratch by fx/sound.h into one buffer in
// PSRAM, made the first time a sound plays.
//
// The microphone is paused while a sound plays (the speaker shares its sound
// chip), so a pattern that listens for the beat hears silence meanwhile.
namespace sound {

// Plays `s`. `pitch` above 1 is higher (a baby), below 1 lower; `seed`
// changes the details so it is not quite the same each time.
void play(fx::Sound s, float pitch = 1.0f, uint32_t seed = 0);

// Makes every sound ahead of time, in the background (update 12). App calls
// it once at start; until a sound is ready, play() makes it as before.
void warm();

// Plays a sound once it has been made on the other core (update 26).
// App calls it once a frame.
void service();

// Makes `s` at its usual pitch on the other core and keeps it, so a later
// play() starts at once (update 26). Does nothing while another is made.
void prepare(fx::Sound s);

// Plays a recording packed as IMA ADPCM (fx/adpcm.h) at 16 kHz: the
// owner's voice for Kind Words (update 34). Unpacked into its own PSRAM
// buffer of `most` samples, made the first time; cuts off any other sound.
// Returns false if the sound is off or there was no room.
bool playVoice(const uint8_t* packed, size_t samples, size_t most);

// Says `text` in creature babble, at `pitch`.
void say(const char* text, float pitch = 1.0f);

// Whether something is playing.
bool busy();

void stop();

// Sound on or off for the whole watch (the Sounds switch in Settings), and
// how loud, 0 to 255.
void setOn(bool on);
bool on();
void setVolume(uint8_t level);

}  // namespace sound
