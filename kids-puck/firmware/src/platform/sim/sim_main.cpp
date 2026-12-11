// Desktop simulator entry point (SDL2). Built only by the `sim` environment.
//
// Optional environment variables:
//   STOPWATCH_PATTERN=<n>       start on pattern index n
//   STOPWATCH_SCREEN=brightness start on the brightness screen
//   STOPWATCH_SCREEN=name       start on the screen for typing a name
//   STOPWATCH_SCREEN=home       start on the Totem OS home menu (or menu)
//   STOPWATCH_SCREEN=settings   start on Settings
//   STOPWATCH_SCREEN=category   start on the menu of the pattern's category
//   STOPWATCH_PRESS=<list>      scripted presses, e.g. "1:B,2:HB,3:T233/300"
//                               (seconds:B|A|HB|HA|T<x>/<y>)
//   STOPWATCH_TYPE=<text>       with SCREEN=name: text already typed there
//   STOPWATCH_NAME=<text>       the name the Name patterns show. It is saved
//                               like one typed in, except with STOPWATCH_SHOT.
//   STOPWATCH_SHOT=<file.bmp>  save one frame as a BMP, then exit
//   STOPWATCH_SHOT_FRAME=<n>   which frame to save (default 90)
//   STOPWATCH_SHOT_COUNT=<n>   with SHOT: save n frames in a row from
//                              SHOT_FRAME, for an animation. SHOT is then a
//                              printf pattern such as frames/f%04d.bmp.
//   STOPWATCH_SHOT_EVERY=<n>   with SHOT_COUNT: keep only every nth frame,
//                              for a time-lapse (default 1).
//   STOPWATCH_TURN=<degrees>   how far clockwise the watch is held turned, for
//                              patterns that use motion. The picture stays
//                              as it is on the watch's screen, so what falls
//                              falls toward another edge. The R and L keys
//                              turn the window itself a quarter turn.
//   STOPWATCH_SWAY=<degrees>   rock the watch from side to side that far,
//                              every three seconds, as when waving a lighter.
//   STOPWATCH_SHAKE=<from>-<to> shake the watch from <from> to <to> seconds
//                              after the start, for patterns that use motion,
//                              as holding the S key does. At about 60 frames
//                              a second, 2-3 shakes it from frame 120 to 180.
//   STOPWATCH_TILT=<x>,<y>     have the watch lie flat on its back, for
//                              patterns that use motion, tilted so that
//                              things are pulled x g toward the right of its
//                              screen and y g toward the bottom: 0,0 is
//                              level, 0.1,0 tilted about 6 degrees to the
//                              right. Space lays it flat or stands it up, and
//                              T, F, G and H tilt it while it is flat.
//   STOPWATCH_MIC=real|demo    what patterns that use sound hear: the
//                              computer's microphone, or a built-in drum loop.
//                              Default: real, or demo when saving a frame.
#include <M5GFX.h>

#include <cxxabi.h>

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <typeinfo>
#include <vector>

#include "app/App.h"
#include "patterns/registry.h"
#include "platform/Platform.h"
#include "platform/sim/sim_caption.h"
#include "platform/sim/sim_keys.h"

void setup();
void loop();

