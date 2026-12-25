// Day 089 · std::chrono: Durations, Clocks, Time Points and Calendars
// Measuring elapsed time with steady_clock
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <chrono>
#include <iostream>
#include <thread>
#include <vector>

int main() {
    using namespace std::chrono;
    auto start = steady_clock::now();
    std::this_thread::sleep_for(milliseconds(120));
    auto slept = duration_cast<milliseconds>(steady_clock::now() - start);
    std::cout << "slept at least 120 ms: " << std::boolalpha << (slept >= milliseconds(120)) << '\n';
    auto t0 = steady_clock::now();
    std::vector<long long> v;
    for (int i = 0; i < 1'000'000; ++i) v.push_back(static_cast<long long>(i) * i);
    auto took = duration<double, std::milli>(steady_clock::now() - t0);
    std::cout << "filled " << v.size() << " elements, took a positive time: " << (took.count() > 0) << '\n';
}
