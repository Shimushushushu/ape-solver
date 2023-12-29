#pragma once

#include "ffee/types.hh"

namespace test {

inline bool approximate(ffee::Scalar lhs, ffee::Scalar rhs, ffee::Scalar epsilon = 1e-10) {
  using ffee::Scalar;
  Scalar diff = lhs - rhs;
  diff = (diff >= 0.0) ? diff : -diff;
  return diff < epsilon;
}

} // namespace test