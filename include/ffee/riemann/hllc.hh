#pragma once

#include "Eigen/Dense"

#include "ffee/conserved_variables.hh"
#include "ffee/types.hh"

namespace ffee {

namespace riemann {

class Hllc {
public:
  Hllc(Scalar gammaOfGas);
  Hllc(const Hllc &) = delete;
  Hllc(Hllc &&) = delete;

  [[deprecated("Use ConservedVariables2 instead.")]]
  ConservedVariables flux(const ConservedVariables &Ul,
                          const ConservedVariables &Ur) const;
  ConservedVariables2 flux(const ConservedVariables2 &Ul,
                           const ConservedVariables2 &Ur) const;

private:
  Scalar m_gammaOfGas;
};

} // namespace riemann

} // namespace ffee