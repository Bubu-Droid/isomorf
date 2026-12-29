#include "stamp.h"

#include <format>
#include <qpdf/QPDFMatrix.hh>
#include <qpdf/QPDFPageDocumentHelper.hh>
#include <string>

#include "isomorf/isomorf.h"

namespace isomorf {
void stampPage(
    QPDF& out,
    QPDFPageObjectHelper page,
    const Size& sheetSize,
    const Matrix& m,
    const Color& background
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

  std::string fill = std::format(
      "q\n{:.5f} {:.5f} {:.5f} rg\n0 0 {:.5f} {:.5f} re\nf\nQ\n",
      background.red,
      background.green,
      background.blue,
      sheetSize.width,
      sheetSize.height
  );

  std::string newContent = fill + std::format("q\n{} cm\n/Page0 Do\nQ", ctm);
  sheet.replaceKey("/Contents", out.newStream(newContent));

  sheet = out.makeIndirectObject(sheet);
  QPDFPageDocumentHelper(out).addPage(sheet, false);

  QPDFMatrix annotMatrix(m.a, m.b, m.c, m.d, m.e, m.f);
  annotMatrix.concat(QPDFMatrix(page.getMatrixForTransformations()));
  QPDFPageObjectHelper(sheet).copyAnnotations(page, annotMatrix);
}
} // namespace isomorf
