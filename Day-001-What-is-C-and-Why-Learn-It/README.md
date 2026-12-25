# Day 001 · What is C++ and Why Learn It

_Introduction_

## C++ in one paragraph
C++ was created by **Bjarne Stroustrup** at Bell Labs (1979, first called "C with Classes", renamed C++ in 1983). It is a **compiled, statically typed, multi-paradigm** language: procedural like C, object-oriented, generic (templates) and functional (lambdas). It gives you **high-level abstractions with zero overhead** and full control over memory and hardware.

## Standards
| Standard | Highlights |
|----------|-----------|
| C++98/03 | the STL, templates, exceptions |
| **C++11** | the "modern C++" revolution: `auto`, lambdas, move semantics, smart pointers, threads, range-for |
| C++14 / C++17 | generic lambdas, `make_unique`; `optional`, `variant`, `string_view`, structured bindings, filesystem |
| **C++20** | concepts, ranges, coroutines, modules, `<=>`, `std::format`, `span`, `jthread` |
| C++23 | `std::expected`, `std::print`, more ranges |

This course uses **C++20** (a few C++23 features are marked).

## Where C++ is used
Game engines (Unreal), browsers (Chrome, Firefox), databases (MySQL, MongoDB), operating systems, compilers (LLVM), finance (high-frequency trading), embedded and automotive software, robotics, **power-system simulators and protection relays**, machine-learning frameworks (the cores of TensorFlow and PyTorch), and competitive programming.

## C vs C++ vs Java vs Python
| | C | C++ | Java | Python |
|--|---|-----|------|--------|
| paradigm | procedural | multi-paradigm | OOP | multi-paradigm |
| runs as | native code | native code | bytecode on the JVM | interpreted |
| memory | manual | RAII + smart pointers | garbage collector | garbage collector |
| speed | fastest | fastest | fast | slower |

## Examples

### Example 1: The classic first program  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <iostream>

int main() {
    std::cout << "Hello, C++!\n";
    std::cout << "This program was compiled with a C++" << __cplusplus / 100 % 100 << " compiler (value " << __cplusplus << ")\n";
    return 0;
}
```

### Example 2: C++ is a better C: the same task in C style and C++ style  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <algorithm>
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

int main() {
    // C style: fixed-size array, printf, manual loop
    int marksC[5] = {72, 88, 95, 61, 79};
    int best = marksC[0];
    for (int i = 1; i < 5; i++)
        if (marksC[i] > best) best = marksC[i];
    std::printf("C style   : best mark %d\n", best);

    // C++ style: vector, string, algorithms, range-for
    std::vector<int> marks{72, 88, 95, 61, 79};
    std::string name = "Prasanna";
    int bestCpp = *std::max_element(marks.begin(), marks.end());
    std::sort(marks.begin(), marks.end());
    std::cout << "C++ style : best mark " << bestCpp << ", sorted:";
    for (int m : marks) std::cout << ' ' << m;
    std::cout << "\n" << name << " has " << name.size() << " letters\n";
}
```

### Example 3: A taste of what modern C++ can do  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <format>
#include <iostream>
#include <map>
#include <memory>
#include <string>

struct Appliance {
    std::string name;
    double watts;
    double hoursPerDay;
    double monthlyKwh() const { return watts * hoursPerDay * 30 / 1000; }
};

int main() {
    std::map<std::string, std::unique_ptr<Appliance>> home;           // automatic memory management
    home["fan"] = std::make_unique<Appliance>(Appliance{"Ceiling fan", 75, 10});
    home["fridge"] = std::make_unique<Appliance>(Appliance{"Refrigerator", 150, 24});
    home["ac"] = std::make_unique<Appliance>(Appliance{"Air conditioner", 1500, 5});

    double total = 0;
    for (const auto& [key, a] : home) {                              // structured bindings (C++17)
        std::cout << std::format("{:<16} {:>7.1f} kWh/month\n", a->name, a->monthlyKwh());
        total += a->monthlyKwh();
    }
    auto bill = [](double units) { return units <= 100 ? units * 3 : 300 + (units - 100) * 6.5; };   // lambda
    std::cout << std::format("total {:.1f} kWh -> bill Rs {:.2f}\n", total, bill(total));
}
```

## Practice

1. Install a compiler and run the first program.
2. Find three programs you use daily that are written in C++.
3. Print your name, branch and college on three lines.
4. What does "zero-overhead abstraction" mean? Explain in your own words.

---

[🏠 Home](../README.md) · [Day 002 ➡](../Day-002-Setting-Up-Compiler-Editor-Build-Commands-and-CMake/README.md)
