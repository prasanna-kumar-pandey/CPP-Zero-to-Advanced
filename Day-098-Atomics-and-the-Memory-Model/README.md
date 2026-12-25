# Day 098 · Atomics and the Memory Model

_Concurrency and Multithreading_

`std::atomic<T>` (`<atomic>`) makes single operations indivisible without a mutex: `load`, `store`, `exchange`, `fetch_add`, `fetch_sub`, `compare_exchange_weak/strong`, and `++`, `+=`.
- `is_lock_free()` tells whether hardware instructions are used.
- **Memory orders**: `memory_order_seq_cst` (default, simplest), `acquire`/`release` (publish data from one thread to another), `relaxed` (only atomicity, e.g. counters).
- `std::atomic_flag` — the simplest spinlock building block; C++20 adds `wait`/`notify` on atomics.
- Atomics make **one variable** safe; for invariants across several variables, use a mutex.
- CAS loop pattern: read, compute, `compare_exchange_weak` until it succeeds.

## Examples

### Example 1: Atomic counters and fetch_add  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <atomic>
#include <iostream>
#include <thread>
#include <vector>

int main() {
    std::atomic<long long> pulses{0};
    std::atomic<int> maxSeen{0};
    std::vector<std::thread> meters;
    for (int m = 0; m < 4; ++m)
        meters.emplace_back([&, m] {
            for (int i = 0; i < 50'000; ++i) pulses.fetch_add(1, std::memory_order_relaxed);   // just counting
            int candidate = (m + 1) * 100;
            int cur = maxSeen.load();
            while (candidate > cur && !maxSeen.compare_exchange_weak(cur, candidate)) {}       // CAS loop: atomic max
        });
    for (auto& t : meters) t.join();
    std::cout << "pulses " << pulses << " (expected 200000), max " << maxSeen << ", lock free: " << std::boolalpha << pulses.is_lock_free() << '\n';
}
```

### Example 2: Release/acquire: publishing data from one thread to another  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <atomic>
#include <iostream>
#include <string>
#include <thread>

std::string config;                                      // ordinary data
std::atomic<bool> ready{false};

int main() {
    std::thread loader([] {
        config = "baud=9600;parity=N";                   // 1. write the data
        ready.store(true, std::memory_order_release);    // 2. publish: everything before is visible to an acquirer
    });
    std::thread user([] {
        while (!ready.load(std::memory_order_acquire)) {}  // 3. wait until published
        std::cout << "config seen by the second thread: " << config << '\n';   // 4. guaranteed to see the write
    });
    loader.join();
    user.join();
}
```

### Example 3: A spinlock with atomic_flag and C++20 atomic wait/notify  ([`example_3.cpp`](example_3.cpp))

```cpp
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
```

## Practice

1. Count words in 4 text chunks in parallel using an `std::atomic<int>`.
2. Implement an atomic "maximum" with a CAS loop for doubles.
3. When is a mutex better than several atomics?
4. Explain release/acquire with a real-life analogy.

---

[⬅ Day 097](../Day-097-Condition-Variables-and-the-ProducerConsumer-Pattern/README.md) · [🏠 Home](../README.md) · [Day 099 ➡](../Day-099-Futures-std-async-std-promise-and-packaged-task/README.md)
