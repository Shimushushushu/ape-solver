#pragma once

#include "ffee/types.hh"

namespace ffee {

class ADExpression {
public:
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
  ADExpression(Scalar value, Scalar derivative);

  Scalar m_value;
  Scalar m_derivative;
};

} // namespace ffee