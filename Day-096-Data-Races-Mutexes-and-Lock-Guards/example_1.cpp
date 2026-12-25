// Day 096 · Data Races, Mutexes and Lock Guards
// A lost-update race and the mutex fix
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <iostream>
#include <mutex>
#include <thread>
#include <vector>

int main() {
    const int threads = 4, perThread = 100'000;
    long long safeCount = 0;
    std::mutex m;
    std::vector<std::thread> pool;
    for (int t = 0; t < threads; ++t)
        pool.emplace_back([&] {
            for (int i = 0; i < perThread; ++i) {
                std::lock_guard<std::mutex> lock(m);        // only one thread at a time in here
                ++safeCount;
            }
        });
    for (auto& t : pool) t.join();
    std::cout << "with a mutex: " << safeCount << " (expected " << threads * perThread << ")\n";
    // Without the lock_guard the result is usually smaller and different on every run:
    // that is a data race, which is undefined behaviour. ThreadSanitizer reports it.
}
