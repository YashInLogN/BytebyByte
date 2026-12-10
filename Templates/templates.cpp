#include<iostream>
#include<string>

template <typename T>

T add(T a, T b)
{
    return a + b;
}

int main()
{
    int sum = add<int> (2, 4);
    double dsum = add<double> (2.22, 4.12);
    std::cout << "Interger sum: " << sum << '\n';
    std::cout << "Float sum: " <<  dsum << '\n';
    return 0;
}