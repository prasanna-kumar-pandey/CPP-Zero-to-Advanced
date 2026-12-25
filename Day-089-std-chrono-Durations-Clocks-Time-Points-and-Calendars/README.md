# Day 089 · std::chrono: Durations, Clocks, Time Points and Calendars

_Modern C++ Features_

- **Durations**: `std::chrono::seconds`, `milliseconds`, `minutes`, `hours`, `duration<double>`; literals `using namespace std::chrono_literals;` → `5s`, `250ms`, `2h`.
- `duration_cast<minutes>(d)` converts with truncation; implicit conversion only when no precision is lost.
- **Clocks**: `steady_clock` (never goes back — use for measuring), `system_clock` (wall clock), `high_resolution_clock`.
- **Time points**: `clock::now()`, subtract two → duration.
- **Calendar** (C++20): `year_month_day`, `weekday`, `2026y / November / 29d`, `sys_days`, date arithmetic.
- `std::this_thread::sleep_for(100ms)`.

## Examples

### Example 1: Durations, literals and duration_cast  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <chrono>
#include <iostream>

int main() {
    using namespace std::chrono;
    using namespace std::chrono_literals;
    auto shift = 8h + 30min;
    auto breakTime = 45min;
    auto work = shift - breakTime;
    std::cout << "work: " << duration_cast<minutes>(work).count() << " min = " << duration<double, std::ratio<3600>>(work).count() << " h\n";
    seconds s = 2h;                                            // fine: hours -> seconds loses nothing
    // hours h = 90min;                                        // error: would lose precision
    auto h = duration_cast<hours>(90min);                      // explicit, truncates
    std::cout << s.count() << " s, 90 min cast to hours = " << h.count() << " h\n";
    auto energy = 3.5 * 1h;                                    // duration<double, hours-ish>
    std::cout << "a 2 kW heater for " << duration<double, std::ratio<3600>>(energy).count() << " h uses " << 2.0 * duration<double, std::ratio<3600>>(energy).count() << " kWh\n";
    std::cout << "1 day has " << duration_cast<seconds>(days(1)).count() << " seconds\n";
}
```

### Example 2: Measuring elapsed time with steady_clock  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <chrono>
#include <iostream>
#include <thread>
#include <vector>

int main() {
    using namespace std::chrono;
    auto start = steady_clock::now();
    std::this_thread::sleep_for(milliseconds(120));
    auto slept = duration_cast<milliseconds>(steady_clock::now() - start);
    std::cout << "slept at least 120 ms: " << std::boolalpha << (slept >= milliseconds(120)) << '\n';
    auto t0 = steady_clock::now();
    std::vector<long long> v;
    for (int i = 0; i < 1'000'000; ++i) v.push_back(static_cast<long long>(i) * i);
    auto took = duration<double, std::milli>(steady_clock::now() - t0);
    std::cout << "filled " << v.size() << " elements, took a positive time: " << (took.count() > 0) << '\n';
}
```

### Example 3: C++20 calendar dates: days between dates, weekdays and due dates  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <chrono>
#include <iostream>

int main() {
    using namespace std::chrono;
    year_month_day billDate = 2026y / November / 29d;
    year_month_day examDate = 2027y / January / 13d;
    auto gap = sys_days(examDate) - sys_days(billDate);
    std::cout << "days until the exam: " << gap.count() << '\n';
    weekday wd{sys_days(billDate)};
    std::cout << "29 Nov 2026 weekday index (0 = Sunday): " << wd.c_encoding() << '\n';
    year_month_day due = sys_days(billDate) + days(15);
    std::cout << "bill due on " << static_cast<int>(due.year()) << '-' << static_cast<unsigned>(due.month()) << '-' << static_cast<unsigned>(due.day()) << '\n';
    std::cout << std::boolalpha << "2028 is a leap year: " << year(2028).is_leap() << ", Feb 2027 last day: " << static_cast<unsigned>((2027y / February / last).day()) << '\n';
    auto nextMonth = billDate.year() / (billDate.month() + months(1)) / billDate.day();
    std::cout << "one month later: " << static_cast<unsigned>(nextMonth.month()) << '/' << static_cast<unsigned>(nextMonth.day()) << " valid " << nextMonth.ok() << '\n';
}
```

## Practice

1. Write a stopwatch class with start, stop and elapsed in milliseconds.
2. Compute your age in days using `year_month_day`.
3. Print the weekday of the 1st of every month in 2027.
4. Why use `steady_clock` instead of `system_clock` for timing?

---

[⬅ Day 088](../Day-088-The-std-filesystem-Library/README.md) · [🏠 Home](../README.md) · [Day 090 ➡](../Day-090-The-random-Library/README.md)
