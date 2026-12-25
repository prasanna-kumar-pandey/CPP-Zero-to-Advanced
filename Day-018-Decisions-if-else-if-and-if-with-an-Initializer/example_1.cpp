// Day 018 · Decisions: if, else if and if with an Initializer
// Grade calculator with an else-if ladder
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
// Input: 78.5
#include <iostream>
#include <string>

std::string grade(double p) {
    if (p < 0 || p > 100) return "INVALID";
    if (p >= 90) return "O (Outstanding)";
    else if (p >= 80) return "A+ (Excellent)";
    else if (p >= 70) return "A (Very good)";
    else if (p >= 60) return "B+ (Good)";
    else if (p >= 50) return "B (Above average)";
    else if (p >= 40) return "C (Pass)";
    else return "F (Fail)";
}

int main() {
    double p;
    std::cout << "percentage: ";
    std::cin >> p;
    std::cout << "\ngrade: " << grade(p) << '\n';
    for (double t : {95.0, 81.0, 45.5, 39.9, 120.0}) std::cout << t << " -> " << grade(t) << '\n';
}
