#pragma once

#include <filesystem>
#include <vector>

#include "isomorf/isomorf.h"

namespace isomorf {
void impose(
    const std::filesystem::path& input,
    const std::filesystem::path& output,
    const Size& sheetSize,
    const std::vector<Placement>& placements,
    const std::vector<Color>& backgrounds = {}
);
}
