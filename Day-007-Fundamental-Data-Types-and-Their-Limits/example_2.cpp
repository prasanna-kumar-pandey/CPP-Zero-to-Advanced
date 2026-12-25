// Day 007 · Fundamental Data Types and Their Limits
// Integer overflow, unsigned wrap-around and floating-point precision
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <limits>

int main() {
    unsigned int u = 0;
    u = u - 1;                                       // unsigned: wraps to the maximum (well defined)
    std::cout << "unsigned 0 - 1 = " << u << '\n';

    std::int32_t big = std::numeric_limits<std::int32_t>::max();
    std::int64_t safe = static_cast<std::int64_t>(big) + 1;   // widen BEFORE adding: no overflow
    std::cout << "int32 max + 1 computed in 64 bits = " << safe << '\n';

    float f = 0.1f;
    double d = 0.1;
    std::cout << std::setprecision(20) << "float 0.1  = " << f << "\ndouble 0.1 = " << d << '\n';
    std::cout << "0.1 + 0.2 == 0.3 ? " << std::boolalpha << (0.1 + 0.2 == 0.3) << '\n';
    double sum = 0;
    for (int i = 0; i < 10; ++i) sum += 0.1;
    std::cout << "ten times 0.1 = " << sum << '\n' << std::setprecision(6);
    std::cout << "1/0.0 = " << 1 / 0.0 << ", is infinity: " << (1 / 0.0 == std::numeric_limits<double>::infinity()) << '\n';
}
