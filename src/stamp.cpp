#include "stamp.h"

#include <format>
#include <qpdf/QPDFAnnotationObjectHelper.hh>
#include <qpdf/QPDFMatrix.hh>
#include <qpdf/QPDFObjectHandle.hh>
#include <qpdf/QPDFPageDocumentHelper.hh>
#include <string>

#include "isomorf/isomorf.h"
#include "page_geometry.h"

namespace isomorf {
static void moveQuadPoints(QPDFObjectHandle annotation, const QPDFMatrix& m) {
  QPDFObjectHandle points = annotation.getKey("/QuadPoints");
  if (!points.isArray()) {
    return;
  }

  QPDFObjectHandle newPoints = QPDFObjectHandle::newArray();
  for (int i = 0; i + 1 < points.getArrayNItems(); i += 2) {
    Point point;
    m.transform(
        points.getArrayItem(i).getNumericValue(),
        points.getArrayItem(i + 1).getNumericValue(),
        point.x,
        point.y
    );
    newPoints.appendItem(QPDFObjectHandle::newReal(point.x, 5));
    newPoints.appendItem(QPDFObjectHandle::newReal(point.y, 5));
  }
  annotation.replaceKey("/QuadPoints", newPoints);
}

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
      QPDFObjectHandle::newArray(getPageBox(page))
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
  QPDFPageDocumentHelper::get(out).addPage(sheet, false);

  const QPDFMatrix annotMatrix = getAnnotMatrix(page, m);
  QPDFPageObjectHelper sheetPage = QPDFPageObjectHelper(sheet);
  sheetPage.copyAnnotations(page, annotMatrix);

  // copyAnnotations doesn't move /QuadPoints
  for (QPDFAnnotationObjectHelper& annotation : sheetPage.getAnnotations()) {
    moveQuadPoints(annotation.getObjectHandle(), annotMatrix);
  }
}
} // namespace isomorf
