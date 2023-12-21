#include "ffee/quadrature/gauss_lobatto.hh"

#include "./gauss_lobatto_coefficients.hh"

#include <cassert>

#include "ffee/types.hh"

namespace ffee {

namespace quadrature {

namespace gauss_lobatto {

Scalar point(Integer numPoints, Integer pointNum) {
  assert(numPoints <= _nMax);
  assert(pointNum < numPoints);
  return _x[numPoints - 2][pointNum];
}

Scalar weight(Integer numPoints, Integer pointNum) {
  assert(numPoints <= _nMax);
  assert(pointNum < numPoints);
  return _w[numPoints - 2][pointNum];
}

} // namespace gauss_lobatto

} // namespace quadrature

} // namespace ffee