#pragma once

#include <cstddef>
#include <cstdint>

#include "fx/crew.h"

// Pet visits between the two kids' watches (Kids Puck update 8, the owner:
// "when linked and within a distance an interact button to sync... Can one
// disappear from a screen and appear on the other?").
//
// Each watch says what its pet is doing in a small radio message of its own
// (a "pet beacon", sent alongside the crew message, which it leaves alone),
// a few times a second while the pet screen shows or a visit is on. When the
// other kid's watch is close (by signal strength, which is rough) and on its
// pet screen too, a friend bubble shows. Then:
//  - tap the friend bubble: your pet flies off your screen and onto theirs;
//  - or bump or shake both watches at the same moment: the pet whose turn it
//    is goes (the one that has visited less), or, if one is already
//    visiting, it comes home;
//  - tap the empty nest to call yours home; it comes home by itself after
//    a few minutes, or as soon as the two watches lose each other, so a pet
//    can never be stranded on the wrong watch.
// While a guest is over, the host's care (food, water, play, a pat) is sent
// back to the guest's own watch, best-friend hearts grow with each visit,
// and either child can send the other a sticker.
//
// No drawing here: this is the tested part. It never reads a clock; the
// app passes `dt` each frame and the time-ago of anything it hears.
namespace fx {

// What kind of creature, for when each child has their own (0 is Dusty).
constexpr uint8_t kPetKindDusty = 0;
constexpr uint8_t kPetKindPaws = 1;  // Kids Puck update 16: Artemis's cat with crow wings
constexpr uint8_t kPetKindLady = 2;  // Kids Puck update 20: Bjorn's orange house cat
constexpr uint8_t kPetKindTimber = 3;  // Kids Puck update 21: the family's dog Timber
constexpr uint8_t kPetKindWoodies = 4;  // Kids Puck update 22: the family's black cat Woodies
constexpr int kPetCareKinds = 4;  // food, water, play, a pat
constexpr int kPetStickers = 4;   // heart, star, flower, rainbow
// Kids Puck update 17: playing together during a visit, started from either
// watch: a hug, catch, a dance, bubbles.
constexpr int kPetPlays = 4;

struct PetBeacon {
  uint32_t family = 0;                  // crewHash() of the crew code: only the same family pairs
  char owner[kCrewNameLength + 1] = "";
  uint8_t kind = kPetKindDusty;
  uint8_t stage = 0;                    // fx::CritterStage
  uint8_t hue = 0;                      // its colour, 0 to 255 (0 is Dusty's amber)
  bool onPet = false;                   // its pet screen is showing
  bool asleep = false;
  uint32_t visitTo = 0;                 // idHash() of the watch its pet is visiting, 0 if home
  uint16_t visits = 0;                  // visits its pet has made (the latest is this number)
  uint32_t hosting = 0;                 // idHash() of the watch whose pet is here, 0 if none
  uint16_t hostVisit = 0;               // that guest's visit number
  uint8_t care[kPetCareKinds] = {};     // care given to the guest, counting up
  uint16_t bumps = 0;                   // bumps (or shakes) felt
  uint16_t bumpAgeMs = 0xffff;          // how long ago the last one was
  uint16_t gifts = 0;                   // stickers sent
  uint8_t gift = 0;                     // the last one
  uint32_t giftTo = 0;
  uint8_t hearts = 0;                   // best-friend hearts
  // Update 9: doing things together.
  bool dancing = false;                 // its pet is dancing
  uint8_t dancePhase = 0;               // where in its sway, 0 to 255 for 0 to 1
  bool onSheep = false;                 // Sleepy Sheep is showing
  uint16_t sheep = 0;                   // sheep counted
  uint8_t sheepPhase = 0;               // the sheep crossing now, 0 to 255
  uint8_t sheepSettle = 0;              // how far it has settled (dimmed), 0 to 255
  // Update 17 (beacon version 3): games together, counting up, and the last.
  uint16_t plays = 0;
  uint8_t play = 0;
};

constexpr size_t kPetBeaconSize = 2 + 1 + 4 + kCrewNameLength + 1 + 1 + 1 + 1 + 4 + 2 + 4 + 2 + kPetCareKinds + 2 +
                                  2 + 2 + 1 + 4 + 1 + 1 + 2 + 1 + 1 + 2 + 1;
static_assert(kPetBeaconSize <= kCrewPacketMax, "a pet beacon must fit the receive buffers");

// Writes `b` into `out`; returns the bytes written, or 0 if `size` is too small.
size_t encodePet(const PetBeacon& b, uint8_t* out, size_t size);
// Reads a beacon written by encodePet(). False for anything else (a crew
// message, another gadget, a damaged packet).
bool decodePet(const uint8_t* data, size_t size, PetBeacon* b);

class PetLink {
 public:
  // Signal strength, in dBm (smoothed), at which the friend counts as close,
  // and below which it stops counting (so the bubble doesn't flicker).
  static constexpr float kNear = -72.0f;
  static constexpr float kFar = -80.0f;
  static constexpr float kForgetAfter = 4.0f;  // seconds unheard: not here
  static constexpr float kLostAfter = 8.0f;    // seconds unheard during a visit: it ends
  static constexpr float kFly = 1.6f;          // seconds flying off or in
  static constexpr float kAckWait = 6.0f;      // seconds to wait for the friend to take the pet in
  static constexpr float kVisitFor = 180.0f;   // a visit's length
  static constexpr float kHeartAfter = 20.0f;  // a visit at least this long earns a heart
  static constexpr float kBumpWindow = 1.2f;   // two bumps this close together are one
  static constexpr float kBumpRest = 2.0f;     // no new bump for this long after one
  static constexpr float kDancePeriod = 2.856f;  // seconds per sway (Dusty's 2.2 radians a second)

