#pragma once

#include <qpdf/QPDF.hh>
#include <vector>

#include "placement.h"

namespace isomorf {
void fixPageJumps(QPDF& in, QPDF& out, const std::vector<Matrix>& matrices);
}
