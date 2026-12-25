// Day 022 · Nested Loops, break, continue and goto
// goto for escaping nested loops (and why a function is nicer)
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <iostream>

int main() {
    const int target = 391;                    // find two primes p, q with p * q = target
    for (int p = 2; p < target; ++p) {
        for (int q = p; q < target; ++q) {
            if (p * q == target) {
                std::cout << target << " = " << p << " x " << q << '\n';
                goto done;                     // jumps out of both loops
            }
            if (p * q > target) break;
        }
    }
    std::cout << "no factors found\n";
done:
    std::cout << "search finished (a function with return is usually clearer than goto)\n";
}
