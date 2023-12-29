#pragma once

#include "Eigen/Dense"

#include "ffee/conserved_variables.hh"
#include "ffee/constants.hh"
#include "ffee/types.hh"

namespace ffee {

namespace riemann {

// ConservedVariables hllc(const ConservedVariables &Ul,
//                         const ConservedVariables &Ur, Scalar gammaOfGas);

class Hllc {
public:
  Hllc(Scalar gammaOfGas);

  ConservedVariables flux(const ConservedVariables &Ul,
                          const ConservedVariables &Ur) const;

private:
  Scalar m_gammaOfGas;
};

} // namespace riemann

} // namespace ffee