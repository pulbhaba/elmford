#include "core/character/needs.hpp"

#include <catch2/catch_test_macros.hpp>

#include <chrono>
#include <limits>

using namespace fantasy::core;
using std::chrono::hours;
using std::chrono::minutes;
using std::chrono::nanoseconds;

TEST_CASE("need progression loses rate units per world-hour") {
    REQUIRE(progress_need(1000, 50, hours{1}) == 950);
    REQUIRE(progress_need(1000, 50, hours{4}) == 800);
    REQUIRE(progress_need(1000, 50, minutes{30}) == 975);
    REQUIRE(progress_need(500, 0, hours{10}) == 500);
}

TEST_CASE("need progression depends only on elapsed time") {
    REQUIRE(progress_need(900, 40, hours{3}) == progress_need(900, 40, hours{3}));
    REQUIRE(progress_need(1000, 60, minutes{60}) ==
            progress_need(progress_need(1000, 60, minutes{30}), 60, minutes{30}));
    REQUIRE(progress_need(700, 100, nanoseconds{0}) == 700);
    REQUIRE(progress_need(700, 100, nanoseconds{-5}) == 700);
}

TEST_CASE("need progression clamps to the scale") {
    REQUIRE(progress_need(100, 50, hours{10}) == need_min);
    REQUIRE(progress_need(1000, 65535, nanoseconds::max()) == need_min);
    REQUIRE(progress_need(2000, 0, hours{1}) == need_max);
    REQUIRE(clamp_need(-5) == need_min);
    REQUIRE(clamp_need(1001) == need_max);
    REQUIRE(clamp_need(700) == 700);
}

TEST_CASE("need thresholds have inclusive documented boundaries") {
    REQUIRE(is_satisfied(600));
    REQUIRE_FALSE(is_satisfied(599));
    REQUIRE(is_urgent(300));
    REQUIRE_FALSE(is_urgent(301));
    REQUIRE(is_critical(100));
    REQUIRE_FALSE(is_critical(101));
    REQUIRE(is_urgent(need_min));
    REQUIRE(is_critical(need_min));
    REQUIRE(is_satisfied(need_max));
    REQUIRE_FALSE(is_urgent(450));
    REQUIRE_FALSE(is_satisfied(450));
}
