#include "fx/kindwords.h"

#include <cctype>

namespace fx {

namespace {

using P = KindPicture;
using K = KindKind;
using W = KindWho;

// Hues: pink for loved, orange for trying, blue for feelings, green for
// kindness, purple for "you are you", gold for things to do, and the
// child's own colour for "my turn".
constexpr float kLoved = 0.95f, kTry = 0.07f, kFeel = 0.58f, kKind = 0.36f, kYou = 0.78f, kDo = 0.13f, kMe = 0.5f;

const KindLine kLines[kKindLineCount] = {
    // You are loved
    {"You are loved|just the way|you are", P::Heart, K::Say, W::Everyone, kLoved},
    {"There is only|one of you in the|whole wide world", P::OneStar, K::Say, W::Everyone, kLoved},
    {"You are loved on|happy days and|grumpy days", P::SunCloud, K::Say, W::Everyone, kLoved},
    {"Your family loves|you all the way to|the moon and back", P::Moon, K::Say, W::Everyone, kLoved},
    {"You are a good|friend to have", P::Friends, K::Say, W::Everyone, kLoved},
    {"You belong here", P::Home, K::Say, W::Everyone, kLoved},
    // You can do hard things
    {"You can do|hard things", P::Mountain, K::Say, W::Everyone, kTry},
    {"Trying is brave", P::Lion, K::Say, W::Everyone, kTry},
    {"Mistakes help|your brain grow", P::Seed, K::Say, W::Everyone, kTry},
    {"I can't do it...|yet!", P::Stairs, K::Say, W::Everyone, kTry},
    {"Little by little,|you get there", P::Snail, K::Say, W::Everyone, kTry},
    {"If it's tricky,|take a breath and|try again", P::Puzzle, K::Say, W::Everyone, kTry},
    {"It's okay to ask for|help. Helpers ask|for help too", P::Hands, K::Say, W::Everyone, kTry},
    {"You are getting|stronger every day", P::Tree, K::Say, W::Everyone, kTry},
    // Your feelings are okay
    {"All your feelings|are okay", P::Faces, K::Say, W::Everyone, kFeel},
    {"Big feelings get|smaller when you|breathe slowly", P::Balloon, K::Say, W::Everyone, kFeel},
    {"It's okay to cry.|Crying helps", P::Rain, K::Say, W::Everyone, kFeel},
    {"You can feel sad|and still be okay", P::Rain, K::Say, W::Everyone, kFeel},
    {"When you're mad, you|can stomp, squeeze,|or take a big breath", P::Stomp, K::Say, W::Everyone, kFeel},
    {"Tell someone how|you feel. They|will listen", P::Talk, K::Say, W::Everyone, kFeel},
    // Be kind
    {"Kind words make|warm hearts", P::WarmHeart, K::Say, W::Everyone, kKind},
    {"You can be kind to|others, and kind|to yourself", P::TwoHearts, K::Say, W::Everyone, kKind},
    {"A smile can make|someone's day", P::Smile, K::Say, W::Everyone, kKind},
    {"Sharing is caring", P::Cookie, K::Say, W::Everyone, kKind},
    {"You can say sorry|and start again", P::Bandage, K::Say, W::Everyone, kKind},
    {"No act of kindness,|no matter how small,|is ever wasted", P::Ripple, K::Say, W::Everyone, kKind},
    // You are you
    {"Your ideas matter", P::Bulb, K::Say, W::Everyone, kYou},
    {"Your voice is|important", P::Voice, K::Say, W::Everyone, kYou},
    {"It's great to|be different", P::Flowers, K::Say, W::Everyone, kYou},
    {"You're curious, and|curious is clever", P::Magnifier, K::Say, W::Everyone, kYou},
    {"You make|people laugh", P::Laugh, K::Say, W::Everyone, kYou},
    {"Your imagination|is a superpower", P::Rainbow, K::Say, W::Everyone, kYou},
    // Do this with me
    {"Take a big breath|in... and out", P::Balloon, K::Do, W::Everyone, kDo},
    {"Give yourself|a big hug", P::Hug, K::Do, W::Everyone, kDo},
    {"Stand like a|superhero, hands|on your hips!", P::Cape, K::Do, W::Everyone, kDo},
    {"Wiggle your|fingers and toes", P::Wiggle, K::Do, W::Everyone, kDo},
    {"Think of something|that makes you smile", P::Think, K::Do, W::Everyone, kDo},
    {"Say thank you to|someone today", P::Gift, K::Do, W::Everyone, kDo},
    // My turn
    {"I am brave", P::Lion, K::MyTurn, W::Everyone, kMe},
    {"I am kind", P::TwoHearts, K::MyTurn, W::Everyone, kMe},
    {"I am loved", P::Heart, K::MyTurn, W::Everyone, kMe},
    {"I can try again", P::Stairs, K::MyTurn, W::Everyone, kMe},
    {"I am a good friend", P::Friends, K::MyTurn, W::Everyone, kMe},
    {"I am me, and|that is great", P::OneStar, K::MyTurn, W::Everyone, kMe},
    // Just for Artemis
    {"Your brain is growing|every time you learn", P::Brain, K::Say, W::Artemis, kYou},
    {"Being kind is cooler|than being cool", P::Cool, K::Say, W::Artemis, kKind},
    {"You don't have to be|perfect to be amazing", P::Rainbow, K::Say, W::Artemis, kTry},
    {"Being yourself is|the best thing|you can be", P::OneStar, K::Say, W::Artemis, kLoved},
    // Just for Bjorn
    {"Big hug!", P::Hug, K::Say, W::Bjorn, kLoved},
    {"You are so brave", P::Lion, K::Say, W::Bjorn, kTry},
    {"You are a|great helper", P::Hands, K::Say, W::Bjorn, kKind},
    {"You make me smile", P::Smile, K::Say, W::Bjorn, kLoved},
    // Update 42: Molly's second recording, in her order.
    {"I love you to the|moon and back", P::Moon, K::Say, W::Everyone, kLoved},
    {"I remember when you|were a twinkle|in my eye", P::OneStar, K::Say, W::Everyone, kLoved},
    {"You are my|sunshine", P::Sunshine, K::Say, W::Everyone, kLoved},
    {"I'm so proud|of you", P::Cape, K::Say, W::Everyone, kTry},
    {"I love how unique|you are", P::Flowers, K::Say, W::Everyone, kYou},
    {"I love everything|about you", P::Heart, K::Say, W::Everyone, kLoved},
    {"Every little flower|had to push its way|through the dirt", P::Seed, K::Say, W::Everyone, kTry},
    {"We are a high|self-esteem family", P::Home, K::Say, W::Everyone, kYou},
    {"You are smart,|you are kind,|you are amazing", P::Bulb, K::Say, W::Everyone, kYou},
    {"Every day, in every|way, you are healthy|and happy", P::Smile, K::Say, W::Everyone, kFeel},
    {"Every day, in every|way, you shine|brighter and brighter", P::Sunshine, K::Say, W::Everyone, kTry},
    {"Every day, in every|way, you are loved|and adored", P::TwoHearts, K::Say, W::Everyone, kLoved},
    {"I am so happy you|are in my life", P::WarmHeart, K::Say, W::Everyone, kLoved},
    {"You inspire me to be|a better person|every day", P::Rainbow, K::Say, W::Everyone, kKind},
    {"You are in the|universe, and the|universe is in you", P::Universe, K::Say, W::Everyone, kYou},
    {"Twinkle, twinkle,|little star, how I|wonder what you are", P::OneStar, K::Say, W::Everyone, kYou},
    {"Trust yourself.|You are wiser|than you think", P::Think, K::Say, W::Everyone, kYou},
    {"Be brave enough to|follow your own heart", P::Lion, K::Say, W::Everyone, kTry},
    {"Worrying about what|others think is a|waste of time", P::Balloon, K::Say, W::Everyone, kFeel},
    {"You are precious", P::Gift, K::Say, W::Everyone, kLoved},
    {"You are from the|land of Tir na nOg", P::Island, K::Say, W::Everyone, kYou},
};

bool sameName(const char* a, const char* b) {
  for (; *a != '\0' && *b != '\0'; ++a, ++b) {
    if (std::tolower(static_cast<unsigned char>(*a)) != std::tolower(static_cast<unsigned char>(*b))) return false;
  }
  return *a == '\0' && *b == '\0';
}

}  // namespace

const KindLine& kindLine(int i) {
  if (i < 0) i = 0;
  if (i >= kKindLineCount) i = kKindLineCount - 1;
  return kLines[i];
}

KindWho kindWhoFor(const char* kidName) {
  if (kidName == nullptr) return W::Everyone;
  while (*kidName == ' ') ++kidName;
  if (sameName(kidName, "Artemis")) return W::Artemis;
  if (sameName(kidName, "Bjorn") || sameName(kidName, "Bjoern")) return W::Bjorn;
  return W::Everyone;
}

bool kindShows(const KindLine& line, KindWho who) {
  return line.who == W::Everyone || who == W::Everyone || line.who == who;
}

uint32_t KindDeck::rand() {
  seed_ ^= seed_ << 13;
  seed_ ^= seed_ >> 17;
  seed_ ^= seed_ << 5;
  return seed_;
}

void KindDeck::shuffle(int avoidFirst) {
  count_ = 0;
  for (int i = 0; i < kKindLineCount; ++i) {
    if (kindShows(kLines[i], who_)) order_[count_++] = i;
  }
  for (int i = count_ - 1; i > 0; --i) {
    const int j = static_cast<int>(rand() % static_cast<uint32_t>(i + 1));
    const int t = order_[i];
    order_[i] = order_[j];
    order_[j] = t;
  }
  if (count_ > 1 && order_[0] == avoidFirst) {
    const int t = order_[0];
    order_[0] = order_[1];
    order_[1] = t;
  }
  pos_ = 0;
}

void KindDeck::start(KindWho who, uint32_t seed) {
  who_ = who;
  seed_ = seed == 0 ? 1 : seed;
  shuffle(-1);
}

int KindDeck::next() {
  if (pos_ + 1 < count_) {
    ++pos_;
  } else {
    shuffle(order_[pos_]);
  }
  return current();
}

int KindDeck::previous() {
  if (pos_ > 0) --pos_;
  return current();
}

}  // namespace fx
