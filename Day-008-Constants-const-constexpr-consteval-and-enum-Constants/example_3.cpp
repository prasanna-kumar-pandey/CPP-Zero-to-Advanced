// Day 008 · Constants: const, constexpr, consteval and enum Constants
// Why constexpr beats #define
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <iostream>

#define SQUARE_MACRO(x) x * x            // no type, no parentheses: a classic bug
#define MAX_LOAD 50                       // no scope, no type

constexpr int square(int x) { return x * x; }
constexpr int kMaxLoad = 50;

int main() {
    std::cout << "SQUARE_MACRO(2 + 3) = " << SQUARE_MACRO(2 + 3) << "  (expands to 2 + 3 * 2 + 3)\n";
    std::cout << "square(2 + 3)       = " << square(2 + 3) << '\n';
    std::cout << "MAX_LOAD " << MAX_LOAD << " vs kMaxLoad " << kMaxLoad << " (the second has a type and can be scoped)\n";
}
