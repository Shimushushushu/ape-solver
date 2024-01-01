#include "ffee/shape_function/lagrange.hh"

#include "../utilities.hh"

#include "ffee/ad_expression.hh"
#include "ffee/types.hh"

int main() {
  using ffee::ADExpression;
  using ffee::Integer;
  using ffee::Scalar;
  using ffee::shape_function::Lagrange;

  for (Integer i = 0; i < 2; i++) {
    Lagrange l{3};
    for (Scalar x = -1.0; x < 1.0; x += 1e-2) {
      ADExpression f = l.evaluate(i, x);
      switch (i) {
      case 0:
        // 0.5 * x (x - 1)
        test::assertion(test::approximate(f.value(), 0.5 * x * (x - 1.0)));
        test::assertion(test::approximate(f.derivative(), x - 0.5));
        break;
      case 1:
        // -(x + 1) (x - 1)
        test::assertion(test::approximate(f.value(), -(x + 1.0) * (x - 1.0)));
        test::assertion(test::approximate(f.derivative(), -2.0 * x));
        break;
      case 2:
        // 0.5 * x (x + 1)
        test::assertion(test::approximate(f.value(), 0.5 * x * (x + 1.0)));
        test::assertion(test::approximate(f.derivative(), x + 0.5));
        break;
      }
    }
  }

  return 0;
}