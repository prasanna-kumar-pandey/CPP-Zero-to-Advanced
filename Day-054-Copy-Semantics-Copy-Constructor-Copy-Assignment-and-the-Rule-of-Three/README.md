# Day 054 · Copy Semantics: Copy Constructor, Copy Assignment and the Rule of Three

_Object-Oriented Programming_

## Copying
```cpp
T(const T& other);              // copy constructor: T b = a;  T b(a);  pass/return by value
T& operator=(const T& other);   // copy assignment: b = a;
```
The compiler generates **memberwise** copies. For members that are raw owning pointers this is a **shallow copy**: two objects share one buffer → double delete.

## Rule of Three
If a class needs a user-written **destructor**, **copy constructor** or **copy assignment**, it almost certainly needs all three (deep copy).

## Copy-and-swap idiom
Implement assignment as: take the parameter by value (a copy), then `swap` with it — strong exception safety and self-assignment safety for free.

## Disabling copies
`T(const T&) = delete;` for unique resources (files, sockets, mutexes).

## Examples

### Example 1: The shallow-copy bug and a correct deep copy  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <algorithm>
#include <iostream>
#include <utility>

class Buffer {
public:
    explicit Buffer(std::size_t n) : size_(n), data_(new double[n]{}) {}
    ~Buffer() { delete[] data_; }
    Buffer(const Buffer& o) : size_(o.size_), data_(new double[o.size_]) {     // deep copy
        std::copy(o.data_, o.data_ + size_, data_);
        std::cout << "  deep copy of " << size_ << " values\n";
    }
    Buffer& operator=(Buffer o) {                    // copy-and-swap: o is already a copy
        swap(*this, o);
        return *this;
    }
    friend void swap(Buffer& a, Buffer& b) noexcept { std::swap(a.size_, b.size_); std::swap(a.data_, b.data_); }
    double& operator[](std::size_t i) { return data_[i]; }
    std::size_t size() const { return size_; }
private:
    std::size_t size_;
    double* data_;
};

int main() {
    Buffer a(4);
    a[0] = 230;
    Buffer b = a;          // copy constructor
    b[0] = 999;            // independent storage
    std::cout << "a[0] = " << a[0] << ", b[0] = " << b[0] << '\n';
    Buffer c(2);
    c = a;                 // copy assignment
    c = c;                 // self-assignment is safe with copy-and-swap
    std::cout << "c has " << c.size() << " values, c[0] = " << c[0] << '\n';
    // Without the user-written copy operations, a and b would share one array and both destructors would delete it.
}
```

### Example 2: When copies happen: passing and returning by value  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <iostream>
#include <string>

struct Tracker {
    std::string name;
    explicit Tracker(std::string n) : name(std::move(n)) {}
    Tracker(const Tracker& o) : name(o.name + "'") { std::cout << "  copy -> " << name << '\n'; }
    Tracker& operator=(const Tracker& o) { name = o.name + "="; std::cout << "  assign -> " << name << '\n'; return *this; }
};

void byValue(Tracker t) { std::cout << "  inside byValue: " << t.name << '\n'; }
void byRef(const Tracker& t) { std::cout << "  inside byRef: " << t.name << '\n'; }
Tracker make() { return Tracker("made"); }           // guaranteed copy elision (C++17): no copy

int main() {
    Tracker a("a");
    std::cout << "pass by value:\n";  byValue(a);
    std::cout << "pass by const&:\n"; byRef(a);
    std::cout << "copy-initialise:\n"; Tracker b = a;
    std::cout << "assign:\n"; b = a;
    std::cout << "return by value:\n"; Tracker c = make();
    std::cout << "  got " << c.name << " without any copy\n";
}
```

### Example 3: Non-copyable resources and = delete  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <iostream>
#include <memory>
#include <string>
#include <vector>

class SerialPort {
public:
    explicit SerialPort(std::string dev) : dev_(std::move(dev)) { std::cout << "  open " << dev_ << '\n'; }
    ~SerialPort() { std::cout << "  close " << dev_ << '\n'; }
    SerialPort(const SerialPort&) = delete;                  // two objects must never own one port
    SerialPort& operator=(const SerialPort&) = delete;
    void send(const std::string& msg) { std::cout << "  " << dev_ << " <- " << msg << '\n'; }
private:
    std::string dev_;
};

void configure(SerialPort& port) { port.send("BAUD 9600"); }    // pass by reference instead of copying

int main() {
    SerialPort p("/dev/ttyUSB0");
    configure(p);
    // SerialPort q = p;   error: use of deleted copy constructor
    std::vector<std::unique_ptr<SerialPort>> ports;           // non-copyable objects in a container: hold them by unique_ptr
    ports.push_back(std::make_unique<SerialPort>("/dev/ttyS1"));
    ports.back()->send("PING");
}
```

## Practice

1. Write a `String` class with a `char*` buffer and implement the rule of three.
2. Add tracing to see how many copies `std::vector<T>::push_back` makes.
3. Make a class non-copyable and explain why.
4. Show that copy-and-swap handles self-assignment.

---

[⬅ Day 053](../Day-053-Operator-Overloading-II-Streams-Subscript-Call-Increment-and-Conversions/README.md) · [🏠 Home](../README.md) · [Day 055 ➡](../Day-055-Move-Semantics-rvalue-References-std-move-and-the-Rules-of-Five-and-Zero/README.md)
