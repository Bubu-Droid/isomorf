#include <algorithm>
#include <cstddef>
#include <cstdio>
#include <exception>
#include <print>
#include <string>
#include <vector>

#include "arguments.h"
#include "isomorf/isomorf.h"

static const std::string usage =
    R"(usage: isomorf in.pdf out.pdf --size WxH --page N [options]

Changes one page and writes the whole document to out.pdf.

required:
  --size WxH          size of every sheet in points
  --page N            page to change, starting at 1

options:
  --rotate DEGREES    clockwise rotation (default: 0)
  --scale FACTOR      scale of the page (default: 1)
  --offset X,Y        distance from the center of the sheet in points,
                      positive X is right, positive Y is up
                      (default: 0,0)
  --background R,G,B  color of the sheet, each from 0 to 1 (default: 1,1,1)
  --help              show this message)";

int main(int argc, char* argv[]) {
  const std::vector<std::string> args =
      std::vector<std::string>(argv + 1, argv + argc);
  if (std::ranges::contains(args, "--help")) {
    std::println("{}", usage);
    return 0;
  }

  Arguments arguments;
  try {
    arguments = parseArguments(args);
  } catch (const std::exception& e) {
    std::println(stderr, "error: {}\n\n{}", e.what(), usage);
    return 2;
  }

  try {
    isomorf::Imposer imposer =
        isomorf::Imposer(arguments.input, arguments.sheetSize);

    const std::size_t pageCount = imposer.getPageCount();
    if (arguments.page > pageCount) {
      std::println(
          stderr,
          "error: page {} does not exist, number of pages in the file: {}",
          arguments.page,
          pageCount
      );
      return 1;
    }

    const std::size_t index = arguments.page - 1;
    imposer.setPlacement(index, arguments.placement);
    imposer.setBackground(index, arguments.background);
    imposer.write(arguments.output);
  } catch (const std::exception& e) {
    std::println(stderr, "error: {}", e.what());
    return 1;
  }

  return 0;
}
