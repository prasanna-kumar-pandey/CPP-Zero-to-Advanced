// Day 019 · The switch Statement and [[fallthrough]]
// A menu-driven calculator with switch
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
// Input: 12 * 4
// Input: 9 / 0
// Input: 7 % 2
// Input: 2 ^ 10
#include <cmath>
#include <iostream>

int main() {
    double a, b;
    char op;
    while (std::cin >> a >> op >> b) {
        std::cout << a << ' ' << op << ' ' << b << " = ";
        switch (op) {
            case '+': std::cout << a + b; break;
            case '-': std::cout << a - b; break;
            case '*':
            case 'x': std::cout << a * b; break;
            case '/':
                if (b == 0) std::cout << "error: division by zero";
                else std::cout << a / b;
                break;
            case '^': std::cout << std::pow(a, b); break;
            default: std::cout << "unknown operator '" << op << "'";
        }
        std::cout << '\n';
    }
}
