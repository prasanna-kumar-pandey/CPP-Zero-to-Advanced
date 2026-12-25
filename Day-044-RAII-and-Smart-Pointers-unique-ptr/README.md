# Day 044 · RAII and Smart Pointers: unique_ptr

_Pointers and Memory_

## RAII — Resource Acquisition Is Initialization
Tie a resource (memory, file, lock, socket) to an object's **lifetime**: acquire in the constructor, release in the destructor. When the object goes out of scope — normally or because of an exception — the resource is released. This is *the* central C++ idiom.

## std::unique_ptr<T> (`<memory>`)
- **Sole owner** of a heap object; deletes it automatically.
- Cannot be copied, only **moved** (`std::move`) — ownership transfer is explicit.
- Create with `std::make_unique<T>(args...)`.
- Zero overhead compared with a raw pointer.
- `get()` (observe), `release()` (give up ownership), `reset()` (delete and replace), custom deleters (e.g. `fclose` for a `FILE*`).

## Examples

### Example 1: unique_ptr: automatic deletion and ownership transfer  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <iostream>
#include <memory>
#include <string>
#include <utility>

struct Sensor {
    std::string name;
    explicit Sensor(std::string n) : name(std::move(n)) { std::cout << "  + " << name << '\n'; }
    ~Sensor() { std::cout << "  - " << name << '\n'; }
};

std::unique_ptr<Sensor> makeSensor(const std::string& n) { return std::make_unique<Sensor>(n); }   // returning moves

void inspect(const Sensor& s) { std::cout << "  inspecting " << s.name << '\n'; }                 // non-owning access

int main() {
    auto a = makeSensor("temperature");
    inspect(*a);
    auto b = std::move(a);                              // ownership moves to b, a becomes null
    std::cout << "a is " << (a ? "set" : "empty") << ", b owns " << b->name << '\n';
    b.reset(new Sensor("pressure"));                    // deletes temperature, owns pressure
    {
        auto local = std::make_unique<Sensor>("vibration");
    }                                                   // vibration deleted here
    std::cout << "end of main\n";
}                                                       // pressure deleted here
```

### Example 2: A vector of unique_ptr and polymorphic ownership  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <iostream>
#include <memory>
#include <vector>

struct Load {
    virtual ~Load() = default;
    virtual double kw() const = 0;
};
struct Motor : Load { double kw() const override { return 7.5 / 0.9; } };
struct Heater : Load { double kw() const override { return 3.0; } };
struct Lights : Load { double kw() const override { return 0.6; } };

int main() {
    std::vector<std::unique_ptr<Load>> loads;
    loads.push_back(std::make_unique<Motor>());
    loads.push_back(std::make_unique<Heater>());
    loads.push_back(std::make_unique<Lights>());
    double total = 0;
    for (const auto& l : loads) total += l->kw();
    std::cout << loads.size() << " loads, total " << total << " kW\n";
    loads.erase(loads.begin() + 1);                        // the heater is deleted automatically
    std::cout << "after removing one: " << loads.size() << " loads\n";
}
```

### Example 3: RAII for non-memory resources: a file and a timer with custom cleanup  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <chrono>
#include <cstdio>
#include <iostream>
#include <memory>

struct FileCloser { void operator()(std::FILE* f) const { if (f) { std::fclose(f); std::cout << "  file closed\n"; } } };
using FilePtr = std::unique_ptr<std::FILE, FileCloser>;

class ScopedTimer {                                      // prints the elapsed time when it is destroyed
public:
    explicit ScopedTimer(const char* label) : label_(label), start_(std::chrono::steady_clock::now()) {}
    ~ScopedTimer() {
        auto us = std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now() - start_).count();
        std::cout << "  " << label_ << " took " << (us >= 0 ? "some" : "?") << " microseconds\n";
    }
private:
    const char* label_;
    std::chrono::steady_clock::time_point start_;
};

int main() {
    {
        ScopedTimer t("writing the log");
        FilePtr f(std::fopen("raii_log.txt", "w"));
        if (!f) return 1;
        std::fprintf(f.get(), "breaker CB-3 tripped\n");
    }                                                    // file closed, then the timer reports
    std::remove("raii_log.txt");
    std::cout << "resources released even without explicit close calls\n";
}
```

## Practice

1. Store `std::unique_ptr<Shape>` objects in a vector and print their areas.
2. Write a function that takes ownership: `void install(std::unique_ptr<Device> d)`.
3. Write an RAII class that prints "lock" in the constructor and "unlock" in the destructor.
4. Why can't a `unique_ptr` be copied?

---

[⬅ Day 043](../Day-043-Dynamic-Memory-Stack-vs-Heap-new-and-delete/README.md) · [🏠 Home](../README.md) · [Day 045 ➡](../Day-045-shared-ptr-weak-ptr-and-Choosing-Ownership/README.md)
