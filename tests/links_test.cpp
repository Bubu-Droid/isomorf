#include <cstdio>
#include <print>
#include <qpdf/QPDF.hh>
#include <qpdf/QPDFObjectHandle.hh>
#include <qpdf/QPDFPageDocumentHelper.hh>
#include <qpdf/QPDFPageObjectHelper.hh>
#include <string>
#include <vector>

#include "helpers.h"
#include "stamp.h"

static bool checkLink(
    const std::string& name,
    const long long& rotate,
    const std::string& rect,
    const std::string& quadPoints
) {
  QPDF in;
  in.emptyPDF();
  QPDFObjectHandle page = in.makeIndirectObject(
      "<< /Type /Page /MediaBox [0 0 300 400] /Resources << >> /Annots [ << /Type /Annot /Subtype /Link /Rect [50 100 150 120] /QuadPoints [50 120 150 120 50 100 150 100] /A << /S /URI /URI (https://example.com) >> >> ] >>"_qpdf
  );
  page.replaceKey("/Rotate", QPDFObjectHandle::newInteger(rotate));

  QPDF out;
  out.emptyPDF();
  isomorf::stampPage(
      out,
      page,
      {500.0, 600.0},
      {0.0, -0.5, 0.5, 0.0, 222.0, 325.0},
      {1.0, 0.5, 0.0}
  );

  const std::vector<QPDFPageObjectHelper> sheets =
      QPDFPageDocumentHelper(out).getAllPages();
  if (sheets.size() != 1) {
    std::println(stderr, "Number of pages is not equal to 1 for: {}", name);
    return false;
  }

  QPDFObjectHandle links = sheets.at(0).getObjectHandle().getKey("/Annots");
  if (!links.isArray() || links.getArrayNItems() != 1) {
    std::println(stderr, "Number of links is not equal to 1 for: {}", name);
    return false;
  }
  QPDFObjectHandle link = links.getArrayItem(0);
  std::string linkRect = link.getKey("/Rect").unparse();
  std::string linkQuadPoints = link.getKey("/QuadPoints").unparse();
  std::string linkAction = link.getKey("/A").unparseResolved();

  bool res1 = compareStrings(name + " Rect", linkRect, rect);
  bool res2 = compareStrings(
      name + " action",
      linkAction,
      "<< /S /URI /URI (https://example.com) >>"
  );
  bool res3 = compareStrings(name + " QuadPoints", linkQuadPoints, quadPoints);

  return res1 && res2 && res3;
}

int main() {
  bool res1 = checkLink(
      "plain page",
      0,
      "[ 272 250 282 300 ]",
      "[ 282 300 282 250 272 300 272 250 ]"
  );
  bool res2 = checkLink(
      "rotated page",
      90,
      "[ 297 265 347 275 ]",
      "[ 347 265 297 265 347 275 297 275 ]"
  );

  return !(res1 && res2);
}
