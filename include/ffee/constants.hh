#pragma once

#include "ffee/types.hh"

namespace ffee {

#ifdef NUM_DIMENIONS
constexpr Integer NumDim = NUM_DIMENIONS;
#else
constexpr Integer NumDim = 3;
#endif

#ifdef NUM_ORDERS
constexpr Integer NumDPoints = NUM_ORDERS;
#else
constexpr Integer NumDPoints = 2;
#endif

[[deprecated("Use NumDPoints instead.")]]
constexpr Integer NumInterpolationPointsPerDimension = NumDPoints;

#ifdef NUM_QUADRATURE_POINTS
constexpr Integer NumQuadraturePoints = NUM_QUADRATURE_POINTS;
#else
constexpr Integer NumVQPoints = 2;
constexpr Integer NumSQPoints = 2;
#endif

[[deprecated("Use NumVQPoints/NumSQPoints instead.")]]
constexpr Integer NumVolumeQuadraturePointsPerDimension = NumVQPoints;
[[deprecated("Use NumVQPoints/NumSQPoints instead.")]]
constexpr Integer NumSurfaceQuadraturePointsPerDimension = NumSQPoints;
[[deprecated("Use NumVQPoints/NumSQPoints instead.")]]
constexpr Integer NumQuadraturePoints = 2;
[[deprecated("Use NumDPoints instead.")]]
constexpr Integer NumOrders = NumDPoints;

#ifdef NUM_VARIABLES
constexpr Integer NumVariables = NUM_VARIABLES;
#else
constexpr Integer NumVariables = 2;
#endif

static_assert(NumDim >= 1);
static_assert(NumDPoints >= 2);
static_assert(NumSQPoints >= 2);
static_assert(NumVQPoints >= 2);
static_assert(NumVariables >= 0);

} // namespace ffee