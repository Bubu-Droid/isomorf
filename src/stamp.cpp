#include "stamp.h"

#include <format>
#include <qpdf/QPDFMatrix.hh>
#include <qpdf/QPDFPageDocumentHelper.hh>
#include <string>

namespace isomorf {
void stampPage(
    QPDF& out,
    QPDFPageObjectHelper page,
    const Size& sheetSize,
    const Matrix& m
) {
  QPDFObjectHandle pageForm = page.getFormXObjectForPage();
  pageForm.getDict().replaceKey(
      "/BBox",
      QPDFObjectHandle::newArray(page.getCropBox().getArrayAsRectangle())
  );

  const QPDFObjectHandle stampForm = out.copyForeignObject(pageForm);

  QPDFObjectHandle sheet =
      "<< /Type /Page /Resources << /XObject << >> >> >>"_qpdf;
  sheet.getKey("/Resources").getKey("/XObject").replaceKey("/Page0", stampForm);
  sheet.replaceKey(
      "/MediaBox",
      QPDFObjectHandle::newArray(
          QPDFObjectHandle::Rectangle(
              0.0,
              0.0,
              sheetSize.width,
              sheetSize.height
          )
      )
  );
  std::string ctm = QPDFMatrix(m.a, m.b, m.c, m.d, m.e, m.f).unparse();
  std::string newContent = std::format("q\n{} cm\n/Page0 Do\nQ", ctm);
  sheet.replaceKey("/Contents", out.newStream(newContent));

  QPDFPageDocumentHelper(out).addPage(out.makeIndirectObject(sheet), false);
}
} // namespace isomorf
