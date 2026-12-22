// Update 26 (the owner): the first-time reveal for Lady, Timber and Woodies,
// from the owner's four-frame sheets (tools/reveal_sprites.py):
//
//   Lady    hidden under the rug: only a bump, which wiggles on each of the
//           first two taps; the third lifts the edge and she peeks out; the
//           fourth, her head and paws come out.
//   Timber  a closed box that wiggles on each of the first two taps; the
//   Woodies third cracks the lid and he peeks; the fourth, he pops up with his
//           paws over the edge.
//
// A moment after coming out the pet hatches (as the fifth tap would), and
// then asks whether you'd like to name it. Every frame stands on the same
// spot (the middle of the rug's or box's bottom edge), so the rug or box
// wiggles in place and never jumps. Included from DustyPattern.cpp after
// PawsPaint.inc (blitSprite).

namespace {

constexpr float kComeOutFor = 1.6f;  // seconds out before it hatches by itself

int revealShown = -1;       // the frame drawn last
int revealFrom = -1;        // the frame dissolving away
float revealFade = 1.0f;    // 0 to 1 into the new frame
float revealOutFor = 0.0f;  // seconds on the last frame

}  // namespace

// True while the rug or box was drawn here (the three pets with a reveal).
bool DustyPattern::drawHiddenStart(M5Canvas& c, float x, float y, float r, float pulse) {
  const sheet::Sprite* frames = nullptr;
  const int16_t(*anchor)[2] = nullptr;
  float across = 0.0f, lift = 1.05f;  // the first frame's width in r; its bottom below y in r
  if (kind_ == fx::kPetKindLady) {
    frames = reveal::kLady, anchor = reveal::kLadyAnchor, across = 3.4f;
  } else if (kind_ == fx::kPetKindTimber) {
    frames = reveal::kTimber, anchor = reveal::kTimberAnchor, across = 2.3f, lift = 1.1f;
  } else if (kind_ == fx::kPetKindWoodies) {
    frames = reveal::kWoodies, anchor = reveal::kWoodiesAnchor, across = 2.3f, lift = 1.1f;
  } else {
    return false;
  }
  // Which frame: at rest, wiggling (just after each of the first two taps),
  // peeking (after the third), out (after the fourth).
  const int cracks = critter.cracks;
  const int f = cracks >= 4 ? 3 : (cracks == 3 ? 2 : (wobble_ > 0.12f ? 1 : 0));
  if (f != revealShown) {
    // Rest and wiggle swap at once (one rug, moving); the peek and the
    // coming out dissolve in.
    revealFrom = (f >= 2 && revealShown >= 0) ? revealShown : -1;
    revealFade = revealFrom >= 0 ? 0.0f : 1.0f;
    revealShown = f;
    revealOutFor = 0.0f;
  }
  revealFade = std::fmin(1.0f, revealFade + dt_ / 0.25f);
  if (f == 3) {
    revealOutFor += dt_;
    if (revealOutFor > kComeOutFor) {
      revealShown = -1;
      react(fx::critterTapEgg(critter));  // out it comes: the hatch
    }
  }

  Pixels px = pixelsOf(c);
  const float k = r * across / frames[0].w * (1.0f + 0.015f * pulse);
  const float bottom = y + r * lift;
  // The wiggle: a rock about the bottom middle, quick and big right after a
  // tap, with a little squash; a slow sway of its own the rest of the time.
  const float shake = wobble_ * wobble_;
  const float rock = std::sin(time_ * 1.7f) * 0.012f + std::sin(time_ * 21.0f) * 0.07f * shake;
  const float squash = 1.0f - 0.05f * shake * std::fabs(std::sin(time_ * 15.0f)) + 0.01f * std::sin(time_ * 2.3f);
  auto draw = [&](int i, float lo, float hi) {
    const sheet::Sprite& s = frames[i];
    const float ax = anchor[i][0], ay = anchor[i][1];
    blitSprite(px, s, x - k * ax, bottom - k * squash * ay, k, squash, rock, ax, ay, 1.0f, lo, hi);
  };
  if (revealFrom >= 0 && revealFade < 1.0f) {
    draw(revealFrom, revealFade, 1.01f);
    draw(f, 0.0f, revealFade);
  } else {
    draw(f, 0.0f, 2.0f);
  }
  return true;
}
