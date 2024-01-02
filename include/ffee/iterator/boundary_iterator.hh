#pragma once

#include "ffee/types.hh"

namespace ffee {

template <Integer N>
class BoundaryIterator {
public:
  BoundaryIterator(Integer numPoints) : m_numPoints{numPoints}, m_indices{0} {}
  BoundaryIterator(const BoundaryIterator &) = delete;
  BoundaryIterator(BoundaryIterator &&) = delete;

  Integer operator()() const {
    Integer ret = 0;
    for (Integer i = N; i > 0; i--) {
      ret *= m_numPoints;
      ret += m_indices[i - 1];
    }
    return ret;
  }

  Integer operator[](Integer index) const {
    Integer surfaceDim = m_indices[N - 1] >> 1;
    if (index == surfaceDim) {
      return (m_indices[N - 1] & 1) ? (m_numPoints - 1) : 0;
    } else if (index < surfaceDim) {
      return m_indices[index];
    } else {
      return m_indices[index - 1];
    }
  }

  BoundaryIterator &operator++() {
    m_indices[0]++;
    for (Integer i = 0; i < N - 1; i++) {
      if (m_indices[i] == m_numPoints) {
        m_indices[i] = 0;
        m_indices[i + 1]++;
      }
    }
    return (*this);
  }

  bool isEnd() const { return m_indices[N - 1] >= 2 * N; }

  Integer size() const { return m_numPoints; }

  Integer faceIndex() const {
    return m_indices[N - 1];
  }

  Integer cartesianIndex() const {
    Integer ret = 0;
    for (Integer i = N; i > 0; i--) {
      ret *= m_numPoints;
      ret += (*this)[i - 1];
    }
    return ret;
  }

private:
  Integer m_numPoints;
  Integer m_indices[N];
};

} // namespace ffee