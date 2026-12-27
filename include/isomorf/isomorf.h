#pragma once

#include <filesystem>
#include <vector>

namespace isomorf {
struct Point {
  double x = 0.0;
  double y = 0.0;
};

struct Size {
  double width = 0.0;
  double height = 0.0;
};

struct Placement {
  Point offset;
  double clockDeg = 0.0;
  double scale = 1.0;
};

void impose(
    const std::filesystem::path& input,
    const std::filesystem::path& output,
    const Size& sheetSize,
    const std::vector<Placement>& placements
);
} // namespace isomorf
