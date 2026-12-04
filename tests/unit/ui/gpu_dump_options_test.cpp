#include <catch2/catch_test_macros.hpp>

#include <rex/ui/d3d12/gpu_dump_options.h>

TEST_CASE("dump level parsing accepts supported words") {
  namespace dump = rex::ui::d3d12::gpu_dump;
  CHECK(dump::ParseDumpLevel("off") == dump::DumpLevel::kOff);
  CHECK(dump::ParseDumpLevel("low") == dump::DumpLevel::kLow);
  CHECK(dump::ParseDumpLevel("medium") == dump::DumpLevel::kMedium);
  CHECK(dump::ParseDumpLevel("high") == dump::DumpLevel::kHigh);
}

TEST_CASE("dump level parsing is case insensitive") {
  namespace dump = rex::ui::d3d12::gpu_dump;
  CHECK(dump::ParseDumpLevel("OFF") == dump::DumpLevel::kOff);
  CHECK(dump::ParseDumpLevel("Low") == dump::DumpLevel::kLow);
  CHECK(dump::ParseDumpLevel("MeDiUm") == dump::DumpLevel::kMedium);
  CHECK(dump::ParseDumpLevel("HIGH") == dump::DumpLevel::kHigh);
}

TEST_CASE("invalid dump levels default to low") {
  namespace dump = rex::ui::d3d12::gpu_dump;
  CHECK(dump::ParseDumpLevel("") == dump::DumpLevel::kLow);
  CHECK(dump::ParseDumpLevel("garbage") == dump::DumpLevel::kLow);
  CHECK(dump::ParseDumpLevel("low overhead") == dump::DumpLevel::kLow);
}

TEST_CASE("dump options with no supported driver options") {
  namespace dump = rex::ui::d3d12::gpu_dump;
  CHECK(dump::PickDriverOptions(dump::DumpLevel::kOff, 0) == dump::kNoData);
  CHECK(dump::PickDriverOptions(dump::DumpLevel::kLow, 0) == dump::kNoOverhead);
  CHECK(dump::PickDriverOptions(dump::DumpLevel::kMedium, 0) == dump::kNoOverhead);
  CHECK(dump::PickDriverOptions(dump::DumpLevel::kHigh, 0) == dump::kNoOverhead);
}

TEST_CASE("dump options with medium overhead only") {
  namespace dump = rex::ui::d3d12::gpu_dump;
  CHECK(dump::PickDriverOptions(dump::DumpLevel::kOff, dump::kMediumOverhead) == dump::kNoData);
  CHECK(dump::PickDriverOptions(dump::DumpLevel::kLow, dump::kMediumOverhead) ==
        dump::kNoOverhead);
  CHECK(dump::PickDriverOptions(dump::DumpLevel::kMedium, dump::kMediumOverhead) ==
        dump::kMediumOverhead);
  CHECK(dump::PickDriverOptions(dump::DumpLevel::kHigh, dump::kMediumOverhead) ==
        dump::kMediumOverhead);
}

TEST_CASE("dump options with all tested driver capabilities") {
  namespace dump = rex::ui::d3d12::gpu_dump;
  constexpr uint32_t kMask =
      dump::kMediumOverhead | dump::kHighOverhead | dump::kEventMarkers;
  CHECK(dump::PickDriverOptions(dump::DumpLevel::kOff, kMask) == dump::kNoData);
  CHECK(dump::PickDriverOptions(dump::DumpLevel::kLow, kMask) ==
        (dump::kNoOverhead | dump::kEventMarkers));
  CHECK(dump::PickDriverOptions(dump::DumpLevel::kMedium, kMask) ==
        (dump::kMediumOverhead | dump::kEventMarkers));
  CHECK(dump::PickDriverOptions(dump::DumpLevel::kHigh, kMask) ==
        (dump::kHighOverhead | dump::kEventMarkers));
}
