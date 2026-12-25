# Day 029 · inline, constexpr Functions, Static Locals and Storage Duration

_Functions_

## inline
Today `inline` mainly means "this definition may appear in several translation units" (needed for functions **defined in headers**). The optimiser decides itself whether to inline a call. C++17 `inline` variables allow globals defined in headers.

## constexpr / consteval functions
Run at compile time when given constant arguments (seen on the constants day).

## Storage duration
| Kind | Lifetime | Example |
|------|----------|---------|
| automatic | the block | local variables |
| static | whole program | globals, `static` locals, `static` members |
| thread | the thread | `thread_local` |
| dynamic | `new` to `delete` | heap objects |

A **static local** variable is initialized once (thread-safely since C++11) and keeps its value between calls — useful for counters and lazy initialization.

## Internal linkage
`static` at namespace scope or an **anonymous namespace** makes a name private to its `.cpp` file.

## Examples

### Example 1: Static local variables: counters and lazy initialization  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <iostream>
#include <map>
#include <string>

int nextTicket() {
    static int counter = 1000;              // initialized once, keeps its value
    return ++counter;
}

const std::map<std::string, double>& tariffs() {
    static const std::map<std::string, double> table = [] {   // built on first use only
        std::cout << "  (loading tariff table once)\n";
        return std::map<std::string, double>{{"domestic", 4.5}, {"commercial", 7.8}, {"industrial", 6.9}};
    }();
    return table;
}

int main() {
    std::cout << nextTicket() << ' ' << nextTicket() << ' ' << nextTicket() << '\n';
    double domestic = tariffs().at("domestic");          // first call builds the table
    std::cout << "domestic rate " << domestic << '\n';
    std::cout << "industrial rate " << tariffs().at("industrial") << '\n';
}
```

### Example 2: Lifetimes: automatic, static and thread_local  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <iostream>
#include <thread>

struct Tracer {
    const char* name;
    explicit Tracer(const char* n) : name(n) { std::cout << "  construct " << name << '\n'; }
    ~Tracer() { std::cout << "  destroy   " << name << '\n'; }
};

Tracer globalTracer("global (static storage)");
thread_local int perThread = 0;

void f() {
    static Tracer once("static local in f");
    Tracer local("automatic local in f");
}

int main() {
    std::cout << "main starts\n";
    f();
    f();                                         // the static local is NOT created again
    std::thread t([] { perThread = 42; std::cout << "  thread sees perThread = " << perThread << '\n'; });
    t.join();
    std::cout << "main thread still has perThread = " << perThread << '\n';
    std::cout << "main ends (statics are destroyed after this)\n";
}
```

### Example 3: inline functions and variables in a header-style unit  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <iostream>

namespace units {
    inline constexpr double kPi = 3.141592653589793;           // C++17 inline variable: safe in headers
    inline double degToRad(double d) { return d * kPi / 180; }  // inline: may be defined in many .cpp files
    constexpr double kmToMiles(double km) { return km * 0.621371; }
}

namespace {                                                     // anonymous namespace: private to this file
    int helperCalls = 0;
    double helper(double x) { ++helperCalls; return x * 2; }
}

int main() {
    std::cout << "90 deg = " << units::degToRad(90) << " rad\n";
    static_assert(units::kmToMiles(100) > 62);
    std::cout << "helper " << helper(2.5) << ", calls " << helperCalls << '\n';
}
```

## Practice

1. Write a function that returns how many times it has been called.
2. Use a static local to cache an expensive table of square roots.
3. Explain the difference between `static` inside a function and at file scope.
4. Why must functions defined in headers be `inline` (or templates)?

---

[⬅ Day 028](../Day-028-Default-Arguments-and-Function-Overloading/README.md) · [🏠 Home](../README.md) · [Day 030 ➡](../Day-030-Recursion/README.md)
