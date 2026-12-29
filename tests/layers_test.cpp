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

static void writeLayers(const std::filesystem::path& path) {
  QPDF pdf;
  pdf.emptyPDF();
  QPDFObjectHandle layer =
      pdf.makeIndirectObject("<< /Type /OCG /Name (secret) >>"_qpdf);
  const std::string ref = layer.unparse();

  QPDFObjectHandle page = pdf.makeIndirectObject(
      QPDFObjectHandle::parse(
          &pdf,
          "<< /Type /Page /MediaBox [0 0 300 400] /Resources << /Properties << /Layer0 "
              + ref + " >> >> >>"
      )
  );
  page.replaceKey(
      "/Contents",
      pdf.newStream("/OC /Layer0 BDC\n0 0 10 10 re f\nEMC")
  );
  QPDFPageDocumentHelper(pdf).addPage(page, false);

  pdf.getRoot().replaceKey(
      "/OCProperties",
      QPDFObjectHandle::parse(
          &pdf,
          "<< /OCGs [" + ref + "] /D << /OFF [" + ref + "] >> >>"
      )
  );

  const std::string name = path.string();
  QPDFWriter writer = QPDFWriter(pdf, name.c_str());
  writer.setMinimumPDFVersion("1.7");
  writer.write();
}

int main() {
  const std::filesystem::path dir = std::filesystem::temp_directory_path();
  const std::filesystem::path input = dir / "isomorf_layers_in.pdf";
  const std::filesystem::path output = dir / "isomorf_layers_out.pdf";
  std::filesystem::remove(output);
  writeLayers(input);

  const isomorf::Size sheetSize {500.0, 600.0};
  const isomorf::Placement plain;

  isomorf::impose(input, output, sheetSize, {plain});

  QPDF out;
  out.processFile(output.string().c_str());
  const std::vector<QPDFPageObjectHelper> sheets =
      QPDFPageDocumentHelper(out).getAllPages();
  if (sheets.size() != 1) {
    std::println(stderr, "Number of pages is not equal to 1");
    return 1;
  }

  QPDFObjectHandle layers = out.getRoot().getKey("/OCProperties");
  if (!layers.isDictionary()) {
    std::println(stderr, "No layers in the output");
    return 1;
  }

  QPDFObjectHandle form = sheets.at(0)
                              .getObjectHandle()
                              .getKey("/Resources")
                              .getKey("/XObject")
                              .getKey("/Page0");
  const std::string layer = form.getDict()
                                .getKey("/Resources")
                                .getKey("/Properties")
                                .getKey("/Layer0")
                                .unparse();
  const std::string all = layers.getKey("/OCGs").unparse();
  const std::string hidden = layers.getKey("/D").getKey("/OFF").unparse();

  bool res1 = compareStrings("all layers", all, "[ " + layer + " ]");
  bool res2 = compareStrings("hidden layers", hidden, "[ " + layer + " ]");
  bool res3 = compareStrings("PDF version", out.getPDFVersion(), "1.7");

  return !(res1 && res2 && res3);
}