  enum class Mine : uint8_t { Home, Leaving, Away, Returning };
  enum class Guest : uint8_t { None, Arriving, Here, Leaving };

  struct Friend {
    bool known = false;
    uint8_t id[6] = {};
    uint32_t hash = 0;
    PetBeacon last;
    float rssi = -100.0f;
    float sinceHeard = 99.0f;
    bool close = false;
  };

  void reset(const uint8_t myId[6], uint32_t family);

  // This watch's own pet, as the pet screen last drew it, for the beacon.
  struct Me {
    uint8_t stage = 2;  // fx::CritterStage (Moth until the pet screen says)
    uint8_t hue = 0;
    uint8_t kind = kPetKindDusty;  // update 16
    bool asleep = false;
    bool canVisit = true;  // hatched and awake: an egg or a sleeper stays home
    // Update 9. Dancing, and where in its sway (0 to 1), set by the pet
    // screen; Sleepy Sheep's count, the sheep crossing (0 to 1) and how far
    // it has settled (0 to 1), set by Sleepy Sheep. The app clears what isn't
    // showing.
    bool dancing = false;
    float dancePhase = 0.0f;
    bool onSheep = false;
    uint16_t sheep = 0;
    float sheepPhase = 0.0f, sheepSettle = 0.0f;
  } me;

  // Each frame. `onPet`: the pet screen is showing.
  void update(float dt, bool onPet);
  // A beacon heard from another watch.
  void hear(const uint8_t from[6], int rssi, const PetBeacon& b);
  // What to send now: this watch's beacon. `owner`, `stage`, `hue`,
  // `asleep` describe its pet.
  PetBeacon beacon(const char* owner, uint8_t stage, uint8_t hue, bool asleep,
                   uint8_t kind = kPetKindDusty) const;
  // True once when something changed that the friend should hear at once.
  bool sendNow();
  // Whether beacons are wanted: the pet screen shows or a visit is on.
  bool active() const;

  // The friend's watch is close, on its pet screen, in the same family.
  bool friendHere() const;
  const Friend& friendWatch() const { return friend_; }

