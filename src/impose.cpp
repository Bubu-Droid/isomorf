#include <cmath>
#include <cstddef>
#include <filesystem>
#include <qpdf/QPDF.hh>
#include <qpdf/QPDFPageDocumentHelper.hh>
#include <qpdf/QPDFPageObjectHelper.hh>
#include <qpdf/QPDFWriter.hh>
#include <stdexcept>
#include <vector>

#include "isomorf/isomorf.h"
#include "page_geometry.h"
#include "placement.h"
#include "stamp.h"

static bool isPositive(double n) {
  return std::isfinite(n) && (n > 0);
}

namespace isomorf {
void impose(
    const std::filesystem::path& input,
    const std::filesystem::path& output,
    const Size& sheetSize,
    const std::vector<Placement>& placements
) {
  if (!std::filesystem::exists(input)) {
    throw std::invalid_argument("input file does not exist");
  }

  if (std::filesystem::exists(output)
      && std::filesystem::equivalent(input, output)) {
    throw std::invalid_argument("input and output files must be distinct");
  }

  QPDF in;
  in.processFile(input.string().c_str());
  QPDF out;
  out.emptyPDF();

  std::vector<QPDFPageObjectHelper> pages =
      QPDFPageDocumentHelper::get(in).getAllPages();

  if (pages.size() != placements.size()) {
    throw std::invalid_argument(
        "number of placements does not match number of pages"
    );
  }

  if (!isPositive(sheetSize.width) || !isPositive(sheetSize.height)) {
    throw std::invalid_argument(
        "width and height of output pdf must be positive"
    );
  }

  for (std::size_t i = 0; i < pages.size(); i++) {
    QPDFPageObjectHelper page = pages[i];
    const Placement placement = placements[i];

    if (!isPositive(placement.scale)) {
      throw std::invalid_argument("scale must be positive");
    }

    if (!std::isfinite(placement.offset.x)
        || !std::isfinite(placement.offset.y)) {
      throw std::invalid_argument("offset parameters must be finite");
    }

    if (!std::isfinite(placement.clockDeg)) {
      throw std::invalid_argument("rotation degree must be finite");
    }

    const Point pageCenter = getPageCenter(page);
    const Matrix ctm = placementMatrix(
        pageCenter,
        sheetSize,
        placement.offset,
        placement.clockDeg,
        placement.scale
    );
    stampPage(out, page, sheetSize, ctm);
  }

  QPDFWriter writer(out, output.string().c_str());
  writer.write();
}
} // namespace isomorf
