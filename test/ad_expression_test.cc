#include "ffee/ad_expression.hh"

#include "./utilities.hh"

int main() {
  using ffee::ADExpression;

  ADExpression x = ADExpression::monomial(2.0);
  ADExpression c = ADExpression::constant(1.0);
  test::assertion((x + c).value(), 3.0);
  test::assertion((x - c).value(), 1.0);
  test::assertion((x * c).value(), 2.0);
  test::assertion((x / c).value(), 2.0);
  test::assertion((x + c).derivative(), 1.0);
  test::assertion((x - c).derivative(), 1.0);
  test::assertion((x * c).derivative(), 1.0);
  test::assertion((x / c).derivative(), 1.0);
  test::assertion((x * x).derivative(), 4.0);
  test::assertion((x / x).derivative(), 0.0);

  return 0;
}