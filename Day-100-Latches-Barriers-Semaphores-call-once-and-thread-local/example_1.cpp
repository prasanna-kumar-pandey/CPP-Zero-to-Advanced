// Day 100 · Latches, Barriers, Semaphores, call_once and thread_local
// latch: wait until every worker has finished initialising
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <iostream>
#include <latch>
#include <string>
#include <thread>
#include <vector>

int main() {
    const int workers = 4;
    std::latch ready(workers);
    std::vector<std::string> status(workers);
    std::vector<std::thread> pool;
    for (int i = 0; i < workers; ++i)
        pool.emplace_back([&, i] {
            status[static_cast<std::size_t>(i)] = "module " + std::to_string(i) + " calibrated";
            ready.count_down();                          // this worker is ready
        });
    ready.wait();                                        // main waits until the count reaches 0
    for (const auto& s : status) std::cout << s << '\n';
    std::cout << "all modules ready, starting the plant\n";
    for (auto& t : pool) t.join();
}
