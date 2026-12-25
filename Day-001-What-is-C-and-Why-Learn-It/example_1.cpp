// Day 001 · What is C++ and Why Learn It
// The classic first program
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <iostream>

int main() {
    std::cout << "Hello, C++!\n";
    std::cout << "This program was compiled with a C++" << __cplusplus / 100 % 100 << " compiler (value " << __cplusplus << ")\n";
    return 0;
}
