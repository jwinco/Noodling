#ifndef TOTEM_VISUALIZERS_ONLY

#include "patterns/gpt/Artwork.h"

#include <array>

#include "fx/color.h"

namespace gpt::art {

#include "ArtworkData.inc"

void draw(M5Canvas& canvas, const Texture& texture, V2 center, V2 size,
          float rotation, uint16_t tint, float tintAmount) {
  if (size.x <= 0.f || size.y <= 0.f) return;
  const float cs = std::cos(rotation), sn = std::sin(rotation);
  const float rx = .5f * (std::abs(cs * size.x) + std::abs(sn * size.y));
  const float ry = .5f * (std::abs(sn * size.x) + std::abs(cs * size.y));
  const int left = std::max(0, static_cast<int>(std::floor(center.x - rx)));
  const int top = std::max(0, static_cast<int>(std::floor(center.y - ry)));
  const int right = std::min(static_cast<int>(canvas.width()), static_cast<int>(std::ceil(center.x + rx)));
  const int bottom = std::min(static_cast<int>(canvas.height()), static_cast<int>(std::ceil(center.y + ry)));
  if (right <= left || bottom <= top) return;

  std::array<uint16_t, 256> adjusted;
  const uint16_t* palette = texture.palette;
  if (tintAmount > 0.f) {
    adjusted[0] = 0;
    const lgfx::rgb565_t tintColor{tint};
    const fx::Rgb tintRgb{tintColor.R8(), tintColor.G8(), tintColor.B8()};
    for (size_t i = 1; i < adjusted.size(); ++i) {
      const lgfx::rgb565_t source{palette[i]};
      adjusted[i] = fx::rgb565(fx::mix({source.R8(), source.G8(), source.B8()}, tintRgb, tintAmount));
    }
    palette = adjusted.data();
  }

  // Inverse affine coordinates advance by fixed-point increments across
  // each scanline. A short buffer is reused for every row, including when
  // the canvas is wider than the watch.
  constexpr int kChunk = 256;
  constexpr int kShift = 12;
  constexpr float kFixed = static_cast<float>(1 << kShift);
  const float sx = texture.width / size.x, sy = texture.height / size.y;
  const int stepU = static_cast<int>(cs * sx * kFixed);
  const int stepV = static_cast<int>(-sn * sy * kFixed);
  lgfx::rgb565_t pixels[kChunk];
  const float dx = left + .5f - center.x;
  for (int y = top; y < bottom; ++y) {
    const float dy = y + .5f - center.y;
    int u = static_cast<int>(((cs * dx + sn * dy) * sx + .5f * texture.width) * kFixed);
    int v = static_cast<int>(((-sn * dx + cs * dy) * sy + .5f * texture.height) * kFixed);
    for (int x = left; x < right; x += kChunk) {
      const int count = std::min(kChunk, right - x);
      for (int i = 0; i < count; ++i, u += stepU, v += stepV) {
        const int column = u >> kShift, row = v >> kShift;
        const bool inside = static_cast<unsigned>(column) < static_cast<unsigned>(texture.width) &&
                            static_cast<unsigned>(row) < static_cast<unsigned>(texture.height);
        pixels[i] = inside ? palette[texture.indices[row * texture.width + column]] : 0;
      }
      canvas.pushImage(x, y, count, 1, pixels, lgfx::rgb565_t{0});
    }
  }
}

}  // namespace gpt::art

#endif
