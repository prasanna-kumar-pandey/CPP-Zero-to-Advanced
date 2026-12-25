// Day 040 · Pointers: Addresses, Dereferencing and nullptr
// const and pointers
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <iostream>

int main() {
    int a = 1, b = 2;
    const int* readOnly = &a;       // value can't change through it
    // *readOnly = 5;               error
    readOnly = &b;                  // but it can point elsewhere
    int* const fixed = &a;          // can't point elsewhere
    *fixed = 10;                    // but can change the value
    // fixed = &b;                  error
    const int* const both = &b;
    std::cout << *readOnly << ' ' << a << ' ' << *both << '\n';
    std::cout << "read declarations right to left: 'fixed is a const pointer to int'\n";
}
