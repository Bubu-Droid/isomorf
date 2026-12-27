#include <cstddef>
#include <filesystem>
#include <print>
#include <qpdf/QPDF.hh>
#include <qpdf/QPDFObjectHandle.hh>
#include <qpdf/QPDFPageDocumentHelper.hh>
#include <qpdf/QPDFWriter.hh>
#include <stdexcept>
#include <string>
#include <vector>

#include "isomorf/isomorf.h"

static bool
compareStrings(const std::string& actual, const std::string& expected) {
  bool result = true;
  if (actual != expected) {
    std::println("Strings do not match!");
    std::println("Actual: {}", actual);
    std::println("Expected: {}", expected);
    result = false;
  }
  return result;
}

static void writeSource(const std::filesystem::path& path) {
  QPDF pdf;
  pdf.emptyPDF();
  for (int i = 0; i < 2; i++) {
    QPDFObjectHandle page = pdf.makeIndirectObject(
        "<< /Type /Page /MediaBox [0 0 300 400] /Resources << >> >>"_qpdf
    );
    page.replaceKey("/Contents", pdf.newStream("0 0 10 10 re f"));
    QPDFPageDocumentHelper(pdf).addPage(page, false);
  }
  QPDFWriter writer(pdf, path.string().c_str());
  writer.write();
}

static bool isRejected(
    const std::string& name,
    const std::filesystem::path& input,
    const std::filesystem::path& output,
    const isomorf::Size& sheetSize,
    const std::vector<isomorf::Placement>& placements
) {
  bool res = false;
  try {
    isomorf::impose(input, output, sheetSize, placements);
  } catch (const std::invalid_argument&) {
    res = true;
  }

  if (!res) {
    std::println("Expected an exception for: {}", name);
  }
  return res;
}

static bool checkPage(
    const std::filesystem::path& path,
    const std::size_t& index,
    const std::string& box,
    const std::string& content
) {
  QPDF in;
  in.processFile(path.string().c_str());

  const std::vector<QPDFPageObjectHelper> pages =
      QPDFPageDocumentHelper(in).getAllPages();

  if (pages.size() != 2) {
    std::println("Number of pages is not equal to 2!");
    return false;
  }

  QPDFObjectHandle page = pages.at(index).getObjectHandle();

  std::string pageBox = page.getKey("/MediaBox").unparse();
  std::string pageContent =
      std::string(page.getKey("/Contents").getStreamData()->view());

  bool res1 = compareStrings(pageBox, box);
  bool res2 = compareStrings(pageContent, content);

  return res1 && res2;
}

int main() {
  const std::filesystem::path dir = std::filesystem::temp_directory_path();
  const std::filesystem::path input = dir / "isomorf_in.pdf";
  const std::filesystem::path output = dir / "isomorf_out.pdf";
  const std::filesystem::path missing = dir / "isomorf_missing.pdf";
  std::filesystem::remove(output);
  writeSource(input);

  const isomorf::Size sheetSize {500.0, 600.0};
  const isomorf::Placement plain;
  const isomorf::Placement turned {{0.0, 0.0}, 90.0, 1.0};
  const isomorf::Placement noScale {{0.0, 0.0}, 0.0, 0.0};

  bool res1 =
      isRejected("missing input", missing, output, sheetSize, {plain, plain});
  bool res2 = isRejected("same file", input, input, sheetSize, {plain, plain});
  bool res3 = isRejected("one placement", input, output, sheetSize, {plain});
  bool res4 =
      isRejected("no width", input, output, {0.0, 600.0}, {plain, plain});
  bool res5 =
      isRejected("no height", input, output, {500.0, 0.0}, {plain, plain});
  bool res6 =
      isRejected("no scale", input, output, sheetSize, {plain, noScale});

  bool res7 = checkPage(input, 0, "[ 0 0 300 400 ]", "0 0 10 10 re f");

  bool res8 = !std::filesystem::exists(output);
  isomorf::impose(input, output, sheetSize, {plain, turned});

  bool res9 = checkPage(
      output,
      0,
      "[ 0 0 500 600 ]",
      "q\n1 0 0 1 100 100 cm\n/Page0 Do\nQ"
  );
  bool res10 = checkPage(
      output,
      1,
      "[ 0 0 500 600 ]",
      "q\n0 -1 1 0 50 450 cm\n/Page0 Do\nQ"
  );

  return !(
      (res1 && res2 && res3 && res4 && res5 && res6) && res7 && res8
      && (res9 && res10)
  );
}
