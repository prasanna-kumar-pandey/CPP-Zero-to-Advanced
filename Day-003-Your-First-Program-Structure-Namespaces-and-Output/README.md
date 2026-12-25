# Day 003 · Your First Program: Structure, Namespaces and Output

_Introduction_

## Anatomy
```cpp
#include <iostream>        // preprocessor: paste the declarations of the iostream library

int main() {               // execution starts here; returns an int to the operating system
    std::cout << "Hi\n";   // std = the standard library namespace; << sends data to the stream
    return 0;              // 0 = success (optional in main)
}
```
- Statements end with `;`. Blocks are `{ }`. C++ is **case-sensitive**.
- `std::cout` writes to the console, `std::cerr` to the error stream, `std::cin` reads.
- `'\n'` vs `std::endl`: both end the line, `endl` also **flushes** the buffer (slower in loops).

## Namespaces
A namespace groups names to avoid clashes: `std::vector`, `std::sort`.
- `using std::cout;` — bring one name in.
- `using namespace std;` — bring everything in. Fine in tiny programs; **never in header files** (pollutes every file that includes it).
- You can write your own: `namespace grid { double nominalVoltage = 230; }` → `grid::nominalVoltage`.

## Comments
`// one line` and `/* several lines */`.

## Examples

### Example 1: Output with cout, cerr and escape sequences  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <iostream>

int main() {
    std::cout << "Line 1\n" << "Line 2" << std::endl;
    std::cout << "Tab\tseparated\tcolumns\n";
    std::cout << "Quotes: \"C++\" and backslash: \\ and a single quote: \'\n";
    std::cout << "Numbers chain too: " << 42 << ' ' << 3.14 << ' ' << true << ' ' << 'Z' << '\n';
    std::cout << std::boolalpha << "boolalpha prints " << true << '\n';
    std::cerr << "This goes to the error stream (stderr)\n";
    std::cout << R"(Raw string: C:\new\table "no escapes needed")" << '\n';
}
```

### Example 2: Writing your own namespaces  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <iostream>

namespace grid {
    const double nominalVoltage = 230.0;
    const double frequency = 50.0;
    double power(double volts, double amps) { return volts * amps; }
}

namespace grid::us {                       // nested namespace (C++17)
    const double nominalVoltage = 120.0;
    const double frequency = 60.0;
}

int main() {
    std::cout << "India: " << grid::nominalVoltage << " V, " << grid::frequency << " Hz\n";
    std::cout << "USA  : " << grid::us::nominalVoltage << " V, " << grid::us::frequency << " Hz\n";
    std::cout << "power at 10 A: " << grid::power(grid::nominalVoltage, 10) << " W\n";

    using grid::power;                     // bring one name into scope
    std::cout << "using-declaration: " << power(120, 10) << " W\n";
    namespace g = grid::us;                // namespace alias
    std::cout << "alias: " << g::frequency << " Hz\n";
}
```

### Example 3: using namespace std and the name-clash problem  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <iostream>
#include <algorithm>

namespace stats {
    int count(int a, int b) { return a + b; }     // same name as std::count
}

int main() {
    using namespace std;                          // ok in a small .cpp file, never in a header
    int data[] = {1, 2, 2, 3, 2};
    cout << "std::count of 2s: " << count(begin(data), end(data), 2) << '\n';
    cout << "stats::count(3, 4): " << stats::count(3, 4) << '\n';  // qualified name avoids confusion
    cout << "max(4, 9) = " << max(4, 9) << '\n';
}
```

## Practice

1. Print a box made of `*` around your name.
2. Create a namespace `units` with conversion functions km→miles and kg→pounds.
3. Why is `using namespace std;` dangerous in header files?
4. Measure (roughly) the difference between `std::endl` and `'\n'` when printing 100,000 lines.

---

[⬅ Day 002](../Day-002-Setting-Up-Compiler-Editor-Build-Commands-and-CMake/README.md) · [🏠 Home](../README.md) · [Day 004 ➡](../Day-004-How-C-Becomes-a-Program-Preprocessor-Compiler-and-Linker/README.md)
