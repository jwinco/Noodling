#pragma once

#include "patterns/Pattern.h"

namespace gpt {

// A visual rendition of an existing show. The baseline and rendition share
// the same state since the watch only runs one pattern at a time. The mode
// changes only frame drawing; registration remains a separate local ID.
class GalleryVariant final : public Pattern {
 public:
  GalleryVariant(Pattern& original, const char* title) : original_(original), title_(title) {}

  const char* name() const override { return title_; }
  bool usesAudio() const override { return original_.usesAudio(); }
  bool usesMotion() const override { return original_.usesMotion(); }
  bool usesCrew() const override { return original_.usesCrew(); }

  void begin(int width, int height) override { original_.begin(width, height); }

  void render(M5Canvas& canvas, const FrameInfo& frame) override {
    FrameInfo styled = frame;
    styled.galleryVariant = true;
    original_.render(canvas, styled);
  }

 private:
  Pattern& original_;
  const char* title_;
};

}  // namespace gpt
