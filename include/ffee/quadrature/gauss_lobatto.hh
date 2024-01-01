#pragma once

#include "ffee/types.hh"

namespace ffee {

namespace quadrature {

class GaussLobatto {
public:
  GaussLobatto(Integer numPoints);
  GaussLobatto(const GaussLobatto &) = delete;
  GaussLobatto(GaussLobatto &&) = delete;

  Scalar point(Integer pointNum) const;
  Scalar weight(Integer pointNum) const;

private:
  Integer m_numPoints;
};

// namespace gauss_lobatto {

// // Scalar point(Integer numPoints, Integer pointNum);
// // Scalar weight(Integer numPoints, Integer pointNum);

// } // namespace gauss_lobatto

} // namespace quadrature

} // namespace ffee