#include "page_geometry.h"

#include <cmath>
#include <cstdio>
#include <print>
#include <qpdf/QPDF.hh>
#include <qpdf/QPDFObjectHandle.hh>
#include <stdexcept>
#include <string>

#include "isomorf/isomorf.h"

namespace isomorf {
static bool isClose(const double& x, const double& y) {
  return (std::abs(x - y) <= 1e-9);
}

static bool comparePageCenter(const std::string& name, Point p, Point q) {
  const bool result = (isClose(p.x, q.x)) && (isClose(p.y, q.y));
  if (!result) {
    std::println(stderr, "Page centers do not match for: {}", name);
    std::println(stderr, "Actual: [{}, {}]", p.x, p.y);
    std::println(stderr, "Expected: [{}, {}]", q.x, q.y);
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
  const QPDFObjectHandle page5 = pdf.makeIndirectObject(
      "<< /Type /Page /MediaBox [0 0 200 300] /CropBox [20 50 100 250] >>"_qpdf
  );
  const QPDFObjectHandle page6 = pdf.makeIndirectObject(
      "<< /Type /Page /MediaBox [0 0 200 300] /CropBox [100 0 600 800] >>"_qpdf
  );
  const QPDFObjectHandle page7 = pdf.makeIndirectObject(
      "<< /Type /Page /MediaBox [0 0 200 300] /CropBox [500 500 600 600] >>"_qpdf
  );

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
    std::println(stderr, "Expected an exception for: page with no box");
  } catch (const std::runtime_error&) {
    res4 = true;
  }

  const bool res5 = isomorf::comparePageCenter(
      "CropBox inside MediaBox",
      isomorf::getPageCenter(page5),
      {60.0, 150.0}
  );
  const bool res6 = isomorf::comparePageCenter(
      "CropBox larger than MediaBox",
      isomorf::getPageCenter(page6),
      {150.0, 150.0}
  );
  const bool res7 = isomorf::comparePageCenter(
      "CropBox outside MediaBox",
      isomorf::getPageCenter(page7),
      {100.0, 150.0}
  );

  return !(res1 && res2 && res3 && res4 && res5 && res6 && res7);
}
