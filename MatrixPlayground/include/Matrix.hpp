#include<iostream>
#include<stdexcept>
#include<cstddef>
#include<cstdint>
#include<vector>

template <typename T>
class Matrix{
    public:
        explicit Matrix(std::size_t rows, std::size_t cols): rows_(rows), cols_(cols), data_(rows*cols, T{}){};

    T& operator() (std::size_t rows, std::size_t cols) {
        out_of_bounds(rows, cols);
        return data_[rows * cols_ + cols];
    }
    const T& operator() (std::size_t rows, std::size_t cols) const{
        out_of_bounds(rows, cols);
        return data_[rows * cols_ + cols];
    }
    Matrix operator+(const Matrix& other) const{
        if(rows_ != other.rows_ || cols_ != other.cols_)
        {
            throw std::invalid_argument("Matrices are not equal!!");
        }

        Matrix sum(rows_, cols_);

        for(std::size_t row = 0; row < rows_; ++row){
            for(std::size_t col = 0; col < cols_; ++col){
                sum(row, col) = (*this)(row, col) + other(row, col);
            }
        }

        return sum;
    }

    Matrix operator*(const Matrix& other) const{
        if(cols_ != other.rows_)
        {
            throw std::invalid_argument("Matrices are not appropriate for multiplication!!");
        }

        Matrix mult(rows_, other.cols_);

        for(std::size_t row = 0; row < rows_; ++row){
            for(std::size_t col = 0; col < other.cols_; ++col){
                for(std::size_t k = 0; k < cols_; ++k){
                    mult(row, col) += (*this)(row, k) * other(k, col);
                }
            }
        }
        return mult;
    }
    Matrix operator-(const Matrix& other) const{
        if(rows_ != other.rows_ || cols_ != other.cols_){
            throw std::invalid_argument("Matrices are not equal!!");
        }

        Matrix sub(rows_, cols_);

        for(std::size_t row = 0; row < rows_; ++row){
            for(std::size_t col = 0; col < cols_; ++col){
                sub(row, col) = (*this)(row, col) - other(row, col);
            }
        }

        return sub;
    }
    std::size_t cols() const{
        return cols_;
    }
    std::size_t rows() const{
        return rows_;
    }
    private:
        void out_of_bounds(std::size_t rows, std::size_t cols) const{
            if(rows >= rows_ || cols >= cols_)
            {
                throw std::out_of_range("Matrices out of index!!");
            }
        }
        std::size_t rows_, cols_;
        std::vector<T> data_;
};

