#pragma once
#include <cstdint>
namespace rex::ui {
constexpr uint64_t kGuestOutputLiveWindowMs = 100;
// A UI-only repaint is redundant while guest frames keep arriving: each one repaints the UI too.
constexpr bool IsGuestOutputLive(uint64_t now_ms, uint64_t last_refresh_ms) {
  return last_refresh_ms != 0 && now_ms >= last_refresh_ms &&
         now_ms - last_refresh_ms < kGuestOutputLiveWindowMs;
}
}  // namespace rex::ui
