// Day 068 · Type Traits, if constexpr, decltype and SFINAE
// Type traits and if constexpr
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <iostream>
#include <string>
#include <type_traits>
#include <vector>

template <typename T>
std::string kind() {
    if constexpr (std::is_integral_v<T>) return std::is_signed_v<T> ? "signed integer" : "unsigned integer";
    else if constexpr (std::is_floating_point_v<T>) return "floating point";
    else if constexpr (std::is_pointer_v<T>) return "pointer";
    else return "class or other type";
}

template <typename T>
std::string toText(const T& x) {
    if constexpr (std::is_arithmetic_v<T>) return std::to_string(x);   // invalid for strings, but never instantiated for them
    else if constexpr (std::is_same_v<T, std::string>) return '"' + x + '"';
    else return "[" + std::to_string(x.size()) + " elements]";
}

int main() {
    std::cout << kind<int>() << ", " << kind<unsigned char>() << ", " << kind<double>() << ", " << kind<int*>() << ", " << kind<std::string>() << '\n';
    std::cout << toText(42) << ' ' << toText(2.5) << ' ' << toText(std::string("ok")) << ' ' << toText(std::vector<int>(4)) << '\n';
    std::cout << std::boolalpha << "int is trivially copyable: " << std::is_trivially_copyable_v<int> << ", string: " << std::is_trivially_copyable_v<std::string> << '\n';
}
