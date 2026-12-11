#include <unity.h>

#include <cmath>

#include "fx/beat.h"

namespace {

constexpr float kDt = 1.0f / 30.0f;  // a slow watch frame rate

// A bass level in dB, `seconds` into a track with a kick every `interval`
// seconds: it jumps to `kickDb` and dies away to `restDb`. A weaker bass note
// can sit between the kicks.
struct Track {
  float interval = 0.5f;
  float kickDb = -20.0f;
  float restDb = -40.0f;
  float noteDb = -120.0f;  // an off-beat bass note, at half the interval
  float levelAt(float seconds) const {
    const float sinceKick = std::fmod(seconds, interval);
    const float kick = restDb + (kickDb - restDb) * std::exp(-sinceKick / 0.08f);
    const float sinceNote = std::fmod(seconds + interval * 0.5f, interval);
    const float note = restDb + (noteDb - restDb) * std::exp(-sinceNote / 0.08f);
    return kick > note ? kick : note;
  }
};

// Plays `seconds` of the track and returns how many beats were found.
int play(fx::BeatTracker& tracker, const Track& track, float seconds, float startAt = 0.0f) {
  int beats = 0;
  const int frames = static_cast<int>(std::lround(seconds / kDt));
  for (int i = 0; i < frames; ++i) {
    const float t = startAt + i * kDt;
    tracker.update(kDt, track.levelAt(t), -30.0f, -40.0f);
    if (tracker.beat()) ++beats;
  }
  return beats;
}

}  // namespace

// Every test starts from the default tuning, as a new watch does.
void setUp() { fx::beatTuning() = fx::BeatTuning(); }
void tearDown() { fx::beatTuning() = fx::BeatTuning(); }

// Plays the track with some kicks missing (every `missEvery`th, from the
// `startMissing`th second on) and counts beats, and beats near a missing kick.
int playWithGaps(fx::BeatTracker& tracker, const Track& track, float seconds, int missEvery, float startMissing,
                 int* filled = nullptr) {
  int beats = 0;
  const int frames = static_cast<int>(std::lround(seconds / kDt));
  for (int i = 0; i < frames; ++i) {
    const float t = i * kDt;
    const int kickNo = static_cast<int>(t / track.interval);
    const bool missing = t >= startMissing && kickNo % missEvery == 0;
    tracker.update(kDt, missing ? track.restDb : track.levelAt(t), -30.0f, -40.0f);
    if (tracker.beat()) {
      ++beats;
      if (missing && filled) ++*filled;
    }
  }
  return beats;
}

static void test_finds_each_kick() {
  fx::BeatTracker tracker;
  Track track;
  TEST_ASSERT_INT_WITHIN(1, 16, play(tracker, track, 8.0f));
  TEST_ASSERT_FLOAT_WITHIN(0.03f, 0.5f, tracker.interval());
}

static void test_follows_a_faster_tempo() {
  fx::BeatTracker tracker;
  Track track;
  track.interval = 60.0f / 174.0f;  // drum and bass
  play(tracker, track, 6.0f);
  TEST_ASSERT_FLOAT_WITHIN(0.03f, track.interval, tracker.interval());
}

static void test_ignores_a_weaker_bass_line_between_kicks() {
  fx::BeatTracker tracker;
  Track track;
  track.noteDb = -30.0f;  // 10 dB under the kick
  TEST_ASSERT_INT_WITHIN(1, 16, play(tracker, track, 8.0f));
}

static void test_works_the_same_in_a_quiet_room() {
  fx::BeatTracker tracker;
  Track track;
  track.kickDb = -45.0f;
  track.restDb = -60.0f;
  TEST_ASSERT_INT_WITHIN(1, 16, play(tracker, track, 8.0f));
}

static void test_silence_has_no_beats() {
  fx::BeatTracker tracker;
  for (int i = 0; i < 300; ++i) {
    tracker.update(kDt, -120.0f, -120.0f, -120.0f);
    TEST_ASSERT_FALSE(tracker.beat());
  }
  TEST_ASSERT_EQUAL_UINT32(0, tracker.count());
  TEST_ASSERT_EQUAL_FLOAT(0.0f, tracker.pulse());
  TEST_ASSERT_EQUAL_FLOAT(0.0f, tracker.energy());
}

static void test_hiss_in_a_silent_room_has_no_beats() {
  fx::BeatTracker tracker;
  uint32_t noise = 1;
  for (int i = 0; i < 300; ++i) {
    noise = noise * 1664525u + 1013904223u;
    const float jitter = static_cast<float>(noise >> 16) / 65536.0f * 6.0f;  // 0 to 6 dB
    tracker.update(kDt, -70.0f + jitter, -70.0f, -70.0f);
  }
  TEST_ASSERT_EQUAL_UINT32(0, tracker.count());
}

