// Day 107 · Unit Testing in C++
// A tiny test harness with CHECK macros
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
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
