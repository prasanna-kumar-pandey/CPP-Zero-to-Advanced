# Day 064 · Class Templates, CTAD and Member Templates

_Templates and Generic Programming_

## Class templates
```cpp
template <typename T>
class Stack {
public:
    void push(const T& x) { data_.push_back(x); }
    T pop();
private:
    std::vector<T> data_;
};
Stack<int> s;
```
- Member functions defined outside: `template <typename T> T Stack<T>::pop() { ... }`.
- **CTAD** (class template argument deduction, C++17): `std::pair p{1, 2.5};`, `std::vector v{1, 2, 3};` — the compiler deduces the template arguments from the constructor.
- **Member templates**: a member function with its own template parameters.
- **Default template arguments**: `template <typename T, typename Container = std::vector<T>>`.
- Type aliases: `template <typename T> using Grid = std::vector<std::vector<T>>;`.

## Examples

### Example 1: A generic Stack class template  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

template <typename T>
class Stack {
public:
    void push(const T& x) { data_.push_back(x); }
    T pop();
    const T& top() const { if (data_.empty()) throw std::out_of_range("empty stack"); return data_.back(); }
    bool empty() const { return data_.empty(); }
    std::size_t size() const { return data_.size(); }
private:
    std::vector<T> data_;
};

template <typename T>
T Stack<T>::pop() {                                   // defined outside the class
    if (data_.empty()) throw std::out_of_range("pop on empty stack");
    T x = data_.back();
    data_.pop_back();
    return x;
}

int main() {
    Stack<int> nums;
    for (int i = 1; i <= 5; ++i) nums.push(i * i);
    while (!nums.empty()) std::cout << nums.pop() << ' ';
    std::cout << '\n';
    Stack<std::string> history;
    history.push("home"); history.push("courses"); history.push("c++");
    std::cout << "back from " << history.pop() << " to " << history.top() << '\n';
    try { Stack<double>{}.pop(); } catch (const std::out_of_range& e) { std::cout << "error: " << e.what() << '\n'; }
}
```

### Example 2: A Pair-like template with CTAD, a member template and an alias template  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <iostream>
#include <string>
#include <vector>

template <typename K, typename V>
struct Entry {
    K key;
    V value;
    Entry(K k, V v) : key(std::move(k)), value(std::move(v)) {}
    template <typename F>
    auto mapValue(F f) const { return Entry<K, decltype(f(value))>(key, f(value)); }    // member template
};

template <typename T>
using Matrix = std::vector<std::vector<T>>;               // alias template

int main() {
    Entry e{std::string("EM-7"), 1520.5};                // CTAD: Entry<std::string, double>
    auto inMJ = e.mapValue([](double kwh) { return kwh * 3.6; });
    auto asText = e.mapValue([](double kwh) { return std::to_string(static_cast<int>(kwh)) + " kWh"; });
    std::cout << e.key << ": " << e.value << " kWh = " << inMJ.value << " MJ, \"" << asText.value << "\"\n";
    Matrix<int> m(2, std::vector<int>(3, 7));
    std::vector v{1.5, 2.5};                              // CTAD with standard containers
    std::cout << "matrix " << m.size() << "x" << m[0].size() << ", v holds " << v.size() << " doubles\n";
}
```

### Example 3: A fixed-capacity ring buffer for sensor samples  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <array>
#include <iostream>
#include <optional>

template <typename T, std::size_t N>
class RingBuffer {
public:
    void push(const T& x) {
        data_[head_] = x;
        head_ = (head_ + 1) % N;
        if (size_ < N) ++size_;
    }
    std::optional<T> oldest() const { return size_ ? std::optional<T>(data_[(head_ + N - size_) % N]) : std::nullopt; }
    T average() const {
        T s{};
        for (std::size_t i = 0; i < size_; ++i) s += data_[i];
        return size_ ? s / static_cast<T>(size_) : T{};
    }
    std::size_t size() const { return size_; }
    static constexpr std::size_t capacity() { return N; }
private:
    std::array<T, N> data_{};
    std::size_t head_ = 0, size_ = 0;
};

int main() {
    RingBuffer<double, 4> last4;                          // moving average of the last 4 samples
    for (double v : {230.0, 231.0, 232.0, 229.0, 240.0, 241.0}) {
        last4.push(v);
        std::cout << "push " << v << " -> size " << last4.size() << ", oldest " << *last4.oldest() << ", average " << last4.average() << '\n';
    }
    std::cout << "capacity " << RingBuffer<int, 16>::capacity() << '\n';
}
```

## Practice

1. Write a `Queue<T>` template using two stacks.
2. Write `template <typename T> class Matrix` with `operator()` and `operator+`.
3. Use CTAD with `std::pair`, `std::tuple` and your own class.
4. Add a `map` member template to the Stack that returns a `Stack<U>`.

---

[⬅ Day 063](../Day-063-Function-Templates-and-Argument-Deduction/README.md) · [🏠 Home](../README.md) · [Day 065 ➡](../Day-065-Template-Specialization-and-Non-Type-Template-Parameters/README.md)
