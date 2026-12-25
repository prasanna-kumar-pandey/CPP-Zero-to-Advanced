// Day 066 · Variadic Templates, Fold Expressions and Perfect Forwarding
// Variadic functions with fold expressions
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <iostream>
#include <string>

template <typename... Ts>
auto sum(Ts... xs) { return (xs + ... + 0); }

template <typename... Ts>
bool allPositive(Ts... xs) { return ((xs > 0) && ...); }

template <typename... Ts>
void printLine(const Ts&... xs) {
    std::size_t i = 0;
    ((std::cout << (i++ ? ", " : "") << xs), ...);
    std::cout << "  (" << sizeof...(xs) << " values)\n";
}

template <typename T, typename... Rest>
T maxOf(T first, Rest... rest) {
    T m = first;
    ((m = rest > m ? rest : m), ...);
    return m;
}

int main() {
    std::cout << sum(1, 2, 3, 4.5) << ' ' << sum() << '\n';
    std::cout << std::boolalpha << allPositive(3, 2.5, 7) << ' ' << allPositive(1, -2) << '\n';
    printLine("feeder", 7, 230.5, 'R', std::string("ok"));
    std::cout << maxOf(3, 9, 4, 7) << '\n';
}
