// The New Year pictures: ChatGPT's pictures, brought to life. Copied from the
// Party Puck's update 72 for the Kids Puck's update 44, with the toast (two
// champagne glasses, still and animated) left out: those two return false.
// The owner: "multiple images for an animated gif ... each gif frame can have
// a bit of living art added to it". The pictures are JPEGs in flash
// (NewYearArt.h, made by m5-stopwatch/art/new-year/make-art.py), opened into
// PSRAM the first time they're needed and kept:
//   - the cork pop, as parts the Puck moves itself: the bottle, the cork,
//     the foam (its tip on the mouth) and the spray,
//   - three looping animations of 16 frames (fireworks, a toast, confetti),
//     shown doubled, a little brighter on the beat, stepping faster with it,
//   - eight still pictures, with glints that twinkle on the beat.
// If PSRAM can't be had, load() says no and the drawings of update 21 show.
#pragma once

#include <M5GFX.h>

namespace nyscene {

enum Still { kToast, kBall, kConfetti, kClock, kFireworks, kBalloons, kCork, kPotato };
enum Grid { kGridFireworks, kGridToast, kGridConfetti };

// Opens the cork parts. False if there's no room.
bool load();

// The bottle with its cork in. `shake` 0 to 1 trembles it, `lift` 0 to 1
// eases the cork up out of the neck.
void drawBottle(M5Canvas& c, float t, float shake, float lift);

// `t` seconds after the pop: the cork flies off spinning, foam bursts from
// the mouth, spray flies out and falls, and after `leave` seconds the
// bottle sinks away.
void drawPop(M5Canvas& c, float t, float pulse, float leave);

// A looping animation, `t` seconds in, a little brighter on the beat.
bool drawGrid(M5Canvas& c, Grid g, float t, float pulse);

// A still picture, its glints twinkling on the beat. `gain` below 1 dims it
// (the countdown shows the clock dimmed behind the time).
bool drawStill(M5Canvas& c, Still s, float t, float pulse, float gain = 1.0f);

// Gold sparkles drifting up, more on the beat.
void sparkles(M5Canvas& c, float t, float pulse, float amount);

}  // namespace nyscene
