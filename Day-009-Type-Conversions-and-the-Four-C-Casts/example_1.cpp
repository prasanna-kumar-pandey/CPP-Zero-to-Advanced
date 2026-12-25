// Day 009 · Type Conversions and the Four C++ Casts
// Implicit conversions and the signed/unsigned trap
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <iostream>
#include <vector>

int main() {
    int i = 7;
    double d = i / 2;            // integer division first, then converted: 3
    double e = i / 2.0;          // 3.5
    char c = 'A';
    auto sum = c + 1;            // char promoted to int: 66
    std::cout << d << ' ' << e << ' ' << sum << ' ' << static_cast<char>(sum) << '\n';

    std::vector<int> v{10, 20, 30};
    int target = -1;
    std::cout << std::boolalpha;
    std::cout << "-1 < v.size() as unsigned: " << (static_cast<std::size_t>(target) < v.size()) << "  (-1 became " << static_cast<std::size_t>(target) << ")\n";
    std::cout << "-1 < ssize(v) (signed):    " << (target < std::ssize(v)) << "  (C++20 std::ssize avoids the trap)\n";
}
