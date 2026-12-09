#pragma once

#include "os/AppKit.h"
#include "patterns/Pattern.h"

namespace gpt {

float eventHueOffset();

class DanceBattlePattern final : public Pattern {
 public:
  const char* name() const override { return "Dance Battle"; }
  bool usesMotion() const override { return true; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  enum class Stage { ReadyOne, One, ReadyTwo, Two, Result };
  void start(Stage stage);

  os::Touches touches_;
  Stage stage_ = Stage::ReadyOne;
  float time_ = 0.f;
  float first_ = 0.f;
  float second_ = 0.f;
};

class PassportPattern final : public Pattern {
 public:
  const char* name() const override { return "Festival Passport"; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  os::Touches touches_;
  int marks_ = 0;
};

class EventPacksPattern final : public Pattern {
 public:
  const char* name() const override { return "Event Packs"; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  os::Touches touches_;
};

}  // namespace gpt
