// Day 087 · String Streams, CSV Processing and Stream Manipulators
// Parsing a CSV file into structs and writing a summary report
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>

struct Bill { std::string consumer, area; double units; };

int main() {
    std::ofstream("bills.csv") << "consumer,area,units\nC-101,North,245\nC-102,South,410.5\nC-103,North,98\nC-104,East,612\nC-105,South,bad\nC-106,East,330\n";
    std::ifstream in("bills.csv");
    std::string line;
    std::getline(in, line);                                    // header
    std::vector<Bill> bills;
    int lineNo = 1;
    while (std::getline(in, line)) {
        ++lineNo;
        std::istringstream ss(line);
        Bill b;
        std::string units;
        std::getline(ss, b.consumer, ',');
        std::getline(ss, b.area, ',');
        std::getline(ss, units);
        try { b.units = std::stod(units); bills.push_back(b); }
        catch (const std::exception&) { std::cout << "line " << lineNo << " skipped: bad units '" << units << "'\n"; }
    }
    std::map<std::string, std::pair<int, double>> byArea;
    for (const auto& b : bills) { byArea[b.area].first++; byArea[b.area].second += b.units; }
    std::ofstream rep("summary.txt");
    for (std::ostream* os : {static_cast<std::ostream*>(&std::cout), static_cast<std::ostream*>(&rep)}) {
        *os << std::left << std::setw(8) << "Area" << std::right << std::setw(6) << "Bills" << std::setw(10) << "Units" << '\n';
        for (const auto& [area, s] : byArea) *os << std::left << std::setw(8) << area << std::right << std::setw(6) << s.first << std::setw(10) << std::fixed << std::setprecision(1) << s.second << '\n';
    }
}
