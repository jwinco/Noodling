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
#include <esp_attr.h>
#include <esp_timer.h>
#include <esp_core_dump.h>

#include <cstdarg>
#include <cstdio>

#include "fx/presslatch.h"
#include "fx/sample_ring.h"
#include "platform/Platform.h"
#include "fx/slow.h"
#include "fx/trail.h"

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
// Kids Puck update 29: the speaker stays on this long after a sound ends
// before listening starts again. Before, every new sound stopped the
// speaker, started the microphone and stopped it again within a few
// milliseconds, and popping bath bubbles quickly did that over and over;
// the owner's watch froze and the watchdog restarted it.
constexpr uint32_t kSpeakerLingerMs = 600;
uint32_t speakerQuietAt = 0;  // when it last went quiet, 0 while playing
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

// Update 36: A and B looked at every 5 ms by a timer, apart from the
// frames, and every press counted (see fx/presslatch.h), so a quick press
// on a slow frame isn't lost. Two looks alike in a row (10 ms) make a
// change, which rides out contact bounce.
struct PressWatch {
  volatile uint32_t count = 0;
  volatile bool down = false;
  bool last = false;
};
PressWatch pressWatch[2];
fx::PressLatch pressLatch[2];
esp_timer_handle_t pressTimer = nullptr;
portMUX_TYPE pressLock = portMUX_INITIALIZER_UNLOCKED;  // the timer runs on the other core
void watchPresses(void*) {
  const gpio_num_t pins[2] = {kWakeA, kWakeB};
  portENTER_CRITICAL(&pressLock);
  for (int i = 0; i < 2; ++i) {
    PressWatch& w = pressWatch[i];
    const bool now = gpio_get_level(pins[i]) == 0;
    if (now == w.last && now != w.down) {
      w.down = now;
      if (now) w.count = w.count + 1;
    }
    w.last = now;
  }
  portEXIT_CRITICAL(&pressLock);
}
void startCountingPresses() {
  esp_timer_create_args_t args = {};
  args.callback = watchPresses;
  args.name = "buttons";
  if (esp_timer_create(&args, &pressTimer) == ESP_OK) esp_timer_start_periodic(pressTimer, 5000);
}
void stopCountingPresses() {
  if (pressTimer != nullptr) {
    esp_timer_stop(pressTimer);
    esp_timer_delete(pressTimer);
    pressTimer = nullptr;
  }
}
// Whether button i is to be reported down this frame.
bool buttonNow(int i) {
  if (pressTimer == nullptr) return i == 0 ? M5.BtnA.isPressed() : M5.BtnB.isPressed();
  PressWatch& w = pressWatch[i];
  portENTER_CRITICAL(&pressLock);
  const uint32_t n = w.count;
  w.count = 0;
  const bool down = w.down;
  portEXIT_CRITICAL(&pressLock);
  return pressLatch[i].look(down, n);
}

[[noreturn]] void sleepUntilButton() {
  stopCountingPresses();
  readButtonsDirectly();
  // Wait for both buttons to be let go, or they would wake it at once.
  // Update 29 (the owner: holding both top buttons didn't turn it off): at
  // most 3 s, so a button that reads as pressed can't keep it waiting
  // forever with the screen dark.
  const uint32_t waitFrom = millis();
  while ((buttonDown(kWakeA) || buttonDown(kWakeB)) && millis() - waitFrom < 3000) delay(10);
  platform::trail("off: buttons %d %d after %u ms", buttonDown(kWakeA) ? 1 : 0, buttonDown(kWakeB) ? 1 : 0,
                  static_cast<unsigned>(millis() - waitFrom));
  delay(80);
  for (gpio_num_t pin : {kWakeA, kWakeB}) {
    rtc_gpio_init(pin);
    rtc_gpio_set_direction(pin, RTC_GPIO_MODE_INPUT_ONLY);
    rtc_gpio_pullup_en(pin);
    rtc_gpio_pulldown_dis(pin);
  }
  // Update 29: keep the RTC pins powered while asleep, so their pull-ups
  // hold the buttons high; without it a floating pin can read as a press
  // and wake the watch at once (a few microamps).
  esp_sleep_pd_config(ESP_PD_DOMAIN_RTC_PERIPH, ESP_PD_OPTION_ON);
  esp_sleep_enable_ext1_wakeup((1ULL << kWakeA) | (1ULL << kWakeB), ESP_EXT1_WAKEUP_ANY_LOW);
  esp_deep_sleep_start();
  for (;;) {}
}

}  // namespace

void powerOff() {
  platform::trail("off: start");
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
  platform::trail("off: speaker");
  M5.Speaker.end();
  speakerOn = false;
  platform::trail("off: mic");
  M5.Mic.end();
  micOn = false;
  platform::trail("off: motion");
  M5.Imu.sleep();
  platform::trail("off: power chip");
  M5.Power.setExtOutput(false);
  M5.Power.M5pm1.setLedEnLevel(false);
  platform::trail("off: sleeping");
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
  startCountingPresses();  // update 36
  (void)lastTrail();  // update 29: read the last run's trail and crash before anything adds to it
}

lgfx::LGFX_Device& display() { return M5.Display; }

void serviceSpeaker() {
  if (!speakerOn) return;
  if (M5.Speaker.isPlaying()) {
    speakerQuietAt = 0;
    return;
  }
  uint32_t at = M5.millis();
  if (speakerQuietAt == 0) {
    speakerQuietAt = at != 0 ? at : 1;
    return;
  }
  if (at - speakerQuietAt < kSpeakerLingerMs) return;
  speakerQuietAt = 0;
  platform::trail("speaker off");
  M5.Speaker.end();
  fx::noteSlow(fx::Slow::SpeakerEnd, M5.millis() - at);
  speakerOn = false;
  if (micPaused) {
    micPaused = false;
    at = M5.millis();
    platform::trail("mic on");
    platform::micStart(micRate);
    fx::noteSlow(fx::Slow::MicStart, M5.millis() - at);
  }
}

