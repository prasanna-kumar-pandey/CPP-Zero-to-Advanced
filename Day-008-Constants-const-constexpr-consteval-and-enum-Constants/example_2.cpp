// Day 008 · Constants: const, constexpr, consteval and enum Constants
// Compile-time computation with constexpr and consteval
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <iostream>

constexpr long long factorial(int n) { return n <= 1 ? 1 : n * factorial(n - 1); }

consteval int bitsNeeded(unsigned long long maxValue) {     // C++20: must run at compile time
    int bits = 0;
    while (maxValue > 0) { maxValue >>= 1; ++bits; }
    return bits;
}

constexpr bool isPrime(int n) {
    if (n < 2) return false;
    for (int d = 2; d * d <= n; ++d) if (n % d == 0) return false;
    return true;
}

int main() {
    constexpr long long f20 = factorial(20);
    static_assert(f20 == 2432902008176640000LL);
    static_assert(isPrime(97) && !isPrime(91));
    constexpr int adcBits = bitsNeeded(4095);
    std::cout << "20! = " << f20 << " (computed while compiling)\n";
    std::cout << "bits for values up to 4095: " << adcBits << '\n';
    int runtime = 12;
    std::cout << "factorial at run time too: " << factorial(runtime) << '\n';
}
