#pragma once

#include "ffee/integer_math.hh"
#include "ffee/types.hh"

namespace ffee {

#ifdef NUM_DIMENIONS
constexpr Integer NumDimensions = NUM_DIMENIONS;
#else
constexpr Integer NumDimensions = 2;
#endif

#ifdef NUM_ORDERS
constexpr Integer NumOrders = NUM_ORDERS;
#else
constexpr Integer NumOrders = 2;
#endif

#ifdef NUM_QUADRATURE_POINTS
constexpr Integer NumQuadraturePoints = NUM_QUADRATURE_POINTS;
#else
constexpr Integer NumQuadraturePoints = 2;
#endif

#ifdef NUM_VARIABLES
constexpr Integer NumVariables = NUM_VARIABLES;
#else
constexpr Integer NumVariables = 0;
#endif

static_assert(NumDimensions >= 1);
static_assert(NumOrders >= 2);
static_assert(NumQuadraturePoints >= 2);
static_assert(NumVariables >= 0);

} // namespace ffee