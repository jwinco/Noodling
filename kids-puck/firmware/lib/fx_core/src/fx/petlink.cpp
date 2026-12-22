#include "fx/petlink.h"

#include <cmath>
#include <cstring>

namespace fx {

namespace {

// Not the crew message's 'T','O': decodeCrew() and decodePet() each turn the
// other's packets away.
constexpr uint8_t kMagic0 = 'K';
constexpr uint8_t kMagic1 = 'P';
constexpr uint8_t kVersion = 3;  // 2: update 9's dancing and sheep; 3: update 17's games together

void put16(uint8_t*& p, uint16_t v) {
  *p++ = static_cast<uint8_t>(v);
  *p++ = static_cast<uint8_t>(v >> 8);
}
void put32(uint8_t*& p, uint32_t v) {
  put16(p, static_cast<uint16_t>(v));
  put16(p, static_cast<uint16_t>(v >> 16));
}
uint16_t get16(const uint8_t*& p) {
  const uint16_t v = static_cast<uint16_t>(p[0] | (p[1] << 8));
  p += 2;
  return v;
}
uint32_t get32(const uint8_t*& p) {
  const uint32_t lo = get16(p);
  return lo | (static_cast<uint32_t>(get16(p)) << 16);
}

}  // namespace

size_t encodePet(const PetBeacon& b, uint8_t* out, size_t size) {
  if (size < kPetBeaconSize) return 0;
  uint8_t* p = out;
  *p++ = kMagic0;
  *p++ = kMagic1;
  *p++ = kVersion;
  put32(p, b.family);
  for (size_t i = 0; i < kCrewNameLength; ++i) *p++ = static_cast<uint8_t>(b.owner[i]);
  *p++ = b.kind;
  *p++ = b.stage;
  *p++ = b.hue;
  *p++ = static_cast<uint8_t>((b.onPet ? 1 : 0) | (b.asleep ? 2 : 0) | (b.dancing ? 4 : 0) | (b.onSheep ? 8 : 0));
  put32(p, b.visitTo);
  put16(p, b.visits);
  put32(p, b.hosting);
  put16(p, b.hostVisit);
  for (int k = 0; k < kPetCareKinds; ++k) *p++ = b.care[k];
  put16(p, b.bumps);
  put16(p, b.bumpAgeMs);
  put16(p, b.gifts);
  *p++ = b.gift;
  put32(p, b.giftTo);
  *p++ = b.hearts;
  *p++ = b.dancePhase;
  put16(p, b.sheep);
  *p++ = b.sheepPhase;
  *p++ = b.sheepSettle;
  put16(p, b.plays);
  *p++ = b.play;
  return static_cast<size_t>(p - out);
}

bool decodePet(const uint8_t* data, size_t size, PetBeacon* b) {
  if (size < kPetBeaconSize || data[0] != kMagic0 || data[1] != kMagic1 || data[2] != kVersion) return false;
  const uint8_t* p = data + 3;
  PetBeacon r;
  r.family = get32(p);
  for (size_t i = 0; i < kCrewNameLength; ++i) {
    const char ch = static_cast<char>(*p++);
    r.owner[i] = (ch >= 32 && ch < 127) ? ch : '\0';
  }
  r.owner[kCrewNameLength] = '\0';
  // Update 26: watches before it sent the default name, "Name".
  if (std::strcmp(r.owner, "Name") == 0) r.owner[0] = '\0';
  r.kind = *p++;
  r.stage = *p++;
  r.hue = *p++;
  const uint8_t flags = *p++;
  r.onPet = (flags & 1) != 0;
  r.asleep = (flags & 2) != 0;
  r.dancing = (flags & 4) != 0;
  r.onSheep = (flags & 8) != 0;
  r.visitTo = get32(p);
  r.visits = get16(p);
  r.hosting = get32(p);
  r.hostVisit = get16(p);
  for (int k = 0; k < kPetCareKinds; ++k) r.care[k] = *p++;
  r.bumps = get16(p);
  r.bumpAgeMs = get16(p);
  r.gifts = get16(p);
  r.gift = *p++;
  r.giftTo = get32(p);
  r.hearts = *p++;
  r.dancePhase = *p++;
  r.sheep = get16(p);
  r.sheepPhase = *p++;
  r.sheepSettle = *p++;
  r.plays = get16(p);
  r.play = *p++;
  *b = r;
  return true;
}

void PetLink::reset(const uint8_t myId[6], uint32_t family) {
  *this = PetLink();
  std::memcpy(me_, myId, 6);
  myHash_ = idHash(myId);
  family_ = family;
}

void PetLink::forget() {
  friend_ = Friend();
  friendBumpsKnown_ = false;
  friendBumpAt_ = -99.0f;
  giftsKnown_ = false;
  playsKnown_ = false;
}

void PetLink::setMine(Mine m) {
  mine_ = m;
  mineT_ = 0.0f;
  sendNow_ = true;
}

void PetLink::setGuest(Guest g) {
  guest_ = g;
  guestT_ = 0.0f;
  sendNow_ = true;
}

void PetLink::update(float dt, bool onPet) {
  if (!(dt > 0.0f)) dt = 0.0f;
  time_ += dt;
  onPet_ = onPet;
  friend_.sinceHeard += dt;
  if (friend_.sinceHeard > kForgetAfter) friend_.close = false;
  mineT_ += dt;
  guestT_ += dt;
  guestSinceHeard_ += dt;

  switch (mine_) {
    case Mine::Home:
      break;
    case Mine::Leaving:
    case Mine::Away:
      visitT_ += dt;
      if (mine_ == Mine::Leaving && mineT_ >= kFly) {
        mine_ = Mine::Away;
        mineT_ = 0.0f;
      }
      if (!acked_ && visitT_ >= kAckWait) {
        nobodyHome_ = true;
        callHome();
      } else if (acked_ && friend_.sinceHeard > kLostAfter) {
        callHome();
      } else if (visitT_ >= kFly + kVisitFor) {
        callHome();
      }
      break;
    case Mine::Returning:
      if (mineT_ >= kFly) setMine(Mine::Home);
      break;
  }

  switch (guest_) {
    case Guest::None:
      break;
    case Guest::Arriving:
    case Guest::Here:
      guestStay_ += dt;
      if (guest_ == Guest::Arriving && guestT_ >= kFly) {
        guest_ = Guest::Here;
        guestT_ = 0.0f;
      }
      if (guestSinceHeard_ > kLostAfter) guestLeaves();
      break;
    case Guest::Leaving:
      if (guestT_ >= kFly) setGuest(Guest::None);
      break;
  }
}

void PetLink::guestLeaves() {
  if (guestStay_ >= kHeartAfter && hearts_ < 99) {
    ++hearts_;
    heartsChanged_ = true;
  }
  setGuest(Guest::Leaving);
}

void PetLink::hear(const uint8_t from[6], int rssi, const PetBeacon& b) {
  if (b.family != family_ || std::memcmp(from, me_, 6) == 0) return;
  const uint32_t h = idHash(from);
  const bool same = friend_.known && std::memcmp(friend_.id, from, 6) == 0;
  if (!same) {
    // Another watch: taken on only when the friend has gone quiet and no
    // visit is on (with two kids there is only ever the one).
    const bool free = !friend_.known || (friend_.sinceHeard > kForgetAfter && mine_ == Mine::Home &&
                                         guest_ == Guest::None);
    if (!free) return;
    forget();
    friend_.known = true;
    std::memcpy(friend_.id, from, 6);
    friend_.hash = h;
    friend_.rssi = static_cast<float>(rssi);
  } else {
    friend_.rssi += (static_cast<float>(rssi) - friend_.rssi) * 0.3f;
  }
  friend_.close = friend_.close ? friend_.rssi > kFar : friend_.rssi > kNear;
  // Goodnight together: its pet just went to bed, and both pets are showing.
  if (same && !friend_.last.asleep && b.asleep && b.onPet && onPet_) fellAsleep_ = true;
  friend_.sinceHeard = 0.0f;
  friend_.last = b;

  hearBump(b);

  // A sticker for me.
  if (!giftsKnown_) {
    giftsKnown_ = true;
    giftsSeen_ = b.gifts;
  } else if (b.gifts != giftsSeen_) {
    giftsSeen_ = b.gifts;
    if (b.giftTo == myHash_) arrived_ = b.gift % kPetStickers;
  }
  // A game together, started over there (only counts during a visit).
  if (!playsKnown_) {
    playsKnown_ = true;
    playsSeen_ = b.plays;
  } else if (b.plays != playsSeen_) {
    playsSeen_ = b.plays;
    if (visitOn()) played_ = b.play % kPetPlays;
  }

  // My pet, out visiting this watch.
  if ((mine_ == Mine::Leaving || mine_ == Mine::Away) && visitTo_ == h) {
    if (b.hosting == myHash_ && b.hostVisit == visits_) {
      if (!acked_) {
        acked_ = true;
        std::memcpy(careSeen_, b.care, sizeof(careSeen_));
      } else {
        for (int k = 0; k < kPetCareKinds; ++k) {
          if (b.care[k] != careSeen_[k]) {
            careSeen_[k] = b.care[k];
            cared_ = k;
          }
        }
      }
    } else if (acked_) {
      callHome();  // it stopped looking after my pet (restarted, or sent it home)
    }
  }

  // Its pet, visiting me.
  if (b.visitTo == myHash_) {
    if (guest_ == Guest::None || (guest_ == Guest::Leaving && b.visits != guestVisit_)) {
      guestHash_ = h;
      guestVisit_ = b.visits;
      guestStay_ = 0.0f;
      setGuest(Guest::Arriving);
    }
    if (h == guestHash_ && b.visits == guestVisit_ && guest_ != Guest::Leaving) {
      guestSinceHeard_ = 0.0f;
      guestInfo_ = b;
    }
  } else if ((guest_ == Guest::Arriving || guest_ == Guest::Here) && h == guestHash_) {
    guestLeaves();
  }
}

void PetLink::hearBump(const PetBeacon& b) {
  if (!friendBumpsKnown_) {
    friendBumpsKnown_ = true;
    friendBumps_ = b.bumps;
    return;
  }
  if (b.bumps == friendBumps_) return;
  friendBumps_ = b.bumps;
  friendBumpAt_ = time_ - b.bumpAgeMs * 0.001f;
  matchBumps();
}

void PetLink::matchBumps() {
  if (std::fabs(bumpAt_ - friendBumpAt_) > kBumpWindow) return;
  if (time_ - bumpAt_ > 3.0f || time_ - matchedAt_ < kBumpRest) return;
  if (!friend_.known || friend_.sinceHeard > kForgetAfter) return;
  matchedAt_ = time_;
  bumped_ = true;
  if (mine_ == Mine::Leaving || mine_ == Mine::Away) {
    callHome();
    return;
  }
  if (guest_ != Guest::None || mine_ != Mine::Home) return;  // the guest's own watch sends it home
  if (friend_.last.visitTo != 0) return;  // the friend's pet already set off on this bump
  // Whose turn: the pet that has visited less; on a tie, the lower id.
  const uint16_t theirs = friend_.last.visits;
  const bool mineGoes = visits_ < theirs || (visits_ == theirs && myHash_ < friend_.hash);
  if (mineGoes) visit(true);
}

bool PetLink::friendHere() const {
  return friend_.known && friend_.sinceHeard <= kForgetAfter && friend_.close && friend_.last.onPet;
}

bool PetLink::visit(bool bumpedIn) {
  if (mine_ != Mine::Home || !me.canVisit) return false;
  // A bump already showed the watches are together, so only the radio matters.
  if (bumpedIn ? !(friend_.known && friend_.sinceHeard <= kForgetAfter) : !friendHere()) return false;
  if (friend_.last.hosting != 0 && friend_.last.hosting != myHash_) return false;  // it has another guest
  ++visits_;
  visitTo_ = friend_.hash;
  acked_ = false;
  nobodyHome_ = false;
  visitT_ = 0.0f;
  setMine(Mine::Leaving);
  return true;
}

void PetLink::callHome() {
  if (mine_ != Mine::Leaving && mine_ != Mine::Away) return;
  if (acked_ && visitT_ >= kHeartAfter && hearts_ < 99) {
    ++hearts_;
    heartsChanged_ = true;
  }
  visitTo_ = 0;
  setMine(Mine::Returning);
}

void PetLink::bump() {
  if (time_ - bumpAt_ < kBumpRest) return;
  bumpAt_ = time_;
  ++bumps_;
  sendNow_ = true;
  matchBumps();
}

bool PetLink::sendSticker(int which) {
  if (!friendHere() || which < 0 || which >= kPetStickers) return false;
  ++gifts_;
  gift_ = static_cast<uint8_t>(which);
  sendNow_ = true;
  return true;
}

void PetLink::careForGuest(int kind) {
  if (kind < 0 || kind >= kPetCareKinds) return;
  if (guest_ != Guest::Arriving && guest_ != Guest::Here) return;
  ++care_[kind];
  sendNow_ = true;
}

bool PetLink::visitOn() const {
  return guest_ == Guest::Here || (mine_ == Mine::Away && acked_);
}

bool PetLink::playTogether(int kind) {
  if (kind < 0 || kind >= kPetPlays || !visitOn()) return false;
  ++plays_;
  play_ = static_cast<uint8_t>(kind);
  sendNow_ = true;
  return true;
}

bool PetLink::togetherStarted(int* kind) {
  if (played_ < 0) return false;
  *kind = played_;
  played_ = -1;
  return true;
}

PetBeacon PetLink::beacon(const char* owner, uint8_t stage, uint8_t hue, bool asleep, uint8_t kind) const {
  PetBeacon b;
  b.kind = kind;
  b.family = family_;
  if (owner != nullptr) {
    std::strncpy(b.owner, owner, kCrewNameLength);
    b.owner[kCrewNameLength] = '\0';
  }
  b.stage = stage;
  b.hue = hue;
  b.onPet = onPet_;
  b.asleep = asleep;
  b.visitTo = (mine_ == Mine::Leaving || mine_ == Mine::Away) ? visitTo_ : 0;
  b.visits = visits_;
  const bool hosting = guest_ == Guest::Arriving || guest_ == Guest::Here;
  b.hosting = hosting ? guestHash_ : 0;
  b.hostVisit = hosting ? guestVisit_ : 0;
  std::memcpy(b.care, care_, sizeof(care_));
  b.bumps = bumps_;
  const float age = (time_ - bumpAt_) * 1000.0f;
  b.bumpAgeMs = static_cast<uint16_t>(age < 0.0f ? 0.0f : (age > 65535.0f ? 65535.0f : age));
  b.gifts = gifts_;
  b.gift = gift_;
  b.giftTo = friend_.hash;
  b.hearts = hearts_;
  const auto byte = [](float v) {
    v -= std::floor(v);
    return static_cast<uint8_t>(static_cast<int>(v * 256.0f) & 255);
  };
  b.dancing = onPet_ && me.dancing;
  b.dancePhase = byte(me.dancePhase);
  b.onSheep = me.onSheep;
  b.sheep = me.sheep;
  b.sheepPhase = byte(me.sheepPhase);
  const float settle = me.sheepSettle < 0.0f ? 0.0f : (me.sheepSettle > 1.0f ? 1.0f : me.sheepSettle);
  b.sheepSettle = static_cast<uint8_t>(settle * 255.0f);
  b.plays = plays_;
  b.play = play_;
  return b;
}

bool PetLink::sendNow() {
  const bool s = sendNow_;
  sendNow_ = false;
  return s;
}

bool PetLink::active() const { return onPet_ || me.onSheep || mine_ != Mine::Home || guest_ != Guest::None; }

bool PetLink::friendFellAsleep() {
  const bool f = fellAsleep_;
  fellAsleep_ = false;
  return f;
}

bool PetLink::danceLead(float* phase) const {
  if (!friendHere() || !friend_.last.dancing || !me.dancing || friend_.sinceHeard > 1.0f) return false;
  if (friend_.hash > myHash_) return false;  // this watch leads
  *phase = friend_.last.dancePhase / 256.0f + friend_.sinceHeard / kDancePeriod;
  *phase -= std::floor(*phase);
  return true;
}

bool PetLink::sheepLead(uint16_t* sheep, float* phase, float* settle) const {
  if (!friend_.known || friend_.sinceHeard > 1.5f || !friend_.last.onSheep || !me.onSheep) return false;
  const PetBeacon& f = friend_.last;
  if (f.sheep < me.sheep || (f.sheep == me.sheep && friend_.hash > myHash_)) return false;  // this watch leads
  *sheep = f.sheep;
  *phase = f.sheepPhase / 256.0f;
  *settle = f.sheepSettle / 255.0f;
  return true;
}

bool PetLink::heartsChanged() {
  const bool c = heartsChanged_;
  heartsChanged_ = false;
  return c;
}

bool PetLink::stickerArrived(int* which) {
  if (arrived_ < 0) return false;
  *which = arrived_;
  arrived_ = -1;
  return true;
}

bool PetLink::caredFor(int* kind) {
  if (cared_ < 0) return false;
  *kind = cared_;
  cared_ = -1;
  return true;
}

bool PetLink::bumped() {
  const bool b = bumped_;
  bumped_ = false;
  return b;
}

}  // namespace fx
