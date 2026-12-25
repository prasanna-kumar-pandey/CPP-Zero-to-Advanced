# Day 090 · The random Library

_Modern C++ Features_

`rand()` is low quality and biased with `%`. Use `<random>`:
- **Engines**: `std::mt19937` (32-bit Mersenne Twister), `std::mt19937_64`, `std::minstd_rand`, `std::default_random_engine`.
- **Seeding**: `std::random_device{}()` for a non-deterministic seed; a fixed seed for reproducible results (simulations, tests).
- **Distributions**: `uniform_int_distribution`, `uniform_real_distribution`, `normal_distribution`, `bernoulli_distribution`, `poisson_distribution`, `exponential_distribution`, `discrete_distribution` (weighted choice).
- `std::shuffle(v.begin(), v.end(), gen)`, `std::sample`.
- Create the engine once and reuse it (not inside a loop).

## Examples

### Example 1: Engines, seeds and the common distributions  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <iomanip>
#include <iostream>
#include <random>

int main() {
    std::mt19937 gen(2026);                                       // fixed seed: same output every run
    std::uniform_int_distribution<int> dice(1, 6);
    std::uniform_real_distribution<double> unit(0.0, 1.0);
    std::normal_distribution<double> voltage(230.0, 3.0);
    std::bernoulli_distribution faulty(0.05);
    std::cout << "dice:";
    for (int i = 0; i < 10; ++i) std::cout << ' ' << dice(gen);
    std::cout << "\nuniform:";
    for (int i = 0; i < 4; ++i) std::cout << ' ' << std::fixed << std::setprecision(3) << unit(gen);
    std::cout << "\nvoltages:";
    for (int i = 0; i < 4; ++i) std::cout << ' ' << std::setprecision(1) << voltage(gen);
    int faults = 0;
    for (int i = 0; i < 10'000; ++i) faults += faulty(gen);
    std::cout << "\nfaulty units in 10000 (5% expected): " << faults << '\n';
    std::random_device rd;                                         // for real programs: a fresh seed each run
    std::mt19937 fresh(rd());
    std::cout << "a non-deterministic roll is between 1 and 6: " << std::boolalpha << (dice(fresh) >= 1) << '\n';
}
```

### Example 2: Checking a distribution with a histogram  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <iostream>
#include <map>
#include <random>
#include <string>

int main() {
    std::mt19937 gen(7);
    std::normal_distribution<double> load(50.0, 10.0);              // kW, mean 50, sd 10
    std::map<int, int> bins;
    for (int i = 0; i < 20'000; ++i) bins[static_cast<int>(load(gen)) / 10 * 10]++;
    for (const auto& [b, n] : bins) if (n > 100) std::cout << b << "-" << b + 9 << " kW | " << std::string(static_cast<std::size_t>(n / 150), '#') << ' ' << n << '\n';
    std::poisson_distribution<int> calls(3.0);                       // complaints per hour
    int zeroHours = 0;
    for (int i = 0; i < 10'000; ++i) zeroHours += calls(gen) == 0;
    std::cout << "hours with no complaints: " << zeroHours / 100.0 << "% (theory e^-3 = 4.98%)\n";
}
```

### Example 3: Weighted choice, shuffle and sample: a quiz generator  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <algorithm>
#include <iostream>
#include <iterator>
#include <random>
#include <string>
#include <vector>

int main() {
    std::mt19937 gen(11);
    std::vector<std::string> questions{"Ohm's law", "Kirchhoff", "Thevenin", "Norton", "Superposition", "Max power", "RLC resonance", "Three phase"};
    std::shuffle(questions.begin(), questions.end(), gen);
    std::cout << "shuffled order:";
    for (const auto& q : questions) std::cout << " [" << q << ']';
    std::vector<std::string> paper;
    std::sample(questions.begin(), questions.end(), std::back_inserter(paper), 3, gen);
    std::cout << "\n3 random questions:";
    for (const auto& q : paper) std::cout << " [" << q << ']';
    std::discrete_distribution<int> difficulty({60, 30, 10});        // easy 60%, medium 30%, hard 10%
    int count[3]{};
    for (int i = 0; i < 1000; ++i) ++count[difficulty(gen)];
    std::cout << "\neasy/medium/hard out of 1000: " << count[0] << '/' << count[1] << '/' << count[2] << '\n';
}
```

## Practice

1. Simulate 1 million dice rolls and print the frequency of each face.
2. Estimate pi with the Monte Carlo method.
3. Generate a random password from letters, digits and symbols.
4. Why should the engine not be created inside the loop?

---

[⬅ Day 089](../Day-089-std-chrono-Durations-Clocks-Time-Points-and-Calendars/README.md) · [🏠 Home](../README.md) · [Day 091 ➡](../Day-091-constexpr-consteval-constinit-and-Compile-Time-Programming/README.md)
