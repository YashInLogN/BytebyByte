#include<iostream>
#include<string>

template <typename A, typename B>

class Pair{
    public:
        explicit Pair(const A& a, const B& b): one_(a), two_(b) {
            std::cout << "Construct" << '\n';
        };
        const A& first() const{
            return one_;
        }
        const B& second() const{
            return two_;
        }
    private:
        A one_;
        B two_;
};

int main()
{
    Pair<int, std::string> item(7, "apples");
    std::cout << item.first() << '\n';
    std::cout << item.second() << '\n';
    auto number = 1;
    auto item2 = Pair<int, std::string>(number, std::string("hi"));
    std::cout << item2.first() << '\n';
    std::cout << item2.second() << '\n';
    return 0;
}