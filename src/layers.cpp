#include "layers.h"

#include <qpdf/QPDFObjectHandle.hh>

namespace isomorf {
void copyLayers(QPDF& in, QPDF& out) {
  QPDFObjectHandle layers = in.getRoot().getKey("/OCProperties");
  if (!layers.isDictionary()) {
    return;
  }

  if (!layers.isIndirect()) {
    layers = in.makeIndirectObject(layers);
  }
  out.getRoot().replaceKey("/OCProperties", out.copyForeignObject(layers));
}
} // namespace isomorf
