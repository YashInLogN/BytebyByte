#include<iostream>
#include<string>

class Vehicle{
    public:
        std::string brand = "Ford";
        void honk()
        {
            std::cout << "Tutt, tuut!" << '\n';
        }
};

class Car: public Vehicle{
    public:
        std::string model = "Mustang";
};

class Employee{
    protected:
        int salary;
};

class Programmer: public Employee{
    public:
        int bonus;

        void setSalary(int salary)
        {
            this->salary = salary;
        }
        int getSalary()
        {
            return salary;
        }
};

int main()
{
    Car myCar;
    myCar.honk();
    std::cout << myCar.brand + " " + myCar.model << '\n';

    Programmer myObj;
    myObj.bonus = 15000;
    myObj.setSalary(10000);
    std::cout << "Total amount: " << myObj.bonus + myObj.getSalary() << '\n';
    return 0;
}