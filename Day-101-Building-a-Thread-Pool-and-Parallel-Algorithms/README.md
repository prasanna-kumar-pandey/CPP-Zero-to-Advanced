# Day 101 · Building a Thread Pool and Parallel Algorithms

_Concurrency and Multithreading_

Creating a thread per task is expensive. A **thread pool** starts N workers once; tasks go into a queue; workers take tasks and run them. `submit` returns a `std::future` for each task's result (using `std::packaged_task`).

## Parallel STL algorithms (C++17)
`std::sort(std::execution::par, v.begin(), v.end());` — policies `seq`, `par`, `par_unseq`, `unseq` (`<execution>`). With GCC they need Intel TBB (`-ltbb`); MSVC supports them out of the box.

## Guidelines
- Prefer tasks (`async`, pools) over raw threads; share as little as possible; prefer message passing (queues).
- Amdahl's law: speed-up is limited by the serial part.
- Avoid **false sharing** (threads writing to variables on the same cache line).

## Examples

### Example 1: A reusable thread pool returning futures  ([`example_1.cpp`](example_1.cpp))

```cpp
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
```

### Example 2: Parallel merge sort with std::async and a depth limit  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <algorithm>
#include <future>
#include <iostream>
#include <random>
#include <vector>

void parallelSort(std::vector<int>& v, std::size_t lo, std::size_t hi, int depth) {
    if (hi - lo < 10'000 || depth == 0) { std::sort(v.begin() + static_cast<long>(lo), v.begin() + static_cast<long>(hi)); return; }
    std::size_t mid = lo + (hi - lo) / 2;
    auto left = std::async(std::launch::async, parallelSort, std::ref(v), lo, mid, depth - 1);   // left half in another thread
    parallelSort(v, mid, hi, depth - 1);                                                          // right half here
    left.get();
    std::inplace_merge(v.begin() + static_cast<long>(lo), v.begin() + static_cast<long>(mid), v.begin() + static_cast<long>(hi));
}

int main() {
    std::mt19937 gen(5);
    std::vector<int> v(400'000);
    for (auto& x : v) x = static_cast<int>(gen() % 1'000'000);
    auto copy = v;
    parallelSort(v, 0, v.size(), 3);                     // at most 2^3 = 8 parallel pieces
    std::sort(copy.begin(), copy.end());
    std::cout << "sorted correctly: " << std::boolalpha << (v == copy) << ", first " << v.front() << ", last " << v.back() << '\n';
}
```

### Example 3: False sharing: padding per-thread counters to separate cache lines  ([`example_3.cpp`](example_3.cpp))

```cpp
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
```

## Practice

1. Add a `waitAll()` method to the thread pool.
2. Use the pool to compute statistics of 16 CSV files in parallel.
3. Measure the speed-up of the parallel merge sort for depth 0, 1, 2 and 3.
4. Try `std::sort(std::execution::par, ...)` with MSVC or with GCC + `-ltbb`.

---

[⬅ Day 100](../Day-100-Latches-Barriers-Semaphores-call-once-and-thread-local/README.md) · [🏠 Home](../README.md) · [Day 102 ➡](../Day-102-The-Preprocessor-Macros-Conditional-Compilation-and-Include-Guards/README.md)
