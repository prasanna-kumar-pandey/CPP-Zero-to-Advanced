// Day 067 · Concepts and requires (C++20)
// Constraining functions with standard and custom concepts
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <concepts>
#include <iostream>
#include <string>

template <typename T>
concept Numeric = std::integral<T> || std::floating_point<T>;

template <Numeric T>
T square(T x) { return x * x; }

auto halve(std::floating_point auto x) { return x / 2; }      // abbreviated syntax

template <typename T>
    requires std::totally_ordered<T>
const T& largest(const T& a, const T& b) { return a < b ? b : a; }

int main() {
    std::cout << square(7) << ' ' << square(1.5) << ' ' << halve(5.0) << '\n';
    std::cout << largest(std::string("apple"), std::string("pear")) << ' ' << largest(3, 9) << '\n';
    // square(std::string("x"));  error: the constraints are not satisfied (a short, readable message)
    // halve(5);                  error: int is not a floating_point
}
