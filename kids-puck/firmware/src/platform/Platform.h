// The only place the app touches hardware. There are two implementations:
//   platform/device/  the real watch, through M5Unified
//   platform/sim/     an SDL2 window on the desktop
// Everything outside src/platform/ should go through this interface, so the
// whole app runs unchanged in the simulator.
#pragma once

#include <M5GFX.h>

#include <cstddef>
#include <cstdint>

#include "fx/vec3.h"

namespace platform {

// The buttons are reported as they are, down or up. The app works out clicks
// and holds from that (fx/button.h), the same way on the watch and in the
// simulator.
struct Input {
  bool buttonA = false;   // device: button A is down.          sim: Left is down
  bool buttonB = false;   // device: button B (top right).      sim: Right is down
  bool touching = false;  // device: a finger is on the screen.  sim: left button held
  int touchX = 0;         // where the finger is, in display pixels, while touching
  int touchY = 0;
};

// Brings up the hardware or opens the simulator window. Call once at start.
void begin();

// The physical display, or the simulator window.
lgfx::LGFX_Device& display();

// Reads the buttons and the touch screen as they are now. Call once per frame.
Input pollInput();

// Copies a finished frame to the display.
void present(M5Canvas& canvas);

// Sets how bright the panel is, 0 (off) to 255. See fx/brightness.h for the
// levels the app uses.
//   device: the AMOLED's own brightness.
//   sim:    noted in the log; the window is not dimmed, so that screenshots
//           do not depend on the setting.
void setBrightness(uint8_t level);

// Settings that outlast a power cycle: whole numbers and short pieces of text,
// each under a short name (15 characters at most).
//   device: the flash's settings area (NVS). Flashing new firmware leaves it
//           alone; erasing the whole flash does not.
//   sim:    .pio/sim-settings.txt. Not used while saving a screenshot, so
//           screenshots always show the defaults.

// The saved value, or `fallback` if nothing has been saved under `key`.
int loadSetting(const char* key, int fallback);

// Saves `value` under `key`. Writing wears the flash a little, so call it when
// a setting has been chosen, not while it is being changed.
void saveSetting(const char* key, int value);

// Copies the text saved under `key` into `out`, which holds `size` characters
// counting the one that ends it. Returns false, leaving `out` empty, if
// nothing has been saved there or it does not fit.
bool loadText(const char* key, char* out, size_t size);

// Saves `text`, a single line, under `key`. It wears the flash as saveSetting
// does.
void saveText(const char* key, const char* text);

// The microphone. Listening costs power, so it only runs between micStart()
// and micStop(); the app runs it while a pattern that uses sound is showing.
//   device: the watch's microphone.
//   sim:    the computer's microphone, or a built-in drum loop (see sim_main.cpp).

// Starts capturing mono sound at `sampleRate` Hz. Returns false if there is no
// microphone or it will not start. Can take a tenth of a second.
bool micStart(uint32_t sampleRate);

// Stops capturing and powers the microphone down. Does nothing if it is off.
void micStop();

// Copies out sound captured since the last call, oldest first: up to
// `maxSamples` signed 16-bit samples. Returns how many, which is 0 when none
// are waiting. Never blocks. Sound left unread for more than a moment is
// dropped rather than piling up.
size_t micRead(int16_t* samples, size_t maxSamples);

// The speaker (Kids Puck). One sound at a time; a new one stops the last.
// The watch's microphone and speaker share one sound chip, so while a sound
// plays the microphone is paused, and it picks up again on its own once the
// sound has finished (light shows miss the beat for that long).
//   device: the watch's 1 W speaker, through M5Unified's M5.Speaker. Not yet
//           tried on a real watch (December 2026).
//   sim:    the computer's speakers. With STOPWATCH_SOUND_OUT=<file.wav>
//           everything played is also written to that file, placed at the
//           moment it played, for making videos with sound.

// Starts playing `count` signed 16-bit mono samples at `rate` Hz. They are
// read as they play, so they must not change until soundBusy() is false.
// Returns false if there is no speaker.
bool soundPlay(const int16_t* samples, size_t count, uint32_t rate);
bool soundBusy();
void soundStop();
// How loud, 0 (silent) to 255.
void soundVolume(uint8_t level);

// The vibration motor (Kids Puck, update 10): 0 is off, up to 255 strongest.
//   device: M5Unified's M5.Power.setVibration (the motor hangs off the M5IOE1
//           chip; M5Unified 0.2.29 drives it). Untested on a real watch.
//   sim:    no motor; logs each change, and STOPWATCH_BUZZ_LOG=<file> writes
//           "<seconds> on|off" lines for checking recordings.
void vibrate(uint8_t level);

// The motion sensor: which way loose things inside the watch are pulled, and
// how hard, in g. The axes are the screen's: x to the right, y down the
// screen, z into it. Upright and still it is (0, 1, 0), flat on its back
// (0, 0, 1). That is gravity, and when the watch is shaken, the throw of the
// shake as well. Returns false, leaving `gravity` alone, if there is no
// sensor. The app reads it while a pattern that uses motion is showing.
//   device: the watch's accelerometer.
//   sim:    upright, turned as far as the window is. The R and L keys turn
//           the window a quarter turn, and STOPWATCH_TURN adds to that (see
//           sim_main.cpp). While S is held, or between the times
//           STOPWATCH_SHAKE gives, it is shaken from side to side.
bool readGravity(fx::Vec3* gravity);

uint32_t millis();

// Microseconds since start, for timing (update 12).
uint32_t micros();

// How long a pattern took to draw one frame, for finding slow screens
// (update 12). device: nothing (the USB log prints frames a second). sim:
// with STOPWATCH_BENCH=<file>, each pattern's first-frame, average and
// slowest times are written to the file when the simulator quits.
void benchFrame(size_t pattern, uint32_t microseconds);
void delay(uint32_t ms);

// Memory and health, for the start-up screen and the log.
//   device: free internal RAM (the fast memory the radios need) and free
//           PSRAM, in KB; why the watch last restarted.
//   sim:    -1 (not measured) and "power on".
int freeInternalKB();
int freePsramKB();
const char* resetReason();

// Kids Puck update 29: a trail of the last things the watch did, to find
// crashes. trail() adds a line (cheap: call it on events, not every frame).
//   device: kept in memory that survives a crash or watchdog restart, so
//           lastTrail() is the trail of the run before this start ("" after
//           a power-on); crashDump() is the crash's task, place and calls
//           from the flash's crash area, read once at start ("" if none).
//   sim:    kept in memory; lastTrail() and crashDump() are "" unless
//           STOPWATCH_CRASH=<text> pretends the last run crashed.
void trail(const char* format, ...);
const char* lastTrail();
const char* trailNow(char* out, size_t size);
const char* crashDump();

// Memory for something big that lives as long as the app (a pattern, the
// App itself), kept out of the scarce internal RAM.
//   device: PSRAM (8 MB), falling back to internal RAM if that fails.
//   sim:    the ordinary heap.
void* allocLarge(size_t size, size_t align);

// Whether to play the welcome when the app starts.
//   device: always.
//   sim:    yes, except while saving screenshots, unless STOPWATCH_WELCOME
//           is set (to record the welcome itself).
bool showWelcome();

// printf-style logging: USB serial on the device, stdout in the simulator.
void logf(const char* format, ...) __attribute__((format(printf, 1, 2)));

// Work that runs alongside the app, as Tumble's physics does while the frame
// before is drawn and sent to the panel. One job at a time: startJob() waits
// for any job still running first. Nothing the job uses may be touched until
// waitForJob() has returned, which it does at once if no job is running.
//   device: on the ESP32-S3's second core, which the app otherwise leaves
//           idle.
//   sim:    at once, inside startJob(), so runs and screenshots come out the
//           same every time.
void startJob(void (*job)(void*), void* context);
void waitForJob();

// Long, low-priority work that may take seconds and must never hold up a
// frame (update 12: making the sounds ahead of time). It runs once and
// shares nothing with the app except what it hands over safely.
//   device: its own low-priority task on the second core.
//   sim:    at once, inside the call.
void runInBackground(void (*work)(void*), void* context);

// ------------------------------------------------------------------ party ---
// Radios and the clock, for the crew, the phone page and the flight tracker.
// None of these has been tried on a real watch yet (December 2026).

// The crew radio: short messages straight to other watches nearby, no network
// needed. It costs power, so it only runs between crewStart() and crewStop().
//   device: ESP-NOW broadcasts on Wi-Fi channel 1 (or the channel of the
//           network joined for flights, while joined).
//   sim:    two pretend crew members, Molly and Justin, wandering near and
//           far. Set STOPWATCH_CREW=off for none.
bool crewStart();
void crewStop();
// This watch's radio address, which tells it apart from the rest of the crew.
void crewId(uint8_t id[6]);
void crewSend(const uint8_t* data, size_t size);
// One message heard since the last call, oldest first: copies up to `size`
// bytes into `data` and returns how many, or 0 if none is waiting.
size_t crewReceive(uint8_t* data, size_t size, uint8_t from[6], int* rssi);
// Update 39, for the Puck log: sends the radio refused and packets dropped
// (the queue was full) since the start, and the channel it is on.
void crewStats(uint32_t* sendErrors, uint32_t* dropped, int* channel);

// The phone page: a Bluetooth link that carries lines of text both ways (see
// fx/command.h). It advertises as `deviceName` from phoneStart() on.
//   device: Bluetooth LE, using the Nordic UART service that terminal apps
//           and the page's Web Bluetooth both know.
//   sim:    no Bluetooth. STOPWATCH_PHONE holds lines, separated by ';',
//           that arrive as if sent from the phone at start.
void phoneStart(const char* deviceName);
// Changes the name it advertises while Bluetooth is on (update 15, from the
// Party Puck's update 50). A phone that already knows the watch may show the
// old name until its own Bluetooth is turned off and on.
void phoneRename(const char* deviceName);
// Turns Bluetooth off until the next phoneStart().
void phoneStop();
// Turns the watch off (update 12): since update 13 the deepest sleep, with
// the screen off, waiting for the top buttons to be let go; holding both
// top buttons together for a second wakes it (the grip case covers the
// power button, which still works as before).
// The simulator just quits.
void powerOff();

bool phoneConnected();
// Text received since the last call: copies up to `size` bytes and returns
// how many.
size_t phoneRead(char* data, size_t size);
// Sends a line of text to the phone.
void phoneWrite(const char* line);

// Wi-Fi, for looking up flights: usually the phone's hotspot. It costs power,
// so it is only on between wifiStart() and wifiStop().
//   sim:    pretends to join any network at once.
void wifiStart(const char* ssid, const char* password);
void wifiStop();
bool wifiConnected();

// One web request at a time, run in the background so the frames keep
// coming. fetchStart() returns false while one is still running or Wi-Fi is
// not connected. The answer stays readable until the next fetchStart().
//   sim:    answers flight look-ups with a pretend flight that lands in Boise
//           about 16 seconds after the first look-up.
enum class FetchState { Idle, Busy, Done, Failed };
bool fetchStart(const char* url);
FetchState fetchState();
const char* fetchResult(size_t* length);

// The time, in seconds since 1970, UTC. Returns false until it is known.
//   device: the watch's clock chip if M5Unified finds it, otherwise only
//           once the phone page has set it, until the watch restarts.
//   sim:    the computer's clock.
bool clockNow(int64_t* utcSeconds);

// The battery's charge, 0 to 100, or -1 if it can't be read; `charging` is
// set while it is plugged in and charging.
//   device: M5Unified's power readings. Not yet checked on this watch, whose
//           power chip M5Unified 0.2.29 may not know.
//   sim:    a pretend battery slowly running down from 80%.
int batteryPercent(bool* charging);
// The battery's voltage in millivolts, or 0 if it can't be read (update 19,
// for the battery test).
//   device: M5Unified's M5.Power.getBatteryVoltage(). Untested on a watch.
//   sim:    a pretend battery falling 2 mV a second from 4100 mV, faster
//           with the crew radio on, so the battery test has something to show.
int batteryMilliVolts();
// Fast charge (update 13, from the Party Puck's update 58): 425 mA in place
// of the normal 185 mA. Party asks for it only while charging, below 80%,
// with Features, Fast charge on.
//   device: the M5PM1 power chip's GPIO3 (CHG_PROG), per M5Stack's StopWatch
//           page: driven low for 425 mA, left floating for 185 mA. A restart
//           puts it back to 185 mA by itself. Untested on a watch.
//   sim:    logged only.
void setFastCharge(bool on);
void clockSet(int64_t utcSeconds);

}  // namespace platform
