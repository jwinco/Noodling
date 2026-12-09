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

class GiftBadgesPattern final : public Pattern {
 public:
  const char* name() const override { return "Gift Badges"; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  enum class Page { Case, Choose, Code, Redeem, Result };
  void drawCase(M5Canvas& canvas);
  void drawChoice(M5Canvas& canvas, uint32_t salt);
  void drawCode(M5Canvas& canvas);
  void drawRedeem(M5Canvas& canvas);
  void drawResult(M5Canvas& canvas);

  os::Touches touches_;
  Page page_ = Page::Case;
  int badges_ = 0;
  int gift_ = 0;
  int code_ = 0;
  int digits_ = 0;
};

}  // namespace gpt
