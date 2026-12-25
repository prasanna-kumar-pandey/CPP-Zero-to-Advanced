// Day 068 · Type Traits, if constexpr, decltype and SFINAE
// decltype, declval and type transformations
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <cstdint>
#include <iostream>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

struct Sensor { double read() const { return 21.5; } };

template <typename T>
using ReadResult = decltype(std::declval<const T&>().read());     // the type read() returns, without creating a T

enum class Phase : unsigned char { R, Y, B };

int main() {
    int x = 5;
    int& rx = x;
    decltype(x) a = 1;          // int
    decltype(rx) b = x;         // int&
    decltype((x)) c = x;        // int& (parentheses make it an lvalue expression)
    b = 7; c = 8;
    std::cout << "x = " << x << " (changed through the references), a = " << a << '\n';
    std::cout << std::boolalpha;
    std::cout << "ReadResult<Sensor> is double: " << std::is_same_v<ReadResult<Sensor>, double> << '\n';
    std::cout << "decay_t<const int&> is int: " << std::is_same_v<std::decay_t<const int&>, int> << '\n';
    std::cout << "underlying type of Phase is unsigned char: " << std::is_same_v<std::underlying_type_t<Phase>, unsigned char> << '\n';
    using Index = std::conditional_t<(sizeof(void*) == 8), std::uint64_t, std::uint32_t>;
    std::cout << "Index is " << sizeof(Index) * 8 << " bits\n";
    std::vector<std::string> names{"a"};
    using Elem = std::remove_cvref_t<decltype(names[0])>;
    std::cout << "element type is std::string: " << std::is_same_v<Elem, std::string> << '\n';
}
