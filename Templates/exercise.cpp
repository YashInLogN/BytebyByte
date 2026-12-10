#include<iostream>
#include<string>

template <typename A, typename B>
void print_pair(const A& a, const B& b)
{
    std::cout << a << " | " << b << '\n';
}

int main()
{
    print_pair(1, 2);
    print_pair(std::string("hello"), std::string("universe"));
    print_pair(1, std::string("hello"));
    return 0;
}