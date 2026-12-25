// Day 011 · Relational, Logical and Conditional Operators
// The ternary operator and the spaceship operator
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <compare>
#include <iostream>
#include <string>

int main() {
    int marks = 67;
    std::string result = marks >= 40 ? "pass" : "fail";
    std::string grade = marks >= 90 ? "O" : marks >= 75 ? "A" : marks >= 60 ? "B" : "C";
    std::cout << marks << " -> " << result << ", grade " << grade << '\n';

    auto cmp = 3 <=> 5;
    std::cout << "3 <=> 5 is " << (cmp < 0 ? "less" : cmp > 0 ? "greater" : "equal") << '\n';
    std::string a = "apple", b = "banana";
    auto sc = a <=> b;
    std::cout << "\"apple\" <=> \"banana\" is " << (sc < 0 ? "less" : "not less") << '\n';
}
