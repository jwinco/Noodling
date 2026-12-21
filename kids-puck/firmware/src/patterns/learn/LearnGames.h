#pragma once

#include <cstdint>

#include "fx/learn.h"
#include "os/AppKit.h"
#include "patterns/Pattern.h"

// The Kids Puck's learning games (update 4), for Bjorn (4) and Artemis (7),
// all played by tapping big buttons, with a cheer for a right answer and a
// gentle "uh oh" for a wrong one (try again; nothing is lost). Each has
// levels, shown as dots along the top: tap a dot to choose one. Five right
// in a row goes up a level. The level is saved for each game.
//
// They are not beat-reactive, like the Clock: the microphone stays off so
// the speaker can cheer.

// A base for the games with three answers: the level dots, the streak of
// stars, the cheer and the try-again.
class QuizGame : public Pattern {
 public:
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 protected:
  virtual int levels() const = 0;
  virtual const char* levelKey() const = 0;
  virtual void newQuestion() = 0;
  // The question, drawn above the answers.
  virtual void drawQuestion(M5Canvas& c, float cx, float cy, float R) = 0;
  // Answer i's label, and which is right.
  virtual void answerLabel(int i, char* out, size_t size) const = 0;
  virtual int rightAnswer() const = 0;
  // Where the answers go: true for a row of three pills (words), false for
  // three big round buttons (numbers).
  virtual bool wideAnswers() const { return true; }

  int level_ = 1;
  uint32_t seed_ = 1;
  float time_ = 0.0f;

 private:
  void answerAt(int i, float cx, float cy, float R, float* x, float* y, float* w, float* h) const;
  os::Touches touches_;
  int streak_ = 0;          // right in a row
  bool wrong_[3] = {};      // tried and wrong this question
  float shake_[3] = {};     // seconds left of a wrong answer shaking
  float cheer_ = 0.0f;      // seconds left of cheering a right answer
  float levelUp_ = 0.0f;    // seconds left of the level-up sparkles
};

// Picture Words (94): a picture and three words; tap its word.
class WordsPattern : public QuizGame {
 public:
  const char* name() const override { return "Picture Words"; }

 protected:
  int levels() const override { return fx::kWordLevels; }
  const char* levelKey() const override { return "lvWords"; }
  void newQuestion() override;
  void drawQuestion(M5Canvas& c, float cx, float cy, float R) override;
  void answerLabel(int i, char* out, size_t size) const override;
  int rightAnswer() const override { return q_.right; }

 private:
  fx::WordQuestion q_;
};

// Numbers (95): count the things, add them, or take some away; tap the
// number.
class NumbersPattern : public QuizGame {
 public:
  const char* name() const override { return "Numbers"; }

 protected:
  int levels() const override { return fx::kNumberLevels; }
  const char* levelKey() const override { return "lvNums"; }
  void newQuestion() override;
  void drawQuestion(M5Canvas& c, float cx, float cy, float R) override;
  void answerLabel(int i, char* out, size_t size) const override;
  int rightAnswer() const override { return q_.right; }
  bool wideAnswers() const override { return false; }

 private:
  fx::NumberQuestion q_;
  fx::Picture thing_ = fx::Picture::Apple;
};

// Copy Me (96): four coloured pads light up with their own notes; copy the
// tune back. It grows a note each round.
class CopyMePattern : public Pattern {
 public:
  const char* name() const override { return "Copy Me"; }
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  static constexpr int kMax = 32;
  void play(int pad);
  void padAt(int i, float cx, float cy, float R, float* x, float* y) const;
  os::Touches touches_;
  uint8_t tune_[kMax] = {};
  int length_ = 0;      // notes in the tune this round
  int at_ = 0;          // which note is being shown or copied
  bool played_ = false;  // the note at_ has sounded (update 12: never skipped on a slow frame)
  float quiet_ = 0.0f;  // seconds before taps count after the tune ends
  int best_ = 0;
  enum class State : uint8_t { Ready, Showing, Copying, Right, Wrong } state_ = State::Ready;
  float t_ = 0.0f;      // seconds in this state (or this note)
  float lit_[4] = {};   // seconds left of each pad lighting up
  uint32_t seed_ = 1;
  float time_ = 0.0f;
};

// The rest screen (93): shown when the parental controls say it's time to
// rest (play time used up, quiet hours, or locked from the phone). A tap
// opens the home screen, where only what's allowed opens.
class RestPattern : public Pattern {
 public:
  const char* name() const override { return "Resting"; }
  uint32_t calmFrameMs() const override { return 50; }  // update 19
  void begin(int width, int height) override;
  void render(M5Canvas& canvas, const FrameInfo& frame) override;

 private:
  float time_ = 0.0f;
};
