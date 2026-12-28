#pragma once

#include <filesystem>

#include "isomorf/isomorf.h"

namespace isomorf {
void checkInput(const std::filesystem::path& input);
void checkIOFiles(
    const std::filesystem::path& input,
    const std::filesystem::path& output
);
void checkSheetSize(const Size& sheetSize);
void checkPlacement(const Placement& placement);
void checkColor(const Color& color);
} // namespace isomorf
