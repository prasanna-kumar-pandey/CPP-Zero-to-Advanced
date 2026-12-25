// Day 014 · Input with cin, getline and Input Validation
// Reading until the end of input and summarising
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
// Input: 12.5 7.25 30
// Input: 18 4.75
#include <iomanip>
#include <iostream>

int main() {
    double x, sum = 0, maxValue = 0;
    int count = 0;
    while (std::cin >> x) {                     // stops at end of input
        sum += x;
        maxValue = count == 0 || x > maxValue ? x : maxValue;
        ++count;
    }
    std::cout << "read " << count << " values, total " << sum << ", max " << maxValue;
    if (count > 0) std::cout << ", average " << std::fixed << std::setprecision(2) << sum / count;
    std::cout << '\n';
}
