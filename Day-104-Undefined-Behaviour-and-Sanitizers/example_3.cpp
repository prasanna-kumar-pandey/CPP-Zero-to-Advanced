// Day 104 · Undefined Behaviour and Sanitizers
// How the optimiser exploits UB: a loop that relies on signed overflow
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <climits>
#include <iostream>

// With signed int, the compiler may assume i + 1 > i ALWAYS holds (overflow is UB), so the check below
// can be deleted entirely at -O2. With unsigned, wrap-around is defined and the check is kept.
bool willIncrease(int i) { return i + 1 > i; }
bool willIncreaseUnsigned(unsigned i) { return i + 1 > i; }

int main() {
    std::cout << std::boolalpha;
    std::cout << "willIncrease(5) = " << willIncrease(5) << '\n';
    std::cout << "willIncreaseUnsigned(UINT_MAX) = " << willIncreaseUnsigned(UINT_MAX) << " (wraps to 0)\n";
    // willIncrease(INT_MAX) is UB: GCC -O2 usually prints true, UBSan reports "signed integer overflow".
    std::cout << "Rule: never rely on what UB 'usually' does.\n";
}
