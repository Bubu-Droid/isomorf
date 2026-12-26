#pragma once

namespace isomorf {
struct Point {
  double x = 0.0;
  double y = 0.0;
};

struct Size {
  double width = 0.0;
  double height = 0.0;
};

struct Matrix {
  double a = 1.0;
  double b = 0.0;
  double c = 0.0;
  double d = 1.0;
  double e = 0.0;
  double f = 0.0;
};

Matrix placementMatrix(
    const Point& pageCenter,
    const Size& sheetSize,
    const Point& offset,
    const double& clockDeg,
    const double& scale
);
} // namespace isomorf
