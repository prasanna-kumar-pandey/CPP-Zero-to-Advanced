// Day 014 · Input with cin, getline and Input Validation
// Robust input: retry until a valid number is typed
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
// Input: abc
// Input: -5
// Input: 230.5
#include <iostream>
#include <limits>

double readPositive(const char* prompt) {
    double x;
    while (true) {
        std::cout << prompt;
        if (std::cin >> x && x > 0) return x;
        if (!std::cin) {                                          // not a number at all
            if (std::cin.eof()) return 0;
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "\n  not a number, try again\n";
        } else {
            std::cout << "\n  must be positive, try again\n";
        }
    }
}

int main() {
    double v = readPositive("voltage: ");
    std::cout << "\naccepted " << v << " V\n";
}
