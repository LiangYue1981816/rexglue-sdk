#pragma once

#include <cstdint>

namespace rex::graphics {

constexpr uint64_t VblankIntervalTicks(bool vsync,
                                       double override_hz,
                                       double mode_hz,
                                       uint64_t tick_frequency) {
  if (!vsync) {
    const uint64_t interval = tick_frequency / 1000;
    return interval > 1 ? interval : 1;
  }
  if (override_hz >= 1.0 && override_hz <= 1000.0) {
    const uint64_t interval = static_cast<uint64_t>(
        static_cast<double>(tick_frequency) / override_hz);
    return interval > 1 ? interval : 1;
  }
  const double effective_mode_hz = mode_hz > 1.0 ? mode_hz : 1.0;
  const uint64_t interval = static_cast<uint64_t>(
      static_cast<double>(tick_frequency) / effective_mode_hz);
  return interval > 1 ? interval : 1;
}

}  // namespace rex::graphics
