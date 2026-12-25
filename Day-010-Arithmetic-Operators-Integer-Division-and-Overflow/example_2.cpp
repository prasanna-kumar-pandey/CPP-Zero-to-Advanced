// Day 010 · Arithmetic Operators, Integer Division and Overflow
// Prefix and postfix increment
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <iostream>

int main() {
    int i = 5;
    int a = i++;          // a = 5, i = 6
    int b = ++i;          // i = 7, b = 7
    std::cout << "a=" << a << " b=" << b << " i=" << i << '\n';
    int countdown = 3;
    while (countdown--) std::cout << "tick " << countdown << '\n';    // uses the old value in the test
    std::cout << "after loop countdown = " << countdown << '\n';
    // int bad = i++ + i++;   unsequenced modification: avoid (warned by -Wsequence-point)
}
