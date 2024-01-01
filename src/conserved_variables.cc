#include "ffee/conserved_variables.hh"

#include "Eigen/Dense"

#include "ffee/constants.hh"
#include "ffee/types.hh"

namespace ffee {

ConservedVariables &
ConservedVariables::operator+=(const ConservedVariables &other) {
  rho += other.rho;
  rhoE += other.rhoE;
  rhoV += other.rhoV;
  rhoF += other.rhoF;
  return (*this);
}

ConservedVariables &
ConservedVariables::operator-=(const ConservedVariables &other) {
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

void ConservedVariables::setZero() {
  rho = 0.0;
  rhoE = 0.0;
  rhoV.setZero();
  rhoF.setZero();
}

Scalar &ConservedVariables::operator[](Integer index) {
  if (index == 0) {
    return rho;
  } else if (index < NumDim + 1) {
    return rhoV[index - 1];
  } else if (index == NumDim + 1) {
    return rhoE;
  } else {
    return rhoF[index - 2 - NumDim];
  }
  abort();
}

Scalar ConservedVariables::operator[](Integer index) const {
  if (index == 0) {
    return rho;
  } else if (index < NumDim + 1) {
    return rhoV[index - 1];
  } else if (index == NumDim + 1) {
    return rhoE;
  } else {
    return rhoF[index - 2 - NumDim];
  }
  abort();
}

Scalar &ConservedVariables2::rho() { return (*this)[0]; }
Scalar ConservedVariables2::rho() const { return (*this)[0]; }

Scalar &ConservedVariables2::rhou() { return (*this)[1]; }
Scalar ConservedVariables2::rhou() const { return (*this)[1]; }

Scalar &ConservedVariables2::rhoE() { return (*this)[1 + NumDim]; }
Scalar ConservedVariables2::rhoE() const { return (*this)[1 + NumDim]; }

Scalar &ConservedVariables2::rhoF(Integer index) {
  return (*this)[2 + NumDim + index];
}

Scalar ConservedVariables2::rhoF(Integer index) const {
  return (*this)[2 + NumDim + index];
}

Vector<NumDim> ConservedVariables2::getRhoV() const {
  return (*this)(Eigen::seqN(Eigen::fix<1>(), Eigen::fix<NumDim>()));
}

void ConservedVariables2::setRhoV(const Vector<NumDim> &rhoV) {
  (*this)(Eigen::seqN(Eigen::fix<1>(), Eigen::fix<NumDim>())) = rhoV;
}

} // namespace ffee