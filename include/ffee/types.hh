#pragma once

#include <cstddef>

#include "Eigen/Dense"

namespace ffee {

using Scalar = double;
using Integer = std::size_t;

template <Integer N>
using Vector = Eigen::Vector<Scalar, N>;

template <Integer M, Integer N>
using Matrix = Eigen::Matrix<Scalar, M, N>;

template <Integer N>
using SquareMatrix = Matrix<N, N>;

} // namespace ffee