#include "ffee/shape_function/lagrange.hh"

#include "../utilities.hh"

#include <cassert>

#include "ffee/ad_expression.hh"
#include "ffee/types.hh"

int main() {
  using ffee::ADExpression;
  using ffee::Integer;
  using ffee::Scalar;
  using ffee::shape_function::lagrange;

  for (Integer i = 0; i < 2; i++) {
    for (Scalar x = -1.0; x < 1.0; x += 1e-2) {
      ADExpression f = lagrange(3, i, x);
      switch (i) {
      case 0:
        // 0.5 * x (x - 1)
        assert(test::approximate(f.value(), 0.5 * x * (x - 1.0)));
        assert(test::approximate(f.derivative(), x - 0.5));
        break;
      case 1:
        // -(x + 1) (x - 1)
        assert(test::approximate(f.value(), -(x + 1.0) * (x - 1.0)));
        assert(test::approximate(f.derivative(), -2.0 * x));
        break;
      case 2:
        // 0.5 * x (x + 1)
        assert(test::approximate(f.value(), 0.5 * x * (x + 1.0)));
        assert(test::approximate(f.derivative(), x + 0.5));
        break;
      }
    }
  }

  return 0;
}