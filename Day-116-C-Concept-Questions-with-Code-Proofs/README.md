# Day 116 · C++ Concept Questions with Code Proofs

_Interview Preparation_

## Frequently asked questions (answers in short)
1. **Pointer vs reference?** A reference must be bound at creation, can't be null or reseated; a pointer can.
2. **struct vs class?** Only the default access (public vs private).
3. **Stack vs heap?** Automatic, fast, limited vs dynamic (`new`/smart pointers), large, manual lifetime.
4. **virtual destructor — why?** Deleting a derived object through a base pointer without it is UB (derived part not destroyed).
5. **How is virtual dispatch implemented?** A vptr in each object pointing to a vtable of function pointers.
6. **Rule of 0/3/5?** If you write one of destructor/copy/move operations, think about all five; best write none.
7. **`std::move` — does it move?** No, it's a cast to an rvalue; the move constructor does the moving.
8. **`unique_ptr` vs `shared_ptr` vs `weak_ptr`?** Sole ownership / reference-counted ownership / non-owning observer breaking cycles.
9. **`const` member function?** Promises not to modify the object (`this` is `const T*`); `mutable` members are exempt.
10. **`static` meanings?** Internal linkage at namespace scope, persistent local, class-wide member.
11. **`inline`?** Allows a definition in several translation units; optimisation is the compiler's choice.
12. **`new` vs `malloc`?** `new` calls constructors, throws `bad_alloc`, is type-safe.
13. **Overloading vs overriding?** Same name different parameters (compile time) vs redefining a virtual in a derived class (run time).
14. **What is RAII?** Tie resource lifetime to object lifetime.
15. **`emplace_back` vs `push_back`?** Construct in place from arguments vs copy/move an existing object.
16. **When are iterators invalidated?** e.g. `vector` on reallocation or insertion/erasure before them; `list` only for erased elements.
17. **What is object slicing?** Copying a derived object into a base object loses the derived part.
18. **`explicit` constructor?** Prevents implicit conversions.
19. **`auto` and `decltype`?** Type deduction from an initializer / from an expression.
20. **Lvalue vs rvalue?** Has an identity (addressable) vs temporary; rvalue references enable move semantics.

## Examples

### Example 1: Proving answers in code: virtual destructors, slicing and vtable size  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <iostream>
#include <memory>
#include <string>

struct NoVirtualDtor { ~NoVirtualDtor() { std::cout << "  ~NoVirtualDtor\n"; } };
struct BaseV { virtual ~BaseV() { std::cout << "  ~BaseV\n"; } virtual std::string who() const { return "BaseV"; } };
struct DerivedV : BaseV { ~DerivedV() override { std::cout << "  ~DerivedV\n"; } std::string who() const override { return "DerivedV"; } };

struct Plain { int x; };
struct WithVirtual { int x; virtual void f() {} };

int main() {
    std::cout << "deleting through a base pointer with a virtual destructor:\n";
    std::unique_ptr<BaseV> p = std::make_unique<DerivedV>();
    p.reset();                                                     // both destructors run
    DerivedV d;
    BaseV sliced = d;                                              // slicing: the copy is only a BaseV
    BaseV& ref = d;                                                // no slicing through a reference
    std::cout << "sliced.who() = " << sliced.who() << ", ref.who() = " << ref.who() << '\n';
    std::cout << "sizeof(Plain) = " << sizeof(Plain) << ", sizeof(WithVirtual) = " << sizeof(WithVirtual) << " (the extra bytes hold the vptr)\n";
    std::cout << "end of main:\n";
}
```

### Example 2: std::move is only a cast; references cannot be reseated; const and mutable  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <iostream>
#include <string>
#include <utility>

class Sensor {
public:
    double read() const { ++reads_; return 21.5; }             // const function may change a mutable member
    int reads() const { return reads_; }
private:
    mutable int reads_ = 0;
};

int main() {
    std::string a = "voltage";
    std::string&& r = std::move(a);                             // just a cast: nothing moved yet
    std::cout << "after std::move, a is still \"" << a << "\"\n";
    std::string b = std::move(r);                               // the move constructor moves here
    std::cout << "after constructing b: a = \"" << a << "\" (valid but unspecified, usually empty), b = \"" << b << "\"\n";
    int x = 1, y = 2;
    int& ref = x;
    ref = y;                                                    // assigns y's value to x; ref still refers to x
    std::cout << "x = " << x << ", y = " << y << ", &ref == &x: " << std::boolalpha << (&ref == &x) << '\n';
    const Sensor s;
    s.read(); s.read();
    std::cout << "const sensor read " << s.reads() << " times\n";
}
```

### Example 3: Iterator invalidation and the explicit keyword  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <iostream>
#include <list>
#include <vector>

struct Ohms {
    explicit Ohms(double v) : value(v) {}
    double value;
};
double current(double volts, Ohms r) { return volts / r.value; }

int main() {
    std::vector<int> v{1, 2, 3};
    v.reserve(3);
    auto cap = v.capacity();
    auto* addressBefore = v.data();
    v.push_back(4);                                             // exceeds capacity -> reallocation
    std::cout << "capacity " << cap << " -> " << v.capacity() << ", storage moved: " << std::boolalpha << (addressBefore != v.data()) << " (old iterators would dangle)\n";
    std::vector<int> evens{1, 2, 3, 4, 5, 6};
    for (auto it = evens.begin(); it != evens.end();) {
        if (*it % 2) it = evens.erase(it);                      // erase returns the next valid iterator
        else ++it;
    }
    for (int e : evens) std::cout << e << ' ';
    std::list<int> l{10, 20, 30};
    auto keep = std::next(l.begin());
    l.push_front(5);
    l.push_back(40);
    std::cout << "| list iterator still valid: " << *keep << '\n';
    std::cout << "I = " << current(230, Ohms(46)) << " A\n";
    // current(230, 46);   error: explicit constructor blocks the implicit conversion int -> Ohms
}
```

## Practice

1. Answer each of the 20 questions out loud in under one minute.
2. Write code that shows a memory leak caused by a missing virtual destructor (run it with ASan).
3. Demonstrate the difference between `push_back` and `emplace_back` with a noisy class.
4. Explain what happens step by step in `std::vector<std::string> v; v.push_back("hi");`.

---

[⬅ Day 115](../Day-115-Greedy-Algorithms-Two-Pointers-Sliding-Windows-and-Binary-Search-on-the-Answer/README.md) · [🏠 Home](../README.md) · [Day 117 ➡](../Day-117-Output-Prediction-Puzzles/README.md)
