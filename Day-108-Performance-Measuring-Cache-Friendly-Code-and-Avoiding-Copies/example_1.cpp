// Day 108 · Performance: Measuring, Cache-Friendly Code and Avoiding Copies
// Row-major vs column-major traversal (cache effects)
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <chrono>
#include <iostream>
#include <vector>

int main() {
    const std::size_t n = 2000;
    std::vector<double> grid(n * n, 1.0);                 // one contiguous block, row-major
    auto time = [](auto f) {
        auto t0 = std::chrono::steady_clock::now();
        double r = f();
        return std::pair{r, std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count()};
    };
    auto [s1, rowMs] = time([&] { double s = 0; for (std::size_t r = 0; r < n; ++r) for (std::size_t c = 0; c < n; ++c) s += grid[r * n + c]; return s; });
    auto [s2, colMs] = time([&] { double s = 0; for (std::size_t c = 0; c < n; ++c) for (std::size_t r = 0; r < n; ++r) s += grid[r * n + c]; return s; });
    std::cout << "same sum: " << std::boolalpha << (s1 == s2) << '\n';
    std::cout << "row by row is faster: " << (rowMs < colMs) << " (it walks memory in order, so the cache helps)\n";
}
