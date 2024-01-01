#include "ffee/quadrature/gauss_lobatto.hh"

#include "./gauss_lobatto_coefficients.hh"

#include <cassert>

#include "ffee/types.hh"

namespace ffee {

namespace quadrature {

GaussLobatto::GaussLobatto(Integer numPoints) : m_numPoints{numPoints} {
  assert(m_numPoints <= gauss_lobatto::nMax);
}

Scalar GaussLobatto::point(Integer pointNum) const {
  assert(pointNum < m_numPoints);
  return gauss_lobatto::x[m_numPoints - 2][pointNum];
}

Scalar GaussLobatto::weight(Integer pointNum) const {
  assert(pointNum < m_numPoints);
  return gauss_lobatto::w[m_numPoints - 2][pointNum];
}

} // namespace quadrature

} // namespace ffee