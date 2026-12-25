// Day 091 · constexpr, consteval, constinit and Compile-Time Programming
// constexpr vs consteval vs constinit
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <iostream>
#include <type_traits>

constexpr int square(int x) { return x * x; }              // compile time or run time
consteval int cube(int x) { return x * x * x; }            // compile time only

constexpr int pick(int x) {
    if (std::is_constant_evaluated()) return x * 10;        // when the compiler runs it
    return x;                                               // when it runs at run time
}

constinit int counter = square(4);                          // initialised at compile time, still mutable

int main() {
    int n = 5;
    constexpr int a = square(12);                           // compile time
    int b = square(n);                                      // run time: fine for constexpr
    constexpr int c = cube(3);
    // int d = cube(n);                                     // error: n is not a constant
    counter += 1;
    constexpr int p1 = pick(3);
    int p2 = pick(n);
    std::cout << a << ' ' << b << ' ' << c << ' ' << counter << " | pick: " << p1 << " at compile time, " << p2 << " at run time\n";
}
