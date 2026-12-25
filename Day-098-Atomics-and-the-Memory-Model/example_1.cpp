// Day 098 · Atomics and the Memory Model
// Atomic counters and fetch_add
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <atomic>
#include <iostream>
#include <thread>
#include <vector>

int main() {
    std::atomic<long long> pulses{0};
    std::atomic<int> maxSeen{0};
    std::vector<std::thread> meters;
    for (int m = 0; m < 4; ++m)
        meters.emplace_back([&, m] {
            for (int i = 0; i < 50'000; ++i) pulses.fetch_add(1, std::memory_order_relaxed);   // just counting
            int candidate = (m + 1) * 100;
            int cur = maxSeen.load();
            while (candidate > cur && !maxSeen.compare_exchange_weak(cur, candidate)) {}       // CAS loop: atomic max
        });
    for (auto& t : meters) t.join();
    std::cout << "pulses " << pulses << " (expected 200000), max " << maxSeen << ", lock free: " << std::boolalpha << pulses.is_lock_free() << '\n';
}
