// Day 066 · Variadic Templates, Fold Expressions and Perfect Forwarding
// Recursive variadic templates: a type-safe format-like function
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <iostream>
#include <sstream>
#include <string>

void formatTo(std::ostringstream& os, const char* fmt) { os << fmt; }       // base case: no arguments left

template <typename T, typename... Rest>
void formatTo(std::ostringstream& os, const char* fmt, const T& first, const Rest&... rest) {
    for (; *fmt; ++fmt) {
        if (fmt[0] == '{' && fmt[1] == '}') {
            os << first;
            formatTo(os, fmt + 2, rest...);                                 // recurse with one argument fewer
            return;
        }
        os << *fmt;
    }
}

template <typename... Args>
std::string myFormat(const char* fmt, const Args&... args) {
    std::ostringstream os;
    formatTo(os, fmt, args...);
    return os.str();
}

int main() {
    std::cout << myFormat("meter {} read {} kWh at {}:{}\n", "EM-7", 1520.5, 14, 30);
    std::cout << myFormat("no placeholders here\n");
}
