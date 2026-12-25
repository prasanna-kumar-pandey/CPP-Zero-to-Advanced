// Day 100 · Latches, Barriers, Semaphores, call_once and thread_local
// counting_semaphore, call_once and thread_local
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <atomic>
#include <iostream>
#include <mutex>
#include <semaphore>
#include <thread>
#include <vector>

std::counting_semaphore<2> chargers(2);              // only 2 charging points
std::atomic<int> charging{0}, maxCharging{0};
std::once_flag initFlag;
int initCount = 0;
thread_local int perThreadCalls = 0;

void charge() {
    std::call_once(initFlag, [] { ++initCount; });   // runs exactly once, whoever gets here first
    chargers.acquire();
    int now = ++charging;
    int m = maxCharging.load();
    while (now > m && !maxCharging.compare_exchange_weak(m, now)) {}
    for (int i = 0; i < 1000; ++i) ++perThreadCalls;  // each thread has its own copy
    --charging;
    chargers.release();
}

int main() {
    std::vector<std::thread> cars;
    std::vector<int> calls(6);
    for (std::size_t c = 0; c < 6; ++c) cars.emplace_back([&, c] { charge(); calls[c] = perThreadCalls; });
    for (auto& t : cars) t.join();
    std::cout << "never more than 2 cars charging: " << std::boolalpha << (maxCharging <= 2) << '\n';
    std::cout << "initialised " << initCount << " time, each thread counted " << calls[0] << " (thread_local), main thread " << perThreadCalls << '\n';
}
