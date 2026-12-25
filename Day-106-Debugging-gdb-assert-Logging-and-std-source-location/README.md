# Day 106 · Debugging: gdb, assert, Logging and std::source_location

_Advanced C++ and Tooling_

## Debugger workflow (gdb / lldb / Visual Studio / VS Code)
Compile with `-g -O0`, then:
| gdb command | Meaning |
|-------------|---------|
| `gdb ./app` / `run args` | start |
| `break main`, `break file.cpp:42`, `break f if x > 10` | breakpoints (conditional) |
| `next` / `step` / `finish` / `continue` | step over / into / out / resume |
| `print x`, `print v`, `display x`, `info locals` | inspect |
| `backtrace` (`bt`), `frame 2`, `up`, `down` | the call stack (where did it crash?) |
| `watch total` | stop when a variable changes |
| `gdb ./app core` | post-mortem on a core dump |
## In the code
- `assert(cond)` (`<cassert>`) — checks during development; disabled with `-DNDEBUG`.
- Logging with levels; `std::source_location::current()` (C++20) gives file/line/function without macros.
- `static_assert` for compile-time checks; `std::stacktrace` (C++23) where available.

## Examples

### Example 1: assert and a debug-only invariant check  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <cassert>
#include <iostream>
#include <vector>

class Battery {
public:
    explicit Battery(double capacityKwh) : cap_(capacityKwh) { assert(capacityKwh > 0 && "capacity must be positive"); }
    void charge(double kwh) {
        assert(kwh >= 0);
        soc_ = std::min(cap_, soc_ + kwh);
        checkInvariant();
    }
    double discharge(double kwh) {
        double given = std::min(kwh, soc_);
        soc_ -= given;
        checkInvariant();
        return given;
    }
    double soc() const { return soc_; }
private:
    void checkInvariant() const { assert(soc_ >= 0 && soc_ <= cap_); }   // removed entirely with -DNDEBUG
    double cap_, soc_ = 0;
};

int main() {
    Battery b(10);
    b.charge(7.5);
    std::cout << "gave " << b.discharge(3) << " kWh, soc " << b.soc() << '\n';
    std::cout << "gave " << b.discharge(9) << " kWh (asked 9), soc " << b.soc() << '\n';
    // b.charge(-1);   would stop the program: Assertion `kwh >= 0' failed, with file and line
    std::cout << "all assertions held\n";
}
```

### Example 2: Logging with std::source_location (no macros needed)  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <iostream>
#include <source_location>
#include <string_view>

enum class Level { Debug, Info, Error };

void log(Level lvl, std::string_view msg, std::source_location where = std::source_location::current()) {
    static constexpr const char* names[] = {"DEBUG", "INFO ", "ERROR"};
    std::string_view file = where.file_name();
    if (auto slash = file.find_last_of("/\\"); slash != std::string_view::npos) file.remove_prefix(slash + 1);
    std::cout << '[' << names[static_cast<int>(lvl)] << "] " << file << ':' << where.line() << " in " << where.function_name() << ": " << msg << '\n';
}

double computeLoss(double amps) {
    log(Level::Debug, "computing loss");
    if (amps < 0) { log(Level::Error, "negative current"); return 0; }
    return amps * amps * 0.4;
}

int main() {
    log(Level::Info, "start");
    computeLoss(10);
    computeLoss(-1);
}
```

### Example 3: A buggy program to practise with gdb (and its fixed version)  ([`example_3.cpp`](example_3.cpp))

```cpp
// Practise: g++ -g -O0 example_3.cpp -o bug && gdb ./bug
//   (gdb) break averageOfPositive
//   (gdb) run
//   (gdb) next   (repeat)   print i   print sum   print count
//   (gdb) watch count
// The bug: the loop ran to i <= size(), reading one element past the end (ASan reports it at once).
// The version below is the fixed one; change '<' back to '<=' to see the bug.
#include <iostream>
#include <vector>

double averageOfPositive(const std::vector<double>& v) {
    double sum = 0;
    int count = 0;
    for (std::size_t i = 0; i < v.size(); ++i) {
        if (v[i] > 0) { sum += v[i]; ++count; }
    }
    return count ? sum / count : 0;
}

int main() {
    std::vector<double> readings{12.5, -1, 14.0, 0, 13.5};
    std::cout << "average of positive readings: " << averageOfPositive(readings) << '\n';
}
```

## Practice

1. Set a conditional breakpoint in a loop that stops when `i == 500`.
2. Use `backtrace` to find where a recursive function crashes.
3. Add `source_location`-based logging to an earlier project.
4. Write three `assert`s that document the assumptions of a function.

---

[⬅ Day 105](../Day-105-Build-Systems-Make-and-CMake-for-a-Multi-Folder-Project/README.md) · [🏠 Home](../README.md) · [Day 107 ➡](../Day-107-Unit-Testing-in-C/README.md)
