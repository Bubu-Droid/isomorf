#include <cstddef>
#include <cstdio>
#include <filesystem>
#include <limits>
#include <print>
#include <stdexcept>

#include "helpers.h"
#include "isomorf/isomorf.h"

int main() {
  const std::filesystem::path dir = std::filesystem::temp_directory_path();
  const std::filesystem::path input = dir / "isomorf_imposer_in.pdf";
  const std::filesystem::path output = dir / "isomorf_imposer_out.pdf";
  const std::filesystem::path missing = dir / "isomorf_imposer_missing.pdf";
  std::filesystem::remove(output);
  writeSource(input);

  const isomorf::Size sheetSize {500.0, 600.0};
  const isomorf::Placement turned {{0.0, 0.0}, 90.0, 1.0};
  const isomorf::Placement noScale {{0.0, 0.0}, 0.0, 0.0};

  const double infinity = std::numeric_limits<double>::infinity();
  const double nan = std::numeric_limits<double>::quiet_NaN();
  const isomorf::Placement nanX {{nan, 0.0}, 0.0, 1.0};
  const isomorf::Placement nanY {{0.0, nan}, 0.0, 1.0};
  const isomorf::Placement infiniteTurn {{0.0, 0.0}, infinity, 1.0};
  const isomorf::Placement infiniteScale {{0.0, 0.0}, 0.0, infinity};

  const isomorf::Color blue {0.0, 0.25, 0.75};
  const isomorf::Color tooBig {255.0, 0.0, 0.0};
  const isomorf::Color nanColor {nan, 0.0, 0.0};

  isomorf::Imposer imposer = isomorf::Imposer(input, sheetSize);

  std::size_t pageCount = imposer.getPageCount();
  bool res1 = pageCount == 2;
  if (!res1) {
    std::println(stderr, "Page count is not equal to 2");
  }

  bool res2 = throws<std::out_of_range>("placement of missing page", [&] {
    imposer.setPlacement(2, turned);
  });
  bool res3 = throws<std::out_of_range>("background of missing page", [&] {
    imposer.setBackground(2, blue);
  });
  bool res4 = throws<std::invalid_argument>("no scale", [&] {
    imposer.setPlacement(0, noScale);
  });
  bool res5 = throws<std::invalid_argument>("color beyond upper limit", [&] {
    imposer.setBackground(0, tooBig);
  });
  bool res6 = throws<std::invalid_argument>("missing input", [&] {
    isomorf::Imposer(missing, sheetSize);
  });
  bool res7 = throws<std::invalid_argument>("no width", [&] {
    isomorf::Imposer(input, {0.0, 600.0});
  });

  bool res8 = throws<std::invalid_argument>("infinite width", [&] {
    isomorf::Imposer(input, {infinity, 600.0});
  });
  bool res9 = throws<std::invalid_argument>("offset x not a number", [&] {
    imposer.setPlacement(0, nanX);
  });
  bool res10 = throws<std::invalid_argument>("offset y not a number", [&] {
    imposer.setPlacement(0, nanY);
  });
  bool res11 = throws<std::invalid_argument>("infinite rotation", [&] {
    imposer.setPlacement(0, infiniteTurn);
  });
  bool res12 = throws<std::invalid_argument>("infinite scale", [&] {
    imposer.setPlacement(0, infiniteScale);
  });
  bool res13 = throws<std::invalid_argument>("color not a number", [&] {
    imposer.setBackground(0, nanColor);
  });

  bool res14 = !std::filesystem::exists(output);
  imposer.setPlacement(1, turned);
  imposer.setBackground(1, blue);
  imposer.write(output);

  bool res15 = checkPage(
      "untouched page",
      output,
      0,
      "[ 0 0 500 600 ]",
      "q\n1.00000 1.00000 1.00000 rg\n0 0 500.00000 600.00000 re\nf\nQ\nq\n1 0 0 1 100 100 cm\n/Page0 Do\nQ"
  );

  bool res16 = checkPage(
      "changed page",
      output,
      1,
      "[ 0 0 500 600 ]",
      "q\n0.00000 0.25000 0.75000 rg\n0 0 500.00000 600.00000 re\nf\nQ\nq\n0 -1 1 0 50 450 cm\n/Page0 Do\nQ"
  );

  return !(
      (res1 && res2 && res3 && res4 && res5 && res6 && res7)
      && (res8 && res9 && res10 && res11 && res12 && res13) && res14
      && (res15 && res16)
  );
}
