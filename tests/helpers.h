#pragma once

#include <cmath>
#include <cstddef>
#include <cstdio>
#include <filesystem>
#include <functional>
#include <print>
#include <qpdf/QPDF.hh>
#include <qpdf/QPDFObjectHandle.hh>
#include <qpdf/QPDFPageDocumentHelper.hh>
#include <qpdf/QPDFPageObjectHelper.hh>
#include <qpdf/QPDFWriter.hh>
#include <string>
#include <vector>

inline bool isClose(const double& x, const double& y) {
  return (std::abs(x - y) <= 1e-9);
}

inline bool compareStrings(
    const std::string& name,
    const std::string& actual,
    const std::string& expected
) {
  bool result = true;
  if (actual != expected) {
    std::println(stderr, "Strings do not match for: {}", name);
    std::println(stderr, "Actual: {}", actual);
    std::println(stderr, "Expected: {}", expected);
    result = false;
  }
  return result;
}

template<typename Exception>
bool throws(const std::string& name, const std::function<void()>& action) {
  bool res = false;
  try {
    action();
  } catch (const Exception&) {
    res = true;
  }

  if (!res) {
    std::println(stderr, "Expected an exception for: {}", name);
  }

  return res;
}

inline void writeSource(const std::filesystem::path& path) {
  QPDF pdf;
  pdf.emptyPDF();
  for (int i = 0; i < 2; i++) {
    QPDFObjectHandle page = pdf.makeIndirectObject(
        "<< /Type /Page /MediaBox [0 0 300 400] /Resources << >> >>"_qpdf
    );
    page.replaceKey("/Contents", pdf.newStream("0 0 10 10 re f"));
    QPDFPageDocumentHelper(pdf).addPage(page, false);
  }
  const std::string name = path.string();
  QPDFWriter writer = QPDFWriter(pdf, name.c_str());
  writer.write();
}

inline bool checkPage(
    const std::string& name,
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
    std::println(stderr, "Number of pages is not equal to 2 for: {}", name);
    return false;
  }

  QPDFObjectHandle page = pages.at(index).getObjectHandle();

  std::string pageBox = page.getKey("/MediaBox").unparse();
  std::string pageContent =
      std::string(page.getKey("/Contents").getStreamData()->view());

  bool res1 = compareStrings(name + " MediaBox", pageBox, box);
  bool res2 = compareStrings(name + " content", pageContent, content);

  return res1 && res2;
}
