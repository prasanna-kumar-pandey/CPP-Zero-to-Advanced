// Day 020 · Loops: while and do-while
// A do-while menu with input checking
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
// Input: 1 230
// Input: 2 15
// Input: 3
// Input: 7
// Input: 0
#include <format>
#include <iostream>

int main() {
    double volts = 0, amps = 0;
    int choice;
    do {
        std::cout << "\n1 set voltage  2 set current  3 show power  0 exit: ";
        if (!(std::cin >> choice)) break;
        switch (choice) {
            case 1: std::cin >> volts; std::cout << "voltage = " << volts << " V"; break;
            case 2: std::cin >> amps; std::cout << "current = " << amps << " A"; break;
            case 3: std::cout << std::format("P = {:.1f} W", volts * amps); break;
            case 0: std::cout << "bye"; break;
            default: std::cout << "invalid choice " << choice;
        }
    } while (choice != 0);
    std::cout << '\n';
}
