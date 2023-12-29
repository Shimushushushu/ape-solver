#pragma once

#include "ffee/constants.hh"
#include "ffee/types.hh"

namespace ffee {

struct ConservedVariables {
  Scalar rho;
  Scalar rhoE;
  Vector<NumDimensions> rhoV;
  Vector<NumVariables> rhoF;

  ConservedVariables &operator+=(const ConservedVariables &other);
  ConservedVariables &operator-=(const ConservedVariables &other);
  ConservedVariables &operator*=(Scalar k);
};

} // namespace ffee