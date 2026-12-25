# Day 055 · Move Semantics: rvalue References, std::move and the Rules of Five and Zero

_Object-Oriented Programming_

## Why move?
Copying a vector of a million elements is expensive; when the source is about to die (a temporary) we can **steal** its buffer instead.

## rvalue references
`T&&` binds to temporaries (rvalues). Move operations:
```cpp
T(T&& other) noexcept;              // move constructor
T& operator=(T&& other) noexcept;   // move assignment
```
Leave the source in a **valid but unspecified** state (usually empty).

## std::move
`std::move(x)` is just a cast to `T&&`: "I won't use x's value any more". After moving, only assign to or destroy `x`.

## noexcept matters
`std::vector` moves elements during reallocation only if the move constructor is `noexcept`; otherwise it copies (for the strong guarantee).

## Rules
- **Rule of five**: destructor, copy ctor, copy assignment, move ctor, move assignment — declare all or none.
- **Rule of zero** (best): use members that manage themselves (`std::vector`, `std::string`, `std::unique_ptr`) and write none of the five.

## Examples

### Example 1: Writing move operations and watching them happen  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

class Samples {
public:
    explicit Samples(std::size_t n) : n_(n), data_(new double[n]{}) { std::cout << "  allocate " << n << '\n'; }
    ~Samples() { delete[] data_; }
    Samples(const Samples& o) : n_(o.n_), data_(new double[o.n_]) { std::copy(o.data_, o.data_ + n_, data_); std::cout << "  COPY " << n_ << '\n'; }
    Samples(Samples&& o) noexcept : n_(std::exchange(o.n_, 0)), data_(std::exchange(o.data_, nullptr)) { std::cout << "  move\n"; }
    Samples& operator=(Samples o) noexcept { std::swap(n_, o.n_); std::swap(data_, o.data_); return *this; }   // handles copy and move
    std::size_t size() const { return n_; }
private:
    std::size_t n_;
    double* data_;
};

Samples capture() { Samples s(1'000'000); return s; }      // NRVO or move, never a copy

int main() {
    std::cout << "return from a function:\n";
    Samples a = capture();
    std::cout << "std::move into a new object:\n";
    Samples b = std::move(a);
    std::cout << "a is now empty: size " << a.size() << ", b size " << b.size() << '\n';
    std::cout << "vector growth with a noexcept move constructor:\n";
    std::vector<Samples> v;
    v.emplace_back(10);
    v.emplace_back(20);                                  // reallocation moves the first element
}
```

### Example 2: The rule of zero: let members do the work  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <iostream>
#include <memory>
#include <string>
#include <vector>

class Feeder {                                      // no destructor, no copy/move code: all generated correctly
public:
    Feeder(std::string name, std::vector<double> loads) : name_(std::move(name)), loads_(std::move(loads)) {}
    double total() const { double s = 0; for (double l : loads_) s += l; return s; }
    const std::string& name() const { return name_; }
private:
    std::string name_;
    std::vector<double> loads_;
};

class Substation {                                  // unique_ptr member: movable, not copyable - automatically
public:
    explicit Substation(std::string n) : name_(std::move(n)) {}
    void add(Feeder f) { feeders_.push_back(std::make_unique<Feeder>(std::move(f))); }
    double total() const { double s = 0; for (const auto& f : feeders_) s += f->total(); return s; }
private:
    std::string name_;
    std::vector<std::unique_ptr<Feeder>> feeders_;
};

int main() {
    Feeder f1("F1", {120, 80, 45});
    Feeder copy = f1;                               // generated copy
    Feeder moved = std::move(copy);                 // generated move
    std::cout << moved.name() << " total " << moved.total() << ", moved-from name is now \"" << copy.name() << "\" (valid but unspecified)\n";
    Substation s("Panipat-220");
    s.add(f1);
    s.add(Feeder("F2", {60, 60}));
    Substation s2 = std::move(s);                   // movable
    // Substation s3 = s2;                          error: copy deleted because of unique_ptr
    std::cout << "substation total " << s2.total() << " kW\n";
}
```

### Example 3: Moving strings and vectors: measuring the difference  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <chrono>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

int main() {
    std::vector<std::string> big(200'000, std::string(50, 'x'));
    auto t0 = std::chrono::steady_clock::now();
    std::vector<std::string> copied = big;                 // copies 200,000 strings
    auto t1 = std::chrono::steady_clock::now();
    std::vector<std::string> moved = std::move(big);       // steals three pointers
    auto t2 = std::chrono::steady_clock::now();
    std::cout << "copy and move give the same data: " << std::boolalpha << (copied == moved) << '\n';
    std::cout << "move faster than copy: " << ((t2 - t1) < (t1 - t0)) << ", source size after move: " << big.size() << '\n';
    std::string name = "a long name that does not fit in the small string buffer";
    std::vector<std::string> names;
    names.push_back(name);                                  // copy: we still need name
    names.push_back(std::move(name));                       // move: we don't
    std::cout << names.size() << " names; moved-from string is empty: " << name.empty() << '\n';
}
```

## Practice

1. Add a move constructor to your `String` class and show it is used for temporaries.
2. Remove `noexcept` from a move constructor and observe vector reallocation copying.
3. Refactor a class to follow the rule of zero.
4. What may you still do with an object after `std::move`?

---

[⬅ Day 054](../Day-054-Copy-Semantics-Copy-Constructor-Copy-Assignment-and-the-Rule-of-Three/README.md) · [🏠 Home](../README.md) · [Day 056 ➡](../Day-056-Inheritance-Base-and-Derived-Classes/README.md)
