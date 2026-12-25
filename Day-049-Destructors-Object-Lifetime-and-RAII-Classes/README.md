# Day 049 · Destructors, Object Lifetime and RAII Classes

_Object-Oriented Programming_

## Destructor
`~ClassName()` runs automatically when an object's lifetime ends: end of scope (stack), `delete` (heap), container destruction, or program end (statics).
- Order: objects are destroyed in **reverse order of construction**; members are destroyed after the destructor body, in reverse declaration order.
- Destructors should not throw (they are `noexcept` by default).
- If a class manages a resource (memory, file, socket, lock), the destructor releases it — that's **RAII**.

## Temporaries
A temporary lives until the end of the full expression (`f(Object{})`), extended when bound to a `const&`.

## Examples

### Example 1: Construction and destruction order  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <iostream>
#include <string>

struct Trace {
    std::string name;
    explicit Trace(std::string n) : name(std::move(n)) { std::cout << "  ctor " << name << '\n'; }
    ~Trace() { std::cout << "  dtor " << name << '\n'; }
};

struct Panel {
    Trace breaker{"breaker (member 1)"};
    Trace meter{"meter (member 2)"};
    Panel() { std::cout << "  Panel body\n"; }
    ~Panel() { std::cout << "  ~Panel body\n"; }
};

int main() {
    std::cout << "locals:\n";
    {
        Trace a("a");
        Trace b("b");
    }
    std::cout << "members:\n";
    {
        Panel p;
    }
    std::cout << "temporary:\n";
    auto len = Trace("temp").name.size();          // the temporary dies at the end of this statement
    std::cout << "  length " << len << '\n';
    std::cout << "temporary bound to const& lives longer:\n";
    {
        const Trace& ref = Trace("extended");
        std::cout << "  still alive: " << ref.name << '\n';
    }
}
```

### Example 2: An RAII class owning a C resource (a FILE handle)  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <cstdio>
#include <iostream>
#include <stdexcept>
#include <string>

class LogFile {
public:
    explicit LogFile(const std::string& path) : f_(std::fopen(path.c_str(), "w")), path_(path) {
        if (!f_) throw std::runtime_error("cannot open " + path);
    }
    ~LogFile() {
        if (f_) std::fclose(f_);
        std::cout << "  closed " << path_ << '\n';
    }
    LogFile(const LogFile&) = delete;               // one owner only (see the copy lesson)
    LogFile& operator=(const LogFile&) = delete;
    void write(const std::string& line) { std::fprintf(f_, "%s\n", line.c_str()); }
private:
    std::FILE* f_;
    std::string path_;
};

void process(LogFile& log, int step) {
    log.write("step " + std::to_string(step));
    if (step == 3) throw std::runtime_error("relay communication lost");
}

int main() {
    try {
        LogFile log("controller.log");
        for (int s = 1; s <= 5; ++s) process(log, s);
    } catch (const std::exception& e) {
        std::cout << "  error: " << e.what() << " (the file was still closed)\n";
    }
    std::remove("controller.log");
}
```

### Example 3: Counting live objects with a static counter  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <iostream>
#include <vector>

class Session {
public:
    Session() { ++alive_; ++created_; }
    Session(const Session&) { ++alive_; ++created_; }
    ~Session() { --alive_; }
    static int alive() { return alive_; }
    static int created() { return created_; }
private:
    inline static int alive_ = 0;          // C++17 inline static member
    inline static int created_ = 0;
};

int main() {
    {
        Session a, b;
        std::vector<Session> pool(3);
        std::cout << "alive " << Session::alive() << '\n';
    }
    std::cout << "after scope: alive " << Session::alive() << ", created in total " << Session::created() << '\n';
}
```

## Practice

1. Add messages to a constructor and destructor and create objects in a loop.
2. Write an RAII `Timer` that prints the elapsed time in its destructor.
3. Put objects in a `std::vector` and observe when they are destroyed.
4. Why should destructors never throw?

---

[⬅ Day 048](../Day-048-Constructors-Default-Parameterized-Initializer-Lists-Delegating-and-explicit/README.md) · [🏠 Home](../README.md) · [Day 050 ➡](../Day-050-this-const-Member-Functions-mutable-and-Method-Chaining/README.md)
