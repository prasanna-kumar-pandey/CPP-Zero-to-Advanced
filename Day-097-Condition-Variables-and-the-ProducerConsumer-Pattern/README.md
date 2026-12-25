# Day 097 · Condition Variables and the Producer–Consumer Pattern

_Concurrency and Multithreading_

A **condition variable** lets a thread sleep until another thread says "something changed".
```cpp
std::unique_lock lock(m);
cv.wait(lock, [&] { return !queue.empty() || done; });   // waits, re-checks the predicate (spurious wake-ups)
```
- The producer changes the shared state **under the mutex**, then calls `cv.notify_one()` / `notify_all()`.
- Always wait **with a predicate**.
- `wait_for` / `wait_until` add a timeout.
- This is how blocking queues, thread pools and pipelines are built.

## Examples

### Example 1: A blocking queue with a producer and two consumers  ([`example_1.cpp`](example_1.cpp))

```cpp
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
```

### Example 2: Ping-pong: two threads taking turns with one condition variable  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <condition_variable>
#include <iostream>
#include <mutex>
#include <string>
#include <thread>

int main() {
    std::mutex m;
    std::condition_variable cv;
    bool pingTurn = true;
    std::string log;
    auto player = [&](bool isPing, const char* word) {
        for (int i = 0; i < 4; ++i) {
            std::unique_lock lock(m);
            cv.wait(lock, [&] { return pingTurn == isPing; });
            log += word;
            log += ' ';
            pingTurn = !pingTurn;
            cv.notify_one();
        }
    };
    std::thread a(player, true, "ping"), b(player, false, "pong");
    a.join();
    b.join();
    std::cout << log << '\n';
}
```

### Example 3: wait_for with a timeout: a watchdog  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <chrono>
#include <condition_variable>
#include <iostream>
#include <mutex>
#include <thread>

int main() {
    using namespace std::chrono_literals;
    std::mutex m;
    std::condition_variable cv;
    bool heartbeat = false;
    std::thread device([&] {
        for (int i = 0; i < 3; ++i) {
            std::this_thread::sleep_for(20ms);
            { std::lock_guard lock(m); heartbeat = true; }
            cv.notify_one();
        }                                                   // then the device "hangs"
    });
    int beats = 0;
    while (true) {
        std::unique_lock lock(m);
        if (cv.wait_for(lock, 200ms, [&] { return heartbeat; })) { heartbeat = false; ++beats; }
        else { std::cout << "watchdog: no heartbeat for 200 ms after " << beats << " beats -> reset the device\n"; break; }
    }
    device.join();
}
```

## Practice

1. Build a bounded queue that blocks producers when it is full.
2. Print numbers 1 to 20 alternately from an "odd" thread and an "even" thread.
3. Implement a simple `Event` class with `set()` and `wait()`.
4. Why must `cv.wait` be given a predicate?

---

[⬅ Day 096](../Day-096-Data-Races-Mutexes-and-Lock-Guards/README.md) · [🏠 Home](../README.md) · [Day 098 ➡](../Day-098-Atomics-and-the-Memory-Model/README.md)
