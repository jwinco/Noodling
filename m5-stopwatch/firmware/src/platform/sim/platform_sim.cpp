// Platform implementation for the desktop simulator. Built only by the `sim`
// environment.
#include <M5GFX.h>  // also brings in SDL

#include <cmath>
#include <cstdarg>
#include <new>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <optional>
#include <string>
#include <vector>

#include "platform/Platform.h"
#include "fx/trail.h"
#include "platform/sim/demo_beat.h"
#include "platform/sim/sim_caption.h"
#include "platform/sim/sim_keys.h"

namespace {

// Matches the watch panel: 466 x 466, round.
constexpr int kPanelSize = 466;

// When the simulator started, for STOPWATCH_SHAKE.
uint32_t startMs = 0;

// The window can be turned a quarter turn at a time with the R and L keys,
// which is M5GFX's doing. It keeps how far to itself, so this lets it out.
class SimPanel : public lgfx::Panel_sdl {
 public:
  // Clockwise, in degrees. It moves smoothly from one quarter turn to the
  // next.
  int turnDegrees() const { return static_cast<int>(monitor.frame_angle); }
};

class SimDisplay : public lgfx::LGFX_Device {
 public:
  SimDisplay() {
    auto panelCfg = panel_.config();
    panelCfg.memory_width = panelCfg.panel_width = kPanelSize;
    panelCfg.memory_height = panelCfg.panel_height = kPanelSize;
    panelCfg.bus_shared = false;
    panel_.config(panelCfg);
    panel_.setWindowTitle("Stopwatch simulator");

    auto touchCfg = touch_.config();
    touchCfg.x_min = 0;
    touchCfg.x_max = kPanelSize - 1;
    touchCfg.y_min = 0;
    touchCfg.y_max = kPanelSize - 1;
    touchCfg.bus_shared = false;
    touch_.config(touchCfg);
    panel_.touch(&touch_);

    setPanel(&panel_);
  }

  int turnDegrees() const { return panel_.turnDegrees(); }

