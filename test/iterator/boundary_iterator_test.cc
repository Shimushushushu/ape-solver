#include "ffee/iterator/boundary_iterator.hh"

#include "../utilities.hh"

#include <cstdlib>

#include "ffee/types.hh"

int main() {
  using ffee::BoundaryIterator;
  using ffee::Integer;

  for (Integer n = 0; n < 10; n++) {
    BoundaryIterator<1> itr{n};
    test::assertion(0 == itr[0]);
    test::assertion(0 == itr());
    test::assertion(0 == itr.cartesianIndex());
    test::assertion(0 == itr.faceIndex());
    ++itr;
    test::assertion((n - 1) == itr[0]);
    test::assertion(1 == itr());
    test::assertion((n - 1) == itr.cartesianIndex());
    test::assertion(1 == itr.faceIndex());
    ++itr;
    test::assertion(itr.isEnd());
  }

  // TODO(Shimushu): it fails at n = 0.
  for (Integer n = 1; n < 10; n++) {
    BoundaryIterator<2> itr{n};
    for (Integer l = 0; l < 2 * 2; l++) {
      for (Integer i = 0; i < n; i++) {
        test::assertion((l * n + i) == itr());
        test::assertion(l == itr.faceIndex());
        switch (l) {
        case 0:
          test::assertion(0 == itr[0]);
          test::assertion(i == itr[1]);
          test::assertion((n * i) == itr.cartesianIndex());
          break;
        case 1:
          test::assertion((n - 1) == itr[0]);
          test::assertion(i == itr[1]);
          test::assertion((n - 1 + n * i) == itr.cartesianIndex());
          break;
        case 2:
          test::assertion(i == itr[0]);
          test::assertion(0 == itr[1]);
          test::assertion(i == itr.cartesianIndex());
          break;
        case 3:
          test::assertion(i == itr[0]);
          test::assertion((n - 1) == itr[1]);
          test::assertion((i + n * (n - 1)) == itr.cartesianIndex());
          break;
        default:
          std::abort();
        }
        ++itr;
      }
    }
    test::assertion(itr.isEnd());
  }

  for (Integer n = 1; n < 10; n++) {
    BoundaryIterator<3> itr{n};
    for (Integer l = 0; l < 2 * 3; l++) {
      for (Integer j = 0; j < n; j++) {
        for (Integer i = 0; i < n; i++) {
          test::assertion((l * n * n + i + n * j) == itr());
          test::assertion(l == itr.faceIndex());
          switch (l) {
          case 0:
            test::assertion(0 == itr[0]);
            test::assertion(i == itr[1]);
            test::assertion(j == itr[2]);
            test::assertion((n * (i + n * j)) == itr.cartesianIndex());
            break;
          case 1:
            test::assertion((n - 1) == itr[0]);
            test::assertion(i == itr[1]);
            test::assertion(j == itr[2]);
            test::assertion((n - 1 + n * (i + n * j)) == itr.cartesianIndex());
            break;
          case 2:
            test::assertion(i == itr[0]);
            test::assertion(0 == itr[1]);
            test::assertion(j == itr[2]);
            test::assertion((i + n * (0 + n * j)) == itr.cartesianIndex());
            break;
          case 3:
            test::assertion(i == itr[0]);
            test::assertion((n - 1) == itr[1]);
            test::assertion(j == itr[2]);
            test::assertion((i + n * (n - 1 + n * j)) == itr.cartesianIndex());
            break;
          case 4:
            test::assertion(i == itr[0]);
            test::assertion(j == itr[1]);
            test::assertion(0 == itr[2]);
            test::assertion((i + n * (j + n * 0)) == itr.cartesianIndex());
            break;
          case 5:
            test::assertion(i == itr[0]);
            test::assertion(j == itr[1]);
            test::assertion((n - 1) == itr[2]);
            test::assertion((i + n * (j + n * (n - 1))) ==
                            itr.cartesianIndex());
            break;
          default:
            std::abort();
          }
          ++itr;
        }
      }
    }
    test::assertion(itr.isEnd());
  }

  return 0;
}