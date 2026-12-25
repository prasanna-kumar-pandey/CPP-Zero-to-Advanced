// Day 065 · Template Specialization and Non-Type Template Parameters
// Compile-time computation with templates vs constexpr
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <iostream>

template <unsigned N> struct Factorial { static constexpr unsigned long long value = N * Factorial<N - 1>::value; };
template <> struct Factorial<0> { static constexpr unsigned long long value = 1; };     // the base case is a specialization

template <unsigned N> struct Fib { static constexpr unsigned long long value = Fib<N - 1>::value + Fib<N - 2>::value; };
template <> struct Fib<0> { static constexpr unsigned long long value = 0; };
template <> struct Fib<1> { static constexpr unsigned long long value = 1; };

constexpr unsigned long long factorial(unsigned n) { return n == 0 ? 1 : n * factorial(n - 1); }   // the modern way

int main() {
    static_assert(Factorial<10>::value == 3628800);
    static_assert(factorial(10) == Factorial<10>::value);
    std::cout << "20! = " << Factorial<20>::value << ", fib(80) = " << Fib<80>::value << " (computed by the compiler)\n";
}
