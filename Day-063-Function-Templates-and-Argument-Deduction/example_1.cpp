// Day 063 · Function Templates and Argument Deduction
// Generic functions: max, swap, sum and print
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <iostream>
#include <string>
#include <vector>

template <typename T>
T maxOf(T a, T b) { return a > b ? a : b; }

template <typename T>
void swapValues(T& a, T& b) { T t = a; a = b; b = t; }

template <typename Container>
auto sum(const Container& c) {
    typename Container::value_type total{};               // the element type of any standard container
    for (const auto& x : c) total += x;
    return total;
}

void printAll(const auto& c) {                           // C++20 abbreviated template
    for (const auto& x : c) std::cout << x << ' ';
    std::cout << '\n';
}

int main() {
    std::cout << maxOf(3, 7) << ' ' << maxOf(2.5, 1.5) << ' ' << maxOf<std::string>("apple", "banana") << ' ' << maxOf<double>(3, 4.5) << '\n';
    std::string a = "R", b = "Y";
    swapValues(a, b);
    std::cout << a << b << '\n';
    std::vector<double> v{230.5, 231.0, 229.5};
    std::vector<std::string> words{"micro", "-", "grid"};
    std::cout << sum(v) << " | " << sum(words) << '\n';
    printAll(v);
    printAll(std::vector<int>{1, 2, 3});
}
