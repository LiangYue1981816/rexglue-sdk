// Driver-option selection for Direct3D 12 GPU crash dump files.
#pragma once

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <string_view>

namespace rex::ui::d3d12::gpu_dump {

inline constexpr uint32_t kNoOverhead = 0x1;
inline constexpr uint32_t kMediumOverhead = 0x2;
inline constexpr uint32_t kHighOverhead = 0x4;
inline constexpr uint32_t kNoData = 0x8;
inline constexpr uint32_t kEventMarkers = 0x40;

enum class DumpLevel { kOff, kLow, kMedium, kHigh };

inline DumpLevel ParseDumpLevel(std::string_view text) {
  std::string_view words[] = {"off", "low", "medium", "high"};
  for (size_t i = 0; i < std::size(words); ++i) {
    if (std::equal(text.begin(), text.end(), words[i].begin(), words[i].end(),
                   [](char a, char b) {
                     return std::tolower(static_cast<unsigned char>(a)) ==
                            std::tolower(static_cast<unsigned char>(b));
                   })) {
      return static_cast<DumpLevel>(i);
    }
  }
  return DumpLevel::kLow;
}

inline uint32_t PickDriverOptions(DumpLevel level, uint32_t supported_mask) {
  uint32_t options = kNoOverhead;
  switch (level) {
    case DumpLevel::kOff:
      return kNoData;
    case DumpLevel::kMedium:
      if (supported_mask & kMediumOverhead) options = kMediumOverhead;
      break;
    case DumpLevel::kHigh:
      if (supported_mask & kHighOverhead) {
        options = kHighOverhead;
      } else if (supported_mask & kMediumOverhead) {
        options = kMediumOverhead;
      }
      break;
    case DumpLevel::kLow:
      break;
  }
  if (supported_mask & kEventMarkers) options |= kEventMarkers;
  return options;
}

}  // namespace rex::ui::d3d12::gpu_dump
