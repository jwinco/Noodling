// The simulator's speaker (Kids Puck): the computer's own, through SDL, and
// optionally a WAV file of everything played (STOPWATCH_SOUND_OUT), with each
// sound placed at the moment it played, so videos can be made with sound.
#include <M5GFX.h>  // also brings in SDL

#include <cstdio>
#include <cstdlib>
#include <vector>

#include "platform/Platform.h"

namespace {

SDL_AudioDeviceID speaker = 0;
uint32_t speakerRate = 0;
uint32_t busyUntilMs = 0;
uint8_t volume = 160;

// The WAV file's sound, at the rate of the first sound played.
std::vector<int16_t> recording;
uint32_t recordingRate = 0;
bool recordingAtExit = false;

void writeRecording() {
  const char* path = std::getenv("STOPWATCH_SOUND_OUT");
  if (path == nullptr || recordingRate == 0) return;
  FILE* f = std::fopen(path, "wb");
  if (f == nullptr) return;
  const uint32_t bytes = static_cast<uint32_t>(recording.size() * 2), riff = 36 + bytes, fmtSize = 16;
  const uint32_t rate = recordingRate, byteRate = recordingRate * 2;
  const uint16_t pcm = 1, mono = 1, align = 2, bits = 16;
  std::fwrite("RIFF", 1, 4, f);
  std::fwrite(&riff, 4, 1, f);
  std::fwrite("WAVEfmt ", 1, 8, f);
  std::fwrite(&fmtSize, 4, 1, f);
  std::fwrite(&pcm, 2, 1, f);
  std::fwrite(&mono, 2, 1, f);
  std::fwrite(&rate, 4, 1, f);
  std::fwrite(&byteRate, 4, 1, f);
  std::fwrite(&align, 2, 1, f);
  std::fwrite(&bits, 2, 1, f);
  std::fwrite("data", 1, 4, f);
  std::fwrite(&bytes, 4, 1, f);
  std::fwrite(recording.data(), 2, recording.size(), f);
  std::fclose(f);
}

void record(const int16_t* samples, size_t count, uint32_t rate) {
  if (std::getenv("STOPWATCH_SOUND_OUT") == nullptr) return;
  if (!recordingAtExit) {
    recordingAtExit = true;
    recordingRate = rate;
    std::atexit(writeRecording);
  }
  if (rate != recordingRate) return;
  // From the start of the run, as the video's frames are timed.
  const size_t at = static_cast<size_t>(static_cast<uint64_t>(platform::millis()) * rate / 1000u);
  if (recording.size() < at + count) recording.resize(at + count, 0);
  for (size_t i = 0; i < count; ++i) {
    const int v = recording[at + i] + samples[i] * volume / 255;
    recording[at + i] = static_cast<int16_t>(v > 32767 ? 32767 : (v < -32767 ? -32767 : v));
  }
}

}  // namespace

namespace platform {

bool soundPlay(const int16_t* samples, size_t count, uint32_t rate) {
  if (samples == nullptr || count == 0 || volume == 0) return false;
  record(samples, count, rate);
  busyUntilMs = millis() + static_cast<uint32_t>(count * 1000u / rate) + 1;
  logf("sound: %.2f s", count / static_cast<float>(rate));
  if (std::getenv("STOPWATCH_SHOT") != nullptr) return true;  // screenshots stay quiet
  if (SDL_WasInit(SDL_INIT_AUDIO) == 0 && SDL_InitSubSystem(SDL_INIT_AUDIO) != 0) return true;
  if (speaker != 0 && speakerRate != rate) {
    SDL_CloseAudioDevice(speaker);
    speaker = 0;
  }
  if (speaker == 0) {
    SDL_AudioSpec want;
    SDL_zero(want);
    want.freq = static_cast<int>(rate);
    want.format = AUDIO_S16SYS;
    want.channels = 1;
    want.samples = 512;
    speaker = SDL_OpenAudioDevice(nullptr, SDL_FALSE, &want, nullptr, 0);
    if (speaker == 0) return true;  // no speakers: carry on quietly
    speakerRate = rate;
    SDL_PauseAudioDevice(speaker, 0);
  }
  SDL_ClearQueuedAudio(speaker);
  std::vector<int16_t> scaled(samples, samples + count);
  for (auto& s : scaled) s = static_cast<int16_t>(s * volume / 255);
  SDL_QueueAudio(speaker, scaled.data(), static_cast<uint32_t>(count * 2));
  return true;
}

bool soundBusy() { return millis() < busyUntilMs; }

void soundStop() {
  busyUntilMs = 0;
  if (speaker != 0) SDL_ClearQueuedAudio(speaker);
}

void soundVolume(uint8_t level) { volume = level; }

void vibrate(uint8_t level) {
  static FILE* log = nullptr;
  static bool opened = false;
  if (!opened) {
    opened = true;
    if (const char* path = std::getenv("STOPWATCH_BUZZ_LOG")) log = std::fopen(path, "w");
  }
  const float t = static_cast<float>(platform::millis()) / 1000.0f;
  platform::logf("buzz %s (%d)", level > 0 ? "on" : "off", level);
  if (log != nullptr) {
    std::fprintf(log, "%.3f %s\n", t, level > 0 ? "on" : "off");
    std::fflush(log);
  }
}

}  // namespace platform
