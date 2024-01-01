#pragma once

#include "ffee/ad_expression.hh"
#include "ffee/types.hh"

namespace ffee {

namespace shape_function {

class Lagrange {
public:
  Lagrange(Integer numPoints);
  Lagrange(const Lagrange &) = delete;
  Lagrange(Lagrange &&) = delete;

  ADExpression evaluate(Integer pointNum, Scalar x) const;

private:
  Integer m_numPoints;
};

} // namespace shape_function

} // namespace ffee