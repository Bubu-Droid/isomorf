#include <exception>
#include <print>
#include <qpdf/QPDFPageDocumentHelper.hh>
#include <qpdf/QPDFWriter.hh>

#include "page_geometry.h"
#include "placement.h"
#include "stamp.h"

int main(int argc, char* argv[]) {
  if (argc != 3) {
    std::println("usage: stamp_all in.pdf out.pdf");
    return 2;
  }

  try {
    QPDF in;
    in.processFile(argv[1]);
    QPDF out;
    out.emptyPDF();

    const isomorf::Size sheetSize {500.0, 500.0};
    for (const auto& page : QPDFPageDocumentHelper::get(in).getAllPages()) {
      const isomorf::Point pageCenter = isomorf::getPageCenter(page);
      const isomorf::Matrix ctm = isomorf::placementMatrix(
          pageCenter,
          sheetSize,
          {50.0, -50.0},
          50.0,
          2
      );
      isomorf::stampPage(out, page, sheetSize, ctm, {});
    }

    QPDFWriter writer(out, argv[2]);
    writer.write();
  } catch (const std::exception& e) {
    std::println(stderr, "error: {}", e.what());
    return 1;
  }
}
