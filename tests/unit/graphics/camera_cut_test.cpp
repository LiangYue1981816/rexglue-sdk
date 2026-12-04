#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

#include <rex/graphics/d3d12/gow2_camera_cut.h>

namespace {

void BuildMatrix(double (&matrix)[16], double fx, double fy, double fz) {
  for (double& value : matrix) value = 0.0;
  matrix[0] = 1.0;
  matrix[5] = 1.0;
  matrix[10] = 1.0;
  matrix[3] = fx;
  matrix[7] = fy;
  matrix[11] = fz;
}

}  // namespace

TEST_CASE("Forward returns the forward column") {
  double matrix[16];
  BuildMatrix(matrix, 1.0, 2.0, 3.0);
  const auto forward = rex::graphics::d3d12::gow2::camera_cut::Forward(matrix);
  CHECK(forward[0] == 1.0);
  CHECK(forward[1] == 2.0);
  CHECK(forward[2] == 3.0);
}

TEST_CASE("same forward has zero turn") {
  double current[16];
  double previous[16];
  BuildMatrix(current, 0.0, 0.0, 1.0);
  BuildMatrix(previous, 0.0, 0.0, 1.0);
  CHECK_THAT(rex::graphics::d3d12::gow2::camera_cut::TurnRadians(current, previous),
             Catch::Matchers::WithinAbs(0.0, 1e-9));
}

TEST_CASE("forward turn is detected independently of scale") {
  constexpr double kPi = 3.14159265358979323846;
  double current[16];
  double previous[16];

  BuildMatrix(current, 0.0, 0.0, 1.0);
  BuildMatrix(previous, 1.0, 0.0, 1.0);
  CHECK_THAT(rex::graphics::d3d12::gow2::camera_cut::TurnRadians(current, previous),
             Catch::Matchers::WithinAbs(kPi / 4.0, 1e-9));

  BuildMatrix(previous, 0.0, 0.0, 5.0);
  CHECK_THAT(rex::graphics::d3d12::gow2::camera_cut::TurnRadians(current, previous),
             Catch::Matchers::WithinAbs(0.0, 1e-9));
}

TEST_CASE("opposite forward has pi turn") {
  constexpr double kPi = 3.14159265358979323846;
  double current[16];
  double previous[16];
  BuildMatrix(current, 0.0, 0.0, 1.0);
  BuildMatrix(previous, 0.0, 0.0, -1.0);
  CHECK_THAT(rex::graphics::d3d12::gow2::camera_cut::TurnRadians(current, previous),
             Catch::Matchers::WithinAbs(kPi, 1e-9));
}

TEST_CASE("zero forward has no turn") {
  double current[16];
  double previous[16];
  BuildMatrix(current, 0.0, 0.0, 0.0);
  BuildMatrix(previous, 1.0, 0.0, 0.0);
  CHECK_THAT(rex::graphics::d3d12::gow2::camera_cut::TurnRadians(current, previous),
             Catch::Matchers::WithinAbs(0.0, 1e-9));
}

TEST_CASE("cut detection uses strict thresholds") {
  namespace cc = rex::graphics::d3d12::gow2::camera_cut;
  CHECK_FALSE(cc::IsCut(0, 0));
  CHECK_FALSE(cc::IsCut(30, 0.05));
  CHECK(cc::IsCut(401, 0));
  CHECK(cc::IsCut(0, 0.45));
  CHECK_FALSE(cc::IsCut(400, 0.44));
  CHECK_FALSE(cc::IsCut(0, 0.349));
  CHECK(cc::IsCut(0, 0.524));
}
