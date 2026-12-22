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
void finishSound();
void applyBassFilter();
}  // namespace

namespace {
// Update 61 (copied from the Kids Puck's updates 13 to 16, never shared):
// holding both top buttons puts the watch in its deepest sleep, and a top
// button wakes it. Button A is GPIO 2 and B is GPIO 1 (M5Unified reads them
// there, low when pressed), both straight to the chip.
constexpr gpio_num_t kWakeA = GPIO_NUM_2, kWakeB = GPIO_NUM_1;

bool wakeButtonDown(gpio_num_t pin) { return gpio_get_level(pin) == 0; }
}  // namespace

void sleepUntilTopButton() {
  M5.Speaker.stop();
  M5.Speaker.end();
  M5.Power.setVibration(0);
  M5.Display.setBrightness(0);
  M5.Display.sleep();
  // The power chip has to stay on to wake the watch from a top button, so
  // turn off what can safely go: its green light, the microphone, the
  // motion sensor and the accessory port. M5.begin turns them all back on
  // at waking. The sleeping current is unmeasured.
  M5.Mic.end();
  M5.Imu.sleep();
  M5.Power.setExtOutput(false);
  M5.Power.M5pm1.setLedEnLevel(false);
  delay(20);
  for (gpio_num_t pin : {kWakeA, kWakeB}) {
    rtc_gpio_deinit(pin);
    gpio_set_direction(pin, GPIO_MODE_INPUT);
    gpio_set_pull_mode(pin, GPIO_PULLUP_ONLY);
  }
  // Wait for both buttons to be let go, or they would wake it at once.
  while (wakeButtonDown(kWakeA) || wakeButtonDown(kWakeB)) delay(10);
  delay(80);
  for (gpio_num_t pin : {kWakeA, kWakeB}) {
    rtc_gpio_init(pin);
    rtc_gpio_set_direction(pin, RTC_GPIO_MODE_INPUT_ONLY);
    rtc_gpio_pullup_en(pin);
    rtc_gpio_pulldown_dis(pin);
  }
  esp_sleep_enable_ext1_wakeup((1ULL << kWakeA) | (1ULL << kWakeB), ESP_EXT1_WAKEUP_ANY_LOW);
  esp_deep_sleep_start();
}

void begin() {
  // Update 61: woken by a top button, it simply starts (the Kids Puck
  // found that asking for a second hold at waking risks a restart loop).
  // Hand the two pins back from the sleep's wake circuit first.
  if (esp_sleep_get_wakeup_cause() == ESP_SLEEP_WAKEUP_EXT1) {
    for (gpio_num_t pin : {kWakeA, kWakeB}) rtc_gpio_deinit(pin);
  }
  auto cfg = M5.config();
  M5.begin(cfg);
  // Update 53: the accessory port's 5 V boost, on or off after M5.begin()
  // depending on who you ask; nothing uses it, so off it goes. Features,
  // Port power, switches it back on (platform::setPortPower).
  logf("port 5V was %s, switching it off", M5.Power.getExtOutput() ? "on" : "off");
  M5.Power.setExtOutput(false);
}

lgfx::LGFX_Device& display() { return M5.Display; }

Input pollInput() {
  M5.update();
  finishSound();
  applyBassFilter();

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

namespace {

// The microphone and the speaker share the codec's clock pins, so only one
// runs at a time. While a sound plays the microphone pauses, and it starts
// again by itself once the sound is over (in pollInput).
bool micWanted = false;
uint32_t micRate = 0;
bool speakerOn = false;
bool deepBass = false;         // the owner's choice, Settings, Beat
uint32_t bassFilterDueAt = 0;  // when to write the codec's filter, 0 = done
constexpr uint32_t kBassFilterDelayMs = 250;

bool startCapture(uint32_t sampleRate);
void stopCapture();
void finishSound();
void applyBassFilter();

}  // namespace

bool micStart(uint32_t sampleRate) {
  micWanted = true;
  micRate = sampleRate;
  if (speakerOn) return M5.Mic.isEnabled();
  return startCapture(sampleRate);
}

void micStop() {
  micWanted = false;
  stopCapture();
}

void playSound(const int8_t* samples, size_t count, uint32_t sampleRate, uint8_t volume) {
  if (samples == nullptr || count == 0 || !M5.Speaker.isEnabled()) return;
  if (!speakerOn) {
    stopCapture();
    if (!M5.Speaker.begin()) {
      if (micWanted) startCapture(micRate);
      return;
    }
    speakerOn = true;
  }
  M5.Speaker.setVolume(volume);
  M5.Speaker.playRaw(samples, count, sampleRate, false, 1, 0, true);
}

bool soundPlaying() { return speakerOn && M5.Speaker.isPlaying(); }

void setDeepBass(bool on) {
  if (on == deepBass) return;
  deepBass = on;
  // With the microphone running, change the filter now (soon, if a sound is
  // playing); otherwise the next capture start does it.
  bassFilterDueAt = micOn ? M5.millis() : 0;
}

namespace {

void finishSound() {
  if (!speakerOn || M5.Speaker.isPlaying()) return;
  M5.Speaker.end();
  speakerOn = false;
  if (micWanted) startCapture(micRate);
}

bool startCapture(uint32_t sampleRate) {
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
  if (deepBass) bassFilterDueAt = M5.millis() + kBassFilterDelayMs;
  return true;
}

// The ES8311's ADC high-pass filter (register 0x1C). M5Unified sets 0x64 on
// this watch, cutting under about 200 Hz, and rewrites it on every capture
// start; on its other ES8311 boards it uses 0x6A, which only removes the DC
// offset. Deep bass mic writes 0x6A 250 ms after each start (after M5Unified's
// own writes) and turning it off writes 0x64 straight back. Update 36 did
// this for everyone and the beat got worse on a real watch, so it is a
// choice now, off at first.
void writeBassFilter(uint8_t value) {
  constexpr uint8_t kCodecAddress = 0x18;  // ES8311
  constexpr uint8_t kAdcFilter = 0x1C;
  m5gfx::i2c::i2c_temporary_switcher_t pins(1, GPIO_NUM_47, GPIO_NUM_48);
  const bool ok = M5.In_I2C.writeRegister8(kCodecAddress, kAdcFilter, value, 100000);
  pins.restore();
  logf("codec bass filter 0x%02X %s", value, ok ? "written" : "write failed");
}

void applyBassFilter() {
  if (bassFilterDueAt == 0 || !micOn || speakerOn) return;
  if (static_cast<int32_t>(M5.millis() - bassFilterDueAt) < 0) return;
  bassFilterDueAt = 0;
  writeBassFilter(deepBass ? 0x6A : 0x64);
}

void stopCapture() {
  if (!micOn) return;
  // Stops the capture task and I2S, and puts the codec's input back to sleep.
  M5.Mic.end();
  micOn = false;
}

}  // namespace

size_t micRead(int16_t* samples, size_t maxSamples) {
  return micOn ? micQueue.read(samples, maxSamples) : 0;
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
