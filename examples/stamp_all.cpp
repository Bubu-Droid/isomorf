#include <cstddef>
#include <cstdio>
#include <exception>
#include <print>

#include "isomorf/isomorf.h"

int main(int argc, char* argv[]) {
  if (argc != 3) {
    std::println(stderr, "usage: stamp_all in.pdf out.pdf");
    return 2;
  }

  try {
    const isomorf::Size sheetSize {500.0, 500.0};
    const isomorf::Placement placement {{50.0, -50.0}, 50.0, 2.0};
    const isomorf::Color background {0.8, 0.9, 1.0};

    isomorf::Imposer imposer = isomorf::Imposer(argv[1], sheetSize);
    for (std::size_t i = 0; i < imposer.getPageCount(); i++) {
      imposer.setPlacement(i, placement);
      imposer.setBackground(i, background);
    }
    imposer.write(argv[2]);
  } catch (const std::exception& e) {
    std::println(stderr, "error: {}", e.what());
    return 1;
  }
}
