// Day 011 · Relational, Logical and Conditional Operators
// Comparisons, logical operators and short-circuiting
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <iostream>

bool checkSensor(int id) {
    std::cout << "  (checking sensor " << id << ")\n";
    return id % 2 == 0;
}

int main() {
    double v = 247.5, f = 50.02;
    bool voltageOk = v >= 207 && v <= 253;
    bool frequencyOk = !(f < 49.5 || f > 50.5);
    std::cout << std::boolalpha << "voltage ok: " << voltageOk << ", frequency ok: " << frequencyOk << '\n';

    std::cout << "false && checkSensor(2):\n" << (false && checkSensor(2)) << '\n';   // right side never runs
    std::cout << "true  || checkSensor(4):\n" << (true || checkSensor(4)) << '\n';
    std::cout << "true  && checkSensor(3):\n" << (true && checkSensor(3)) << '\n';
}
