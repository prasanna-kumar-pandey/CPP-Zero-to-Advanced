// Day 028 · Default Arguments and Function Overloading
// Overloaded functions and overload resolution
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <cmath>
#include <iostream>
#include <numbers>
#include <string>

double area(double radius) { return std::numbers::pi * radius * radius; }
int area(int side) { return side * side; }
int area(int length, int width) { return length * width; }
double area(double a, double b, double c) { double s = (a + b + c) / 2; return std::sqrt(s * (s - a) * (s - b) * (s - c)); }

void show(int) { std::cout << "show(int)\n"; }
void show(double) { std::cout << "show(double)\n"; }
void show(const std::string&) { std::cout << "show(const std::string&)\n"; }
void show(char) = delete;                       // forbid characters explicitly

int main() {
    std::cout << area(4) << ' ' << area(4, 6) << ' ' << area(2.0) << ' ' << area(3.0, 4.0, 5.0) << '\n';
    show(5);                 // exact match int
    show(5.0f);              // float -> double promotion
    show("text");            // const char* -> std::string conversion
    show(static_cast<short>(3));   // short -> int promotion
    // show('x');            error: use of deleted function
    // show(5L);             error: ambiguous (long -> int or long -> double)
}
