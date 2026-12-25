// Day 030 · Recursion
// Classic recursive functions
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <iostream>
#include <string>

long long factorial(int n) { return n <= 1 ? 1 : n * factorial(n - 1); }
int sumDigits(int n) { return n == 0 ? 0 : n % 10 + sumDigits(n / 10); }
int gcd(int a, int b) { return b == 0 ? a : gcd(b, a % b); }
double power(double x, int n) {
    if (n == 0) return 1;
    if (n < 0) return 1 / power(x, -n);
    double h = power(x, n / 2);
    return n % 2 == 0 ? h * h : h * h * x;
}
std::string reverse(const std::string& s) { return s.empty() ? "" : reverse(s.substr(1)) + s[0]; }
bool isPalindrome(const std::string& s, std::size_t i, std::size_t j) { return i >= j || (s[i] == s[j] && isPalindrome(s, i + 1, j - 1)); }
std::string toBinary(unsigned n) { return n < 2 ? std::to_string(n) : toBinary(n / 2) + std::to_string(n % 2); }

int main() {
    std::cout << "20! = " << factorial(20) << '\n';
    std::cout << "sumDigits(98765) = " << sumDigits(98765) << ", gcd(1071, 462) = " << gcd(1071, 462) << '\n';
    std::cout << "2^-3 = " << power(2, -3) << ", 3^13 = " << power(3, 13) << '\n';
    std::cout << "reverse(\"recursion\") = " << reverse("recursion") << '\n';
    std::string w = "malayalam";
    std::cout << w << " palindrome? " << isPalindrome(w, 0, w.size() - 1) << ", toBinary(37) = " << toBinary(37) << '\n';
}
