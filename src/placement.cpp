#include "placement.h"

#include <cmath>
#include <numbers>

namespace isomorf {
Matrix placementMatrix(
    const Point& pageCenter,
    const Size& sheetSize,
    const Point& offset,
    const double& clockDeg,
    const double& scale
) {
  double t = -clockDeg * std::numbers::pi / 180.0;
  double cosT = std::cos(t);
  double sinT = std::sin(t);
  const double& s = scale;
  const double& cX = pageCenter.x;
  const double& cY = pageCenter.y;
  const double& w = sheetSize.width;
  const double& h = sheetSize.height;
  const double& tX = offset.x;
  const double& tY = offset.y;

  // trust me bro
  // derivation in notes.md
  double a = s * cosT;
  double b = s * sinT;
  double c = -s * sinT;
  double d = s * cosT;
  double e = -s * cX * cosT + s * cY * sinT + w / 2.0 + tX;
  double f = -s * cX * sinT - s * cY * cosT + h / 2.0 + tY;

  return {a, b, c, d, e, f};
}
} // namespace isomorf
