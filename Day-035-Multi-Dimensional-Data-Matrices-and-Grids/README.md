# Day 035 · Multi-Dimensional Data: Matrices and Grids

_Arrays and Strings_

## Options
| Representation | Pros / cons |
|----------------|-------------|
| `int a[3][4]` | fixed, fast, but size fixed at compile time |
| `std::array<std::array<int, 4>, 3>` | fixed, value semantics |
| `std::vector<std::vector<int>>` | flexible, rows can differ (jagged), but each row is a separate allocation |
| `std::vector<int>` of size `rows * cols` with `a[r * cols + c]` | **one contiguous block**: cache friendly and fastest for large matrices |
C++23 adds `std::mdspan` (multi-dimensional view) — not yet in every compiler.

## Examples

### Example 1: Matrix operations with vector<vector<double>>  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <format>
#include <iostream>
#include <vector>

using Matrix = std::vector<std::vector<double>>;

Matrix multiply(const Matrix& a, const Matrix& b) {
    Matrix c(a.size(), std::vector<double>(b[0].size(), 0.0));
    for (std::size_t i = 0; i < a.size(); ++i)
        for (std::size_t k = 0; k < b.size(); ++k)            // i-k-j order is cache friendly
            for (std::size_t j = 0; j < b[0].size(); ++j) c[i][j] += a[i][k] * b[k][j];
    return c;
}

Matrix transpose(const Matrix& a) {
    Matrix t(a[0].size(), std::vector<double>(a.size()));
    for (std::size_t i = 0; i < a.size(); ++i)
        for (std::size_t j = 0; j < a[0].size(); ++j) t[j][i] = a[i][j];
    return t;
}

void print(const Matrix& m) {
    for (const auto& row : m) { for (double x : row) std::cout << std::format("{:8.2f}", x); std::cout << '\n'; }
}

int main() {
    Matrix a{{1, 2, 3}, {4, 5, 6}}, b{{7, 8}, {9, 10}, {11, 12}};
    std::cout << "A x B:\n"; print(multiply(a, b));
    std::cout << "A transposed:\n"; print(transpose(a));
}
```

### Example 2: A contiguous matrix class: one vector, index arithmetic  ([`example_2.cpp`](example_2.cpp))

```cpp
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
```

### Example 3: A jagged 2D vector: seats per row and a game grid  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <iostream>
#include <string>
#include <vector>

int main() {
    std::vector<std::vector<char>> hall{std::vector<char>(6, '.'), std::vector<char>(8, '.'), std::vector<char>(10, '.')};
    hall[0][2] = hall[1][4] = hall[1][5] = hall[2][9] = 'X';
    int free = 0;
    for (std::size_t r = 0; r < hall.size(); ++r) {
        std::cout << "row " << static_cast<char>('A' + r) << ": ";
        for (char s : hall[r]) { std::cout << s; free += s == '.'; }
        std::cout << " (" << hall[r].size() << " seats)\n";
    }
    std::cout << free << " seats free\n";

    std::vector<std::string> board{"#########", "#S..#...#", "#.#.#.#E#", "#...#...#", "#########"};
    for (std::size_t r = 0; r < board.size(); ++r)
        for (std::size_t c = 0; c < board[r].size(); ++c)
            if (board[r][c] == 'S' || board[r][c] == 'E') std::cout << board[r][c] << " at (" << r << ", " << c << ")\n";
}
```

## Practice

1. Check whether a square matrix is symmetric.
2. Rotate a matrix 90 degrees clockwise.
3. Print a matrix in spiral order.
4. Add `operator+` and `operator*` to the Grid class.

---

[⬅ Day 034](../Day-034-std-vector-in-Depth/README.md) · [🏠 Home](../README.md) · [Day 036 ➡](../Day-036-Classic-Array-Algorithms-Searching-Sorting-and-Problems/README.md)
