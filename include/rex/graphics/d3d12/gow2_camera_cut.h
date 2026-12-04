// Camera cut detection for the temporal upscalers: a cut drops their history.
#pragma once

#include <algorithm>
#include <array>
#include <cmath>

namespace rex::graphics::d3d12::gow2::camera_cut {

inline constexpr double kCutTravelUnits = 400.0;  // 4 m in one frame
inline constexpr double kCutTurnRadians = 0.44;   // about 25 degrees in one frame

inline std::array<double, 3> Forward(const double view_projection[16]) {
  return {view_projection[3], view_projection[7], view_projection[11]};
}

inline double TurnRadians(const double current[16], const double previous[16]) {
  const auto a = Forward(current);
  const auto b = Forward(previous);
  const double len_a = std::sqrt(a[0] * a[0] + a[1] * a[1] + a[2] * a[2]);
  const double len_b = std::sqrt(b[0] * b[0] + b[1] * b[1] + b[2] * b[2]);
  if (len_a < 1e-9 || len_b < 1e-9) return 0.0;
  const double dot = a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
  return std::acos(std::clamp(dot / (len_a * len_b), -1.0, 1.0));
}

inline bool IsCut(double travel_units, double turn_radians) {
  return travel_units > kCutTravelUnits || turn_radians > kCutTurnRadians;
}

}  // namespace rex::graphics::d3d12::gow2::camera_cut
