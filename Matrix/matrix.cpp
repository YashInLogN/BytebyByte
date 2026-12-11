#include<iostream>
#include<vector>
#include<cstddef>

template <typename A, typename B, typename C>
class Matrix{
    public:
        explicit Matrix(const A& row, const B& col): row_(row), col_(col), arr_(new int[row*col]())
        {
            std::cout << "Construct." << '\n';
        }
        const C& size() const{
            return sizeof(*arr_)/sizeof(*arr_[0]);
        }
        const A& total_rows() const{
            return row_;
        }
        const B& total_cols() const{
            return col_;
        }
        ~Matrix() {
            delete[] arr_;
            std::cout << "Deconstruct" << '\n';
        }
    private:
        A row_;
        B col_;
        C* arr_;
};

int main()
{
    Matrix<int, int, int> a(2, 3);
    std::cout << "Size: " << a.size() << '\n';
    std::cout << "Columns: " << a.total_cols() << '\n';
    std::cout << "Rows: " << a.total_rows() << '\n';
    return 0;
}