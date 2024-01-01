#include "ffee/shape_function/lagrange.hh"

#include "ffee/ad_expression.hh"
#include "ffee/types.hh"

namespace ffee {

namespace shape_function {

Lagrange::Lagrange(Integer numPoints) : m_numPoints{numPoints} {}

ADExpression Lagrange::evaluate(Integer pointNum, Scalar x0) const {
  auto f = ADExpression::constant(1.0);
  auto x = ADExpression::monomial(x0);
  auto xp = ADExpression::constant(-1.0 + pointNum * 2.0 / (m_numPoints - 1));
  for (Integer i = 0; i < m_numPoints; i++) {
    if (i != pointNum) {
      auto xi = ADExpression::constant(-1.0 + i * 2.0 / (m_numPoints - 1));
      f *= (x - xi) / (xp - xi);
    }
  }
  return f;
}

} // namespace shape_function

} // namespace ffee