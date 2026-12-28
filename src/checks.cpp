#include "checks.h"

#include <cmath>
#include <filesystem>
#include <stdexcept>

#include "isomorf/isomorf.h"

static bool isPositive(double n) {
  return std::isfinite(n) && (n > 0);
}

static bool isColorValue(double n) {
  return n >= 0 && n <= 1;
}

namespace isomorf {
void checkInput(const std::filesystem::path& input) {
  if (!std::filesystem::exists(input)) {
    throw std::invalid_argument("input file does not exist: " + input.string());
  }
}

void checkIOFiles(
    const std::filesystem::path& input,
    const std::filesystem::path& output
) {
  checkInput(input);

  if (std::filesystem::exists(output)
      && std::filesystem::equivalent(input, output)) {
    throw std::invalid_argument("input and output files must be distinct");
  }
}

void checkSheetSize(const Size& sheetSize) {
  if (!isPositive(sheetSize.width) || !isPositive(sheetSize.height)) {
    throw std::invalid_argument(
        "width and height of output pdf must be positive"
    );
  }
}

void checkPlacement(const Placement& placement) {
  if (!isPositive(placement.scale)) {
    throw std::invalid_argument("scale must be positive");
  }

  if (!std::isfinite(placement.offset.x)
      || !std::isfinite(placement.offset.y)) {
    throw std::invalid_argument("offset parameters must be finite");
  }

  if (!std::isfinite(placement.clockDeg)) {
    throw std::invalid_argument("rotation degree must be finite");
  }
}

void checkColor(const Color& color) {
  if (!isColorValue(color.red) || !isColorValue(color.green)
      || !isColorValue(color.blue)) {
    throw std::invalid_argument("color values must be between 0 and 1");
  }
}
} // namespace isomorf
