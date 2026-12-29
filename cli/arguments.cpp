#include "arguments.h"

#include <cstddef>
#include <exception>
#include <map>
#include <set>
#include <stdexcept>
#include <string>
#include <vector>

static double parseNumber(const std::string& name, const std::string& text) {
  const std::string message = "invalid number for " + name + ": " + text;
  std::size_t used = 0;
  double number = 0.0;
  try {
    number = std::stod(text, &used);
  } catch (const std::exception&) {
    throw std::invalid_argument(message);
  }

  if (used != text.size()) {
    throw std::invalid_argument(message);
  }
  return number;
}

static std::vector<double> parseNumbers(
    const std::string& name,
    const std::string& text,
    const char& separator,
    const std::size_t& count
) {
  std::vector<double> numbers;
  std::size_t start = 0;
  std::size_t end = text.find(separator);
  while (end != std::string::npos) {
    numbers.push_back(parseNumber(name, text.substr(start, end - start)));
    start = end + 1;
    end = text.find(separator, start);
  }
  numbers.push_back(parseNumber(name, text.substr(start)));

  if (numbers.size() != count) {
    throw std::invalid_argument(
        name + " needs " + std::to_string(count) + " numbers separated by '"
        + separator + "'"
    );
  }
  return numbers;
}

static std::map<std::string, std::string>
collectOptions(const std::vector<std::string>& args) {
  const std::set<std::string> names {
      "--size",
      "--page",
      "--rotate",
      "--scale",
      "--offset",
      "--background"
  };

  std::map<std::string, std::string> options;
  for (std::size_t i = 2; i < args.size(); i += 2) {
    const std::string name = args[i];
    if (!names.contains(name)) {
      throw std::invalid_argument("unknown option: " + name);
    }
    if (options.contains(name)) {
      throw std::invalid_argument(name + " is given more than once");
    }
    if (i + 1 == args.size()) {
      throw std::invalid_argument(name + " needs a value");
    }
    options[name] = args[i + 1];
  }

  return options;
}

Arguments parseArguments(const std::vector<std::string>& args) {
  if (args.size() < 2 || args[0].starts_with("--")
      || args[1].starts_with("--")) {
    throw std::invalid_argument("the input and output files must come first");
  }

  const std::map<std::string, std::string> options = collectOptions(args);
  if (!options.contains("--size")) {
    throw std::invalid_argument("--size is missing");
  }
  if (!options.contains("--page")) {
    throw std::invalid_argument("--page is missing");
  }

  Arguments arguments;
  arguments.input = args[0];
  arguments.output = args[1];

  const std::vector<double> size =
      parseNumbers("--size", options.at("--size"), 'x', 2);
  arguments.sheetSize = {size[0], size[1]};

  const std::string page = options.at("--page");
  if (page.find_first_not_of("0123456789") != std::string::npos) {
    throw std::invalid_argument("--page must be a whole number");
  }
  arguments.page = std::stoul(page);
  if (arguments.page == 0) {
    throw std::invalid_argument("--page starts at 1");
  }

  if (options.contains("--rotate")) {
    arguments.placement.clockDeg =
        parseNumber("--rotate", options.at("--rotate"));
  }
  if (options.contains("--scale")) {
    arguments.placement.scale = parseNumber("--scale", options.at("--scale"));
  }
  if (options.contains("--offset")) {
    const std::vector<double> offset =
        parseNumbers("--offset", options.at("--offset"), ',', 2);
    arguments.placement.offset = {offset[0], offset[1]};
  }
  if (options.contains("--background")) {
    const std::vector<double> color =
        parseNumbers("--background", options.at("--background"), ',', 3);
    arguments.background = {color[0], color[1], color[2]};
  }

  return arguments;
}
