#include "stamp.h"

#include <print>
#include <qpdf/QPDFObjectHandle.hh>
#include <qpdf/QPDFPageDocumentHelper.hh>
#include <string>
#include <vector>

static bool compareStrings(
    const std::string& name,
    const std::string& actual,
    const std::string& expected
) {
  bool result = true;
  if (actual != expected) {
    std::println("Strings do not match for: {}", name);
    std::println("Actual: {}", actual);
    std::println("Expected: {}", expected);
    result = false;
  }
  return result;
}

int main() {
  QPDF in;
  in.emptyPDF();
  QPDFObjectHandle page = in.makeIndirectObject(
      "<< /Type /Page /MediaBox [0 0 300 400] /TrimBox [20 20 100 380] /Resources << >> >>"_qpdf
  );
  page.replaceKey("/Contents", in.newStream("0 0 10 10 re f"));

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
    std::println("Number of pages is not equal to 1!");
    return 1;
  }

  QPDFObjectHandle sheet = sheets.at(0).getObjectHandle();
  QPDFObjectHandle form =
      sheet.getKey("/Resources").getKey("/XObject").getKey("/Page0");

  std::string sheetBox = sheet.getKey("/MediaBox").unparse();
  std::string formBox = form.getDict().getKey("/BBox").unparse();
  std::string sheetContent =
      std::string(sheet.getKey("/Contents").getStreamData()->view());

  bool res1 = compareStrings("sheet MediaBox", sheetBox, "[ 0 0 500 600 ]");
  bool res2 = compareStrings("form BBox", formBox, "[ 0 0 300 400 ]");
  bool res3 = compareStrings(
      "sheet content",
      sheetContent,
      "q\n1.00000 0.50000 0.00000 rg\n0 0 500.00000 600.00000 re\nf\nQ\nq\n0 -0.5 0.5 0 222 325 cm\n/Page0 Do\nQ"
  );

  return !(res1 && res2 && res3);
}
