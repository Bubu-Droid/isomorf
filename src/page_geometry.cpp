#include "page_geometry.h"

#include <stdexcept>

namespace isomorf {
Point getPageCenter(QPDFPageObjectHelper page) {
  const QPDFObjectHandle cropBox = page.getCropBox();
  if (!cropBox.isRectangle()) {
    throw std::runtime_error("page has no valid CropBox or MediaBox");
  }
  const QPDFObjectHandle::Rectangle pageBounds = cropBox.getArrayAsRectangle();
  Point pageCenterNaive = {
      (pageBounds.llx + pageBounds.urx) / 2.0,
      (pageBounds.lly + pageBounds.ury) / 2.0
  };
  Point pageCenterActual;

  const QPDFMatrix m = page.getMatrixForTransformations();
  m.transform(
      pageCenterNaive.x,
      pageCenterNaive.y,
      pageCenterActual.x,
      pageCenterActual.y
  );

  return pageCenterActual;
}

QPDFMatrix getAnnotMatrix(QPDFPageObjectHelper page, const Matrix& m) {
  QPDFMatrix annotMatrix(m.a, m.b, m.c, m.d, m.e, m.f);
  annotMatrix.concat(QPDFMatrix(page.getMatrixForTransformations()));
  return annotMatrix;
}
} // namespace isomorf
