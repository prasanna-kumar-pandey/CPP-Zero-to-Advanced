// Day 095 · Threads: std::thread, std::jthread and Passing Arguments
// Lambdas as thread functions and collecting results without interleaving
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <iostream>
#include <string>
#include <thread>
#include <vector>

int main() {
    std::vector<std::string> feeders{"North", "South", "East", "West"};
    std::vector<std::string> reports(feeders.size());            // each thread writes only its own slot: no data race
    std::vector<std::thread> pool;
    for (std::size_t i = 0; i < feeders.size(); ++i) {
        pool.emplace_back([i, &feeders, &reports] {
            double load = 2.5 + static_cast<double>(i) * 0.75;   // pretend we polled a device
            reports[i] = feeders[i] + " feeder: " + std::to_string(load).substr(0, 4) + " MW";
        });
    }
    for (auto& t : pool) t.join();
    for (const auto& r : reports) std::cout << r << '\n';        // printed by the main thread, in order
}
