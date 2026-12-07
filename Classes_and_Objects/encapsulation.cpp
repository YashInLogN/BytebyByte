#include<iostream>

class Salary{
    private:
        int salary;

    public:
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
    Salary employeeSalary;
    employeeSalary.setSalary(100000);
    std::cout << employeeSalary.getSalary() << '\n';
    return 0;
}