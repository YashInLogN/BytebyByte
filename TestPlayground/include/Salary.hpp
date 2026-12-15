#include<iostream>
#include<cstddef>

class Test{
    public:
        explicit Test(std::size_t salary): salary_(salary){};
        int getSalary() const{
            return salary_;
        }
        void setSalary(std::size_t salary) {
            salary_ = salary;
        }
    private:
        std::size_t salary_;
};


int main()
{
    Test a(40000);
    std::cout << a.getSalary() << '\n';
    a.setSalary(50000);
    std::cout << a.getSalary() << '\n';
    return 0;
}