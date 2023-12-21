#include "ffee/shape_function/lagrange.hh"

#include "ffee/ad_expression.hh"
#include "ffee/types.hh"

namespace ffee {

namespace shape_function {

ADExpression lagrange(Integer numPoints, Integer pointNum, Scalar x0) {
  ADExpression f = ADExpression::constant(1.0);
  ADExpression x = ADExpression::monomial(x0);
  Scalar xp = -1.0 + pointNum * 2.0 / (numPoints - 1);
  for (Integer i = 0; i < numPoints; i++) {
    if (i != pointNum) {
      Scalar xi = -1.0 + i * 2.0 / (numPoints - 1);
      f *= (x - xi) / (xp - xi);
    }
  }
  return f;
}

} // namespace shape_function

} // namespace ffee