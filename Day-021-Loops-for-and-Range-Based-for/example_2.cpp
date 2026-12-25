// Day 021 · Loops: for and Range-Based for
// Range-based for: copies, references and structured bindings
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <iostream>
#include <map>
#include <string>
#include <vector>

int main() {
    std::vector<int> marks{72, 88, 95, 61, 79};
    for (int m : marks) m += 5;                       // modifies a copy only
    std::cout << "after copy loop: " << marks[0] << '\n';
    for (int& m : marks) m += 5;                      // modifies the vector
    std::cout << "after reference loop: " << marks[0] << '\n';

    std::vector<std::string> cities{"Kurukshetra", "Ambala", "Karnal"};
    for (const auto& c : cities) std::cout << c << " (" << c.size() << ") ";
    std::cout << '\n';

    std::map<std::string, double> feederLoad{{"F1", 4.2}, {"F2", 3.7}, {"F3", 5.1}};
    for (const auto& [feeder, mw] : feederLoad) std::cout << feeder << '=' << mw << " MW  ";
    std::cout << '\n';

    for (int i = 1; const auto& c : cities) std::cout << i++ << ". " << c << '\n';    // C++20 init-statement
}
