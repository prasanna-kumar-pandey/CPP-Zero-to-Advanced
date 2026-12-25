// Day 024 · Number Programs: Primes, Sieve, GCD, Perfect Numbers and Base Conversion
// GCD, LCM, perfect numbers and strong numbers
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <iostream>
#include <numeric>

int gcdEuclid(int a, int b) { while (b) { int t = a % b; a = b; b = t; } return a; }

int main() {
    std::cout << "gcd(84,120) = " << gcdEuclid(84, 120) << " (std::gcd " << std::gcd(84, 120) << "), lcm = " << std::lcm(84, 120) << '\n';
    std::cout << "perfect numbers below 10000:";
    for (int n = 2; n < 10000; ++n) {
        int sum = 1;
        for (int d = 2; d * d <= n; ++d)
            if (n % d == 0) sum += d + (d != n / d ? n / d : 0);
        if (sum == n) std::cout << ' ' << n;
    }
    int fact[10] = {1};
    for (int i = 1; i < 10; ++i) fact[i] = fact[i - 1] * i;
    std::cout << "\nstrong numbers below 100000:";
    for (int n = 1; n < 100000; ++n) {
        int s = 0;
        for (int t = n; t > 0; t /= 10) s += fact[t % 10];
        if (s == n) std::cout << ' ' << n;
    }
    std::cout << '\n';
}
