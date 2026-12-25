# Day 014 · Input with cin, getline and Input Validation

_Basics_

## Reading values
```cpp
int age; double cgpa;
std::cin >> age >> cgpa;                   // skips spaces/newlines between values
std::string fullName;
std::getline(std::cin, fullName);          // reads a whole line including spaces
```

## The classic trap
After `cin >> number`, the newline stays in the buffer; a following `getline` reads an empty line. Fix: `std::cin >> std::ws` (skip whitespace) or `std::cin.ignore(...)` before `getline`.

## Validation
If the input doesn't match the type, `cin` enters a **fail state**: test with `if (!(std::cin >> x))`, recover with `std::cin.clear()` and `std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n')`.

## Reading until the end
`while (std::cin >> x) { ... }` stops at end of input (Ctrl+D on Linux/macOS, Ctrl+Z then Enter on Windows) or bad input.

## Examples

### Example 1: Reading numbers and a full line  ([`example_1.cpp`](example_1.cpp))

```cpp
// Input: 23 8.7
// Input: Prasanna Kumar Pandey
#include <iostream>
#include <string>

int main() {
    int age;
    double cgpa;
    std::string name;
    std::cout << "age and CGPA: ";
    std::cin >> age >> cgpa;
    std::cout << "\nfull name: ";
    std::getline(std::cin >> std::ws, name);         // std::ws skips the leftover newline
    std::cout << "\nHello " << name << " (" << name.size() << " characters), age " << age << ", CGPA " << cgpa << '\n';
}
```

### Example 2: Robust input: retry until a valid number is typed  ([`example_2.cpp`](example_2.cpp))

```cpp
// Input: abc
// Input: -5
// Input: 230.5
#include <iostream>
#include <limits>

double readPositive(const char* prompt) {
    double x;
    while (true) {
        std::cout << prompt;
        if (std::cin >> x && x > 0) return x;
        if (!std::cin) {                                          // not a number at all
            if (std::cin.eof()) return 0;
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "\n  not a number, try again\n";
        } else {
            std::cout << "\n  must be positive, try again\n";
        }
    }
}

int main() {
    double v = readPositive("voltage: ");
    std::cout << "\naccepted " << v << " V\n";
}
```

### Example 3: Reading until the end of input and summarising  ([`example_3.cpp`](example_3.cpp))

```cpp
// Input: 12.5 7.25 30
// Input: 18 4.75
#include <iomanip>
#include <iostream>

int main() {
    double x, sum = 0, maxValue = 0;
    int count = 0;
    while (std::cin >> x) {                     // stops at end of input
        sum += x;
        maxValue = count == 0 || x > maxValue ? x : maxValue;
        ++count;
    }
    std::cout << "read " << count << " values, total " << sum << ", max " << maxValue;
    if (count > 0) std::cout << ", average " << std::fixed << std::setprecision(2) << sum / count;
    std::cout << '\n';
}
```

## Practice

1. Read a student's name (with spaces), roll number and three marks; print the average.
2. Show the getline trap: read a number then a line without `std::ws`.
3. Read integers until the user types 0 and print their sum.
4. Keep asking for a menu choice until it is between 1 and 4.

---

[⬅ Day 013](../Day-013-Assignment-Operators-Precedence-and-Evaluation-Order/README.md) · [🏠 Home](../README.md) · [Day 015 ➡](../Day-015-Formatted-Output-iomanip-and-std-format/README.md)
