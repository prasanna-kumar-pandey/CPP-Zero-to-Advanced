# Day 083 · Exception Safety, noexcept and RAII

_Error Handling_

## Exception-safety guarantees
| Guarantee | Meaning |
|-----------|---------|
| **no-throw** | never throws (`noexcept`): destructors, swaps, moves |
| **strong** | if it throws, the state is unchanged (commit or rollback) |
| **basic** | if it throws, no leaks and the object is still valid (but may have changed) |
| none | anything can happen — avoid |

## Techniques
- RAII for every resource (memory, files, locks) — no `new`/`delete` pairs that can be skipped.
- **Copy-and-swap** gives the strong guarantee for assignment.
- Do all the work that might throw first, then commit with non-throwing operations.

## noexcept
- `void f() noexcept;` promises not to throw; if it does, `std::terminate` is called.
- Move constructors should be `noexcept`, otherwise `std::vector` **copies** instead of moving on reallocation (to keep its strong guarantee).
- `noexcept(expr)` operator checks at compile time.

## Examples

### Example 1: Leaky code vs RAII code under exceptions  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <iostream>
#include <memory>
#include <stdexcept>

struct Buffer {
    explicit Buffer(int id) : id_(id) { std::cout << "  allocate buffer " << id_ << '\n'; }
    ~Buffer() { std::cout << "  free buffer " << id_ << '\n'; }
    int id_;
};

void process(bool fail) { if (fail) throw std::runtime_error("processing failed"); }

void rawVersion() {
    Buffer* b = new Buffer(1);
    try { process(true); }
    catch (...) { delete b; throw; }    // easy to forget; gets ugly with several resources
    delete b;
}

void raiiVersion() {
    auto b = std::make_unique<Buffer>(2);  // freed automatically whatever happens
    auto c = std::make_unique<Buffer>(3);
    process(true);
}

int main() {
    try { rawVersion(); } catch (const std::exception& e) { std::cout << "raw: " << e.what() << '\n'; }
    try { raiiVersion(); } catch (const std::exception& e) { std::cout << "raii: " << e.what() << '\n'; }
}
```

### Example 2: The strong guarantee with copy-and-swap and commit-or-rollback  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

class Schedule {
public:
    void addSlots(const std::vector<std::string>& newSlots) {
        std::vector<std::string> copy = slots_;               // 1. work on a copy (may throw: nothing changed yet)
        for (const auto& s : newSlots) {
            if (std::find(copy.begin(), copy.end(), s) != copy.end()) throw std::invalid_argument("slot " + s + " already booked");
            copy.push_back(s);
        }
        slots_.swap(copy);                                     // 2. commit with a no-throw swap
    }
    void print() const { for (const auto& s : slots_) std::cout << s << ' '; std::cout << '\n'; }
private:
    std::vector<std::string> slots_{"09:00", "10:00"};
};

int main() {
    Schedule s;
    s.addSlots({"11:00", "12:00"});
    s.print();
    try { s.addSlots({"13:00", "10:00", "14:00"}); }           // fails halfway
    catch (const std::exception& e) { std::cout << "error: " << e.what() << '\n'; }
    std::cout << "unchanged after failure: ";
    s.print();
}
```

### Example 3: noexcept: why vector copies when the move constructor may throw  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <iostream>
#include <string>
#include <utility>
#include <vector>

struct SafeMove {
    std::string data = "x";
    SafeMove() = default;
    SafeMove(const SafeMove& o) : data(o.data) { ++copies; }
    SafeMove(SafeMove&& o) noexcept : data(std::move(o.data)) { ++moves; }
    inline static int copies = 0, moves = 0;
};

struct RiskyMove {
    std::string data = "x";
    RiskyMove() = default;
    RiskyMove(const RiskyMove& o) : data(o.data) { ++copies; }
    RiskyMove(RiskyMove&& o) : data(std::move(o.data)) { ++moves; }      // not noexcept
    inline static int copies = 0, moves = 0;
};

int sum(int a, int b) noexcept { return a + b; }
int risky(int a) { return a; }

int main() {
    std::vector<SafeMove> a(4);
    std::vector<RiskyMove> b(4);
    a.reserve(100);                                    // reallocation
    b.reserve(100);
    std::cout << "noexcept move: " << SafeMove::moves << " moves, " << SafeMove::copies << " copies\n";
    std::cout << "throwing move: " << RiskyMove::moves << " moves, " << RiskyMove::copies << " copies\n";
    std::cout << std::boolalpha << "sum is noexcept: " << noexcept(sum(1, 2)) << ", risky is noexcept: " << noexcept(risky(1)) << '\n';
}
```

## Practice

1. Give a `Matrix` class a copy-and-swap assignment operator.
2. Mark the move operations of your own string class `noexcept` and measure vector growth.
3. Which guarantee does `std::vector::push_back` give?
4. Write a function that updates two maps so that either both change or neither does.

---

[⬅ Day 082](../Day-082-The-Exception-Hierarchy-and-Custom-Exceptions/README.md) · [🏠 Home](../README.md) · [Day 084 ➡](../Day-084-Error-Handling-without-Exceptions-optional-variant-any-and-expected/README.md)
