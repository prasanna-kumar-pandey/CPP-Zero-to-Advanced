// Day 029 · inline, constexpr Functions, Static Locals and Storage Duration
// Static local variables: counters and lazy initialization
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <iostream>
#include <map>
#include <string>

int nextTicket() {
    static int counter = 1000;              // initialized once, keeps its value
    return ++counter;
}

const std::map<std::string, double>& tariffs() {
    static const std::map<std::string, double> table = [] {   // built on first use only
        std::cout << "  (loading tariff table once)\n";
        return std::map<std::string, double>{{"domestic", 4.5}, {"commercial", 7.8}, {"industrial", 6.9}};
    }();
    return table;
}

int main() {
    std::cout << nextTicket() << ' ' << nextTicket() << ' ' << nextTicket() << '\n';
    double domestic = tariffs().at("domestic");          // first call builds the table
    std::cout << "domestic rate " << domestic << '\n';
    std::cout << "industrial rate " << tariffs().at("industrial") << '\n';
}
