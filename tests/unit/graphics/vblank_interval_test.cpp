#include <catch2/catch_test_macros.hpp>

#include <limits>

#include <rex/graphics/vblank_interval.h>

TEST_CASE("Vblank interval is 1000 Hz when vsync is off") {
  CHECK(rex::graphics::VblankIntervalTicks(false, 75.0, 60.0, 60000000)
        == 60000);
}

TEST_CASE("Vblank interval follows the guest mode by default") {
  CHECK(rex::graphics::VblankIntervalTicks(true, 0.0, 60.0, 60000000)
        == 1000000);
}

TEST_CASE("Vblank interval follows a valid override") {
  CHECK(rex::graphics::VblankIntervalTicks(true, 75.0, 60.0, 60000000)
        == 800000);
}

TEST_CASE("Vblank interval rejects out-of-range overrides") {
  CHECK(rex::graphics::VblankIntervalTicks(true, 0.5, 60.0, 60000000)
        == 1000000);
  CHECK(rex::graphics::VblankIntervalTicks(true, 5000.0, 60.0, 60000000)
        == 1000000);
  CHECK(rex::graphics::VblankIntervalTicks(
            true, std::numeric_limits<double>::quiet_NaN(), 60.0, 60000000)
        == 1000000);
}

TEST_CASE("Vblank interval treats a zero mode as 1 Hz") {
  CHECK(rex::graphics::VblankIntervalTicks(true, 0.0, 0.0, 60000000)
        == 60000000);
}

TEST_CASE("Vblank interval never returns zero") {
  CHECK(rex::graphics::VblankIntervalTicks(false, 0.0, 60.0, 10) == 1);
  CHECK(rex::graphics::VblankIntervalTicks(true, 75.0, 60.0, 10) == 1);
  CHECK(rex::graphics::VblankIntervalTicks(true, 0.0, 60.0, 10) == 1);
}

static_assert(rex::graphics::VblankIntervalTicks(true, 60.0, 60.0, 60000000)
              == 1000000);
