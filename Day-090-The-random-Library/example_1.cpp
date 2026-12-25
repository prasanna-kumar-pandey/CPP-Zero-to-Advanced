// Day 090 · The random Library
// Engines, seeds and the common distributions
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <iomanip>
#include <iostream>
#include <random>

int main() {
    std::mt19937 gen(2026);                                       // fixed seed: same output every run
    std::uniform_int_distribution<int> dice(1, 6);
    std::uniform_real_distribution<double> unit(0.0, 1.0);
    std::normal_distribution<double> voltage(230.0, 3.0);
    std::bernoulli_distribution faulty(0.05);
    std::cout << "dice:";
    for (int i = 0; i < 10; ++i) std::cout << ' ' << dice(gen);
    std::cout << "\nuniform:";
    for (int i = 0; i < 4; ++i) std::cout << ' ' << std::fixed << std::setprecision(3) << unit(gen);
    std::cout << "\nvoltages:";
    for (int i = 0; i < 4; ++i) std::cout << ' ' << std::setprecision(1) << voltage(gen);
    int faults = 0;
    for (int i = 0; i < 10'000; ++i) faults += faulty(gen);
    std::cout << "\nfaulty units in 10000 (5% expected): " << faults << '\n';
    std::random_device rd;                                         // for real programs: a fresh seed each run
    std::mt19937 fresh(rd());
    std::cout << "a non-deterministic roll is between 1 and 6: " << std::boolalpha << (dice(fresh) >= 1) << '\n';
}
