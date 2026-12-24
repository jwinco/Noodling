#include "app/Sound.h"

#include <atomic>
#include <cstdio>

#include "fx/adpcm.h"
#include "fx/slow.h"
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
    // Update 29: only once made (it was found half-made before, and played
    // with no length while the other core was still writing it).
    if (extra[i].sound == s && extra[i].pitch == key && extra[i].seed == seed &&
        extra[i].ready.load(std::memory_order_acquire)) {
      return &extra[i];
    }
  }
  return nullptr;
}

}  // namespace

void warm() {
  if (warming.exchange(true)) return;
  platform::runInBackground(warmAll, nullptr);
}

// Update 26 (the owner: "big loading lags and freezes between button
// presses"): a sound not made yet is made on the other core, and plays a
// moment later from service(), so the screen never waits for it. Making a
// song took a good part of a second on the watch's main core. One is made
// at a time; asking for another meanwhile queues it (the newest wins).
namespace {

struct Request {
  bool babble = false;
  bool silent = false;  // prepare(): make and keep it, don't play it
  fx::Sound sound = fx::Sound::Chirp;
  float pitch = 1.0f;
  uint32_t seed = 0;
  char text[48] = "";
};

struct Making {
  Request ask;
  int16_t* out = nullptr;
  size_t most = 0;
  size_t length = 0;
  Kept* keep = nullptr;  // where it is kept, or nullptr for the shared buffer
  uint32_t startedMs = 0;
};
Making making;
std::atomic<bool> busyMaking{false};
std::atomic<bool> madeOne{false};
bool queued = false;
uint32_t voiceAt = 0;  // when a recording last started (update 34)
Request next;

void makeInBackground(void*) {
  Making& m = making;
  m.length = m.ask.babble ? fx::renderBabble(m.ask.text, m.ask.pitch, m.out, m.most)
                          : fx::renderSound(m.ask.sound, m.ask.pitch, m.ask.seed, m.out, m.most);
  madeOne.store(true, std::memory_order_release);
}

void start(const Request& r) {
  Making& m = making;
  m = Making{};
  m.ask = r;
  const int key = pitchKey(r.pitch);
  if (!r.babble) {
    Kept* slot = nullptr;
    size_t most = 0;
    if (key == 1000 && r.seed == 0) {
      Kept& k = warmSounds[static_cast<int>(r.sound)];
      most = fx::soundLength(r.sound) + 64;
      if (k.samples == nullptr) {
        k.samples = static_cast<int16_t*>(platform::allocLarge(most * sizeof(int16_t), alignof(int16_t)));
      }
      if (k.samples != nullptr) slot = &k;
    } else if (extraCount < kExtra) {
      // Higher pitches run a little shorter, lower ones longer.
      const float stretch = r.pitch < 1.0f ? 1.0f / (r.pitch > 0.25f ? r.pitch : 0.25f) : 1.0f;
      most = static_cast<size_t>(fx::soundLength(r.sound) * stretch) + 64;
      if (extraBytes + most * sizeof(int16_t) <= kExtraBudget) {
        int16_t* out = static_cast<int16_t*>(platform::allocLarge(most * sizeof(int16_t), alignof(int16_t)));
        if (out != nullptr) {
          slot = &extra[extraCount++];
          extraBytes += most * sizeof(int16_t);
          slot->samples = out;
        }
      }
    }
    if (slot != nullptr) {
      slot->sound = r.sound;
      slot->pitch = key;
      slot->seed = r.seed;
      m.keep = slot;
      m.out = slot->samples;
      m.most = most;
    }
  }
  if (m.out == nullptr) {
    if (r.silent || !ready()) return;
    platform::soundStop();  // the shared buffer is about to change under it
    m.out = buffer;
    m.most = capacity;
  }
  m.startedMs = platform::millis();
  platform::trail("make sound %d x%d", static_cast<int>(r.sound), key);
  busyMaking.store(true);
  madeOne.store(false);
  platform::runInBackground(makeInBackground, nullptr);
}

void ask(const Request& r) {
  if (busyMaking.load()) {
    next = r;
    queued = true;
    return;
  }
  start(r);
}

}  // namespace

void service() {
  if (busyMaking.load() && madeOne.load(std::memory_order_acquire)) {
    Making& m = making;
    busyMaking.store(false);
    const uint32_t took = platform::millis() - m.startedMs;
    fx::noteSlow(fx::Slow::SoundMake, took);
    if (took > 100) platform::logf("sound made in %u ms on the other core", static_cast<unsigned>(took));
    if (m.keep != nullptr) {
      m.keep->length = m.length;
      m.keep->ready.store(true, std::memory_order_release);
    }
    // A sound that took long to make and has been overtaken stays kept for
    // next time, but doesn't play late over the newer one.
    // Update 34: nor over a recording that started after it was asked for.
    const bool voiceSince = voiceAt != 0 && static_cast<int32_t>(voiceAt - m.startedMs) >= 0 && platform::soundBusy();
    if (!queued && soundOn && !m.ask.silent && !voiceSince) {
      platform::soundStop();
      platform::soundPlay(m.out, m.length, fx::kSoundRate);
    }
  }
  if (!busyMaking.load() && queued) {
    queued = false;
    const Request r = next;
    if (const Kept* k = r.babble ? nullptr : find(r.sound, r.pitch, r.seed)) {
      platform::soundStop();
      platform::soundPlay(k->samples, k->length, fx::kSoundRate);
    } else {
      start(r);
    }
  }
}

void play(fx::Sound s, float pitch, uint32_t seed) {
  if (!soundOn) return;
  platform::trail("sound %d x%d", static_cast<int>(s), pitchKey(pitch));
  if (const Kept* k = find(s, pitch, seed)) {
    queued = false;  // this one is newer than anything waiting
    platform::soundStop();
    platform::soundPlay(k->samples, k->length, fx::kSoundRate);
    return;
  }
  Request r;
  r.sound = s;
  r.pitch = pitch;
  r.seed = seed;
  ask(r);
}

void prepare(fx::Sound s) {
  if (find(s, 1.0f, 0) != nullptr || busyMaking.load()) return;
  Request r;
  r.sound = s;
  r.silent = true;
  start(r);
}

void say(const char* text, float pitch) {
  if (!soundOn || text == nullptr) return;
  Request r;
  r.babble = true;
  r.pitch = pitch;
  std::snprintf(r.text, sizeof(r.text), "%s", text);
  ask(r);
}

bool playVoice(const uint8_t* packed, size_t samples, size_t most) {
  static int16_t* voice = nullptr;
  static size_t voiceMost = 0;
  if (!soundOn || packed == nullptr || samples == 0) return false;
  if (voice == nullptr) {
    voice = static_cast<int16_t*>(platform::allocLarge(most * sizeof(int16_t), alignof(int16_t)));
    if (voice == nullptr) return false;
    voiceMost = most;
  }
  if (samples > voiceMost) samples = voiceMost;
  queued = false;          // nothing made earlier plays over it
  platform::soundStop();   // the buffer is about to change under it
  voiceAt = platform::millis() | 1u;
  platform::trail("voice %u", static_cast<unsigned>(samples));
  fx::adpcmDecode(packed, samples, voice);
  return platform::soundPlay(voice, samples, fx::kSoundRate);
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
