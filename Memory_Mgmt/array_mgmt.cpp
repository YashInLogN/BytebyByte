#include<iostream>
#include<string>

int main()
{
    int numGuests{};
    std::cout << "Enter the number of guests: ";
    std::cin >> numGuests;

    std::string* guests = new std::string[numGuests];

    int i;
    for(i = 0; i < numGuests; i++)
    {
        std::cout << "Enter the name of guest " << i+1 << ": ";
        std::getline(std::cin >> std::ws, guests[i]);
    }
    for(i = 0; i < numGuests; i++)
    {
        std::cout << "Guest " << i+1 << " : " << guests[i] << '\n';
    }

    delete[] guests;

    return 0;
}