static void test_never_faster_than_the_shortest_gap() {
  fx::BeatTracker tracker;
  Track track;
  track.interval = 0.15f;  // far faster than any kick
  const int beats = play(tracker, track, 6.0f);
  TEST_ASSERT_TRUE(beats <= static_cast<int>(6.0f / fx::BeatConfig().minInterval) + 1);
}

static void test_pulse_jumps_on_a_beat_and_dies_away() {
  fx::BeatTracker tracker;
  Track track;
  play(tracker, track, 2.0f);
  // Run to the next beat.
  float t = 2.0f;
  while (!tracker.beat()) {
    tracker.update(kDt, track.levelAt(t), -30.0f, -40.0f);
    t += kDt;
  }
  TEST_ASSERT_EQUAL_FLOAT(1.0f, tracker.pulse());
  TEST_ASSERT_TRUE(tracker.phase() < 0.1f);
  float last = tracker.pulse();
  for (int i = 0; i < 8; ++i) {
    t += kDt;
    tracker.update(kDt, track.levelAt(t), -30.0f, -40.0f);
    TEST_ASSERT_TRUE(tracker.pulse() < last);
    last = tracker.pulse();
  }
  TEST_ASSERT_TRUE(tracker.phase() > 0.4f);
}

static void test_levels_stay_between_0_and_1() {
  fx::BeatTracker tracker;
  const float levels[] = {-120.0f, -60.0f, -10.0f, 0.0f, 6.0f, -30.0f};
  for (float db : levels) {
    for (int i = 0; i < 20; ++i) {
      tracker.update(kDt, db, db, db);
      TEST_ASSERT_TRUE(tracker.bass() >= 0.0f && tracker.bass() <= 1.0f);
      TEST_ASSERT_TRUE(tracker.energy() >= 0.0f && tracker.energy() <= 1.0f);
      TEST_ASSERT_TRUE(tracker.phase() >= 0.0f && tracker.phase() <= 1.0f);
    }
  }
}

static void test_a_long_hitch_or_bad_input_does_no_harm() {
  fx::BeatTracker tracker;
  Track track;
  play(tracker, track, 2.0f);
  tracker.update(5.0f, track.levelAt(2.0f), -30.0f, -40.0f);
  tracker.update(kDt, NAN, NAN, NAN);
  tracker.update(-1.0f, -20.0f, -30.0f, -40.0f);
  TEST_ASSERT_INT_WITHIN(1, 8, play(tracker, track, 4.0f, 2.1f));
}

static void test_reset_forgets_everything() {
  fx::BeatTracker tracker;
  Track track;
  play(tracker, track, 3.0f);
  tracker.reset();
  TEST_ASSERT_EQUAL_UINT32(0, tracker.count());
  TEST_ASSERT_EQUAL_FLOAT(0.0f, tracker.pulse());
  TEST_ASSERT_EQUAL_FLOAT(0.5f, tracker.interval());
}

static void test_normal_sensitivity_is_the_old_tracker() {
  const fx::BeatConfig config;
  const fx::BeatThresholds bar = fx::beatThresholds(config, fx::kBeatSensitivityNormal);
  TEST_ASSERT_EQUAL_FLOAT(config.jump, bar.jump);
  TEST_ASSERT_EQUAL_FLOAT(config.nearPeak, bar.nearPeak);
  TEST_ASSERT_EQUAL_FLOAT(config.quietest, bar.quietest);
}

static void test_sensitivity_steps_go_one_way() {
  const fx::BeatConfig config;
  for (int s = 1; s < fx::kBeatSensitivityLevels; ++s) {
    const fx::BeatThresholds a = fx::beatThresholds(config, s), b = fx::beatThresholds(config, s + 1);
    TEST_ASSERT_TRUE(b.jump < a.jump);
    TEST_ASSERT_TRUE(b.nearPeak > a.nearPeak);
    TEST_ASSERT_TRUE(b.quietest < a.quietest);
  }
  // Out of range is clamped, never wild.
  TEST_ASSERT_EQUAL_FLOAT(fx::beatThresholds(config, 1).jump, fx::beatThresholds(config, -4).jump);
  TEST_ASSERT_EQUAL_FLOAT(fx::beatThresholds(config, 5).jump, fx::beatThresholds(config, 99).jump);
}

static void test_high_sensitivity_hears_a_soft_kick() {
  Track track;
  track.kickDb = -37.0f;  // a 3 dB kick over the bass: too small at normal
  track.restDb = -40.0f;
  fx::BeatTracker normal;
  const int atNormal = play(normal, track, 8.0f);
  fx::beatTuning().sensitivity = 5;
  fx::BeatTracker high;
  const int atHigh = play(high, track, 8.0f);
  TEST_ASSERT_TRUE(atNormal <= 2);
  TEST_ASSERT_TRUE(atHigh >= 12);  // most of the 16
}

