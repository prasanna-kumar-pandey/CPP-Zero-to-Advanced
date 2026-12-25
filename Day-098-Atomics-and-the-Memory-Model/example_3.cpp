// Day 098 · Atomics and the Memory Model
// A spinlock with atomic_flag and C++20 atomic wait/notify
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <atomic>
#include <iostream>
#include <thread>
#include <vector>

class SpinLock {
public:
    void lock() { while (flag_.test_and_set(std::memory_order_acquire)) flag_.wait(true, std::memory_order_relaxed); }
    void unlock() { flag_.clear(std::memory_order_release); flag_.notify_one(); }
private:
    std::atomic_flag flag_;                               // C++20: starts clear
};

int main() {
    SpinLock sl;
    long long total = 0;
    std::vector<std::thread> pool;
    for (int t = 0; t < 4; ++t)
        pool.emplace_back([&] { for (int i = 0; i < 20'000; ++i) { sl.lock(); ++total; sl.unlock(); } });
    for (auto& th : pool) th.join();
    std::cout << "spinlock-protected total " << total << '\n';
    std::atomic<int> stage{0};
    std::thread waiter([&] { stage.wait(0); std::cout << "woken at stage " << stage.load() << '\n'; });
    stage = 1;
    stage.notify_one();
    waiter.join();
}
