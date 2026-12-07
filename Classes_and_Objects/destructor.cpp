#include<iostream>

class Obj{
    public:
        Obj()
        {
            std::cout << "Object created." << '\n';
        }
        ~Obj()
        {
            std::cout << "object destroyed!" << '\n';
        }
};

void drive()
{
    Obj obj;
    std::cout << "Object running." << '\n';
}

class Hotel{
    public:
    std::string* guests;

    Hotel(int rooms)
    {
        guests = new std::string[rooms];
    }
    ~Hotel()
    {
        delete[] guests;
        std::cout << "Guests checked-out!" << '\n';
    }
};

int main()
{
    drive();
    Hotel myHotel(4);
    myHotel.guests[0] = "Ash";
    std::cout << "Guest " << myHotel.guests[0] << " is present." << '\n';
    return 0;
}