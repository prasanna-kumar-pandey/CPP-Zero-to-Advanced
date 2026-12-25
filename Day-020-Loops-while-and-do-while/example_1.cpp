// Day 020 · Loops: while and do-while
// Digit programs: reverse, sum, palindrome and Armstrong numbers
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <cmath>
#include <iostream>
#include <string>

bool isArmstrong(int n) {
    int digits = static_cast<int>(std::to_string(n).size()), sum = 0, t = n;
    while (t > 0) {
        sum += static_cast<int>(std::lround(std::pow(t % 10, digits)));
        t /= 10;
    }
    return sum == n;
}

int main() {
    int n = 12321, rev = 0, digitSum = 0, t = n;
    while (t > 0) {
        int d = t % 10;
        rev = rev * 10 + d;
        digitSum += d;
        t /= 10;
    }
    std::cout << n << ": reversed " << rev << ", digit sum " << digitSum << ", palindrome " << std::boolalpha << (rev == n) << '\n';
    std::cout << "Armstrong numbers below 10000:";
    int k = 1;
    while (k < 10000) {
        if (isArmstrong(k)) std::cout << ' ' << k;
        ++k;
    }
    std::cout << '\n';
}
