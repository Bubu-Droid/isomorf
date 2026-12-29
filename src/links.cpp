#include "links.h"

#include <cstddef>
#include <map>
#include <qpdf/QPDFMatrix.hh>
#include <qpdf/QPDFObjGen.hh>
#include <qpdf/QPDFObjectHandle.hh>
#include <qpdf/QPDFOutlineDocumentHelper.hh>
#include <qpdf/QPDFPageDocumentHelper.hh>
#include <qpdf/QPDFPageObjectHelper.hh>

#include "isomorf/isomorf.h"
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

static std::vector<QPDFObjectHandle>
getAnnotations(QPDFPageObjectHelper page) {
  std::vector<QPDFObjectHandle> annotations;
  QPDFObjectHandle list = page.getObjectHandle().getKey("/Annots");
  if (!list.isArray()) {
    return annotations;
  }

  // QPDF skips broken entries when it copies the list, so skip them here too
  for (int i = 0; i < list.getArrayNItems(); i++) {
    QPDFObjectHandle annotation = list.getArrayItem(i);
    if (annotation.isDictionary()) {
      annotations.push_back(annotation);
    }
  }
  return annotations;
}

void fixPageJumps(QPDF& in, QPDF& out, const std::vector<Matrix>& matrices) {
  const std::vector<QPDFPageObjectHelper> pages =
      QPDFPageDocumentHelper::get(in).getAllPages();
  const std::vector<QPDFPageObjectHelper> sheets =
      QPDFPageDocumentHelper::get(out).getAllPages();

  std::map<QPDFObjGen, std::size_t> pageIndex;
  for (std::size_t i = 0; i < pages.size(); i++) {
    pageIndex[pages[i].getObjectHandle().getObjGen()] = i;
  }

  for (std::size_t i = 0; i < pages.size(); i++) {
    const std::vector<QPDFObjectHandle> oldLinks = getAnnotations(pages[i]);
    const std::vector<QPDFObjectHandle> newLinks = getAnnotations(sheets[i]);
    if (oldLinks.size() != newLinks.size()) {
      continue;
    }

    for (std::size_t j = 0; j < oldLinks.size(); j++) {
      QPDFObjectHandle oldLink = oldLinks[j];
      if (!oldLink.getKey("/Subtype").isNameAndEquals("/Link")) {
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
      QPDFObjectHandle newLink = newLinks[j];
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
