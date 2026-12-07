#include<iostream>
#include<string>

int main()
{
    int* ptr = new int;
    *ptr = 5;
    std::cout << "ptr value: " << *ptr << '\n';
    delete ptr;
    return 0;
}