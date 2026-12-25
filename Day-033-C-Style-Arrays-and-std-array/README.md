# Day 033 · C-Style Arrays and std::array

_Arrays and Strings_

## C-style arrays
```cpp
int marks[5] = {72, 88, 95, 61, 79};
int zeros[10] = {};                 // all 0
double grid[3][4];                  // 2D
```
- Fixed size known at compile time; no bounds checking (out of range = **undefined behaviour**).
- An array **decays to a pointer** when passed to a function: the size is lost (`sizeof` inside the function gives the pointer size).
- Can't be copied or assigned with `=`. Size with `std::size(arr)` (C++17).

## std::array (`<array>`)
```cpp
std::array<int, 5> a{72, 88, 95, 61, 79};
a.size(); a.at(2); a.front(); a.back(); a.fill(0);
```
Same speed as a C array, but knows its size, can be copied/compared/returned, works with algorithms, has bounds-checked `.at()`. **Prefer `std::array` for fixed-size data and `std::vector` for everything else.**

## Examples

### Example 1: C arrays, decay to pointer and std::size  ([`example_1.cpp`](example_1.cpp))

```cpp
// WARNING EXPECTED: g++ warns that sizeof on an array parameter gives the pointer size, which is exactly the lesson here
#include <iostream>
#include <iterator>

double average(const int* data, std::size_t n) {          // the size must be passed separately
    double sum = 0;
    for (std::size_t i = 0; i < n; ++i) sum += data[i];
    return sum / static_cast<double>(n);
}

void showSize(const int arr[]) { std::cout << "inside function sizeof = " << sizeof(arr) << " (just a pointer)\n"; }

int main() {
    int marks[] = {72, 88, 95, 61, 79};
    std::cout << "sizeof(marks) = " << sizeof(marks) << ", elements = " << std::size(marks) << '\n';
    showSize(marks);
    std::cout << "average = " << average(marks, std::size(marks)) << '\n';
    int table[3][4] = {{1, 2, 3, 4}, {5, 6, 7, 8}, {9, 10, 11, 12}};
    int diag = 0;
    for (int i = 0; i < 3; ++i) diag += table[i][i];
    std::cout << "diagonal sum = " << diag << ", element [2][3] = " << table[2][3] << '\n';
    // marks[5] = 1;   out of bounds: undefined behaviour, the sanitizer would report it
}
```

### Example 2: std::array: a safer fixed-size array  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <algorithm>
#include <cmath>
#include <array>
#include <iostream>
#include <numeric>
#include <stdexcept>

std::array<double, 3> phaseCurrents() { return {12.5, 11.8, 13.4}; }    // arrays can be returned

int main() {
    auto i = phaseCurrents();
    std::cout << "size " << i.size() << ", front " << i.front() << ", back " << i.back() << '\n';
    double avg = std::accumulate(i.begin(), i.end(), 0.0) / i.size();
    double maxDev = 0;
    for (double x : i) maxDev = std::max(maxDev, std::abs(x - avg));
    std::cout << "current unbalance = " << 100 * maxDev / avg << " %\n";

    auto copy = i;                                       // copy with =
    copy.fill(0);
    std::cout << "copy filled with 0, original still " << i[0] << ", equal? " << (copy == i) << '\n';
    try {
        std::cout << i.at(3);
    } catch (const std::out_of_range& e) {
        std::cout << "at(3) throws out_of_range\n";
    }
    std::sort(i.begin(), i.end());
    std::cout << "sorted: " << i[0] << ' ' << i[1] << ' ' << i[2] << '\n';
}
```

### Example 3: Passing arrays to functions safely with std::span (C++20)  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <array>
#include <iostream>
#include <span>
#include <vector>

double total(std::span<const double> values) {           // accepts C arrays, std::array and std::vector
    double s = 0;
    for (double v : values) s += v;
    return s;
}

void scale(std::span<double> values, double k) { for (double& v : values) v *= k; }

int main() {
    double cArray[] = {1.5, 2.5, 3.0};
    std::array<double, 4> stdArray{10, 20, 30, 40};
    std::vector<double> vec{0.25, 0.75};
    std::cout << total(cArray) << ' ' << total(stdArray) << ' ' << total(vec) << '\n';
    scale(stdArray, 0.1);
    std::cout << "scaled std::array total " << total(stdArray) << '\n';
    std::span<double> firstTwo(stdArray.data(), 2);       // a view of part of an array
    std::cout << "first two: " << firstTwo[0] << ' ' << firstTwo[1] << ", subspan total " << total(std::span(stdArray).subspan(2)) << '\n';
}
```

## Practice

1. Store 7 daily temperatures in a `std::array` and print the hottest day.
2. Write a function taking `std::span<const int>` that returns the second largest value.
3. Show what `sizeof` gives for an array inside and outside a function.
4. Reverse a `std::array<int, 6>` in place.

---

[⬅ Day 032](../Day-032-Header-Files-and-Multi-File-Programs/README.md) · [🏠 Home](../README.md) · [Day 034 ➡](../Day-034-std-vector-in-Depth/README.md)
