#pragma once

#include <cstdlib>
#include <source_location>

#include "fmt/core.h"

#include "ffee/types.hh"

namespace test {

inline bool approximate(ffee::Scalar lhs, ffee::Scalar rhs,
                        ffee::Scalar epsilon = 1e-10) {
  using ffee::Scalar;
  Scalar diff = lhs - rhs;
  diff = (diff >= 0.0) ? diff : -diff;
  return diff < epsilon;
}

inline void assertion(bool x, const std::source_location location =
                                  std::source_location::current()) {
  if (!x) {
    fmt::println(stderr, "{}:{}:{}: Assertion failed.", location.file_name(),
                 location.line(), location.column());
    std::abort();
  }
}

inline void assertion(
    ffee::Scalar lhs, ffee::Scalar rhs, ffee::Scalar epsilon = 1e-10,
    const std::source_location location = std::source_location::current()) {
  assertion(approximate(lhs, rhs, epsilon), location);
}

} // namespace test