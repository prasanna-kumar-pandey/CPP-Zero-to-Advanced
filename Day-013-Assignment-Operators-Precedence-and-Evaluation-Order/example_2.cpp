// Day 013 · Assignment Operators, Precedence and Evaluation Order
// Precedence traps and how parentheses fix them
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <iostream>

int main() {
    int x = 6;
    std::cout << std::boolalpha;
    std::cout << "x & 1 == 0   -> " << (x & (1 == 0)) << "  (== binds tighter than &)\n";
    std::cout << "(x & 1) == 0 -> " << ((x & 1) == 0) << "  (what we meant: x is even)\n";
    std::cout << "2 + 3 * 4    -> " << 2 + 3 * 4 << ", (2 + 3) * 4 -> " << (2 + 3) * 4 << '\n';
    std::cout << "1 << 2 + 1   -> " << (1 << (2 + 1)) << "  (+ before <<)\n";
    int a = 5, b = 10;
    int max = a > b ? a : b;
    std::cout << "ternary max  -> " << max << ", -2 * -3 = " << -2 * -3 << ", !0 + 1 = " << !0 + 1 << '\n';
    int c, d;
    c = d = 7;                                   // assignment is right-associative
    std::cout << "c = d = 7    -> " << c << ' ' << d << '\n';
}
