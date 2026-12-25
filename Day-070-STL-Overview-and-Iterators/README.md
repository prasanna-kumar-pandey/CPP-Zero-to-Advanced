# Day 070 · STL Overview and Iterators

_The Standard Template Library_

## Containers + iterators + algorithms
Algorithms (`std::sort`, `std::find`) don't know about containers; they work on **iterator ranges** `[first, last)`. Iterators generalise pointers.

| Category | Can | Containers |
|----------|-----|------------|
| input / output | read / write once, `++` | streams |
| forward | multi-pass `++` | `forward_list`, unordered containers |
| bidirectional | `++ --` | `list`, `set`, `map` |
| random access | `+ - [] <` | `vector`, `deque`, `array` |
| contiguous (C++20) | random access + contiguous memory | `vector`, `array`, `string` |

## Useful helpers (`<iterator>`)
`std::begin/end`, `cbegin/cend` (const), `rbegin/rend` (reverse), `std::next`, `std::prev`, `std::advance`, `std::distance`, `std::back_inserter`, `std::inserter`, `std::istream_iterator`, `std::ostream_iterator`.

## Examples

### Example 1: Iterators: begin/end, reverse, next/prev and distance  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <iostream>
#include <iterator>
#include <list>
#include <vector>

int main() {
    std::vector<int> v{10, 20, 30, 40, 50};
    for (auto it = v.begin(); it != v.end(); ++it) std::cout << *it << ' ';
    std::cout << "| reverse: ";
    for (auto it = v.rbegin(); it != v.rend(); ++it) std::cout << *it << ' ';
    auto third = std::next(v.begin(), 2);
    std::cout << "\nthird " << *third << ", before it " << *std::prev(third) << ", distance to end " << std::distance(third, v.end()) << '\n';
    std::cout << "random access: v.begin()[4] = " << v.begin()[4] << ", end - begin = " << v.end() - v.begin() << '\n';

    std::list<int> l{1, 2, 3, 4};
    auto li = l.begin();
    std::advance(li, 2);                         // list iterators can only step one by one (bidirectional)
    std::cout << "list element 2: " << *li << '\n';
    for (auto it = v.cbegin(); it != v.cend(); ++it) { /* *it = 0; would not compile: const_iterator */ }
}
```

### Example 2: Inserters and stream iterators  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <algorithm>
#include <iostream>
#include <iterator>
#include <set>
#include <sstream>
#include <vector>

int main() {
    std::istringstream in("230 231 229 255 230 262 228");
    std::vector<int> readings{std::istream_iterator<int>(in), std::istream_iterator<int>()};   // read all ints
    std::vector<int> high;
    std::copy_if(readings.begin(), readings.end(), std::back_inserter(high), [](int v) { return v > 250; });
    std::set<int> unique;
    std::copy(readings.begin(), readings.end(), std::inserter(unique, unique.end()));
    std::cout << "all: ";
    std::copy(readings.begin(), readings.end(), std::ostream_iterator<int>(std::cout, " "));
    std::cout << "\nhigh: ";
    std::copy(high.begin(), high.end(), std::ostream_iterator<int>(std::cout, " "));
    std::cout << "\nunique sorted: ";
    std::copy(unique.begin(), unique.end(), std::ostream_iterator<int>(std::cout, " "));
    std::cout << '\n';
}
```

### Example 3: Writing your own iterator for a custom container  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <algorithm>
#include <iostream>
#include <iterator>
#include <numeric>

class Range {                                            // numbers from first to last with a step, like Python's range
public:
    Range(int first, int last, int step = 1) : first_(first), last_(last), step_(step) {}
    class iterator {
    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = int;
        using difference_type = std::ptrdiff_t;
        using pointer = const int*;
        using reference = int;
        iterator() = default;
        iterator(int v, int step) : v_(v), step_(step) {}
        int operator*() const { return v_; }
        iterator& operator++() { v_ += step_; return *this; }
        iterator operator++(int) { auto t = *this; ++*this; return t; }
        bool operator==(const iterator& o) const { return v_ >= o.v_; }    // "past the end" check
    private:
        int v_ = 0, step_ = 1;
    };
    iterator begin() const { return {first_, step_}; }
    iterator end() const { return {last_, step_}; }
private:
    int first_, last_, step_;
};

int main() {
    for (int x : Range(0, 30, 5)) std::cout << x << ' ';
    Range r(1, 11);
    std::cout << "\nsum 1..10 = " << std::accumulate(r.begin(), r.end(), 0) << ", count of evens = " << std::count_if(r.begin(), r.end(), [](int x) { return x % 2 == 0; }) << '\n';
}
```

## Practice

1. Print a vector backwards using reverse iterators.
2. Read words from a string with `std::istream_iterator<std::string>` into a set.
3. Use `std::back_inserter` with `std::transform` to square a vector into another.
4. Which iterator category does `std::sort` need, and why can't it sort a `std::list`?

---

[⬅ Day 069](../Day-069-CRTP-Static-Polymorphism-and-Policy-Based-Design/README.md) · [🏠 Home](../README.md) · [Day 071 ➡](../Day-071-Sequence-Containers-vector-deque-list-forward-list-and-array/README.md)
