// Day 014 · Input with cin, getline and Input Validation
// Reading numbers and a full line
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
// Input: 23 8.7
// Input: Prasanna Kumar Pandey
#include <iostream>
#include <string>

int main() {
    int age;
    double cgpa;
    std::string name;
    std::cout << "age and CGPA: ";
    std::cin >> age >> cgpa;
    std::cout << "\nfull name: ";
    std::getline(std::cin >> std::ws, name);         // std::ws skips the leftover newline
    std::cout << "\nHello " << name << " (" << name.size() << " characters), age " << age << ", CGPA " << cgpa << '\n';
}
