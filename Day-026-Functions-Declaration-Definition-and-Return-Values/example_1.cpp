// Day 026 · Functions: Declaration, Definition and Return Values
// Functions with prototypes, early return and nodiscard
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <cctype>
#include <iostream>
#include <string>

bool isPrime(int n);                        // prototypes: definitions come after main
double celsiusToFahrenheit(double c);
[[nodiscard]] std::string initials(const std::string& full);
void printLine(int width, char ch = '=');

int main() {
    printLine(30);
    std::cout << "isPrime(97) = " << isPrime(97) << ", isPrime(91) = " << isPrime(91) << '\n';
    std::cout << "37 C = " << celsiusToFahrenheit(37) << " F\n";
    std::cout << "initials: " << initials("prasanna kumar pandey") << '\n';
    printLine(30, '-');
}

bool isPrime(int n) {
    if (n < 2) return false;                 // early return
    for (int d = 2; d * d <= n; ++d)
        if (n % d == 0) return false;
    return true;
}

double celsiusToFahrenheit(double c) { return c * 9 / 5 + 32; }

std::string initials(const std::string& full) {
    std::string out;
    bool start = true;
    for (char ch : full) {
        if (ch == ' ') { start = true; continue; }
        if (start) out += static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
        start = false;
    }
    return out;
}

void printLine(int width, char ch) { std::cout << std::string(static_cast<std::size_t>(width), ch) << '\n'; }
