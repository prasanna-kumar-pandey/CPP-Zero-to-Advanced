// Day 101 · Building a Thread Pool and Parallel Algorithms
// False sharing: padding per-thread counters to separate cache lines
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <chrono>
#include <iostream>
#include <thread>
#include <vector>

struct Packed { long long value = 0; };
struct alignas(64) Padded { long long value = 0; };      // each counter on its own 64-byte cache line

template <typename Counter>
long long run(std::vector<Counter>& c) {
    auto t0 = std::chrono::steady_clock::now();
    std::vector<std::thread> pool;
    for (std::size_t i = 0; i < c.size(); ++i)
        pool.emplace_back([&c, i] { for (int k = 0; k < 2'000'000; ++k) c[i].value = c[i].value + 1; });
    for (auto& t : pool) t.join();
    return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - t0).count();
}

int main() {
    std::vector<Packed> packed(4);
    std::vector<Padded> padded(4);
    run(packed);
    run(padded);
    std::cout << "sizeof Packed " << sizeof(Packed) << ", sizeof Padded " << sizeof(Padded) << '\n';
    std::cout << "every counter reached 2000000: " << std::boolalpha << (packed[3].value == 2'000'000 && padded[3].value == 2'000'000) << '\n';
    std::cout << "(compile with -O2 and time both runs: the padded version is usually much faster on multi-core CPUs)\n";
}
