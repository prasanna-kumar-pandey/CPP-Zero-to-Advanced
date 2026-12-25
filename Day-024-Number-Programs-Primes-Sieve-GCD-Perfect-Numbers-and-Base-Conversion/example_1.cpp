// Day 024 · Number Programs: Primes, Sieve, GCD, Perfect Numbers and Base Conversion
// Sieve of Eratosthenes, twin primes and prime factorisation
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <iostream>
#include <vector>

int main() {
    const int N = 100;
    std::vector<bool> composite(N + 1, false);
    for (int p = 2; p * p <= N; ++p)
        if (!composite[p])
            for (int m = p * p; m <= N; m += p) composite[m] = true;
    std::cout << "primes:";
    for (int i = 2; i <= N; ++i) if (!composite[i]) std::cout << ' ' << i;
    std::cout << "\ntwin primes:";
    for (int i = 2; i + 2 <= N; ++i) if (!composite[i] && !composite[i + 2]) std::cout << " (" << i << ',' << i + 2 << ')';
    std::cout << '\n';

    long long n = 9'699'690;
    std::cout << n << " =";
    for (long long d = 2; d * d <= n; ++d)
        while (n % d == 0) { std::cout << ' ' << d; n /= d; }
    if (n > 1) std::cout << ' ' << n;
    std::cout << '\n';
}
