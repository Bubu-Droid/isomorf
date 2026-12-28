#pragma once

#include <cstddef>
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

struct Color {
  double red = 1.0;
  double green = 1.0;
  double blue = 1.0;
};

class Imposer {
public:
  Imposer(const std::filesystem::path& input, const Size& sheetSize);

  std::size_t getPageCount() const;
  void setPlacement(std::size_t index, const Placement& placement);
  void setBackground(std::size_t index, const Color& background);
  void write(const std::filesystem::path& output) const;

private:
  std::filesystem::path m_input;
  Size m_sheetSize;
  std::vector<Placement> m_placements;
  std::vector<Color> m_backgrounds;
};

void impose(
    const std::filesystem::path& input,
    const std::filesystem::path& output,
    const Size& sheetSize,
    const std::vector<Placement>& placements,
    const std::vector<Color>& backgrounds = {}
);
} // namespace isomorf
