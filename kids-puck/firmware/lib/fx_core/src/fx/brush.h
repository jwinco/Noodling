#pragma once

#include <cstdint>

// Brush Teeth's two minutes (Kids Puck, update 11): four corners of the mouth,
// thirty seconds each, and whether the child is brushing (the watch is moving
// on the brushing arm). Pure timing, so it is tested on the computer;
// BrushTeethPattern draws it.
namespace fx {

constexpr int kBrushZones = 4;           // top left, top right, bottom right, bottom left
// Update 26 (the owner: "takes too long and too many taps"): a minute in
// all, 15 s a corner (was 30).
constexpr float kBrushZoneSeconds = 15.0f;
constexpr float kBrushMoving = 0.12f;    // a ShakeMeter reading above this is brushing

enum class BrushEvent : uint8_t { None, NextZone, Done };

class BrushTimer {
 public:
  // Waiting for a tap to start.
  void reset();
  void start();
  // Advances by dt seconds; `shake` is a ShakeMeter reading. Nothing moves
  // before start() or after Done.
  BrushEvent update(float dt, float shake);

  bool started() const { return started_; }
  bool done() const { return done_; }
  int zone() const { return zone_; }
  // 0 to 1 through the current zone, and through all two minutes.
  float zoneProgress() const;
  float progress() const;
  // How shiny each zone is: 0 not started, 1 done.
  float clean(int z) const;
  // 0 to 1: how busily it is being brushed, smoothed (for foam and bubbles).
  float scrub() const { return scrub_; }
  // Seconds since the watch last moved like brushing (for a "brush!" nudge).
  float still() const { return still_; }

 private:
  bool started_ = false;
  bool done_ = false;
  int zone_ = 0;
  float zoneT_ = 0.0f;
  float scrub_ = 0.0f;
  float still_ = 0.0f;
};

}  // namespace fx
