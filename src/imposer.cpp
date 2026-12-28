#include <cstddef>
#include <filesystem>
#include <qpdf/QPDF.hh>
#include <qpdf/QPDFPageDocumentHelper.hh>

#include "checks.h"
#include "impose.h"
#include "isomorf/isomorf.h"

namespace isomorf {
Imposer::Imposer(const std::filesystem::path& input, const Size& sheetSize) :
    m_input(input),
    m_sheetSize(sheetSize) {
  checkInput(m_input);
  checkSheetSize(m_sheetSize);

  QPDF in;
  in.processFile(m_input.string().c_str());
  std::size_t pageCount = QPDFPageDocumentHelper::get(in).getAllPages().size();
  m_placements.resize(pageCount);
  m_backgrounds.resize(pageCount);
}

std::size_t Imposer::getPageCount() const {
  return m_placements.size();
}

void Imposer::setPlacement(std::size_t index, const Placement& placement) {
  checkPlacement(placement);
  m_placements.at(index) = placement;
}

void Imposer::setBackground(std::size_t index, const Color& background) {
  checkColor(background);
  m_backgrounds.at(index) = background;
}

void Imposer::write(const std::filesystem::path& output) const {
  isomorf::impose(m_input, output, m_sheetSize, m_placements, m_backgrounds);
}
} // namespace isomorf