namespace {

long envLong(const char* name, long fallback) {
  const char* value = std::getenv(name);
  return (value != nullptr && *value != '\0') ? std::strtol(value, nullptr, 10) : fallback;
}

void put16(std::FILE* f, uint16_t v) {
  std::fputc(v & 0xFF, f);
  std::fputc(v >> 8, f);
}

void put32(std::FILE* f, uint32_t v) {
  put16(f, v & 0xFFFF);
  put16(f, v >> 16);
}

// Writes the canvas as an uncompressed 24-bit BMP.
bool saveBmp(M5Canvas& canvas, const char* path) {
  const int w = canvas.width();
  const int h = canvas.height();
  const uint32_t rowBytes = (static_cast<uint32_t>(w) * 3 + 3) & ~3u;
  const uint32_t dataBytes = rowBytes * static_cast<uint32_t>(h);

  std::FILE* f = std::fopen(path, "wb");
  if (f == nullptr) return false;

  std::fputc('B', f);
  std::fputc('M', f);
  put32(f, 54 + dataBytes);
  put32(f, 0);
  put32(f, 54);
  put32(f, 40);
  put32(f, static_cast<uint32_t>(w));
  put32(f, static_cast<uint32_t>(h));
  put16(f, 1);
  put16(f, 24);
  put32(f, 0);
  put32(f, dataBytes);
  put32(f, 2835);
  put32(f, 2835);
  put32(f, 0);
  put32(f, 0);

  std::vector<uint8_t> row(rowBytes, 0);
  for (int y = h - 1; y >= 0; --y) {  // BMP rows run bottom to top
    for (int x = 0; x < w; ++x) {
      const uint16_t c = canvas.readPixel(x, y);  // RGB565
      const uint8_t r5 = (c >> 11) & 0x1F, g6 = (c >> 5) & 0x3F, b5 = c & 0x1F;
      row[x * 3 + 0] = static_cast<uint8_t>((b5 << 3) | (b5 >> 2));
      row[x * 3 + 1] = static_cast<uint8_t>((g6 << 2) | (g6 >> 4));
      row[x * 3 + 2] = static_cast<uint8_t>((r5 << 3) | (r5 >> 2));
    }
    std::fwrite(row.data(), 1, row.size(), f);
  }
  return std::fclose(f) == 0;
}

// The file a pattern is written in, from its class: OrchidPattern is in
// OrchidPattern.cpp. The simulator is built with RTTI (the watch is not), so
// this needs no list kept by hand.
std::string patternFile(const Pattern& pattern) {
  const char* mangled = typeid(pattern).name();
  int status = 0;
  char* plain = abi::__cxa_demangle(mangled, nullptr, nullptr, &status);
  std::string name = (status == 0 && plain != nullptr) ? plain : mangled;
  std::free(plain);
  return name + ".cpp";
}

// After a new pattern is chosen, shows its number, name and file for a few
// seconds.
void captionNewPattern() {
  static size_t shown = static_cast<size_t>(-1);
  const size_t index = app().patternIndex();
  if (index == shown) return;
  shown = index;
  const auto& patterns = allPatterns();
  if (index >= patterns.size()) return;
  char title[96];
  std::snprintf(title, sizeof(title), "%u   %s", static_cast<unsigned>(index), patterns[index]->name());
  sim::showCaption(title, patternFile(*patterns[index]).c_str(), platform::millis() + 3000);
}

int runApp(bool* running) {
  setup();

  const long startPattern = envLong("STOPWATCH_PATTERN", -1);
  if (startPattern >= 0) app().selectPattern(static_cast<size_t>(startPattern));

  const char* name = std::getenv("STOPWATCH_NAME");
  if (name != nullptr) app().setName(name);

  const char* startScreen = std::getenv("STOPWATCH_SCREEN");
  if (startScreen != nullptr && std::strcmp(startScreen, "brightness") == 0) app().showBrightness();
  if (startScreen != nullptr && (std::strcmp(startScreen, "home") == 0 || std::strcmp(startScreen, "menu") == 0)) {
    app().showHome();
  }
  if (startScreen != nullptr && std::strcmp(startScreen, "settings") == 0) app().showSettings();
  if (startScreen != nullptr && std::strcmp(startScreen, "category") == 0) app().showCategory();
  if (startScreen != nullptr && std::strcmp(startScreen, "name") == 0) {
    app().showNameEditor(std::getenv("STOPWATCH_TYPE"));
  }

  const char* shotPath = std::getenv("STOPWATCH_SHOT");
  const long shotFrame = envLong("STOPWATCH_SHOT_FRAME", 90);

  // STOPWATCH_SHOT_COUNT=<n>: save n frames in a row; STOPWATCH_SHOT must
  // then hold a printf pattern such as frames/f%03d.bmp.
  const long shotCount = envLong("STOPWATCH_SHOT_COUNT", 0);
  long shotEvery = envLong("STOPWATCH_SHOT_EVERY", 1);
  if (shotEvery < 1) shotEvery = 1;

  while (*running) {
    if (shotPath == nullptr) captionNewPattern();
    loop();
    if (shotPath != nullptr && shotCount > 0 &&
        static_cast<long>(app().frameCount()) >= shotFrame) {
      const long since = static_cast<long>(app().frameCount()) - shotFrame;
      if (since % shotEvery != 0) continue;
      const long i = since / shotEvery;
      char path[512];
      std::snprintf(path, sizeof(path), shotPath, static_cast<int>(i));
      if (!saveBmp(app().canvas(), path)) std::_Exit(1);
      // STOPWATCH_SHOT_TIMES=<file>: when each frame was saved, in
      // milliseconds, for putting sound to the frames (Kids Puck).
      if (const char* times = std::getenv("STOPWATCH_SHOT_TIMES")) {
        if (FILE* f = std::fopen(times, i == 0 ? "w" : "a")) {
          std::fprintf(f, "%u\n", static_cast<unsigned>(platform::millis()));
          std::fclose(f);
        }
      }
      if (i + 1 >= shotCount) std::exit(0);  // exit, not _Exit, so the sound file is written
      continue;
    }
    if (shotPath != nullptr && static_cast<long>(app().frameCount()) >= shotFrame) {
      const bool ok = saveBmp(app().canvas(), shotPath);
      std::printf("%s %s\n", ok ? "saved" : "FAILED to save", shotPath);
      std::fflush(stdout);
      std::_Exit(ok ? 0 : 1);
    }
  }
  return 0;
}

}  // namespace

int main(int, char**) {
  // Held, S shakes the watch (platform_sim.cpp). Space lays it flat, and
  // T, F, G and H tilt it while it is. They are mapped before the window
  // opens, since the window's own thread reads the mapping.
  lgfx::Panel_sdl::addKeyCodeMapping(SDLK_s, sim::kPinShake);
  lgfx::Panel_sdl::addKeyCodeMapping(SDLK_SPACE, sim::kPinFlat);
  lgfx::Panel_sdl::addKeyCodeMapping(SDLK_t, sim::kPinTiltUp);
  lgfx::Panel_sdl::addKeyCodeMapping(SDLK_f, sim::kPinTiltLeft);
  lgfx::Panel_sdl::addKeyCodeMapping(SDLK_g, sim::kPinTiltDown);
  lgfx::Panel_sdl::addKeyCodeMapping(SDLK_h, sim::kPinTiltRight);

  // The second argument is the step interval used when paused in a debugger.
  return lgfx::Panel_sdl::main(runApp, 128);
}
