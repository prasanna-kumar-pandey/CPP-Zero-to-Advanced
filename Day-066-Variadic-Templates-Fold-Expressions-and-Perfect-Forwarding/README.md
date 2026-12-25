# Day 066 · Variadic Templates, Fold Expressions and Perfect Forwarding

_Templates and Generic Programming_

## Variadic templates
```cpp
template <typename... Args>          // a parameter pack
void log(const Args&... args);
sizeof...(Args)                      // number of arguments
```
## Fold expressions (C++17)
`(args + ...)`, `(... && args)`, `(std::cout << ... << args)`, `((std::cout << args << ' '), ...)`.

## Forwarding references and std::forward
In `template <typename T> void f(T&& x)`, `T&&` is a **forwarding (universal) reference**: it binds to lvalues and rvalues. `std::forward<T>(x)` passes the argument on with its original value category — this is how `std::make_unique` and `emplace_back` construct objects without extra copies.

## Examples

### Example 1: Variadic functions with fold expressions  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <iostream>
#include <string>

template <typename... Ts>
auto sum(Ts... xs) { return (xs + ... + 0); }

template <typename... Ts>
bool allPositive(Ts... xs) { return ((xs > 0) && ...); }

template <typename... Ts>
void printLine(const Ts&... xs) {
    std::size_t i = 0;
    ((std::cout << (i++ ? ", " : "") << xs), ...);
    std::cout << "  (" << sizeof...(xs) << " values)\n";
}

template <typename T, typename... Rest>
T maxOf(T first, Rest... rest) {
    T m = first;
    ((m = rest > m ? rest : m), ...);
    return m;
}

int main() {
    std::cout << sum(1, 2, 3, 4.5) << ' ' << sum() << '\n';
    std::cout << std::boolalpha << allPositive(3, 2.5, 7) << ' ' << allPositive(1, -2) << '\n';
    printLine("feeder", 7, 230.5, 'R', std::string("ok"));
    std::cout << maxOf(3, 9, 4, 7) << '\n';
}
```

### Example 2: Recursive variadic templates: a type-safe format-like function  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <iostream>
#include <sstream>
#include <string>

void formatTo(std::ostringstream& os, const char* fmt) { os << fmt; }       // base case: no arguments left

template <typename T, typename... Rest>
void formatTo(std::ostringstream& os, const char* fmt, const T& first, const Rest&... rest) {
    for (; *fmt; ++fmt) {
        if (fmt[0] == '{' && fmt[1] == '}') {
            os << first;
            formatTo(os, fmt + 2, rest...);                                 // recurse with one argument fewer
            return;
        }
        os << *fmt;
    }
}

template <typename... Args>
std::string myFormat(const char* fmt, const Args&... args) {
    std::ostringstream os;
    formatTo(os, fmt, args...);
    return os.str();
}

int main() {
    std::cout << myFormat("meter {} read {} kWh at {}:{}\n", "EM-7", 1520.5, 14, 30);
    std::cout << myFormat("no placeholders here\n");
}
```

### Example 3: Perfect forwarding: a factory that builds objects without extra copies  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include <vector>

struct Device {
    std::string name;
    double kw;
    Device(std::string n, double k) : name(std::move(n)), kw(k) { std::cout << "  construct " << name << '\n'; }
    Device(const Device& o) : name(o.name), kw(o.kw) { std::cout << "  COPY " << name << '\n'; }
    Device(Device&& o) noexcept : name(std::move(o.name)), kw(o.kw) { std::cout << "  move\n"; }
};

template <typename T, typename... Args>
std::unique_ptr<T> create(Args&&... args) {                          // like std::make_unique
    return std::unique_ptr<T>(new T(std::forward<Args>(args)...));
}

template <typename T>
void show(T&& x) {
    if constexpr (std::is_lvalue_reference_v<T>) std::cout << "  got an lvalue\n";
    else std::cout << "  got an rvalue\n";
    (void)x;
}

int main() {
    auto d = create<Device>("inverter", 5.0);
    std::vector<Device> v;
    v.reserve(2);
    v.emplace_back("battery", 10.0);                                  // forwards to the constructor: no copy
    v.push_back(Device("panel", 0.54));                               // constructs a temporary, then moves it
    std::string n = "x";
    show(n);
    show(std::string("y"));
    show(std::move(n));
}
```

## Practice

1. Write `printAll(args...)` that prints each argument on its own line with a fold expression.
2. Write `average(args...)` returning a double.
3. Implement your own `makeShared<T>(args...)` using `std::forward`.
4. What is the difference between `T&&` in a template and `std::string&&`?

---

[⬅ Day 065](../Day-065-Template-Specialization-and-Non-Type-Template-Parameters/README.md) · [🏠 Home](../README.md) · [Day 067 ➡](../Day-067-Concepts-and-requires-C-20/README.md)
