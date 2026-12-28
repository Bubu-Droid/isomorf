#include <cstddef>
#include <exception>
#include <print>
#include <qpdf/QPDF.hh>
#include <qpdf/QPDFPageDocumentHelper.hh>
#include <vector>

#include "isomorf/isomorf.h"

int main(int argc, char* argv[]) {
  if (argc != 3) {
    std::println("usage: stamp_all in.pdf out.pdf");
    return 2;
  }

  try {
    QPDF in;
    in.processFile(argv[1]);
    const std::size_t pageCount =
        QPDFPageDocumentHelper(in).getAllPages().size();

    const isomorf::Size sheetSize {500.0, 500.0};
    const isomorf::Placement placement {{50.0, -50.0}, 50.0, 2.0};
    const isomorf::Color background {0.8, 0.9, 1.0};

    isomorf::impose(
        argv[1],
        argv[2],
        sheetSize,
        std::vector<isomorf::Placement>(pageCount, placement),
        std::vector<isomorf::Color>(pageCount, background)
    );
  } catch (const std::exception& e) {
    std::println(stderr, "error: {}", e.what());
    return 1;
  }
}
