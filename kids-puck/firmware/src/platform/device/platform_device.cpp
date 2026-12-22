// Platform implementation for the real watch. Built only by the `stopwatch`
// environment.
#include <Arduino.h>
#include <M5Unified.h>
#include <Preferences.h>
#include <freertos/FreeRTOS.h>
#include <freertos/semphr.h>
#include <freertos/task.h>
#include <esp_heap_caps.h>
#include <esp_system.h>
#include <esp_sleep.h>
#include <driver/gpio.h>
#include <driver/rtc_io.h>

#include <cstdarg>
#include <cstdio>

#include "fx/sample_ring.h"
#include "platform/Platform.h"
#include "fx/slow.h"

namespace {

// M5Unified captures sound on a task of its own, into buffers it is lent. It
// is lent the two chunks below. As each one fills, onChunkFilled() moves its
// samples into a queue for the app and lends the chunk straight back, so the
// task always has the other chunk to carry on into and capture has no gaps,
// however long the app spends on a frame.
constexpr size_t kChunkSamples = 256;   // 16 ms at 16 kHz
constexpr size_t kQueueSamples = 2048;  // sound kept waiting for the app: 128 ms

int16_t micChunks[2][kChunkSamples];
fx::SampleRing<kQueueSamples> micQueue;
bool micOn = false;
uint32_t micRate = 16000;

// The speaker and the microphone share the sound chip and its I2S port, so
// they take turns: playing a sound pauses listening (micPaused), and once the
// sound is over the speaker is shut down and listening starts again.
bool speakerOn = false;
bool micPaused = false;
uint8_t speakerVolume = 160;

// Where settings are kept in the flash's settings area (NVS). M5GFX and
// M5Unified keep their own values there under their own names.
constexpr char kSettingsNamespace[] = "stopwatch";

// Runs on M5Unified's capture task, so it has to be quick and never wait.
void onChunkFilled(void*, void* data, size_t length) {
  auto* chunk = static_cast<int16_t*>(data);
  micQueue.write(chunk, length);  // dropped if the app has fallen far behind
  M5.Mic.record(chunk, length);   // at the rate capture is already running at
}

// startJob() hands the job to a task on the other core and gives jobStart;
// the task runs it and gives jobDone, which waitForJob() takes. The
// semaphores also make sure each core sees what the other wrote.
TaskHandle_t jobTask = nullptr;
SemaphoreHandle_t jobStart = nullptr;
SemaphoreHandle_t jobDone = nullptr;
void (*jobToRun)(void*) = nullptr;
void* jobContext = nullptr;
bool jobRunning = false;

void runJobs(void*) {
  for (;;) {
    xSemaphoreTake(jobStart, portMAX_DELAY);
    jobToRun(jobContext);
    xSemaphoreGive(jobDone);
  }
}

}  // namespace

