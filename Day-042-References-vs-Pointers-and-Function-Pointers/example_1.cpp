// Day 042 · References vs Pointers, and Function Pointers
// References are aliases, pointers are addresses
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <iostream>
#include <string>

std::string& longer(std::string& a, std::string& b) { return a.size() >= b.size() ? a : b; }   // returns an alias

// int& bad() { int local = 5; return local; }      // dangling: g++ warns "reference to local variable returned"

int main() {
    int x = 10, y = 20;
    int& r = x;
    r = y;                       // assigns y's VALUE to x; r still refers to x
    std::cout << "x = " << x << " (r cannot be re-seated)\n";
    int* p = &x;
    p = &y;                      // pointers can point elsewhere
    *p = 99;
    std::cout << "y = " << y << '\n';
    std::string a = "Ambala", b = "Kurukshetra";
    longer(a, b) += "!";         // modify whichever is longer through the returned reference
    std::cout << a << ' ' << b << '\n';
}
