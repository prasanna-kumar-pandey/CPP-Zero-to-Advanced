# Day 099 · Futures, std::async, std::promise and packaged_task

_Concurrency and Multithreading_

Getting a **result** back from another thread (`<future>`):
- `std::async(std::launch::async, f, args...)` runs `f` (in a new thread) and returns a `std::future<R>`; `future.get()` waits and returns the result — **or rethrows the exception** thrown inside.
- `std::launch::deferred` runs lazily on `get()` in the calling thread.
- `std::promise<T>` — the producer side: `set_value` / `set_exception`; `promise.get_future()`.
- `std::packaged_task<R(Args)>` wraps a callable so its result goes into a future (used by thread pools).
- `std::shared_future` can be read by many threads.
- `wait_for` returns `future_status::ready/timeout/deferred`.

## Examples

### Example 1: std::async: parallel tasks that return values  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <cmath>
#include <future>
#include <iostream>
#include <vector>

bool isPrime(long long n) {
    if (n < 2) return false;
    for (long long d = 2; d * d <= n; ++d) if (n % d == 0) return false;
    return true;
}

long long countPrimes(long long from, long long to) {
    long long c = 0;
    for (long long n = from; n < to; ++n) c += isPrime(n);
    return c;
}

int main() {
    const long long limit = 200'000, parts = 4;
    std::vector<std::future<long long>> futures;
    for (long long p = 0; p < parts; ++p)
        futures.push_back(std::async(std::launch::async, countPrimes, p * limit / parts, (p + 1) * limit / parts));
    long long total = 0;
    for (auto& f : futures) total += f.get();                    // waits for each result
    std::cout << "primes below " << limit << ": " << total << " (single-threaded check " << countPrimes(0, limit) << ")\n";
}
```

### Example 2: Exceptions travel through futures; promise and set_exception  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <future>
#include <iostream>
#include <stdexcept>
#include <thread>

double readSensor(int id) {
    if (id == 2) throw std::runtime_error("sensor 2 not responding");
    return 20.0 + id;
}

int main() {
    for (int id = 1; id <= 3; ++id) {
        auto f = std::async(std::launch::async, readSensor, id);
        try { double c = f.get(); std::cout << "sensor " << id << ": " << c << " C\n"; }
        catch (const std::exception& e) { std::cout << "sensor " << id << " failed: " << e.what() << '\n'; }   // rethrown by get()
    }
    std::promise<std::string> p;
    std::future<std::string> result = p.get_future();
    std::thread worker([&p] {
        try { throw std::invalid_argument("bad checksum"); }
        catch (...) { p.set_exception(std::current_exception()); }
    });
    try { std::cout << result.get(); } catch (const std::exception& e) { std::cout << "promise delivered an exception: " << e.what() << '\n'; }
    worker.join();
}
```

### Example 3: packaged_task, deferred launch and shared_future  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <chrono>
#include <future>
#include <iostream>
#include <thread>
#include <vector>

int main() {
    std::packaged_task<double(double, double)> task([](double v, double i) { return v * i; });
    std::future<double> power = task.get_future();
    std::thread t(std::move(task), 230.0, 12.0);            // the task runs in another thread
    std::cout << "power = " << power.get() << " W\n";
    t.join();
    auto lazy = std::async(std::launch::deferred, [] { return 42; });
    std::cout << "deferred status: " << (lazy.wait_for(std::chrono::seconds(0)) == std::future_status::deferred ? "deferred (runs on get)" : "running") << ", value " << lazy.get() << '\n';
    std::promise<void> startSignal;
    std::shared_future<void> start = startSignal.get_future().share();
    std::vector<int> order(3);
    std::vector<std::thread> runners;
    for (int r = 0; r < 3; ++r) runners.emplace_back([start, r, &order] { start.wait(); order[static_cast<std::size_t>(r)] = r + 1; });
    startSignal.set_value();                                 // release all waiting threads at once
    for (auto& th : runners) th.join();
    std::cout << "all runners started: " << order[0] + order[1] + order[2] << " == 6\n";
}
```

## Practice

1. Compute the sum of squares of 1..10^7 with 4 `std::async` tasks.
2. Use a promise to send the result of a simulation from a worker thread to main.
3. Handle an exception thrown by an async task.
4. What is the difference between `launch::async` and `launch::deferred`?

---

[⬅ Day 098](../Day-098-Atomics-and-the-Memory-Model/README.md) · [🏠 Home](../README.md) · [Day 100 ➡](../Day-100-Latches-Barriers-Semaphores-call-once-and-thread-local/README.md)
