#include "ffee/integer_math.hh"

#include "./utilities.hh"

#include <cassert>
#include <cmath>

#include "ffee/types.hh"

int main() {
  using ffee::Integer;

  for (Integer base = 0; base < 10; base++) {
    for (Integer n = 0; n < 4; n++) {
      if (base == 0 && n == 0) {
        assert(pow(base, n) == 1);
      } else {
        assert(test::approximate(ffee::integer_math::pow(base, n),
                                 std::pow(base, n)));
      }
    }
  }

  return 0;
}