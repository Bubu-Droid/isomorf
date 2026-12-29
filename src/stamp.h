#pragma once

#include <qpdf/QPDF.hh>
#include <qpdf/QPDFPageObjectHelper.hh>

#include "isomorf/isomorf.h"
#include "placement.h"

namespace isomorf {
void stampPage(
    QPDF& out,
    QPDFPageObjectHelper page,
    const Size& sheetSize,
    const Matrix& m,
    const Color& background
);
}
