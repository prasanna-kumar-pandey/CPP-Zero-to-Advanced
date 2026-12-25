// Day 063 · Function Templates and Argument Deduction
// Several type parameters, return type deduction and overloading with templates
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <iostream>
#include <string>
#include <type_traits>

template <typename A, typename B>
auto add(A a, B b) { return a + b; }                     // return type = whatever a + b gives

template <typename T>
std::string describe(const T&) { return "generic value"; }
std::string describe(int) { return "an int (non-template overload wins)"; }
template <typename T>
std::string describe(T* p) { return p ? "a pointer to something" : "a null pointer"; }

int main() {
    auto r = add(3, 4.5);
    std::cout << r << " is double? " << std::boolalpha << std::is_same_v<decltype(r), double> << '\n';
    std::cout << add(std::string("kilo"), "watt") << '\n';
    int x = 5;
    std::cout << describe(2.5) << " | " << describe(42) << " | " << describe(&x) << '\n';
}
