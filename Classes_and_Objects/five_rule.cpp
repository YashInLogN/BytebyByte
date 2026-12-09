#include<iostream>
#include<cstddef>
#include<utility>
#include<vector>

class Buffer{
    public:
    explicit Buffer(std::size_t n): size_(n), arr_(new int[n]()) 
    {
        std::cout << "Construct\n";
    }

    ~Buffer()
    {
        delete[] arr_;
        std::cout << "Deconstruct\n";
    }

    Buffer(const Buffer& other) : size_(other.size_), arr_(new int[other.size_])
    {
        std::size_t i;
        for(i = 0; i < size_; ++i)
        {
            arr_[i] = other.arr_[i];
        }
        std::cout << "Copy ctor\n";
    }
    Buffer& operator=(const Buffer& other)
    {
        if( this != &other )
        {
            int* fresh = new int[other.size_];
            std::size_t t;
            for(t = 0; t < other.size_; ++t)
            {
                fresh[t] = other.arr_[t];
            }
            delete[] arr_;
            arr_ = fresh;
            size_ = other.size_;
        }
        std::cout << "Copy assign\n";
        return* this;
    }
    Buffer(Buffer&& other) noexcept: size_(other.size_), arr_(other.arr_)
    {
        other.size_ = 0;
        other.arr_ = nullptr;
        std::cout << "Move ctor\n";
    }
    Buffer& operator = (Buffer&& other) noexcept
    {
        if(this != &other)
        {
            delete[] arr_;
            arr_ = other.arr_;
            size_ = other.size_;
            other.size_ = 0;
            other.arr_ = nullptr;
        }
        std::cout << "Move assign\n";
        return *this;
    }
    private:
        size_t size_;
        int* arr_;
};

int main()
{
    Buffer a(3);
    Buffer b = a;              // ?
    Buffer c = std::move(a);   // ?
    b = c;                     // ?
    c = std::move(b);          // ?
    a = a;
    std::vector<Buffer> v;
    v.push_back(Buffer(1));
    v.push_back(Buffer(2));
    v.push_back(Buffer(3));                     // ?
    return 0;
}