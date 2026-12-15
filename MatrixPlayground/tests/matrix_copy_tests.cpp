#include <cassert>
#include "Matrix.hpp"

int main()
{
    Matrix<int> original(2, 2);
    original(0, 0) = 1;
    original(0, 1) = 2;
    original(1, 0) = 3;
    original(1, 1) = 4;

    // Copy construction
    Matrix<int> copied = original;

    assert(copied.rows() == 2);
    assert(copied.cols() == 2);
    assert(copied(0, 0) == 1);
    assert(copied(1, 1) == 4);

    copied(0, 0) = 99;
    assert(original(0, 0) == 1); // The copy is independent

    // Copy assignment, replacing an existing differently sized matrix
    Matrix<int> assigned(1, 3);
    assigned(0, 0) = -1;

    assigned = original;

    assert(assigned.rows() == 2);
    assert(assigned.cols() == 2);
    assert(assigned(0, 0) == 1);
    assert(assigned(1, 1) == 4);

    assigned(1, 1) = 88;
    assert(original(1, 1) == 4); // Assignment is independent
}