// Day 104 · Undefined Behaviour and Sanitizers
// Detecting overflow before it happens
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <cstdint>
#include <iostream>
#include <limits>
#include <optional>

std::optional<int> safeAdd(int a, int b) {
    if ((b > 0 && a > std::numeric_limits<int>::max() - b) || (b < 0 && a < std::numeric_limits<int>::min() - b)) return std::nullopt;
    return a + b;
}

std::optional<int> safeMul(int a, int b) {
    int r;
    if (__builtin_mul_overflow(a, b, &r)) return std::nullopt;    // GCC/Clang built-in
    return r;
}

int main() {
    int big = std::numeric_limits<int>::max();
    for (auto [a, b] : {std::pair{100, 200}, std::pair{big, 1}, std::pair{-big, -5}}) {
        auto r = safeAdd(a, b);
        std::cout << a << " + " << b << " = " << (r ? std::to_string(*r) : std::string("OVERFLOW (would be UB)")) << '\n';
    }
    auto m = safeMul(100'000, 100'000);
    std::cout << "100000 * 100000 in int: " << (m ? std::to_string(*m) : std::string("overflow")) << ", in int64: " << std::int64_t{100'000} * 100'000 << '\n';
    unsigned u = 0;
    --u;                                                         // unsigned arithmetic wraps: well defined
    std::cout << "unsigned 0 - 1 = " << u << " (defined wrap-around)\n";
}
