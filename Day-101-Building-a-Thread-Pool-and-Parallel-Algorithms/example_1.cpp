// Day 101 · Building a Thread Pool and Parallel Algorithms
// A reusable thread pool returning futures
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <condition_variable>
#include <functional>
#include <future>
#include <iostream>
#include <memory>
#include <mutex>
#include <queue>
#include <thread>
#include <vector>

class ThreadPool {
public:
    explicit ThreadPool(std::size_t n) {
        for (std::size_t i = 0; i < n; ++i)
            workers_.emplace_back([this] {
                while (true) {
                    std::function<void()> job;
                    {
                        std::unique_lock lock(m_);
                        cv_.wait(lock, [this] { return stop_ || !jobs_.empty(); });
                        if (stop_ && jobs_.empty()) return;
                        job = std::move(jobs_.front());
                        jobs_.pop();
                    }
                    job();                                   // run outside the lock
                }
            });
    }
    ~ThreadPool() {
        { std::lock_guard lock(m_); stop_ = true; }
        cv_.notify_all();
        for (auto& w : workers_) w.join();
    }
    template <typename F, typename... Args>
    auto submit(F f, Args... args) -> std::future<decltype(f(args...))> {
        using R = decltype(f(args...));
        auto task = std::make_shared<std::packaged_task<R()>>([f, args...] { return f(args...); });
        auto fut = task->get_future();
        { std::lock_guard lock(m_); jobs_.emplace([task] { (*task)(); }); }
        cv_.notify_one();
        return fut;
    }
private:
    std::vector<std::thread> workers_;
    std::queue<std::function<void()>> jobs_;
    std::mutex m_;
    std::condition_variable cv_;
    bool stop_ = false;
};

double feederLoss(double amps, double ohms) { return amps * amps * ohms / 1000; }   // kW

int main() {
    ThreadPool pool(4);
    std::vector<std::future<double>> results;
    for (int f = 1; f <= 8; ++f) results.push_back(pool.submit(feederLoss, 50.0 * f, 0.4));
    double total = 0;
    for (std::size_t i = 0; i < results.size(); ++i) {
        double kw = results[i].get();
        std::cout << "feeder " << i + 1 << " loss " << kw << " kW\n";
        total += kw;
    }
    std::cout << "total loss " << total << " kW\n";
    auto text = pool.submit([](int n) { return std::string(static_cast<std::size_t>(n), '*'); }, 5);
    std::cout << text.get() << '\n';
}
