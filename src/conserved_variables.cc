#include "ffee/conserved_variables.hh"

#include "Eigen/Dense"

#include "ffee/constants.hh"
#include "ffee/types.hh"

namespace ffee {

ConservedVariables &ConservedVariables::operator+=(const ConservedVariables &other) {
  rho += other.rho;
  rhoE += other.rhoE;
  rhoV += other.rhoV;
  rhoF += other.rhoF;
  return (*this);
}

ConservedVariables &ConservedVariables::operator-=(const ConservedVariables &other) {
  rho -= other.rho;
  rhoE -= other.rhoE;
  rhoV -= other.rhoV;
  rhoF -= other.rhoF;
  return (*this);
}

ConservedVariables &ConservedVariables::operator*=(Scalar k) {
  rho *= k;
  rhoE *= k;
  rhoV *= k;
  rhoF *= k;
  return (*this);
}

} // namespace ffee