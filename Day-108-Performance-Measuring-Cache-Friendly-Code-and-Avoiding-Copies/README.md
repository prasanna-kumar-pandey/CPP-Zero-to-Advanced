# Day 108 · Performance: Measuring, Cache-Friendly Code and Avoiding Copies

_Advanced C++ and Tooling_

1. **Measure first** — `-O2`/`-O3`, `steady_clock` timers, profilers (`perf`, `gprof`, Visual Studio profiler), Google Benchmark.
2. **Algorithms beat micro-optimisations**: O(n log n) vs O(n²) matters more than anything else.
3. **Memory layout**: contiguous data (`vector`) is cache-friendly; linked structures cause cache misses. Iterate 2-D arrays row by row. Struct-of-arrays vs array-of-structs.
4. **Avoid copies**: pass by `const&`, return by value (RVO), `std::move`, `emplace_back`, `reserve`, `string_view`/`span`.
5. **Avoid allocations in hot loops**; reuse buffers.
6. `inline`, `constexpr`, branch-free code, `[[likely]]`; let the compiler vectorise simple loops.
7. Link-time optimisation `-flto`, `-march=native` for your own machine.

## Examples

### Example 1: Row-major vs column-major traversal (cache effects)  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <chrono>
#include <iostream>
#include <vector>

int main() {
    const std::size_t n = 2000;
    std::vector<double> grid(n * n, 1.0);                 // one contiguous block, row-major
    auto time = [](auto f) {
        auto t0 = std::chrono::steady_clock::now();
        double r = f();
        return std::pair{r, std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count()};
    };
    auto [s1, rowMs] = time([&] { double s = 0; for (std::size_t r = 0; r < n; ++r) for (std::size_t c = 0; c < n; ++c) s += grid[r * n + c]; return s; });
    auto [s2, colMs] = time([&] { double s = 0; for (std::size_t c = 0; c < n; ++c) for (std::size_t r = 0; r < n; ++r) s += grid[r * n + c]; return s; });
    std::cout << "same sum: " << std::boolalpha << (s1 == s2) << '\n';
    std::cout << "row by row is faster: " << (rowMs < colMs) << " (it walks memory in order, so the cache helps)\n";
}
```

### Example 2: Counting copies: pass by value vs const reference, reserve, emplace and move  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <iostream>
#include <string>
#include <utility>
#include <vector>

struct Tracked {
    std::string data;
    explicit Tracked(std::string d) : data(std::move(d)) {}
    Tracked(const Tracked& o) : data(o.data) { ++copies; }
    Tracked(Tracked&& o) noexcept : data(std::move(o.data)) { ++moves; }
    Tracked& operator=(const Tracked&) = default;
    Tracked& operator=(Tracked&&) = default;
    inline static int copies = 0, moves = 0;
    static void report(const char* what) { std::cout << what << ": " << copies << " copies, " << moves << " moves\n"; copies = moves = 0; }
};

std::size_t byValue(Tracked t) { return t.data.size(); }
std::size_t byRef(const Tracked& t) { return t.data.size(); }
Tracked make() { return Tracked("report"); }             // returned without a copy (RVO)

int main() {
    Tracked t("a long string that would be expensive to copy");
    for (int i = 0; i < 1000; ++i) byValue(t);
    Tracked::report("1000 calls by value");
    for (int i = 0; i < 1000; ++i) byRef(t);
    Tracked::report("1000 calls by const&");
    std::vector<Tracked> v1;
    for (int i = 0; i < 1000; ++i) v1.push_back(Tracked("x"));
    Tracked::report("push_back without reserve");
    std::vector<Tracked> v2;
    v2.reserve(1000);
    for (int i = 0; i < 1000; ++i) v2.emplace_back("x");
    Tracked::report("emplace_back with reserve");
    Tracked r = make();
    Tracked::report("returning a local object");
    (void)r;
}
```

### Example 3: Array of structs vs struct of arrays, and hoisting allocations out of loops  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <chrono>
#include <iostream>
#include <string>
#include <vector>

struct ParticleAoS { double x, y, z, vx, vy, vz, mass; int id; char tag[32]; };
struct ParticlesSoA { std::vector<double> x, vx; };

int main() {
    const std::size_t n = 1'000'000;
    std::vector<ParticleAoS> aos(n, ParticleAoS{0, 0, 0, 1, 0, 0, 1, 0, {}});
    ParticlesSoA soa{std::vector<double>(n, 0.0), std::vector<double>(n, 1.0)};
    auto t0 = std::chrono::steady_clock::now();
    for (auto& p : aos) p.x += p.vx * 0.01;              // loads the whole 96-byte struct for 2 doubles
    auto t1 = std::chrono::steady_clock::now();
    for (std::size_t i = 0; i < n; ++i) soa.x[i] += soa.vx[i] * 0.01;   // only the data that is needed
    auto t2 = std::chrono::steady_clock::now();
    std::cout << "sizeof(ParticleAoS) = " << sizeof(ParticleAoS) << " bytes\n";
    std::cout << "struct-of-arrays update faster: " << std::boolalpha << ((t2 - t1) < (t1 - t0)) << '\n';
    std::string line;                                    // reused buffer: allocated once, not 100000 times
    std::size_t total = 0;
    for (int i = 0; i < 100'000; ++i) {
        line.clear();
        line += "row ";
        line += std::to_string(i);
        total += line.size();
    }
    std::cout << "built 100000 lines with one buffer, total length " << total << '\n';
}
```

## Practice

1. Compare `std::map` and a sorted `std::vector` + binary search for 1 million lookups.
2. Measure a program at -O0, -O1, -O2 and -O3.
3. Remove all copies from a function that returns a large vector.
4. Profile one of your earlier projects with `perf` or the Visual Studio profiler.

---

[⬅ Day 107](../Day-107-Unit-Testing-in-C/README.md) · [🏠 Home](../README.md) · [Day 109 ➡](../Day-109-C-Idioms-pImpl-Type-Erasure-Scope-Guards-and-NVI/README.md)
