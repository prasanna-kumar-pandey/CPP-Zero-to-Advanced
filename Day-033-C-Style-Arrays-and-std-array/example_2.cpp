// Day 033 · C-Style Arrays and std::array
// std::array: a safer fixed-size array
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <algorithm>
#include <cmath>
#include <array>
#include <iostream>
#include <numeric>
#include <stdexcept>

std::array<double, 3> phaseCurrents() { return {12.5, 11.8, 13.4}; }    // arrays can be returned

int main() {
    auto i = phaseCurrents();
    std::cout << "size " << i.size() << ", front " << i.front() << ", back " << i.back() << '\n';
    double avg = std::accumulate(i.begin(), i.end(), 0.0) / i.size();
    double maxDev = 0;
    for (double x : i) maxDev = std::max(maxDev, std::abs(x - avg));
    std::cout << "current unbalance = " << 100 * maxDev / avg << " %\n";

    auto copy = i;                                       // copy with =
    copy.fill(0);
    std::cout << "copy filled with 0, original still " << i[0] << ", equal? " << (copy == i) << '\n';
    try {
        std::cout << i.at(3);
    } catch (const std::out_of_range& e) {
        std::cout << "at(3) throws out_of_range\n";
    }
    std::sort(i.begin(), i.end());
    std::cout << "sorted: " << i[0] << ' ' << i[1] << ' ' << i[2] << '\n';
}
