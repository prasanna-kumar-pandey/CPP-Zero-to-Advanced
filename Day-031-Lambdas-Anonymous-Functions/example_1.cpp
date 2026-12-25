// Day 031 · Lambdas: Anonymous Functions
// Lambdas with algorithms
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

int main() {
    std::vector<int> loads{42, 87, 15, 66, 93, 28, 71};
    std::sort(loads.begin(), loads.end(), [](int a, int b) { return a > b; });
    std::cout << "descending:";
    for (int x : loads) std::cout << ' ' << x;
    int limit = 60;
    auto heavy = std::count_if(loads.begin(), loads.end(), [limit](int x) { return x > limit; });
    std::cout << "\nabove " << limit << ": " << heavy << '\n';

    std::vector<std::string> names{"Kavya", "Om", "Bhavesh", "Ira"};
    std::sort(names.begin(), names.end(), [](const std::string& a, const std::string& b) { return a.size() < b.size(); });
    std::for_each(names.begin(), names.end(), [](const std::string& n) { std::cout << n << ' '; });
    std::cout << '\n';
    auto square = [](auto x) { return x * x; };          // generic lambda
    std::cout << square(7) << ' ' << square(1.5) << '\n';
}
