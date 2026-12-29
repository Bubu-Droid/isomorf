#include "page_geometry.h"

#include <algorithm>
#include <stdexcept>

namespace isomorf {
QPDFObjectHandle::Rectangle getPageBox(QPDFPageObjectHelper page) {
  const QPDFObjectHandle mediaBox = page.getMediaBox();
  const QPDFObjectHandle cropBox = page.getCropBox();
  if (!mediaBox.isRectangle() || !cropBox.isRectangle()) {
    throw std::runtime_error("page has no valid CropBox or MediaBox");
  }

  const QPDFObjectHandle::Rectangle media = mediaBox.getArrayAsRectangle();
  const QPDFObjectHandle::Rectangle crop = cropBox.getArrayAsRectangle();
  const QPDFObjectHandle::Rectangle overlap = QPDFObjectHandle::Rectangle(
      std::max(media.llx, crop.llx),
      std::max(media.lly, crop.lly),
      std::min(media.urx, crop.urx),
      std::min(media.ury, crop.ury)
  );

  if (overlap.llx >= overlap.urx || overlap.lly >= overlap.ury) {
    return media;
  }
  return overlap;
}

Point getPageCenter(QPDFPageObjectHelper page) {
  const QPDFObjectHandle::Rectangle pageBounds = getPageBox(page);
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
  QPDFMatrix annotMatrix = QPDFMatrix(m.a, m.b, m.c, m.d, m.e, m.f);
  annotMatrix.concat(QPDFMatrix(page.getMatrixForTransformations()));
  return annotMatrix;
}
} // namespace isomorf
