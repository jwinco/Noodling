#pragma once

#include <cstddef>
#include <cstdint>

// Kids Puck update 34: Kind Words (the owner: "a section that is
// inspirational, like confidence and self love building"). Kind, true
// things about who the children are and how they try, each with its own
// picture and the owner's own voice saying it. No scores, streaks or "come
// back tomorrow" (the no-guilt rule): it is just there when they want it.
//
// The lines are in the order the owner recorded them; line i is voice clip
// i (src/patterns/kind/KindVoice.cpp, made by tools/voice_to_header.py from
// kids-puck/voice/kind-words/). The words are as the owner said them.
namespace fx {

enum class KindKind : uint8_t {
  Say,     // a kind word
  Do,      // a little thing to do together (the picture shows how)
  MyTurn,  // "I am ...": the child says it, then taps the star
};

enum class KindWho : uint8_t { Everyone, Artemis, Bjorn };

// Which picture goes with a line (drawn by src/patterns/kind/KindPictures).
enum class KindPicture : uint8_t {
  Heart, OneStar, SunCloud, Moon, Friends, Home, Mountain, Lion, Seed, Stairs,
  Snail, Puzzle, Hands, Tree, Faces, Balloon, Rain, Stomp, Talk, WarmHeart,
  TwoHearts, Smile, Cookie, Bandage, Ripple, Bulb, Voice, Flowers, Magnifier,
  Laugh, Rainbow, Hug, Cape, Wiggle, Think, Gift, Cool, Brain,
  Sunshine, Universe, Island,  // update 42
  kCount
};

struct KindLine {
  const char* text;  // '|' marks where the line breaks on the screen
  KindPicture picture;
  KindKind kind;
  KindWho who;
  float hue;         // the card's colour
};

constexpr int kKindLineCount = 73;  // update 42: 21 more in Molly's voice
const KindLine& kindLine(int i);

// Whose puck this is, from the child's name on the phone page: Artemis or
// Bjorn get their own lines as well as everyone's; any other name, or none,
// gets every line.
KindWho kindWhoFor(const char* kidName);
bool kindShows(const KindLine& line, KindWho who);

// The order the cards come in: every line this child sees, shuffled, each
// once before any comes again, and never the same one twice running across
// a reshuffle.
class KindDeck {
 public:
  void start(KindWho who, uint32_t seed);
  int current() const { return order_[pos_]; }
  int next();      // moves on and returns the new card
  int previous();  // back one (stays on the first)
  int size() const { return count_; }

 private:
  void shuffle(int avoidFirst);
  uint32_t rand();

  int order_[kKindLineCount] = {};
  int count_ = 0;
  int pos_ = 0;
  KindWho who_ = KindWho::Everyone;
  uint32_t seed_ = 1;
};

}  // namespace fx
