#pragma once

#include "ffee/constants.hh"
#include "ffee/types.hh"

namespace ffee {

struct ConservedVariables {
  Vector<NumDim> rhoV;
  Vector<NumVariables> rhoF;
  Scalar rho;
  Scalar rhoE;

  ConservedVariables &operator+=(const ConservedVariables &other);
  ConservedVariables &operator-=(const ConservedVariables &other);
  ConservedVariables &operator*=(Scalar k);

  Scalar &operator[](Integer index);
  Scalar operator[](Integer index) const;

  void setZero();
};

struct ConservedVariables2 : public Vector<2 + NumDim + NumVariables> {
  Scalar &rho();
  Scalar rho() const;
  Scalar &rhou();
  Scalar rhou() const;
  Scalar &rhoE();
  Scalar rhoE() const;
  Scalar &rhoF(Integer index);
  Scalar rhoF(Integer index) const;
  Vector<NumDim> getRhoV() const;
  void setRhoV(const Vector<NumDim> &rhoV);
};

} // namespace ffee