// Day 027 · Parameter Passing: By Value, By Reference, By const Reference and By Pointer
// Value vs reference vs pointer: the swap example
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <iostream>

void swapByValue(int a, int b) { int t = a; a = b; b = t; }             // swaps copies only
void swapByRef(int& a, int& b) { int t = a; a = b; b = t; }            // swaps the caller's variables
void swapByPtr(int* a, int* b) { if (!a || !b) return; int t = *a; *a = *b; *b = t; }

int main() {
    int x = 1, y = 2;
    swapByValue(x, y); std::cout << "by value:     x=" << x << " y=" << y << '\n';
    swapByRef(x, y);   std::cout << "by reference: x=" << x << " y=" << y << '\n';
    swapByPtr(&x, &y); std::cout << "by pointer (swaps back): x=" << x << " y=" << y << '\n';
    swapByPtr(&x, nullptr);
    std::cout << "pointer version safely ignores nullptr\n";

    int value = 10;
    int& alias = value;                    // a reference is another name for value
    alias = 99;
    std::cout << "value through alias: " << value << ", same address: " << (&alias == &value) << '\n';
}
