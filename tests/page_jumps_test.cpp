#include <cstdio>
#include <filesystem>
#include <print>
#include <qpdf/QPDF.hh>
#include <qpdf/QPDFObjectHandle.hh>
#include <qpdf/QPDFPageDocumentHelper.hh>
#include <qpdf/QPDFPageObjectHelper.hh>
#include <qpdf/QPDFWriter.hh>
#include <string>
#include <vector>

#include "helpers.h"
#include "impose.h"
#include "isomorf/isomorf.h"

static void
writeJumps(const std::filesystem::path& path, const long long& rotate) {
  QPDF pdf;
  pdf.emptyPDF();
  QPDFObjectHandle page1 = pdf.makeIndirectObject(
      "<< /Type /Page /MediaBox [0 0 300 400] /Resources << >> >>"_qpdf
  );
  QPDFObjectHandle page2 = pdf.makeIndirectObject(
      "<< /Type /Page /MediaBox [0 0 300 400] /Resources << >> >>"_qpdf
  );
  page2.replaceKey("/Rotate", QPDFObjectHandle::newInteger(rotate));
  QPDFPageDocumentHelper(pdf).addPage(page1, false);
  QPDFPageDocumentHelper(pdf).addPage(page2, false);

  const std::string ref = page2.unparse();
  const std::string start = "<< /Type /Annot /Subtype /Link /Rect [0 0 9 9] ";
  page1.replaceKey(
      "/Annots",
      QPDFObjectHandle::parse(
          &pdf,
          "[ null " + start + "/Dest [" + ref + " /XYZ 50 120 null] >> " + start
              + "/A << /S /GoTo /D [" + ref + " /XYZ 50 120 null] >> >> "
              + start + "/Dest (chapter) >> " + start + "/Dest [" + ref
              + " /Fit] >> " + start + "/Dest /chapter >> ]"
      )
  );
  pdf.getRoot().replaceKey(
      "/Names",
      QPDFObjectHandle::parse(
          &pdf,
          "<< /Dests << /Names [(chapter) << /D [" + ref
              + " /XYZ 50 120 null] >>] >> >>"
      )
  );
  pdf.getRoot().replaceKey(
      "/Dests",
      QPDFObjectHandle::parse(
          &pdf,
          "<< /chapter [" + ref + " /XYZ 50 120 null] >>"
      )
  );

  const std::string name = path.string();
  QPDFWriter writer = QPDFWriter(pdf, name.c_str());
  writer.write();
}

static bool checkJump(
    const std::string& name,
    const std::filesystem::path& path,
    const int& index,
    const std::string& expected
) {
  QPDF in;
  in.processFile(path.string().c_str());
  const std::vector<QPDFPageObjectHelper> sheets =
      QPDFPageDocumentHelper(in).getAllPages();

  QPDFObjectHandle links = sheets.at(0).getObjectHandle().getKey("/Annots");
  QPDFObjectHandle link = links.getArrayItem(index);
  if (link.hasKey("/A")) {
    std::println(stderr, "Action is not removed for: {}", name);
    return false;
  }

  QPDFObjectHandle dest = link.getKey("/Dest");
  if (!dest.isArray()) {
    std::println(stderr, "No destination for: {}", name);
    return false;
  }

  const std::string sheet2 = sheets.at(1).getObjectHandle().unparse();
  bool res1 =
      compareStrings(name + " sheet", dest.getArrayItem(0).unparse(), sheet2);
  dest.eraseItem(0);
  bool res2 = compareStrings(name + " position", dest.unparse(), expected);

  return res1 && res2;
}

int main() {
  const std::filesystem::path dir = std::filesystem::temp_directory_path();
  const std::filesystem::path input = dir / "isomorf_jumps_in.pdf";
  const std::filesystem::path output = dir / "isomorf_jumps_out.pdf";
  std::filesystem::remove(output);
  writeJumps(input, 0);

  const isomorf::Size sheetSize {500.0, 600.0};
  const isomorf::Placement plain;
  const isomorf::Placement turned {{0.0, 0.0}, 90.0, 1.0};

  isomorf::impose(input, output, sheetSize, {plain, turned});

  bool res1 = checkJump("direct", output, 0, "[ /XYZ 170 400 null ]");
  bool res2 = checkJump("action", output, 1, "[ /XYZ 170 400 null ]");
  bool res3 = checkJump("named", output, 2, "[ /XYZ 170 400 null ]");
  bool res4 = checkJump("fit", output, 3, "[ /Fit ]");
  bool res5 = checkJump("old name", output, 4, "[ /XYZ 170 400 null ]");

  writeJumps(input, 90);
  isomorf::impose(input, output, sheetSize, {plain, turned});

  bool res6 = checkJump("rotated page", output, 0, "[ /XYZ 350 380 null ]");

  return !(res1 && res2 && res3 && res4 && res5 && res6);
}