static void test_low_sensitivity_ignores_a_bass_line() {
  Track track;
  track.noteDb = -26.0f;  // a loud bass note between the kicks
  fx::beatTuning().sensitivity = 1;
  fx::BeatTracker low;
  TEST_ASSERT_INT_WITHIN(1, 16, play(low, track, 8.0f));
}

static void test_every_sensitivity_finds_a_clear_kick() {
  for (int s = 1; s <= fx::kBeatSensitivityLevels; ++s) {
    fx::beatTuning().sensitivity = s;
    fx::BeatTracker tracker;
    Track track;
    TEST_ASSERT_INT_WITHIN(1, 16, play(tracker, track, 8.0f));
  }
}

static void test_without_keep_time_a_missed_kick_has_no_beat() {
  fx::BeatTracker tracker;
  Track track;
  int filled = 0;
  playWithGaps(tracker, track, 8.0f, 4, 3.0f, &filled);
  TEST_ASSERT_EQUAL_INT(0, filled);
}

static void test_keep_time_fills_a_missed_kick() {
  fx::beatTuning().keepTime = true;
  fx::BeatTracker tracker;
  Track track;
  int filled = 0;
  // Kicks 8, 12 are missing (from 3 s at a kick every 0.5 s).
  const int beats = playWithGaps(tracker, track, 8.0f, 4, 3.0f, &filled);
  TEST_ASSERT_INT_WITHIN(1, 16, beats);
  TEST_ASSERT_TRUE(filled >= 2);
}

static void test_keep_time_ignores_a_hit_between_beats() {
  fx::beatTuning().keepTime = true;
  fx::BeatTracker tracker;
  Track track;
  play(tracker, track, 4.0f);  // learns the tempo
  // One loud hit a quarter of the way to the next kick.
  int beats = 0;
  for (int i = 0; i < 60; ++i) {
    const float t = 4.0f + i * kDt;
    float level = track.levelAt(t);
    const float sinceKick = std::fmod(t, track.interval);
    if (t >= 4.5f && t < 5.0f && sinceKick >= 0.12f && sinceKick < 0.17f) level = -18.0f;
    tracker.update(kDt, level, -30.0f, -40.0f);
    if (tracker.beat()) ++beats;
  }
  // 2 s of kicks every 0.5 s: 4 beats, not 5.
  TEST_ASSERT_INT_WITHIN(1, 4, beats);
  TEST_ASSERT_TRUE(beats <= 4);
}

static void test_keep_time_stops_when_the_music_stops() {
  fx::beatTuning().keepTime = true;
  fx::BeatTracker tracker;
  Track track;
  play(tracker, track, 4.0f);
  int beats = 0;
  for (int i = 0; i < 300; ++i) {
    tracker.update(kDt, -45.0f, -50.0f, -60.0f);  // the bass holds, no kicks
    if (tracker.beat()) ++beats;
  }
  TEST_ASSERT_TRUE(beats <= 4);
}

int main(int, char**) {
  UNITY_BEGIN();
  RUN_TEST(test_finds_each_kick);
  RUN_TEST(test_follows_a_faster_tempo);
  RUN_TEST(test_ignores_a_weaker_bass_line_between_kicks);
  RUN_TEST(test_works_the_same_in_a_quiet_room);
  RUN_TEST(test_silence_has_no_beats);
  RUN_TEST(test_hiss_in_a_silent_room_has_no_beats);
  RUN_TEST(test_never_faster_than_the_shortest_gap);
  RUN_TEST(test_pulse_jumps_on_a_beat_and_dies_away);
  RUN_TEST(test_levels_stay_between_0_and_1);
  RUN_TEST(test_a_long_hitch_or_bad_input_does_no_harm);
  RUN_TEST(test_reset_forgets_everything);
  RUN_TEST(test_normal_sensitivity_is_the_old_tracker);
  RUN_TEST(test_sensitivity_steps_go_one_way);
  RUN_TEST(test_high_sensitivity_hears_a_soft_kick);
  RUN_TEST(test_low_sensitivity_ignores_a_bass_line);
  RUN_TEST(test_every_sensitivity_finds_a_clear_kick);
  RUN_TEST(test_without_keep_time_a_missed_kick_has_no_beat);
  RUN_TEST(test_keep_time_fills_a_missed_kick);
  RUN_TEST(test_keep_time_ignores_a_hit_between_beats);
  RUN_TEST(test_keep_time_stops_when_the_music_stops);
  return UNITY_END();
}
