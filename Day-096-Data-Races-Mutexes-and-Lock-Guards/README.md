# Day 096 · Data Races, Mutexes and Lock Guards

_Concurrency and Multithreading_

## The problem
`++counter` from two threads is read–modify–write: updates get lost. A **data race** (two threads, same memory, at least one writing, no synchronisation) is **undefined behaviour**.

## The fix: mutual exclusion (`<mutex>`)
```cpp
std::mutex m;
{
    std::lock_guard<std::mutex> lock(m);   // locks now, unlocks at the end of the scope (RAII)
    ++counter;
}
```
| Lock | Use |
|------|-----|
| `lock_guard` | simplest scoped lock |
| `unique_lock` | can unlock/relock, defer, move; needed with condition variables |
| `scoped_lock` (C++17) | locks **several** mutexes at once without deadlock |
| `shared_lock` + `shared_mutex` | many readers or one writer |
- Keep critical sections small; never call unknown code while holding a lock.
- Compile with `-fsanitize=thread` (ThreadSanitizer) to find races.

## Examples

### Example 1: A lost-update race and the mutex fix  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <iostream>
#include <mutex>
#include <thread>
#include <vector>

int main() {
    const int threads = 4, perThread = 100'000;
    long long safeCount = 0;
    std::mutex m;
    std::vector<std::thread> pool;
    for (int t = 0; t < threads; ++t)
        pool.emplace_back([&] {
            for (int i = 0; i < perThread; ++i) {
                std::lock_guard<std::mutex> lock(m);        // only one thread at a time in here
                ++safeCount;
            }
        });
    for (auto& t : pool) t.join();
    std::cout << "with a mutex: " << safeCount << " (expected " << threads * perThread << ")\n";
    // Without the lock_guard the result is usually smaller and different on every run:
    // that is a data race, which is undefined behaviour. ThreadSanitizer reports it.
}
```

### Example 2: A thread-safe bank account and scoped_lock for transfers  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <iostream>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

class Account {
public:
    explicit Account(std::string name, long long paise) : name_(std::move(name)), balance_(paise) {}
    void deposit(long long p) { std::lock_guard lock(m_); balance_ += p; }
    long long balance() const { std::lock_guard lock(m_); return balance_; }
    friend bool transfer(Account& from, Account& to, long long p) {
        std::scoped_lock lock(from.m_, to.m_);             // locks both, in a deadlock-free way
        if (from.balance_ < p) return false;
        from.balance_ -= p;
        to.balance_ += p;
        return true;
    }
    const std::string& name() const { return name_; }
private:
    std::string name_;
    long long balance_;
    mutable std::mutex m_;                                 // mutable: lockable in const functions
};

int main() {
    Account a("Ishaan", 100'000), b("Jiya", 100'000);
    std::vector<std::thread> pool;
    for (int i = 0; i < 4; ++i) {
        pool.emplace_back([&] { for (int k = 0; k < 1000; ++k) transfer(a, b, 50); });   // a -> b
        pool.emplace_back([&] { for (int k = 0; k < 1000; ++k) transfer(b, a, 30); });   // b -> a, opposite order
    }
    for (auto& t : pool) t.join();
    std::cout << a.name() << ' ' << a.balance() << ", " << b.name() << ' ' << b.balance() << " (depends on thread timing)\ntotal " << a.balance() + b.balance() << " - money is always conserved\n";
}
```

### Example 3: unique_lock, try_lock and shared_mutex for a read-mostly cache  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <iostream>
#include <map>
#include <mutex>
#include <shared_mutex>
#include <string>
#include <thread>
#include <vector>

class TariffTable {
public:
    double get(const std::string& k) const {
        std::shared_lock lock(m_);                       // many readers at the same time
        auto it = t_.find(k);
        return it == t_.end() ? 0 : it->second;
    }
    void set(const std::string& k, double v) {
        std::unique_lock lock(m_);                       // a writer is alone
        t_[k] = v;
    }
private:
    mutable std::shared_mutex m_;
    std::map<std::string, double> t_{{"domestic", 4.5}, {"commercial", 7.8}};
};

int main() {
    TariffTable table;
    std::vector<std::thread> readers;
    std::vector<double> sums(4);
    for (std::size_t r = 0; r < 4; ++r) readers.emplace_back([&, r] { for (int i = 0; i < 10'000; ++i) sums[r] += table.get("domestic"); });
    std::thread writer([&] { table.set("industrial", 6.9); });
    for (auto& t : readers) t.join();
    writer.join();
    std::cout << "reader 0 summed " << sums[0] << ", industrial = " << table.get("industrial") << '\n';
    std::mutex m;
    std::unique_lock lock(m, std::defer_lock);           // not locked yet
    std::cout << std::boolalpha << "try_lock: " << lock.try_lock() << ", owns: " << lock.owns_lock() << '\n';
    lock.unlock();
    std::cout << "after unlock owns: " << lock.owns_lock() << '\n';
}
```

## Practice

1. Make a thread-safe `Counter` class with `increment()` and `value()`.
2. Write a thread-safe logger that prints whole lines without interleaving.
3. Explain why locking two mutexes in different orders can deadlock, and fix it with `std::scoped_lock`.
4. Build the race example with `-fsanitize=thread` after removing the lock and read the report.

---

[⬅ Day 095](../Day-095-Threads-std-thread-std-jthread-and-Passing-Arguments/README.md) · [🏠 Home](../README.md) · [Day 097 ➡](../Day-097-Condition-Variables-and-the-ProducerConsumer-Pattern/README.md)
