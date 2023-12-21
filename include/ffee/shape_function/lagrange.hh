#pragma once

#include "ffee/ad_expression.hh"
#include "ffee/types.hh"

namespace ffee {

namespace shape_function {

ADExpression lagrange(Integer numPoints, Integer pointNum, Scalar x);

}

} // namespace ffee