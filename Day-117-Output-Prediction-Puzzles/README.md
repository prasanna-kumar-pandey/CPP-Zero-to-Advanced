# Day 117 · Output Prediction Puzzles

_Interview Preparation_

Interviewers love "what does this print?". Think about:
- Order of construction (bases, then members in declaration order, then the body) and destruction (reverse).
- Static and dynamic types: which function does a call reach? Default arguments of virtual functions are taken from the **static** type.
- Integer promotion, unsigned/signed comparisons, integer division, `sizeof` of arrays vs pointers.
- Copy elision, temporaries, lifetime extension.
- Lambda captures by value are copied when the lambda is created.
- Overload resolution: exact match, promotion, conversion; `nullptr` vs `0`.
Predict first, then run the program.

## Examples

### Example 1: Puzzle set 1: construction order, virtual calls in constructors and default arguments  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <iostream>

struct Member { Member(const char* n) { std::cout << "member " << n << '\n'; } };

struct Base {
    Base() { std::cout << "Base ctor calls hello(): "; hello(); }       // virtual call inside a constructor
    virtual ~Base() { std::cout << "~Base\n"; }
    virtual void hello() const { std::cout << "Base::hello\n"; }
    virtual void show(int x = 1) const { std::cout << "Base::show " << x << '\n'; }
};

struct Derived : Base {
    Member b{"b"};
    Member a{"a"};
    Derived() { std::cout << "Derived ctor body\n"; }
    ~Derived() override { std::cout << "~Derived\n"; }
    void hello() const override { std::cout << "Derived::hello\n"; }
    void show(int x = 2) const override { std::cout << "Derived::show " << x << '\n'; }
};

int main() {
    Derived d;                     // Q1: in which order are things printed?
    const Base& r = d;
    r.hello();                     // Q2: which hello?
    r.show();                      // Q3: which function, which default argument?
    d.show();                      // Q4
}
// Answers: Base ctor runs first and calls Base::hello (the Derived part does not exist yet);
// members are built in declaration order (b then a); r.show() calls Derived::show with the
// default argument of the STATIC type (1); d.show() uses 2; destruction is the reverse order.
```

### Example 2: Puzzle set 2: integers, sizeof, unsigned comparisons and integer division  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <iostream>
#include <vector>

void f(int) { std::cout << "f(int)\n"; }
void f(double) { std::cout << "f(double)\n"; }
void f(int*) { std::cout << "f(int*)\n"; }
void g(const int (&arr)[5]) { std::cout << "inside g sizeof = " << sizeof(arr) << '\n'; }
void h(const int* arr) { std::cout << "inside h sizeof = " << sizeof(arr) << " (a pointer)\n"; }

int main() {
    std::cout << 7 / 2 << ' ' << -7 / 2 << ' ' << -7 % 3 << ' ' << 7.0 / 2 << '\n';    // Q1
    unsigned u = 1;
    int i = -1;
    std::cout << std::boolalpha << "(i < u) = " << (static_cast<long long>(i) < u) << " with care, ";
    std::cout << "but -1 < 1u is " << (static_cast<unsigned>(i) < u) << " because -1 converts to a huge unsigned\n";   // Q2
    std::vector<int> v;
    std::cout << "v.size() - 1 = " << v.size() - 1 << " (size_t wraps around)\n";         // Q3
    int arr[5] = {};
    std::cout << "sizeof(arr) = " << sizeof(arr) << '\n';
    g(arr);
    h(arr);                                                                                // Q4
    char c = 'A';
    std::cout << c + 1 << ' ' << static_cast<char>(c + 1) << '\n';                         // Q5: promotion to int
    f(5); f(5.0f); f(nullptr);                                                             // Q6
    short s1 = 30000, s2 = 30000;
    auto sum = s1 + s2;                                                                    // Q7: type and value?
    std::cout << "short + short = " << sum << " of size " << sizeof(sum) << " (int)\n";
}
```

### Example 3: Puzzle set 3: lambda captures, static locals, temporaries and copy elision  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <iostream>
#include <string>
#include <vector>

struct Noisy {
    std::string n;
    Noisy(std::string s) : n(std::move(s)) { std::cout << "ctor " << n << '\n'; }
    Noisy(const Noisy& o) : n(o.n + "-copy") { std::cout << "copy " << n << '\n'; }
    ~Noisy() { std::cout << "dtor " << n << '\n'; }
};

Noisy make(const std::string& s) { return Noisy(s); }

int counter() { static int c = 0; return ++c; }

int main() {
    int x = 10;
    auto byValue = [x] { return x; };
    auto byRef = [&x] { return x; };
    x = 20;
    std::cout << "byValue " << byValue() << ", byRef " << byRef() << '\n';     // Q1
    int a = counter();
    int b = counter();
    int c = counter();
    std::cout << "counter: " << a << b << c << '\n';                            // Q2
    std::cout << "-- make --\n";
    Noisy n = make("A");                                                         // Q3: how many copies? (none: guaranteed elision)
    std::cout << "-- temporary bound to const& --\n";
    const Noisy& tmp = Noisy("T");                                               // Q4: when is T destroyed? (end of main)
    std::cout << "-- vector --\n";
    std::vector<Noisy> v;
    v.reserve(2);
    v.push_back(n);                                                              // Q5: copies?
    std::cout << "-- end of main --\n";
    (void)tmp;
}
```

## Practice

1. Write three puzzles of your own about operator precedence and predict their output.
2. Predict the output of a class hierarchy with three levels and member objects in each.
3. What does `std::cout << (true ? 1 : 2.0);` print? Why?
4. Explain why `for (auto x : v)` cannot change the elements of `v`.

---

[⬅ Day 116](../Day-116-C-Concept-Questions-with-Code-Proofs/README.md) · [🏠 Home](../README.md) · [Day 118 ➡](../Day-118-Coding-Problems-I-Arrays-Strings-Bits-and-Math/README.md)
