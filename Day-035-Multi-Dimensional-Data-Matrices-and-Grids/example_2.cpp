// Day 035 · Multi-Dimensional Data: Matrices and Grids
// A contiguous matrix class: one vector, index arithmetic
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <format>
#include <iostream>
#include <vector>

class Grid {
public:
    Grid(std::size_t rows, std::size_t cols, double init = 0) : rows_(rows), cols_(cols), data_(rows * cols, init) {}
    double& operator()(std::size_t r, std::size_t c) { return data_[r * cols_ + c]; }
    double operator()(std::size_t r, std::size_t c) const { return data_[r * cols_ + c]; }
    std::size_t rows() const { return rows_; }
    std::size_t cols() const { return cols_; }
private:
    std::size_t rows_, cols_;
    std::vector<double> data_;
};

int main() {
    Grid temp(5, 8, 25.0);                           // a heated plate, 25 C everywhere
    for (std::size_t c = 0; c < temp.cols(); ++c) temp(0, c) = 100;   // hot top edge
    for (int it = 0; it < 200; ++it)                 // Jacobi-style relaxation (in place: Gauss-Seidel)
        for (std::size_t r = 1; r + 1 < temp.rows(); ++r)
            for (std::size_t c = 1; c + 1 < temp.cols(); ++c)
                temp(r, c) = (temp(r - 1, c) + temp(r + 1, c) + temp(r, c - 1) + temp(r, c + 1)) / 4;
    for (std::size_t r = 0; r < temp.rows(); ++r) {
        for (std::size_t c = 0; c < temp.cols(); ++c) std::cout << std::format("{:6.1f}", temp(r, c));
        std::cout << '\n';
    }
}
