// Day 068 · Type Traits, if constexpr, decltype and SFINAE
// SFINAE with enable_if (old style) next to the concept version
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <iostream>
#include <string>
#include <type_traits>

template <typename T, std::enable_if_t<std::is_integral_v<T>, int> = 0>      // C++11/14/17 style
std::string parity(T x) { return x % 2 == 0 ? "even" : "odd"; }

template <typename T>
auto hasSize(const T& t, int) -> decltype(t.size(), true) { return true; }   // chosen only if t.size() compiles
template <typename T>
bool hasSize(const T&, long) { return false; }                               // fallback

template <std::integral T>                                                    // C++20: same idea, readable
std::string parity20(T x) { return x % 2 == 0 ? "even" : "odd"; }

int main() {
    std::cout << parity(7) << ' ' << parity(10L) << ' ' << parity20(4) << '\n';
    // parity(2.5);   error: no matching function (the template was removed by SFINAE)
    std::cout << std::boolalpha << "string has size(): " << hasSize(std::string("x"), 0) << ", int has size(): " << hasSize(5, 0) << '\n';
}
