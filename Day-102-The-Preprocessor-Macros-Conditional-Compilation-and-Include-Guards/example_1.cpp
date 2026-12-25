// Day 102 · The Preprocessor: Macros, Conditional Compilation and Include Guards
// Macros vs constexpr, the double-evaluation trap and # / ##
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <iostream>

#define SQUARE_BAD(x) x * x
#define SQUARE(x) ((x) * (x))
#define STRINGIFY(x) #x
#define SHOW(expr) std::cout << #expr << " = " << (expr) << '\n'
#define MAKE_GETTER(name) int get_##name() { return name; }

constexpr int square(int x) { return x * x; }       // the modern replacement: typed, evaluated once

int voltage = 230, current = 12;
MAKE_GETTER(voltage)                                // creates get_voltage()
MAKE_GETTER(current)

int main() {
    std::cout << "SQUARE_BAD(2 + 3) = " << SQUARE_BAD(2 + 3) << " (expands to 2 + 3 * 2 + 3)\n";
    std::cout << "SQUARE(2 + 3) = " << SQUARE(2 + 3) << ", square(2 + 3) = " << square(2 + 3) << '\n';
    // int i = 3; SQUARE(i++);  expands to ((i++) * (i++)): i changes twice in one expression -> undefined behaviour
    int i = 3;
    int sq = square(i++);                           // the function receives the value once
    std::cout << "square(i++) with the function is safe: " << sq << ", i is now " << i << '\n';
    std::cout << STRINGIFY(hello world) << '\n';
    SHOW(voltage * current);
    SHOW(get_voltage() + get_current());
}
