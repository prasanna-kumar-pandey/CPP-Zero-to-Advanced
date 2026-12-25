# Day 016 · Math Functions and Random Numbers

_Basics_

## `<cmath>`
`std::sqrt`, `pow`, `cbrt`, `hypot`, `exp`, `log` (natural), `log10`, `log2`, `sin`, `cos`, `tan` (radians), `asin`, `atan2`, `abs`/`fabs`, `ceil`, `floor`, `round`, `trunc`, `fmod`, `isnan`, `isinf`. Constants in `<numbers>`: `std::numbers::pi`, `e`, `sqrt2`, `ln2`.

## `<numeric>` and `<algorithm>` helpers
`std::gcd`, `std::lcm`, `std::midpoint`, `std::clamp(x, lo, hi)`, `std::min`, `std::max`, `std::lerp` (C++20, in `<cmath>`).

## Random numbers (`<random>`) — not `rand()`
```cpp
std::mt19937 gen(42);                          // engine with a seed (std::random_device{}() for a random seed)
std::uniform_int_distribution<int> dice(1, 6);
std::normal_distribution<double> noise(230.0, 2.5);
int roll = dice(gen);
```
A fixed seed gives a **repeatable** sequence — great for testing and simulations.

## Examples

### Example 1: The cmath library in action  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <algorithm>
#include <cmath>
#include <format>
#include <iostream>
#include <numbers>
#include <numeric>

int main() {
    using std::numbers::pi;
    std::cout << std::format("sqrt(2)={:.4f} cbrt(27)={} pow(2,10)={} hypot(3,4)={}\n", std::sqrt(2.0), std::cbrt(27.0), std::pow(2, 10), std::hypot(3, 4));
    std::cout << std::format("exp(1)={:.4f} log(e)={} log10(1000)={} log2(1024)={}\n", std::exp(1.0), std::log(std::numbers::e), std::log10(1000.0), std::log2(1024.0));
    std::cout << std::format("sin(30 deg)={:.3f} cos(60 deg)={:.3f} atan2(1,1)={:.4f} rad\n", std::sin(pi / 6), std::cos(pi / 3), std::atan2(1, 1));
    std::cout << std::format("ceil(2.1)={} floor(2.9)={} round(2.5)={} round(-2.5)={} trunc(-2.7)={}\n", std::ceil(2.1), std::floor(2.9), std::round(2.5), std::round(-2.5), std::trunc(-2.7));
    std::cout << std::format("gcd(84,36)={} lcm(4,6)={} clamp(275,180,260)={} lerp(0,10,0.25)={}\n", std::gcd(84, 36), std::lcm(4, 6), std::clamp(275, 180, 260), std::lerp(0.0, 10.0, 0.25));
    std::cout << std::format("isnan(sqrt(-1))={}\n", std::isnan(std::sqrt(-1.0)));
}
```

### Example 2: Engineering formulas: AC power, resonance and the quadratic equation  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <cmath>
#include <format>
#include <iostream>
#include <numbers>

int main() {
    double v = 230, i = 15, pf = 0.85;
    double s = v * i, p = s * pf, q = s * std::sin(std::acos(pf));
    std::cout << std::format("S = {:.0f} VA, P = {:.0f} W, Q = {:.0f} VAR, angle = {:.2f} deg\n", s, p, q, std::acos(pf) * 180 / std::numbers::pi);

    double L = 10e-3, C = 100e-6;
    double f0 = 1 / (2 * std::numbers::pi * std::sqrt(L * C));
    std::cout << std::format("resonant frequency of L=10 mH, C=100 uF: {:.2f} Hz\n", f0);

    double a = 2, b = -7, c = 3, disc = b * b - 4 * a * c;
    if (disc >= 0) std::cout << std::format("roots of 2x^2 - 7x + 3: {} and {}\n", (-b + std::sqrt(disc)) / (2 * a), (-b - std::sqrt(disc)) / (2 * a));
}
```

### Example 3: Random numbers with <random>  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <format>
#include <iostream>
#include <random>

int main() {
    std::mt19937 gen(2026);                                  // fixed seed: same output every run
    std::uniform_int_distribution<int> dice(1, 6);
    std::uniform_real_distribution<double> unit(0.0, 1.0);
    std::normal_distribution<double> voltage(230.0, 2.5);
    std::bernoulli_distribution faulty(0.05);

    int counts[7] = {};
    for (int k = 0; k < 60'000; ++k) ++counts[dice(gen)];
    for (int face = 1; face <= 6; ++face) std::cout << std::format("face {}: {}\n", face, counts[face]);

    double sum = 0;
    int faults = 0;
    for (int k = 0; k < 10'000; ++k) { sum += voltage(gen); faults += faulty(gen); }
    std::cout << std::format("mean voltage {:.2f} V, faulty meters {} of 10000 (about 5%)\n", sum / 10'000, faults);

    int inside = 0;                                          // Monte Carlo estimate of pi
    for (int k = 0; k < 200'000; ++k) { double x = unit(gen), y = unit(gen); inside += x * x + y * y <= 1; }
    std::cout << std::format("pi is about {:.4f}\n", 4.0 * inside / 200'000);
}
```

## Practice

1. Compute compound interest with `std::pow`.
2. Find the distance between two GPS points (haversine formula).
3. Simulate tossing a coin 1000 times and count heads.
4. Generate a random 6-digit OTP with `std::uniform_int_distribution`.

---

[⬅ Day 015](../Day-015-Formatted-Output-iomanip-and-std-format/README.md) · [🏠 Home](../README.md) · [Day 017 ➡](../Day-017-Practice-Day-Small-Programs-with-the-Basics/README.md)
