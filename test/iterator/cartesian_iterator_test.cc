#include "ffee/iterator/cartesian_iterator.hh"

#include "../utilities.hh"

#include "ffee/types.hh"

int main() {
  using ffee::CartesianIterator;
  using ffee::Integer;

  {
    CartesianIterator<0> itr{0};
    test::assertion(0 == itr[0]);
    ++itr;
    test::assertion(itr.isEnd());
  }

  for (Integer n = 0; n < 10; n++) {
    CartesianIterator<1> itr{n};
    for (Integer i = 0; i < n; i++) {
      test::assertion(i == itr[0]);
      ++itr;
    }
    test::assertion(itr.isEnd());
  }

  for (Integer n = 0; n < 10; n++) {
    CartesianIterator<2> itr{n};
    for (Integer j = 0; j < n; j++) {
      for (Integer i = 0; i < n; i++) {
        test::assertion(i == itr[0]);
        test::assertion(j == itr[1]);
        ++itr;
      }
    }
    test::assertion(itr.isEnd());
  }

  for (Integer n = 0; n < 10; n++) {
    CartesianIterator<3> itr{n};
    for (Integer k = 0; k < n; k++) {
      for (Integer j = 0; j < n; j++) {
        for (Integer i = 0; i < n; i++) {
          test::assertion(i == itr[0]);
          test::assertion(j == itr[1]);
          test::assertion(k == itr[2]);
          ++itr;
        }
      }
    }
    test::assertion(itr.isEnd());
  }

  return 0;
}