 private:
  SimPanel panel_;
  lgfx::Touch_sdl touch_;
};

SimDisplay& simDisplay() {
  static SimDisplay instance;
  return instance;
}

// Settings are kept as "name=value" lines in this file, beside the build
// output, which git already ignores. The path is relative: the simulator is
// run from the project folder.
constexpr char kSettingsPath[] = ".pio/sim-settings.txt";

// Screenshots show the defaults whatever has been saved, and save nothing.
bool settingsInUse() { return std::getenv("STOPWATCH_SHOT") == nullptr; }

// Every value is kept as text; a number is read out of its text when asked for.
std::map<std::string, std::string> readSettings() {
  std::map<std::string, std::string> settings;
  std::FILE* f = std::fopen(kSettingsPath, "r");
  if (f == nullptr) return settings;

  char line[512];
  while (std::fgets(line, sizeof(line), f) != nullptr) {
    line[std::strcspn(line, "\r\n")] = '\0';
    char* equals = std::strchr(line, '=');
    if (equals == nullptr) continue;
    *equals = '\0';
    settings[line] = equals + 1;
  }
  std::fclose(f);
  return settings;
}

void writeSetting(const char* key, const std::string& value) {
  auto settings = readSettings();
  settings[key] = value;

  std::FILE* f = std::fopen(kSettingsPath, "w");
  if (f == nullptr) {
    platform::logf("could not save setting %s to %s", key, kSettingsPath);
    return;
  }
  for (const auto& entry : settings) std::fprintf(f, "%s=%s\n", entry.first.c_str(), entry.second.c_str());
  std::fclose(f);
}

// Blacks out everything outside the inscribed circle, so the simulator and
// its screenshots show what is actually visible on the round panel.
void maskToCircle(M5Canvas& canvas) {
  const int w = canvas.width();
  const int h = canvas.height();
  const float radius = (w < h ? w : h) * 0.5f;
  const float cx = w * 0.5f;
  const float cy = h * 0.5f;

  for (int y = 0; y < h; ++y) {
    const float dy = y + 0.5f - cy;
    const float span2 = radius * radius - dy * dy;
    const int half = span2 > 0.0f ? static_cast<int>(std::sqrt(span2)) : 0;
    const int left = static_cast<int>(cx) - half;
    const int right = static_cast<int>(cx) + half;
    if (left > 0) canvas.drawFastHLine(0, y, left, TFT_BLACK);
    if (right < w) canvas.drawFastHLine(right, y, w - right, TFT_BLACK);
  }
}

// The simulator's microphone is the computer's, through SDL, or else the drum
// loop in DemoBeat. At most one of these two is in use at a time.
SDL_AudioDeviceID micDevice = 0;
std::optional<DemoBeat> demoBeat;
uint32_t micRate = 0;
uint64_t demoStartedUs = 0;
uint64_t demoSamplesPlayed = 0;

// True if the drum loop should stand in for the microphone: when asked for
// with STOPWATCH_MIC=demo, and unless told otherwise when saving a screenshot,
// so that screenshots don't depend on what the room sounds like.
bool wantDemoBeat() {
  const char* choice = std::getenv("STOPWATCH_MIC");
  if (choice != nullptr && *choice != '\0') return std::strcmp(choice, "demo") == 0;
  return std::getenv("STOPWATCH_SHOT") != nullptr;
}

bool openMicrophone(uint32_t sampleRate) {
  if (SDL_WasInit(SDL_INIT_AUDIO) == 0 && SDL_InitSubSystem(SDL_INIT_AUDIO) != 0) return false;

  SDL_AudioSpec want;
  SDL_zero(want);
  want.freq = static_cast<int>(sampleRate);
  want.format = AUDIO_S16SYS;
  want.channels = 1;
  want.samples = 256;
  // With no callback, SDL queues what it captures until micRead() takes it.
  // No changes to the format are allowed, so SDL converts from whatever the
  // microphone provides.
  micDevice = SDL_OpenAudioDevice(nullptr, SDL_TRUE, &want, nullptr, 0);
  if (micDevice == 0) return false;
  SDL_PauseAudioDevice(micDevice, 0);
  return true;
}

// The most sound kept waiting for the app: a quarter of a second.
uint32_t backlogLimit() { return micRate / 4; }

// The caption from sim::showCaption, and until when it shows.
std::string captionTitle;
std::string captionDetail;
uint32_t captionUntilMs = 0;

// Frames shown so far, counted in present(), for timing STOPWATCH_SOUND_OUT.
uint64_t framesShown = 0;

// STOPWATCH_SOUND_OUT also records the demo beat the patterns hear: each
// frame's share goes under that frame, stretched to fit, so a video plays
// exactly what each frame heard, in step, even if a little fast or slow.
std::vector<int16_t> heardThisFrame;
std::vector<int16_t> heardTrack;

// The frame with the caption drawn over it. A copy, so that patterns which
// build on the last frame (trails, fades) never see the caption.
M5Canvas& captionCanvas() {
  static M5Canvas canvas;
  return canvas;
}

void presentWithCaption(M5Canvas& frame) {
  M5Canvas& out = captionCanvas();
  if (out.width() != frame.width() || out.height() != frame.height()) {
    out.deleteSprite();
    out.setColorDepth(frame.getColorDepth());
    if (out.createSprite(frame.width(), frame.height()) == nullptr) {
      frame.pushSprite(&simDisplay(), 0, 0);
      return;
    }
  }
  std::memcpy(out.getBuffer(), frame.getBuffer(), frame.bufferLength());

  const int cx = out.width() / 2;
  const int bottom = out.height() - 34;
  out.setTextDatum(textdatum_t::bottom_center);
  out.setFont(&fonts::FreeSansBold9pt7b);
  const int titleWidth = out.textWidth(captionTitle.c_str());
  out.setFont(&fonts::Font2);
  const int detailWidth = out.textWidth(captionDetail.c_str());
  const int boxWidth = (titleWidth > detailWidth ? titleWidth : detailWidth) + 24;
  out.fillRoundRect(cx - boxWidth / 2, bottom - 44, boxWidth, 50, 10, TFT_BLACK);
  out.drawRoundRect(cx - boxWidth / 2, bottom - 44, boxWidth, 50, 10, out.color565(90, 90, 90));
  out.setTextColor(TFT_WHITE);
  out.setFont(&fonts::FreeSansBold9pt7b);
  out.drawString(captionTitle.c_str(), cx, bottom - 20);
  out.setTextColor(out.color565(170, 170, 170));
  out.setFont(&fonts::Font2);
  out.drawString(captionDetail.c_str(), cx, bottom);
  out.pushSprite(&simDisplay(), 0, 0);
}

}  // namespace

