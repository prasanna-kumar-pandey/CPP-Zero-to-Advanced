# Day 100 · Latches, Barriers, Semaphores, call_once and thread_local

_Concurrency and Multithreading_

C++20 synchronisation primitives:
| Primitive | Header | Behaviour |
|-----------|--------|-----------|
| `std::latch` | `<latch>` | count down once to zero; threads wait for it (single use) |
| `std::barrier` | `<barrier>` | reusable meeting point for phases; optional completion function |
| `std::counting_semaphore<N>` / `binary_semaphore` | `<semaphore>` | limit how many threads use a resource |
Also: `std::call_once` + `std::once_flag` (run initialisation exactly once), `thread_local` variables (one copy per thread), and function-local `static` initialisation is thread-safe ("magic statics").

## Examples

### Example 1: latch: wait until every worker has finished initialising  ([`example_1.cpp`](example_1.cpp))

```cpp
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
```

### Example 2: barrier: a phased simulation where all threads finish a step together  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <barrier>
#include <iostream>
#include <thread>
#include <vector>

int main() {
    const int nodes = 4, steps = 3;
    std::vector<double> voltage{1.00, 0.98, 0.97, 0.95}, next(voltage);
    int step = 0;
    auto onPhaseDone = [&]() noexcept {                     // runs once, after all threads arrive
        voltage = next;
        ++step;
        std::cout << "step " << step << ':';
        for (double v : voltage) std::cout << ' ' << v;
        std::cout << '\n';
    };
    std::barrier sync(nodes, onPhaseDone);
    std::vector<std::thread> pool;
    for (int n = 0; n < nodes; ++n)
        pool.emplace_back([&, n] {
            for (int s = 0; s < steps; ++s) {
                std::size_t i = static_cast<std::size_t>(n);
                double left = i > 0 ? voltage[i - 1] : 1.0, right = i + 1 < voltage.size() ? voltage[i + 1] : voltage[i];
                next[i] = (left + voltage[i] + right) / 3;   // smooth towards the neighbours
                sync.arrive_and_wait();                      // wait for everyone before the next step
            }
        });
    for (auto& t : pool) t.join();
}
```

### Example 3: counting_semaphore, call_once and thread_local  ([`example_3.cpp`](example_3.cpp))

```cpp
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
```

## Practice

1. Use a latch so a "race start" happens only when 5 runner threads are ready.
2. Simulate 3 phases of a parallel matrix computation with a barrier.
3. Limit parallel downloads to 3 with a counting_semaphore.
4. Make a lazily created singleton thread-safe in two different ways.

---

[⬅ Day 099](../Day-099-Futures-std-async-std-promise-and-packaged-task/README.md) · [🏠 Home](../README.md) · [Day 101 ➡](../Day-101-Building-a-Thread-Pool-and-Parallel-Algorithms/README.md)
