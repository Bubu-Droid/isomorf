#pragma once

#include <cstddef>
#include <filesystem>
#include <string>
#include <vector>

#include "isomorf/isomorf.h"

struct Arguments {
  std::filesystem::path input;
  std::filesystem::path output;
  isomorf::Size sheetSize;
  std::size_t page = 1;
  isomorf::Placement placement;
  isomorf::Color background;
};

Arguments parseArguments(const std::vector<std::string>& args);
