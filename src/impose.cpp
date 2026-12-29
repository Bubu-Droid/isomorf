#include "impose.h"

#include <cstddef>
#include <filesystem>
#include <qpdf/QPDF.hh>
#include <qpdf/QPDFPageDocumentHelper.hh>
#include <qpdf/QPDFPageObjectHelper.hh>
#include <qpdf/QPDFWriter.hh>
#include <stdexcept>
#include <string>
#include <vector>

#include "checks.h"
#include "isomorf/isomorf.h"
#include "layers.h"
#include "links.h"
#include "page_geometry.h"
#include "placement.h"
#include "stamp.h"

namespace isomorf {
void impose(
    const std::filesystem::path& input,
    const std::filesystem::path& output,
    const Size& sheetSize,
    const std::vector<Placement>& placements,
    const std::vector<Color>& backgrounds
) {
  checkIOFiles(input, output);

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

  checkSheetSize(sheetSize);

  if (!backgrounds.empty() && backgrounds.size() != pages.size()) {
    throw std::invalid_argument(
        "number of backgrounds does not match number of pages"
    );
  }

  std::vector<Matrix> matrices;

  for (std::size_t i = 0; i < pages.size(); i++) {
    QPDFPageObjectHelper page = pages[i];
    const Placement placement = placements[i];
    Color background;
    if (!backgrounds.empty()) {
      background = backgrounds[i];
    }

    checkPlacement(placement);
    checkColor(background);

    const Point pageCenter = getPageCenter(page);
    const Matrix ctm = placementMatrix(
        pageCenter,
        sheetSize,
        placement.offset,
        placement.clockDeg,
        placement.scale
    );
    stampPage(out, page, sheetSize, ctm, background);

    matrices.push_back(ctm);
  }

  fixPageJumps(in, out, matrices);
  copyLayers(in, out);
  const std::string outputName = output.string();
  QPDFWriter writer = QPDFWriter(out, outputName.c_str());
  writer.setMinimumPDFVersion(in.getVersionAsPDFVersion());
  writer.write();
}
} // namespace isomorf
