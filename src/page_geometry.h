#pragma once

#include <qpdf/QPDFMatrix.hh>
#include <qpdf/QPDFObjectHandle.hh>
#include <qpdf/QPDFPageObjectHelper.hh>

#include "placement.h"

namespace isomorf {
Point getPageCenter(QPDFPageObjectHelper page);

QPDFMatrix getAnnotMatrix(QPDFPageObjectHelper page, const Matrix& m);
} // namespace isomorf