Input pollInput() {
  M5.update();
  serviceSpeaker();

  Input input;
  // Update 36: from the 5 ms button watch, presses between frames included.
  input.buttonA = buttonNow(0);
  input.buttonB = buttonNow(1);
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
    platform::trail("mic off");
    const uint32_t at = M5.millis();
    M5.Mic.end();
    fx::noteSlow(fx::Slow::MicStop, M5.millis() - at);
    micOn = false;
    micPaused = true;
  }
  speakerQuietAt = 0;
  if (!speakerOn) {
    platform::trail("speaker on");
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
  // Update 29: only stops the sound. The speaker stays on for the next one;
  // serviceSpeaker() turns it off once it has been quiet a while.
  if (!speakerOn) return;
  M5.Speaker.stop();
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

// Update 29: the trail lives in memory a crash or watchdog restart leaves
// alone (RTC_NOINIT), so the next start can read what led up to it.
namespace {
RTC_NOINIT_ATTR fx::Trail rtcTrail;
// Update 32: a second copy in ordinary memory a restart leaves alone
// (.noinit). The owner's first crash log came with the trail empty, so the
// RTC copy may not live through every kind of restart. Both get every line.
__NOINIT_ATTR fx::Trail ramTrail;
char* previousTrail = nullptr;  // PSRAM (update 29: fast RAM is scarce)
char* crashText = nullptr;
constexpr size_t kPreviousSize = 1200, kCrashSize = 320;
bool trailStarted = false;

void startTrail() {
  if (trailStarted) return;
  trailStarted = true;
  previousTrail = static_cast<char*>(allocLarge(kPreviousSize, 1));
  crashText = static_cast<char*>(allocLarge(kCrashSize, 1));
  if (previousTrail == nullptr || crashText == nullptr) return;
  previousTrail[0] = crashText[0] = '\0';
  uint32_t boots = 0;
  const fx::Trail* last = fx::trailValid(ramTrail) && ramTrail.count > 0 ? &ramTrail
                          : fx::trailValid(rtcTrail)                    ? &rtcTrail
                                                                         : nullptr;
  if (last != nullptr) {
    fx::trailFormat(*last, previousTrail, kPreviousSize);
    boots = last->boots + 1;
  }
  fx::trailClear(rtcTrail, boots);
  fx::trailClear(ramTrail, boots);
  // The crash area of the flash (partition "coredump"): which task, where,
  // and the calls that led there. Erased once read, so it shows once.
  if (esp_core_dump_image_check() == ESP_OK) {
    auto* sum = static_cast<esp_core_dump_summary_t*>(heap_caps_malloc(sizeof(esp_core_dump_summary_t), MALLOC_CAP_8BIT));
    if (sum != nullptr && esp_core_dump_get_summary(sum) == ESP_OK) {
      int n = std::snprintf(crashText, kCrashSize, "task %s pc %08lx cause %lu addr %08lx calls", sum->exc_task,
                            static_cast<unsigned long>(sum->exc_pc), static_cast<unsigned long>(sum->ex_info.exc_cause),
                            static_cast<unsigned long>(sum->ex_info.exc_vaddr));
      const uint32_t depth = sum->exc_bt_info.depth < 16 ? sum->exc_bt_info.depth : 16;
      for (uint32_t i = 0; i < depth && n > 0 && n < static_cast<int>(kCrashSize) - 10; ++i) {
        n += std::snprintf(crashText + n, kCrashSize - n, " %08lx", static_cast<unsigned long>(sum->exc_bt_info.bt[i]));
      }
      if (sum->exc_bt_info.corrupted && n > 0 && n < static_cast<int>(kCrashSize) - 12) {
        std::snprintf(crashText + n, kCrashSize - n, " (cut)");
      }
    }
    heap_caps_free(sum);
    esp_core_dump_image_erase();
  }
}
}  // namespace

void trail(const char* format, ...) {
  startTrail();
  char text[fx::kTrailText];
  va_list args;
  va_start(args, format);
  vsnprintf(text, sizeof(text), format, args);
  va_end(args);
  fx::trailAdd(rtcTrail, millis(), text);
  fx::trailAdd(ramTrail, millis(), text);
}

const char* lastTrail() {
  startTrail();
  return previousTrail != nullptr ? previousTrail : "";
}

const char* trailNow(char* out, size_t size) {
  startTrail();
  fx::trailFormat(rtcTrail, out, size);
  return out;
}

const char* crashDump() {
  startTrail();
  return crashText != nullptr ? crashText : "";
}

namespace {
struct Background {
  void (*work)(void*);
  void* context;
};
// Update 41: each job goes with its own task (two started close together
// used to share one slot, so the second could replace the first).
void runBackground(void* param) {
  Background* job = static_cast<Background*>(param);
  job->work(job->context);
  delete job;
  vTaskDelete(nullptr);
}
}  // namespace

void runInBackground(void (*work)(void*), void* context) {
  Background* job = new Background{work, context};
  const BaseType_t otherCore = xPortGetCoreID() == 0 ? 1 : 0;
  // Update 32: at the idle task's own priority, so they take turns. At 1 a
  // long job (making a song) kept that core's idle task from ever running,
  // and the task watchdog restarted the watch (the owner's update 30 crash:
  // "froze (watchdog)", task background, in renderSound).
  if (xTaskCreatePinnedToCore(runBackground, "background", 8192, job, tskIDLE_PRIORITY, nullptr, otherCore) != pdPASS) {
    logf("could not start the background task");
    delete job;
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
