#include <catch2/catch_test_macros.hpp>

#include <rex/ui/guest_output_liveness.h>

TEST_CASE("guest output liveness requires a refresh") {
  CHECK_FALSE(rex::ui::IsGuestOutputLive(1000, 0));
}

TEST_CASE("guest output is live immediately after refresh") {
  CHECK(rex::ui::IsGuestOutputLive(1000, 1000));
}

TEST_CASE("guest output remains live for 99 milliseconds") {
  CHECK(rex::ui::IsGuestOutputLive(1099, 1000));
}

TEST_CASE("guest output is not live at exactly 100 milliseconds") {
  CHECK_FALSE(rex::ui::IsGuestOutputLive(1100, 1000));
}

TEST_CASE("guest output is not live after 5000 milliseconds") {
  CHECK_FALSE(rex::ui::IsGuestOutputLive(6000, 1000));
}

TEST_CASE("guest output is not live when the clock is behind") {
  CHECK_FALSE(rex::ui::IsGuestOutputLive(999, 1000));
}
