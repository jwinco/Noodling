#include "fx/touchfix.h"

#include <cmath>
#include <cstdio>
#include <cstdlib>

namespace fx {

namespace {

// got -> want along one axis: want = s * got + o.
bool fitAxis(const float* got, const float* want, int n, float* s, float* o) {
  float mg = 0.0f, mw = 0.0f;
  for (int i = 0; i < n; ++i) mg += got[i], mw += want[i];
  mg /= n, mw /= n;
  float sgg = 0.0f, sgw = 0.0f;
  for (int i = 0; i < n; ++i) {
    sgg += (got[i] - mg) * (got[i] - mg);
    sgw += (got[i] - mg) * (want[i] - mw);
  }
  if (sgg < 1.0f) return false;  // no spread: nothing to fit
  *s = sgw / sgg;
  *o = mw - *s * mg;
  return true;
}

int clampTo(float v, int size) {
  const int i = static_cast<int>(std::lround(v));
  return i < 0 ? 0 : (i > size - 1 ? size - 1 : i);
}

}  // namespace

bool touchCalFit(const float* gotX, const float* gotY, const float* wantX, const float* wantY, int n, int size,
                 float maxShift, TouchCal* out) {
  if (n < 3) return false;
  TouchCal c;
  if (!fitAxis(gotX, wantX, n, &c.sx, &c.ox) || !fitAxis(gotY, wantY, n, &c.sy, &c.oy)) return false;
  const float lo = 0.75f, hi = 1.34f;
  if (c.sx < lo || c.sx > hi || c.sy < lo || c.sy > hi) return false;
  // Look at the shift over the whole screen: corners and middle.
  const float pts[5] = {0.0f, size * 0.25f, size * 0.5f, size * 0.75f, static_cast<float>(size - 1)};
  for (float px : pts) {
    for (float py : pts) {
      if (touchCalShift(c, px, py) > maxShift) return false;
    }
  }
  *out = c;
  return true;
}

void touchCalApply(const TouchCal& cal, int size, int* x, int* y) {
  *x = clampTo(cal.sx * *x + cal.ox, size);
  *y = clampTo(cal.sy * *y + cal.oy, size);
}

TouchCal touchCalThen(const TouchCal& a, const TouchCal& b) {
  TouchCal c;
  c.sx = b.sx * a.sx, c.ox = b.sx * a.ox + b.ox;
  c.sy = b.sy * a.sy, c.oy = b.sy * a.oy + b.oy;
  return c;
}

float touchCalShift(const TouchCal& cal, float x, float y) {
  return std::hypot(cal.sx * x + cal.ox - x, cal.sy * y + cal.oy - y);
}

void touchCalEncode(const TouchCal& cal, char* out, size_t size) {
  std::snprintf(out, size, "t1,%.4f,%.2f,%.4f,%.2f", cal.sx, cal.ox, cal.sy, cal.oy);
}

bool touchCalDecode(const char* text, TouchCal* cal) {
  if (text == nullptr) return false;
  TouchCal c;
  if (std::sscanf(text, "t1,%f,%f,%f,%f", &c.sx, &c.ox, &c.sy, &c.oy) != 4) return false;
  if (!(c.sx > 0.5f && c.sx < 2.0f && c.sy > 0.5f && c.sy < 2.0f)) return false;
  if (!(std::fabs(c.ox) < 300.0f && std::fabs(c.oy) < 300.0f)) return false;
  *cal = c;
  return true;
}

void TouchSmoother::update(float dt, bool down, int x, int y) {
  if (down) {
    goneFor_ = 0.0f;
    if (!down_) {
      // A new press: it lands here.
      down_ = true;
      moving_ = false;
      landX_ = x_ = x;
      landY_ = y_ = y;
      return;
    }
    if (!moving_ && std::abs(x - landX_) + std::abs(y - landY_) > config_.stay) moving_ = true;
    if (moving_) x_ = x, y_ = y;
    return;
  }
  if (!down_) return;
  // Gone: give it a moment to come back before calling the press over.
  goneFor_ += dt;
  if (goneFor_ >= config_.bridge) {
    down_ = false;
    goneFor_ = 0.0f;
  }
}

}  // namespace fx
