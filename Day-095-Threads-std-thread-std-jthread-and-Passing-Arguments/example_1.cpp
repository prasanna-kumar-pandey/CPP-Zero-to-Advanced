// Day 095 · Threads: std::thread, std::jthread and Passing Arguments
// Starting, joining and passing arguments to threads
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <iostream>
#include <numeric>
#include <thread>
#include <vector>

void partialSum(const std::vector<int>& data, std::size_t from, std::size_t to, long long& result) {
    result = std::accumulate(data.begin() + static_cast<long>(from), data.begin() + static_cast<long>(to), 0LL);
}

int main() {
    std::vector<int> data(1'000'000);
    std::iota(data.begin(), data.end(), 1);
    const std::size_t parts = 4, chunk = data.size() / parts;
    std::vector<long long> results(parts);
    std::vector<std::thread> threads;
    for (std::size_t i = 0; i < parts; ++i)
        threads.emplace_back(partialSum, std::cref(data), i * chunk, (i + 1) * chunk, std::ref(results[i]));   // std::ref: by reference
    for (auto& t : threads) t.join();                         // wait for all of them
    long long total = 0;
    for (std::size_t i = 0; i < parts; ++i) { std::cout << "part " << i << ": " << results[i] << '\n'; total += results[i]; }
    std::cout << "total " << total << " (formula n(n+1)/2 = " << 1'000'000LL * 1'000'001 / 2 << ")\n";
    std::cout << "hardware threads available: " << (std::thread::hardware_concurrency() > 0 ? "known" : "unknown") << '\n';
}
