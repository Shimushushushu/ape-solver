#include "ffee/riemann/hllc.hh"

#include <cmath>

#include "Eigen/Dense"

#include "ffee/conserved_variables.hh"
#include "ffee/types.hh"

namespace ffee {

namespace riemann {

Scalar _p_star(Scalar rhol, Scalar ul, Scalar pl, Scalar al, Scalar rhor,
               Scalar ur, Scalar pr, Scalar ar) {
  Scalar rho_bar = 0.5 * (rhol + rhor);
  Scalar p_bar = 0.5 * (pl + pr);
  Scalar a_bar = 0.5 * (al + ar);
  Scalar p_pvrs = p_bar - 0.5 * (ur - ul) * rho_bar * a_bar;
  return std::fmax(0.0, p_pvrs);
}

Scalar _qk(Scalar p_star, Scalar pk, Scalar gammaOfGas) {
  if (p_star <= pk) {
    return 1.0;
  } else {
    return std::sqrt(1.0 + (gammaOfGas + 1.0) / (2.0 * gammaOfGas) *
                               (p_star / pk - 1.0));
  }
}

Scalar _S_star(Scalar rhol, Scalar ul, Scalar pl, Scalar Sl, Scalar rhor,
               Scalar ur, Scalar pr, Scalar Sr) {
  Scalar num = pr - pl + rhol * ul * (Sl - ul) - rhor * ur * (Sr - ur);
  Scalar den = rhol * (Sl - ul) - rhor * (Sr - ur);
  return num / den;
}

ConservedVariables hllc(const ConservedVariables &Ul,
                        const ConservedVariables &Ur, Scalar gammaOfGas) {
  Scalar rhol = Ul.rho;
  Scalar ul = Ul.rhoV[0] / rhol;
  Scalar pl =
      (gammaOfGas - 1.0) * (Ul.rhoE - 0.5 * Ul.rhoV.dot(Ul.rhoV) / rhol);
  Scalar rhor = Ur.rho;
  Scalar ur = Ur.rhoV[0] / rhor;
  Scalar pr =
      (gammaOfGas - 1.0) * (Ur.rhoE - 0.5 * Ur.rhoV.dot(Ur.rhoV) / rhor);

  Scalar al = std::sqrt(gammaOfGas * pl / rhol);
  Scalar ar = std::sqrt(gammaOfGas * pr / rhor);

  Scalar p_star = _p_star(rhol, ul, pl, al, rhor, ur, pr, ar);
  Scalar Sl = ul - al * _qk(p_star, pl, gammaOfGas);
  Scalar Sr = ur + ar * _qk(p_star, pr, gammaOfGas);
  Scalar S_star = _S_star(rhol, ul, pl, Sl, rhor, ur, pr, Sr);

  ConservedVariables Uk;
  Scalar uk;
  Scalar pk;
  Scalar Sk;
  Scalar rhok;
  if (0.0 <= S_star) {
    Uk = Ul;
    uk = ul;
    pk = pl;
    Sk = Sl;
    rhok = rhol;
  } else {
    Uk = Ur;
    uk = ur;
    pk = pr;
    Sk = Sr;
    rhok = rhor;
  }

  ConservedVariables Fk = Uk;
  ConservedVariables Uk_star;
  Fk *= uk;
  Fk.rhoV[0] += pk;
  Fk.rhoE += pk * uk;

  if (S_star * Sk < 0.0) {
    Uk_star = Uk;
    Uk_star.rhoV[0] = rhok * S_star;
    Uk_star.rhoE += (S_star - uk) * (rhok * S_star + pk / (Sk - uk));
    Uk_star *= (Sk - uk) / (Sk - S_star);
    Uk_star -= Uk;
    Uk_star *= Sk;
    Fk += Uk_star;
  }

  return Fk;
}

Hllc::Hllc(Scalar gammaOfGas) : m_gammaOfGas{gammaOfGas} {}

ConservedVariables Hllc::flux(const ConservedVariables &Ul,
                              const ConservedVariables &Ur) const {
  return hllc(Ul, Ur, m_gammaOfGas);
}

ConservedVariables2 Hllc::flux(const ConservedVariables2 &Ul,
                               const ConservedVariables2 &Ur) const {
  Scalar rhol = Ul.rho();
  Scalar ul = Ul.rhou() / rhol;
  Scalar pl = (m_gammaOfGas - 1.0) *
              (Ul.rhoE() - 0.5 * Ul.getRhoV().dot(Ul.getRhoV()) / rhol);
  Scalar rhor = Ur.rho();
  Scalar ur = Ur.rhou() / rhor;
  Scalar pr = (m_gammaOfGas - 1.0) *
              (Ur.rhoE() - 0.5 * Ur.getRhoV().dot(Ur.getRhoV()) / rhor);

  Scalar al = std::sqrt(m_gammaOfGas * pl / rhol);
  Scalar ar = std::sqrt(m_gammaOfGas * pr / rhor);

  Scalar p_star = _p_star(rhol, ul, pl, al, rhor, ur, pr, ar);
  Scalar Sl = ul - al * _qk(p_star, pl, m_gammaOfGas);
  Scalar Sr = ur + ar * _qk(p_star, pr, m_gammaOfGas);
  Scalar S_star = _S_star(rhol, ul, pl, Sl, rhor, ur, pr, Sr);

  ConservedVariables2 Uk;
  Scalar uk;
  Scalar pk;
  Scalar Sk;
  Scalar rhok;
  if (0.0 <= S_star) {
    Uk = Ul;
    uk = ul;
    pk = pl;
    Sk = Sl;
    rhok = rhol;
  } else {
    Uk = Ur;
    uk = ur;
    pk = pr;
    Sk = Sr;
    rhok = rhor;
  }

  ConservedVariables2 Fk = Uk;
  Fk *= uk;
  Fk.rhou() += pk;
  Fk.rhoE() += pk * uk;

  if (S_star * Sk < 0.0) {
    ConservedVariables2 Uk_star = Uk;
    Uk_star.rhou() = rhok * S_star;
    Uk_star.rhoE() += (S_star - uk) * (rhok * S_star + pk / (Sk - uk));
    Uk_star *= (Sk - uk) / (Sk - S_star);
    // Uk_star -= Uk;
    // Uk_star *= Sk;
    // Fk += Uk_star;
    Fk += Sk * (Uk_star - Uk);
  }

  return Fk;
}

} // namespace riemann

} // namespace ffee