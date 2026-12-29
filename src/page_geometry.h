#pragma once

#include <qpdf/QPDFMatrix.hh>
#include <qpdf/QPDFObjectHandle.hh>
#include <qpdf/QPDFPageObjectHelper.hh>

#include "isomorf/isomorf.h"
#include "placement.h"

namespace isomorf {
QPDFObjectHandle::Rectangle getPageBox(QPDFPageObjectHelper page);

Point getPageCenter(QPDFPageObjectHelper page);

QPDFMatrix getAnnotMatrix(QPDFPageObjectHelper page, const Matrix& m);
} // namespace isomorf
