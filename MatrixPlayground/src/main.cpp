#include<iostream>
#include "Matrix.hpp"


int main()
{
    Matrix<int> a(2, 3);
    Matrix<int> b(3, 2);
    Matrix<int> c(3, 2);
    a(0, 0) = 1;
    a(0, 1) = 2;
    b(0, 0) = 2;
    b(0, 1) = 3;
    //Matrix<int> sum = a + b;
    Matrix<int> mult = a * b;
    //std::cout << sum(0, 0) << ", " << sum(0, 1) << '\n';
    std::cout << mult(0, 0) << ", " << mult(0, 1) << '\n';
    return 0;
}