namespace platform {

namespace {

// Update 13: "off" is the deepest sleep, woken by the top buttons, because
// the hand grip case covers the power button. Button A is GPIO 2 and B is
// GPIO 1 (M5Unified reads them there, low when pressed), both straight to
// the chip. Either wakes the chip, but it only stays on if both are held
// together for a second (the owner: the same combination off and on). The
// power button keeps working as it always did.
constexpr gpio_num_t kWakeA = GPIO_NUM_2, kWakeB = GPIO_NUM_1;
constexpr uint32_t kWakeHoldMs = 1000;    // both held together this long
constexpr uint32_t kWakeWindowMs = 2500;  // to get both down and held

bool buttonDown(gpio_num_t pin) { return gpio_get_level(pin) == 0; }

void readButtonsDirectly() {
  for (gpio_num_t pin : {kWakeA, kWakeB}) {
    rtc_gpio_deinit(pin);
    gpio_set_direction(pin, GPIO_MODE_INPUT);
    gpio_set_pull_mode(pin, GPIO_PULLUP_ONLY);
  }
}

[[noreturn]] void sleepUntilButton() {
  readButtonsDirectly();
  // Wait for both buttons to be let go, or they would wake it at once.
  while (buttonDown(kWakeA) || buttonDown(kWakeB)) delay(10);
  delay(80);
  for (gpio_num_t pin : {kWakeA, kWakeB}) {
    rtc_gpio_init(pin);
    rtc_gpio_set_direction(pin, RTC_GPIO_MODE_INPUT_ONLY);
    rtc_gpio_pullup_en(pin);
    rtc_gpio_pulldown_dis(pin);
  }
  esp_sleep_enable_ext1_wakeup((1ULL << kWakeA) | (1ULL << kWakeB), ESP_EXT1_WAKEUP_ANY_LOW);
  esp_deep_sleep_start();
  for (;;) {}
}

}  // namespace

void powerOff() {
  soundStop();
  M5.Power.setVibration(0);
  M5.Display.setBrightness(0);
  M5.Display.sleep();
  // Update 16: the owner saw the green light stay on while it slept, which
  // they know drains the battery. That light belongs to the power chip,
  // which has to stay on to wake the watch from a top button. Turn off
  // what can safely go: the light, the speaker and microphone, the motion
  // sensor and the side socket. M5.begin turns them all back on at waking.
  // Untested on a watch: the sleeping current is unmeasured.
  M5.Speaker.end();
  M5.Mic.end();
  M5.Imu.sleep();
  M5.Power.setExtOutput(false);
  M5.Power.M5pm1.setLedEnLevel(false);
  delay(20);
  sleepUntilButton();
}

void begin() {
  // Woken by a top button: it only turns on if both are held together for
  // a second, so one press or a knock in a pocket doesn't. Before M5.begin,
  // so the screen stays dark if it goes back to sleep.
  // Update 15: woken by a top button, it simply starts. (Update 13 went
  // back to sleep unless both were held for a second; if the buttons read
  // differently asleep, that could loop, and a looping watch is the one
  // thing that must never happen.)
  if (esp_sleep_get_wakeup_cause() == ESP_SLEEP_WAKEUP_EXT1) {
    for (gpio_num_t pin : {kWakeA, kWakeB}) rtc_gpio_deinit(pin);
  }
  auto cfg = M5.config();
  // Kids Puck update 10: leave the side (Grove) socket's 5 V off. M5Unified
  // turns it on by default, and with nothing plugged in it only uses battery.
  M5.begin(cfg);
  // Update 15: the Grove socket's 5 V goes off after start, as on the Party
  // Puck (proven on a watch), not through cfg.output_power during it.
  M5.Power.setExtOutput(false);
}

lgfx::LGFX_Device& display() { return M5.Display; }

void serviceSpeaker() {
  if (!speakerOn || M5.Speaker.isPlaying()) return;
  uint32_t at = M5.millis();
  M5.Speaker.end();
  fx::noteSlow(fx::Slow::SpeakerEnd, M5.millis() - at);
  speakerOn = false;
  if (micPaused) {
    micPaused = false;
    at = M5.millis();
    platform::micStart(micRate);
    fx::noteSlow(fx::Slow::MicStart, M5.millis() - at);
  }
}

Input pollInput() {
  M5.update();
  serviceSpeaker();

  Input input;
  input.buttonA = M5.BtnA.isPressed();  // already debounced by M5Unified
  input.buttonB = M5.BtnB.isPressed();
  if (M5.Touch.getCount() > 0) {
    // M5Unified holds x and y still until the finger has moved a few pixels
    // from where it landed, which keeps a resting finger free of jitter.
    const auto& touch = M5.Touch.getDetail();
    input.touching = touch.isPressed();
    input.touchX = touch.x;
    input.touchY = touch.y;
  }
  return input;
}

void present(M5Canvas& canvas) { canvas.pushSprite(&M5.Display, 0, 0); }

void setBrightness(uint8_t level) { M5.Display.setBrightness(level); }

int loadSetting(const char* key, int fallback) {
  Preferences settings;
  if (!settings.begin(kSettingsNamespace, false)) return fallback;
  const int value = settings.isKey(key) ? settings.getInt(key, fallback) : fallback;
  settings.end();
  return value;
}

void saveSetting(const char* key, int value) {
  Preferences settings;
  if (!settings.begin(kSettingsNamespace, false) || settings.putInt(key, value) == 0) {
    logf("could not save setting %s", key);
  }
  settings.end();
}

bool loadText(const char* key, char* out, size_t size) {
  if (size == 0) return false;
  out[0] = '\0';

  Preferences settings;
  if (!settings.begin(kSettingsNamespace, false)) return false;
  // Asked for the length first, since reading text that does not fit logs an
  // error. The length counts the character that ends the text.
  bool found = false;
  if (settings.isKey(key)) {
    const size_t length = settings.getStringLength(key);
    found = length > 1 && length <= size && settings.getString(key, out, size) > 0;
  }
  settings.end();
  if (!found) out[0] = '\0';
  return found;
}

void saveText(const char* key, const char* text) {
  Preferences settings;
  if (!settings.begin(kSettingsNamespace, false) || settings.putString(key, text) == 0) {
    logf("could not save setting %s", key);
  }
  settings.end();
}

bool micStart(uint32_t sampleRate) {
  micRate = sampleRate;
  if (speakerOn) {  // back once the sound has played
    micPaused = true;
    return true;
  }
  if (micOn) return true;
  if (!M5.Mic.isEnabled()) return false;

  micQueue.clear();
  M5.Mic.setBufferReleaseCallback(nullptr, onChunkFilled);
  // The first request wakes the audio codec and starts the capture task. The
  // codec then takes about a second to settle, and gives silence until it has.
  for (auto& chunk : micChunks) {
    if (!M5.Mic.record(chunk, kChunkSamples, sampleRate)) {
      M5.Mic.end();
      return false;
    }
  }
  micOn = true;
  return true;
}

void micStop() {
  micPaused = false;
  if (!micOn) return;
  // Stops the capture task and I2S, and puts the codec's input back to sleep.
  M5.Mic.end();
  micOn = false;
}

size_t micRead(int16_t* samples, size_t maxSamples) {
  return micOn ? micQueue.read(samples, maxSamples) : 0;
}

bool soundPlay(const int16_t* samples, size_t count, uint32_t rate) {
  if (samples == nullptr || count == 0 || speakerVolume == 0) return false;
  if (micOn) {
    const uint32_t at = M5.millis();
    M5.Mic.end();
    fx::noteSlow(fx::Slow::MicStop, M5.millis() - at);
    micOn = false;
    micPaused = true;
  }
  if (!speakerOn) {
    const uint32_t at = M5.millis();
    const bool started = M5.Speaker.begin();
    fx::noteSlow(fx::Slow::SpeakerStart, M5.millis() - at);
    if (!started) {
      logf("the speaker would not start");
      if (micPaused) {
        micPaused = false;
        micStart(micRate);
      }
      return false;
    }
    speakerOn = true;
  }
  M5.Speaker.setVolume(speakerVolume);
  return M5.Speaker.playRaw(samples, count, rate, false, 1, 0, true);
}

bool soundBusy() { return speakerOn && M5.Speaker.isPlaying(); }

void soundStop() {
  if (!speakerOn) return;
  M5.Speaker.stop();
  serviceSpeaker();
}

void vibrate(uint8_t level) { M5.Power.setVibration(level); }

void soundVolume(uint8_t level) {
  speakerVolume = level;
  if (speakerOn) M5.Speaker.setVolume(level);
}

bool readGravity(fx::Vec3* gravity) {
  if (!M5.Imu.isEnabled()) return false;
  M5.Imu.update();
  const auto& data = M5.Imu.getImuData();
  // An accelerometer at rest reports the force holding it up, which is the
  // opposite of the pull. In this watch the sensor sits a quarter turn round
  // from the screen: its x runs down the screen (seen on the watch: held
  // upright, it reads -1 g on x), which puts its y to the screen's right if
  // its z comes out of the screen toward the viewer, as M5Unified has it.
  // The sign of each screen axis is set here and nowhere else.
  *gravity = {-data.accel.y, -data.accel.x, data.accel.z};
  return true;
}

uint32_t millis() { return M5.millis(); }

uint32_t micros() { return static_cast<uint32_t>(::micros()); }

void benchFrame(size_t pattern, uint32_t microseconds) {
  (void)pattern;
  (void)microseconds;
}

void delay(uint32_t ms) { M5.delay(ms); }

int freeInternalKB() {
  return static_cast<int>(heap_caps_get_free_size(MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT) / 1024);
}

int freePsramKB() { return static_cast<int>(heap_caps_get_free_size(MALLOC_CAP_SPIRAM) / 1024); }

const char* resetReason() {
  switch (esp_reset_reason()) {
    case ESP_RST_POWERON: return "power on";
    case ESP_RST_SW: return "restart";
    case ESP_RST_PANIC: return "crash";
    case ESP_RST_INT_WDT:
    case ESP_RST_TASK_WDT:
    case ESP_RST_WDT: return "froze (watchdog)";
    case ESP_RST_BROWNOUT: return "low power (brownout)";
    case ESP_RST_DEEPSLEEP: return "woke from sleep";
    case ESP_RST_USB: return "USB reset";
    default: return "unknown";
  }
}

void* allocLarge(size_t size, size_t align) {
  if (align < 4) align = 4;
  void* p = heap_caps_aligned_alloc(align, size, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
  if (p == nullptr) p = heap_caps_aligned_alloc(align, size, MALLOC_CAP_8BIT);
  return p;
}

bool showWelcome() { return true; }

void logf(const char* format, ...) {
  char line[192];
  va_list args;
  va_start(args, format);
  vsnprintf(line, sizeof(line), format, args);
  va_end(args);
  M5.Log.printf("%s\n", line);
}

namespace {
struct Background {
  void (*work)(void*);
  void* context;
};
Background background;
void runBackground(void*) {
  background.work(background.context);
  vTaskDelete(nullptr);
}
}  // namespace

void runInBackground(void (*work)(void*), void* context) {
  background = {work, context};
  const BaseType_t otherCore = xPortGetCoreID() == 0 ? 1 : 0;
  if (xTaskCreatePinnedToCore(runBackground, "background", 8192, nullptr, 1, nullptr, otherCore) != pdPASS) {
    logf("could not start the background task");
  }
}

void startJob(void (*job)(void*), void* context) {
  waitForJob();
  static bool noTask = false;
  if (jobTask == nullptr && !noTask) {
    jobStart = xSemaphoreCreateBinary();
    jobDone = xSemaphoreCreateBinary();
    // The app runs on one core (core 1, the Arduino default); the jobs go on
    // the other, at the app's own priority.
    const BaseType_t otherCore = xPortGetCoreID() == 0 ? 1 : 0;
    if (jobStart != nullptr && jobDone != nullptr) {
      xTaskCreatePinnedToCore(runJobs, "jobs", 8192, nullptr, uxTaskPriorityGet(nullptr), &jobTask, otherCore);
    }
    if (jobTask == nullptr) {
      noTask = true;
      logf("could not start a task for jobs, so they run in line");
    }
  }
  if (jobTask == nullptr) {
    job(context);
    return;
  }
  jobToRun = job;
  jobContext = context;
  jobRunning = true;
  xSemaphoreGive(jobStart);
}

void waitForJob() {
  if (!jobRunning) return;
  xSemaphoreTake(jobDone, portMAX_DELAY);
  jobRunning = false;
}

}  // namespace platform

// The loop task's stack. The core's default is 8 KB, little for the drawing
// library, text and the bigger apps together; an overflow restarts the watch
// with a blank screen. 16 KB costs 8 KB of internal RAM.
SET_LOOP_TASK_STACK_SIZE(16 * 1024);
