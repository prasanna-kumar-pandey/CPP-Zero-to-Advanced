# Day 107 · Unit Testing in C++

_Advanced C++ and Tooling_

- **Unit tests** check small pieces (functions, classes) automatically; run them on every change.
- Frameworks: **GoogleTest**, **Catch2**, **doctest**, Boost.Test. They provide `TEST`, `EXPECT_EQ`, `ASSERT_TRUE`, fixtures and runners. With CMake: `enable_testing()`, `add_test`, `ctest`.
- Good tests: fast, independent, test one behaviour, cover edge cases (empty, zero, negative, huge, invalid).
- **TDD**: write a failing test, make it pass, refactor.
- Floating point: compare with a tolerance.
- Test exceptions: check that invalid input throws.
- Design for testing: pass dependencies (clock, file system, random generator) in instead of hard-coding them.

## Examples

### Example 1: A tiny test harness with CHECK macros  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <cmath>
#include <functional>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

struct TestCase { std::string name; std::function<void()> body; };
std::vector<TestCase>& registry() { static std::vector<TestCase> r; return r; }
int failures = 0;

#define CHECK(cond) do { if (!(cond)) { ++failures; std::cout << "    FAILED: " #cond " (line " << __LINE__ << ")\n"; } } while (0)
#define CHECK_NEAR(a, b, tol) CHECK(std::fabs((a) - (b)) <= (tol))
#define CHECK_THROWS(expr) do { bool thrown = false; try { expr; } catch (...) { thrown = true; } CHECK(thrown); } while (0)

double units(double kwh) { if (kwh < 0) throw std::invalid_argument("negative"); return kwh; }
double bill(double u) {                                        // slabs: 0-100 @ 3, 101-300 @ 5, above @ 8
    if (u < 0) throw std::invalid_argument("negative units");
    double b = std::min(u, 100.0) * 3;
    if (u > 100) b += (std::min(u, 300.0) - 100) * 5;
    if (u > 300) b += (u - 300) * 8;
    return b;
}

int main() {
    registry().push_back({"zero units cost nothing", [] { CHECK(bill(0) == 0); }});
    registry().push_back({"first slab", [] { CHECK_NEAR(bill(100), 300, 1e-9); }});
    registry().push_back({"second slab boundary", [] { CHECK_NEAR(bill(101), 305, 1e-9); CHECK_NEAR(bill(300), 1300, 1e-9); }});
    registry().push_back({"third slab", [] { CHECK_NEAR(bill(350), 1700, 1e-9); }});
    registry().push_back({"negative input throws", [] { CHECK_THROWS(bill(-5)); CHECK_THROWS(units(-1)); }});
    for (const auto& t : registry()) {
        int before = failures;
        t.body();
        std::cout << (failures == before ? "[ PASS ] " : "[ FAIL ] ") << t.name << '\n';
    }
    std::cout << registry().size() << " tests, " << failures << " failed checks\n";
    return failures == 0 ? 0 : 1;
}
```

### Example 2: Making code testable: injecting a clock and a random source  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <functional>
#include <iostream>
#include <random>
#include <string>

class StreetLight {
public:
    using Clock = std::function<int()>;                        // returns the hour 0..23
    explicit StreetLight(Clock clock) : clock_(std::move(clock)) {}
    bool shouldBeOn() const { int h = clock_(); return h >= 18 || h < 6; }
private:
    Clock clock_;
};

int rollFaultCode(std::mt19937& gen) { return std::uniform_int_distribution<int>(100, 199)(gen); }

int main() {
    int failures = 0;
    auto expect = [&](bool ok, const std::string& what) { std::cout << (ok ? "PASS " : "FAIL ") << what << '\n'; failures += !ok; };
    for (int h : {5, 6, 12, 17, 18, 23}) {
        StreetLight light([h] { return h; });                   // a fake clock: the test controls time
        expect(light.shouldBeOn() == (h >= 18 || h < 6), "hour " + std::to_string(h));
    }
    std::mt19937 a(123), b(123);                                // same seed: reproducible "random" behaviour
    expect(rollFaultCode(a) == rollFaultCode(b), "seeded generator gives repeatable results");
    std::cout << failures << " failures\n";
}
```

### Example 3: How a GoogleTest test file looks (reference, needs the library)  ([`example_3.cpp`](example_3.cpp))

```cpp
// NORUN
// This file shows the GoogleTest style. To build it, add GoogleTest with CMake:
//   include(FetchContent)
//   FetchContent_Declare(googletest URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip)
//   FetchContent_MakeAvailable(googletest)
//   add_executable(tests tests.cpp)
//   target_link_libraries(tests GTest::gtest_main)
//   include(GoogleTest)
//   gtest_discover_tests(tests)
// then: cmake --build build && ctest --test-dir build
//
// #include <gtest/gtest.h>
// double bill(double units);
//
// TEST(Bill, ZeroUnits)       { EXPECT_DOUBLE_EQ(bill(0), 0); }
// TEST(Bill, SlabBoundary)    { EXPECT_NEAR(bill(101), 305, 1e-9); }
// TEST(Bill, NegativeThrows)  { EXPECT_THROW(bill(-1), std::invalid_argument); }
//
// class MeterTest : public ::testing::Test {          // a fixture: shared set-up for several tests
// protected:
//     void SetUp() override { /* create objects */ }
// };
// TEST_F(MeterTest, StartsAtZero) { /* ... */ }
int main() {}
```

## Practice

1. Write tests for a `Stack<T>` class: push, pop, empty, and pop on empty throws.
2. Write a failing test first for a `isLeapYear` function, then implement it (TDD).
3. Add a test target to the CMake project from the build-systems day.
4. How would you test a function that reads the current time?

---

[⬅ Day 106](../Day-106-Debugging-gdb-assert-Logging-and-std-source-location/README.md) · [🏠 Home](../README.md) · [Day 108 ➡](../Day-108-Performance-Measuring-Cache-Friendly-Code-and-Avoiding-Copies/README.md)
