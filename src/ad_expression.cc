#include "ffee/ad_expression.hh"

namespace ffee {

ADExpression::ADExpression(Scalar value, Scalar derivative)
    : m_value{value}, m_derivative{derivative} {}

ADExpression ADExpression::constant(Scalar value) {
  return ADExpression{value, 0.0};
}

ADExpression ADExpression::monomial(Scalar value) {
  return ADExpression{value, 1.0};
}

Scalar ADExpression::value() const { return m_value; }
Scalar ADExpression::derivative() const { return m_derivative; }

ADExpression &ADExpression::operator=(const ADExpression &other) {
  m_value = other.m_value;
  m_derivative = other.m_derivative;
  return (*this);
}

ADExpression &ADExpression::operator+=(const ADExpression &other) {
  (*this) = (*this) + other;
  return (*this);
}

ADExpression &ADExpression::operator-=(const ADExpression &other) {
  (*this) = (*this) - other;
  return (*this);
}

ADExpression &ADExpression::operator*=(const ADExpression &other) {
  (*this) = (*this) * other;
  return (*this);
}

ADExpression &ADExpression::operator/=(const ADExpression &other) {
  (*this) = (*this) / other;
  return (*this);
}

ADExpression ADExpression::operator+(const ADExpression &other) const {
  return ADExpression{m_value + other.m_value,
                      m_derivative + other.m_derivative};
}

ADExpression ADExpression::operator-(const ADExpression &other) const {
  return ADExpression{m_value - other.m_value,
                      m_derivative - other.m_derivative};
}

ADExpression ADExpression::operator*(const ADExpression &other) const {
  return ADExpression{m_value * other.m_value,
                      m_derivative * other.m_value +
                          m_value * other.m_derivative};
}

ADExpression ADExpression::operator/(const ADExpression &other) const {
  return ADExpression{
      m_value / other.m_value,
      (m_derivative * other.m_value - m_value * other.m_derivative) /
          (other.m_value * other.m_value)};
}

} // namespace ffee