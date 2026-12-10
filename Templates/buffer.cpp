#include<iostream>
#include<cstddef>


template <typename T>

class Buffer{
    public:
        explicit Buffer(std::size_t size): size_(size), arr_(new T[size]())
        {
            std::cout << "Construct" << '\n';
        }
        ~Buffer()
        {
            delete[] arr_;
            std::cout << "Deconstruct" << '\n';
        }
    private:
        std::size_t size_;
        T* arr_;
};


int main()
{
    Buffer<int> numbers(10);
    Buffer<double> measurement(5);
    return 0;
}