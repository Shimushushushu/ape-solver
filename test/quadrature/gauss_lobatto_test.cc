#include "ffee/quadrature/gauss_lobatto.hh"

#include "../utilities.hh"

#include <cmath>

#include "ffee/types.hh"

int main() {
  using ffee::Integer;
  using ffee::Scalar;
  using ffee::quadrature::GaussLobatto;

  for (Integer n = 2; n < 8; n++) {
    GaussLobatto gl{n}; 
    for (Integer m = 0; m <= (2 * n - 3); m++) {
      Scalar integral = 0.0;
      for (Integer i = 0; i < n; i++) {
        Scalar x = gl.point(i);
        Scalar w = gl.weight(i);
        integral += w * pow(x, m);
      }
      Scalar exact = 0.0;
      if (m % 2 == 0) {
        exact = 2.0 / (m + 1);
      }
      test::assertion(integral, exact);
    }
  }

  return 0;
}