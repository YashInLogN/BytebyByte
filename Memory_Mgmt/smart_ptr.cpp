#include<iostream>
#include<memory>
#include<string>


int main()
{
    int getNames{};
    std::cout << "How many names: ";
    std::cin >> getNames;
    std::unique_ptr<std::string[]> names(new std::string[getNames]);
    int i;
    for(i = 0; i < getNames; i++)
    {
        std::cout << "Enter the name " << i+1 << ": ";
        std::getline(std::cin >> std::ws, names[i]);
    }
    for(i = 0; i < getNames; i++)
    {
        std::cout << "Name " << i+1 << ": " << names[i] << '\n';
    }
    std::unique_ptr<int> ptr(new int(4));
    std::cout << "ptr value: " << *ptr << '\n';
    return 0;   
}