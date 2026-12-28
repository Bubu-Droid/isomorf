#include "page_geometry.h"

#include <cmath>
#include <print>
#include <qpdf/QPDF.hh>
#include <stdexcept>
#include <string>

namespace isomorf {
static bool isClose(const double& x, const double& y) {
  return (std::abs(x - y) <= 1e-9);
}

static bool comparePageCenter(const std::string& name, Point p, Point q) {
  const bool result = (isClose(p.x, q.x)) && (isClose(p.y, q.y));
  if (!result) {
    std::println("Page centers do not match for: {}", name);
    std::println("Actual: [{}, {}]", p.x, p.y);
    std::println("Expected: [{}, {}]", q.x, q.y);
  }
  return result;
}
} // namespace isomorf

int main() {
  QPDF pdf;
  pdf.emptyPDF();
  const QPDFObjectHandle page1 = pdf.makeIndirectObject(
      "<< /Type /Page /MediaBox [0 0 200 300] /Rotate 90 >>"_qpdf
  );
  const QPDFObjectHandle page2 =
      pdf.makeIndirectObject("<< /Type /Page /MediaBox [0 0 200 300]>>"_qpdf);
  const QPDFObjectHandle page3 = pdf.makeIndirectObject(
      "<< /Type /Page /MediaBox [100 50 300 350]>>"_qpdf
  );
  const QPDFObjectHandle page4 =
      pdf.makeIndirectObject("<< /Type /Page>>"_qpdf);

  const bool res1 = isomorf::comparePageCenter(
      "rotated page",
      isomorf::getPageCenter(page1),
      {150.0, 100.0}
  );
  const bool res2 = isomorf::comparePageCenter(
      "plain page",
      isomorf::getPageCenter(page2),
      {100.0, 150.0}
  );
  const bool res3 = isomorf::comparePageCenter(
      "page not starting at (0, 0)",
      isomorf::getPageCenter(page3),
      {200.0, 200.0}
  );

  bool res4 = false;
  try {
    isomorf::getPageCenter(page4);
    std::println("Expected an exception for a page with no box!");
  } catch (const std::runtime_error&) {
    res4 = true;
  }

  return !(res1 && res2 && res3 && res4);
}
