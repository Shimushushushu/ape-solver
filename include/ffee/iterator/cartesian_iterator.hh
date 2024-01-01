#pragma once

#include "ffee/types.hh"

namespace ffee {

template <Integer N>
class CartesianIterator {
public:
  CartesianIterator(Integer numPoints) : m_numPoints{numPoints}, m_indices{0} {}
  CartesianIterator(const CartesianIterator &) = delete;
  CartesianIterator(CartesianIterator &&) = delete;

  Integer operator()() const {
    Integer ret = 0;
    for (Integer index = N; index > 0; index--) {
      ret *= m_numPoints;
      ret += m_indices[index - 1];
    }
    return ret;
  }

  Integer operator[](Integer index) const { return m_indices[index]; }

  CartesianIterator &operator++() {
    m_indices[0]++;
    for (Integer index = 0; index < N - 1; index++) {
      if (m_indices[index] == m_numPoints) {
        m_indices[index] = 0;
        m_indices[index + 1]++;
      }
    }
    return (*this);
  }

  bool isEnd() const { return m_indices[N - 1] >= m_numPoints; }

  Integer size() const { return m_numPoints; }

private:
  Integer m_numPoints;
  Integer m_indices[N];
};

template <>
class CartesianIterator<0> {
public:
  CartesianIterator(Integer numPoints) : m_index{0} {}

  Integer operator()() const { return m_index; }

  Integer operator[](Integer index) const { return m_index; }

  CartesianIterator &operator++() {
    m_index++;
    return (*this);
  }

  bool isEnd() const { return m_index >= 1; }

  Integer size() const { return 0; }

private:
  Integer m_index;
};

} // namespace ffee