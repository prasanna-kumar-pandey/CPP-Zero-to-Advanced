// Day 097 · Condition Variables and the Producer–Consumer Pattern
// A blocking queue with a producer and two consumers
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <condition_variable>
#include <iostream>
#include <mutex>
#include <optional>
#include <queue>
#include <thread>
#include <vector>

template <typename T>
class BlockingQueue {
public:
    void push(T x) {
        { std::lock_guard lock(m_); q_.push(std::move(x)); }
        cv_.notify_one();
    }
    void close() {
        { std::lock_guard lock(m_); closed_ = true; }
        cv_.notify_all();
    }
    std::optional<T> pop() {                                     // empty optional = closed and drained
        std::unique_lock lock(m_);
        cv_.wait(lock, [&] { return !q_.empty() || closed_; });
        if (q_.empty()) return std::nullopt;
        T x = std::move(q_.front());
        q_.pop();
        return x;
    }
private:
    std::mutex m_;
    std::condition_variable cv_;
    std::queue<T> q_;
    bool closed_ = false;
};

int main() {
    BlockingQueue<int> jobs;
    std::vector<long long> handled(2);
    std::vector<int> counts(2);
    std::vector<std::thread> workers;
    for (std::size_t w = 0; w < 2; ++w)
        workers.emplace_back([&, w] { while (auto j = jobs.pop()) { handled[w] += *j; ++counts[w]; } });
    for (int i = 1; i <= 1000; ++i) jobs.push(i);
    jobs.close();
    for (auto& t : workers) t.join();
    std::cout << "jobs handled: " << counts[0] + counts[1] << ", sum " << handled[0] + handled[1] << " (expected 500500)\n";
}
