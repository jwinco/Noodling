#include <unity.h>

#include <cstring>

#include "fx/flight.h"

void setUp() {}
void tearDown() {}

// The layout adsb.lol answers in, trimmed.
static const char kAnswer[] =
    "{\"ac\":[{\"hex\":\"a1b2c3\",\"type\":\"adsb_icao\",\"flight\":\"SWA1234 \",\"alt_baro\":9000,"
    "\"alt_geom\":9150,\"gs\":250.5,\"track\":120.3,\"baro_rate\":-1500,\"lat\":43.80,\"lon\":-116.60,"
    "\"nav_modes\":[\"autopilot\",\"tcas\"],\"extra\":{\"a\":1}},"
    "{\"hex\":\"d4e5f6\",\"flight\":\"ASA512  \",\"alt_baro\":\"ground\",\"gs\":12,\"lat\":43.565,\"lon\":-116.222}],"
    "\"msg\":\"No error\",\"now\":1796000000000,\"total\":2}";

static void test_reads_aircraft() {
  fx::Aircraft planes[4];
  const int n = fx::parseAircraft(kAnswer, std::strlen(kAnswer), planes, 4);
  TEST_ASSERT_EQUAL(2, n);
  TEST_ASSERT_EQUAL_STRING("SWA1234", planes[0].callSign);
  TEST_ASSERT_EQUAL_FLOAT(9000.0f, planes[0].altitudeFt);
  TEST_ASSERT_EQUAL_FLOAT(-1500.0f, planes[0].climbFpm);
  TEST_ASSERT_TRUE(planes[0].hasPosition);
  TEST_ASSERT_FALSE(planes[0].onGround);
  TEST_ASSERT_TRUE(planes[1].onGround);
  TEST_ASSERT_EQUAL_STRING("ASA512", planes[1].callSign);
}

static void test_a_cut_off_answer_keeps_whole_aircraft() {
  fx::Aircraft planes[4];
  const size_t cut = std::strstr(kAnswer, "d4e5f6") - kAnswer;
  TEST_ASSERT_EQUAL(1, fx::parseAircraft(kAnswer, cut, planes, 4));
  TEST_ASSERT_EQUAL(0, fx::parseAircraft("{\"msg\":\"oops\"}", 14, planes, 4));
}

static void test_flight_numbers_become_call_signs() {
  char cs[16];
  TEST_ASSERT_TRUE(fx::toCallSign("WN 1234", cs, sizeof(cs)));
  TEST_ASSERT_EQUAL_STRING("SWA1234", cs);
  TEST_ASSERT_TRUE(fx::toCallSign("Alaska 0512", cs, sizeof(cs)));
  TEST_ASSERT_EQUAL_STRING("ASA512", cs);
  TEST_ASSERT_TRUE(fx::toCallSign("skw3344", cs, sizeof(cs)));
  TEST_ASSERT_EQUAL_STRING("SKW3344", cs);
  TEST_ASSERT_TRUE(fx::toCallSign("N123AB", cs, sizeof(cs)));
  TEST_ASSERT_EQUAL_STRING("N123AB", cs);
  TEST_ASSERT_FALSE(fx::toCallSign("  ", cs, sizeof(cs)));
}

static void test_distance() {
  // Boise to Salt Lake City airport is about 290 miles.
  TEST_ASSERT_FLOAT_WITHIN(10.0f, 290.0f, fx::milesBetween(fx::kBoiseLat, fx::kBoiseLon, 40.7884, -111.9778));
}

static void test_legs_of_the_trip() {
  fx::Aircraft a;
  a.hasPosition = true;
  a.lat = 43.60, a.lon = -116.30, a.altitudeFt = 4500.0f, a.speedKt = 160.0f, a.climbFpm = -700.0f;
  TEST_ASSERT_EQUAL(fx::Leg::Final, fx::arrivalOf(a).leg);
  a.lat = 44.0, a.altitudeFt = 11000.0f;
  TEST_ASSERT_EQUAL(fx::Leg::Approach, fx::arrivalOf(a).leg);
  a.lat = 45.5, a.altitudeFt = 30000.0f, a.climbFpm = 0.0f;
  TEST_ASSERT_EQUAL(fx::Leg::Cruising, fx::arrivalOf(a).leg);
  TEST_ASSERT_TRUE(fx::arrivalOf(a).minutes > 20.0f);
}

static void test_landing_is_seen_once() {
  fx::FlightWatch watch;
  watch.reset();
  fx::Aircraft a;
  a.hasPosition = true;
  a.lat = 43.60, a.lon = -116.30, a.altitudeFt = 4000.0f, a.speedKt = 150.0f;
  TEST_ASSERT_FALSE(watch.update(a));
  a.lat = fx::kBoiseLat, a.lon = fx::kBoiseLon, a.onGround = true;
  TEST_ASSERT_TRUE(watch.update(a));
  TEST_ASSERT_FALSE(watch.update(a));
  TEST_ASSERT_TRUE(watch.landed());
}

static void test_already_landed_is_not_a_landing() {
  fx::FlightWatch watch;
  watch.reset();
  fx::Aircraft a;
  a.hasPosition = true, a.onGround = true, a.lat = fx::kBoiseLat, a.lon = fx::kBoiseLon;
  TEST_ASSERT_FALSE(watch.update(a));
  TEST_ASSERT_TRUE(watch.landed());
}

static void test_next_to_land() {
  fx::Aircraft planes[3];
  for (auto& p : planes) p.hasPosition = true;
  planes[0].lat = 44.5, planes[0].lon = -116.2, planes[0].altitudeFt = 9000, planes[0].climbFpm = -1000;
  planes[1].lat = 43.7, planes[1].lon = -116.2, planes[1].altitudeFt = 5000, planes[1].climbFpm = -800;
  planes[2].lat = 43.6, planes[2].lon = -116.2, planes[2].altitudeFt = 8000, planes[2].climbFpm = 2000;  // leaving
  TEST_ASSERT_EQUAL(1, fx::nextToLand(planes, 3));
}

static void test_a_position_from_the_phone() {
  fx::Aircraft a;
  TEST_ASSERT_TRUE(fx::parsePlane("SWA1234 43.7 -116.4 9000 250 -1500 225 0", &a));
  TEST_ASSERT_EQUAL_STRING("SWA1234", a.callSign);
  TEST_ASSERT_FLOAT_WITHIN(0.001, 43.7, a.lat);
  TEST_ASSERT_EQUAL_FLOAT(9000.0f, a.altitudeFt);
  TEST_ASSERT_FALSE(a.onGround);
  TEST_ASSERT_TRUE(fx::parsePlane("ASA512 43.56 -116.22 0 10 0 90 1", &a));
  TEST_ASSERT_TRUE(a.onGround);
  TEST_ASSERT_FALSE(fx::parsePlane("SWA1234 43.7", &a));
}

int main(int, char**) {
  UNITY_BEGIN();
  RUN_TEST(test_reads_aircraft);
  RUN_TEST(test_a_cut_off_answer_keeps_whole_aircraft);
  RUN_TEST(test_flight_numbers_become_call_signs);
  RUN_TEST(test_distance);
  RUN_TEST(test_legs_of_the_trip);
  RUN_TEST(test_landing_is_seen_once);
  RUN_TEST(test_already_landed_is_not_a_landing);
  RUN_TEST(test_next_to_land);
  RUN_TEST(test_a_position_from_the_phone);
  return UNITY_END();
}
