#include<iostream>


class Buffer{
    public:
        int *arr;
        Buffer(size_t n)
        {
            arr = new int[n];
            std::cout << "Successfully created!" << '\n';
        }
        ~Buffer()
        {
            delete[] arr;
            std::cout << "Memory free!" << '\n';
        }
};


int main()
{
    int n;
    std::cout << "Enter the size of array: ";
    std::cin >> n;
    Buffer a(n);
    int i;
    for(i = 0; i < n; i++)
    {
        std::cout << "Enter the value at index " << i << ": ";
        std::cin >> a.arr[i];
    }
    Buffer b = a;
    return 0;
}