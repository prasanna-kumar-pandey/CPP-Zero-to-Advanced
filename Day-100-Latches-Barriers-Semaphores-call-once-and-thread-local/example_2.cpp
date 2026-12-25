// Day 100 · Latches, Barriers, Semaphores, call_once and thread_local
// barrier: a phased simulation where all threads finish a step together
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <barrier>
#include <iostream>
#include <thread>
#include <vector>

int main() {
    const int nodes = 4, steps = 3;
    std::vector<double> voltage{1.00, 0.98, 0.97, 0.95}, next(voltage);
    int step = 0;
    auto onPhaseDone = [&]() noexcept {                     // runs once, after all threads arrive
        voltage = next;
        ++step;
        std::cout << "step " << step << ':';
        for (double v : voltage) std::cout << ' ' << v;
        std::cout << '\n';
    };
    std::barrier sync(nodes, onPhaseDone);
    std::vector<std::thread> pool;
    for (int n = 0; n < nodes; ++n)
        pool.emplace_back([&, n] {
            for (int s = 0; s < steps; ++s) {
                std::size_t i = static_cast<std::size_t>(n);
                double left = i > 0 ? voltage[i - 1] : 1.0, right = i + 1 < voltage.size() ? voltage[i + 1] : voltage[i];
                next[i] = (left + voltage[i] + right) / 3;   // smooth towards the neighbours
                sync.arrive_and_wait();                      // wait for everyone before the next step
            }
        });
    for (auto& t : pool) t.join();
}
