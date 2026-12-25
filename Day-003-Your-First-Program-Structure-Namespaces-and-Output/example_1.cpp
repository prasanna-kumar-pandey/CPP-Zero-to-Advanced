// Day 003 · Your First Program: Structure, Namespaces and Output
// Output with cout, cerr and escape sequences
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <iostream>

int main() {
    std::cout << "Line 1\n" << "Line 2" << std::endl;
    std::cout << "Tab\tseparated\tcolumns\n";
    std::cout << "Quotes: \"C++\" and backslash: \\ and a single quote: \'\n";
    std::cout << "Numbers chain too: " << 42 << ' ' << 3.14 << ' ' << true << ' ' << 'Z' << '\n';
    std::cout << std::boolalpha << "boolalpha prints " << true << '\n';
    std::cerr << "This goes to the error stream (stderr)\n";
    std::cout << R"(Raw string: C:\new\table "no escapes needed")" << '\n';
}