namespace sim {

void showCaption(const char* title, const char* detail, uint32_t untilMs) {
  captionTitle = title;
  captionDetail = detail;
  captionUntilMs = untilMs;
}

}  // namespace sim

namespace platform {

namespace {
const char* soundOutPath();
void keepHeardFrame();
}  // namespace

void present(M5Canvas& canvas) {
  keepHeardFrame();
  ++framesShown;
  maskToCircle(canvas);
  if (millis() < captionUntilMs) {
    presentWithCaption(canvas);
  } else {
    canvas.pushSprite(&simDisplay(), 0, 0);
  }
}

void begin() {
  startMs = static_cast<uint32_t>(lgfx::millis());
  simDisplay().init();
}

lgfx::LGFX_Device& display() { return simDisplay(); }

// STOPWATCH_PRESS="<seconds>:<what>,...": presses at those times after start,
// for recording the menus. <what> is B or A (a short press), HB or HA (a
// hold), AB (both held for the help button; AB5 holds them 5 s, to sleep), T<x>/<y> (a tap there),
// L<x>/<y> (a finger held there) or S<x0>/<y0>/<x1>/<y1> (a finger stroking
// back and forth between two points for 2 seconds, as when petting) or
// K<x0>/<y0>/<x1>/<y1> (quick little rubs for 2 seconds, a tickle).
struct ScriptedPress {
  float at;
  char what[24];
};

void scriptedInput(Input* input) {
  static std::vector<ScriptedPress> presses;
  static bool read = false;
  static uint32_t start = 0;
  if (!read) {
    read = true;
    start = millis();
    const char* text = std::getenv("STOPWATCH_PRESS");
    while (text != nullptr && *text != '\0') {
      ScriptedPress p = {};
      char what[24] = "";
      if (std::sscanf(text, "%f:%23[^,]", &p.at, what) == 2) {
        std::snprintf(p.what, sizeof(p.what), "%s", what);
        presses.push_back(p);
      }
      text = std::strchr(text, ',');
      if (text != nullptr) ++text;
    }
  }
  const float now = (millis() - start) * 0.001f;
  for (const ScriptedPress& p : presses) {
    const bool hold = p.what[0] == 'H';
    const bool both = std::strncmp(p.what, "AB", 2) == 0;  // AB<seconds> holds them that long
    const bool longTouch = p.what[0] == 'L';
    const bool tickle = p.what[0] == 'K';
    const bool stroke = p.what[0] == 'S' || tickle;
    const float length = both ? (p.what[2] != '\0' ? static_cast<float>(std::atof(p.what + 2)) : 2.3f) : (stroke ? 2.0f : (longTouch ? 1.3f : (hold ? 0.9f : 0.12f)));
    if (now < p.at || now > p.at + length) continue;
    const char key = hold ? p.what[1] : p.what[0];
    if (key == 'B' || both) input->buttonB = true;
    if (key == 'A' || both) input->buttonA = true;
    int x = 0, y = 0, x1 = 0, y1 = 0;
    if (stroke && std::sscanf(p.what + 1, "%d/%d/%d/%d", &x, &y, &x1, &y1) == 4) {
      const float period = tickle ? 0.22f : 0.8f;  // there and back every 0.8 s, or quick rubs
      const float k = 0.5f - 0.5f * std::cos((now - p.at) * 6.2831853f / period);
      input->touching = true;
      input->touchX = static_cast<int>(x + (x1 - x) * k);
      input->touchY = static_cast<int>(y + (y1 - y) * k);
    }
    if ((key == 'T' || key == 'L') && std::sscanf(p.what + 1, "%d/%d", &x, &y) == 2) {
      input->touching = true;
      input->touchX = x;
      input->touchY = y;
    }
  }
}

Input pollInput() {
  lgfx::touch_point_t point;
  const bool touching = simDisplay().getTouch(&point, 1) > 0;

  Input input;
  input.buttonA = !lgfx::gpio_in(sim::kPinLeft);
  input.buttonB = !lgfx::gpio_in(sim::kPinRight);
  input.touching = touching;
  if (touching) {
    input.touchX = point.x;
    input.touchY = point.y;
  }
  scriptedInput(&input);
  return input;
}


void setBrightness(uint8_t level) {
  static int shown = -1;
  if (level == shown) return;
  shown = level;
  logf("brightness %d of 255", level);
}

int loadSetting(const char* key, int fallback) {
  // STOPWATCH_SETTING_<key>=<n> pretends that is saved, even in screenshots
  // (update 61, from the Kids Puck).
  const std::string forced = std::string("STOPWATCH_SETTING_") + key;
  if (const char* value = std::getenv(forced.c_str())) return static_cast<int>(std::strtol(value, nullptr, 10));
  if (!settingsInUse()) return fallback;
  const auto settings = readSettings();
  const auto found = settings.find(key);
  if (found == settings.end()) return fallback;
  return static_cast<int>(std::strtol(found->second.c_str(), nullptr, 10));
}

void saveSetting(const char* key, int value) {
  if (settingsInUse()) writeSetting(key, std::to_string(value));
}

std::string& shotCrashLog() {
  static std::string log;
  return log;
}

bool loadText(const char* key, char* out, size_t size) {
  if (size == 0) return false;
  out[0] = '\0';
  // STOPWATCH_DUSTY=<save line>: start Dusty from that save, for screenshots
  // (e.g. a hatched moth that already knows you).
  const char* dusty = std::getenv("STOPWATCH_DUSTY");
  if (dusty != nullptr && std::strcmp(key, "dusty") == 0 && std::strlen(dusty) < size) {
    std::memcpy(out, dusty, std::strlen(dusty) + 1);
    return true;
  }
  // Update 65: screenshots keep no settings, but the Watch log's crash note
  // is kept in memory for the run, so STOPWATCH_CRASH can be checked.
  if (!settingsInUse() && std::strcmp(key, "crashLog") == 0) {
    std::snprintf(out, size, "%s", shotCrashLog().c_str());
    return !shotCrashLog().empty();
  }
  if (!settingsInUse()) return false;

  const auto settings = readSettings();
  const auto found = settings.find(key);
  if (found == settings.end() || found->second.empty() || found->second.size() >= size) return false;
  std::memcpy(out, found->second.c_str(), found->second.size() + 1);
  return true;
}

void saveText(const char* key, const char* text) {
  if (!settingsInUse() && std::strcmp(key, "crashLog") == 0) shotCrashLog() = text;  // update 65
  if (settingsInUse()) writeSetting(key, text);
}

bool micStart(uint32_t sampleRate) {
  micStop();
  micRate = sampleRate;

  if (!wantDemoBeat()) {
    if (openMicrophone(sampleRate)) return true;
    logf("no microphone to listen to (%s), so playing the demo beat", SDL_GetError());
  }
  demoBeat.emplace(sampleRate);
  demoStartedUs = lgfx::micros();
  demoSamplesPlayed = 0;
  return true;
}

void micStop() {
  if (micDevice != 0) {
    SDL_CloseAudioDevice(micDevice);
    micDevice = 0;
  }
  demoBeat.reset();
}

namespace {

// The speaker: the computer's, or a WAV file in step with saved frames.
SDL_AudioDeviceID speakerDevice = 0;
std::vector<int16_t> soundTrack;   // STOPWATCH_SOUND_OUT, at kTrackRate
constexpr uint32_t kTrackRate = 16000;
constexpr uint32_t kTrackFps = 48;  // record-gif.sh plays one frame as 1/48 s

const char* soundOutPath() {
  const char* path = std::getenv("STOPWATCH_SOUND_OUT");
  return path != nullptr && *path != '\0' ? path : nullptr;
}

long firstSavedFrame() {
  const char* first = std::getenv("STOPWATCH_SHOT_FRAME");
  return std::strtol(first != nullptr ? first : "90", nullptr, 10);
}

void keepHeardFrame() {
  if (soundOutPath() != nullptr && !heardThisFrame.empty()) {
    const long frame = static_cast<long>(framesShown) - firstSavedFrame();
    if (frame >= 0) {
      const size_t slot = kTrackRate / kTrackFps;
      const size_t at = static_cast<size_t>(frame) * slot;
      if (heardTrack.size() < at + slot) heardTrack.resize(at + slot, 0);
      const size_t n = heardThisFrame.size();
      for (size_t i = 0; i < slot; ++i) heardTrack[at + i] = heardThisFrame[i * n / slot];
    }
  }
  heardThisFrame.clear();
}

void writeSoundTrack() {
  const char* path = soundOutPath();
  if (path == nullptr) return;
  // The watch's own sounds over what the patterns heard, a little quieter.
  if (soundTrack.size() < heardTrack.size()) soundTrack.resize(heardTrack.size(), 0);
  for (size_t i = 0; i < heardTrack.size(); ++i) {
    const int mixed = soundTrack[i] + heardTrack[i] * 3 / 4;
    soundTrack[i] = static_cast<int16_t>(mixed > 32767 ? 32767 : (mixed < -32768 ? -32768 : mixed));
  }
  heardTrack.clear();
  FILE* f = std::fopen(path, "wb");
  if (f == nullptr) return;
  const uint32_t rate = kTrackRate, byteRate = rate * 2, data = static_cast<uint32_t>(soundTrack.size() * 2);
  const uint32_t chunk = 36 + data, fmtSize = 16;
  const uint16_t pcm = 1, mono = 1, align = 2, bits = 16;
  std::fwrite("RIFF", 1, 4, f);
  std::fwrite(&chunk, 4, 1, f);
  std::fwrite("WAVEfmt ", 1, 8, f);
  std::fwrite(&fmtSize, 4, 1, f);
  std::fwrite(&pcm, 2, 1, f);
  std::fwrite(&mono, 2, 1, f);
  std::fwrite(&rate, 4, 1, f);
  std::fwrite(&byteRate, 4, 1, f);
  std::fwrite(&align, 2, 1, f);
  std::fwrite(&bits, 2, 1, f);
  std::fwrite("data", 1, 4, f);
  std::fwrite(&data, 4, 1, f);
  std::fwrite(soundTrack.data(), 2, soundTrack.size(), f);
  std::fclose(f);
}

}  // namespace

void playSound(const int8_t* samples, size_t count, uint32_t sampleRate, uint8_t volume) {
  if (samples == nullptr || count == 0 || sampleRate == 0) return;
  const float gain = 256.0f * volume / 255.0f;
  if (soundOutPath() != nullptr) {
    const long frame = static_cast<long>(framesShown) - firstSavedFrame();
    if (frame < 0) return;  // before the first saved frame
    const size_t at = static_cast<size_t>(frame) * kTrackRate / kTrackFps;
    soundTrack.resize(at, 0);  // a new sound replaces the rest of the last one
    const size_t out = count * kTrackRate / sampleRate;
    for (size_t i = 0; i < out; ++i) {
      soundTrack.push_back(static_cast<int16_t>(samples[i * sampleRate / kTrackRate] * gain));
    }
    return;
  }
  if (speakerDevice == 0) {
    if (SDL_WasInit(SDL_INIT_AUDIO) == 0 && SDL_InitSubSystem(SDL_INIT_AUDIO) != 0) return;
    SDL_AudioSpec want;
    SDL_zero(want);
    want.freq = static_cast<int>(sampleRate);
    want.format = AUDIO_S16SYS;
    want.channels = 1;
    want.samples = 512;
    speakerDevice = SDL_OpenAudioDevice(nullptr, SDL_FALSE, &want, nullptr, 0);
    if (speakerDevice == 0) return;
    SDL_PauseAudioDevice(speakerDevice, 0);
  }
  SDL_ClearQueuedAudio(speakerDevice);
  std::vector<int16_t> pcm(count);
  for (size_t i = 0; i < count; ++i) pcm[i] = static_cast<int16_t>(samples[i] * gain * 0.6f);
  SDL_QueueAudio(speakerDevice, pcm.data(), static_cast<uint32_t>(pcm.size() * sizeof(int16_t)));
}

void writeSoundTrackNow() { writeSoundTrack(); }

void setDeepBass(bool) {}  // the computer's microphone has no such filter

bool soundPlaying() { return speakerDevice != 0 && SDL_GetQueuedAudioSize(speakerDevice) > 0; }

size_t micRead(int16_t* samples, size_t maxSamples) {
  if (micDevice != 0) {
    if (SDL_GetQueuedAudioSize(micDevice) > backlogLimit() * sizeof(int16_t)) {
      SDL_ClearQueuedAudio(micDevice);  // the app fell behind: start again from now
    }
    const uint32_t bytes = SDL_DequeueAudio(
        micDevice, samples, static_cast<uint32_t>(maxSamples * sizeof(int16_t)));
    return bytes / sizeof(int16_t);
  }

  if (demoBeat) {
    // Hands over as much of the loop as a microphone would have heard by now.
    const uint64_t due = (lgfx::micros() - demoStartedUs) * micRate / 1000000u;
    uint64_t owed = due - demoSamplesPlayed;
    if (owed > backlogLimit()) {  // the app fell behind: skip what it missed
      owed = backlogLimit();
      demoSamplesPlayed = due - owed;
    }
    const size_t count = owed < maxSamples ? static_cast<size_t>(owed) : maxSamples;
    for (size_t i = 0; i < count; ++i) samples[i] = demoBeat->next();
    demoSamplesPlayed += count;
    if (soundOutPath() != nullptr) heardThisFrame.insert(heardThisFrame.end(), samples, samples + count);
    return count;
  }
  return 0;
}

// The watch is held upright and turned as far as the window has been, so
// what is pulled falls toward the bottom of the computer's screen whichever
// way up the window is.
//
// Space lays it flat on its back instead, or stands it up again. While it is
// flat, holding T, F, G or H tilts it so that things roll toward the top,
// left, bottom or right of the computer's screen. STOPWATCH_TILT=<x>,<y> has
// it lie flat from the start, tilted so that things are pulled (x, y) g
// along its own screen.
bool readGravity(fx::Vec3* gravity) {
  static const float extra = [] {
    const char* turn = std::getenv("STOPWATCH_TURN");
    return turn != nullptr ? std::strtof(turn, nullptr) : 0.0f;
  }();
  // STOPWATCH_SWAY=<degrees> rocks it from side to side that far, every
  // three seconds, as when waving a lighter.
  static const float sway = [] {
    const char* text = std::getenv("STOPWATCH_SWAY");
    return text != nullptr ? std::strtof(text, nullptr) : 0.0f;
  }();
  const float rock = sway * std::sin((millis() - startMs) * 0.001f * 2.0944f);
  const float turn = (static_cast<float>(simDisplay().turnDegrees()) + extra + rock) * (3.14159265f / 180.0f);
  *gravity = {std::sin(turn), std::cos(turn), 0.0f};

  static float baseTiltX = 0.0f;
  static float baseTiltY = 0.0f;
  static bool flat = [] {
    const char* text = std::getenv("STOPWATCH_TILT");
    if (text == nullptr) return false;
    char* end = nullptr;
    baseTiltX = std::strtof(text, &end);
    if (end != text && *end == ',') baseTiltY = std::strtof(end + 1, nullptr);
    return true;
  }();
  static bool spaceWasDown = false;
  const bool spaceDown = !lgfx::gpio_in(sim::kPinFlat);
  if (spaceDown && !spaceWasDown) flat = !flat;
  spaceWasDown = spaceDown;

  // The keys tilt it about 7 degrees, easing over to it as a hand would.
  constexpr float kKeyTilt = 0.12f;
  static float keyTiltX = 0.0f;
  static float keyTiltY = 0.0f;
  static uint32_t lastMs = static_cast<uint32_t>(lgfx::millis());
  const uint32_t nowMs = static_cast<uint32_t>(lgfx::millis());
  const float step = std::fmin(static_cast<float>(nowMs - lastMs) * 0.001f, 0.1f);
  lastMs = nowMs;
  float wantX = (!lgfx::gpio_in(sim::kPinTiltRight) ? 1.0f : 0.0f) - (!lgfx::gpio_in(sim::kPinTiltLeft) ? 1.0f : 0.0f);
  float wantY = (!lgfx::gpio_in(sim::kPinTiltDown) ? 1.0f : 0.0f) - (!lgfx::gpio_in(sim::kPinTiltUp) ? 1.0f : 0.0f);
  const float want = std::sqrt(wantX * wantX + wantY * wantY);
  if (want > 0.0f) {
    wantX *= kKeyTilt / want;
    wantY *= kKeyTilt / want;
  }
  const float ease = 1.0f - std::exp(-step / 0.12f);
  keyTiltX += (wantX - keyTiltX) * ease;
  keyTiltY += (wantY - keyTiltY) * ease;

  if (flat) {
    // The keys go by the computer's screen, so they are turned with the
    // window onto the watch's own screen.
    const float c = std::cos(turn);
    const float s = std::sin(turn);
    const float x = baseTiltX + keyTiltX * c + keyTiltY * s;
    const float y = baseTiltY - keyTiltX * s + keyTiltY * c;
    *gravity = {x, y, std::sqrt(std::fmax(0.0f, 1.0f - x * x - y * y))};
  }

  // STOPWATCH_SHAKE=<from>-<to> shakes it between those times, in seconds
  // since the simulator started.
  static float shakeFrom = 0.0f;
  static float shakeTo = 0.0f;
  static const bool shakeAsked = [] {
    const char* text = std::getenv("STOPWATCH_SHAKE");
    if (text == nullptr) return false;
    char* end = nullptr;
    shakeFrom = std::strtof(text, &end);
    if (end == text || *end != '-') return false;
    shakeTo = std::strtof(end + 1, nullptr);
    return shakeTo > shakeFrom;
  }();
  const float seconds = static_cast<float>(static_cast<uint32_t>(lgfx::millis()) - startMs) * 0.001f;
  const bool shaking = !lgfx::gpio_in(sim::kPinShake) || (shakeAsked && seconds >= shakeFrom && seconds < shakeTo);
  if (shaking) {
    // About as hard as a hand shakes a watch: side to side, and up and down,
    // a few times a second.
    constexpr float kTwoPi = 2.0f * 3.14159265f;
    gravity->x += 2.2f * std::sin(kTwoPi * 4.5f * seconds);
    gravity->y += 1.3f * std::sin(kTwoPi * 3.2f * seconds + 1.0f);
  }

  // STOPWATCH_BOUNCE=<from>-<to> moves it back and forth, as Bounce Sesh
  // counts, a little over twice a second.
  static float bounceFrom = 0.0f, bounceTo = 0.0f;
  static const bool bounceAsked = [] {
    const char* text = std::getenv("STOPWATCH_BOUNCE");
    if (text == nullptr) return false;
    char* end = nullptr;
    bounceFrom = std::strtof(text, &end);
    if (end == text || *end != '-') return false;
    bounceTo = std::strtof(end + 1, nullptr);
    return bounceTo > bounceFrom;
  }();
  // Hold D, or STOPWATCH_DANCE=<from>-<to>, for a regular dance bounce at
  // two a second, the demo beat's tempo (Devin's, update 55): what his Fun
  // Meter's MOVE lamp listens for.
  static float danceFrom = 0.0f, danceTo = 0.0f;
  static const bool danceAsked = [] {
    const char* text = std::getenv("STOPWATCH_DANCE");
    if (text == nullptr) return false;
    char* end = nullptr;
    danceFrom = std::strtof(text, &end);
    if (end == text || *end != '-') return false;
    danceTo = std::strtof(end + 1, nullptr);
    return danceTo > danceFrom;
  }();
  if (!lgfx::gpio_in(sim::kPinDance) || (danceAsked && seconds >= danceFrom && seconds < danceTo)) {
    const float phase = 2.0f * 3.14159265f * 2.0f * seconds;
    gravity->x += 0.16f * std::cos(phase);
    gravity->y += 0.34f * std::sin(phase);
  }
  if (bounceAsked && seconds >= bounceFrom && seconds < bounceTo) {
    constexpr float kTwoPi = 2.0f * 3.14159265f;
    const float speedUp = 1.0f + 0.3f * (seconds - bounceFrom) / (bounceTo - bounceFrom);
    gravity->z += 0.8f * std::sin(kTwoPi * 2.1f * speedUp * (seconds - bounceFrom));
  }

  // STOPWATCH_DROP=<seconds> drops it then: a moment falling (no pull), a
  // knock on landing, then lying still on its back.
  static const float dropAt = [] {
    const char* text = std::getenv("STOPWATCH_DROP");
    return text != nullptr ? std::strtof(text, nullptr) : -1.0f;
  }();
  if (dropAt >= 0.0f && seconds >= dropAt) {
    const float since = seconds - dropAt;
    if (since < 0.3f) {
      *gravity = {0.02f, 0.05f, 0.03f};
    } else if (since < 0.36f) {
      *gravity = {0.5f, 3.2f, 1.5f};
    } else {
      *gravity = {0.02f, -0.03f, 1.0f};
    }
  }
  return true;
}

uint32_t millis() { return static_cast<uint32_t>(lgfx::millis()); }

void delay(uint32_t ms) { lgfx::delay(ms); }

int freeInternalKB() { return -1; }
int freePsramKB() { return -1; }
// STOPWATCH_RESET=<text> pretends the last restart was that (update 61, to
// check the welcome screen's "Last restart" line).
const char* resetReason() {
  const char* pretend = std::getenv("STOPWATCH_RESET");
  if (pretend != nullptr && pretend[0] != '\0') return pretend;
  // Update 65: STOPWATCH_CRASH=<text> pretends the last run crashed.
  return std::getenv("STOPWATCH_CRASH") != nullptr ? "crash" : "power on";
}

// Update 65 (copied from the Kids Puck's update 29): the trail, in memory.
namespace {
fx::Trail simTrail;
bool simTrailStarted = false;
}  // namespace

void trail(const char* format, ...) {
  if (!simTrailStarted) {
    fx::trailClear(simTrail, 0);
    simTrailStarted = true;
  }
  char text[fx::kTrailText];
  va_list args;
  va_start(args, format);
  std::vsnprintf(text, sizeof(text), format, args);
  va_end(args);
  fx::trailAdd(simTrail, millis(), text);
}

const char* lastTrail() {
  const char* crash = std::getenv("STOPWATCH_CRASH");
  return crash != nullptr ? "1.0 open 92;2.5 long frame 900 ms;2.6 ok, 80 KB fast free" : "";
}

const char* trailNow(char* out, size_t size) {
  if (out == nullptr || size == 0) return out;
  out[0] = '\0';
  if (simTrailStarted) fx::trailFormat(simTrail, out, size);
  return out;
}

const char* crashDump() {
  const char* crash = std::getenv("STOPWATCH_CRASH");
  return crash != nullptr ? crash : "";
}

// Update 65: no motor in the simulator. Logs each change, and
// STOPWATCH_BUZZ_LOG=<file> writes "<seconds> on|off" lines.
void vibrate(uint8_t level) {
  std::printf("buzz %s (%u)\n", level > 0 ? "on" : "off", static_cast<unsigned>(level));
  static FILE* log = nullptr;
  static bool opened = false;
  if (!opened) {
    opened = true;
    const char* path = std::getenv("STOPWATCH_BUZZ_LOG");
    if (path != nullptr && path[0] != '\0') log = std::fopen(path, "w");
  }
  if (log != nullptr) {
    std::fprintf(log, "%.2f %s\n", millis() / 1000.0, level > 0 ? "on" : "off");
    std::fflush(log);
  }
}

void sleepUntilTopButton() {
  std::printf("Asleep until a top button (the simulator closes)\n");
  std::fflush(stdout);
  std::exit(0);
}

void* allocLarge(size_t size, size_t align) {
  return ::operator new(size, std::align_val_t(align < alignof(std::max_align_t) ? alignof(std::max_align_t) : align));
}

bool showWelcome() {
  return std::getenv("STOPWATCH_SHOT") == nullptr || std::getenv("STOPWATCH_WELCOME") != nullptr;
}

void logf(const char* format, ...) {
  va_list args;
  va_start(args, format);
  std::vprintf(format, args);
  va_end(args);
  std::printf("\n");
  std::fflush(stdout);
}

void startJob(void (*job)(void*), void* context) { job(context); }

void waitForJob() {}

}  // namespace platform

namespace sim {
void saveSoundTrack() { platform::writeSoundTrackNow(); }
}  // namespace sim
