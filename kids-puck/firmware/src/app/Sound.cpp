#include "app/Sound.h"

#include "platform/Platform.h"

namespace sound {

namespace {

int16_t* buffer = nullptr;
size_t capacity = 0;
bool soundOn = true;

bool ready() {
  if (buffer != nullptr) return true;
  capacity = fx::soundMaxLength();
  buffer = static_cast<int16_t*>(platform::allocLarge(capacity * sizeof(int16_t), alignof(int16_t)));
  return buffer != nullptr;
}

}  // namespace

void play(fx::Sound s, float pitch, uint32_t seed) {
  if (!soundOn || !ready()) return;
  platform::soundStop();  // the buffer is about to change under it
  const size_t n = fx::renderSound(s, pitch, seed, buffer, capacity);
  platform::soundPlay(buffer, n, fx::kSoundRate);
}

void say(const char* text, float pitch) {
  if (!soundOn || !ready()) return;
  platform::soundStop();
  const size_t n = fx::renderBabble(text, pitch, buffer, capacity);
  platform::soundPlay(buffer, n, fx::kSoundRate);
}

bool busy() { return platform::soundBusy(); }

void stop() { platform::soundStop(); }

void setOn(bool turnOn) {
  soundOn = turnOn;
  if (!turnOn) platform::soundStop();
}

bool on() { return soundOn; }

void setVolume(uint8_t level) { platform::soundVolume(level); }

}  // namespace sound
