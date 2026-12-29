#include "links.h"

#include <cstddef>
#include <map>
#include <qpdf/QPDFMatrix.hh>
#include <qpdf/QPDFObjectHandle.hh>
#include <qpdf/QPDFOutlineDocumentHelper.hh>
#include <qpdf/QPDFPageDocumentHelper.hh>
#include <qpdf/QPDFPageObjectHelper.hh>

#include "page_geometry.h"

namespace isomorf {
static QPDFObjectHandle getDestination(QPDF& in, QPDFObjectHandle link) {
  QPDFObjectHandle dest = link.getKey("/Dest");

  QPDFObjectHandle action = link.getKey("/A");
  if (action.isDictionary() && action.getKey("/S").isNameAndEquals("/GoTo")) {
    dest = action.getKey("/D");
  }

  if (dest.isName() || dest.isString()) {
    dest = QPDFOutlineDocumentHelper::get(in).resolveNamedDest(dest);
  }
  if (dest.isDictionary()) {
    dest = dest.getKey("/D");
  }

  return dest;
}

static QPDFObjectHandle moveDestination(
    QPDFObjectHandle dest,
    QPDFObjectHandle sheet,
    const QPDFMatrix& m
) {
  QPDFObjectHandle newDest = QPDFObjectHandle::newArray();
  newDest.appendItem(sheet);

  if (dest.getArrayNItems() == 5 && dest.getArrayItem(1).isNameAndEquals("/XYZ")
      && dest.getArrayItem(2).isNumber() && dest.getArrayItem(3).isNumber()) {
    Point corner;
    m.transform(
        dest.getArrayItem(2).getNumericValue(),
        dest.getArrayItem(3).getNumericValue(),
        corner.x,
        corner.y
    );
    newDest.appendItem(QPDFObjectHandle::newName("/XYZ"));
    newDest.appendItem(QPDFObjectHandle::newReal(corner.x, 5));
    newDest.appendItem(QPDFObjectHandle::newReal(corner.y, 5));
    newDest.appendItem(dest.getArrayItem(4));
  } else {
    newDest.appendItem(QPDFObjectHandle::newName("/Fit"));
  }

  return newDest;
}

void fixPageJumps(QPDF& in, QPDF& out, const std::vector<Matrix>& matrices) {
  const std::vector<QPDFPageObjectHelper> pages =
      QPDFPageDocumentHelper(in).getAllPages();
  const std::vector<QPDFPageObjectHelper> sheets =
      QPDFPageDocumentHelper(out).getAllPages();

  std::map<QPDFObjGen, std::size_t> pageIndex;
  for (std::size_t i = 0; i < pages.size(); i++) {
    pageIndex[pages[i].getObjectHandle().getObjGen()] = i;
  }

  for (std::size_t i = 0; i < pages.size(); i++) {
    QPDFObjectHandle oldLinks = pages[i].getObjectHandle().getKey("/Annots");
    QPDFObjectHandle newLinks = sheets[i].getObjectHandle().getKey("/Annots");
    if (!oldLinks.isArray() || !newLinks.isArray()
        || oldLinks.getArrayNItems() != newLinks.getArrayNItems()) {
      continue;
    }

    for (int j = 0; j < oldLinks.getArrayNItems(); j++) {
      QPDFObjectHandle oldLink = oldLinks.getArrayItem(j);
      if (!oldLink.isDictionary()
          || !oldLink.getKey("/Subtype").isNameAndEquals("/Link")) {
        continue;
      }

      QPDFObjectHandle dest = getDestination(in, oldLink);
      if (!dest.isArray() || dest.getArrayNItems() == 0) {
        continue;
      }

      const QPDFObjGen target = dest.getArrayItem(0).getObjGen();
      if (!pageIndex.contains(target)) {
        continue;
      }

      const std::size_t k = pageIndex.at(target);
      QPDFObjectHandle newLink = newLinks.getArrayItem(j);
      newLink.removeKey("/A");
      newLink.replaceKey(
          "/Dest",
          moveDestination(
              dest,
              sheets[k].getObjectHandle(),
              getAnnotMatrix(pages[k], matrices[k])
          )
      );
    }
  }
}
} // namespace isomorf
