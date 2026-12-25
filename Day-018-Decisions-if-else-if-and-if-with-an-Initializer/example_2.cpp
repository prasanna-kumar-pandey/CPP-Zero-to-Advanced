// Day 018 · Decisions: if, else if and if with an Initializer
// Nested conditions and guard clauses: classifying a triangle
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <array>
#include <iostream>
#include <string>

std::string classify(double a, double b, double c) {
    if (a <= 0 || b <= 0 || c <= 0) return "invalid: sides must be positive";       // guard clauses first
    if (a + b <= c || a + c <= b || b + c <= a) return "invalid: violates the triangle inequality";
    std::string kind = (a == b && b == c) ? "equilateral" : (a == b || b == c || a == c) ? "isosceles" : "scalene";
    double x = a * a, y = b * b, z = c * c;
    if (x + y == z || x + z == y || y + z == x) kind += ", right-angled";
    else if (x + y < z || x + z < y || y + z < x) kind += ", obtuse";
    else kind += ", acute";
    return kind;
}

int main() {
    std::array<std::array<double, 3>, 6> tests{{{3, 4, 5}, {2, 2, 2}, {5, 5, 8}, {1, 2, 3}, {4, 6, 9}, {-1, 2, 2}}};
    for (const auto& t : tests) std::cout << t[0] << ", " << t[1] << ", " << t[2] << " -> " << classify(t[0], t[1], t[2]) << '\n';
}
