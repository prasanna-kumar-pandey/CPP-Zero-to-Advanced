# Day 095 · Threads: std::thread, std::jthread and Passing Arguments

_Concurrency and Multithreading_

## Starting threads (`<thread>`)
```cpp
std::thread t(work, 42);     // starts immediately
t.join();                    // wait for it to finish
```
- Every `std::thread` must be **joined** or **detached** before its destructor runs, otherwise `std::terminate`.
- Arguments are **copied** into the thread; use `std::ref(x)` to pass by reference (and make sure `x` lives long enough).
- `std::thread::hardware_concurrency()` — number of hardware threads (a hint).
- `std::this_thread::get_id()`, `sleep_for`, `yield`.
- **`std::jthread`** (C++20): joins automatically in its destructor and supports cooperative cancellation through a `std::stop_token`.
- Output from several threads can interleave; protect `std::cout` with a mutex or collect results and print afterwards.

## Examples

### Example 1: Starting, joining and passing arguments to threads  ([`example_1.cpp`](example_1.cpp))

```cpp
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
```

### Example 2: Lambdas as thread functions and collecting results without interleaving  ([`example_2.cpp`](example_2.cpp))

```cpp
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
```

### Example 3: std::jthread with stop_token: cooperative cancellation  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <atomic>
#include <chrono>
#include <iostream>
#include <thread>

int main() {
    using namespace std::chrono_literals;
    std::atomic<int> samples{0};
    {
        std::jthread logger([&samples](std::stop_token st) {
            while (!st.stop_requested()) {                     // check regularly whether we should stop
                ++samples;
                std::this_thread::sleep_for(10ms);
            }
        });
        std::this_thread::sleep_for(120ms);
        logger.request_stop();                                 // ask it to finish
    }                                                          // jthread joins automatically here
    std::cout << "logger stopped cleanly after collecting " << (samples > 3 ? "several" : "few") << " samples\n";
    std::jthread quick([] { std::cout << "a jthread needs no join() call\n"; });
}
```

## Practice

1. Search a large vector for a value with 4 threads, each searching a quarter.
2. Start 10 threads that each compute the square of their index into a result vector.
3. What happens if you forget to join a `std::thread`? Try it.
4. Write a jthread that prints a heartbeat every 50 ms until stopped.

---

[⬅ Day 094](../Day-094-Modern-C-Practice-Day-A-Meter-Data-Pipeline/README.md) · [🏠 Home](../README.md) · [Day 096 ➡](../Day-096-Data-Races-Mutexes-and-Lock-Guards/README.md)