  // My pet visits the friend. False if it can't now (no friend here, a
  // visit already on, or the friend has another guest). `bumpedIn`: a bump
  // matched, which shows they're together whatever the signal says.
  bool visit(bool bumpedIn = false);
  // Call my pet home (tap the empty nest).
  void callHome();
  // This watch was bumped or shaken hard.
  void bump();
  // Send the friend a sticker, 0 to kPetStickers - 1.
  bool sendSticker(int which);
  // The host cared for the guest: 0 food, 1 water, 2 play, 3 a pat.
  void careForGuest(int kind);
  // Update 17: a visit is on between the two watches: its pet is here, or
  // mine is over there and they have taken it in.
  bool visitOn() const;
  // Start playing together (0 to kPetPlays - 1) on both watches. False if
  // no visit is on.
  bool playTogether(int kind);
  // True once when the friend started a game together, with which.
  bool togetherStarted(int* kind);

  Mine mine() const { return mine_; }
  float mineFor() const { return mineT_; }  // seconds in this state
  bool nobodyHome() const { return nobodyHome_; }  // the last trip found no one to take it in
  Guest guest() const { return guest_; }
  float guestFor() const { return guestT_; }
  const PetBeacon& guestInfo() const { return guestInfo_; }
  uint8_t hearts() const { return hearts_; }
  void setHearts(uint8_t h) { hearts_ = h; }
  // True when hearts changed, to save them.
  bool heartsChanged();

  // One-shot news, each true once: a sticker arrived (which), the friend
  // cared for my pet at their place (what kind), two bumps matched.
  bool stickerArrived(int* which);
  // Goodnight together (update 9): the friend's pet was just put to bed.
  // Only while both watches show their pets.
  bool friendFellAsleep();
  // The sway to dance in step with (update 9): true, with the friend's phase
  // (0 to 1), while both dance close by and the friend leads (lower id).
  bool danceLead(float* phase) const;
  // Sleepy Sheep in step (update 9): true, with the friend's count, sheep
  // phase and settling, while both show it and the friend leads (more
  // sheep counted, or the lower id on a tie). Anywhere in radio range.
  bool sheepLead(uint16_t* sheep, float* phase, float* settle) const;
  bool caredFor(int* kind);
  bool bumped();

 private:
  void setMine(Mine m);
  void setGuest(Guest g);
  void forget();
  void hearBump(const PetBeacon& b);
  void matchBumps();
  void guestLeaves();

  uint8_t me_[6] = {};
  uint32_t myHash_ = 0, family_ = 0;
  bool onPet_ = false;
  Friend friend_;

  Mine mine_ = Mine::Home;
  float mineT_ = 0.0f;
  bool acked_ = false;      // the friend has taken my pet in
  float visitT_ = 0.0f;     // seconds since it set off
  bool nobodyHome_ = false;
  uint16_t visits_ = 0;
  uint32_t visitTo_ = 0;
  uint8_t careSeen_[kPetCareKinds] = {};

  Guest guest_ = Guest::None;
  float guestT_ = 0.0f;
  uint32_t guestHash_ = 0;
  uint16_t guestVisit_ = 0;
  float guestSinceHeard_ = 0.0f;
  float guestStay_ = 0.0f;
  PetBeacon guestInfo_;
  uint8_t care_[kPetCareKinds] = {};

  uint8_t hearts_ = 0;
  bool heartsChanged_ = false;

  float time_ = 0.0f;
  uint16_t bumps_ = 0;
  float bumpAt_ = -99.0f;
  float friendBumpAt_ = -99.0f;
  uint16_t friendBumps_ = 0;
  bool friendBumpsKnown_ = false;
  float matchedAt_ = -99.0f;
  bool bumped_ = false;

  uint16_t gifts_ = 0;
  uint8_t gift_ = 0;
  uint16_t giftsSeen_ = 0;
  bool giftsKnown_ = false;
  uint16_t plays_ = 0;
  uint8_t play_ = 0;
  uint16_t playsSeen_ = 0;
  bool playsKnown_ = false;
  int played_ = -1;
  int arrived_ = -1;
  int cared_ = -1;
  bool fellAsleep_ = false;
  bool sendNow_ = false;
};

}  // namespace fx
