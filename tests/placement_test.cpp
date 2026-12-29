#include "placement.h"

#include <cstdio>
#include <print>
#include <string>

#include "helpers.h"
#include "isomorf/isomorf.h"

static bool compareMatrices(
    const std::string& name,
    const isomorf::Matrix& X,
    const isomorf::Matrix& Y
) {
  const bool result = (isClose(X.a, Y.a)) && (isClose(X.b, Y.b))
      && (isClose(X.c, Y.c)) && (isClose(X.d, Y.d)) && (isClose(X.e, Y.e))
      && (isClose(X.f, Y.f));
  if (!result) {
    std::println(stderr, "Matrices do not match for: {}", name);
    std::println(
        stderr,
        "Actual: [{}, {}, {}, {}, {}, {}]",
        X.a,
        X.b,
        X.c,
        X.d,
        X.e,
        X.f
    );
    std::println(
        stderr,
        "Expected: [{}, {}, {}, {}, {}, {}]",
        Y.a,
        Y.b,
        Y.c,
        Y.d,
        Y.e,
        Y.f
    );
  }
  return result;
}

int main() {
  const isomorf::Size sheetSize {500.0, 500.0};
  const isomorf::Matrix X =
      isomorf::placementMatrix({100.0, 150.0}, sheetSize, {0.0, 0.0}, 0.0, 1.0);
  const isomorf::Matrix Y =
      isomorf::placementMatrix({150.0, 100.0}, sheetSize, {0.0, 0.0}, 0.0, 1.0);
  const isomorf::Matrix Z = isomorf::placementMatrix(
      {100.0, 150.0},
      sheetSize,
      {72.0, 0.0},
      90.0,
      0.5
  );
  const isomorf::Matrix W = isomorf::placementMatrix(
      {100.0, 150.0},
      sheetSize,
      {72.0, -36.0},
      0.0,
      1.0
  );

  const bool res1 = compareMatrices(
      "portrait page, no transformation",
      X,
      {1.0, 0.0, 0.0, 1.0, 150.0, 100.0}
  );
  const bool res2 = compareMatrices(
      "landscape page, no transformation",
      Y,
      {1.0, 0.0, 0.0, 1.0, 100.0, 150.0}
  );
  const bool res3 = compareMatrices(
      "offset, rotated and scaled",
      Z,
      {0.0, -0.5, 0.5, 0.0, 247.0, 300.0}
  );

  const bool res4 = compareMatrices(
      "offset in both directions",
      W,
      {1.0, 0.0, 0.0, 1.0, 222.0, 64.0}
  );

  return !(res1 && res2 && res3 && res4);
}
