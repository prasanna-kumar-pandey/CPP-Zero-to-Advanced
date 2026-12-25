// Day 018 · Decisions: if, else if and if with an Initializer
// if with initializer and the assignment-in-condition trap
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <iostream>
#include <map>
#include <string>

int main() {
    std::map<std::string, int> stock{{"MCB", 40}, {"RCCB", 0}, {"Fuse", 15}};
    for (std::string item : {"MCB", "RCCB", "Isolator"}) {
        if (auto it = stock.find(item); it == stock.end())
            std::cout << item << ": not in catalogue\n";
        else if (it->second == 0)
            std::cout << item << ": out of stock\n";
        else
            std::cout << item << ": " << it->second << " in stock\n";
        // 'it' does not exist here any more
    }
    int alarms = 0;
    if ((alarms = 3)) std::cout << "double parentheses show the assignment is intended: alarms = " << alarms << '\n';
    // if (alarms = 3)  -> g++ -Wall warns: suggest parentheses around assignment used as truth value
}
