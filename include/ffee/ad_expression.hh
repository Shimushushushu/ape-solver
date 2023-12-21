#pragma once

#include "ffee/types.hh"

namespace ffee {

class ADExpression {
public:
  ADExpression(Scalar value = 0.0, Scalar derivative = 0.0);

  static ADExpression constant(Scalar value);
  static ADExpression monomial(Scalar value);

  Scalar value() const;
  Scalar derivative() const;

  ADExpression &operator=(const ADExpression &other);

  ADExpression &operator+=(const ADExpression &other);
  ADExpression &operator-=(const ADExpression &other);
  ADExpression &operator*=(const ADExpression &other);
  ADExpression &operator/=(const ADExpression &other);

  ADExpression operator+(const ADExpression &other) const;
  ADExpression operator-(const ADExpression &other) const;
  ADExpression operator*(const ADExpression &other) const;
  ADExpression operator/(const ADExpression &other) const;

private:
  Scalar m_value;
  Scalar m_derivative;
};

} // namespace ffee