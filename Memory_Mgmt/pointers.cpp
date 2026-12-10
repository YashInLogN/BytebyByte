#include<iostream>
#include<memory>

int main()
{
    auto unique_num = std::make_unique<int>(1);
    auto moved_num = std::move(unique_num);
    std::cout << "Unique Pointer: " << '\n';
    std::cout << "Unique num is: " << (unique_num? "not empty" : "empty") << '\n';
    std::cout << "Moved_num points to " << *moved_num << '\n';
    auto shared_num = std::make_shared<int>(5);
    auto shared_num_copy = shared_num;
    std::cout << "Shared Pointer: " << '\n';
    std::cout << "Values: ";
    std::cout << *shared_num << " == " << *shared_num_copy << '\n';

    int n;
    std::cout << "Enter the length: ";
    if(!(std::cin >> n)){
        return 1;
    }

    auto arr_ = std::make_unique<int[]>(n);

    for(std::size_t i = 0; i < n; ++i)
    {
        std::cout << "Value: ";
        if(!(std::cin >> arr_[i])){
            return 1;
        }
    }
    

    for(std::size_t i = 0; i < n; i++)
    {
        std::cout << arr_[i] << ", ";
    }
    std::cout << '\n';
    return 0;
}