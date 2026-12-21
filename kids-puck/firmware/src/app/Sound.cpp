#include "app/Sound.h"

#include <atomic>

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

// Update 12: sounds made ahead of time and kept (about 2 MB of PSRAM), so
// nothing waits while a song is made. Making a long song took one long
// frame: the screen froze when Sleepy Sheep or Brush Teeth started.
//
// The ready-made ones are every sound at its usual pitch, made once in the
// background at start (warm()). Any other pitch is made when asked and kept
// too, while there is room; past that, it is made into the shared buffer as
// before.
struct Kept {
  fx::Sound sound = fx::Sound::Chirp;
  int pitch = 0;  // pitch x 1000
  uint32_t seed = 0;
  int16_t* samples = nullptr;
  size_t length = 0;
  std::atomic<bool> ready{false};
};
constexpr int kWarm = static_cast<int>(fx::Sound::kCount);
constexpr int kExtra = 24;
constexpr size_t kExtraBudget = 1500 * 1024;  // bytes for sounds at other pitches
Kept warmSounds[kWarm];  // filled by the background task, read by the app
Kept extra[kExtra];      // the app's own
int extraCount = 0;
size_t extraBytes = 0;
std::atomic<bool> warming{false};

int pitchKey(float pitch) { return static_cast<int>(pitch * 1000.0f + 0.5f); }

void warmAll(void*) {
  for (int i = 0; i < kWarm; ++i) {
    Kept& k = warmSounds[i];
    const fx::Sound s = static_cast<fx::Sound>(i);
    const size_t most = fx::soundLength(s) + 64;
    int16_t* out = static_cast<int16_t*>(platform::allocLarge(most * sizeof(int16_t), alignof(int16_t)));
    if (out == nullptr) continue;
    k.sound = s;
    k.pitch = 1000;
    k.seed = 0;
    k.samples = out;
    k.length = fx::renderSound(s, 1.0f, 0, out, most);
    k.ready.store(true, std::memory_order_release);
  }
}

const Kept* find(fx::Sound s, float pitch, uint32_t seed) {
  const int key = pitchKey(pitch);
  if (key == 1000 && seed == 0) {
    const Kept& k = warmSounds[static_cast<int>(s)];
    return k.ready.load(std::memory_order_acquire) ? &k : nullptr;
  }
  for (int i = 0; i < extraCount; ++i) {
    if (extra[i].sound == s && extra[i].pitch == key && extra[i].seed == seed) return &extra[i];
  }
  return nullptr;
}

}  // namespace

void warm() {
  if (warming.exchange(true)) return;
  platform::runInBackground(warmAll, nullptr);
}

void play(fx::Sound s, float pitch, uint32_t seed) {
  if (!soundOn) return;
  if (const Kept* k = find(s, pitch, seed)) {
    platform::soundStop();
    platform::soundPlay(k->samples, k->length, fx::kSoundRate);
    return;
  }
  // Not ready-made: keep it if it is a short one at another pitch, else make
  // it into the shared buffer.
  const bool usual = pitchKey(pitch) == 1000 && seed == 0;
  if (!usual && extraCount < kExtra) {
    // Higher pitches run a little shorter, lower ones longer.
    const float stretch = pitch < 1.0f ? 1.0f / (pitch > 0.25f ? pitch : 0.25f) : 1.0f;
    const size_t most = static_cast<size_t>(fx::soundLength(s) * stretch) + 64;
    if (extraBytes + most * sizeof(int16_t) <= kExtraBudget) {
      int16_t* out = static_cast<int16_t*>(platform::allocLarge(most * sizeof(int16_t), alignof(int16_t)));
      if (out != nullptr) {
        Kept& k = extra[extraCount++];
        extraBytes += most * sizeof(int16_t);
        k.sound = s;
        k.pitch = pitchKey(pitch);
        k.seed = seed;
        k.samples = out;
        k.length = fx::renderSound(s, pitch, seed, out, most);
        platform::soundStop();
        platform::soundPlay(k.samples, k.length, fx::kSoundRate);
        return;
      }
    }
  }
  if (!ready()) return;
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
