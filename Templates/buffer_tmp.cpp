#include<iostream>
#include<string>

template <typename T>

class Box{
    public:
        explicit Box(const T& value): value_(value) {};

        const T& get() const{
            return value_;
        }

    private:
        T value_;
};

int main()
{
    Box<int> numbers(10);
    std::cout << numbers.get() << '\n';
    Box<std::string> name(std::string("Charlie"));
    std::cout << name.get() << '\n';
    return 0;
}