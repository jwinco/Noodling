#pragma once

// Fast stand-ins for M5GFX's smoothed (anti-aliased) shapes.
//
// On the watch, fillSmoothCircle and especially drawWideLine are slow:
// drawWideLine tests every pixel of the box around the line and blends each
// edge pixel with what is already drawn, so one long diagonal can cost tens
// of thousands of pixel tests. Justin's light shows, which run smoothly, use
// only plain shapes (fillCircle, fillRect). These draw the same shapes with
// plain, hard edges; at about 380 pixels per inch the difference is hard to
// see, and frames come out several times faster.
//
// Use these in new patterns instead of fillSmoothCircle, drawWideLine and
// drawWedgeLine (update 31).
#include <M5GFX.h>

#include <cmath>

namespace fastdraw {

inline int px(float v) { return static_cast<int>(std::lround(v)); }

// fillSmoothCircle(x, y, r, colour)
template <typename Canvas, typename Colour>
inline void circle(Canvas& c, float x, float y, float r, Colour colour) {
  if (r < 0.5f) {
    c.drawPixel(px(x), px(y), colour);
    return;
  }
  c.fillCircle(px(x), px(y), px(r), colour);
}

// drawWedgeLine(x0, y0, x1, y1, r0, r1, colour): a line whose half-width goes
// from r0 to r1, with round ends.
template <typename Canvas, typename Colour>
inline void wedgeLine(Canvas& c, float x0, float y0, float x1, float y1, float r0, float r1, Colour colour) {
  const float dx = x1 - x0;
  const float dy = y1 - y0;
  const float length = std::sqrt(dx * dx + dy * dy);
  if (r0 < 0.75f && r1 < 0.75f) {
    c.drawLine(px(x0), px(y0), px(x1), px(y1), colour);
    return;
  }
  if (length > 0.5f) {
    const float nx = -dy / length;
    const float ny = dx / length;
    const int ax = px(x0 + nx * r0), ay = px(y0 + ny * r0);
    const int bx = px(x0 - nx * r0), by = px(y0 - ny * r0);
    const int cx = px(x1 + nx * r1), cy = px(y1 + ny * r1);
    const int ex = px(x1 - nx * r1), ey = px(y1 - ny * r1);
    c.fillTriangle(ax, ay, bx, by, cx, cy, colour);
    c.fillTriangle(bx, by, ex, ey, cx, cy, colour);
  }
  // Round ends, as M5GFX draws them; small ones are not worth the cost.
  if (r0 >= 1.5f) c.fillCircle(px(x0), px(y0), px(r0), colour);
  if (r1 >= 1.5f) c.fillCircle(px(x1), px(y1), px(r1), colour);
}

// drawWideLine(x0, y0, x1, y1, width, colour)
template <typename Canvas, typename Colour>
inline void wideLine(Canvas& c, float x0, float y0, float x1, float y1, float width, Colour colour) {
  if (width <= 1.25f) {
    c.drawLine(px(x0), px(y0), px(x1), px(y1), colour);
    return;
  }
  if (width < 2.25f) {
    // Two pixels wide: the line and its neighbour across it.
    const bool steep = std::fabs(y1 - y0) > std::fabs(x1 - x0);
    c.drawLine(px(x0), px(y0), px(x1), px(y1), colour);
    c.drawLine(px(x0) + (steep ? 1 : 0), px(y0) + (steep ? 0 : 1), px(x1) + (steep ? 1 : 0), px(y1) + (steep ? 0 : 1),
               colour);
    return;
  }
  wedgeLine(c, x0, y0, x1, y1, width * 0.5f, width * 0.5f, colour);
}

}  // namespace fastdraw
