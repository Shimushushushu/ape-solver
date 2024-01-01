#include "ffee/riemann/hllc.hh"

#include "../utilities.hh"
#include "./hllc_answer.hh"

#include "ffee/conserved_variables.hh"
#include "ffee/constants.hh"
#include "ffee/types.hh"

int main() {
  using ffee::ConservedVariables2;
  using ffee::Integer;
  using ffee::Scalar;
  using ffee::riemann::Hllc;

  Scalar gammaOfGas = 1.4;
  Integer N = ffee::riemann::hllc::N;
  Scalar dx = 1.0 / (N - 1);
  Scalar dt = 1.0 / 3.0 / (N - 1);

  ConservedVariables2 *U = new ConservedVariables2[N];
  ConservedVariables2 *F = new ConservedVariables2[N - 1];

  for (Integer i = 0; i < N; i++) {
    U[i].setZero();
    if (i * dx < 0.3) {
      U[i].rho() = 1.0;
      U[i].rhou() = U[i].rho() * 0.75;
      U[i].rhoE() = 1.0 / (gammaOfGas - 1.0) +
                    0.5 * U[i].rhou() * U[i].rhou() / U[i].rho();
    } else {
      U[i].rho() = 0.125;
      U[i].rhou() = U[i].rho() * 0.0;
      U[i].rhoE() = 0.1 / (gammaOfGas - 1.0) +
                    0.5 * U[i].rhou() * U[i].rhou() / U[i].rho();
    }
  }

  Hllc h{gammaOfGas};
  for (Scalar t = 0.0; t < 0.2; t += dt) {
    for (Integer i = 0; i < N - 1; i++) {
      F[i] = h.flux(U[i], U[i + 1]);
    }

    for (Integer i = 1; i < N - 1; i++) {
      U[i] += dt / dx * (F[i - 1] - F[i]);
    }
  }

  Scalar epsilon = 1e-10;
  for (Integer i = 0; i < N; i++) {
    test::assertion(U[i].rho(), ffee::riemann::hllc::r[i], epsilon);
    test::assertion(U[i].rhou(), ffee::riemann::hllc::ru[i], epsilon);
    test::assertion(U[i].rhoE(), ffee::riemann::hllc::rE[i], epsilon);
    for (Integer j = 1; j < ffee::NumDim; j++) {
      test::assertion(U[i][1 + j], 0.0);
    }
    for (Integer j = 0; j < ffee::NumVariables; j++) {
      test::assertion(U[i][2 + ffee::NumDim + j], 0.0);
    }
  }

  delete[] U;
  delete[] F;

  return 0;
}