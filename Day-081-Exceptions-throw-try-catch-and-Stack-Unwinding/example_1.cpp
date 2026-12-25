// Day 081 · Exceptions: throw, try, catch and Stack Unwinding
// Throwing and catching standard exceptions
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

double parseVoltage(const std::string& text) {
    std::size_t used = 0;
    double v = std::stod(text, &used);                    // throws invalid_argument or out_of_range
    if (used != text.size()) throw std::invalid_argument("trailing characters in '" + text + "'");
    if (v < 0 || v > 1000) throw std::out_of_range("voltage " + text + " outside 0..1000");
    return v;
}

int main() {
    std::vector<std::string> inputs{"230.5", "abc", "12kV", "5000", "1e400", "415"};
    for (const auto& s : inputs) {
        try {
            double v = parseVoltage(s);                    // may throw before anything is printed
            std::cout << s << " -> " << v << " V\n";
        } catch (const std::out_of_range& e) {
            std::cout << s << " -> out of range: " << e.what() << '\n';
        } catch (const std::invalid_argument& e) {
            std::cout << s << " -> invalid: " << e.what() << '\n';
        }
    }
    std::vector<int> v{1, 2, 3};
    try { std::cout << v.at(10); } catch (const std::exception& e) { std::cout << "vector::at -> " << e.what() << '\n'; }
}
