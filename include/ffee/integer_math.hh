#pragma once

#include "ffee/types.hh"

namespace ffee {

namespace integer_math {

constexpr Integer pow(Integer base, Integer power) {
  return (power == 0) ? 1 : (base * pow(base, power - 1));
}

} // namespace integer_math

} // namespace ffee