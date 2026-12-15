#include <cassert>
#include <utility>
#include "Matrix.hpp"

int main()
{
    Matrix<int> source(2, 2);
    source(0, 0) = 5;
    source(0, 1) = 6;
    source(1, 0) = 7;
    source(1, 1) = 8;

    // Move construction
    Matrix<int> moved = std::move(source);

    assert(moved.rows() == 2);
    assert(moved.cols() == 2);
    assert(moved(0, 0) == 5);
    assert(moved(1, 1) == 8);

    Matrix<int> assignment_source(2, 2);
    assignment_source(0, 0) = 10;
    assignment_source(0, 1) = 20;
    assignment_source(1, 0) = 30;
    assignment_source(1, 1) = 40;

    Matrix<int> move_assigned(1, 1);
    move_assigned(0, 0) = -1;

    // Move assignment, replacing an existing matrix
    move_assigned = std::move(assignment_source);

    assert(move_assigned.rows() == 2);
    assert(move_assigned.cols() == 2);
    assert(move_assigned(0, 0) == 10);
    assert(move_assigned(1, 1) == 40);
}