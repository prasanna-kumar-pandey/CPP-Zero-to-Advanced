# Day 081 · Exceptions: throw, try, catch and Stack Unwinding

_Error Handling_

## The mechanism
```cpp
try {
    risky();                     // may throw
} catch (const std::out_of_range& e) {   // most specific first
    ...
} catch (const std::exception& e) {      // base class: catches the rest of the standard ones
    std::cerr << e.what();
} catch (...) {                           // anything at all
    throw;                                // rethrow the same exception
}
```
- `throw` any type, but throw **objects derived from `std::exception`**, and catch **by const reference** (no slicing, no copy).
- **Stack unwinding**: when an exception leaves a function, all local objects are destroyed (destructors run) — this is why RAII makes C++ exception-safe.
- An exception that is never caught calls `std::terminate`.
- Never let an exception escape a destructor.
- Exceptions are for **exceptional** situations (file missing, invalid input from outside), not for normal control flow.

## Examples

### Example 1: Throwing and catching standard exceptions  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

double parseVoltage(const std::string& text) {
    std::size_t used = 0;
    double v = std::stod(text, &used);                    // throws invalid_argument or out_of_range
    if (used != text.size()) throw std::invalid_argument("trailing characters in '" + text + "'");
    if (v < 0 || v > 1000) throw std::out_of_range("voltage " + text + " outside 0..1000");
    return v;
}

int main() {
    std::vector<std::string> inputs{"230.5", "abc", "12kV", "5000", "1e400", "415"};
    for (const auto& s : inputs) {
        try {
            double v = parseVoltage(s);                    // may throw before anything is printed
            std::cout << s << " -> " << v << " V\n";
        } catch (const std::out_of_range& e) {
            std::cout << s << " -> out of range: " << e.what() << '\n';
        } catch (const std::invalid_argument& e) {
            std::cout << s << " -> invalid: " << e.what() << '\n';
        }
    }
    std::vector<int> v{1, 2, 3};
    try { std::cout << v.at(10); } catch (const std::exception& e) { std::cout << "vector::at -> " << e.what() << '\n'; }
}
```

### Example 2: Stack unwinding: destructors run while the exception travels up  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <iostream>
#include <stdexcept>
#include <string>

struct Trace {
    std::string name;
    explicit Trace(std::string n) : name(std::move(n)) { std::cout << "  enter " << name << '\n'; }
    ~Trace() { std::cout << "  leave " << name << " (destructor)\n"; }
};

void level3(int x) {
    Trace t("level3");
    if (x < 0) throw std::runtime_error("negative value in level3");
    std::cout << "  level3 finished normally\n";
}
void level2(int x) { Trace t("level2"); level3(x); std::cout << "  never printed when level3 throws\n"; }
void level1(int x) { Trace t("level1"); level2(x); }

int main() {
    try {
        level1(-5);
    } catch (const std::exception& e) {
        std::cout << "caught in main: " << e.what() << '\n';
    }
    std::cout << "--- now without an error ---\n";
    level1(5);
}
```

### Example 3: Rethrowing, catch(...) and translating errors between layers  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <iostream>
#include <stdexcept>
#include <string>

void readSensor(int id) {
    if (id == 3) throw 42;                                           // legacy code throwing an int (bad practice)
    if (id == 4) throw std::runtime_error("CRC mismatch on sensor 4");
}

void pollAll() {
    for (int id = 1; id <= 5; ++id) {
        try {
            readSensor(id);
            std::cout << "sensor " << id << " ok\n";
        } catch (const std::runtime_error& e) {
            std::cout << "sensor " << id << " logged and rethrown: " << e.what() << '\n';
            throw;                                                    // same exception object goes up
        } catch (...) {
            std::cout << "sensor " << id << " threw something unknown, converting\n";
        }
    }
}

int main() {
    try {
        pollAll();
    } catch (const std::exception& e) {
        std::cout << "main: polling stopped -> " << e.what() << '\n';
    }
}
```

## Practice

1. Write `safeDivide(a, b)` that throws `std::domain_error` when b is 0.
2. Read integers from the user until valid input is given, using `std::stoi` and catching its exceptions.
3. Show that a `std::unique_ptr` frees memory when an exception passes through.
4. What happens if an exception is thrown while another is being unwound?

---

[⬅ Day 080](../Day-080-STL-Practice-Day-Solving-Problems-with-Containers-and-Algorithms/README.md) · [🏠 Home](../README.md) · [Day 082 ➡](../Day-082-The-Exception-Hierarchy-and-Custom-Exceptions/README.md)
