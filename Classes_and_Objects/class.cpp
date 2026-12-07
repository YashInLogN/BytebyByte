#include<iostream>
#include<string>

class Dog{
    public:
    std::string name;
    std::string breed;

    Dog(std::string n, std::string b):  name(n), breed(b) {};

    void display() const{
        std::cout << "NAME: " << name
        << ", BREED: " << breed << '\n';
    }
};

class Car{
    public:
        std::string name;
        std::string model;
        int year;
        Car();
        Car(std::string x, std::string y, int z);

    void display() 
    {
        std::cout << "Name: " << name << '\n';
        std::cout << "Model: " << model << '\n';
        std::cout << "Year: " << year << '\n'; 
    }
};

Car::Car(std::string x, std::string y, int z): name(x), model(y), year(z) {};
Car::Car(){
    name = "Unknown";
    model = "Unknown";
    year = -1;
};

int main()
{
    Dog tuffy("Tuffy", "papillon");
    Dog buddy("buddy", "beagle");

    tuffy.display();
    buddy.display();

    tuffy.name = "Tommy";

    std::cout << "Updated name: " << tuffy.name << '\n';
    std::cout << "Buddy name: " << buddy.name << '\n';

    Car c1("BMW", "X5", 1999);
    Car c2("Ford", "Mustang", 1969);

    c1.display();
    c2.display();

    Car c3;

    c3.display();

    return 0;
}